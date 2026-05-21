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
 * Reads a float internal value from memory.
 *
 * \param       SigNum      Signalnumber
 * \return      Returns the unconverted float internal value
 * \seealso     Signals_Num_t
 ***************************************************************************************************
 */

#if (SIGNALS_FLOAT_SUPPORTED == 1)
real32 Signals_GetInt_F(Signals_Num_t SigNum)
{
    real32 Result_f = Signals_floatSigNotSupported; /* Default error init. */

    /* Check the Signals class and execute action based on this                                   */
    switch (Signals_GetSignalClass(SigNum))
    {
        case(Signals_Class_Std):
        {
                if(Signals_GetType(SigNum) == SIGNALS_REAL32 )
                {
                    /* Internal value in float, read the value */
                    Result_f = (*((const real32 *)(Signals_GetMsgPtr(SigNum))));

                }
        }
        break;
        case(Signals_Class_Invalid): default:
        {
            /* Invalid Signal or unknown Signal class                                             */
        }
        break;
    }

    return Result_f;
}
#endif
