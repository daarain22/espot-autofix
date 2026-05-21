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
 * $Class_____:HT$
 * $Name______:Fls_Cfg$
 * $Variant___:AR40.4.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef _FLS_CFG_H
#define _FLS_CFG_H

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
#include "MemIf_Types.h"



/*
 ***************************************************************************************************
 * Type definition and enums
 ***************************************************************************************************
 */
/* General configuration items  */
#define FLS_DEFAULT_MODE                MEMIF_MODE_SLOW  /* Default FLS device mode after initialization */
#define FLS_CANCEL_API                  FALSE            /* Availability of the fls_cancel functionality */
#define FLS_COMPARE_API                 TRUE             /* Availability of the fls_compare functionality */
#define FLS_DEV_ERROR_DETECT            TRUE             /* Pre-processor switch for act./deact. of the DET */

#define FLS_GET_JOB_RESULT_API          TRUE             /* Availability of the fls get job result functionality */
#define FLS_GET_STATUS_API              FALSE            /* Availability of the fls_getstatus functionality */
#define FLS_SET_MODE_API      	        TRUE             /* Availability of the fls_setmode functionality */
#define FLS_VERSION_INFO_API            FALSE            /* Availability of the fls get version info functionality */
#define FLS_RB_BLANK_CHECK_API          TRUE             /* Activation of blank check functionality */
#define FLS_RB_SUSPEND_API              FALSE            /* Activation of the suspend/resume functionality */
#define FLS_RB_ROBUST_PROG_STATUS_API   TRUE             /* Activation of the robust prog functionality */

/* Address and length type */
#define Fls_AddressType                 uint32           /* Address type of target device */
#define Fls_LengthType   	    	    uint32           /* Length type of target device */

/* AUTOSAR version information  */
#define FLS_AR_RELEASE_MAJOR_VERSION    4                /* AR release major version */
#define FLS_AR_RELEASE_MINOR_VERSION    0                /* AR release minor version */
#define FLS_AR_RELEASE_PATCH_VERSION    2                /* AR patch version */

/* SW version information   */
#define FLS_SW_MAJOR_VERSION   	        6                /* SW major version */
#define FLS_SW_MINOR_VERSION   	        0                /* SW minor version */
#define FLS_SW_PATCH_VERSION            0                /* SW patch version */

/* Additional defines */
#define FLS_VENDOR_ID   	    	    0x06             /* Vendor ID BOSCH */
#define FLS_MODULE_ID   	    	    92               /* Module ID FLS */
#define FLS_INSTANCE_ID   	    	    0x00000000       /* Instance ID FLS */
#define FLS_RB_NUM_DEVICES   		    1                /* Number of configured FLS devices (banks) */
#define FLS_RB_QUEUE_SIZE   		    1                /* Queue size */
#define FLS_RB_CANCEL_IDX   		    0                /* Queue index for Cancel order (only used in case the Cancel API is active) */
#define FLS_RB_SUSPEND_IDX   		    0                /* Queue index for Suspend order (only used in case the Suspend API is active) */
#define FLS_RB_PAGE_SIZE_MAX   		    8                /* Maximum number of bytes for one single page */


/*
 ***************************************************************************************************
 * Types and Defines for configured LLDs
 ***************************************************************************************************
 */
/* General flash defines */

#define RBA_FLSIFX_FLASH                                 /* Flash type configured */
#define RBA_FLS_HSM_ACTIVE              FALSE            /* Availability of HSM Flash */
#define RBA_FLS_MIN_ERASE_AMOUNT_DF     0x20000          /* Minimum erase amount */
#define RBA_FLS_MIN_ERASE_AMOUNT_HSM_DF 0x4000           /* Minimum erase amount for HSM DFlash */
#define RBA_FLSIFX_DF0_BASE_ADR         0xAF000000       /* IFX Flash common order address */
#define RBA_FLSIFX_DF1_BASE_ADR         0xFF110000       /* IFX Flash common order address for HSM */

/* Define FSR register field name for Bit Errors */
#define RBA_FLSIFX_FSR_CORPFBERR        FSR_PFDBER       /* Correctable bit error in PFlash */
#define RBA_FLSIFX_FSR_CORDFBERR        FSR_DFDBER       /* Correctable bit error in DFlash */
#define RBA_FLSIFX_FSR_UNCORPFBERR      FSR_PFMBER       /* Uncorrectable bit error in PFlash */
#define RBA_FLSIFX_FSR_UNCORDFBERR      FSR_DFMBER       /* Uncorrectable bit error in DFlash */

/* Define burst settings */
#define RBA_FLS_PFLASH_WR_BURST_MAX     0x100uL          /* Amount of bytes that can be written via PFlash burst command */
#define RBA_FLS_DFLASH_WR_BURST_MAX     0x20uL           /* Amount of bytes that can be written via DFlash burst command */
#define RBA_FLS_WORDLINE_SIZE           512              /* Word-line size in PFlash / DFlash */

/* Define FSR register field names and bits for the suspend functionality */
#define RBA_FLSIFX_MARD_REG             MARD             /* Standard MARD register */
#define RBA_FLSIFX_SPND_BIT             MARD_SPND        /* Suspend control bit for a controller without HSM support */
#define RBA_FLSIFX_HSMMARD_REG          HSMMARD          /* HSM MARD register */
#define RBA_FLSIFX_HSMSPND_BIT          MARD_SPND        /* Suspend control bit for a controller with HSM support */
#define RBA_FLSIFX_HSMFSR_REG           HSMFSR           /* HSM FSR register */
#define RBA_FLSIFX_HSMFSRSPND_BIT       FSR_SPND         /* Suspend status bit for a controller with HSM support */
#define RBA_FLSIFX_FSR_REG              FSR              /* Standard FSR register */
#define RBA_FLSIFX_FSRSPND_BIT          FSR_SPND         /* Suspend status bit for a controller without HSM support */


/*
 ***************************************************************************************************
 * Externals
 ***************************************************************************************************
 */


/* _FLS_CFG_H */
#endif
