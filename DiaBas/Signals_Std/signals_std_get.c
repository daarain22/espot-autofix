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
 * Reads an internal value from memory and converts it to the correct external representation.
 * This funciton does not care if the message type is is integer or float and returns value if the
 * external type is integer.
 *
 * \param       SigNum      Signalnumber
 * \param       Norm        Normalization value, selects which conversion formula is used to convert
 *                          the internal value to it's external representation.
 * \return      Returns the converted external value
 * \seealso     Signals_Num_t Signals_NormType_t
 ***************************************************************************************************
 */
uint32  Signals_Get(Signals_Num_t SigNum, Signals_NormType_t Norm)
{
    sint64  Temp;
    uint32  Result = Signals_SigNotSupported; /* Default error init. */
    uint32 Temp_Res;
    #if(SIGNALS_FLOAT_SUPPORTED == 1)
    real32 Temp_f;
    #endif
    uint16  CurrentVirtSignal;
    uint8 length_u8;
    Signals_SigType_t Type_Signal;
    /* Check the Signals class and execute action based on this                                   */
    switch (Signals_GetSignalClass(SigNum))
    {
        case(Signals_Class_Std):
        {

            #if(SIGNALS_FLOAT_SUPPORTED == 1)
            /* Standard Signal, check the norm value and also the message and external type
             * as only integer datatype and ext rep. signals can be handled by this interface!    */
            if((Signals_NormValid(Norm)) && (Signals_GetExtType(SigNum, Norm) != SIGNALS_EXT_REAL32))
            #else
            /* Standard Signal, check the norm value also                                         */
            if(Signals_NormValid(Norm))
            #endif
            {
                Type_Signal = (Signals_SigType_t)Signals_GetType(SigNum);
                length_u8 = (uint8)Signals_GetSigLngth(SigNum,Norm);
                #if(SIGNALS_FLOAT_SUPPORTED == 1)
                if ((Type_Signal == SIGNALS_REAL32 ))
                {
                    /* Internal message is of type real32 and the external type is integer */

                    /* Read the internal value of the message to a temporary variable*/
                    Temp_f = (*((const real32 *)(Signals_GetMsgPtr(SigNum))));

                    /* Apply the conversion to the internal value! */
                    Temp_f = Signals_CnvFromInt_f32(Temp_f, SigNum, Norm);

                    /* External type is not in real32, so convert this to an integer value.
                     * Currently there is no service to directly convert r32 to s64!! */
                    Temp = (sint64) SrvF_RealToInteger_R32_S32(Temp_f);

                    /* Limit the external integer value based on the external length, signed support! */
                    Result = Signals_LimExtVal(Temp, (uint8)length_u8, (bool)(Signals_SuppSignVals_Int(SigNum)));

                }
                else
                #endif
                {
                    #if (SIGNALS_BIT_DATATYPE_SUPPORTED==1)
                    /* First, check whether the signal is of type bit                                 */
                    if (Type_Signal == SIGNALS_BIT)
                    {
                        Temp = (sint64)Signals_GetBit(SigNum);
                    }
                    /* First, read the internal value                                                 */
                    else
                    #endif
                    {
                        Temp = Signals_GetIntFromAdr_s64(Signals_GetMsgPtr(SigNum), Type_Signal);
                    }


                    /* Convert value to external representation                                       */
                    Result = Signals_CnvFromInt_s64(Temp, SigNum, Norm, length_u8);
                }

            }
            else
            {
                /* Norm value isn't valid - return default value                                  */
                Result = Signals_SigNotSupported;
            }
        }
        break;
        case(Signals_Class_MCSP):
        {
            /* Bit Combiner Signal, call the auto generated Get function for this                 */
            Result = Signals_GetBitComb(SigNum);
        }
        break;
        case(Signals_Class_Virtual):
        {
            CurrentVirtSignal = SigNum - SIGNALS_OFSVIRTSIGNUM;

            /* Virtual Signal                                                                     */
            /* Call the virtual function and store it's return value                              */
            if ((Signals_VirtFct_CA[CurrentVirtSignal].Fct_p32) != NULL)
            {
                Result = (*(Signals_VirtFct_CA[CurrentVirtSignal].Fct_p32))(
                            Signals_VirtFct_CA[CurrentVirtSignal].Param_s32);
            }
        }
        break;
        case(Signals_Class_FId):
        {
            /*FId Status Signal*/
            /*Read the permission status of the FID and put it in 6th bit and send it to tester */
            Temp_Res = (uint32)DSM_GetDscPermission(*(Signals_Fid_tab[(SigNum - SIGNALS_OFSFIDSIGNUM)].FId_name));
            Result = (Temp_Res << SIGNALS_FID_PRMS_ST_MASK);
        }
        break;
        case(Signals_Class_Invalid): default:
        {
            /* Invalid Signal or Unknown Signal class                                             */
            Result = Signals_SigNotSupported;
        }
        break;
    }

    return Result;
}
