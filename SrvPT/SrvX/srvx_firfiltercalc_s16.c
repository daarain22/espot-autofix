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
#include "srvx_inf.h"


/**
 ***************************************************************************************************
 * FIR filter functionality.
 *
 * The function realizes FIR filter using the formula
 * y(n) = Summation(x(n - i) * h(i)) for i from 0 to (nH - 1)
 * nH is the number of taps in the filter.
 *
 * \param           IBUF_st      Pointer to the structure containing the base address, index and
 *                               length of circular buffer of input(multiple of 4)
 * \param           OBUF_st      Pointer to the structure containing the base address, index and
 *                               length of cicular buffer of output(multiple of 4)
 * \param           numNewVal    The number of new inputs in the input circular buffer
 * \param           filPar_ps16  Pointer to the array of filter coefficient 
 * \param           filSize_u16  Total no of coefficients for filter in multiple of 8(>=8 and <= 100)
 * \seealso         SrvX_FIRCircubuf_t
 ***************************************************************************************************
 */

void SrvX_FirFilterCalc_S16(SrvX_FirCircubuf_t* IBUF_st, SrvX_FirCircubuf_t* OBUF_st, 
                              uint16 numNewVal_u16, sint16 *filPar_ps16, uint16 filSize_u16)
{   
    #if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
    if(filSize_u16 == 8)
    {
        SrvX_FirFilterCalc8_TC27xx_S16_inline(IBUF_st, OBUF_st, numNewVal_u16, 
                                               filPar_ps16, filSize_u16);
    }
    else
    {
        SrvX_FirFilterCalc_TC27xx_S16_inline(IBUF_st, OBUF_st, numNewVal_u16, 
                                               filPar_ps16, filSize_u16);
    }
   
    #else 
        #if(SRVX_MPCZ425_ENABLE == 1)
        SrvX_FirFilterCalc_MPCZ425_S16_inline(IBUF_st, OBUF_st, numNewVal_u16, 
                                                filPar_ps16, filSize_u16);
        #else
        SrvX_FirFilterCalc_JDPAsm_S16_inline(IBUF_st, OBUF_st, numNewVal_u16, 
                                                filPar_ps16, filSize_u16);
        #endif
        
    #endif
}

