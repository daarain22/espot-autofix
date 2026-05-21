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
 * Conversion from internal to external representation.
 *
 * Converts an internal value to it's external representation.
 *
 * \param       Val     Value that will be converted
 * \param       SigNum  Signal number that this value is corresponding to
 * \param       Norm        Normalization value, selects which conversion formula is used to convert
 *                          the internal value to it's external representation.
 * \param       Lim     Length in Bits that the value will be limited to
 * \return      Returns the converted value
 * \seealso     Signals_Num_t Signals_NormType_t
 ***************************************************************************************************
 */
uint32 Signals_CnvFromInt_s64(sint64 Val, Signals_Num_t SigNum, Signals_NormType_t Norm, uint8 Lim)
{
    uint32              Result;
    Signals_CnvIdx_t    CnvIdx;

    /* First check wether the signal number and the normalization value are within their ranges   */
    if((Signals_SigNumStd(SigNum) && Signals_NormValid(Norm)))
    {
        /* Read the conversion index that belongs to this signal                                  */
        CnvIdx = Signals_GetCnvIdx(SigNum, Norm);

        if(Signals_CnvIdxValid(CnvIdx) != FALSE)
        {
            /* Valid conversion index                                                             */
            if(Signals_IsCnvNonAppl(CnvIdx) == FALSE)
            {
                /*
                 ***********************************************************************************
                 Applicable conversion...
                 ***********************************************************************************
                */
                if(CnvIdx <= SIGNALS_MAXLINCNVIDXAPPL)
                {
                    /* Linear and applicable conversion                                           */
                    /* Temporary variable for storing the linear conversion                       */
                    Signals_CnvFormLin_t    CnvLinTmp;

                    /* Fetch the applicable conversion formula                                    */
                    Signals_GetConvApplLin(CnvIdx, &CnvLinTmp);

                    /* Call the conversion                                                        */
                    if(Signals_SuppSignVals_Int(SigNum) == FALSE)
                    {
                        Result = Signals_CnvFromIntLin_s64( Val,
                                                            CnvLinTmp.Fac,
                                                            CnvLinTmp.Ofs,
                                                            CnvLinTmp.Norm,
                                                            Lim);
                    }
                    else
                    {
                        Result = Signals_CnvFromIntLinSign_s64( Val,
                                                                CnvLinTmp.Fac,
                                                                CnvLinTmp.Ofs,
                                                                CnvLinTmp.Norm,
                                                                Lim);
                    }
                }
                else
                {
                    /* Binary and applicable conversion..                                         */
                    /* Temporary value for storing the conversion formulae                        */
                    Signals_CnvFormBin_t    CnvBinTmp;

                    /* Fetch the applicable conversion formula                                    */
                    Signals_GetConvApplBin(CnvIdx, &CnvBinTmp);

                    /* Call the conversion                                                        */
                    Result = Signals_CnvFromIntBin(  (sint32)(Val),
                                                    Signals_GetStrtPosByCnvForm(CnvBinTmp),
                                                    Signals_GetBitLngthByCnvForm(CnvBinTmp));
                }
            }
            else
            {
                /*
                 ***********************************************************************************
                 Non applicable conversion...
                 ***********************************************************************************
                */
                if(Signals_IsBinaryCnv(CnvIdx) != FALSE)
                {
                    /* Binary conversion...                                                       */
                    Result = Signals_CnvFromIntBin( (sint32)(Val),
                                                    Signals_GetStrtPos(CnvIdx),
                                                    Signals_GetBitLngth(CnvIdx));
                }
                else
                {
                    /* Linear conversion...                                                       */
                    if(Signals_SuppSignVals_Int(SigNum) == FALSE)
                    {
                        Result = Signals_CnvFromIntLin_s64( Val,
                                                            Signals_GetFac(CnvIdx),
                                                            Signals_GetOfs(CnvIdx),
                                                            Signals_GetNorm(CnvIdx),
                                                            Lim);
                    }
                    else
                    {
                        Result = Signals_CnvFromIntLinSign_s64( Val,
                                                                Signals_GetFac(CnvIdx),
                                                                Signals_GetOfs(CnvIdx),
                                                                Signals_GetNorm(CnvIdx),
                                                                Lim);
                    }
                }
            }
        }
        else
        {
            /* Invalid conversion index                                                           */
            Result = Signals_SigNotSupported;
        }

    }
    else
    {
        Result = Signals_SigNotSupported;
    }
    return Result;
}
