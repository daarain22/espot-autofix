/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************
* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Nm$
* $Class_____:C$
* $Name______:Nm_PassiveStartup$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* NM Interface private header file, this file is included only by Nm module */
#include "Nm_Priv.h"
/* BSW Scheduler header file defining Nm Exclusive areas, this is included only by Nm module */
#include "Nm_Cfg_SchM.h"
#if (!defined(SCHM_AR_RELEASE_MAJOR_VERSION) || (SCHM_AR_RELEASE_MAJOR_VERSION != NM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(SCHM_AR_RELEASE_MINOR_VERSION) || (SCHM_AR_RELEASE_MINOR_VERSION != NM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**************************************************************************************************************
 * Function
 **************************************************************************************************************
 **************************************************************************************************************
 * Function Name: Nm_PassiveStartUp
 
 * Description:   This is the AUTOSAR interface for triggering passive start up of NM, this API calls either
 *                CanNm_PassiveStartUp or FrNm_PassiveStartUp based on the configuration
 * Parameter:     NetworkHandle- Identification of the NM-channel
 * Return:        Nm_ReturnType
 * Retval:        NM_E_OK             - No error
 * Retval:        NM_E_NOT_OK         - Passive start of network management has failed
 * Retval:        NM_E_NOT_EXECUTED   - Passive start of network management not allowed
 *************************************************************************************************************/


#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(Nm_ReturnType, NM_CODE) Nm_PassiveStartUp(
                                               CONST(NetworkHandleType, AUTOMATIC) NetworkHandle
                                              )
{
    P2CONST(Nm_ConfigType,AUTOMATIC,NM_APPL_CONST)      ConfDataPtr;
    P2CONST(Nm_BusNmApiType,AUTOMATIC,NM_APPL_CONST)    FuncPtr;

    #if (NM_COORDINATOR_SUPPORT_ENABLED != STD_OFF)
    P2VAR(Nm_NetworkRamType,AUTOMATIC,NM_APPL_DATA)     NetworkRamDataPtr;
    P2VAR(Nm_GlobalRamType,AUTOMATIC,NM_APPL_DATA)      GlobalRamDataPtr;
    Nm_EventType EventFlags;
    #endif

    //todo: handle RetVal in all APIs properly
    VAR(uint8_least, AUTOMATIC) RetVal_u;
    VAR(NetworkHandleType, AUTOMATIC) Nm_NetworkHandle;
    /**** End of declarations ****/

    /* Receive the Internal NmChannel structure index from the received ComM NetworkHandle*/
    Nm_NetworkHandle = NM_GET_HANDLE(NetworkHandle);

    RetVal_u = NM_E_NOT_OK;
    /* process only if the channel handle is within allowed range */
    if (Nm_NetworkHandle < NM_NUMBER_OF_CHANNELS)
    {
        /* Configuration pointer initialization */
        ConfDataPtr = &Nm_ConfData_cs[Nm_NetworkHandle];
        /* Holds the reference to Bus specific APIs */
        FuncPtr = &Nm_BusNmApi[ConfDataPtr->BusNmType];

        #if (NM_COORDINATOR_SUPPORT_ENABLED == STD_OFF)
        /* Calls the Bus specific API, RetVal_u assigned with NM_E_OK or NM_E_NOT_EXECUTED*/
        RetVal_u = (*FuncPtr->BusNm_PassiveStartUp)(NetworkHandle);
        #else
        /* Gets global data of Timers, initialisation status, Network States, Cluster status */
        GlobalRamDataPtr = &Nm_GlobalData_s;
        if (GlobalRamDataPtr->InitStatus != FALSE)
        {
            /* continue only if Nm_NetworkHandle is part of a Coordination cluster && Nm is initialised */
            if (ConfDataPtr->ClusterIdx != 0xFFu)
            {
                /* Gets the Coordstate data and holds in NetworkRamDataPtr */
                NetworkRamDataPtr = &Nm_CoordData_s[Nm_NetworkHandle];

                /* RetVal_u is affected only in NM_COORD_STATE_INIT */
                RetVal_u = NM_E_OK;

                /* Process any callback events. These should be processed here as the events could lead to some
                 * state changes, Lock the interrupts to ensure that event flag is read consistently and RESET
                 * state the flag afterwards */
                SchM_Enter_Nm_CallbacksNoNest();
                EventFlags = NetworkRamDataPtr->EventFlags;
                NetworkRamDataPtr->EventFlags = 0x00;
                SchM_Exit_Nm_CallbacksNoNest();

                /* Process the events */
                Nm_ProcessEvents(Nm_NetworkHandle, EventFlags);

                switch(NetworkRamDataPtr->CoordState)
                {
                    case NM_COORD_STATE_INIT:
                    {
                        /* convert all calls of PassiveStartup into NetworkRequest for Coordinated networks */
                        RetVal_u = (*FuncPtr->BusNm_NetworkRequest)(NetworkHandle);
                        if (RetVal_u == NM_E_OK)
                        {
                            /* For passive startup network should be in released state */
                            NetworkRamDataPtr->NetworkState = NM_E_RELEASED;

                            /* change the NmCoord state to Normal */
                            NetworkRamDataPtr->CoordState = NM_COORD_STATE_NORMAL;

                            /* increment the ctNormal */
                            NM_INC_COUNTER(GlobalRamDataPtr->ctNormal);
                        }
                        else
                        {
                            /* Coordinator shall stay in INIT state */
                        }
                        Nm_WakeupCluster(ConfDataPtr->ClusterIdx);
                        break;
                    }

                    /* call Nm_WakeupCluster in all the following cases */

                    case NM_COORD_STATE_BUS_SLEEP:
                    {
                        RetVal_u = (*FuncPtr->BusNm_NetworkRequest)(NetworkHandle);
                        if (RetVal_u == NM_E_OK)
                        {
                            /* change the NmCoord state to Normal */
                            NetworkRamDataPtr->CoordState = NM_COORD_STATE_NORMAL;

                            /* increment the ctNormal count, as NmCoord enters into NormalState */
                            NM_INC_COUNTER(GlobalRamDataPtr->ctNormal);
                        }
                        else if (GlobalRamDataPtr->ClusterState == NM_CLUSTER_PASSIVE)
                        {
                            /* enter into NmCoord's temporary state at BusSleep */
                            NetworkRamDataPtr->CoordState = NM_COORD_STATE_BUS_SLEEP_TEMP;
                        }
                        else
                        {
                            /* stays in BusSleep only */
                        }
                        Nm_WakeupCluster(ConfDataPtr->ClusterIdx);

                        break;

                    }
                    case NM_COORD_STATE_WAIT_SLEEP:
                    {
                        /* it is possible to get PassiveStartUp request in WaitSleep if the Wakeup event
                         * is not via Bus;
                         * convert all calls of PassiveStartup into NetworkRequest for Coordinated networks;
                         * wakeup all networks of this cluster
                         */
                    }
                    case NM_COORD_STATE_PREPARE_WAIT_SLEEP:
                    {
                        /* change Coordinator state of this network and wakeup other networks of this cluster */
                        Nm_WakeupCluster(ConfDataPtr->ClusterIdx);

                        break;
                    }

                    default:
                        /* it is possible to get PassiveStartUp request in ReadySleep or Normal if
                         * the Wakeup event is not via Bus; however, no effect
                         */
                        break;
                }
            }
            else
            {
                /* Calls the Bus specific API, RetVal_u assigned with NM_E_OK or NM_E_NOT_EXECUTED*/
                RetVal_u = (*FuncPtr->BusNm_PassiveStartUp)(NetworkHandle);
            }
        }
        else
        {
            /* Report to DET as the NmCoordinator is not initialised */
            NM_DET_REPORT_ERROR(NetworkHandle, NM_SID_PASSIVESTARTUP, NM_E_UNINIT);
        }
        #endif
    }

    else
    {
        /* Report to DET as the network handle parameter is not a configured network handle */
        NM_DET_REPORT_ERROR(NetworkHandle, NM_SID_PASSIVESTARTUP, NM_E_HANDLE_UNDEF);
    }
    return((Nm_ReturnType)RetVal_u);
}
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782245;CSCRM00881943;CSCRM00882000;CSCRM00882018;CSCRM00893792;CSCRM0
*   0893937;CSCRM00902183;CSCRM00938201
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.17.0.0; 0     04.04.2015 BSH4KOR
*   CSCRM00835835;CSCRM00774569;CSCRM00797886;CSCRM00813329
* 
* AR40.10.0.0; 0     29.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00582043	[Nm AR40] Provide a MemMap header for each COMP (AR4.0.x) with
*    default configuration for TC27/JDP57
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582138	CUBAS COMStack: Structure padding should be taken care for all
*    comstack Modules for better resource Optimisation
* 
* AR40.7.0.0; 1     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00489805 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd package for March baseline.
* 
* AR40.7.0.0; 0     28.02.2013 KHS4KOR
*   CSCRM00497757 [BSW4.0] Availability of BSW Module Description Template
* 
* AR40.6.0.0; 0     26.12.2012 KNA1COB
*   Variant name changed to 
*   AR40.6.0.0.
*   for AWB 1.6.0 templates are updated.
*   CSCRM00476593 : Integration of freeCUBAS changes(Hex Neutral) into CUBAS 
*   development line.
* 
* AR40.4.0.0; 1     25.06.2012 KNA1COB
*   CSCRM00403964	[NMIF4.0] P4 ChannelID harmonization
*   CSCRM00404997	[NMIF4.0] P4 ChannelID harmonization
*   CSCRM00405010	[NMIF4.0] P4 ChannelID harmonization
*   CSCRM00403961	[NMIF4.0] P10 Nm_TxTimeoutException
*   CSCRM00403962	[NMIF4.0] P11 Version Check
*   CSCRM00403965	[NMIF4.0] P5 DET
*   CSCRM00403967	[NMIF4.0] P6 shutdown timer per channel
*   CSCRM00403968	[NMIF4.0] P7 Nm_GetVersionInfo
*   CSCRM00403970	[NMIF4.0] P8 NmStateReportEnabled
*   CSCRM00403971	[NMIF4.0] P9 Nm_RepeatMessageIndication
*   
*   CSCRM00410384	DNC_CUBAS_ComStack_COMMON	[ComStd] Package Delivery AR40.4.0.0
*   CSCRM00417080	DNC_CUBAS_ComStack_COMMON	[ComStd]EcuC-ParamDef change of path
* 
* AR40.4.0.0; 0     31.05.2012 KNA1COB
*   CSCRM00414307 : [CUBAS] History info in C- and H- header.
*   CSCRM00417080 : [ComStd]EcuC-ParamDef change of path.
*   CSCRM00367637 [NMIF4.0] P4 ChannelID harmonization
*   CSCRM00367645 [NMIF4.0] P11 Version Check
*   CSCRM00367641 [NMIF4.0] P7 Nm_GetVersionInfo
* 
* AR40.3.0.0; 0     07.03.2012 KNA1COB
*   AR40.3.0.0 release preparation.
*   synchoronizing Git repos and eASEE.
*   Module Header is added for BASD as per Coding Guidelines.
* 
* $
*********************************************************************************************************
</BASDKey>*/
