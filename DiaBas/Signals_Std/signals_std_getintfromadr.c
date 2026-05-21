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
sint32 Signals_GetIntFromAdr(void* Msg_ad, Signals_SigType_t SigType)
{
    sint32  Result;
    Signals_FreeAppl_t *Sig_ptr;

    /* Now read content of ECU label and cast to correct type                                     */
    switch (SigType)
    {
        case  SIGNALS_SINT16 :
        {
            Result = (sint32)(*((sint16 *)(Msg_ad)));
        }
        break;
        case  SIGNALS_UINT16 :
        {
            Result = (sint32)(*((uint16 *)(Msg_ad)));
        }
        break;
        case  SIGNALS_SINT8 :
        {
            Result = (sint32)(*((sint8 *)(Msg_ad)));
        }
        break;
        case  SIGNALS_UINT8 :
        {
            Result = (sint32)(*((uint8 *)(Msg_ad)));
        }
        break;
        /* SIGNALS_UINT32 is not handled, but if somebody use SIGNALS_UINT32
        than handle SIGNALS_UINT32 like SIGNALS_SINT32 */
        case  SIGNALS_SINT32 : case SIGNALS_UINT32 :
        {
            Result = *((sint32 *)(Msg_ad));
        }
        break;
        case SIGNALS_FREE_APPLICABLE_TYP:
        {
            /*Sig is free applicable. Read type and pointer to label from structure               */
            /*
            Msg_ad  = (((Signals_FreeAppl_t *)Msg_ad)->Msg_ad);
            SigType = ((Signals_FreeAppl_t *)Msg_ad)->SigTyp;
            */
            Sig_ptr = (Signals_FreeAppl_t *)(Msg_ad);
            Msg_ad  = Sig_ptr->Msg_ad;
            SigType = Sig_ptr->SigTyp;

            /* Now switch the data type again                                                     */
            switch (SigType)
            {
                case  SIGNALS_SINT16 :
                {
                    Result = (sint32)(*((sint16 *)(Msg_ad)));
                }
                break;
                case  SIGNALS_UINT16 :
                {
                    Result = (sint32)(*((uint16 *)(Msg_ad)));
                }
                break;
                case  SIGNALS_SINT8 :
                {
                    Result = (sint32)(*((sint8 *)(Msg_ad)));
                }
                break;
                case  SIGNALS_UINT8 :
                {
                    Result = (sint32)(*((uint8 *)(Msg_ad)));
                }
                break;
                /* SIGNALS_UINT32 are not handled, but if somebody use SIGNALS_UINT32
                than handle SIGNALS_UINT32 like SIGNALS_SINT32 */
                case  SIGNALS_SINT32 : case SIGNALS_UINT32 :
                {
                    Result = *((sint32 *)(Msg_ad));
                }
                break;
                default:
                {
                    Result = SIGNALS_DFLVAL;
                }
                break;
            }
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
