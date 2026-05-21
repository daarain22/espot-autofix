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
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/
 
#ifndef EPMHWE_FIL_INL_H
#define EPMHWE_FIL_INL_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#ifndef EPMHCRS_CRSSENSADD
    #error >>>> 'EPMHCRS_CRSSENSADD' not defined!
#endif



/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 *  Prototypes
 ***************************************************************************************************
 */

LOCAL_INLINE boolean EpmHwE_FilChkFailr(Epm_SigId_t arg_idxFil);


/**
 ***************************************************************************************************
 * EpmHwE_FilChkFailr
 * This function checks whether Glitches on the input signal are existing and if Yes it returns
 * TRUE and clears the bit in interrupt notify register of TIM channel
 * \param       arg_idxFil          Signal ID
 * \return      TRUE                Glitch detected
 *              FALSE               No Glitch
 ***************************************************************************************************
 */
LOCAL_INLINE boolean EpmHwE_FilChkFailr(Epm_SigId_t arg_idxFil)
{
    boolean  EpmHwE_FilstFailrChk = FALSE;
    rba_Reg_GTM_Tim_Channel_tst* ptrTIM = EpmHwEIni_CfgTIM[arg_idxFil].ptrTIMCh;

    EpmHwE_FilstFailrChk = (boolean)(ptrTIM->IRQ_NOTIFY & TIMx_CHy_IRQ_NOTIFY_GLITCH_MSK);
    if (EpmHwE_FilstFailrChk)
    {
        // Glitch detected => clear the GLITCHDET bit
        ptrTIM->IRQ_NOTIFY = (1UL << RBA_REG_GTM_TIMx_CHy_IRQ_EN_GLITCHDET_IRQ_EN_POS);
    }
    return (EpmHwE_FilstFailrChk);
}



/* EPMHWE_FIL_INL_H */
#endif
