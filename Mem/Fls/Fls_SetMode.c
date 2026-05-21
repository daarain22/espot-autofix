/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Fls$
 * $Class_____:C$
 * $Name______:Fls_SetMode$
 * $Variant___:AR40.3.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FLS
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fls.h"
#if (FLS_DEV_ERROR_DETECT != FALSE)
    #include "Det.h"
#endif
#include "Fls_Prv.h"


#if (FLS_SET_MODE_API != FALSE)
/**
 *********************************************************************
 *  Fls_SetMode(): Set the FLS internal mode
 *
 *  The internal FLS mode influences the number of bytes to be
 *  written or read during one Fls_Main() function call.
 *  The number of bytes in both modes is configurable.
 *
 * \param    Mode:  MEMIF_MODE_SLOW or
 *                  MEMIF_MODE_FAST
 * \return
 * \retval   none
 * \seealso
 * \usedresources
 *********************************************************************
 */
void Fls_SetMode(MemIf_ModeType Mode)
{
    #if(FLS_DEV_ERROR_DETECT != FALSE)
    if(Fls_Rb_stSuspend_en == FLS_RB_ST_SUSPEND_IDLE_E)
    {
        /* Check whether the FLS is currently busy */
        if(Fls_Rb_DetCheckBusy(FLS_SID_SETMODE, Fls_Rb_Order_Idx_u8) != E_OK)
        {
            return;
        }
    }
    /* FLS_DEV_ERROR_DETECT == STD_ON */
    #endif

    /* Check whether the user parameters are valid */
    if((Mode == MEMIF_MODE_SLOW) || (Mode == MEMIF_MODE_FAST))
    {
        /* Set the flash driver's application mode */
        Fls_Mode = Mode;
    }
}
/* FLS_SET_MODE_API */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
