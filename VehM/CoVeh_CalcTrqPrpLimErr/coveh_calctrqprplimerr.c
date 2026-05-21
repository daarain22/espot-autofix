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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "common.h"

#include "coveh_calctrqprplimerr_inf.h"

/*
 ***************************************************************************************************
 * private Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * private Type definitions
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * local Variables
 ***************************************************************************************************
 */


/**
 ***************************************************************************************************
 * Description :  Initialization function for CoVeh_CalcTrqPrpLimErr_Proc
 *
 * Input messages:   -
 *
 * Output messages:
 *
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__coveh__LowSpeed__START
void CoVeh_CalcTrqPrpLimErr_Proc_ini(void)
{
    CoVeh_CalcTrqPrpLimErr_Init_inl();
}
__PRAGMA_USE__CODE__coveh__LowSpeed__END
/**
 ***************************************************************************************************
 *
 * File:            coveh_calctrqprplimerr.c
 *
 * Source:          (SF/P-PT1) Israel
 *
 * Description:     Calcuation of systemerror torque limitation
 *
 * Input messages:  Epm_nEng
 *                  VehMot_rTrqDfftl
 *
 * Output messages: CoVeh_trqPrpLimErr
 *
 * Remarks:
 *
 * Exceptions:
 *
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__coveh__NormalSpeed__START
void CoVeh_CalcTrqPrpLimErr_Proc(void)
{
    /* locals*/
    sint32 trqLim;

    /* instrument at the beginning of process */

    /* conversion from trqprp to trqprphigh */
    /* MISRA RULE 12.7 VIOLATION:Left shift operation on signed operand ( Shifting has been done for Multiplication for lesser execution time ) */
    trqLim = ((sint32)SrvX_IpoCurveS16(Epm_nEng, CoVeh_trqLim_CUR)) << TRQPRP_NRM;
    CoVeh_trqLim_mp = trqLim;

    CoVeh_trqPrpLimErr = CoVeh_CalcTrqPrpLimErr_TrqPrpLimErr_inl (SrvB_MulDiv32(trqLim,
        TRANS_R_ONE, VehMot_rTrqDfftl));

    /* instrument at the end of process */
}
__PRAGMA_USE__CODE__coveh__NormalSpeed__END
