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
* $Name______:Nm_Extensions$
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
/* Included to access ComM APIs related with NM */
#include "ComM.h"
#if (!defined(COMM_AR_RELEASE_MAJOR_VERSION) || (COMM_AR_RELEASE_MAJOR_VERSION != NM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COMM_AR_RELEASE_MINOR_VERSION) || (COMM_AR_RELEASE_MINOR_VERSION != NM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif
#include "Com.h"
#if (!defined(COM_AR_RELEASE_MAJOR_VERSION) || (COM_AR_RELEASE_MAJOR_VERSION != NM_AR_RELEASE_MAJOR_VERSION))
#error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(COM_AR_RELEASE_MINOR_VERSION) || (COM_AR_RELEASE_MINOR_VERSION != NM_AR_RELEASE_MINOR_VERSION))
#error "AUTOSAR minor version undefined or mismatched"
#endif

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/**************************************************************************************************************
 * Function
 **************************************************************************************************************
 **************************************************************************************************************
 * Function Name: Nm_TxTimeoutException
 * Syntax :       FUNC(void, NM_CODE) Nm_TxTimeoutException(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle)
 * Description:   This is the NM call-back interface notifying Transmission timeout. This is called by FrNm
 *                when it detects timeout in getting Tx Confirmation.
 * Parameter:     NetworkHandle - Identification of the NM-channel
 * Return:        void
 *************************************************************************************************************/

#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(void, NM_CODE) Nm_TxTimeoutException(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle)
{
    VAR(NetworkHandleType, AUTOMATIC) Nm_NetworkHandle;
    /**** End of declarations ****/

    /* Receive the Internal NmChannel structure index from the received ComM NetworkHandle*/
    Nm_NetworkHandle = NM_GET_HANDLE(NetworkHandle);

    if (Nm_NetworkHandle < NM_NUMBER_OF_CHANNELS)
    {
        ComM_Nm_TransmissionFailure(NetworkHandle);
    }
}
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"

/*****************************************************************************************************
 * Function name: Nm_NetworkTimeoutException
 * Syntax: FUNC(void, NM_CODE) Nm_NetworkTimeoutException(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle)
 * Description : This is the NM call-back interface notifying expiration of NM-Timeout time.
 *               This is called by either CNm or FrNm when a timeout of NM-Timeout timer is detected
 *               This in turn notifies ComM.
 * Parameter: NetworkHandle - Identification of the NM-channel
 * Return: void
 ****************************************************************************************************/

#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(void, NM_CODE) Nm_NetworkTimeoutException(CONST(NetworkHandleType, AUTOMATIC) NetworkHandle)
{
    VAR(NetworkHandleType, AUTOMATIC) Nm_NetworkHandle;
    /**** End of declarations ****/

    /* Receive the Internal NmChannel structure index from the received ComM NetworkHandle*/
    Nm_NetworkHandle = NM_GET_HANDLE(NetworkHandle);

    if (Nm_NetworkHandle < NM_NUMBER_OF_CHANNELS)
    {
        ComM_Nm_NetworkTimeoutException(NetworkHandle);
    }
}
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"


/*****************************************************************************************************
 * Function name: Nm_PduRxIndication
 * Syntax: FUNC(void, NM_CODE) Nm_PduRxIndication(
 *                                      CONST(NetworkHandleType, AUTOMATIC) NetworkHandle
 *                                     )
 * Description : This is the NM call-back interface to notify that the NM has received a message.
 *               This is called by either CanNm or FrNm. This interface is available depending on the
 *               configuration parameter NM_PDU_RX_INDICATION_ENABLED. It in turn notifies the application
 * Parameter: NetworkHandle - Identification of the NM-channel
 * Return: void
 ****************************************************************************************************/

#if (NM_PDU_RX_INDICATION_ENABLED != STD_OFF)
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(void, NM_CODE) Nm_PduRxIndication(
                                       CONST(NetworkHandleType, AUTOMATIC) NetworkHandle
                                      )
{
    P2CONST(Nm_UserCallbackType,AUTOMATIC,NM_APPL_CONST)  UserCallback;
    VAR(NetworkHandleType, AUTOMATIC) Nm_NetworkHandle;
    /**** End of declarations ****/

    /* Receive the Internal NmChannel structure index from the received ComM NetworkHandle*/
    Nm_NetworkHandle = NM_GET_HANDLE(NetworkHandle);
    UserCallback = &Nm_UserCallbacks;

    if (Nm_NetworkHandle < NM_NUMBER_OF_CHANNELS)
    {
        /* call application call-back */
        if(UserCallback->PduRxIndication != NULL_PTR)
        {
            (*UserCallback->PduRxIndication)(NetworkHandle);
        }
    }
    return;
}
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"
#endif

/*****************************************************************************************************
 * Function name: Nm_StateChangeNotification
 * Syntax: FUNC(void, NM_CODE) Nm_StateChangeNotification(
 *                                              CONST(NetworkHandleType, AUTOMATIC)   nmNetworkHandle,
 *                                              CONST(Nm_StateType, AUTOMATIC)        nmPreviousState,
 *                                              CONST(Nm_StateType, AUTOMATIC)        nmCurrentState
 *                                             )
 * Description: This is the NM call-back interface to notify state changes. This is called by either CanNm
 *              or FrNm. It in turn notifies the application
 * Parameter1: nmNetworkHandle - Identification of the NM-channel
 * Parameter2: nmPreviousState - previous state of NM
 * Parameter3: nmCurrentState  - current state of NM
 * Return: void
 ****************************************************************************************************/

#if (NM_STATE_CHANGE_IND_ENABLED != STD_OFF)
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(void, NM_CODE) Nm_StateChangeNotification(
                                               CONST(NetworkHandleType, AUTOMATIC)   nmNetworkHandle,
                                               CONST(Nm_StateType, AUTOMATIC)        nmPreviousState,
                                               CONST(Nm_StateType, AUTOMATIC)        nmCurrentState
                                              )
{
    P2CONST(Nm_UserCallbackType,AUTOMATIC,NM_APPL_CONST)  UserCallback;
#if (NM_STATE_REPORT_ENABLED != STD_OFF)
    P2CONST(Nm_ConfigType,AUTOMATIC,NM_APPL_CONST)      ConfDataPtr;
#endif
    VAR(NetworkHandleType, AUTOMATIC) Nm_NetworkHandle;
    /**** End of declarations ****/

    /* Receive the Internal NmChannel structure index from the received ComM NetworkHandle*/
    Nm_NetworkHandle = NM_GET_HANDLE(nmNetworkHandle);

    if (Nm_NetworkHandle < NM_NUMBER_OF_CHANNELS)
    {
        /* Since Repeat Message state has many entry points, check has to be done whether the
         * state change call is for entry into Network Mode
         */
        if ((nmCurrentState == NM_STATE_REPEAT_MESSAGE) && (nmPreviousState == NM_STATE_SYNCHRONIZE))
        {
            /* Notify ComM about Network mode */
            ComM_Nm_NetworkMode(nmNetworkHandle);
        }
        else
        {
            /* the transition is either within Network Mode OR it is for non-FrNm node;
             * hence no further notification is made
             */
        }

        UserCallback = &Nm_UserCallbacks;
        /* Update the application about NM state change */
        if (UserCallback->StateChangeInd != NULL_PTR)
        {
            (*UserCallback->StateChangeInd)(nmNetworkHandle, nmPreviousState, nmCurrentState);
        }


        /* Check if NMS report is enabled for the channel */
#if (NM_STATE_REPORT_ENABLED != STD_OFF)

        ConfDataPtr = &Nm_ConfData_cs[Nm_NetworkHandle];

        if (ConfDataPtr->NMSSignal != NM_NMS_REPORT_DISABLED)
        {
            uint8 NMSValue;
            NMSValue = 0xFF;
            if (nmCurrentState == NM_STATE_REPEAT_MESSAGE)
            {
                switch(nmPreviousState)
                {
                    case NM_STATE_BUS_SLEEP:
                    {
                        /* NM in state RepeatMessage (transition from BusSleepMode) */
                        NMSValue = NM_NMS_RM_BSM;
                        break;
                    }

                    case NM_STATE_PREPARE_BUS_SLEEP:
                    {
                        /* NM in state RepeatMessage (transition from PrepareBusSleepMode) */
                        NMSValue = NM_NMS_RM_PBSM;
                        break;
                    }

                    case NM_STATE_READY_SLEEP:
                    {
                        /* NM in state RepeatMessage (transition from ReadySleep) */
                        NMSValue = NM_NMS_RM_RS;
                        break;
                    }

                    case NM_STATE_NORMAL_OPERATION:
                    {
                        /* NM in state RepeatMessage (transition from NormalOperation) */
                        NMSValue = NM_NMS_RM_NO;
                        break;
                    }

                    default:
                        break;

                }

            }
            else if (nmCurrentState == NM_STATE_NORMAL_OPERATION)
            {
                if (nmPreviousState == NM_STATE_REPEAT_MESSAGE)
                {
                    /* NM in state NormalOperation (transition from RepeatMessage) */
                    NMSValue = NM_NMS_NO_RM;
                }
                else if (nmPreviousState == NM_STATE_READY_SLEEP)
                {
                    /* NM in state NormalOperation (transition from ReadySleep) */
                    NMSValue = NM_NMS_NO_RS;

                }
                else
                {

                }

            }
            else
            {

            }
            /* NMS value is within the range defined, hence report the state change */
            if (NMSValue != 0xFF)
            {
                Com_SendSignal(ConfDataPtr->NMSSignal, &NMSValue);

            }
        }
#endif /* #if (NM_STATE_REPORT_ENABLED != STD_OFF) */
    }

    return;
}
#define NM_STOP_SEC_CODE
#include "Nm_MemMap.h"
#endif


/*****************************************************************************************************
 * Function name: Nm_RepeatMessageIndication
 * Syntax: FUNC(void, NM_CODE) Nm_RepeatMessageIndication(CONST(NetworkHandleType, AUTOMATIC) nmNetworkHandle)
 * Description : This is an NM call-back interface to notify that an NM msg is received with Repeat Message
 *               Bit set. This is called by either CanNm or FrNm. This interface is available depending on the
 *               configuration parameter NM_REPEAT_MESSAGE_IND_ENABLED. It in turn notifies the application
 * Parameter: nmNetworkHandle - Identification of the NM-channel
 * Return: void
 ****************************************************************************************************/

#if (NM_REPEAT_MESSAGE_IND_ENABLED != STD_OFF)
#define NM_START_SEC_CODE
#include "Nm_MemMap.h"
FUNC(void, NM_CODE) Nm_RepeatMessageIndication(CONST(NetworkHandleType, AUTOMATIC) nmNetworkHandle)
{
	(void)nmNetworkHandle;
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
* AR40.14.0.0; 0     15.07.2014 KHS4KOR
*   CSCRM00684117	Com4.0: Correct the multiple Inclusion Macro name according to
*    coding rules
*   CSCRM00679941	[ComSrv] activation of PlausibilityCheck "BCT Error"
*   CSCRM00679939	[ComSrv] CDG-SMT identification in BAMF
*   CSCRM00679943	[ComSrv Ar40] ARXML files must using the correct encoding.
*   CSCRM00641074	[ComStd 4.0]: Seperation of ComStd Configuration files for Xcp
*    testing purpose.
*   CSCRM00672759	[ComStd]EcuCValues of ComStd development project shall be use 
*   the correct structure according the Coding Guidelines
*   CSCRM00676217	[ComStd 4.0]: Integrate & Provide sources of all the tasks for
*    ComStd modules for AR40.12.0.0 Release.
*   CSCRM00673977	Integration of COMASSO contributed sources(Q2'2014) - having 
*   Hex neutral changes to upcoming CUBAS release_2014.7
*   CSCRM00684184	EcuCValues change short names according to CodingGuidelines
*   CSCRM00629084	[EthStd][Nm] Handle Version check fo UdpNm with AUTOSAR 
*   Version 4.1.1
*   CSCRM00677304	[Nm Ar40]Optimize OAW Scripts to accelerate generation of 
*   C-Code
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
* AR40.4.0.0; 1     29.06.2012 KNA1COB
*   NM fixes during the BMW config testing
* 
* AR40.4.0.0; 0     25.06.2012 KNA1COB
*   
* 
* $
*********************************************************************************************************
</BASDKey>*/
