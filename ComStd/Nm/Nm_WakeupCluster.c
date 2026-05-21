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
* $Name______:Nm_WakeupCluster$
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
/* Included to access ComM APIs related with NM */
#include "ComM.h"
#if (!defined(COMM_AR_RELEASE_MAJOR_VERSION) || (COMM_AR_RELEASE_MAJOR_VERSION != NM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COMM_AR_RELEASE_MINOR_VERSION) || (COMM_AR_RELEASE_MINOR_VERSION != NM_AR_RELEASE_MINOR_VERSION))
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
 * Function Name: Nm_WakeupCluster
 
 * Description:   This internal function wakes up networks of a given Coordination cluster
 * Parameter:     ClusterId - Identification of the NM-Cluster
 * Return:        void
 *************************************************************************************************************/

#if (NM_COORDINATOR_SUPPORT_ENABLED != STD_OFF)
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(void, NM_CODE) Nm_WakeupCluster(const NetworkHandleType ClusterId)
{
    P2CONST(Nm_ConfigType,AUTOMATIC,NM_APPL_CONST)      ConfDataPtr;        /* Configuration pointer holds referrence of configuration data */
    P2CONST(Nm_BusNmApiType,AUTOMATIC,NM_APPL_CONST)    FuncPtr;            /* Pointer to Bus specific APIs */
    P2VAR(Nm_NetworkRamType,AUTOMATIC,NM_APPL_DATA)     NetworkRamDataPtr;  /* Holds coordinator state */
    P2VAR(Nm_GlobalRamType,AUTOMATIC,NM_APPL_DATA)      GlobalRamDataPtr;   /* Gets global Data from Network */
    uint8_least RetVal_u;                                                   /* Return value */
    uint8_least LoopIdx;
    /**** End of declarations ****/

    /* Gets global data of Timers, initialisation status, Network States, Cluster status */
    GlobalRamDataPtr = &Nm_GlobalData_s;

    /* Checking for cluster status, if passive then only wakeup */
    if (GlobalRamDataPtr->ClusterState == NM_CLUSTER_PASSIVE)
    {
        /* reset the counter for "this cluster"*/
        GlobalRamDataPtr->ctBusSleep = 0;

        for (LoopIdx = 0; LoopIdx < NM_NUMBER_OF_CHANNELS; LoopIdx++)
        {
            /* Configuration pointer initialization */
            ConfDataPtr = &Nm_ConfData_cs[LoopIdx];

            /* loop through all channels and process only those that are part of a Coordination cluster */
            if (ConfDataPtr->ClusterIdx == ClusterId)
            {
                /* Gets the Coordstate data and holds in NetworkRamDataPtr */
                NetworkRamDataPtr = &Nm_CoordData_s[LoopIdx];

                switch(NetworkRamDataPtr->CoordState)
                {
                    case NM_COORD_STATE_WAIT_SLEEP:
                    {
                        /* Holds the reference to Bus specific APIs */
                        FuncPtr = &Nm_BusNmApi[ConfDataPtr->BusNmType];
                         /* Calls the Bus specific API, RetVal_u assigned with NM_E_OK or NM_E_NOT_OK */
                        RetVal_u = (*FuncPtr->BusNm_NetworkRequest)(ConfDataPtr->comMHandle);

                        if (RetVal_u == NM_E_OK) /* Normal state */
                        {
                            NetworkRamDataPtr->RemoteSleepStatus = FALSE;
                            NetworkRamDataPtr->CoordState = NM_COORD_STATE_NORMAL;
                            NM_INC_COUNTER(GlobalRamDataPtr->ctNormal);
                        }
                        else
                        {
                            /* If NetworkRequest for a channel fails, that channel is assumed to be in
                             * BusSleep state
                             */
                            NetworkRamDataPtr->NetworkState = NM_E_RELEASED;
                            NetworkRamDataPtr->CoordState = NM_COORD_STATE_BUS_SLEEP;
                        }
                        break;
                    }
                    case NM_COORD_STATE_BUS_SLEEP:
                    {
                         ComM_Nm_RestartIndication(ConfDataPtr->comMHandle);
                         break;
                    }
                    case NM_COORD_STATE_PREPARE_WAIT_SLEEP:
                    {
                        NetworkRamDataPtr->CoordState = NM_COORD_STATE_NORMAL;
                        NM_INC_COUNTER(GlobalRamDataPtr->ctNormal);
                        break;
                    }
                    case NM_COORD_STATE_BUS_SLEEP_TEMP:
                    {
                        NetworkRamDataPtr->CoordState = NM_COORD_STATE_BUS_SLEEP;
                        break;
                    }
                    default:
                    {
                            /* Coordinator can only be in one of the above states when Coordinated Shutdown
                             is said to have started. Hence there is no wakeup processing in other states*/
                        break;
                    }
                }
            }
        }
        if(GlobalRamDataPtr->ctNormal != 0)
        {
            #ifdef NM_TESTCD_CALLBACK
            Testcd_CallBack_ClusterState(ConfDataPtr->ClusterIdx, NM_CLUSTER_STATE_SHUTDOWN_ABORT,GlobalRamDataPtr->ctNormal);
            #endif
            GlobalRamDataPtr->ClusterState = NM_CLUSTER_ACTIVE ; /* change the state to active if ctNormal is non-zero */
        }
    }

}
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"
#endif /* #if (NM_COORDINATOR_SUPPORT_ENABLED != STD_OFF) */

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
* AR40.01.00.00; 1     30.09.2011 PBT2KOR
*   CamelCase
* 
* AR40.01.00.00; 0     30.09.2011 PBT2KOR
*   NM AR40.01.00.00 release
* 
* $
*********************************************************************************************************
</BASDKey>*/
