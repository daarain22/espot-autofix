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
* $Namespace_:\Comp\ComM$
* $Class_____:C$
* $Name______:ComM$
* $Variant___:AR40.18.0.1$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/
/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "ComM_Priv.h"
/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */
/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* UNSPECIFIED variable definitions */



/* Compatibility Check */
#if(COMM_AR_RELEASE_MAJOR_VERSION != 4)
        #error COMM.H is not compatible with COMM.C
#endif
#if(COMM_AR_RELEASE_MINOR_VERSION != 0)
        #error COMM.H is not compatible with COMM.C
#endif
#if(COMM_AR_RELEASE_REVISION_VERSION != 2)
        #error COMM.H is not compatible with COMM.C
#endif
#define COMM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"

/* UNSPECIFIED variable definitions */

/* MISRA RULE 8.5 VIOLATION: There shall be no definitions of objects or functions in a header file. */

VAR(ComM_GlobalVarType,COMM_VAR) ComM_GlobalStruct;
VAR(ComM_UserVarType,COMM_VAR)  ComM_UserStruct[COMM_NO_OF_USERS];
VAR(ComM_ChannelVarType,COMM_VAR)  ComM_ChannelStruct[COMM_NO_OF_CHANNELS];

#if (COMM_PNC_ENABLED != STD_OFF)

VAR(ComM_PncRamStructType,COMM_VAR) ComM_PncRamStruct[COMM_NO_OF_PNCS];
VAR(boolean,COMM_VAR) ComM_EIRA_RxSigVal[COMM_NO_OF_BUSTYPECH_WITH_PNC][COMM_NO_OF_PNCS];

#if (COMM_PNC_GW_ENABLED == STD_ON)
VAR(boolean,COMM_VAR) ComM_ERA_RxSigVal[COMM_NO_OF_CH_WITH_PNC][COMM_NO_OF_PNCS];
#endif

#define COMM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "ComM_Cfg_MemMap.h"

LOCAL_INLINE FUNC(void,COMM_CODE) ComM_LTranslateInhibitionToUser
                                            (
                                            P2CONST(uint8,COMM_CONST,COMM_APPL_CONST) Users_p,
                                            uint8 numUsers,
                                            ComM_InhibitionType InhibitionType,
                                            boolean Status
                                            );
LOCAL_INLINE FUNC(void,COMM_CODE) ComM_LUpdateInhibitionCounter
                                            (
                                            P2VAR(uint16, AUTOMATIC,COMM_APPL_DATA) InhibitionCounter_u8,
                                            boolean Status
                                            );
#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"

/* ComM_LPncToChannelInterface */
/**************************************************************************************
 * Function name    : ComM_LPncToChannelInterface
 * Syntax           : ComM_LPncToChannelInterface
 *                    (
 *                    VAR(uint8 PncIndex,ComM_PncModeType PncState,ComM_PncModeType PncPreviousState
 *                    )
 * Description      : Interface between PNC and channel state machines.
 * Parameters       : PncIndex : PNC Id
 *                       PncState : Current State of PNC
 *                       PncPreviousState : Previous PNC state
 * Return value     : void
 **************************************************************************************/

FUNC(void,COMM_CODE) ComM_LPncToChannelInterface
                                (
                                uint8 PncIndex,ComM_PncModeType PncState,ComM_PncModeType PncPreviousState
                                )

{
    /* Local variable declaration */
    VAR(uint8,AUTOMATIC) loopCtr_u8;
    VAR(uint8,AUTOMATIC) ChannelId;
    VAR(uint8,AUTOMATIC) numChannels;

    P2VAR(ComM_ChannelVarType, AUTOMATIC, COMM_APPL_DATA) channelRamPtr_ps;
    P2CONST(ComM_PncConfigStruct_t,AUTOMATIC,COMM_APPL_CONST) pncConfigPtr_pcs;
    P2CONST(ComM_ChannelType,AUTOMATIC,COMM_APPL_CONST) channelConfigPtr_pcs;

    /* Local variable initialization */
    pncConfigPtr_pcs = &ComM_PncList[PncIndex];
    numChannels = pncConfigPtr_pcs->NumChannels;

    /* Protect this area, so that multiple PNC's should not interfere with each other */
    SchM_Enter_ComM_PNCNoNest();
    /* For all channels of this PNC, evaluate the number of PNC's requested or released */
    for(loopCtr_u8 = 0; loopCtr_u8 < numChannels ;loopCtr_u8++)
    {
        ChannelId = (pncConfigPtr_pcs->Channels[loopCtr_u8]);

        channelRamPtr_ps = &ComM_ChannelStruct[ChannelId];

        channelConfigPtr_pcs = &ComM_ChanelList[ChannelId];

        /* As the PNC state is PNC_REQUESTED, increment the counter */
        if (PncState == PNC_REQUESTED)
        {
            ++(channelRamPtr_ps->PncRequestCtr_u8);

            /* If PncNmRequest is enabled, for this channel, set NmNetworkRequestStatus so that
             * Network is requested in the channel main function   */
            if(channelConfigPtr_pcs->PncNmRequest != FALSE)
            {
                /* This variable need not be locked with channel lock, as in the channel main function,
                 * this is cleared only if it is set and processed. Hence there cannot be any inconsistencies */
                channelRamPtr_ps->NmNetworkRequestStatus_b = TRUE;
            }
        }

        /* As the PNC has changed from PNC_REQUESTED to PNC_READY_SLEEP state, decrement the counter */
        else if((PncState == PNC_READY_SLEEP) && (PncPreviousState == PNC_REQUESTED))
        {
            if(channelRamPtr_ps->PncRequestCtr_u8 != 0)
            {
                --(channelRamPtr_ps->PncRequestCtr_u8);
            }
            else
            {
                /* Control shouldn't come here.If at all happens, report to DET */
                #if (COMM_DEV_ERROR_DETECT == STD_ON)
                Det_ReportError(COMM_MODULE_ID,COMM_INSTANCE_ID,COMM_PNC_MAINFNC_APIID,COMM_E_CNTR_UNDERFLW);
                return;
                #endif
            }
        }
        else
        {
            /* No affect on the channel state machine */
        }
    }
    SchM_Exit_ComM_PNCNoNest();
}


/* ComM_EIRA_CallBack */
/**************************************************************************************
 * Function name    : ComM_EIRA_CallBack
 * Syntax           : ComM_EIRA_CallBack
 *                    (
 *                    uint8 PncIndex,Com_SignalIdType SignalId
 *                    )
 * Description      : EIRA call back, whenever the value of signal changes
 * Parameters       : PncIndex : PNC Id
 *                       SignalId : Signal Id of EIRA signal
 * Return value     : void
 **************************************************************************************/

FUNC(void,COMM_CODE) ComM_EIRA_CallBack
                            (
                            uint8 PnBusId
                            )
{
    uint8 PncIndex;
    const uint16* row;
    uint16 ComSigId_u16;
    boolean SigValue_b;

    P2VAR(ComM_PncRamStructType, AUTOMATIC, COMM_APPL_DATA) pncRamPtr_ps;

    SchM_Enter_ComM_EIRANoNest();
    row = ComM_EIRA_RxSig[PnBusId];

    for (PncIndex = 0, pncRamPtr_ps = &ComM_PncRamStruct[0]; PncIndex < COMM_NO_OF_PNCS ; PncIndex++,pncRamPtr_ps++)
    {
        ComSigId_u16 = row[PncIndex];

        if(ComSigId_u16 != COMM_COMSIGNAL_INVALID_ID)
        {
            Com_ReceiveSignal(ComSigId_u16,&SigValue_b);

            if(ComM_EIRA_RxSigVal[PnBusId][PncIndex]!= SigValue_b)
            {
                ComM_EIRA_RxSigVal[PnBusId][PncIndex] = SigValue_b;

                if(SigValue_b)
                {
                    ++pncRamPtr_ps->EIRACnt_u8;
                }
                else
                {
                    --pncRamPtr_ps->EIRACnt_u8;
                }
            }
        }
    }
    SchM_Exit_ComM_EIRANoNest();

}


/* ComM_ERA_CallBack */
/**************************************************************************************
 * Function name    : ComM_ERA_CallBack
 * Syntax           : ComM_ERA_CallBack
 *                    (
 *                    uint8 PncIndex,Com_SignalIdType SignalId,uint8 ChannelId
 *                    )
 * Description      : ERA call back, whenever the signal value changes
 * Parameters       : PncIndex : PNC Id
 *                       SignalId : Signal ID of ERA signal
 *                       ChannelId : Id of channel whose ERA value has changed
 * Return value     : void
 **************************************************************************************/

#if (COMM_PNC_GW_ENABLED == STD_ON)

FUNC(void,COMM_CODE) ComM_ERA_CallBack
                            (
                            uint8 PnBusId,ComM_PncGatewayType channelGwType
                            )
{
    uint8 PncIndex;
    boolean SigValue_b;
    uint16 ComSigId_u16;
    const uint16* row;

    P2VAR(ComM_PncRamStructType, AUTOMATIC, COMM_APPL_DATA) pncRamPtr_ps;

    SchM_Enter_ComM_ERANoNest();

    row = ComM_ERA_RxSig[PnBusId];

    for(PncIndex=0, pncRamPtr_ps = &ComM_PncRamStruct[0]; PncIndex < COMM_NO_OF_PNCS; PncIndex++,pncRamPtr_ps++)
    {
        ComSigId_u16 = row[PncIndex];

        if(ComSigId_u16 != COMM_COMSIGNAL_INVALID_ID)
        {
            Com_ReceiveSignal(ComSigId_u16,&SigValue_b);

            if(ComM_ERA_RxSigVal[PnBusId][PncIndex] != SigValue_b)
            {
                ComM_ERA_RxSigVal[PnBusId][PncIndex] = SigValue_b;

                if(SigValue_b)
                {
                    /* ActiveERACnt_u8 and ERACnt_u8 has to be updated and read consistently. But with the below order of implementation,
                     * locks are not required  in the Pnc main function */
                    /* If ActiveERACnt_u8 is updated before ERACnt_u8,then
                     * even though main function interrupts this function, when ActiveERACnt_u8 is updated but ERACnt_u8 is not updated,
                     * state change will not happen and both these updated counters are considered only in the next Pnc main function.
                     * Thus avoiding locks.*/

                    /* If the channel is coordinated actively, then increment the ActiveERACnt_u8 counter */
                    if (channelGwType == COMM_GATEWAY_TYPE_ACTIVE)
                    {
                        ++pncRamPtr_ps->ActiveERACnt_u8;
                    }
                    ++(pncRamPtr_ps->ERACnt_u8);
                }
                else
                {
                    /* ActiveERACnt_u8 and ERACnt_u8 has to be updated and read consistently. But with the below order of implementation,
                     * locks are not required  in the Pnc main function */
                    /* If ActiveERACnt_u8 is updated before ERACnt_u8,then
                     * even though main function interrupts this function, when ActiveERACnt_u8 is updated but ERACnt_u8 is not updated,
                     * state change will not happen and both these updated counters are considered only in the next Pnc main function.
                     * Thus avoiding locks.*/
                    /* If the channel is coordinated actively, then increment the ActiveERACnt_u8 counter */
                    if (channelGwType == COMM_GATEWAY_TYPE_ACTIVE)
                    {
                        --pncRamPtr_ps->ActiveERACnt_u8;
                    }
                    --(pncRamPtr_ps->ERACnt_u8);
                }
            }
        }
    }

    SchM_Exit_ComM_ERANoNest();

}

#endif

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"

#endif


#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"

/* ComM_LgetLeastComMode */
/**************************************************************************************
 * Function name    : ComM_LgetLeastBusSmMode
 * Syntax           : ComM_LgetLeastBusSmMode
 *                    (
 *                    ComM_UserHandleType UserIndex
 *                    )
 * Description      : Internal function to get the least BusSM mode among all channels
 * Parameters       : UserIndex : User Id
 * Return value     : ComM_ModeType : Least busSm mode of all channels
 **************************************************************************************/

FUNC(ComM_ModeType, COMM_CODE) ComM_LgetLeastBusSmMode(ComM_UserHandleType UserIndex)

{

    /* Local variables declaration */

    VAR(ComM_ModeType,AUTOMATIC) leastModeAmongChannels_e;
    P2VAR(ComM_UserVarType, AUTOMATIC, COMM_APPL_DATA) userRamPtr_ps;

    userRamPtr_ps = &ComM_UserStruct[UserIndex];

    if(userRamPtr_ps->numChannelsInNoCom_u8)
    {
        leastModeAmongChannels_e = COMM_NO_COMMUNICATION;
    }
    else if(userRamPtr_ps->numChannelsInSilentCom_u8)
    {
        leastModeAmongChannels_e = COMM_SILENT_COMMUNICATION;
    }
    else
    {
        leastModeAmongChannels_e = COMM_FULL_COMMUNICATION;
    }

    return leastModeAmongChannels_e;
}

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"

/***************************************************************************************************
 * Function name    : ComM_LTranslateInhibitionStatus
 * Syntax           : ComM_LTranslateInhibitionStatus
 *                    (
 *                     NetworkHandleType Channel,ComM_InhibitionType InhibitionType, boolean Status
 *                    )
 * Description      : Local function to translate channels inhibition status to users and PNC's.
 *                    To be called only if the change in inhibition status is valid, as this check is not present
 *                    in the API
 * Parameters       : Channel -> Handle to identify a communication channel
 *                    InhibitionType -> prevent wake up or limit to no com
 *                    Status -> Inhibition requested or released status
 * Return value     : void
 **************************************************************************************************/

#if(COMM_INHIBITION_ENABLED)

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"
FUNC(void, COMM_CODE) ComM_LTranslateInhibitionStatus
                                            (
                                            NetworkHandleType Channel,
                                            ComM_InhibitionType InhibitionType,
                                            boolean Status
                                            )
{
    /* Local variable declaration */

    P2CONST(ComM_ChannelType,AUTOMATIC,COMM_APPL_CONST) channelConfigPtr_pcs;

    #if (COMM_PNC_ENABLED != STD_OFF)
    uint8 numPnc_u8;
    P2CONST(uint8,COMM_CONST,COMM_APPL_CONST) pncs_p;
    #endif
    channelConfigPtr_pcs = &ComM_ChanelList[Channel];

    #if (COMM_PNC_ENABLED != STD_OFF)
    pncs_p = channelConfigPtr_pcs->Pncs_p;
    #endif
    /* For all users and PNC's of channel update inhibition counter depending on the inhibition type and requested status */

    /* IMP : API is called only if the change in inhibition status is valid */

    /* Depending on the inhibition type and requested status update inhibition counter
     * 1. For all direct users of channel
     * 2. For all PNC's of channel
     * 3. For all users assigned to PNC of channel */

    /* 1. For all direct users of the channel */
    ComM_LTranslateInhibitionToUser(channelConfigPtr_pcs->DirectUsers_p,channelConfigPtr_pcs->numDirectUsers_u8, InhibitionType,Status);

        #if(COMM_PNC_ENABLED != STD_OFF)

        /* If PNC is enabled, update inhibition counter for all PNC's of the channel */

        for(numPnc_u8 = C_ZERO; numPnc_u8 < channelConfigPtr_pcs->numPncs_u8; ++numPnc_u8)
        {
        uint8 pncId_u8;
        P2VAR(ComM_PncRamStructType, AUTOMATIC, COMM_APPL_DATA) pncRamPtr_ps;
            P2CONST(ComM_PncConfigStruct_t,AUTOMATIC,COMM_APPL_CONST) pncConfigPtr_pcs;
            pncId_u8 = pncs_p[numPnc_u8];
            pncRamPtr_ps = &ComM_PncRamStruct[pncId_u8];
            pncConfigPtr_pcs = &ComM_PncList[pncId_u8];
            /* Depending on the inhibition status type update respective counter */
            if(InhibitionType == COMM_PREVENTWAKEUP)
            {
            ComM_LUpdateInhibitionCounter(&(pncRamPtr_ps->WakeUpInhibitionCtr_u16),Status);
            }
            else
            {
            ComM_LUpdateInhibitionCounter(&(pncRamPtr_ps->LimitToNoComCtr_u16),Status);
                }

        // 3. For all users assigned to PNC of channel
        ComM_LTranslateInhibitionToUser(pncConfigPtr_pcs->Users_p,pncConfigPtr_pcs->NumUsers_u8,InhibitionType,Status);

        }
        #endif
    }

/****************************************************************************************************************
 * Function name    : ComM_LTranslateInhibitionToUser
 * Syntax           : ComM_LTranslateInhibitionToUser
 *                    (
 *                     P2CONST(uint8,COMM_CONST,COMM_APPL_CONST) Users_p,ComM_InhibitionType InhibitionType,
 *                     boolean Status,uint8 numUsers
 *                    )
 * Description      : Local function to translate channel's inhibition status to users.
 * Parameters       : Users_p -> Pointer to users of channel or PNC to which inhibition status has to be translated
 *                    numUsers -> Number of users of channel or PNC to which inhibition status has to be translated
 *                    InhibitionType -> prevent wake up or limit to no com
 *                    Status -> Inhibition requested or released status
 * Return value     : void
 ****************************************************************************************************************/
LOCAL_INLINE FUNC(void,COMM_CODE) ComM_LTranslateInhibitionToUser
                                            (
                                            P2CONST(uint8,COMM_CONST,COMM_APPL_CONST) Users_p,
                                            uint8 numUsers,
                                            ComM_InhibitionType InhibitionType,
                                            boolean Status
                                            )
    {
    uint8 loopCounter_u8;
    uint8 userId_u8;
    P2VAR(ComM_UserVarType, AUTOMATIC, COMM_APPL_DATA) userRamPtr_ps;
    for(loopCounter_u8 = C_ZERO; loopCounter_u8 < numUsers; ++loopCounter_u8)
        {
        userId_u8 = Users_p[loopCounter_u8];
            userRamPtr_ps = &ComM_UserStruct[userId_u8];
            if(InhibitionType == COMM_PREVENTWAKEUP)
            {
            ComM_LUpdateInhibitionCounter(&(userRamPtr_ps->WakeUpInhibitionCtr_u16),Status);
            }
            else
            {
            ComM_LUpdateInhibitionCounter(&(userRamPtr_ps->LimitToNoComCtr_u16),Status);
            }
        }
        /* If PNC is enabled, update inhibition counter for all PNC's of the channel as well */
            }

/****************************************************************************************************************
 * Function name    : ComM_LUpdateInhibitionCounter
 * Syntax           : ComM_LUpdateInhibitionCounter
 *                    (
 *                     P2VAR(uint8, AUTOMATIC,COMM_APPL_DATA) InhibitionCounter_u8,
 *                     boolean Status
 *                    )
 * Description      : Local function to update inhibition counter depending on status.
 * Parameters       : InhibitionCounter_u8 -> Pointer to inhibition counter to be updated
 *                    Status -> Inhibition requested or released status
 * Return value     : void
 ****************************************************************************************************************/
LOCAL_INLINE FUNC(void,COMM_CODE) ComM_LUpdateInhibitionCounter
                                            (
                                            P2VAR(uint16, AUTOMATIC,COMM_APPL_DATA) InhibitionCounter_u8,
                                            boolean Status
                                            )
            {
    if(Status)
                {
        ++(*InhibitionCounter_u8);
                }
                else
                {
        --(*InhibitionCounter_u8);
                }
            }

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"
#endif
/***************************************************************************************************
 * Function name    : ComM_LUpdateChannelModes
 * Syntax           : ComM_LUpdateChannelModes
 *                    (
 *                     NetworkHandleType Channel,ComM_ModeType PreviousMode, ComM_ModeType CurrentMode
 *                    )
 * Description      : Internal function to update channel mode counters for a user
 *                    This function is called within channel lock, so consistency is taken care
 * Parameters       : Channel -> Handle to identify a communication channel
 *                    PreviousMode -> Previous mode of the channel
 *                    CurrentMode -> Changed mode of the channel
 * Return value     : void
 **************************************************************************************************/
#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"

FUNC(void, COMM_CODE) ComM_LUpdateChannelModes(NetworkHandleType Channel,
                                ComM_ModeType PreviousMode, ComM_ModeType CurrentMode)
{
    /* Local variable declaration */
    uint8 numUsers_u8;
    uint8 userId_u8;
    P2CONST(ComM_ChannelType,AUTOMATIC,COMM_APPL_CONST) channelConfigPtr_pcs;

    P2VAR(ComM_UserVarType, AUTOMATIC, COMM_APPL_DATA) userRamPtr_ps;
    P2CONST(uint8,COMM_CONST,COMM_APPL_CONST) allUsers_p;

    #if(COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF)
    P2CONST(ComM_UsersType,AUTOMATIC,COMM_APPL_CONST) userConfigPtr_pcs;
    #endif

    channelConfigPtr_pcs = &ComM_ChanelList[Channel];
    allUsers_p = channelConfigPtr_pcs->AllUsers_p;

    if(PreviousMode != CurrentMode)
    {
        for(numUsers_u8= C_ZERO; numUsers_u8 < channelConfigPtr_pcs->numAllUsers_u8; ++numUsers_u8)
        {
            SchM_Enter_ComM_Channel();
            userId_u8 = allUsers_p[numUsers_u8];
            userRamPtr_ps = &ComM_UserStruct[userId_u8];

            #if(COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF)
            userConfigPtr_pcs = &ComM_UserList[userId_u8];
            #endif

            /* Depending on previous mode, decrement respective counter */
            switch(PreviousMode)
            {
                case COMM_NO_COMMUNICATION : --(userRamPtr_ps->numChannelsInNoCom_u8);
                    break;
                case COMM_FULL_COMMUNICATION: --(userRamPtr_ps->numChannelsInFullCom_u8);
                    break;
                case COMM_SILENT_COMMUNICATION: --(userRamPtr_ps->numChannelsInSilentCom_u8);
                    break;
                default:
                    break;
            }

            /* Depending on current mode, increment respective counter */
            switch(CurrentMode)
            {
                case COMM_NO_COMMUNICATION : ++(userRamPtr_ps->numChannelsInNoCom_u8);
                    break;
                case COMM_FULL_COMMUNICATION: ++(userRamPtr_ps->numChannelsInFullCom_u8);
                    break;
                case COMM_SILENT_COMMUNICATION: ++(userRamPtr_ps->numChannelsInSilentCom_u8);
                    break;
                default:
                    break;
            }

            #if(COMM_LIMIT_TO_NOCOM_ENABLED != STD_OFF)
            /* If limit to no com is enabled and all channels of the user are in NO_COMMUNICATION,
             * clear the user request */
            if((userRamPtr_ps->LimitToNoComCtr_u16 > C_ZERO) &&
                    ((userRamPtr_ps->numChannelsInNoCom_u8) == (userConfigPtr_pcs->NumAllChannels_u8)))
            {
                userRamPtr_ps->RequestedUserMode_t = COMM_NO_COMMUNICATION;
            }
            #endif

            #if(COMM_RTE_SUPPORT != STD_OFF)
            // Notify RTE if the least ComMode of the user changes
            ComM_LRteNotifyLowestComMode(userId_u8);
            #endif
            SchM_Exit_ComM_Channel();
        }
    }
}


#if (COMM_RTE_SUPPORT != STD_OFF)

/* ComM_LRteNotifyLowestComMode */
/**************************************************************************************
 * Function name    : ComM_LRteNotifyLowestComMode
 * Syntax           : ComM_LRteNotifyLowestComMode
 *                    (
 *                     ComM_UserHandleType UserIndex
 *                    )
 * Description      : Internal function to notify the lowest com mode of user to RTE
 * Parameters       : UserIndex : User Id
 * Return value     : void
 **************************************************************************************/

FUNC( void, COMM_CODE) ComM_LRteNotifyLowestComMode
                                                (
                                                    ComM_UserHandleType UserIndex
                                                )
{

    ComM_ModeType lowestUserMode;
    P2VAR(ComM_UserVarType, AUTOMATIC, COMM_APPL_DATA) userRamPtr_ps;

    userRamPtr_ps = &ComM_UserStruct[UserIndex];

    lowestUserMode = ComM_LgetLeastBusSmMode(UserIndex);

    /* Notify the lowest mode to RTE only if there is a change in the mode w.r.t the
     * previously indicated mode */

    if(userRamPtr_ps->IndicatedUserMode_t != lowestUserMode)
    {
        userRamPtr_ps->IndicatedUserMode_t = lowestUserMode;
        ComM_Rte_Switch_UM_CurrentMode (UserIndex,lowestUserMode);
    }

}

#endif

#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"
/***************************************************************************************************
 * Function name    : ComM_Nm_TransmissionFailure
 * Syntax           : ComM_Nm_TransmissionFailure
 *                    (
 *                     NetworkHandleType Channel
 *                    )
 * Description      : Indicates that NM message transmission has failed
 * Parameters       : Channel -> Handle to identify a communication channel
 * Return value     : void
 **************************************************************************************************/

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"
FUNC(void, COMM_CODE)ComM_Nm_TransmissionFailure
(
  VAR(NetworkHandleType,AUTOMATIC) Channel
)
{
    (void)(Channel);
}
#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"


/*****************************************************************************************************
 * Function name    : ComM_Nm_NetworkTimeoutException
 * Syntax           : ComM_Nm_NetworkTimeoutException
 *                    (
 *                    NetworkHandleType Channel
 *                    )
 * Description      : Indicates that NM-Timeout time has expired when Network is still not released
 * Parameters       : Channel -> Handle to identify a communication channel
 * Return value     : void
 ****************************************************************************************************/

#define COMM_START_SEC_CODE
#include "ComM_Cfg_MemMap.h"
FUNC(void, COMM_CODE) ComM_Nm_NetworkTimeoutException
(
  VAR(NetworkHandleType,AUTOMATIC) Channel
)
{
    (void)(Channel);
}
#define COMM_STOP_SEC_CODE
#include "ComM_Cfg_MemMap.h"


/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.1; 0     11.09.2015 BSH4KOR
*   CSCRM00707993	[ComM 40] :Bus wake up inhibition
* 
* AR40.18.0.0; 1     28.07.2015 BSH4KOR
*   CSCRM00782239	[ComStd][ComM]Coding Guideline cleanup
*   CSCRM00881938	[ComStd][ComM]BASDKey updates in ComStd Modules
*   CSCRM00882013	[CUBAS] [ComStd, AR4.0][ComM] Removal of PARAM_UNUSED macros
*   CSCRM00893937	[ComStd] Rename Warning message according name change in 
*   BCT-Version
*   CSCRM00894654	[ComM 4.0] ComM and Com compatibility
*   CSCRM00770429	[ComM 40] : a readable software version number to be provided 
*   in all import header files.
*   CSCRM00902183	[ComStd] Update latest available SysDescImporter scripts in 
*   AR40.18.0.0 major release
*   CSCRM00938201	[CUBAS] [ComStd, AR4.0] activities to make a full incremental 
*   build behaviour possible with BCT processing
*   CSCRM00958601	[ComM 40] Solve compiler warnings
*   CSCRM00782239;CSCRM00881938;CSCRM00882013;CSCRM00893937;CSCRM00894654;CSCRM0
*   0770429;CSCRM00902183;CSCRM00938201;CSCRM00958601
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00782239;CSCRM00881938;CSCRM00882013;CSCRM00893937;CSCRM00894654;CSCRM0
*   0770429;CSCRM00902183;CSCRM00938201
* 
* AR40.17.2.0; 0     15.06.2015 BSH4KOR
*   CSCRM00783223;CSCRM00878615;CSCRM00874884;CSCRM00880573
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00874858;CSCRM00857403
* 
* AR40.16.2.0; 0     13.03.2015 BSH4KOR
*   CSCRM00707991	[ComM 4.0] Pnc issue
*   CSCRM00754309	[ComM 4.0] PN Statemachine redesign
*   CSCRM00788987	[ComStd] [ComM] Porting of all the changes from AR40.16.0.1 to
*    AR40.16.2.0
*   CSCRM00782942	[COM - COMM 40] serialization after preperae action
* 
* AR40.16.0.0; 0     07.01.2015 KHS4KOR
*   CSCRM00757346	[CUBAS][iSolar] incomplete AR Schema name
*   CSCRM00755048	[ComStd]AEEE-Pro 2014.2.0 tool compatibility changes required 
*   in ComStd modules
*   CSCRM00758948	[ComStd]: Data output declaration in BAMF
*   CSCRM00765626	[ComM 40] : ComM redesign review points
*   CSCRM00723808	[ComStd]NISSAN XHk2: VC: CAN bus off detection
* 
* AR40.15.2.0; 1     08.12.2014 BSH4KOR
*   CSCRM00741946	[COM AR40]Support of SignalGroup gateway
* 
* AR40.15.2.0; 0     02.12.2014 BSH4KOR
*   CSCRM00676737	[ComM] Support NmVariant=PASSIVE
*   CSCRM00719790	[ComStd Ar40] xxxSm shall not call ComM_BusSM_ModeIndication 
*   during init.
*   CSCRM00708619	[ComM 40] : Redesign of channel state machine
*   CSCRM00733715	[ComM 40] : Redesign of channel state machine
* 
* AR40.14.2.0; 0     15.09.2014 BSH4KOR
*   CSCRM00707828	[ComM4.0] Code Generation problem due to error in 
*   ComM_BswMD_EcucValues.arxml
*   CSCRM00696368	[ComM40]: Communication limitation feature has to be disabled
* 
* $
*********************************************************************************************************
</BASDKey>*/


