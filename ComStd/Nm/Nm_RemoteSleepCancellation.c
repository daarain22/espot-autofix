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
* $Name______:Nm_RemoteSleepCancellation$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/* NM Interface header file for declaration of callback notifications,
 * this is included by the <Bus>Nm modules */
#include "Nm_Cbk.h"
/* NM Interface private header file, this file is included only by Nm module */
#include "Nm_Priv.h"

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
 * Function Name: Nm_RemoteSleepCancellation
 * Syntax :       void Nm_RemoteSleepCancellation( const NetworkHandleType nmNetworkHandle )
 * Description:   This is the NM call-back interface to cancel detection of Remote Sleep status
 *                this is called by either CanNm or FrNm, it in turn notifies user application
 * Parameter:     NetworkHandle - Identification of the NM-channel
 * Return:        void
 *************************************************************************************************************/

#if (NM_REMOTE_SLEEP_IND_ENABLED != STD_OFF)
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(void, NM_CODE) Nm_RemoteSleepCancellation(
                                               CONST(NetworkHandleType, AUTOMATIC)   NetworkHandle
                                              )
{
    P2CONST(Nm_UserCallbackType,AUTOMATIC,NM_APPL_CONST)    UserCallback; /* Holds user callback pointers */

    #if (NM_COORDINATOR_SUPPORT_ENABLED != STD_OFF)
    P2CONST(Nm_ConfigType,AUTOMATIC,NM_APPL_CONST)          ConfDataPtr;  /* Configuration pointer holds referrence of configuration data */
    P2VAR(Nm_NetworkRamType,AUTOMATIC,NM_APPL_DATA)         NetworkRamDataPtr; /* Holds coordinator state */
    #endif
    VAR(NetworkHandleType, AUTOMATIC) Nm_NetworkHandle;                       /* Network handle is received from ComM */
    /**** End of declarations ****/

    /* Receive the Internal NmChannel structure index from the received ComM NetworkHandle*/
    Nm_NetworkHandle = NM_GET_HANDLE(NetworkHandle);
    /* Process only if the channel handle is within allowed range */
    if (Nm_NetworkHandle < NM_NUMBER_OF_CHANNELS)
    {
        /* Gets User callback data and holds in UserCallback */
        UserCallback = &Nm_UserCallbacks;
        /* Indicate Remote Sleep cancellation to the application */
        if (UserCallback->RemoteSleepCancellation != NULL_PTR)
        {
            /* Call-back functions called by Nm, defined by User application */
            (*UserCallback->RemoteSleepCancellation)(NetworkHandle);
        }

        #if (NM_COORDINATOR_SUPPORT_ENABLED != STD_OFF)
        /* Configuration pointer initialization */
        ConfDataPtr = &Nm_ConfData_cs[Nm_NetworkHandle];

        /* continue only if Nm_NetworkHandle is part of a Coordination cluster
         * [Nm initialisation is not checked as this call-back will not be called in such a case]
         */
        if (ConfDataPtr->ClusterIdx != 0xFFu) /* 0xFFu Used for invalid handle ids*/
        {
            /* Gets the Coordstate data and holds in NetworkRamDataPtr */
            NetworkRamDataPtr = &Nm_CoordData_s[Nm_NetworkHandle];

            /* reset RemoteSleep detection status */
            NetworkRamDataPtr->RemoteSleepStatus = FALSE;

            if (NetworkRamDataPtr->CoordState == NM_COORD_STATE_READY_SLEEP)
            {
                //Flag the event, process it later
                NetworkRamDataPtr->EventFlags = NetworkRamDataPtr->EventFlags | NMEVENT_GOTO_NORMAL;

                /*
                NetworkRamDataPtr->CoordState = NM_COORD_STATE_NORMAL;
                NM_INC_COUNTER(GlobalRamDataPtr->ctNormal);
                */

            }
            else
            {
                if ((NetworkRamDataPtr->CoordState == NM_COORD_STATE_WAIT_SLEEP) || \
                    (NetworkRamDataPtr->CoordState == NM_COORD_STATE_PREPARE_WAIT_SLEEP))
                {
                    //Flag the event, process it later
                    NetworkRamDataPtr->EventFlags = NetworkRamDataPtr->EventFlags | NMEVENT_WAKEUP_CLUSTER;
                    // wakeup all networks of this cluster
                    //Nm_WakeupCluster(ConfDataPtr->ClusterIdx);
                }
            }
        }
        #endif
    }
}
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"
#endif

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
* AR40.7.0.0; 0     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00489805 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00512749 [ComStd] : provide comstd package for March baseline.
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
