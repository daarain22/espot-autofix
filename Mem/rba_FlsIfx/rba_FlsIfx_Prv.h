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
 * $Class_____:H$
 * $Name______:rba_FlsIfx_Prv$
 * $Variant___:AR40.5.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_FLSIFX_PRV_H                                 	/* protect multiple includes              */
#define RBA_FLSIFX_PRV_H

/*!
 ***************************************************************************************************
 * \moduldescription
 *          Headerfile for LLD IFX Flash.
 *
 * \scope
 ***************************************************************************************************
 */


/*
 *********************************************************************
 * Includes
 *********************************************************************
 */
#include "Fls.h"

#ifdef RBA_FLSIFX_FLASH
#if(RBA_FLS_HSM_ACTIVE != FALSE)
#include "rba_HsmJCo.h"
#endif
#include "Mcu.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* IFX Flash commands (data) */
#define RBA_FLSIFX_RESETTOREAD_CMD          0x000000F0ul
#define RBA_FLSIFX_PAGEMODE_PFLASH_CMD      0x00000050ul
#define RBA_FLSIFX_PAGEMODE_DFLASH_CMD      0x0000005Dul
#define RBA_FLSIFX_USER0_CMD                0x00000000ul
#define RBA_FLSIFX_USER1_CMD                0x00000001ul
#define RBA_FLSIFX_USER5_CMD                0x00000005ul
#define RBA_FLSIFX_WR_PAGE_CMD              0x000000AAul
#define RBA_FLSIFX_WR_PAGE_ONCE_CMD         0x0000009Aul
#define RBA_FLSIFX_WR_PAGE_BURST_CMD        0x0000007Aul
#define RBA_FLSIFX_ER_LOG_SECTOR_CMD        0x00000050ul
#define RBA_FLSIFX_ER_LOG_SECTOR_VER_CMD    0x0000005Ful
#define RBA_FLSIFX_RESUMEPROGERASE_CMD      0x000000CCul
#define RBA_FLSIFX_RESUMEPROT_CMD           0x000000F5ul
#define RBA_FLSIFX_CLRSTATUS_CMD            0x000000FAul
#define RBA_FLSIFX_UCB_PFLASH               0x00000000ul
#define RBA_FLSIFX_UCB_DFLASH               0xAF101000ul
#define RBA_FLSIFX_UCB_DFLASH_PRE           0xAF081000ul

// ToDo: IFX Dev2: In DF_EEPROM one erase command must erase at least 16 KByte -> 2x 8kB
#define RBA_FLSIFX_NUM_SEC_ERASE            0x00000001ul
#if(RBA_FLS_HSM_ACTIVE == FALSE)
#if((MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4) || (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV4_B))
#define RBA_FLSIFX_NUM_SEC_ERASE_8KDEL      0x00000010ul
#else
#define RBA_FLSIFX_NUM_SEC_ERASE_8KDEL      0x00000008ul
#endif
#else
#define RBA_FLSIFX_NUM_SEC_ERASE_HSM_DF     0x00000002ul
#endif
#define RBA_FLSIFX_BURSTPFPAGE_ALGNMNT      0x000000FFul        /* Define for address alignment for Burst write for PFlash */
#define RBA_FLSIFX_BURSTDFPAGE_ALGNMNT      0x0000001Ful        /* Define for address alignment for Burst write for DFlash */
#define RBA_FLSIFX_ERASED_VALUE             0x00000000ul        /* Erased state of the Flash */
#define RBA_FLSIFX_PHY_SEC_ALIGNMNT         0x00080000ul        /* Define to indicate the boundary of physical sector */

/* IFX Flash common commands (data) */
#define RBA_FLSIFX_HEAD0_CMD                0x00000000ul
#define RBA_FLSIFX_HEAD1_CMD                0x000000A0ul
#define RBA_FLSIFX_HEAD2_CMD                0x00000080ul
#define RBA_FLSIFX_HEAD3_CMD                0x00000070ul


/* IFX Flash commands (address) */
#define RBA_FLSIFX_LOADPAGE_ADR0            0x000055F0ul
#define RBA_FLSIFX_LOADPAGE_ADR1            0x000055F4ul
#define RBA_FLSIFX_DIS_PROTECTION_ADR       0x0000553Cul


/* IFX Flash common commands (address) */
#define RBA_FLSIFX_OFFSET0_ADR              0x00005554ul
#define RBA_FLSIFX_OFFSET1_ADR              0x0000AA50ul
#define RBA_FLSIFX_OFFSET2_ADR              0x0000AA58ul
#define RBA_FLSIFX_OFFSET3_ADR              0x0000AAA8ul

/* Status of polling function */
#define RBA_FLSIFX_POLL_READY               0x00                /* Erasing has finished     */
#define RBA_FLSIFX_POLL_BUSY                0x01                /* Erasing is still active  */
#define RBA_FLSIFX_POLL_ERROR               0x02                /* Erasing error            */

/* IFX ENDINIT modification definitions */
#define RBA_FLSIFX_ENDINIT_RESET            0x00
#define RBA_FLSIFX_ENDINIT_SET              0x01


/*
 ***************************************************************************************************
 * Externals
 ***************************************************************************************************
 */
extern uint16 rba_FlsIfx_Poll(void);

#if (defined(RBA_FLSIFX_PF0_BASE_ADR) || defined(RBA_FLSIFX_PF1_BASE_ADR))
extern void rba_FlsIfx_ModifyEndInit(uint8 ActionType_uo, uint8 Watchdog_uo);
#endif

/* RBA_FLSIFX_FLASH */
#endif
/* RBA_FLSIFX_PRV_H */
#endif

/*<BASDKey>
**********************************************************************************************************************
* $History__:$
**********************************************************************************************************************
</BASDKey>*/

/*<BASDKey>
**********************************************************************************************************************
* End of header file: $Name___:$
**********************************************************************************************************************
</BASDKey>*/
