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
* $Namespace_:\Comp\CanIf$
* $Class_____:C$
* $Name______:CanIf_Transceiver$
* $Variant___:AR40.18.0.0$
* $Revision__:0$
**********************************************************************************************************************
</BASDKey>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "CanIf_Priv.h"

#if CANIF_TRCV_DRV_CFG!=STD_OFF
#include "CanTrcv.h"
#endif


/*
 ***************************************************************************************************
 * used functions
 ***************************************************************************************************
 */

/************************************************************************************************************/
/* Function name    :  CanIf_SetTrcvMode                                                             */
/* Syntax           :  FUNC(Std_ReturnType, CANIF_CODE) CanIf_SetTrcvMode(
                                                 VAR(uint8, AUTOMATIC) TransceiverId,
                                                 VAR(CanTrcv_TrcvModeType, AUTOMATIC) TransceiverMode
                                                                         )
                                                                                                            */
/* Description      :  This service changes the operation mode of the transceiver, via calling the corresponding CAN Transceiver Driver service.                            */
/* Parameter        :  TransceiverId, TransceiverMode                                                          */
/* Return value     :  E_OK, E_NOT_OK                                                                       */
/************************************************************************************************************/

//This is mandatory function to be provided as per Autosar
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(Std_ReturnType, CANIF_CODE) CanIf_SetTrcvMode(
                                                 VAR(uint8, AUTOMATIC) TransceiverId,
                                                 VAR(CanTrcv_TrcvModeType, AUTOMATIC) TransceiverMode
                                                   )
{
    /*Return value*/
    VAR(Std_ReturnType, AUTOMATIC) RetValOfFuncs_ui;

#if CANIF_TRCV_DRV_CFG!=STD_OFF
    /*Flag to check invalidity of TransceiverId*/
    VAR(boolean, AUTOMATIC) TrcvId_Found;

    /*Loop variable*/
    VAR(uint8_least, AUTOMATIC) Loop_Var_ui;
#endif

    /* Initialize the return value to E_OK. This is to comply with autosar. CanIf_SetTrcvMode() is a mandatory API
    * So if no transceivers are configured, then return E_OK always*/
    RetValOfFuncs_ui = E_OK;

#if CANIF_TRCV_DRV_CFG!=STD_OFF
    /* Initialize the TransceiverId flag to FALSE, to indicate valid TransceiverId not found yet*/
    TrcvId_Found = FALSE;

    /* Initialize the loop variable*/
    Loop_Var_ui = 0;
#endif

    /*This is comply to autosar. CanIf_SetTrcvMode() is a mandatory API, so only functionality is disabled
     * when no transceivers are configured*/
    #if CANIF_TRCV_DRV_CFG!=STD_OFF

    /*Report to DET if CanIF was not initialized and exit the function*/
    CANIF_DET_REPORT_ERROR_NOK((FALSE == CanIf_Init_Flag), CANIF_SET_TRCV_MODE_SID, CANIF_E_UNINIT)

    /*Check if the TransceiverId indicates 'default TransceiverId'*/
    if(TransceiverId == 255)
    {
        /*Return E_OK, since this is a default Trcv Id for the CanSM networks
         * (with no transceiver mapped to it), calling of CanTrcv APIs is not applicable*/
        return E_OK;

    }

    /*The following part of the code is required to be executed only if the DET is enabled.
     * This is only required if the caller of this function is other than CanSM, required for the
     * DET check to ensure correct TransceiverId.*/

    #if (CANIF_DEV_ERROR_DETECT != STD_OFF)

    /*Search through the Trcv LUT if TransceiverId is other than 255*/
    else
    {
        /*Loop through each entry in the Trcv LUT*/
        for(Loop_Var_ui = 0; Loop_Var_ui < CANIF_NUM_TRANSCEIVERS; Loop_Var_ui++)
        {
            /*If a match for TransceiverId is found...*/
            if(CanIf_Trcv_LUT[Loop_Var_ui] == TransceiverId)
            {
                /*Set TransceiverId flag to TRUE*/
                TrcvId_Found = TRUE;

                /*Stop searching*/
                break;
            }

        }

    }

    #endif


    /*Report to DET if Transceiver Id is invalid and exit the function*/
    CANIF_DET_REPORT_ERROR_NOK((TrcvId_Found == FALSE), CANIF_SET_TRCV_MODE_SID, CANIF_E_PARAM_TRCV)

    /*Report to DET if invalid TransceiverMode ie other than STANDBY, NORMAL, SLEEP 0,1,2*/
    CANIF_DET_REPORT_ERROR_NOK(((TransceiverMode!=CANTRCV_TRCVMODE_NORMAL)&&(TransceiverMode!=CANTRCV_TRCVMODE_SLEEP)&&(TransceiverMode!=CANTRCV_TRCVMODE_STANDBY)), CANIF_SET_TRCV_MODE_SID, CANIF_E_PARAM_TRCVMODE)

    /*Call the Transceiver driver function CanTrcv_SetOpMode() */
    RetValOfFuncs_ui = CanTrcv_SetOpMode(TransceiverId,TransceiverMode);

    #else
    (void)TransceiverId;
    (void)TransceiverMode;
    #endif

    return (RetValOfFuncs_ui);

}/*End of CanIf_SetTrcvMode()*/


#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"

/********************************************************************************************************************/
/* Function name    :  CanIf_GetTrcvMode                                                                     */
/* Syntax           :  FUNC(Std_ReturnType, CANIF_CODE) CanIf_GetTrcvMode(
                                       P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANIF_APPL_DATA) TransceiverModePtr,
                                       VAR(uint8, AUTOMATIC) TransceiverId
                                                                         )
                                                                                                                    */
/* Description      :  This API returns actual state of CAN Transceiver Driver.                                     */
/* Parameter        :  TransceiverModePtr, TransceiverId                                                               */
/* Return value     :  E_OK, E_NOT_OK                                                                               */
/********************************************************************************************************************/

//This is mandatory function to be provided as per Autosar

#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"

FUNC(Std_ReturnType, CANIF_CODE) CanIf_GetTrcvMode(
                                       P2VAR(CanTrcv_TrcvModeType, AUTOMATIC, CANIF_APPL_DATA) TransceiverModePtr,
                                       VAR(uint8, AUTOMATIC) TransceiverId
                                                  )

{
    /*Return value*/
    VAR(Std_ReturnType, AUTOMATIC) RetValOfFuncs_ui;

#if CANIF_TRCV_DRV_CFG!=STD_OFF
    /*Flag to check invalidity of TransceiverId*/
    VAR(boolean, AUTOMATIC) TrcvId_Found;

    /*Loop variable*/
    VAR(uint8_least, AUTOMATIC) Loop_Var_ui;
#endif

    TransceiverModePtr = TransceiverModePtr; /* MISRA WARNING 3673 */


    /* Initialize the return value to E_OK. This is to comply with autosar. CanIf_GetTrcvMode() is a mandatory API
     * So if no transceivers are configured, then return E_OK always*/
    RetValOfFuncs_ui = E_OK;

#if CANIF_TRCV_DRV_CFG!=STD_OFF
    /* Initialize the TransceiverId flag to FALSE, to indicate valid TransceiverId not found yet*/
    TrcvId_Found = FALSE;

    /* Initialize the loop variable*/
    Loop_Var_ui = 0;
#endif

    /*This is comply to autosar. CanIf_GetTrcvMode() is a mandatory API, so only functionality is disabled
    * when no transceivers are configured*/
    #if CANIF_TRCV_DRV_CFG!=STD_OFF

    /*Report to DET if CanIF was not initialized and exit the function*/
    CANIF_DET_REPORT_ERROR_NOK((FALSE == CanIf_Init_Flag), CANIF_GET_TRCV_MODE_SID, CANIF_E_UNINIT)

    /*Check if the TransceiverId indicates 'default TransceiverId'*/
    if(TransceiverId == 255)
    {
        /*Return E_OK, since this is a default Trcv Id for the CanSM networks
         * (with no transceiver mapped to it), calling of CanTrcv APIs is not applicable*/
        return E_OK;

    }


    /*The following part of the code is required to be executed only if the DET is enabled.
     * This is only required if the caller of this function is other than CanSM, required for the
     * DET check to ensure correct TransceiverId.*/

    #if (CANIF_DEV_ERROR_DETECT != STD_OFF)

    /*Search through the Trcv LUT if TransceiverId is other than 255*/
    else
    {
        /*Loop through each entry in the Trcv LUT*/
        for(Loop_Var_ui = 0; Loop_Var_ui < CANIF_NUM_TRANSCEIVERS; Loop_Var_ui++)
        {
            /*If a match for TransceiverId is found...*/
            if(CanIf_Trcv_LUT[Loop_Var_ui] == TransceiverId)
            {
                /*Set TransceiverId flag to TRUE*/
                TrcvId_Found = TRUE;

                /*Stop searching*/
                break;
            }

        }

    }
    #endif


    /*Report to DET if Transceiver Id is invalid and exit the function*/
    CANIF_DET_REPORT_ERROR_NOK((TrcvId_Found == FALSE), CANIF_GET_TRCV_MODE_SID, CANIF_E_PARAM_TRCV)

    /*Report to DET if invalid TransceiverModePtr ie if a NULL pointer*/
    CANIF_DET_REPORT_ERROR_NOK((TransceiverModePtr== NULL_PTR), CANIF_GET_TRCV_MODE_SID, CANIF_E_PARAM_POINTER)

    /*Get the mode of the Transceiver */
    RetValOfFuncs_ui =CanTrcv_GetOpMode(TransceiverId, TransceiverModePtr);
	#else
    (void)TransceiverModePtr;
    (void)TransceiverId;
	#endif
    return (RetValOfFuncs_ui);

}/*CanIf_GetTrcvMode() ends*/

#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"


/****************************************************************************************************************/
/* Function name    :  CanIf_GetTrcvWakeupReason                                                                */
/* Syntax           :  FUNC(Std_ReturnType, CANIF_CODE) CanIf_GetTrcvWakeupReason(
                                 VAR(uint8, AUTOMATIC) TransceiverId,
                                 P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANIF_APPL_DATA) TrcvWuReasonPtr)
                                                                                                                */
/* Description      :  This API returns the reason for the wake up that the CAN transceiver has detected.       */
/* Parameter        :  TransceiverId, TrcvWuReasonPtr                                                              */
/* Return value     :  E_OK, E_NOT_OK                                                                           */
/****************************************************************************************************************/



#if CANIF_TRCV_DRV_CFG!=STD_OFF
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(Std_ReturnType, CANIF_CODE) CanIf_GetTrcvWakeupReason(
                                 VAR(uint8, AUTOMATIC) TransceiverId,
                                 P2VAR(CanTrcv_TrcvWakeupReasonType, AUTOMATIC, CANIF_APPL_DATA) TrcvWuReasonPtr
                                                          )
{
        /*Return value*/
        VAR(Std_ReturnType, AUTOMATIC) RetValOfFuncs_ui;

        /*Flag to check invalidity of TransceiverId*/
        VAR(boolean, AUTOMATIC) TrcvId_Found;

        /*Loop variable*/
        VAR(uint8_least, AUTOMATIC) Loop_Var_ui;

        /* Initialize the return value */
        RetValOfFuncs_ui = E_NOT_OK;

        /* Initialize the TransceiverId flag to FALSE, to indicate valid TransceiverId not found yet*/
        TrcvId_Found = FALSE;

        /* Initialize the loop variable*/
        Loop_Var_ui = 0;

        /*Report to DET if CanIF was not initialised and exit the function*/
        CANIF_DET_REPORT_ERROR_NOK((FALSE == CanIf_Init_Flag), CANIF_GET_TRCV_WUMODE_REASON_SID, CANIF_E_UNINIT)


        /*Check if the TransceiverId indicates 'default TransceiverId'*/
        if(TransceiverId == 255)
        {
            /*Return E_OK, since this is a default Trcv Id for the CanSM networks
             * (with no transceiver mapped to it), calling of CanTrcv APIs is not applicable*/
            return E_OK;

        }

        /*The following part of the code is required to be executed only if the DET is enabled.
         * This is only required if the caller of this function is other than CanSM, required for the
         * DET check to ensure correct TransceiverId.*/

        #if (CANIF_DEV_ERROR_DETECT != STD_OFF)

        /*Search through the Trcv LUT if TransceiverId is other than 255*/
        else
        {
            /*Loop through each entry in the Trcv LUT*/
            for(Loop_Var_ui = 0; Loop_Var_ui < CANIF_NUM_TRANSCEIVERS; Loop_Var_ui++)
            {
                /*If a match for TransceiverId is found...*/
                if(CanIf_Trcv_LUT[Loop_Var_ui] == TransceiverId)
                {
                    /*Set TransceiverId flag to TRUE*/
                    TrcvId_Found = TRUE;

                    /*Stop searching*/
                    break;
                }

            }

        }

        #endif


        /*Report to DET if Transceiver Id is invalid and exit the function*/
        CANIF_DET_REPORT_ERROR_NOK((TrcvId_Found == FALSE), CANIF_GET_TRCV_WUMODE_REASON_SID, CANIF_E_PARAM_TRCV)

        /*Report to DET if invalid TransceiverModePtr ie if a NULL pointer*/
        CANIF_DET_REPORT_ERROR_NOK((TrcvWuReasonPtr== NULL_PTR), CANIF_GET_TRCV_WUMODE_REASON_SID, CANIF_E_PARAM_POINTER)

        /*Get the wakeup reason for the Transceiver */
        RetValOfFuncs_ui =CanTrcv_GetBusWuReason(TransceiverId, TrcvWuReasonPtr);

    return (RetValOfFuncs_ui);

}/*CanIf_GetTrcvWakeupReason() ends*/
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif


/****************************************************************************************************************/
/* Function name    :  CanIf_SetTrcvWakeupMode                                                           */
/* Syntax           :  FUNC(Std_ReturnType, CANIF_CODE) CanIf_SetTrcvWakeupMode(
                                                        VAR(uint8, AUTOMATIC) TransceiverId,
                                                        VAR(CanTrcv_TrcvWakeupModeType, AUTOMATIC) TrcvWakeupMode)
                                                                                                                */
/* Description      :  This API enables, disables and clears the notification for wakeup events
                       on the addressed network.                                                                */
/* Parameter        :  TransceiverId, TrcvWakeupMode                                                               */
/* Return value     :  E_OK, E_NOT_OK                                                                           */
/****************************************************************************************************************/

#if CANIF_TRCV_DRV_CFG!=STD_OFF
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(Std_ReturnType, CANIF_CODE) CanIf_SetTrcvWakeupMode(
                                            VAR(uint8, AUTOMATIC) TransceiverId,
                                            VAR(CanTrcv_TrcvWakeupModeType, AUTOMATIC) TrcvWakeupMode
                                            )
{
    /*Return value*/
    VAR(Std_ReturnType, AUTOMATIC) RetValOfFuncs_ui;

    /*Flag to check invalidity of TransceiverId*/
    VAR(boolean, AUTOMATIC) TrcvId_Found;

    /*Loop variable*/
    VAR(uint8_least, AUTOMATIC) Loop_Var_ui;

    /* Initialize the return value */
    RetValOfFuncs_ui = E_NOT_OK;

    /* Initialize the TransceiverId flag to FALSE, to indicate valid TransceiverId not found yet*/
    TrcvId_Found = FALSE;

    /* Initialize the loop variable*/
    Loop_Var_ui = 0;

    /*Report to DET if CanIF was not initialised and exit the function*/
    CANIF_DET_REPORT_ERROR_NOK((FALSE == CanIf_Init_Flag), CANIF_SET_TRCV_WAKEUPMODE_SID, CANIF_E_UNINIT)

    /*Check if the TransceiverId indicates 'default TransceiverId'*/
    if(TransceiverId == 255)
    {
        /*Return E_OK, since this is a default Trcv Id for the CanSM networks
         * (with no transceiver mapped to it), calling of CanTrcv APIs is not applicable*/
        return E_OK;

    }

    /*The following part of the code is required to be executed only if the DET is enabled.
     * This is only required if the caller of this function is other than CanSM, required for the
     * DET check to ensure correct TransceiverId.*/

    #if (CANIF_DEV_ERROR_DETECT != STD_OFF)

    /*Search through the Trcv LUT if TransceiverId is other than 255*/
    else
    {
        /*Loop through each entry in the Trcv LUT*/
        for(Loop_Var_ui = 0; Loop_Var_ui < CANIF_NUM_TRANSCEIVERS; Loop_Var_ui++)
        {
            /*If a match for TransceiverId is found...*/
            if(CanIf_Trcv_LUT[Loop_Var_ui] == TransceiverId)
            {
                /*Set TransceiverId flag to TRUE*/
                TrcvId_Found = TRUE;

                /*Stop searching*/
                break;
            }

        }

    }
    #endif

    /*Report to DET if Transceiver Id is invalid and exit the function*/
    CANIF_DET_REPORT_ERROR_NOK((TrcvId_Found == FALSE), CANIF_SET_TRCV_WAKEUPMODE_SID, CANIF_E_PARAM_TRCV)

    /*Report to DET if invalid TrcvWakeupMode ie other than ENABLE, DISABLE, CLEAR*/
    CANIF_DET_REPORT_ERROR_NOK(((TrcvWakeupMode!=CANTRCV_WUMODE_ENABLE)&&(TrcvWakeupMode!=CANTRCV_WUMODE_DISABLE)&&(TrcvWakeupMode!=CANTRCV_WUMODE_CLEAR)), CANIF_SET_TRCV_WAKEUPMODE_SID, CANIF_E_PARAM_TRCVWAKEUPMODE)



    /* Enables, disables or clears wake-up events of the Transceiver according to TrcvWakeupMode*/
    RetValOfFuncs_ui =CanTrcv_SetWakeupMode(TransceiverId, TrcvWakeupMode);

    return (RetValOfFuncs_ui);

}/*CanIf_SetTrcvWakeupMode() ends*/
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif



/****************************************************************************************************************/
/* Function name    :  CanIf_TrcvModeIndication                                                                 */
/* Syntax           :  FUNC(void, CANIF_CODE) CanIf_TrcvModeIndication(
                                              VAR(uint8,AUTOMATIC) Transceiver,
                                              VAR(CanTrcv_TrcvModeType,AUTOMATIC) TransceiverMode
                                                                       )

                                                                                                                */
/* Description      :  This service indicates a transceiver state transition referring to the corresponding CAN transceiver.
                       This is callback function.                                                                                         */
/* Parameter        :  Transceiver, TransceiverMode                                                               */
/* Return value     :  void                                                                           */
/****************************************************************************************************************/

#if(CANIF_TRCV_DRV_CFG!=STD_OFF)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_TrcvModeIndication(
                                            VAR(uint8,AUTOMATIC) Transceiver,
                                            VAR(CanTrcv_TrcvModeType,AUTOMATIC) TransceiverMode
                                               )
{
    /*Flag to check invalidity of TransceiverId*/
    VAR(boolean, AUTOMATIC) TrcvId_Found;

    /*Loop variable*/
    VAR(uint8_least, AUTOMATIC) Loop_Var_ui;

    /* Initialize the TransceiverId flag to FALSE, to indicate valid TransceiverId not found yet*/
    TrcvId_Found = FALSE;

    /* Initialize the loop variable*/
    Loop_Var_ui = 0;

    /* If CAN Interface is uninitialized, report to DET and exit the function */
    CANIF_DET_REPORT_ERROR((FALSE == CanIf_Init_Flag), CANIF_TRCVMODEINDICATION_SID, CANIF_E_UNINIT)

    /*Check if the TransceiverId indicates 'default TransceiverId'*/
    if(Transceiver == 255)
    {
        /*Return, since this is a default Trcv Id for the CanSM networks
         * (with no transceiver mapped to it), calling of <User_TransceiverModeIndication> is not applicable*/
        return;

    }

    /*The following part of the code is required to be executed only if the DET is enabled.
     * This is only required if the caller of this function is other than CanSM, required for the
     * DET check to ensure correct TransceiverId.*/

    #if (CANIF_DEV_ERROR_DETECT != STD_OFF)

    /*Search through the Trcv LUT if TransceiverId is other than 255*/
    else
    {
        /*Loop through each entry in the Trcv LUT*/
        for(Loop_Var_ui = 0; Loop_Var_ui < CANIF_NUM_TRANSCEIVERS; Loop_Var_ui++)
        {
            /*If a match for TransceiverId is found...*/
            if(CanIf_Trcv_LUT[Loop_Var_ui] == Transceiver)
            {
                /*Set TransceiverId flag to TRUE*/
                TrcvId_Found = TRUE;

                /*Stop searching*/
                break;
            }

        }

    }
    #endif


    /*Report to DET if Transceiver Id is invalid and exit the function*/
    CANIF_DET_REPORT_ERROR((TrcvId_Found == FALSE), CANIF_TRCVMODEINDICATION_SID, CANIF_E_PARAM_TRCV)


    /* Indicate upper layer*/
    if(NULL_PTR != CanIf_Callback.User_TransceiverModeIndication)
    {
       CanIf_Callback.User_TransceiverModeIndication(Transceiver, TransceiverMode);
    }


}/*end of CanIf_TrcvModeIndication()*/
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif

/****************************************************************************************************************/
/* Function name    :  CanIf_ClearTrcvWufFlag                                                                 */
/* Syntax           :  FUNC(Std_ReturnType, CANIF_CODE) CanIf_ClearTrcvWufFlag(
                                              VAR(uint8,AUTOMATIC) TransceiverId,
                                                                    )

                                                                                                                */
/* Description      :  This service requests the CanIf module to check the Wake flag of the designated CAN transceiver.
 *                     This API in turn calls CanTrcv_ClearTrcvWufFlag().                                                                                    */
/* Parameter        :  TransceiverId                                                               */
/* Return value     :  Std_ReturnType,
 *                        E_OK if Request is accepted
 *                        E_NOT_OK if request is not accepted                                                                    */
/****************************************************************************************************************/
#if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(Std_ReturnType, CANIF_CODE) CanIf_ClearTrcvWufFlag(
                                              VAR(uint8,AUTOMATIC) TransceiverId
                                                        )
{

    /*Return value*/
    VAR(Std_ReturnType, AUTOMATIC) RetValOfFuncs_ui;

    /*Flag to check invalidity of TransceiverId*/
    VAR(boolean, AUTOMATIC) TrcvId_Found;

    /*Loop variable*/
    VAR(uint8_least, AUTOMATIC) Loop_Var_ui;

    /*Initialse the return value*/
    RetValOfFuncs_ui = E_NOT_OK;

    /* Initialize the TransceiverId flag to FALSE, to indicate valid TransceiverId not found yet*/
    TrcvId_Found = FALSE;

    /* Initialize the loop variable*/
    Loop_Var_ui = 0;

    /*Check if the TransceiverId indicates 'default TransceiverId'*/
    if(TransceiverId == 255)
    {
        /*Return E_OK, since this is a default Trcv Id for the CanSM networks
         * (with no transceiver mapped to it), calling of CanTrcv APIs is not applicable*/
        return E_OK;

    }

    /*The following part of the code is required to be executed only if the DET is enabled.
     * This is only required if the caller of this function is other than CanSM, required for the
     * DET check to ensure correct TransceiverId.*/

    #if (CANIF_DEV_ERROR_DETECT != STD_OFF)

    /*Search through the Trcv LUT if TransceiverId is other than 255*/
    else
    {
        /*Loop through each entry in the Trcv LUT*/
        for(Loop_Var_ui = 0; Loop_Var_ui < CANIF_NUM_TRANSCEIVERS; Loop_Var_ui++)
        {
            /*If a match for TransceiverId is found...*/
            if(CanIf_Trcv_LUT[Loop_Var_ui] == TransceiverId)
            {
                /*Set TransceiverId flag to TRUE*/
                TrcvId_Found = TRUE;

                /*Stop searching*/
                break;
            }

        }

    }
    #endif

    /*Report to DET if TransceiverId is invalid*/
    CANIF_DET_REPORT_ERROR_NOK((TrcvId_Found == FALSE), CANIF_CLEARTRCVWUFFLAG_SID, CANIF_E_PARAM_TRCV)


    /*Call the CanTrcv function*/
    RetValOfFuncs_ui = CanTrcv_ClearTrcvWufFlag(TransceiverId);

    return(RetValOfFuncs_ui);
}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif

/****************************************************************************************************************/
/* Function name    :  CanIf_CheckTrcvWakeFlag                                                                 */
/* Syntax           :  FUNC(Std_ReturnType, CANIF_CODE) CanIf_CheckTrcvWakeFlag(
                                              VAR(uint8,AUTOMATIC) TransceiverId,
                                                                    )

                                                                                                                */
/* Description      :  TRequests the CanIf module to check the Wake flag of the designated CAN transceiver
 *                     This API in turn calls CanTrcv_ClearTrcvWufFlag().                                                                                    */
/* Parameter        :  TransceiverId                                                               */
/* Return value     :  Std_ReturnType,
 *                        E_OK if Request is accepted
 *                        E_NOT_OK if request is not accepted                                                                    */
/****************************************************************************************************************/
#if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(Std_ReturnType, CANIF_CODE) CanIf_CheckTrcvWakeFlag(
                                              VAR(uint8,AUTOMATIC) TransceiverId
                                                        )
{
    /*Return value*/
    VAR(Std_ReturnType, AUTOMATIC) RetValOfFuncs_ui;

    /*Flag to check invalidity of TransceiverId*/
    VAR(boolean, AUTOMATIC) TrcvId_Found;

    /*Loop variable*/
    VAR(uint8_least, AUTOMATIC) Loop_Var_ui;

    /*Initialse the return value*/
    RetValOfFuncs_ui = E_NOT_OK;

    /* Initialize the TransceiverId flag to FALSE, to indicate valid TransceiverId not found yet*/
    TrcvId_Found = FALSE;

    /* Initialize the loop variable*/
    Loop_Var_ui = 0;

    /*Check if the TransceiverId indicates 'default TransceiverId'*/
    if(TransceiverId == 255)
    {
        /*Return E_OK, since this is a default Trcv Id for the CanSM networks
         * (with no transceiver mapped to it), calling of CanTrcv APIs is not applicable*/
        return E_OK;

    }

    /*The following part of the code is required to be executed only if the DET is enabled.
     * This is only required if the caller of this function is other than CanSM, required for the
     * DET check to ensure correct TransceiverId.*/

    #if (CANIF_DEV_ERROR_DETECT != STD_OFF)

    /*Search through the Trcv LUT if TransceiverId is other than 255*/
    else
    {
        /*Loop through each entry in the Trcv LUT*/
        for(Loop_Var_ui = 0; Loop_Var_ui < CANIF_NUM_TRANSCEIVERS; Loop_Var_ui++)
        {
            /*If a match for TransceiverId is found...*/
            if(CanIf_Trcv_LUT[Loop_Var_ui] == TransceiverId)
            {
                /*Set TransceiverId flag to TRUE*/
                TrcvId_Found = TRUE;

                /*Stop searching*/
                break;
            }

        }

    }
    #endif


    /*Report to DET if TransceiverId is invalid*/
    CANIF_DET_REPORT_ERROR_NOK((TrcvId_Found == FALSE), CANIF_CHECKTRCVWAKEFLAG_SID, CANIF_E_PARAM_TRCV)

    /*Call the CanTrcv function*/
    RetValOfFuncs_ui = CanTrcv_CheckWakeFlag(TransceiverId);

    return(RetValOfFuncs_ui);

}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif


/****************************************************************************************************************/
/* Function name    :  CanIf_ClearTrcvWufFlagIndication                                                                 */
/* Syntax           :  FUNC(void, CANIF_CODE) CanIf_ClearTrcvWufFlagIndication(
                                              VAR(uint8,AUTOMATIC) TransceiverId
                                                        )

                                                                                                                */
/* Description      :  This service indicates that the transceiver has cleared the WufFlag.
 *                     This API in turn calls <User_ClearTrcvWufFlagIndication>().                                                                                    */
/* Parameter        :  TransceiverId                                                               */
/* Return value     :  void,
                                                                  */
/****************************************************************************************************************/
#if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_ClearTrcvWufFlagIndication(
                                              VAR(uint8,AUTOMATIC) TransceiverId
                                                        )
{

    /*Flag to check invalidity of TransceiverId*/
    VAR(boolean, AUTOMATIC) TrcvId_Found;

    /*Loop variable*/
    VAR(uint8_least, AUTOMATIC) Loop_Var_ui;

    /* Initialize the TransceiverId flag to FALSE, to indicate valid TransceiverId not found yet*/
    TrcvId_Found = FALSE;

    /* Initialize the loop variable*/
    Loop_Var_ui = 0;

    /*Proceed further only if CanIf is initialised*/
    if(TRUE == CanIf_Init_Flag)
    {
        /*Check if the TransceiverId indicates 'default TransceiverId'*/
        if(TransceiverId == 255)
        {
            /*Return, since this is a default Trcv Id for the CanSM networks
             * (with no transceiver mapped to it), calling of <User_ClearTrcvWufFlagIndication> APIs is not applicable*/
            return;

        }

        /*The following part of the code is required to be executed only if the DET is enabled.
         * This is only required if the caller of this function is other than CanSM, required for the
         * DET check to ensure correct TransceiverId.*/

        #if (CANIF_DEV_ERROR_DETECT != STD_OFF)

        /*Search through the Trcv LUT if TransceiverId is other than 255*/
        else
        {
            /*Loop through each entry in the Trcv LUT*/
            for(Loop_Var_ui = 0; Loop_Var_ui < CANIF_NUM_TRANSCEIVERS; Loop_Var_ui++)
            {
                /*If a match for TransceiverId is found...*/
                if(CanIf_Trcv_LUT[Loop_Var_ui] == TransceiverId)
                {
                    /*Set TransceiverId flag to TRUE*/
                    TrcvId_Found = TRUE;

                    /*Stop searching*/
                    break;
                }

            }

        }
        #endif

        /*Report to DET if invalid TransceiverId is invalid*/
        CANIF_DET_REPORT_ERROR((TrcvId_Found == FALSE), CANIF_CLEARTRCVWAKEFLAGIND_SID, CANIF_E_PARAM_TRCV)

        /*Notify to the upper layer*/
        if(CanIf_Callback.User_ClearTrcvWufFlagIndication != NULL_PTR)
        {
            CanIf_Callback.User_ClearTrcvWufFlagIndication(TransceiverId);
        }

    }

}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif

/****************************************************************************************************************/
/* Function name    :  CanIf_CheckTrcvWakeFlagIndication                                                                 */
/* Syntax           :  FUNC(void, CANIF_CODE) CanIf_CheckTrcvWakeFlagIndication(
                                              VAR(uint8,AUTOMATIC) TransceiverId
                                                        )

                                                                                                                */
/* Description      :  This service indicates the reason  for the wakeup  that the CAN transceiver has detected.
 *                     This API in turn calls <User_CheckTrcvWakeFlagIndication>().                                                                                    */
/* Parameter        :  TransceiverId                                                               */
/* Return value     :  void,
                                                                  */
/****************************************************************************************************************/
#if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_CheckTrcvWakeFlagIndication(
                                              VAR(uint8,AUTOMATIC) TransceiverId
                                                        )
{
    /*Flag to check invalidity of TransceiverId*/
    VAR(boolean, AUTOMATIC) TrcvId_Found;

    /*Loop variable*/
    VAR(uint8_least, AUTOMATIC) Loop_Var_ui;

    /* Initialize the TransceiverId flag to FALSE, to indicate valid TransceiverId not found yet*/
    TrcvId_Found = FALSE;

    /* Initialize the loop variable*/
    Loop_Var_ui = 0;

    /*Proceed further only if CanIf is initialised*/
    if(TRUE == CanIf_Init_Flag)
    {
        /*Check if the TransceiverId indicates 'default TransceiverId'*/
        if(TransceiverId == 255)
        {
            /*Return, since this is a default Trcv Id for the CanSM networks
             * (with no transceiver mapped to it), calling of <User_CheckTrcvWakeFlagIndication> APIs is not applicable*/
            return;

        }

        /*The following part of the code is required to be executed only if the DET is enabled.
         * This is only required if the caller of this function is other than CanSM, required for the
         * DET check to ensure correct TransceiverId.*/

        #if (CANIF_DEV_ERROR_DETECT != STD_OFF)

        /*Search through the Trcv LUT if TransceiverId is other than 255*/
        else
        {
            /*Loop through each entry in the Trcv LUT*/
            for(Loop_Var_ui = 0; Loop_Var_ui < CANIF_NUM_TRANSCEIVERS; Loop_Var_ui++)
            {
                /*If a match for TransceiverId is found...*/
                if(CanIf_Trcv_LUT[Loop_Var_ui] == TransceiverId)
                {
                    /*Set TransceiverId flag to TRUE*/
                    TrcvId_Found = TRUE;

                    /*Stop searching*/
                    break;
                }

            }

        }
        #endif

        /*Report to DET if invalid TransceiverId is invalid*/
        CANIF_DET_REPORT_ERROR((TrcvId_Found == FALSE), CANIF_CHECKTRCVWAKEFLAGIND_SID, CANIF_E_PARAM_TRCV)

        if(CanIf_Callback.User_CheckTrcvWakeFlagIndication != NULL_PTR)
        {
            CanIf_Callback.User_CheckTrcvWakeFlagIndication(TransceiverId);
        }

    }

}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif

/****************************************************************************************************************/
/* Function name    :  CanIf_ConfirmPnAvailability                                                                 */
/* Syntax           :  FUNC(void, CANIF_CODE) CanIf_ConfirmPnAvailability(
                                              VAR(uint8,AUTOMATIC) TransceiverId
                                                        )

                                                                                                                */
/* Description      :  This service indicates that the transceiver is running in PN communication.
 *                     This API in turn calls <User_ConfirmPnAvailability>().                                                                                    */
/* Parameter        :  TransceiverId                                                               */
/* Return value     :  void,
                                                                  */
/****************************************************************************************************************/
#if(CANIF_PUBLIC_PN_SUPPORT == STD_ON)
#define CANIF_START_SEC_CODE
#include "CanIf_MemMap.h"
FUNC(void, CANIF_CODE) CanIf_ConfirmPnAvailability(
                                              VAR(uint8,AUTOMATIC) TransceiverId
                                                        )
{
    /*Flag to check invalidity of TransceiverId*/
    VAR(boolean, AUTOMATIC) TrcvId_Found;

    /*Loop variable*/
    VAR(uint8_least, AUTOMATIC) Loop_Var_ui;

    /* Initialize the TransceiverId flag to FALSE, to indicate valid TransceiverId not found yet*/
    TrcvId_Found = FALSE;

    /* Initialize the loop variable*/
    Loop_Var_ui = 0;

    /*Proceed further only if CanIf is initialised*/
    if(TRUE == CanIf_Init_Flag)
    {
        /*Check if the TransceiverId indicates 'default TransceiverId'*/
        if(TransceiverId == 255)
        {
            /*Return, since this is a default Trcv Id for the CanSM networks
             * (with no transceiver mapped to it), calling of <User_ConfirmPnAvailability> APIs is not applicable*/
            return;

        }

        /*The following part of the code is required to be executed only if the DET is enabled.
         * This is only required if the caller of this function is other than CanSM, required for the
         * DET check to ensure correct TransceiverId.*/

        #if (CANIF_DEV_ERROR_DETECT != STD_OFF)
        /*Search through the Trcv LUT if TransceiverId is other than 255*/
        else
        {
            /*Loop through each entry in the Trcv LUT*/
            for(Loop_Var_ui = 0; Loop_Var_ui < CANIF_NUM_TRANSCEIVERS; Loop_Var_ui++)
            {
                /*If a match for TransceiverId is found...*/
                if(CanIf_Trcv_LUT[Loop_Var_ui] == TransceiverId)
                {
                    /*Set TransceiverId flag to TRUE*/
                    TrcvId_Found = TRUE;

                    /*Stop searching*/
                    break;
                }

            }

        }
        #endif

        /*Report to DET if invalid TransceiverId is invalid*/
        CANIF_DET_REPORT_ERROR((TrcvId_Found == FALSE), CANIF_CONFIRMPNAVAILABILITY_SID, CANIF_E_PARAM_TRCV)

        if(CanIf_Callback.User_ConfirmPnAvailability != NULL_PTR)
        {
            CanIf_Callback.User_ConfirmPnAvailability(TransceiverId);
        }

    }

}
#define CANIF_STOP_SEC_CODE
#include "CanIf_MemMap.h"
#endif

/*<BASDKey>
*********************************************************************************************************
* $History___:
* 
* AR40.18.0.0; 0     01.07.2015 BSH4KOR
*   CSCRM00784039;CSCRM00892934;CSCRM00893937;CSCRM00894635;CSCRM00934603;CSCRM0
*   0832240;CSCRM00882025;CSCRM00882331;CSCRM00902183;CSCRM00910861;CSCRM0093820
*   1;CSCRM00947770
* 
* AR40.17.1.0; 0     15.05.2015 BSH4KOR
*   CSCRM00699825;CSCRM00850625;CSCRM00874858;CSCRM00857403
* 
* AR40.11.0.0; 0     05.03.2014 BSH4KOR
*   CSCRM00622492	[CanIf AR40] Modify Rx-Pdu Range checks
*   CSCRM00636094	[CanIf][AR4.0]: Memmap changes for CanIf and CanSM
*   CSCRM00631443	[CanIf][AR4.0]Changes made to solve defect CSCRM00619989 to be
*    taken in
* 
* AR40.10.0.0; 0     28.10.2013 KHS4KOR
*   CSCRM00580079	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM calibration approach (SHIFTVIEW)
*   CSCRM00581166	[CanIf AR40] Provide a MemMap header for each COMP (AR4.0.x) 
*   with default configuration for TC27/JDP57
*   CSCRM00580078	[ComStd]Provide function-reference of BSW-diagnostics to 
*   support DSM MULTICORE concept (call-context)
*   CSCRM00582101	[CanIf AR40]Correction in CanIf header file structure.
*   CSCRM00569754	CUBAS COM: Structure padding should be taken care for all 
*   comstack Modules for better resource Optimisation
* 
* AR40.8.0.0; 0     02.07.2013 KHS4KOR
*   CSCRM00525201	[CanTp][CanIf] ComStd should use symbolic name references for 
*   Diagnosis path
*   CSCRM00541941	[CanTp][CanIf AR40]Introduction of null checks for optional 
*   parametres in CanTp_CanIf_Aspects.ext
*   CSCRM00505883	[ComStd][CANIF] Introduction of PostBuildSelectable for 
*   Master/Slave use-case
*   CSCRM00533002	[CanIf] provide getRxHandleNumber(PduName) function in oAW
*   CSCRM00542753	[J1939Tp][CanIf] ComStd should use symbolic name references 
*   for Diagnosis path
*   CSCRM00537048	[CanIf_AR4.0]Bugfix for CanIf_Transmit()
*   CSCRM00515866	[ComStd-CAN-Ar40]CanIf, CanSm, CanNm shall support 
*   Postbuild-Selectable
*   CSCRM00541778	[CUBAS] CLF-Update for every CUBAS COMP, AR4.0
*   CSCRM00526913	[ComStd-AR40] Remove EcucDefinitionCollection from 
*   *_EcucParamDef.arxml
*   CSCRM00538244	[ComStd]Add importer scripts to CUBAS modules
* 
* AR40.7.0.0; 1     25.03.2013 KHS4KOR
*   CSCRM00503699 [ComStd 4.0] Doxygen based API documentation.
*   CSCRM00492400 [CanIf AR40]Update OAW scripts due to discontinuation of CUBEC
*    compatiblity support.
*   CSCRM00409784 All SchM_xxx files should have a possibility to distinguish 
*   between different resources
*   CSCRM00513873 [ComStd] : provide comstd bug fix for freecubas team in 
*   AR40.7.0.0 package.
* 
* AR40.7.0.0; 0     30.01.2013 KHS4KOR
*   CSCRM00487521[CanIf] provide required features for CanTrcv
* 
* AR40.6.0.0; 0     31.12.2012 MOR5COB
*   Redundant #if check removed
* 
* AR40.5.0.0; 1     28.09.2012 KNA1COB
*   Integration issue
* 
* AR40.5.0.0; 0     24.09.2012 KNA1COB
*   CSCRM00443989 : [CanIfAr40]Partial Networking Support for CanIf as per AR40 
*   Rev 3
* 
* $
*********************************************************************************************************
</BASDKey>*/
