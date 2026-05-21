/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2015 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\Fls$
 * $Class_____:CT$
 * $Name______:Fls_Cfg$
 * $Variant___:AR40.5.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef _FLS_CFG_C
#define _FLS_CFG_C

/**
 **********************************************************************************************************************
 * \moduledescription
 *           AUTOSAR FLS
 *           According to Document Version 3.0.0, Part of Release 4.0, Revision 2
 * \scope    INTERN
 **********************************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "Fls.h"
#include "Mcu.h"
#include "rba_Reg.h"
#include RBA_REG_FLASH_H
#include "rba_FlsIfx_Prv.h"
#include "rba_FlsIfx.h"
#include "Fls_Prv.h"



/*
 ***************************************************************************************************
 * Type definition and enums
 ***************************************************************************************************
 */
#define FLS_START_SEC_CONST_UNSPECIFIED
#include "Fls_MemMap.h"


/* Structure for flashable sectors and its description */
/* MISRA RULE 8.8 VIOLATION: This is no function declaration but a variable only with an external linkage */
const Fls_SectorDescriptor_tst RBA_FLSIFX_DFLASH0_SecDescr_cast [] =
{
    {
        6,                              /* Number of identical sectors */
        8,                              /* Page size */
        0x20000,                        /* Sector size */
        0xAF000000                      /* Sector start address */
    },
    {
        0, 0, 0, 0
    }
};



/* Structure for HW dependent Flash access information */
/* MISRA RULE 8.8 VIOLATION: This is no function declaration but a variable only with an external linkage */
const Fls_ProgDescriptor_tst RBA_FLSIFX_DFLASH0_ProgDescr_cst =
{
    &rba_FlsIfx_Prog,
    &rba_FlsIfx_Erase,
/* MISRA RULE 16.4 VIOLATION: This is not a function, declaration, hence no parameter identifiers necessary */
    &rba_FlsIfx_Read,
/* MISRA RULE 16.4 VIOLATION: This is not a function, declaration, hence no parameter identifiers necessary */
    &rba_FlsIfx_Compare,
    &rba_FlsIfx_Init,
    NULL_PTR,
    NULL_PTR,
/* MISRA RULE 16.4 VIOLATION: This is not a function, declaration, hence no parameter identifiers necessary */
    &rba_FlsIfx_BlankChk
};



/* General configuration descriptor */
/* MISRA RULE 8.8 VIOLATION: This is no function declaration but a variable only with an external linkage */
const Fls_ConfDescriptor_tst RBA_FLSIFX_DFLASH0_ConfDescr_cst =
{
    512,                                /* Fast mode - Max read */
    512,                                /* Normal mode - Max read */
    512,                                /* Fast mode - Max write */
    512                                 /* Normal mode - Max write */
};



/* Configuration table for available Flash modules */
Fls_ConfigType const Fls_ConfigTypes_cast [] =
{
    {
        RBA_FLSIFX_DFLASH0,             /* Device type */
        0x00000000,                     /* Sector number offset only for JDP and MPC devices */
        0xC0000,                        /* Total size in bytes */
        0x00000000,                     /* Erase pattern */
        &RBA_FLSIFX_DFLASH0_SecDescr_cast[0],
        &RBA_FLSIFX_DFLASH0_ProgDescr_cst,
        &RBA_FLSIFX_DFLASH0_ConfDescr_cst
    }
};


#define FLS_STOP_SEC_CONST_UNSPECIFIED
#include "Fls_MemMap.h"


/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */


/* _FLS_CFG_C */
#endif
