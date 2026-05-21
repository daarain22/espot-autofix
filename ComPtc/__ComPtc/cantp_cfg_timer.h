/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\CanTp$
 * $Class_____:H_TPL$
 * $Name______:CanTp_Cfg_Timer$
 * $Variant___:AR40.8.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef __CANTP_CFG_TIMER_H__
#define __CANTP_CFG_TIMER_H__


/* This file shall be used only when the OS Timer is configured as AUTOSAR_SPECIFIC or PROJECT_SPECIFIC ,
 * This template shows the implementation for using Autosar OS and also Mcu counter,
 * the user shall take full responsibility of using this template */


/* Sample implementation for Mcu Counter usage */

#include "Mcu.h"
LOCAL_INLINE Std_ReturnType CanTp_GetCounterValue( const void *CounterId, uint32 *Value );

LOCAL_INLINE Std_ReturnType CanTp_GetCounterValue( const void *CounterId, uint32 *Value )
{
    PARAM_UNUSED(CounterId);

     *Value = (uint32) Mcu_Rb_GetTIM0;

    if (*Value != 0)
    {
        return E_OK;
    }
    else
    {
        return E_NOT_OK;
    }

}




#endif
/* FC_VariationPoint_START */
/*<BASDKey>
 **********************************************************************************************************************
 * $History___:
 *
 * AR40.8.0.0; 0     17.06.2014 NAL2KOR
 *
 *
 * $
 **********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
