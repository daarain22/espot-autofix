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
* $Name______:Nm$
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

/* MISRA RULE 8.5 VIOLATION: There shall be no definitions of objects or functions in a header file.
   The variable is not defined in header file , but the warning still comes
 */
#define NM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "Nm_MemMap.h"
VAR(Nm_GlobalRamType, NM_VAR) Nm_GlobalData_s;
#define NM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "Nm_MemMap.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**************************************************************************************************************
 * Function
 **************************************************************************************************************
 **************************************************************************************************************
 * Function Name: Nm_Init

 * Description:   This is the Initialization function, if EcuM exists, it'll call this interface for
 *                initialization of Nm Interface.
 * Parameter:     None
 * Return:        void
 *************************************************************************************************************/

#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(void, NM_CODE) Nm_Init(
                            void
                           )
{
    #if (NM_COORDINATOR_SUPPORT_ENABLED != STD_OFF)
    P2CONST(Nm_ConfigType,AUTOMATIC,NM_APPL_CONST)      ConfDataPtr;
    P2VAR(Nm_NetworkRamType,AUTOMATIC,NM_APPL_DATA)     NetworkRamDataPtr;
    P2VAR(Nm_GlobalRamType,AUTOMATIC,NM_APPL_DATA)      GlobalRamDataPtr;
    uint8_least NmNetworkHandle;
    /**** End of declarations ****/

    /* Initialise pointer to default configuration structure */
    ConfDataPtr = &Nm_ConfData_cs[0];

    for (NmNetworkHandle = 0; NmNetworkHandle < NM_NUMBER_OF_CHANNELS; NmNetworkHandle++)
    {
        /* initialize all the global variables of all channels that are part of a Coordination cluster */
        if (ConfDataPtr->ClusterIdx != 0xFFu)
        {
            /* Coordstate data initialised */
            NetworkRamDataPtr = &Nm_CoordData_s[NmNetworkHandle];

            NetworkRamDataPtr->CoordState = NM_COORD_STATE_INIT;
            NetworkRamDataPtr->RemoteSleepStatus = FALSE;
            NetworkRamDataPtr->ShutdownDelayTimeStamp = 0;
            NetworkRamDataPtr->NetworkState = NM_E_RELEASED;
            NetworkRamDataPtr->EventFlags = 0x00;
        }

        ConfDataPtr++;
    }
    /* Initialisation of global data of timers, cluster state, init status */
    GlobalRamDataPtr = &Nm_GlobalData_s;

    GlobalRamDataPtr->ctBusSleep = 0;
    GlobalRamDataPtr->ctNormal = 0;
    GlobalRamDataPtr->SwFRTimer = 0;
    GlobalRamDataPtr->InitStatus = TRUE;
    GlobalRamDataPtr->ClusterState = NM_CLUSTER_ACTIVE;
    #endif
}
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"


/**
 ***************************************************************************************************
 * Function
 ********************************************************************************************
 ********************************************************************************************
 * Function name: Nm_ProcessEvents

 * Description : This is an internal Nm function. This function is used to process the flagged
 *                 events (events are flagged in callback functions). Events are not processed
 *                 directly in callback functions, as they can be called in interrupt and could lead to
 *                 race conditions. This is called by either Nm_NetworkRequest(),Nm_PassiveStartUp() or
 *                 Nm_MainFunction(). These events are processed in every call of main function.
 *                 It is not possible that two events happen at the same time between two consecutive
 *                 executions of main function. This function is only available if NM_COORDINATOR_SUPPORT_ENABLED is STD_ON
 * Parameter1: NmNetworkHandle - Identification of the NM-channel
 * Parameter2: EventFlags - Events that need to be processed
 * Return: void
 ***************************************************************************************************
 */

#if (NM_COORDINATOR_SUPPORT_ENABLED != STD_OFF)
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(void, NM_CODE) Nm_ProcessEvents(const NetworkHandleType NmNetworkHandle, const Nm_EventType EventFlags)
{
    P2CONST(Nm_ConfigType,AUTOMATIC,NM_APPL_CONST) ConfDataPtr;
    P2VAR(Nm_NetworkRamType,AUTOMATIC,NM_APPL_DATA) NetworkRamDataPtr;
    P2VAR(Nm_GlobalRamType,AUTOMATIC,NM_APPL_DATA) GlobalRamDataPtr;

    /* Proceed only if there are events */
    if (EventFlags != 0)
    {
        NetworkRamDataPtr = &Nm_CoordData_s[NmNetworkHandle];
        GlobalRamDataPtr = &Nm_GlobalData_s;

        if(EventFlags & NMEVENT_GOTO_BUSSLEEP)
        {
            /* change Coordinator state to BusSleep if BusNm also indicates BusSleep */
            NetworkRamDataPtr->CoordState = NM_COORD_STATE_BUS_SLEEP;

            /* decrement counter to indicate that one Coord channel is already in BusSleep */
            NM_DEC_COUNTER(GlobalRamDataPtr->ctBusSleep);

        }

        if(EventFlags & NMEVENT_GOTO_NORMAL)
        {
            /* change Coordinator state to Normal if BusNm also indicates Normal */
            NetworkRamDataPtr->CoordState = NM_COORD_STATE_NORMAL;
            /* Increment counter */
            NM_INC_COUNTER(GlobalRamDataPtr->ctNormal);
        }

        if(EventFlags & NMEVENT_WAKEUP_CLUSTER)
        {
            ConfDataPtr = &Nm_ConfData_cs[NmNetworkHandle];
            Nm_WakeupCluster(ConfDataPtr->ClusterIdx);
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
* AR40.17.2.0; 0     16.06.2015 BSH4KOR
*   CSCRM00874884;CSCRM00880573;CSCRM00878620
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
* AR40.6.0.0; 1     29.12.2012 VHE4KOR
*   CSCRM00483189:Misc changes in Nm stack
*   CSCRM00468142:Passive mode should be supported by Nm module for Ethernet 
*   stack.Nm module supports passive mode only for UdpNm module.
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
