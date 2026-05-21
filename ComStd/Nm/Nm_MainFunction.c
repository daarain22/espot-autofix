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
* $Name______:Nm_MainFunction$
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

/**************************************************************************************************************
 * Function
 **************************************************************************************************************
 **************************************************************************************************************
 * Function Name: Nm_MainFunction
 * Syntax :       void Nm_MainFunction( void )
 * Description:   This is the main function of NM Coordinator, this handles all channels that are being
 *                coordinated for shutdown.
 * Parameter:     void
 * Return:        void
 *************************************************************************************************************/
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#if (NM_COORDINATOR_SUPPORT_ENABLED != STD_OFF)
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
static FUNC(void, NM_CODE) Nm_ComputeSwFRTimer(const uint32 MainFunctionCycleTime);
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * \Macro: Nm_MainFunction
 *
 * This is the main function of NM Coordinator
 * This handles all channels that are being coordinated for shutdown
 *
 * \param               void
 * \param
 * \return              void
 * \retval
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(void, NM_CODE) Nm_MainFunction(void)
{
    P2CONST(Nm_ConfigType,AUTOMATIC,NM_APPL_CONST)      ConfDataPtr;
    P2CONST(Nm_BusNmApiType,AUTOMATIC,NM_APPL_CONST)    FuncPtr;
    P2VAR(Nm_NetworkRamType,AUTOMATIC,NM_APPL_DATA)     MainNetworkRamDataPtr;
    P2VAR(Nm_NetworkRamType,AUTOMATIC,NM_APPL_DATA)     SubNetworkRamDataPtr;
    P2VAR(Nm_GlobalRamType,AUTOMATIC,NM_APPL_DATA)      GlobalRamDataPtr;
    uint8_least MainLoopIdx;
    uint8_least SubLoopIdx;
    uint8_least RetVal_u;
    Nm_EventType EventFlags;
    boolean     StartActiveCoord_b;
    NetworkHandleType busNmNetworkHandle;


    /**** End of declarations ****/

    GlobalRamDataPtr = &Nm_GlobalData_s;

    if (GlobalRamDataPtr->InitStatus != FALSE)
    {
        /* Compute the Free Running timer */
        Nm_ComputeSwFRTimer(NM_MAIN_FUNCTION_CYCLETIME);

        /* Handle state-machine for all channels that are part of a coordination cluster.
         * Handling of states other than those mentioned here are done in all call-back functions and APIs
         */
        for (MainLoopIdx = 0; MainLoopIdx < NM_NUMBER_OF_CHANNELS; MainLoopIdx++)
        {
            ConfDataPtr = &Nm_ConfData_cs[MainLoopIdx];
            if (ConfDataPtr->ClusterIdx != 0xFFu)
            {
                FuncPtr = &Nm_BusNmApi[ConfDataPtr->BusNmType];
                MainNetworkRamDataPtr = &Nm_CoordData_s[MainLoopIdx];
                busNmNetworkHandle = ConfDataPtr->comMHandle;

                /* Process any callback events. These should be processed here as the events could lead to
                 * some state changes, lock the interrupts to ensure that event flag is read consistently
                 * and RESET the flag afterwards */
                SchM_Enter_Nm_CallbacksNoNest();
                EventFlags = MainNetworkRamDataPtr->EventFlags;
                MainNetworkRamDataPtr->EventFlags = 0x00;
                SchM_Exit_Nm_CallbacksNoNest();

                /* Process the events */
                Nm_ProcessEvents((NetworkHandleType)MainLoopIdx, EventFlags);

                switch(MainNetworkRamDataPtr->CoordState)
                {
                    case NM_COORD_STATE_BUS_SLEEP:
                    {
                        SubNetworkRamDataPtr = &Nm_CoordData_s[0];

                        /* If all BusNm networks are in BusSleep state i.e., ctBusSleep = 0, then
                         * Coordination is completed. Reset the Coordinator states of all the channels
                         */
                        SchM_Enter_Nm_MainFunctionNoNest();
                        // todo: handle counters ctBusSleep & ctNormal properly

                     if ((GlobalRamDataPtr->ctBusSleep == 0) && (GlobalRamDataPtr->ClusterState == NM_CLUSTER_PASSIVE))
                     {
                        for(SubLoopIdx = 0; SubLoopIdx < NM_NUMBER_OF_CHANNELS; SubLoopIdx++)
                            {
                                /* Reset state variables */
                                SubNetworkRamDataPtr->CoordState = NM_COORD_STATE_INIT;
                                SubNetworkRamDataPtr->RemoteSleepStatus = FALSE;
                                SubNetworkRamDataPtr++;
                            }
                            GlobalRamDataPtr->ClusterState = NM_CLUSTER_ACTIVE;

                            #ifdef NM_TESTCD_CALLBACK
                            Testcd_CallBack_ClusterState(ConfDataPtr->ClusterIdx, NM_CLUSTER_STATE_INIT,0x00);
                            #endif
                        }


                        SchM_Exit_Nm_MainFunctionNoNest();

                        break;
                    }

                    case NM_COORD_STATE_PREPARE_WAIT_SLEEP:
                    {
                        if (GlobalRamDataPtr->ctNormal == 0)
                        {
                            if (Nm_TimerExpired(MainNetworkRamDataPtr->ShutdownDelayTimeStamp, ConfDataPtr->ShutdownDelay))
                            {
                                /* Synchronize different nodes in a network by sending a last NM message */
                                RetVal_u = (*FuncPtr->BusNm_RequestBusSynchronization)(busNmNetworkHandle);

                                /* Release network immediately after the last message. The corresponding
                                 * BusNm network will shutdown at approximately same time and will indicate
                                 * the Coordinator
                                 */
                                RetVal_u = (*FuncPtr->BusNm_NetworkRelease)(busNmNetworkHandle);

                                if(RetVal_u == NM_E_OK)
                                {
                                    MainNetworkRamDataPtr->CoordState = NM_COORD_STATE_WAIT_SLEEP;

                                }
                                else
                                {
                                    /* shutdown is aborted as the Network could not be released successfully */
                                    Nm_WakeupCluster(ConfDataPtr->ClusterIdx);
                                }
                            }
                        }

                        break;
                    }

                    case NM_COORD_STATE_NORMAL:
                    {
                        if ((MainNetworkRamDataPtr->RemoteSleepStatus != FALSE) && \
                            (MainNetworkRamDataPtr->NetworkState == NM_E_RELEASED))
                        {
                            SchM_Enter_Nm_MainFunctionNoNest();
                            MainNetworkRamDataPtr->CoordState = NM_COORD_STATE_READY_SLEEP;
                            NM_DEC_COUNTER(GlobalRamDataPtr->ctNormal);
                            SchM_Exit_Nm_MainFunctionNoNest();
                        }

                        break;
                    }

                    default:
                    {
                        break;
                    }
                }
            }
        }

        /* If all of the channels of a particular cluster are in ReadySleep state, then goto PrepareWaitSleep
         * state and start Shutdown delay timer to monitor Shutdown delay (NmAutosarGwRounds)
         * This is protected against interrupts to maintain consistency of Coordinator states
         */
        SchM_Enter_Nm_MainFunctionNoNest();

        if ((GlobalRamDataPtr->ctNormal == 0)&&(GlobalRamDataPtr->ClusterState == NM_CLUSTER_ACTIVE))
        {
            StartActiveCoord_b = FALSE;
            for (MainLoopIdx = 0; MainLoopIdx < NM_NUMBER_OF_CHANNELS; MainLoopIdx++)
            {
                ConfDataPtr = &Nm_ConfData_cs[MainLoopIdx];
                if (ConfDataPtr->ClusterIdx != 0xFFu)
                {
                    MainNetworkRamDataPtr = &Nm_CoordData_s[MainLoopIdx];

                    if (MainNetworkRamDataPtr->CoordState == NM_COORD_STATE_READY_SLEEP)
                    {
                        StartActiveCoord_b = TRUE;
                        MainNetworkRamDataPtr->ShutdownDelayTimeStamp = Nm_GetCurrFRTime();
                        MainNetworkRamDataPtr->CoordState = NM_COORD_STATE_PREPARE_WAIT_SLEEP;
                        NM_INC_COUNTER(GlobalRamDataPtr->ctBusSleep);
                    }
                }
            }
            if (StartActiveCoord_b != FALSE)
            {
                GlobalRamDataPtr->ClusterState = NM_CLUSTER_PASSIVE;
                #ifdef NM_TESTCD_CALLBACK
                Testcd_CallBack_ClusterState(ConfDataPtr->ClusterIdx, NM_CLUSTER_STATE_START_COORDINATION,GlobalRamDataPtr->ctBusSleep);
                #endif
            }
        }
        SchM_Exit_Nm_MainFunctionNoNest();

    }
}
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/*****************************************************************************************************
 * Function name: Nm_ComputeSwFRTimer
 * Description: This function calculate the Free running timer for NM Coordinator
 * Parameter: MainFunctionCycleTime - period of MainFunction calls
 * Return: void
 ****************************************************************************************************/
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
static FUNC(void, NM_CODE) Nm_ComputeSwFRTimer(const uint32 MainFunctionCycleTime)
{
    P2VAR(Nm_GlobalRamType,AUTOMATIC,NM_APPL_DATA)  GlobalRamDataPtr;

    /**** End of declarations ****/

    GlobalRamDataPtr = &Nm_GlobalData_s;

    GlobalRamDataPtr->SwFRTimer += MainFunctionCycleTime;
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
* AR40.5.0.0; 0     20.09.2012 PBT2KOR
*   CSCRM00425071 : [UdpNm 4.0.2] UdpNm shall be supported by NM and the UdpNm 
*   module shall be implemented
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
* $
*********************************************************************************************************
</BASDKey>*/
