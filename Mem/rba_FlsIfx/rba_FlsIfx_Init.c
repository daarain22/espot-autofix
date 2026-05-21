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
 * $Name______:rba_FlsIfx_Init$
 * $Variant___:AR40.5.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

/**
 **********************************************************************************************************************
 * \moduledescription
 *           LLD for Infineon TriCore Flash
 *
 * \scope    INTERN
 **********************************************************************************************************************
 */

/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "rba_FlsIfx.h"

#ifdef RBA_FLSIFX_FLASH
#include "rba_Reg.h"
#include RBA_REG_FLASH_H
#include "rba_FlsIfx_Prv.h"


/*
 *********************************************************************
 * Global Variables
 *********************************************************************
 */


/**
 *********************************************************************
 * rba_FlsIfx_Init(): Init function for the IFX LLD
 *
 * This functions inits the IFX flash. This should be called first
 * before any other flash functions are called.
 *
 * \param    none
 * \retval   FLS_RB_ST_OK_E      : Init successful
 * \retval   FLS_RB_ST_ERROR_E   : Flash Operation Error
 * \seealso
 * \usedresources
 *********************************************************************
 */
#if(RBA_FLS_HSM_ACTIVE == FALSE)
Fls_Rb_stReturn_ten rba_FlsIfx_Init(void)
{
    /* If a Flash Operation Error occurs a general error during the firmware execution happened. */
    /* A Clear Status Command would only clear the OPER Flag but don't solve the problem. */
    /* This bit is not cleared with application reset, but with power-on reset. Therefore the driver always returns with an error. */
    if(rba_Reg_GetBit(FLASH0, FSR, FSR_OPER) != FALSE)
    {
        return FLS_RB_ST_ERROR_E;
    }
    else
    {
        /* Write clear status command in order to clear the FSR error flags */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
        *(Fls_AddressType*)(RBA_FLSIFX_DF0_BASE_ADR + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

        return FLS_RB_ST_OK_E;
    }
}

#else

Fls_Rb_stReturn_ten rba_FlsIfx_Init(void)
{
    #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))

    /* MISRA RULE 11.3 VIOLATION: SFR value needs to be backuped */
    uint32 xSAHBASE_temp = RBA_REGHSM_BRIDGE->SAHBASE;              /* Safe the current Single-Access base register */

    /* If a Flash Operation Error occurs a general error during the firmware execution happened. */
    /* A Clear Status Command would only clear the OPER Flag but don't solve the problem. */
    /* This bit is not cleared with application reset, but with power-on reset. Therefore the driver always returns with an error. */
    if((rba_Reg_GetBit(FLASH0, FSR,    FSR_OPER)    != FALSE) ||    /* This bit is not set by program/erase operations initiated by the HSM interface. */
       (rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_OPER) != FALSE))
    {
        return FLS_RB_ST_ERROR_E;
    }
    else
    {
        /* Write command: clear status */
        /* -> Clear FSR.PROG and FSR.ERASE and the error flags of FSR */
        /* MISRA RULE 11.3 VIOLATION: SFR content needs to be set for a flash command write */
        RBA_REGHSM_BRIDGE->SAHBASE = RBA_FLSIFX_DF0_BASE_ADR;
        RBA_REGHSM_BRIDGE->SAHMEM[RBA_FLSIFX_OFFSET0_ADR / 4] = RBA_FLSIFX_CLRSTATUS_CMD;

        /* Write back the safed Single-Access base register */
        /* MISRA RULE 11.3 VIOLATION: SFR value needs to be restored */
        RBA_REGHSM_BRIDGE->SAHBASE = xSAHBASE_temp;

        /* Write clear status command in order to clear the HSMFSR error flags */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
        *(Fls_AddressType*)(RBA_FLSIFX_DF1_BASE_ADR + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

        return FLS_RB_ST_OK_E;
    }
    #else
    if(rba_Reg_GetBit(FLASH0, HSMFSR, HSMFSR_OPER) != FALSE)
    {
        return FLS_RB_ST_ERROR_E;
    }
    else
    {
        /* Write clear status command in order to clear the HSMFSR error flags */
        /* MISRA RULE 11.3 VIOLATION: Cast necessary for memory mapped flash command write */
        *(Fls_AddressType*)(RBA_FLSIFX_DF1_BASE_ADR + RBA_FLSIFX_OFFSET0_ADR) = RBA_FLSIFX_CLRSTATUS_CMD;

        return FLS_RB_ST_OK_E;
    }
    /* #if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR)) */
    #endif
}
/* RBA_FLS_HSM_ACTIVE */
#endif

/* RBA_FLSIFX_FLASH */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/
