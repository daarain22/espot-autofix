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
 * Signals_GetIntAdvanced - Read the internal value of a signal onto a buffer
 *
 * This function reads the internal value of a signal and loads it onto a buffer. This interface
 * is valid for all signals.
 *
 * \param       SigNum_t             Signal number whose value should be converted.
 * \param       buffer_pu8           Buffer to which the internal value will be written in MSB
 *                                   format.
 * \param       length_pu16          Number of bytes filled by Signals. It will have the length of
 *                                   the internal data type. Possible values: 1,2 or 4. This is
 *                                   valid only when the return is E_OK.
 * \param       MaxLength_u16        Maximum number of bytes that can be stored in buffer.
 *
 *
 * \return      Returns success or failure of the read. E_OK. E_NOT_OK, E_PENDING
 ***************************************************************************************************
 */

#include "common.h"
#include "signals_inf.h"

#if (DIABAS_IFFLOATSIG_SC == 1)
uint8 Signals_GetIntAdvanced(Signals_Num_t SigNum_t,
        uint8* buffer_pu8,
        uint16* length_pu16,
        uint16 MaxLength_u16)
{
    uint8 retVal_u8 = E_NOT_OK;
    if((length_pu16 != NULL) && (buffer_pu8 != NULL))
    {
        /* Initialise the length */
        *length_pu16 = 0;
        /* Signals_GetSignalClass can verify the validity of the signal number passed. Hence no
         * need to check this again. */
        Signals_SignalClass_t Signal_Class_t = Signals_GetSignalClass(SigNum_t);
        if (Signal_Class_t == Signals_Class_Std)
        {
            /* The signal is of standard type.
             * Check the internal datatype. */
            #if SIGNALS_FLOAT_SUPPORTED == 1
            if(Signals_GetType(SigNum_t) == SIGNALS_REAL32 )
            {
                /* The internal type is float. Get the internal value of the signal */
                real32 value_r32 = Signals_GetInt_F(SigNum_t);
                /* Set the internal value to the buffer */
                if (MaxLength_u16 >= 4)
                {
                    /* Set the internal value to the buffer */
                    DiaBas_SetR32ToByteBuffer(buffer_pu8, value_r32);
                    /* Update the return parameters */
                    retVal_u8 = E_OK;
                    *length_pu16 = 4;
                }
            }
            else
            #endif
            {
                /* The internal type is integer */
                /* Call the Signals_GetInt interface to get the internal value of the signal */
                sint32 value_s32 = Signals_GetInt(SigNum_t);

                /* The internal value has to be filled into the buffer based on the data type of
                 * the message */
                switch (Signals_GetType(SigNum_t))
                {
                    case SIGNALS_SINT8 :
                    {
                        /* The length is 1 byte. Datatype is sint8 */
                        if (MaxLength_u16 >= 1)
                        {
                            /* Set the internal value to the buffer */
                            DiaBas_SetS8ToByteBuffer(buffer_pu8, (sint8)value_s32);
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
                            /* Set the internal value to the buffer */
                            DiaBas_SetS16ToByteBuffer(buffer_pu8, (sint16)value_s32);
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
                            /* Set the internal value to the buffer */
                            DiaBas_SetS32ToByteBuffer(buffer_pu8, (sint32)value_s32);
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
                            /* Set the internal value to the buffer */
                            *buffer_pu8 = (uint8)value_s32;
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
                            /* Set the internal value to the buffer */
                            DiaBas_SetU16ToByteBuffer(buffer_pu8, (uint16)value_s32);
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
                            /* Set the internal value to the buffer */
                            DiaBas_SetU32ToByteBuffer(buffer_pu8, (uint32)value_s32);
                            *length_pu16 = 4;
                            retVal_u8 = E_OK;
                        }
                    }
                    break;
                    case SIGNALS_BIT :
                    {
                        if (MaxLength_u16 >= 1)
                        {
                            *buffer_pu8 =  (uint8)value_s32;
                            *length_pu16 = 1;
                            retVal_u8 = E_OK;
                        }
                    }
                    break;
                    default :
                    {
                        /* Invalid datatype */
                        retVal_u8 = E_NOT_OK;
                    }
                    break;
                }
            }
        }
        else if (Signals_Class_Std != Signals_Class_Invalid)
        {
            /* All these types of signals can be handled by the Signals_GetAdvanced interface as
             * there is no "internal value" for these signals.
             * Signals_GetAdvanced is called  with the NORM as DIA as this factor is irrelevant for
             * these types of signals. */

            /* Types handled are: Signals_Class_MCSP, Signals_Class_Virtual, Signals_Class_AdvVirtual,
             * Signals_Class_Array and Signals_Class_FId */

            retVal_u8 = Signals_GetAdvanced(SigNum_t, SIGNALS_NORM_DIA, buffer_pu8, length_pu16, MaxLength_u16);
        }
        else
        {
            /* Nothing to do */
        }


    }
    /* No else case is needed for error as the return value is already set to E_NOT_OK */
    return retVal_u8;
}
#endif
