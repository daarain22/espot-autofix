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
 * $Function__:$Domain____:SDOM$ 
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
 * IIR filter functionality.
 *
 * The function realizes IIR filter using the formula
 * Below formula is 2nd order direct form II filter (Bi-quad)
 * y(n) = n03 * ((n00 * x(n)) + (n01 * db01(n-1)) * (n02 * db02(n-2))) + 
          (n04 * db01(n-1)) + (n05 * db02(n-2)) 
 * n0x is the coefficients of the filter. x = 0...5
 * db0y is the delay Buffer. y = 0...2
 * Filter is designed that cascaded form, therefore above formula repeated to reach required filter
 * order (Eg: Three times above formula repeated to achieve filter order 6)
 *
 * \param           IBUF_pst        Pointer to the structure containing the base address, index and
 *                                 length of circular buffer of input(1Q15 format)
 * \param           OBUF_pst        Pointer to the structure containing the base address, index and
 *                                 length of circular buffer of output(1Q15 format)
 * \param           NumNewVal_u16  The number of new inputs in the input circular buffer
 * \param           FilPar_ps16    Pointer to the array of filter coefficient(1Q15 format) 
 * \param           FilOrder_u16   Filter order(>=2 and <= 10)
 * \param           FilDelBuf_ps16 Pointer to the array of delay buffer(1Q15 format) 
 * \seealso         SrvX_IirCircubuf_t
 ***************************************************************************************************
 */
#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)&& (SRVX_MPCZ425_ENABLE == 1)  
    void SrvX_IirFilterCalc_S16(SrvX_IirCircubuf_t* IBUF_pst, SrvX_IirCircubuf_t* OBUF_pst, 
                                uint16 NumNewVal_u16, sint16 *FilPar_ps16, uint16 FilOrder_u16, 
                                sint16 *FilDelBuf_ps16)                              
    {   
        
            SrvX_IirFilterCalc_MPCZ425_S16_inline(IBUF_pst, OBUF_pst, NumNewVal_u16, FilPar_ps16, FilOrder_u16, 
                                   FilDelBuf_ps16);
            
       
    }
#endif

