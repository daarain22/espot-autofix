/*<RBHead>
 *************************************************************************
 * *
 * ROBERT BOSCH GMBH *
 * STUTTGART *
 * *
 * Alle Rechte vorbehalten - All rights reserved *
 * *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 * Administrative Information (automatically filled in by eASEE) *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
 </RBHead>*/

/**
 ***************************************************************************************************
 * Signals_CnvToIntAdvanced - Conversion from external to internal representation for standard
 *                            signals.
 *
 * Converts an external value to it's internal representation. This interface is valid for all
 * standard signals. Use this function and the function Signals_GetIntDatTyp to get the value and
 * the data type of the internal message.
 *
 * \param       SigNum_t          Signal number whose value should be converted.
 * \param       Norm_t            Normalization value, selects which conversion formula is used
 *                                to convert the exteranl value to it's internal representation.
 * \param       buffer_input_pu8  Pointer to the buffer which contains the value to be converted
 *                                in MSB first format.
 * \param       buffer_output_pu8 Pointer to the buffer for converted value, which will be filled
 *                                by signals in MSB first format.
 * \param       length_pu16       Number of bytes filled by Signals. It will have the length of
 *                                the internal data type. Possible values: 1,2 or 4. This is
 *                                valid only when the return is E_OK.
 * \param       MaxLength_u16     Maximum number of bytes that can be stored in buffer.
 *
 *
 *
 * \return      Returns success or failure of the conversion. E_OK. E_NOT_OK
 ***************************************************************************************************
 */

#include "common.h"
#include "signals_inf.h"
#include "signals_prot.h"

#if (DIABAS_IFFLOATSIG_SC == 1)
uint8 Signals_CnvToIntAdvanced(Signals_Num_t SigNum_t,
        Signals_NormType_t Norm_t,
        const uint8* buffer_input_pu8,
        uint8* buffer_output_pu8,
        uint16* length_pu16,
        uint16 MaxLength_u16)
{
    uint8 retVal_u8 = E_NOT_OK;
    /* Check if any of the pointers are NULL and Check if the signal number passed and the norm passed are valid */
    if ((buffer_input_pu8 != NULL) && (buffer_output_pu8 != NULL) && (length_pu16!= NULL) && (Signals_SigNumStd(SigNum_t)) && Signals_NormValid(Norm_t))
    {
        /* Initialise the Length */
        *length_pu16 = 0;
        Signals_CnvIdx_t CnvIdx_t = Signals_GetCnvIdx(SigNum_t, Norm_t);
        if(Signals_CnvIdxValid(CnvIdx_t) != FALSE)
        {
            #if SIGNALS_FLOAT_SUPPORTED == 1
            if (Signals_GetExtType(SigNum_t, Norm_t) == SIGNALS_EXT_REAL32)
            {
                /* Now the real32 value is given as the value to be converted. The actual value has to be obtained.
                 * Here the length is not checked as the value given has to always be 4 bytes long! */
                real32 value_r32 = DiaBas_GetR32FromByteBuffer(buffer_input_pu8);
                /* This value has to converted to its internal representation
                 * First check if Unit conversion was done for this type of signal. */
                 /* No checks are done to see if the value was limited as the original unlimited value cannot be
                 * determined.
                 */
                if (Signals_FloatUnitConversionNeeded(SigNum_t) != FALSE)
                {
                    /* Unit conversion was performed. This needs to be undone */
                    FloatSpecialConversionIndex_t conversion_index_t = Signals_GetFloatUnitConversionId(SigNum_t);
                    /* The value of the factor for unit conversion cannot be zero as this
                     * check is done when the signals_auto_conf.c file is generated */
                    value_r32 = (value_r32 - Signals_GetFloatUnitConvOffset(conversion_index_t,Norm_t))/(Signals_GetFloatUnitConvFactor(conversion_index_t,Norm_t));
                }
                /* The value is obtained after unit conversion (if applicable)! Now this value has to be
                 * converted to the corresponding internal value.
                 * First check the internal data type */
                if (Signals_GetType(SigNum_t) == SIGNALS_REAL32)
                {
                    /* Internal value is of type float. So no further conversions has to be done.
                     * Check if the length of the buffer is sufficient */
                    if (MaxLength_u16 >= 4)
                    {
                        DiaBas_SetR32ToByteBuffer(buffer_output_pu8,value_r32);
                        /* Conversion is done */
                        retVal_u8 = E_OK;
                        *length_pu16 = 4;
                    }
                }
                else
                {
                    /* The internal signal type is integer.
                     * Now the external value has to be converted to the corresponding internal value */
                    /* The value of the factor here cannot be zero as this
                     * check is done when the signals_auto_conf.c file is generated */
                    value_r32 =  ((value_r32 - Signals_GetOfs_F (CnvIdx_t)) / Signals_GetFac_F(CnvIdx_t));
                    /* Now this floating value has to be converted to the correct integer
                     * representation */
                    switch (Signals_GetType(SigNum_t))
                    {
                        case SIGNALS_SINT8 :
                        {
                            /* The length is 1 byte. Datatype is sint8 */
                            if (MaxLength_u16 >= 1)
                            {
                                sint8 value_s8 = SrvF_RealToInteger_R32_S8 (value_r32);
                                DiaBas_SetS8ToByteBuffer(buffer_output_pu8, value_s8);
                                *length_pu16 = 1;
                                retVal_u8 = E_OK;
                            }
                        }
                        break;
                        case SIGNALS_SINT16 :
                        {
                            /* The length is 2 byte. Datatype is sint16 */
                            if (MaxLength_u16 >= 2)
                            {
                                sint16 value_s16 = SrvF_RealToInteger_R32_S16 (value_r32);
                                DiaBas_SetS16ToByteBuffer(buffer_output_pu8, value_s16);
                                *length_pu16 = 2;
                                retVal_u8 = E_OK;
                            }
                        }
                        break;
                        case SIGNALS_SINT32 :
                        {
                            /* The length is 4 bytes. Datatype is sint32.*/
                            if (MaxLength_u16 >= 4)
                            {
                                sint32 value_s32 = SrvF_RealToInteger_R32_S32 (value_r32);
                                DiaBas_SetS32ToByteBuffer(buffer_output_pu8, value_s32);
                                *length_pu16 = 4;
                                retVal_u8 = E_OK;
                            }
                        }
                        break;
                        case SIGNALS_UINT8 :
                        {
                            /* The length is 1 byte. Datatype is uint8 */
                            if (MaxLength_u16 >= 1)
                            {
                                uint8 value_u8 = SrvF_RealToInteger_R32_U8 (value_r32);
                                *buffer_output_pu8 =  value_u8;
                                *length_pu16 = 1;
                                retVal_u8 = E_OK;
                            }
                        }
                        break;
                        case SIGNALS_UINT16 :
                        {
                            /* The length is 2 bytes. Datatype is uint16 */
                            if (MaxLength_u16 >= 2)
                            {
                                uint16 value_u16 = SrvF_RealToInteger_R32_U16 (value_r32);
                                DiaBas_SetU16ToByteBuffer(buffer_output_pu8, value_u16);
                                *length_pu16 = 2;
                                retVal_u8 = E_OK;
                            }
                        }
                        break;
                        case SIGNALS_UINT32 :
                        {
                            /* The length is 4 bytes. Datatype is uint32.*/
                            if (MaxLength_u16 >= 4)
                            {
                                uint32 value_u32 = SrvF_RealToInteger_R32_U32 (value_r32);
                                DiaBas_SetU32ToByteBuffer(buffer_output_pu8, value_u32);
                                *length_pu16 = 4;
                                retVal_u8 = E_OK;
                            }
                        }
                        break;
                        default :
                        {
                            /* Invalid datatype */
                             /* SIGNALS_BIT is not supported here as the build does not support an
                            internal bit to an external real conversion */
                        }
                        break;
                    }
                }
            }
            else
            #endif
            {
                /* Now the external type is integer. The internal value can be a float or an int value.
                 * First, the correct value has to be obtained from the buffer.
                 * So first find out the datatype of the external value. This is done by
                 * finding out the size of external value and then, whether the signal has support
                 * signed value set to YES. */
                sint64 value_s64; /* Variable to collect all the data */
                uint32 SigLngthBits;
                uint8 SigLngthBytes;
                retVal_u8 = E_OK; /* Set retVal to E_OK, so that only the negative cases have to be changed */

                /* Get the external length of the signal */
                /* The external data-type is not determined using the Signals_GetExtDatTyp interface as the
                 * Signals_GetExtDatTyp is not valid when the signals has an external length that is not a power of 2.
                 * But this interface (Signals_CnvToIntAdvanced) has to work, regardless of the external length. Hence,
                 * the size is determined in the below steps.
                 */
                SigLngthBits = Signals_GetSigLngth(SigNum_t,  Norm_t);

                if((SigLngthBits >= 1) && (SigLngthBits <=8))
                {
                    SigLngthBits = 8;
                }
                else if((SigLngthBits >= 9) && (SigLngthBits <=16))
                {
                    SigLngthBits = 16;
                }
                else if((SigLngthBits >= 17) && (SigLngthBits <=24))
                {
                    SigLngthBits = 24;
                }
                else if(SigLngthBits > 24)
                {
                    SigLngthBits = 32;
                }
                else
                {
                    SigLngthBits = 0;
                }
                /* Calculate the length of the signal in bytes */
                SigLngthBytes =(uint8) (((uint16)SigLngthBits) >> 3);
                switch(SigLngthBytes)
                {
                    /* If the function Signals_SuppSignVals_Int returns "1" this indicates that the signal
                     * has signed values supported and the data-type would be a signed one. */
                    case 1:
                    {
                        if (Signals_SuppSignVals_Int(SigNum_t))
                        {
                            /* The length is 1 byte. Datatype is sint8 */
                            value_s64 = (sint64)DiaBas_GetS8FromByteBuffer(buffer_input_pu8);
                        }
                        else
                        {
                            /* The length is 1 byte. Datatype is uint8 */
                            value_s64 = (sint64)*buffer_input_pu8;
                        }
                    }
                    break;

                    case 2:
                    {
                        if (Signals_SuppSignVals_Int(SigNum_t))
                        {
                            value_s64 = (sint64)DiaBas_GetS16FromByteBuffer(buffer_input_pu8);
                        }
                        else
                        {
                            value_s64 = (sint64)DiaBas_GetU16FromByteBuffer(buffer_input_pu8);
                        }
                    }
                    break;

                    case 3:
                    {
                        /* The length is 3 bytes. */
                        uint8 buffer_temp_Au8[4];
                        uint8 count_u8;
                        buffer_temp_Au8[0] = 0;
                        for(count_u8 = 1; count_u8 <= 3; count_u8++)
                        {
                            buffer_temp_Au8[count_u8] = buffer_input_pu8[count_u8 - 1];
                        }
                        if (Signals_SuppSignVals_Int(SigNum_t))
                        {
                            /* Datatype is considered as sint32. Sign extension needs to be done here */
                            if ((sint8)buffer_input_pu8[0] < (sint8)0)
                            {
                                /* A value of 0xff is appended here if the MSB of the 3 byte signal is negative to
                                 * perform sign extension. */
                                buffer_temp_Au8[0] = 0xff;
                            }
                            value_s64 = (sint64)DiaBas_GetS32FromByteBuffer(buffer_temp_Au8);
                        }
                        else
                        {
                            /* Datatype is considered as uint32 */
                            value_s64 = (sint64)DiaBas_GetU32FromByteBuffer(buffer_temp_Au8);
                        }

                    }
                    break;

                    case 4:
                    {
                        if (Signals_SuppSignVals_Int(SigNum_t))
                        {
                            /* the length is 4 byte. The datatype is sint32 */
                            value_s64 = (sint64)DiaBas_GetS32FromByteBuffer(buffer_input_pu8);
                        }
                        else
                        {
                            /* the length is 4 byte. The datatype is uint32 */
                            value_s64 = (sint64)DiaBas_GetU32FromByteBuffer(buffer_input_pu8);
                        }
                    }
                    break;

                    default:
                    {
                        value_s64 = 0;
                        retVal_u8 = E_NOT_OK;
                    }
                    break;
                }
                if (retVal_u8 == E_OK)
                {
                    /* Set the return back to the default value */
                    retVal_u8 = E_NOT_OK;
                    /* The value from the input buffer is now present in the variable value_s64.
                     * This value has to be converted to the correct internal representation. This
                     * is done by checking for the internal type first.
                     */
                    #if SIGNALS_FLOAT_SUPPORTED == 1
                    if (Signals_GetType(SigNum_t) == SIGNALS_REAL32)
                    {
                        /* The internal signal type is float. So the internal value has to be
                         * obtained using floating point arithmetic */
                        real32 value_r32 = SrvF_Sint64ToReal32(value_s64);
                        /* Check the kind of conversion applicable for this Signal */
                        if(Signals_IsCnvNonAppl(CnvIdx_t) != FALSE)
                        {
                            /* The conversion is of not of applicable conversion type */
                            /* The value of the factor here cannot be zero as this
                             * check is done when the signals_auto_conf.c file is generated */
                            value_r32= (((value_r32) - Signals_GetOfs_F(CnvIdx_t)) / Signals_GetFac_F(CnvIdx_t));
                        }
                        else
                        {
                            if(CnvIdx_t <= SIGNALS_MAXLINCNVIDXAPPL)
                            {
                                Signals_CnvFormLin_t    CnvLinTmp;
                                /* Fetch the applicable conversion formula */
                                Signals_GetConvApplLin(CnvIdx_t, &CnvLinTmp);
                                /* Check against zero is needed as this value is from a calibration parameter */
                                /* Calculate 2 ^ CnvLinTmp.Norm */
                                sint64 Temp_s64 = 1;
                                uint8 idx_u8;
                                for (idx_u8 = 0; idx_u8 < CnvLinTmp.Norm; idx_u8++)
                                {
                                    Temp_s64 = (sint64)(((uint64)Temp_s64) << 1);
                                }
                                /* Convert the external value to the internal value.
                                 * Check of factor == 0 is needed here as this cannot be done in the scripts. */
                                if (CnvLinTmp.Fac != 0)
                                {
                                    value_r32 = (((value_r32 - SrvF_Sint64ToReal32((sint64)CnvLinTmp.Ofs))* SrvF_Sint64ToReal32(Temp_s64)) / (SrvF_Sint64ToReal32((sint64)CnvLinTmp.Fac)));
                                }
                                else
                                {
                                    value_r32 = 0.0f;
                                }
                            }
                            else
                            {
                                value_r32 = 0.0f;
                            }
                        }
                        /* Conversion is done. Update the buffer */
                        if (MaxLength_u16 >= 4)
                        {
                            DiaBas_SetR32ToByteBuffer(buffer_output_pu8, value_r32);
                            retVal_u8 = E_OK;
                            *length_pu16 = 4;
                        }
                    }
                    else
                    #endif
                    {
                        /* The internal signal type is integer. So the internal value has to be
                         * obtained using integer arithmetic. */
                        value_s64 = Signals_CnvToInt((sint32)value_s64, SigNum_t, Norm_t);
                        /* This sint32 should be put into the buffer. the length of the buffer
                         * depends on the internal datatype of the signal. */
                        switch (Signals_GetType(SigNum_t))
                        {
                            case SIGNALS_SINT8 :
                            {
                                /* The length is 1 byte. Datatype is sint8 */
                                if (MaxLength_u16 >= 1)
                                {
                                    DiaBas_SetS8ToByteBuffer(buffer_output_pu8, (sint8)value_s64);
                                    *length_pu16 = 1;
                                    retVal_u8 = E_OK;
                                }
                            }
                            break;
                            case SIGNALS_SINT16 :
                            {
                                /* The length is 2 byte. Datatype is sint16 */
                                if (MaxLength_u16 >= 2)
                                {
                                    DiaBas_SetS16ToByteBuffer(buffer_output_pu8, (sint16)value_s64);
                                    *length_pu16 = 2;
                                    retVal_u8 = E_OK;
                                }
                            }
                            break;
                            case SIGNALS_SINT32 :
                            {
                                /* The length is 4 byteS. Datatype is sint32. */
                                if (MaxLength_u16 >= 4)
                                {
                                    DiaBas_SetS32ToByteBuffer(buffer_output_pu8, (sint32)value_s64);
                                    *length_pu16 = 4;
                                    retVal_u8 = E_OK;
                                }
                            }
                            break;
                            case SIGNALS_UINT8 :
                            {
                                /* The length is 1 byte. Datatype is uint8 */
                                if (MaxLength_u16 >= 1)
                                {
                                    *buffer_output_pu8 =  (uint8)value_s64;
                                    *length_pu16 = 1;
                                    retVal_u8 = E_OK;
                                }
                            }
                            break;
                            case SIGNALS_UINT16 :
                            {
                                /* The length is 2 bytes. Datatype is uint16 */
                                if (MaxLength_u16 >= 2)
                                {
                                    DiaBas_SetU16ToByteBuffer(buffer_output_pu8, (uint16)value_s64);
                                    *length_pu16 = 2;
                                    retVal_u8 = E_OK;
                                }
                            }
                            break;
                            case SIGNALS_UINT32 :
                            {
                                /* The length is 4 bytes. Datatype is uint32.*/
                                if (MaxLength_u16 >= 4)
                                {
                                    DiaBas_SetU32ToByteBuffer(buffer_output_pu8, (uint32)value_s64);
                                    *length_pu16 = 4;
                                    retVal_u8 = E_OK;
                                }
                            }
                            break;
                            case SIGNALS_BIT :
                            {
                                if (MaxLength_u16 >= 1)
                                {
                                    *buffer_output_pu8 =  (uint8)value_s64;
                                    *length_pu16 = 1;
                                    retVal_u8 = E_OK;
                                }
                            }
                            break;
                            default :
                            {
                                /* Invalid datatype */
                            }
                            break;
                        }
                    }
                }
            }
        }
    }
    return retVal_u8;
}
#endif
