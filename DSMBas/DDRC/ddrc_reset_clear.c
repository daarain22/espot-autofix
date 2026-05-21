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


/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - predebouncing of fault checks: Reset of predebouncing AND reset of the fault
 *                    state for a predebounced fault check.
 *
 *
 * \scope       API
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"       /* Project definitions                                                */
#include "ddrc_inf.h"
/**
 ***************************************************************************************************
 *  Reset predebouncing of check and clear fault information.
 *
 *  This function resets the timer of the predebouncing to inactive. Furthermore the last result
 *  and the test active bit and the tested flag are reseted.
 *
 *  This function is intended to be used only during remote control or other tester influence. For
 *  normal functionality the reset of debouncing must be sufficient.
 *
 * \param            CName = Name of fault check = reference constant of DSM_DFCType
 * \return           void
 * \seealso          DSM-API Description
 * \usedresources    timer value for debouncing of the check
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSM_ResetDebAndClearDFC(DSM_DFCType CName) /* Reference for Check                            */
{
    uint32  stClbDisblMsk;  /* buffer for DFC specific disable mask (application value)       */
    uint16  numChk;         /* buffer for check number                                        */

    numChk = CName.id;
    /* get DFC specific mask with relevant disable conditions (calibration value) */
    stClbDisblMsk = DFC_GetCtlDisableMsk(numChk);

    if ( /* ignore reports from static unused DFCs completely */ 
        (!SrvB_GetBitU32_B(stClbDisblMsk,DFC_DISBL_MSK_DFC_UNUSED_POS))
        &&(numChk != 0u)
       )
    {
        /* reset fault in the status array and inhibit, call the low level function, set attribute
           function tester. This result is caused by tester, run flag should not be set. Currently,
           the attribute DSM_ATTR_TESTER is non-functional. The other attribute DSM_ATTR_NO_RUN is
           obsolete in MDG1 */
        DSM_RepCheck(CName, 0, 0, 0, (DSM_ATTR_TESTER | DSM_ATTR_NO_RUN));


        /* call reset of debouncing, report must be before this call because reset uses last
           debounced state of DFC as basis */
        DSM_ResetDebounce(CName);
    }
}
__PRAGMA_USE__CODE__dsm__NormalSpeed__END
