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
#include "signals_inf.h"


/**
 ***************************************************************************************************
 * Conversion from external to internal representation.
 *
 * Converts an external value to it's internal representation.
 *
 * \param       Val     Value that will be converted
 * \param       SigNum  Signal number that this value is corresponding to
 * \param       Norm    Normalization value, selects which conversion formula is used to convert
 *                      the internal value to it's external representation.
 * \return      Returns the converted value
 * \seealso     Signals_Num_t Signals_NormType_t
 ***************************************************************************************************
 */
sint32 Signals_CnvToInt(sint32 Val, Signals_Num_t SigNum, Signals_NormType_t Norm)
{
    sint32                  Result;                     /* Result Value                           */
    Signals_CnvIdx_t        CnvIdx;

    Result = (sint32)Signals_SigNotSupported;

    /* First check whether the signal number and the normalization value are within their ranges  */
    if((Signals_SigNumStd(SigNum) && Signals_NormValid(Norm)))
    {
        /* Get index for conversion formula from signal number and normalization variant          */
        CnvIdx = Signals_GetCnvIdx(SigNum, Norm);

        if(Signals_CnvIdxValid(CnvIdx))
        {
            /* Valid conversion index                                                             */
            if(Signals_IsCnvNonAppl(CnvIdx) == FALSE)
            {
                /* Applicable conversion...                                                       */
                if(CnvIdx <= SIGNALS_MAXLINCNVIDXAPPL)
                {
                    /* Linear and applicable conversion                                           */
                    /* Temporary variable for storing the linear conversion                       */
                    Signals_CnvFormLin_t    CnvLinTmp;

                    /* Fetch the applicable conversion formula                                    */
                    Signals_GetConvApplLin(CnvIdx, &CnvLinTmp);
                    /* Call the conversion                                                        */
                    Result = Signals_CnvToIntLin(Val, SigNum, CnvLinTmp.Fac,
                                                        CnvLinTmp.Ofs,
                                                        CnvLinTmp.Norm);
                }
                else
                {
                    /* Binary and applicable conversion..                                         */
                    /* Temporary value for storing the conversion formulae                        */
                    Signals_CnvFormBin_t    CnvBinTmp;

                    /* Fetch the applicable conversion formula                                    */
                    Signals_GetConvApplBin(CnvIdx, &CnvBinTmp);
                    /* Call the conversion                                                        */
                    Result = Signals_CnvToIntBin(Val, Signals_GetStrtPosByCnvForm(CnvBinTmp),
                                                        Signals_GetBitLngthByCnvForm(CnvBinTmp));
                }
            }
            else
            {
                /* Non applicable conversion...                                                   */
                if(Signals_IsBinaryCnv(CnvIdx) != FALSE)
                {
                    /* Binary conversion...                                                       */
                    Result = Signals_CnvToIntBin(Val, Signals_GetStrtPos(CnvIdx),
                                                      Signals_GetBitLngth(CnvIdx));
                }
                else
                {
                    /* Linear conversion...                                                       */
                    Result = Signals_CnvToIntLin(  Val, SigNum, Signals_GetFac(CnvIdx),
                                                        Signals_GetOfs(CnvIdx),
                                                        Signals_GetNorm(CnvIdx));
                }
            }
        }
    }
    return Result;
}
