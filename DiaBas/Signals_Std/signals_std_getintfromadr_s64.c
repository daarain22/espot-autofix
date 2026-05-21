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
 * Read an internal value.
 *
 * Read an internal value from memory.
 *
 * \param           Msg_ad  Pointer to internal value
 * \param           SigType Data type of internal value
 * \return          Returns the (unconverted) internal value
 * \seealso         Signals_SigType_t
 ***************************************************************************************************
 */
sint64 Signals_GetIntFromAdr_s64(const void* Msg_ad, Signals_SigType_t SigType)
{
    sint64  Result;

    /* Now read content of ECU label and cast to correct type                                     */
    switch (SigType)
    {
        case  SIGNALS_SINT16 :
        {
            Result = (sint64)(*((const sint16 *)(Msg_ad)));
        }
        break;
        case  SIGNALS_UINT16 :
        {
            Result = (sint64)(*((const uint16 *)(Msg_ad)));
        }
        break;
        case  SIGNALS_SINT8 :
        {
            Result = (sint64)(*((const sint8 *)(Msg_ad)));
        }
        break;
        case  SIGNALS_UINT8 :
        {
            Result = (sint64)(*((const uint8 *)(Msg_ad)));
        }
        break;
        case  SIGNALS_SINT32 :
        {
            Result = (sint64)(*((const sint32 *)(Msg_ad)));
        }
        break;
        case  SIGNALS_UINT32 :
        {
            Result = (sint64)(*((const uint32 *)(Msg_ad)));
        }
        break;
        default:
        {
            Result = SIGNALS_DFLVAL;
        }
        break;
    }
    return Result;
}
