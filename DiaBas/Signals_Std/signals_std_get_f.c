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
 * Reads an internal value.
 *
 * Reads an internal value from memory and converts it to the correct float external representation.
 *
 * \param       SigNum      Signalnumber
 * \param       Norm        Normalization value, selects which conversion formula is used to convert
 *                          the internal value to it's external representation.
 * \return      Returns the converted external value in float format
 * \seealso     Signals_Num_t Signals_NormType_t
 ***************************************************************************************************
 */

#if (SIGNALS_FLOAT_SUPPORTED == 1)
real32  Signals_Get_F(Signals_Num_t SigNum, Signals_NormType_t Norm)
{
    sint64 Temp_s64; /* Temporary variable to hold the result */
    real32 Result_f = Signals_floatSigNotSupported; /* Default error init. */
    Signals_CnvIdx_t CnvIdx;
    uint8 Status = E_NOT_OK;

    /* Check the Signals class and execute action based on this                                   */
    switch (Signals_GetSignalClass(SigNum))
    {
        case(Signals_Class_Std):
        {
            /* Standard Signal, check the norm value and also the message and external type
             * as only float datatype and ext rep. signals can be handled by this interface!      */
            if((Signals_NormValid(Norm)) && (Signals_GetExtType(SigNum, Norm) == SIGNALS_EXT_REAL32))
            {
                if ((Signals_GetType(SigNum) == SIGNALS_REAL32 ))
                {
                    /* Both internal and external representations are real32. */
                    Result_f = (*((const real32 *)(Signals_GetMsgPtr(SigNum))));
                    Status = E_OK;
                }
                else
                {
                    /* Internal data type is Integer and external is float */
                    /* Read the interal value */
                    Temp_s64 = Signals_GetIntFromAdr_s64(Signals_GetMsgPtr(SigNum), (Signals_SigType_t)Signals_GetType(SigNum));

                    /* Apply the conversion to the internal value! */
                    /* Read the conversion index that belongs to this signal                    */
                    CnvIdx = Signals_GetCnvIdx(SigNum, Norm);

                    if(Signals_FloatNonApplCnvIdxValid(CnvIdx))
                    {
                        /* Valid floating conversion index */

                        /* When the external type is float, applicable conversions are not valid */

                        /* Convert the value to real32 type! */
                        Result_f = SrvF_Sint64ToReal32(Temp_s64);

                        /* Linear, non-applicable conversion                            */
                        /* The check for factor == 0 is removed here and if the factor is
                         * zero then the value of the offset is always returned after the
                         * conversion */
                        /* Val = Val * factor + offset */
                        Result_f = ((Result_f * (Signals_GetFac_F(CnvIdx))) +
                                Signals_GetOfs_F (CnvIdx));
                        /* Set status to OK to check the limiting and unit conversion later */
                        Status = E_OK;
                    }

                }
                /* Check if the value is read */
                if (Status == E_OK)
                {
                    /* Reading and conversion of value is successful */
                    /* Check if unit conversion is needed for this signal */
                    if (Signals_FloatUnitConversionNeeded(SigNum))
                    {
                        /* Get the index of the conversion parameters in the structure */
                        FloatSpecialConversionIndex_t conversion_index_t = Signals_GetFloatUnitConversionId(SigNum);
                        /* Multiply the value with the factor and add the offset */
                        Result_f = (Result_f*Signals_GetFloatUnitConvFactor(conversion_index_t
                                ,Norm)) + Signals_GetFloatUnitConvOffset(conversion_index_t,Norm);
                    }
                    /* Check if the signal has external limits configured */
                    if (Signals_FloatLimitNeeded(SigNum))
                    {
                        /* Get the index of the limits in the structure */
                        FloatSpecialConversionIndex_t LimitIndex_t = Signals_GetFloatLimitId(SigNum);
                        /* Check if the value is lesser than the lower limit */
                        if (SrvF_IsLower_R32R32_B(Result_f,Signals_GetFloatExtLowLimit(LimitIndex_t,
                                Norm)))
                        {
                            /* Value is lower. Hence the value is restricted to the lower limit */
                            Result_f = Signals_GetFloatExtLowLimit(LimitIndex_t,Norm);
                        }
                        /* Check if the value is greater than the upper limit */
                        else if (SrvF_IsGreater_R32R32_B(Result_f,
                                Signals_GetFloatExtHighLimit(LimitIndex_t,Norm)))
                        {
                            /* Value is greater. Hence the value is restricted to the upper limit */
                            Result_f = Signals_GetFloatExtHighLimit(LimitIndex_t,Norm);
                        }
                        else
                        {
                            /* Dummy else case */
                        }
                    }
                }
            }
        }

    break;

        case(Signals_Class_Invalid): default:
        {
            /* Invalid Signal or Unknown Signal class                                             */
        }
        break;
    }
return Result_f;
}
#endif
