/*<RBHead>
 ***************************************************************************************************
 *                                                                                                 *
 *                      ROBERT BOSCH GMBH                                                          *
 *                          STUTTGART                                                              *
 *                                                                                                 *
 *          Alle Rechte vorbehalten - All rights reserved                                          *
 *                                                                                                 *
 ***************************************************************************************************
 </RBHead>*/

#ifndef  _EPMHCRS_DYNPLAUS_INL_H
#define  _EPMHCRS_DYNPLAUS_INL_H                                             /* module identifier */


 /* Include Headerfiles                                                                           */
 /* ===================                                                                           */

#include "common.h"


 /**************************************************************************************************
  *                 Module Internal Definitions                                                    *
  **************************************************************************************************
  */

 /* Local Module RAM-Definitions (attribute static)                                               */
 /* ===============================================                                               */


/*
 ***************************************************************************************************
 *  Prototypes
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_SetPlausLo (uint32 facIncPlausLow);
LOCAL_INLINE void EpmHCrS_RstPlausLo (void);
LOCAL_INLINE void EpmHCrS_RstPlaus   (void);
LOCAL_INLINE bool EpmHCrS_ChkFacTout (void);
LOCAL_INLINE void EpmHCrS_SetFacTout (void);
LOCAL_INLINE void EpmHCrS_SetToutGap (void);
LOCAL_INLINE void EpmHCrS_SetToutInc (void);
LOCAL_INLINE void EpmHCrS_EdgeDetn (void);
LOCAL_INLINE void EpmHCrS_EnaStatToutIntrpt (void);
LOCAL_INLINE void EpmHCrS_DiStatToutIntrpt (void);
LOCAL_INLINE void EpmHCrS_EnaPlausHiIntrpt (void);
LOCAL_INLINE void EpmHCrS_DiPlausHiIntrpt (void);
LOCAL_INLINE void EpmHCrS_ClrPndPlausIntrpt (void);
LOCAL_INLINE void EpmHCrS_ClrPndStatToutIntrpt (void);



/*
 ***************************************************************************************************
 * EpmHCrS_SetPlausLo
 *
 * This function sets the low plausibility threshold for the next increment.
 * The activation of PVT check is delayed by one increment because of HW bug (missing fast update
 * of angle clock at first increment after angle clock activation).
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_SetPlausLo (uint32 facIncPlausLow)
{
    if (EpmHCrS_facPVTOld != facIncPlausLow)
    {
        if (EpmHCrS_swtNoPVTDly)
        {
            EpmHCrS_facPVTOld = facIncPlausLow;
            GTM.DPLL_PVT = (uint32)((EPMHCRS_NUM_MICROTICK * facIncPlausLow)/FAC_DPLL_PVT_RES_REV);
        }
        else
        {
            EpmHCrS_swtNoPVTDly = (bool)(EpmHAgClk_Gen_GetAgClkState() == AGCLK_RUNNING);
        }
    }
}

/*
 ***************************************************************************************************
 * EpmHCrS_RstPlausLo
 *
 * This function resets the low plausibility threshold (deactivation of function)
 * This is necessary as long as sub increment generation (angle clock) is not activated
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_RstPlausLo (void)
{
    EpmHCrS_swtNoPVTDly = FALSE;
    EpmHCrS_facPVTOld   = 0;
    GTM.DPLL_PVT        = 0;
}


/*
 ***************************************************************************************************
 * EpmHCrS_RstPlaus
 *
 * This function resets the plausibility functionality in case of driver reset.
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */



LOCAL_INLINE void EpmHCrS_RstPlaus (void)
{
    // reset of lower plausibility check
    EpmHCrS_RstPlausLo();
    // assign timeout duration for engine stop detection
    EpmHCrS_SetTiTout(EpmHCrS_tiToutEngStop_C);
    // reset dynamical timeout interrupt
    EpmHCrS_DiPlausHiIntrpt(); // MTI
    // reset dynamical timeout factor for unknown position
    EpmHCrS_SetToutGap ();
    // write timeout factor to HW if necessary
    if(EpmHCrS_ChkFacTout ())
    {
        EpmHCrS_SetFacTout ();
    }
}


/*
 ***************************************************************************************************
 * EpmHCrS_ChkFacTout
 *
 * This function checks if timeout factor for the next increment/gap should be set
 *
 * \Parameter        none
 *
 * \return          TRUE: factor should be set
 *                  FLASE: factor should not be changed
 ***************************************************************************************************
 */


LOCAL_INLINE bool EpmHCrS_ChkFacTout (void)
{
    EpmHCrS_facPlausHigh = (EpmHCrS_swtGapTout) ? (EpmHCrS_facGapPlausHigh)
                                                : (EpmHCrS_facIncPlausHigh);

    if (EpmHCrS_facPlausHighOld != EpmHCrS_facPlausHigh)
    {
        return(TRUE);
    }
    else
    {
        return(FALSE);
    }
}

/*
 ***************************************************************************************************
 * EpmHCrS_SetFacTout
 *
 * This function sets timeout for the next increment/gap
 * Function has to be called at every inactive edge interrupt
 * \Parameter       none
 * \return          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_SetFacTout (void)
{
    GTM.DPLL_TOV            = EpmHCrS_facPlausHigh;
    EpmHCrS_facPlausHighOld = EpmHCrS_facPlausHigh;
}



/*
 ***************************************************************************************************
 * EpmHCrS_SetToutGAP
 *
 * This function sets the MTI timeout type EpmHCrS_swtGapTout to TRUE
 *                  - for general increment if gap position unknown
 *                  - for gap increment if gap position known
 * Function has to be called at active edge interrupt one increment before to become valid
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_SetToutGap (void)
{
    EpmHCrS_swtGapTout = TRUE;
}


/*
 ***************************************************************************************************
 * EpmHCrS_SetToutInc
 *
 * This function sets the MTI timeout type EpmHCrS_swtGapTout to FALSE
 *                  - for general increment if gap position known
 * Function has to be called at active edge interrupt one increment before to become valid
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_SetToutInc (void)
{
    EpmHCrS_swtGapTout = FALSE;
}


/*
 ***************************************************************************************************
 * EpmHCrS_EdgeDetn
 *
 * This function sets edge detection state to TRUE
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_EdgeDetn (void)
{
    EpmHCrS_swtEdgeOcc = TRUE;
}


/*
 ***************************************************************************************************
 * EpmHCrS_EnaStatToutIntrpt
 *
 * This function enables interrupt request for maximum timeout duration
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_EnaStatToutIntrpt (void)
{
    // unnecessary access to IRQ_EN register is prevented if time based timeout not active
    if (!EpmHCrS_swtToutActv)
    {
        EpmHCrS_DynPlaus_AtomChan->IRQ_EN = 0x1;
        // set time based timeout state to TRUE
        EpmHCrS_swtToutActv = TRUE;
    }
}


/*
 ***************************************************************************************************
 * EpmHCrS_DiStatToutIntrpt
 *
 * This function disables interrupt request for maximum timeout duration
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_DiStatToutIntrpt (void)
{
    // unnecessary access to IRQ_EN register is prevented if time based timeout already active
    if (EpmHCrS_swtToutActv)
    {
        EpmHCrS_DynPlaus_AtomChan->IRQ_EN = 0x0;
        // set time based timeout state to FALSE
        EpmHCrS_swtToutActv = FALSE;
    }
}


/*
 ***************************************************************************************************
 * EpmHCrS_EnaPlausHiIntrpt
 *
 * This function enables interrupt request for higher plausibility window at increment
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_EnaPlausHiIntrpt(void)
{
     // set interrupt service as treated
    GTM.DPLL_IRQ_NOTIFY = MTI_IRQ_EN_MSK;
    GTM.DPLL_IRQ_EN    |= MTI_IRQ_EN_MSK;
}

/*
 ***************************************************************************************************
 * EpmHCrS_DiPlausHiIntrpt
 *
 * This function disables interrupt request for higher plausibility window at increment
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_DiPlausHiIntrpt(void)
{
    GTM.DPLL_IRQ_EN &= (~MTI_IRQ_EN_MSK);
}

/*
 ***************************************************************************************************
 * EpmHCrS_ClrPndPlausIntrpt
 *
 * This function clears pending interrupt for higher plausibility window
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_ClrPndPlausIntrpt (void)
{
    GTM.DPLL_IRQ_NOTIFY = MTI_IRQ_EN_MSK;
}


/*
 ***************************************************************************************************
 * EpmHCrS_ClrPndStatToutIntrpt
 *
 * This function clears pending interrupt for maximum timeout duration
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_ClrPndStatToutIntrpt (void)
{
    EpmHCrS_DynPlaus_AtomChan->IRQ_NOTIFY = ATOMx_CHy_IRQ_NOTIFY_CCU0TC_MSK;
}

#endif  // _EPMHCRS_DYNPLAUS_INL_H
