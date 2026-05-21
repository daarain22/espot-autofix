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
 * Reads an internal value from memory and converts it to the correct external representation
 *
 * \param       SigNum      Signalnumber
 * \param       Norm        Normalization value, selects which conversion formula is used to convert
 *                          the internal value to it's external representation.
 * \param       Buffer      Pointer to buffer in order to store Signal value in
 * \param       Length      Pointer to length of the buffer in bytes, as length is set during runtime
 * \param       MaxLength   Maximum number of bytes that can be stored in buffer
 * \return      Returns status: E_OK. E_NOT_OK or E_PENDING
 * \seealso     Signals_Num_t Signals_NormType_t
 ***************************************************************************************************
 */
uint8  Signals_GetAdvanced(Signals_Num_t SigNum, Signals_NormType_t Norm,
        uint8* Buffer, uint16* Length, uint16 MaxLength)
{
    #if (SIGNALS_FLOAT_SUPPORTED == 1)
    real32 Result_f;
    #endif
    uint32  Result,SigLngthBits;
    uint16  CurrentAdvVirtSignal;
    uint16  SigLngthBytes;
    uint8   Status = E_NOT_OK;
    uint8   idxData_u8; /* Index used to copy the value to the buffer */
    Signals_SignalClass_t SigClass;

    /* Initialize the Length to 0, by defalut the error case! */
    *Length = 0;

    /* Check for Signal number validity */
    if(Signals_SigNumValid(SigNum) != (FALSE))
    {
        /* Get signal class */
        SigClass =  Signals_GetSignalClass(SigNum);

        /* Handle Array signals separately, with a dedicated interface */
        if(SigClass != Signals_Class_Array)
        {
            /* Handle Advanced Virtual Signals seperately */
            if(SigClass != Signals_Class_AdvVirtual)
            {
                /* Handle all other signals, or standard signals with both internal and exteral
                 * representation as integers. Check for Signal class is needed to avoid wrong
                 * memory access in the data structure of std. signals! */
                #if (SIGNALS_FLOAT_SUPPORTED == 1)
                if((SigClass != Signals_Class_Std) || (Signals_GetExtType(SigNum, Norm) != SIGNALS_EXT_REAL32))
                #endif
                {
                    /* Here the internal type of the signal is integer or float (if float signals
                     * are present in the project) but the external type is integer */

                    /* Read the signals value in integer format, this value is already converted and limited! */
                    Result = Signals_Get(SigNum,  Norm);

                    /* Get length in bits and bytes */
                    /* Signals_GetSigLngth is used as signum range is already filtered for array and
                     * invalid signal numbers and this avoids a function call! */
                    SigLngthBits = Signals_GetSigLngth(SigNum,  Norm);
                    /* Since it is possible for Bit Combiner Signals to return length not exactly fitting into bytes,
                        it has to be padded up to make correct number of bytes */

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
                    /* Any length more than 24 bits will be restricted to 4 bytes only as Signals_Get() can return a max
                       of 4 bytes. This is important for Normal Virtual signals with incorrect length configuration! */
                    else if(SigLngthBits > 24)
                    {
                        SigLngthBits = 32;
                    }
                    else
                    {
                        SigLngthBits = 0;
                    }
                    SigLngthBytes = (uint16) SigLngthBits >> 3;

                    /* Copy the value into buffer */

                    if(MaxLength >= SigLngthBytes)
                    {
                        if((Buffer != NULL) && (SigLngthBytes != 0))
                        {
                            /* Copy the contents of result to buffer in MSB format */
                            for(idxData_u8 = 0; idxData_u8 < (uint8)SigLngthBytes; idxData_u8++)
                            {
                                /* Copy the signal to buffer */
                                *Buffer = (uint8)(Result >>
                                        (uint32)(((SigLngthBytes-(uint8)1u)-(uint8)idxData_u8)*(uint8)8u));

                                /* Update the pointer to the next position */
                                Buffer++;

                            }
                            /* Set the status OK and update the length */
                            Status = E_OK;
                            *Length = SigLngthBytes;
                        }
                    }
                }
                #if (SIGNALS_FLOAT_SUPPORTED == 1)
                /* Only std. signals with external float representation come to this point.
                 * So, no check for signal class needed! */
                else if (Signals_GetExtType(SigNum, Norm) == SIGNALS_EXT_REAL32)
                {
                    /* Here the external rep. is float! */
                    Result_f = Signals_Get_F(SigNum, Norm);

                    /* Fill buffer and set length */
                    if (Buffer != NULL)
                    {
                        DiaBas_SetR32ToByteBuffer(Buffer, Result_f);
                        Status = E_OK;

                        /* Length of float signal is always 4 */
                        *Length = 4;
                    }
                }
                else
                {
                    /* Dummy else case */
                }
                #endif
            }
            /* Handle Advanced Virtual signals */
            else
            {
                /* Get the offset for Advanced Virtual signal data array */
                CurrentAdvVirtSignal = SigNum - SIGNALS_OFSADVVIRTSIGNUM;

                /* Check if the configured function is not NULL */
                if (Signals_VirtFctAdv_CA[CurrentAdvVirtSignal].Fct_p8 != NULL)
                {
                    /* Call the configured callback function */
                    Status = (*(Signals_VirtFctAdv_CA[CurrentAdvVirtSignal].Fct_p8))(Buffer, Length, MaxLength);
                }
            }
        }
        /* Handle Array signals */
        else
        {
            /* Read Array signals  */
            if(Signals_GetArrayValue(SigNum, MaxLength, Buffer) == SIGNALS_GET_I_SUCCEEDED_E)
            {
                /* Get length in bits and bytes */
                /* Signals_GetLngthExtnd( ) is used for Array signals! */
                SigLngthBits = Signals_GetLngthExtnd(SigNum,  Norm);
                SigLngthBytes = (uint16) SigLngthBits >> 3;

                /* Set status and length */
                Status = E_OK;
                *Length = SigLngthBytes;
            }
        }
    }
    return Status;
}
