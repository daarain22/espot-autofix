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

#ifndef _SRVX_CONTROLLER_INL_H
#define _SRVX_CONTROLLER_INL_H

/*
 ***********************************************************************************************************************
 * List of functions
 *
 * SrvX_CalcTeQ_S32
 *
 ***********************************************************************************************************************
 */

/*
 ***********************************************************************************************************************
 *
 *
 *
 * Time equivalent, precise and approximative
 *
 *
 *
 ***********************************************************************************************************************
 */


/**
 ***************************************************************************************************
 *
 * SrvX_CalcTeQ_S32
 *
 * \brief Calculation of time equivalent TeQ.
 *
 * Calculates time equivalent: TeQ = exp (-dT / T1)
 *
 * The parameter dT
 * physical unit [s] describes the sample time
 * dT is hold by the variable dT_s32 and is allways > 0
 * dT is given by a scaled varriable with the scaling factor 1000000 (1 us per bit)
 *
 * The parameter T1rec
 * physical unit [1/s] describes the reciprocal value of time constant T1
 * T1 has same unit and quantization like dT but value should be >> dT
 * Computation method of T1rec = 2^32 / (T1 * 10^6)
 *
 * \param   sint32   T1rec_s32    reciprocal value of T1
 * \param   sint32   dT_s32       sample time dT
 * \return  void
 **********************************************************************************************************************
 */
LOCAL_INLINE sint32 SrvX_CalcTeQ_S32_inline(sint32 T1rec_s32, sint32 dT_s32)
{
    /* HUGO HUGO HUGO HUGO HUGO ............................................ */
    /* NOTE: Scaling has to be to corrected together with the implementation */

    /* Input of Exp function is scaled with 2^16                      */
    return (SrvX_Exp(SrvB_MulShRight_S32S32_S32_inline(dT_s32, T1rec_s32, 16)));
}

/* _SRVX_CONTROLLER_INL_H */
#endif
