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
 * Reads an internal value from memory.
 *
 * \param       SigNum      Signalnumber
 * \return      Returns the unconverted internal value
 * \seealso     Signals_Num_t
 ***************************************************************************************************
 */
sint32 Signals_GetInt(Signals_Num_t SigNum)
{
    sint64  Temp;
    uint32  Temp_Res;
    sint32  Result;
    #if (SIGNALS_BIT_DATATYPE_SUPPORTED==1)
    Signals_SigType_t Temp_type;
    #endif

    /* Check the Signals class and execute action based on this                                   */
    switch (Signals_GetSignalClass(SigNum))
    {
        case(Signals_Class_Std):
        {
            #if (SIGNALS_FLOAT_SUPPORTED == 1)
            if(Signals_GetType(SigNum) != SIGNALS_REAL32 )
            #endif
            {
                #if (SIGNALS_BIT_DATATYPE_SUPPORTED==1)
                /*fetch the datatype of the signal*/
                Temp_type = (Signals_SigType_t)Signals_GetType(SigNum);

                /*call the Signals_GetBit if the signal is a bit type*/

                if (Temp_type == SIGNALS_BIT)
                    {
                        /*call the signals_getbit interface to read the bit value of the message*/
                        Result = (sint32)Signals_GetBit(SigNum);
                    }
                else
                    {
                #endif
                        /* Standard Signal, first- fetch the message value                                    */
                        Temp = Signals_GetIntFromAdr_s64(Signals_GetMsgPtr(SigNum), (Signals_SigType_t)Signals_GetType(SigNum));
                        Result = (sint32)Temp;

                #if (SIGNALS_BIT_DATATYPE_SUPPORTED==1)
                    }
                #endif
            }
            #if (SIGNALS_FLOAT_SUPPORTED == 1)
            else
            {
                /* This interface will not work with float signals, so return default value                    */
                Result = (sint32) Signals_SigNotSupported;
            }
            #endif
        }
        break;
        case(Signals_Class_MCSP):
        {
            /* Bit Combiner Signal, call the auto generated Get function for this                 */
            Result = (sint32)Signals_GetBitComb(SigNum);
        }
        break;
         case(Signals_Class_FId):
         {
            /*FId Status Signal*/
            /*Read the permission status of the FID and put it in 6th bit and send it to tester */
            Temp_Res = (uint32)DSM_GetDscPermission(*(Signals_Fid_tab[(SigNum - SIGNALS_OFSFIDSIGNUM)].FId_name));
            Result = (sint32) (Temp_Res << SIGNALS_FID_PRMS_ST_MASK);
         }
         break;
        case(Signals_Class_Virtual):
        {
            /* Virtual Signal, call the callback function                                         */
            Result = (sint32)(*(Signals_VirtFct_CA[(SigNum - SIGNALS_OFSVIRTSIGNUM)].Fct_p32))(
                                Signals_VirtFct_CA[(SigNum - SIGNALS_OFSVIRTSIGNUM)].Param_s32);
        }
        break;
        case(Signals_Class_Invalid): default:
        {
            /* Invalid Signal or unknown Signal class                                             */
            Result = (sint32)Signals_SigNotSupported;
        }
        break;
    }

    return Result;
}
