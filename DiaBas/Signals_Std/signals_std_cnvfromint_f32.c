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
 * Conversion (linear only) of an internal float value to it's external representation. For floating
 * point numbers, limiting of external value is not applicable, hence not done!
 *
 * Converts an internal float value to it's external representation
 *
 * \param       Val     Value that is converted
 * \param       SigNum  Signal number that this value is corresponding to
 * \param       Norm    Normalization value, selects which conversion formula is used to convert
 *                      the internal value to it's external representation.
 * \return      Returns the converted value
 ***************************************************************************************************
 */

#if (SIGNALS_FLOAT_SUPPORTED == 1)
real32 Signals_CnvFromInt_f32(real32 Val, Signals_Num_t SigNum, Signals_NormType_t Norm)
{
    sint64              Temp;
    real32              Result = Signals_floatSigNotSupported; /* Default error init. */
    Signals_CnvIdx_t    CnvIdx;
    uint8 idx_u8;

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

                    if(CnvLinTmp.Fac != 0L)
                    {
                        /* Calculate 2 ^ CnvLinTmp.Norm */
                        Temp = 1;
                        for (idx_u8 = 0; idx_u8 < CnvLinTmp.Norm; idx_u8++)
                        {
                            Temp = (sint64)(((uint64)Temp) << 1);
                        }
                        /* Convert the internal value to external value by multiplying the real
                         * factor and adding the offset */
                        Result = ((Val * SrvF_Sint64ToReal32((sint64)CnvLinTmp.Fac)) / SrvF_Sint64ToReal32(Temp))
                                 + SrvF_Sint64ToReal32((sint64)CnvLinTmp.Ofs);
                    }
                }
            }
            else
            {
                /*
                 ***********************************************************************************
                 Non applicable conversion...
                 ***********************************************************************************
                */
                if(Signals_FloatNonApplCnvIdxValid(CnvIdx))
                {
                    /* Linear, non-applicable conversion                            */

                    /* The check for factor == 0 is removed here and if the factor is
                     * zero then the value of the offset is always returned after the
                     * conversion */

                    /* Convert the internal value to external value by multiplying with
                     * factor and adding the offset. The Factor and offset are stored in the
                     * structure Signals_CnvTabLin_F */
                    Result = ((Val * (Signals_GetFac_F(CnvIdx))) +
                            Signals_GetOfs_F(CnvIdx));

                }
            }
        }
    }
    return Result;
}
#endif
