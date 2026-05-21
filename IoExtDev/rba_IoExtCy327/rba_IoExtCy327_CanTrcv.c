/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
*
*************************************************************************
* List Of Changes
*
* $History$
*
*
***************************************************************************************************
</RBHead>*/

//--------------------------------------------------------------------------------------------------------------------
//! \rba_comp rba_IoExtCy327
//! @{
//-------

//--------------------------------------------------------------------------------------------------------------------
//Includes
//--------------------------------------------------------------------------------------------------------------------

#include "rba_IoExtCy327.h"


#if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)

#include "rba_IoExtCy327_Prv.h"


#define  RBA_IOEXTCY327_START_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H


void rba_IoExtCy327_CanTrcvInit( void )
{
}


Std_ReturnType rba_IoExtCy327_CanTrcvSetOpMode( CanTrcv_TrcvModeType OpMode_en )
{
    boolean Mode_b;

    if(OpMode_en == CANTRCV_TRCVMODE_NORMAL)
    {
        Mode_b=TRUE;
    }
    else
    {
        Mode_b=FALSE;
    }
    return rba_IoExtCy327_Set_CanStby(Mode_b);

}

Std_ReturnType rba_IoExtCy327_CanTrcvGetOpMode( CanTrcv_TrcvModeType* OpMode_pen )
{
    boolean Mode_b = FALSE;
    Std_ReturnType RetVal_o;

    RetVal_o = rba_IoExtCy327_Get_CanStby(&Mode_b);
    if (Mode_b==TRUE)
    {
        *OpMode_pen = CANTRCV_TRCVMODE_NORMAL;
    }
    else
    {
        *OpMode_pen = CANTRCV_TRCVMODE_STANDBY;
    }
    return RetVal_o;
}

Std_ReturnType rba_IoExtCy327_CanTrcvGetBusWuReason( CanTrcv_TrcvWakeupReasonType* reason )
{
    boolean Wake_b = FALSE;
    Std_ReturnType RetVal_o = E_NOT_OK;
    RetVal_o = rba_IoExtCy327_GetReg_R_Wak_Can(&Wake_b);
    if(Wake_b == TRUE)
    {
        *reason = CANTRCV_WU_BY_BUS;       // Wakeup detected if bit is set
    }
    else
    {
        *reason = CANTRCV_WU_NOT_SUPPORTED;   // no wakeup detected if bit is not set
    }
    return RetVal_o;

}
/*
 *The below Api will always return E_NOT_OK, As in Cy327 there are two bit interfaces and
 *Device specific Wake up mode selection, which cannot be mapped w.r.t CanTrcv Autosar spec.
 *To set the mode, the bit interfaces needs to be accessed in IoSigPwr.
 */
Std_ReturnType rba_IoExtCy327_CanTrcvSetWakeupMode(  CanTrcv_TrcvWakeupModeType TrcvWakeupMode_en)
{
    Std_ReturnType RetVal_o=E_NOT_OK;

    if(TrcvWakeupMode_en==CANTRCV_WUMODE_CLEAR)
    {
        RetVal_o = E_NOT_OK;
    }
    if(TrcvWakeupMode_en == CANTRCV_WUMODE_DISABLE)
    {
        RetVal_o = E_NOT_OK;
    }
    if(TrcvWakeupMode_en == CANTRCV_WUMODE_ENABLE)
    {
        RetVal_o = E_NOT_OK;

    }
    return RetVal_o;
}

Std_ReturnType rba_IoExtCy327_CanTrcvCheckWakeup( void )
{
    boolean Wake_b = FALSE;
    Std_ReturnType RetVal_o = E_OK;

    (void)rba_IoExtCy327_GetReg_R_Wak_Can(&Wake_b);
    if(Wake_b == TRUE)
    {
        RetVal_o = E_OK;       // Wakeup detected if bit is set
    }
    else
    {
        RetVal_o = E_NOT_OK;   // no wakeup detected if bit is not set
    }
    return RetVal_o;
}
/*
 *API: rba_IoExtCy327_CanTrcvGetError
 *The 7th bit field will indicate the CAN_TOUT error,This bit field is not latched, i.e.
 *This 7th error bit field is cleared after
 *call of this API
 *Bit field for CAN erros
 *   CAN timeout error
 *   | CAN Low SVDD error
 *   | | CAN High SVDD error
 *   | | | CAN low SCG error
 *   | | | |
 *   | | | | CAN high SCG error
 *   | | | | | CAN low SCB error
 *   | | | | | | CAN high SCB error
 *   | | | | | | | reserved
 *   | | | | | | | |

 *  +-+-+-+-+-+-+-+-+
 *  | | | | | | | | |
 *  +-+-+-+-+-+-+-+-+
 *  |7 6 5 4|3 2 1 0|
 */
Std_ReturnType rba_IoExtCy327_CanTrcvGetError(uint32 *Error )
{
    boolean BitState_b;
    Std_ReturnType RetVal_o=E_OK;

    *Error=0;           /* Bit 0 reserved */

    if(rba_IoExtCy327_Get_CH_SCB(&BitState_b)==E_OK)
    {
        if(BitState_b == TRUE)
        {
            *Error |= RBA_IOEXTCY327_SET_CH_SCB_ERROR_BIT;
        }
    }
    else
    {
        RetVal_o=E_NOT_OK;
    }

    if(rba_IoExtCy327_Get_CL_SCB(&BitState_b)==E_OK)
    {
        if(BitState_b == TRUE)
        {
            *Error |= RBA_IOEXTCY327_SET_CL_SCB_ERROR_BIT;
        }
    }
    else
    {
        RetVal_o=E_NOT_OK;
    }

    if(rba_IoExtCy327_Get_CH_SCG(&BitState_b)==E_OK)
    {
        if(BitState_b == TRUE)
        {
            *Error |= RBA_IOEXTCY327_SET_CH_SCG_ERROR_BIT;
        }
    }
    else
    {
        RetVal_o=E_NOT_OK;
    }

    if(rba_IoExtCy327_Get_CL_SCG(&BitState_b)==E_OK)
    {
        if(BitState_b == TRUE)
        {
            *Error |= RBA_IOEXTCY327_SET_CL_SCG_ERROR_BIT;
        }
    }
    else
    {
        RetVal_o=E_NOT_OK;
    }

    if(rba_IoExtCy327_Get_CH_SVdd(&BitState_b)==E_OK)
    {
        if(BitState_b == TRUE)
        {
            *Error |= RBA_IOEXTCY327_SET_CH_SVDD_ERROR_BIT;
        }
    }
    else
    {
        RetVal_o=E_NOT_OK;
    }

    if(rba_IoExtCy327_Get_CL_SVdd(&BitState_b)==E_OK)
    {
        if(BitState_b == TRUE)
        {
            *Error |= RBA_IOEXTCY327_SET_CL_SVDD_ERROR_BIT;
        }
    }
    else
    {
        RetVal_o=E_NOT_OK;
    }

    if(rba_IoExtCy327_CanTout_b == TRUE)
    {
        *Error |= RBA_IOEXTCY327_SET_CAN_DOM_TIMOUT_BIT;
        rba_IoExtCy327_CanTout_b = FALSE;
    }
    if(rba_IoExtCy327_Get_Can_TOut(&BitState_b)==E_NOT_OK)
    {
        RetVal_o=E_NOT_OK;
    }


    return RetVal_o;
}

#define  RBA_IOEXTCY327_STOP_SEC_CODE
#include RBA_IOEXTCY327_MEMMAP_H

#endif /**end of #if (RBA_IOEXTCY327_CFG_MODULE_ACTIVE == STD_ON)**/

//! @}
