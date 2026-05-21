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
 * $Name______:rba_FlsJdp_Init$
 * $Variant___:AR40.4.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/**
 **********************************************************************************************************************
 * \moduledescription
 *           LLD for JDP McKinley Flash
 *
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fls.h"

#ifdef RBA_FLSJDP_FLASH
#include "rba_FlsJdp.h"
#include "rba_Reg.h"
#include RBA_REG_FLASH_H
#include "rba_FlsJdp_Prv.h"

/**
 *********************************************************************
 * rba_FlsJdp_Init(): Init function for the JDP LLD
 *
 * This functions inits the JDP flash. This should be called first
 * before any other flash function is called.
 *
 * \param    none
 * \return   none
 * \seealso
 * \usedresources
 *********************************************************************
 */
Fls_Rb_stReturn_ten rba_FlsJdp_Init(void)
{
    /* A short functional reset will "not" cause a abort of a erase / write execution!
     * The BAF Code is not executed as long a flash operation is running.
     * Because of that the DONE bit is always set at this point. */

    /* Reset all relevant Flash register */
    rba_FlsJdp_RegisterReset();

    /*  Return value will differ for different Llds */
    return (FLS_RB_ST_OK_E);
}
/* RBA_FLSJDP_FLASH */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
