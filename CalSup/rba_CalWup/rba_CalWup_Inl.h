/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Domain____:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_CalWup
 *  @{
 */

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#ifndef RBA_CALWUP_INL_H
#define RBA_CALWUP_INL_H

#if (RBA_CALWUP_ETKSPRESENT == STD_ON)
    #include "rba_Etks.h"
#ifndef RBA_ETKS_CALWUP_ENABLE
    #error "RBA_ETKS_CALWUP_ENABLE not available in rba_Etks.h"
#endif

#endif

#include "rba_Reset.h"
#include "SchM_rba_CalWup.h"

/*
 **********************************************************************************************************************
 * Defines/Macros
 **********************************************************************************************************************
*/
#define RBA_CALWUP_ENABLE_LABEL        0xA55AuL

/*
 **********************************************************************************************************************
 * Functions
 **********************************************************************************************************************
*/

/*!
 ***************************************************************************************************
 * \brief Callback to finish Calibration Wakeup.
 *
 * Function initializies the callback function which can be used to leave Calibration Wakeup without
 * T15. Function shall be called in CalWup Ini task to initializise function pointer befor usage in
 * CalWup statemachine.
 * \param [in] ptr_pf Pointer to function which contains funtionalities to check finishing conditions
 *
 * \retval n.a.
 ***************************************************************************************************
 */
/*This function is commented when a User Defined Callback function is defined */ 
#if (RBA_CALWUP_USERCALLBACK_ENABLE == STD_OFF)
LOCAL_INLINE void rba_CalWup_SetFinishFunc(uint32 (*ptr_pf)(void))
{
    /* set PreDrive prolong function of NWM */
    rba_CalWup_FinishFunc_pf = ptr_pf;
}
#endif

/*!
 ***************************************************************************************************
 * \brief rba_CalWup_Prv_Detect() Wakeup detection function
 * Function check if a Calibration Wakeup event is occured.
 * Function is called in rba_CalWup_Init().
 *
 * \return      boolean
 * \retval      True: CalWup occures
 * \retval      False: No Calwup
 * \example
 * \code
 *      rba_CalWup_Prv_Detect();
 * \endcode
 ***************************************************************************************************
 */
LOCAL_INLINE boolean rba_CalWup_Prv_Detect(void)
{
    boolean stCalWup_b;
    rba_CalWup_stWakeUp_u8 = RBA_CALWUP_STATE_NOINIT;

    stCalWup_b = (boolean)
        (

#if (RBA_ETKS_CALWUP_ENABLE == STD_ON)
            /* Call Etks CalWupCheck function if ETKS is enabled */
            (rba_Etks_CalWupCheck() != 0uL) ||
#endif
            (
                /* Check Calibration of rba_Calwup_WakeupEnable_C */
                (SchM_CData_rba_CalWup_rba_CalWup_WakeupEnable_C() == RBA_CALWUP_ENABLE_LABEL)
                &&
#if (RBA_CALWUP_CUSTOMFUNC1WAK == STD_ON)
                (RBA_CALWUP_CUSTOMFUNC1 != RBA_CALWUP_CUSTOM_NO_DETECTION)
                &&
#endif
                (
                /* Check for CAN wakeup event is occured when configured */
#if (RBA_CALWUP_CANWAK == STD_ON)
                         (rba_Reset_ApplEnv_st.Id_en   == RBA_RESET_CANWAK_E) ||
#endif
                 /* Check for wakeup event at PIN1 (PowerSupply) is occured when configured */
#if (RBA_CALWUP_PIN1WAK == STD_ON)
                         (rba_Reset_ApplEnv_st.Id_en   == RBA_RESET_PIN1WAK_E) ||
#endif
                 /* Check for wakeup event at PIN2 (PowerSupply) is occured when configured */
#if (RBA_CALWUP_PIN2WAK == STD_ON)
                         (rba_Reset_ApplEnv_st.Id_en   == RBA_RESET_PIN2WAK_E) ||
#endif
                 /* Check for wakeup event at PIN2 (PowerSupply) is occured when configured */
#if (RBA_CALWUP_PIN3WAK == STD_ON)
                         (rba_Reset_ApplEnv_st.Id_en   == RBA_RESET_PIN3WAK_E) ||
#endif
                 /* Check for NO PIN wakeup event for (L9779 and CJ930) when configured */
#if (RBA_CALWUP_NOPINWAK == STD_ON)
      TRUE ||
#endif

                   /* Is nothing configured default is FALSE */
                         FALSE
                )
            )

        );
    if (stCalWup_b)
    {
        /* write to global state variable */
        rba_CalWup_stWakeUp_u8 |= RBA_CALWUP_STATE_CALWUP;
    }
    else
    {
        rba_CalWup_stWakeUp_u8 |= RBA_CALWUP_STATE_NOCALWUP;
    }

    return stCalWup_b;
}
/*!
 ***************************************************************************************************
 * \brief rba_CalWup_PendingRequest() Function resets timeout
 * Function resets timeout. Function shall be called if communication with tool is present.
 *
 * \return      void
 *
 * \example
 * \code
 *      rba_CalWup_PendingRequest();
 * \endcode
 ***************************************************************************************************
 */
LOCAL_INLINE void rba_CalWup_PendingRequest(void)
{
    rba_CalWup_stTimeoutDel_u32 = 1uL;
}

/*!
 ***************************************************************************************************
 * \brief rba_CalWup_GetState() function provides current state of CalWup
 * Function provides current state of CalWup
 *
 *
 * \return  uint32
 * \retval  RBA_CALWUP_STATE_NOINIT     0x00   CalWup detection not performed yet
 * \retval  RBA_CALWUP_STATE_NOCALWUP   0x01   NO CalWup event occured
 * \retval  RBA_CALWUP_STATE_CALWUP     0x02   CalWup event occured
 * \retval  RBA_CALWUP_STATE_COMACTIVE  0x04   Communication active flag
 * \retval  RBA_CALWUP_STATE_TIMEOUT    0x08   Timeout active
 * \retval  RBA_CALWUP_STATE_FINISHREQ  0x10   CalWup finish requested
 * \retval  RBA_CALWUP_STATE_SHUTDOWN   0x20   Timeout, shuting down
 * \example
 * \code
 *      rba_CalWup_GetState();
 * \endcode
 ***************************************************************************************************
 */

LOCAL_INLINE uint8 rba_CalWup_GetState (void)
{
    return rba_CalWup_stWakeUp_u8;
}


/* RBA_CALWUP_INL_H */
#endif

/*! @} */

/*<RBHead>
**********************************************************************************************************************
* $History$
**********************************************************************************************************************
</RBHead>*/

/*<RBHead>
**********************************************************************************************************************
* End of header file: $Name______:$
**********************************************************************************************************************
</RBHead>*/
