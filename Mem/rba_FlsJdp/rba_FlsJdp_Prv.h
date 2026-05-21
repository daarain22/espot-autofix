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
 * $Name______:rba_FlsJdp_Prv$
 * $Variant___:AR40.4.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

#ifndef RBA_FLSJDP_PRV_H                                 	/* protect multiple includes              */
#define RBA_FLSJDP_PRV_H

/*!
 ***************************************************************************************************
 * \moduldescription
 *          Headerfile for JDP McKinley Flash.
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

#include "rba_FlsJdp.h"
#ifdef RBA_FLSJDP_FLASH
#include "Fls_Prv.h"
#include "rba_BswSrv.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
/* Defines for determining the sector number for ensuring the gap between LSL and MSL registers */
#define RBA_FLSJDP_NUM_LOWADDR16K_SPACE     4

/* Status of polling function */
#define RBA_FLSJDP_POLL_READY               0x00ul              /* Polling has finished     */
#define RBA_FLSJDP_POLL_BUSY                0x01ul              /* Polling is still active  */
#define RBA_FLSJDP_POLL_ERROR               0x02ul              /* Polling error            */

/* JDP device type identifiers */
#if(RBA_FLS_HSM_ACTIVE == FALSE)                                /* The access to DFlash or PFlash of the HSM is prohibited for the HOST */
#define RBA_FLSJDP_DFLASH0                  0x00ul              /* JDP HOST DFLASH identifier */
#else
#define RBA_FLSJDP_DFLASH0_HSM              0x01ul              /* JDP HSM DFLASH identifier */
#define RBA_FLSJDP_PFLASH0_HSM              0x10ul              /* JDP HSM PFLASH identifier */
#define RBA_FLSJDP_UTEST                    0x11ul              /* JDP UTest identifier */
#endif
#define RBA_FLSJDP_PFLASH0                  0x20ul              /* JDP HOST PFLASH0 identifier */
#define RBA_FLSJDP_PFLASH1                  0x21ul              /* JDP HOST PFLASH1 identifier */

/* JDP devices specific internal private defines */
#define RBA_FLSJDP_ERASED_VALUE             0xFFFFFFFFul        /* JDP device default erase pattern */
#define RBA_FLSJDP_REG_RESET_VALUE          0xFFFFFFFFul        /* Reset value to be holded by the temp status variable */
#define RBA_FLSJDP_INTERLOCK_PATTERN        0xA5A5A5A5ul        /* Interlock pattern for locking erase order */
#define RBA_FLSJDP_QPAGE_ALGNMNT            0x0000007Ful        /* Define for Quad page alignment for Burst write (128 Byte) */
#define RBA_FLSJDP_PAGE_ALGNMNT             0x0000001Ful        /* Define for page alignment for Page Mode write (32 Byte) */
#define RBA_FLSJDP_PERFORM_SECT_UNLOCK      0X00ul              /* Perform unlock action on flash sectors before a high voltage access */
#define RBA_FLSJDP_PERFORM_SECT_LOCK        0X01ul              /* Perform lock action on flash sectors after a high voltage access */
#define RBA_FLSJDP_PERFORM_SECT_SELECT      0X10ul              /* Perform selection action on flash sectors before an erase operation */
#define RBA_FLSJDP_PERFORM_SECT_DESELECT    0X11ul              /* Perform de-selection action on flash sectors after an erase operation */

#define RBA_FLSJDP_SET_HSMCODE_SEC0         0x15ul              /* JDP HSM code sector register selection set bit */
#define RBA_FLSJDP_SET_HSMCODE_SEC1         0x1Aul              /* JDP HSM code sector register selection set bit */
#define RBA_FLSJDP_SET_HSMCODE_SECx         0x1Bul              /* JDP HSM code sector register selection set bit */
#define RBA_FLSJDP_SET_UTEST                0x1Ful              /* JDP UTest selection set bit */

#define RBA_FLSJDP_HSMCODE_SEC0_START       0x0060C000ul        /* Start address of first code sector of HSM */
#define RBA_FLSJDP_HSMCODE_SEC0_END         0x0060FFFFul        /* End address of first code sector of HSM */
#define RBA_FLSJDP_HSMCODE_SEC1_START       0x00610000ul        /* Start address of second code sector of HSM */
#define RBA_FLSJDP_HSMCODE_SEC1_END         0x0061FFFFul        /* End address of second code sector of HSM */
#define RBA_FLSJDP_HSMCODE_SEC2_START       0x00620000ul        /* Start address of third code sector of HSM */
#define RBA_FLSJDP_HSMCODE_SEC2_END         0x0062FFFFul        /* End address of third code sector of HSM */

/*
 ***************************************************************************************************
 * Externals
 ***************************************************************************************************
 */
extern uint16 rba_FlsJdp_Poll(uint16 numSector_u16);
extern void rba_FlsJdp_SelectionSequence(uint16 numSector_u16, uint8 actionType_u8);
extern void rba_FlsJdp_Lock_Sequence(uint16 numSector_u16, uint8 actionType_u8);
extern void rba_FlsJdp_RegisterReset(void);

/* RBA_FLSJDP_FLASH */
#endif
/* RBA_FLSJDP_PRV_H */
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
