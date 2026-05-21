/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_SIUL2_JDP_DEV2_H
#define RBA_SIUL2_JDP_DEV2_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SIUL2_UL(x) x##UL

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SIUL2 on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 MIDR1;                                           //[0xFFFC0004] : SIUL2 MCU ID Register 1
    volatile uint32 MIDR2;                                           //[0xFFFC0008] : SIUL2 MCU ID Register 2
    volatile uint32 RESERVED0[1];                                    //[0xFFFC000C...0xFFFC000F] : reserved space
    volatile uint32 DISR0;                                           //[0xFFFC0010] : SIUL2 DMA/Interrupt Status Flag Register 0
    volatile uint32 RESERVED1[1];                                    //[0xFFFC0014...0xFFFC0017] : reserved space
    volatile uint32 DIRER0;                                          //[0xFFFC0018] : SIUL2 DMA/Interrupt Request Enable Register 0
    volatile uint32 RESERVED2[1];                                    //[0xFFFC001C...0xFFFC001F] : reserved space
    volatile uint32 DIRSR0;                                          //[0xFFFC0020] : SIUL2 DMA/Interrupt Request Select Register 0
    volatile uint32 RESERVED3[1];                                    //[0xFFFC0024...0xFFFC0027] : reserved space
    volatile uint32 IREER0;                                          //[0xFFFC0028] : SIUL2 Rising-Edge Interrupt Event Enable Register 0
    volatile uint32 RESERVED4[1];                                    //[0xFFFC002C...0xFFFC002F] : reserved space
    volatile uint32 IFEER0;                                          //[0xFFFC0030] : SIUL2 Falling-Edge Interrupt Event Enable Register 0
    volatile uint32 RESERVED5[1];                                    //[0xFFFC0034...0xFFFC0037] : reserved space
    volatile uint32 IFER0;                                           //[0xFFFC0038] : SIUL2 Interrupt Filter Enable Register 0
    volatile uint32 RESERVED6[1];                                    //[0xFFFC003C...0xFFFC003F] : reserved space
    volatile uint32 IFMCR[32];                                       //[0xFFFC0040...0xFFFC00BC] : SIUL2 Interrupt Filter Maximum Counter Register n
    volatile uint32 IFCPR;                                           //[0xFFFC00C0] : SIUL2 Interrupt Filter Clock Prescaler
    volatile uint32 RESERVED7[15];                                   //[0xFFFC00C4...0xFFFC00FF] : reserved space
    volatile uint16 UDR[64];                                         //[0xFFFC0100...0xFFFC017F] : User Defined Register
    volatile uint16 RESERVED8[96];                                   //[0xFFFC0180...0xFFFC023F] : reserved space
    volatile uint32 MSCR[1024];                                      //[0xFFFC0240...0xFFFC123C] : SIUL2 Multiplexed Single Configuration Output Register n
    volatile uint32 RESERVED9[48];                                   //[0xFFFC1240...0xFFFC12FF] : reserved space
    volatile uint8 GPDO[512];                                        //[0xFFFC1300...0xFFFC14FF] : SIUL2 GPIO Pad Data Output Register n
    volatile uint8 GPDI[512];                                        //[0xFFFC1500...0xFFFC16FF] : SIUL2 GPIO Pad Data Input Register n
    volatile uint16 PGPDO[32];                                       //[0xFFFC1700...0xFFFC173E] : SIUL2 Parallel GPIO Pad Data Out Register n
    volatile uint16 PGPDI[32];                                       //[0xFFFC1740...0xFFFC177E] : SIUL2 Parallel GPIO Pad Data In Register n
    volatile uint32 MPGPDO[32];                                      //[0xFFFC1780...0xFFFC17FF] : SIUL2 Masked Parallel GPIO Pad Data Out Register n
} rba_Reg_SIUL2_tst;

typedef struct
{
    volatile uint32 DIDR1;                                           //[0x0C800000] : BD_SIUL2 Device Identification Register 1
    volatile uint32 DIDR2;                                           //[0x0C800004] : BD_SIUL2 Device Identification Register 2
    volatile uint32 RESERVED0[62];                                   //[0x0C800008...0x0C8000FF]  Reserved Space
    volatile uint32 ISR;                                             //[0x0C800100] : BD_SIUL2 Initialization Status Register
    volatile uint32 RSR;                                             //[0x0C800104] : BD_SIUL2 Reset Status Register
} rba_Reg_SIUL2_BD_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_SIUL2_tst SIUL2_PD       RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SIUL2_BD_tst SIUL2_BD    RBA_REG_ATTR_MEM_BSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 0                      |              Bit 31
 *                                  +-- position
 *
 * Access mode flags:  r  - bit(field) can only be read
 *                     w  - bit(field) can only be written
 *                     rw - bit(field) can be read and written
 *                     h  - bit(field) can also be modified by hardware
 *                          (such as a status bit).
 *                          This symbol can be combined with rw or r
 *
 ***************************************************************************************************
 */

/* Compatibility macros */

#define RBA_REG_SIUL2_MIDR2_FAMILYNUM_POS    RBA_REG_SIUL2_MIDR2_FAMILxNUM_POS
#define RBA_REG_SIUL2_MIDR2_FAMILYNUM_LEN    RBA_REG_SIUL2_MIDR2_FAMILxNUM_LEN

/* End of Compatibility */

/* RBA_REG_SIUL2_MIDR1_MINOR_MASK (RO) */
#define RBA_REG_SIUL2_MIDR1_MINOR_MASK_POS                                 RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_MIDR1_MINOR_MASK_LEN                                 RBA_REG_SIUL2_UL(4)

/* RBA_REG_SIUL2_MIDR1_MAJOR_MASK (RO) */
#define RBA_REG_SIUL2_MIDR1_MAJOR_MASK_POS                                 RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_MIDR1_MAJOR_MASK_LEN                                 RBA_REG_SIUL2_UL(4)

/* RBA_REG_SIUL2_MIDR1_PKG (RO) */
#define RBA_REG_SIUL2_MIDR1_PKG_POS                                        RBA_REG_SIUL2_UL(10)
#define RBA_REG_SIUL2_MIDR1_PKG_LEN                                        RBA_REG_SIUL2_UL(5)

/* RBA_REG_SIUL2_MIDR1_ED (RO) */
#define RBA_REG_SIUL2_MIDR1_ED_POS                                         RBA_REG_SIUL2_UL(15)
#define RBA_REG_SIUL2_MIDR1_ED_LEN                                         RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_MIDR1_PARTNUM (RO) */
#define RBA_REG_SIUL2_MIDR1_PARTNUM_POS                                    RBA_REG_SIUL2_UL(16)
#define RBA_REG_SIUL2_MIDR1_PARTNUM_LEN                                    RBA_REG_SIUL2_UL(16)

/* RBA_REG_SIUL2_MIDR2_FAMILxNUM (RO) */
#define RBA_REG_SIUL2_MIDR2_FAMILxNUM_POS                                  RBA_REG_SIUL2_UL(8)
#define RBA_REG_SIUL2_MIDR2_FAMILxNUM_LEN                                  RBA_REG_SIUL2_UL(8)

/* RBA_REG_SIUL2_MIDR2_FLASH_SIZE_2 (RO) */
#define RBA_REG_SIUL2_MIDR2_FLASH_SIZE_2_POS                               RBA_REG_SIUL2_UL(23)
#define RBA_REG_SIUL2_MIDR2_FLASH_SIZE_2_LEN                               RBA_REG_SIUL2_UL(4)

/* RBA_REG_SIUL2_MIDR2_FLASH_SIZE_1 (RO) */
#define RBA_REG_SIUL2_MIDR2_FLASH_SIZE_1_POS                               RBA_REG_SIUL2_UL(27)
#define RBA_REG_SIUL2_MIDR2_FLASH_SIZE_1_LEN                               RBA_REG_SIUL2_UL(4)

/* RBA_REG_SIUL2_MIDR2_SF (RO) */
#define RBA_REG_SIUL2_MIDR2_SF_POS                                         RBA_REG_SIUL2_UL(31)
#define RBA_REG_SIUL2_MIDR2_SF_LEN                                         RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_DISR0_EIF2 (RW) */
#define RBA_REG_SIUL2_DISR0_EIF2_POS                                       RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_DISR0_EIF2_LEN                                       RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_DISR0_EIF1 (RW) */
#define RBA_REG_SIUL2_DISR0_EIF1_POS                                       RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_DISR0_EIF1_LEN                                       RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_DISR0_EIF0 (RW) */
#define RBA_REG_SIUL2_DISR0_EIF0_POS                                       RBA_REG_SIUL2_UL(9)
#define RBA_REG_SIUL2_DISR0_EIF0_LEN                                       RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_DIRER0_EIRE2 (RW) */
#define RBA_REG_SIUL2_DIRER0_EIRE2_POS                                     RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_DIRER0_EIRE2_LEN                                     RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_DIRER0_EIRE1 (RW) */
#define RBA_REG_SIUL2_DIRER0_EIRE1_POS                                     RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_DIRER0_EIRE1_LEN                                     RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_DIRER0_EIRE0 (RW) */
#define RBA_REG_SIUL2_DIRER0_EIRE0_POS                                     RBA_REG_SIUL2_UL(9)
#define RBA_REG_SIUL2_DIRER0_EIRE0_LEN                                     RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_DIRSR0_DIRSR2 (RW) */
#define RBA_REG_SIUL2_DIRSR0_DIRSR2_POS                                    RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_DIRSR0_DIRSR2_LEN                                    RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_DIRSR0_DIRSR1 (RW) */
#define RBA_REG_SIUL2_DIRSR0_DIRSR1_POS                                    RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_DIRSR0_DIRSR1_LEN                                    RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_DIRSR0_DIRSR0 (RW) */
#define RBA_REG_SIUL2_DIRSR0_DIRSR0_POS                                    RBA_REG_SIUL2_UL(9)
#define RBA_REG_SIUL2_DIRSR0_DIRSR0_LEN                                    RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_IREER0_IREE2 (RW) */
#define RBA_REG_SIUL2_IREER0_IREE2_POS                                     RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_IREER0_IREE2_LEN                                     RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_IREER0_IREE1 (RW) */
#define RBA_REG_SIUL2_IREER0_IREE1_POS                                     RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_IREER0_IREE1_LEN                                     RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_IREER0_IREE0 (RW) */
#define RBA_REG_SIUL2_IREER0_IREE0_POS                                     RBA_REG_SIUL2_UL(9)
#define RBA_REG_SIUL2_IREER0_IREE0_LEN                                     RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_IFEER0_IFEE2 (RW) */
#define RBA_REG_SIUL2_IFEER0_IFEE2_POS                                     RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_IFEER0_IFEE2_LEN                                     RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_IFEER0_IFEE1 (RW) */
#define RBA_REG_SIUL2_IFEER0_IFEE1_POS                                     RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_IFEER0_IFEE1_LEN                                     RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_IFEER0_IFEE0 (RW) */
#define RBA_REG_SIUL2_IFEER0_IFEE0_POS                                     RBA_REG_SIUL2_UL(9)
#define RBA_REG_SIUL2_IFEER0_IFEE0_LEN                                     RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_IFER0_IFE2 (RW) */
#define RBA_REG_SIUL2_IFER0_IFE2_POS                                       RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_IFER0_IFE2_LEN                                       RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_IFER0_IFE1 (RW) */
#define RBA_REG_SIUL2_IFER0_IFE1_POS                                       RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_IFER0_IFE1_LEN                                       RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_IFER0_IFE0 (RW) */
#define RBA_REG_SIUL2_IFER0_IFE0_POS                                       RBA_REG_SIUL2_UL(9)
#define RBA_REG_SIUL2_IFER0_IFE0_LEN                                       RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_IFMCRx_MAXCNTX (RW) */
#define RBA_REG_SIUL2_IFMCRx_MAXCNTX_POS                                   RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_IFMCRx_MAXCNTX_LEN                                   RBA_REG_SIUL2_UL(4)

/* RBA_REG_SIUL2_IFCPR_IFCP (RW) */
#define RBA_REG_SIUL2_IFCPR_IFCP_POS                                       RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_IFCPR_IFCP_LEN                                       RBA_REG_SIUL2_UL(4)

/* RBA_REG_SIUL2_SCR0_FEC_MODE (RW) */
#define RBA_REG_SIUL2_SCR0_FEC_MODE_POS                                    RBA_REG_SIUL2_UL(15)
#define RBA_REG_SIUL2_SCR0_FEC_MODE_LEN                                    RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_MSCRx_SSS (RW) */
#define RBA_REG_SIUL2_MSCRx_SSS_POS                                        RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_MSCRx_SSS_LEN                                        RBA_REG_SIUL2_UL(8)

/* RBA_REG_SIUL2_MSCRx_INV (RW) */
#define RBA_REG_SIUL2_MSCRx_INV_POS                                        RBA_REG_SIUL2_UL(15)
#define RBA_REG_SIUL2_MSCRx_INV_LEN                                        RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_MSCRx_WPUE (RW) */
#define RBA_REG_SIUL2_MSCRx_WPUE_POS                                       RBA_REG_SIUL2_UL(16)
#define RBA_REG_SIUL2_MSCRx_WPUE_LEN                                       RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_MSCRx_WPDE (RW) */
#define RBA_REG_SIUL2_MSCRx_WPDE_POS                                       RBA_REG_SIUL2_UL(17)
#define RBA_REG_SIUL2_MSCRx_WPDE_LEN                                       RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_MSCRx_HxS (RW) */
#define RBA_REG_SIUL2_MSCRx_HxS_POS                                        RBA_REG_SIUL2_UL(18)
#define RBA_REG_SIUL2_MSCRx_HxS_LEN                                        RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_MSCRx_IBE (RW) */
#define RBA_REG_SIUL2_MSCRx_IBE_POS                                        RBA_REG_SIUL2_UL(19)
#define RBA_REG_SIUL2_MSCRx_IBE_LEN                                        RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_MSCRx_ILS (RW) */
#define RBA_REG_SIUL2_MSCRx_ILS_POS                                        RBA_REG_SIUL2_UL(20)
#define RBA_REG_SIUL2_MSCRx_ILS_LEN                                        RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_MSCRx_APC (RW) */
#define RBA_REG_SIUL2_MSCRx_APC_POS                                        RBA_REG_SIUL2_UL(22)
#define RBA_REG_SIUL2_MSCRx_APC_LEN                                        RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_MSCRx_SMC (RW) */
#define RBA_REG_SIUL2_MSCRx_SMC_POS                                        RBA_REG_SIUL2_UL(23)
#define RBA_REG_SIUL2_MSCRx_SMC_LEN                                        RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_MSCRx_ODC (RW) */
#define RBA_REG_SIUL2_MSCRx_ODC_POS                                        RBA_REG_SIUL2_UL(24)
#define RBA_REG_SIUL2_MSCRx_ODC_LEN                                        RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_MSCRx_OERC (RW) */
#define RBA_REG_SIUL2_MSCRx_OERC_POS                                       RBA_REG_SIUL2_UL(28)
#define RBA_REG_SIUL2_MSCRx_OERC_LEN                                       RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_GPDOx_PDO (RW) */
#define RBA_REG_SIUL2_GPDOx_PDO_POS                                        RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_GPDOx_PDO_LEN                                        RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_GPDIx_PDI (RO) */
#define RBA_REG_SIUL2_GPDIx_PDI_POS                                        RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_GPDIx_PDI_LEN                                        RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PGPDOx_PPDO (RW) */
#define RBA_REG_SIUL2_PGPDOx_PPDO_POS                                      RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PGPDOx_PPDO_LEN                                      RBA_REG_SIUL2_UL(16)

/* RBA_REG_SIUL2_PGPDIx_PPDI (RO) */
#define RBA_REG_SIUL2_PGPDIx_PPDI_POS                                      RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PGPDIx_PPDI_LEN                                      RBA_REG_SIUL2_UL(16)

/* RBA_REG_SIUL2_MPGPDOx_MPPDO (RW) */
#define RBA_REG_SIUL2_MPGPDOx_MPPDO_POS                                    RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_MPGPDOx_MPPDO_LEN                                    RBA_REG_SIUL2_UL(16)

/* RBA_REG_SIUL2_MPGPDOx_MASK (RW) */
#define RBA_REG_SIUL2_MPGPDOx_MASK_POS                                     RBA_REG_SIUL2_UL(16)
#define RBA_REG_SIUL2_MPGPDOx_MASK_LEN                                     RBA_REG_SIUL2_UL(16)

/* RBA_REG_SIUL2_PD_MIDR1_MINOR_MASK (RO) */
#define RBA_REG_SIUL2_PD_MIDR1_MINOR_MASK_POS                              RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_MIDR1_MINOR_MASK_LEN                              RBA_REG_SIUL2_UL(4)

/* RBA_REG_SIUL2_PD_MIDR1_MAJOR_MASK (RO) */
#define RBA_REG_SIUL2_PD_MIDR1_MAJOR_MASK_POS                              RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_PD_MIDR1_MAJOR_MASK_LEN                              RBA_REG_SIUL2_UL(4)

/* RBA_REG_SIUL2_PD_MIDR1_PKG (RO) */
#define RBA_REG_SIUL2_PD_MIDR1_PKG_POS                                     RBA_REG_SIUL2_UL(10)
#define RBA_REG_SIUL2_PD_MIDR1_PKG_LEN                                     RBA_REG_SIUL2_UL(5)

/* RBA_REG_SIUL2_PD_MIDR1_ED (RO) */
#define RBA_REG_SIUL2_PD_MIDR1_ED_POS                                      RBA_REG_SIUL2_UL(15)
#define RBA_REG_SIUL2_PD_MIDR1_ED_LEN                                      RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PD_MIDR1_PARTNUM (RO) */
#define RBA_REG_SIUL2_PD_MIDR1_PARTNUM_POS                                 RBA_REG_SIUL2_UL(16)
#define RBA_REG_SIUL2_PD_MIDR1_PARTNUM_LEN                                 RBA_REG_SIUL2_UL(16)

/* RBA_REG_SIUL2_PD_MIDR2_FAMILxNUM (RO) */
#define RBA_REG_SIUL2_PD_MIDR2_FAMILxNUM_POS                               RBA_REG_SIUL2_UL(8)
#define RBA_REG_SIUL2_PD_MIDR2_FAMILxNUM_LEN                               RBA_REG_SIUL2_UL(8)

/* RBA_REG_SIUL2_PD_MIDR2_FLASH_SIZE_2 (RO) */
#define RBA_REG_SIUL2_PD_MIDR2_FLASH_SIZE_2_POS                            RBA_REG_SIUL2_UL(23)
#define RBA_REG_SIUL2_PD_MIDR2_FLASH_SIZE_2_LEN                            RBA_REG_SIUL2_UL(4)

/* RBA_REG_SIUL2_PD_MIDR2_FLASH_SIZE_1 (RO) */
#define RBA_REG_SIUL2_PD_MIDR2_FLASH_SIZE_1_POS                            RBA_REG_SIUL2_UL(27)
#define RBA_REG_SIUL2_PD_MIDR2_FLASH_SIZE_1_LEN                            RBA_REG_SIUL2_UL(4)

/* RBA_REG_SIUL2_PD_MIDR2_SF (RO) */
#define RBA_REG_SIUL2_PD_MIDR2_SF_POS                                      RBA_REG_SIUL2_UL(31)
#define RBA_REG_SIUL2_PD_MIDR2_SF_LEN                                      RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PD_DISR0_EIF2 (RW) */
#define RBA_REG_SIUL2_PD_DISR0_EIF2_POS                                    RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_DISR0_EIF2_LEN                                    RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_PD_DISR0_EIF1 (RW) */
#define RBA_REG_SIUL2_PD_DISR0_EIF1_POS                                    RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_PD_DISR0_EIF1_LEN                                    RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_DISR0_EIF0 (RW) */
#define RBA_REG_SIUL2_PD_DISR0_EIF0_POS                                    RBA_REG_SIUL2_UL(9)
#define RBA_REG_SIUL2_PD_DISR0_EIF0_LEN                                    RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_DIRER0_EIRE2 (RW) */
#define RBA_REG_SIUL2_PD_DIRER0_EIRE2_POS                                  RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_DIRER0_EIRE2_LEN                                  RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_PD_DIRER0_EIRE1 (RW) */
#define RBA_REG_SIUL2_PD_DIRER0_EIRE1_POS                                  RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_PD_DIRER0_EIRE1_LEN                                  RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_DIRER0_EIRE0 (RW) */
#define RBA_REG_SIUL2_PD_DIRER0_EIRE0_POS                                  RBA_REG_SIUL2_UL(9)
#define RBA_REG_SIUL2_PD_DIRER0_EIRE0_LEN                                  RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_DIRSR0_DIRSR2 (RW) */
#define RBA_REG_SIUL2_PD_DIRSR0_DIRSR2_POS                                 RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_DIRSR0_DIRSR2_LEN                                 RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_PD_DIRSR0_DIRSR1 (RW) */
#define RBA_REG_SIUL2_PD_DIRSR0_DIRSR1_POS                                 RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_PD_DIRSR0_DIRSR1_LEN                                 RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_DIRSR0_DIRSR0 (RW) */
#define RBA_REG_SIUL2_PD_DIRSR0_DIRSR0_POS                                 RBA_REG_SIUL2_UL(9)
#define RBA_REG_SIUL2_PD_DIRSR0_DIRSR0_LEN                                 RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_IREER0_IREE2 (RW) */
#define RBA_REG_SIUL2_PD_IREER0_IREE2_POS                                  RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_IREER0_IREE2_LEN                                  RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_PD_IREER0_IREE1 (RW) */
#define RBA_REG_SIUL2_PD_IREER0_IREE1_POS                                  RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_PD_IREER0_IREE1_LEN                                  RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_IREER0_IREE0 (RW) */
#define RBA_REG_SIUL2_PD_IREER0_IREE0_POS                                  RBA_REG_SIUL2_UL(9)
#define RBA_REG_SIUL2_PD_IREER0_IREE0_LEN                                  RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_IFEER0_IFEE2 (RW) */
#define RBA_REG_SIUL2_PD_IFEER0_IFEE2_POS                                  RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_IFEER0_IFEE2_LEN                                  RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_PD_IFEER0_IFEE1 (RW) */
#define RBA_REG_SIUL2_PD_IFEER0_IFEE1_POS                                  RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_PD_IFEER0_IFEE1_LEN                                  RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_IFEER0_IFEE0 (RW) */
#define RBA_REG_SIUL2_PD_IFEER0_IFEE0_POS                                  RBA_REG_SIUL2_UL(9)
#define RBA_REG_SIUL2_PD_IFEER0_IFEE0_LEN                                  RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_IFER0_IFE2 (RW) */
#define RBA_REG_SIUL2_PD_IFER0_IFE2_POS                                    RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_IFER0_IFE2_LEN                                    RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_PD_IFER0_IFE1 (RW) */
#define RBA_REG_SIUL2_PD_IFER0_IFE1_POS                                    RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_PD_IFER0_IFE1_LEN                                    RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_IFER0_IFE0 (RW) */
#define RBA_REG_SIUL2_PD_IFER0_IFE0_POS                                    RBA_REG_SIUL2_UL(9)
#define RBA_REG_SIUL2_PD_IFER0_IFE0_LEN                                    RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_IFMCRx_MAXCNTX (RW) */
#define RBA_REG_SIUL2_PD_IFMCRx_MAXCNTX_POS                                RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_IFMCRx_MAXCNTX_LEN                                RBA_REG_SIUL2_UL(4)

/* RBA_REG_SIUL2_PD_IFCPR_IFCP (RW) */
#define RBA_REG_SIUL2_PD_IFCPR_IFCP_POS                                    RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_IFCPR_IFCP_LEN                                    RBA_REG_SIUL2_UL(4)

/* RBA_REG_SIUL2_PD_SCR0_FEC_MODE (RW) */
#define RBA_REG_SIUL2_PD_SCR0_FEC_MODE_POS                                 RBA_REG_SIUL2_UL(15)
#define RBA_REG_SIUL2_PD_SCR0_FEC_MODE_LEN                                 RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PD_MSCRx_SSS (RW) */
#define RBA_REG_SIUL2_PD_MSCRx_SSS_POS                                     RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_MSCRx_SSS_LEN                                     RBA_REG_SIUL2_UL(8)

/* RBA_REG_SIUL2_PD_MSCRx_INV (RW) */
#define RBA_REG_SIUL2_PD_MSCRx_INV_POS                                     RBA_REG_SIUL2_UL(15)
#define RBA_REG_SIUL2_PD_MSCRx_INV_LEN                                     RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PD_MSCRx_WPUE (RW) */
#define RBA_REG_SIUL2_PD_MSCRx_WPUE_POS                                    RBA_REG_SIUL2_UL(16)
#define RBA_REG_SIUL2_PD_MSCRx_WPUE_LEN                                    RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PD_MSCRx_WPDE (RW) */
#define RBA_REG_SIUL2_PD_MSCRx_WPDE_POS                                    RBA_REG_SIUL2_UL(17)
#define RBA_REG_SIUL2_PD_MSCRx_WPDE_LEN                                    RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PD_MSCRx_HxS (RW) */
#define RBA_REG_SIUL2_PD_MSCRx_HxS_POS                                     RBA_REG_SIUL2_UL(18)
#define RBA_REG_SIUL2_PD_MSCRx_HxS_LEN                                     RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PD_MSCRx_IBE (RW) */
#define RBA_REG_SIUL2_PD_MSCRx_IBE_POS                                     RBA_REG_SIUL2_UL(19)
#define RBA_REG_SIUL2_PD_MSCRx_IBE_LEN                                     RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PD_MSCRx_ILS (RW) */
#define RBA_REG_SIUL2_PD_MSCRx_ILS_POS                                     RBA_REG_SIUL2_UL(20)
#define RBA_REG_SIUL2_PD_MSCRx_ILS_LEN                                     RBA_REG_SIUL2_UL(2)

/* RBA_REG_SIUL2_PD_MSCRx_APC (RW) */
#define RBA_REG_SIUL2_PD_MSCRx_APC_POS                                     RBA_REG_SIUL2_UL(22)
#define RBA_REG_SIUL2_PD_MSCRx_APC_LEN                                     RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PD_MSCRx_SMC (RW) */
#define RBA_REG_SIUL2_PD_MSCRx_SMC_POS                                     RBA_REG_SIUL2_UL(23)
#define RBA_REG_SIUL2_PD_MSCRx_SMC_LEN                                     RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PD_MSCRx_ODC (RW) */
#define RBA_REG_SIUL2_PD_MSCRx_ODC_POS                                     RBA_REG_SIUL2_UL(24)
#define RBA_REG_SIUL2_PD_MSCRx_ODC_LEN                                     RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_PD_MSCRx_OERC (RW) */
#define RBA_REG_SIUL2_PD_MSCRx_OERC_POS                                    RBA_REG_SIUL2_UL(28)
#define RBA_REG_SIUL2_PD_MSCRx_OERC_LEN                                    RBA_REG_SIUL2_UL(3)

/* RBA_REG_SIUL2_PD_GPDOx_PDO (RW) */
#define RBA_REG_SIUL2_PD_GPDOx_PDO_POS                                     RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_GPDOx_PDO_LEN                                     RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PD_GPDIx_PDI (RO) */
#define RBA_REG_SIUL2_PD_GPDIx_PDI_POS                                     RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_GPDIx_PDI_LEN                                     RBA_REG_SIUL2_UL(1)

/* RBA_REG_SIUL2_PD_PGPDOx_PPDO (RW) */
#define RBA_REG_SIUL2_PD_PGPDOx_PPDO_POS                                   RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_PGPDOx_PPDO_LEN                                   RBA_REG_SIUL2_UL(16)

/* RBA_REG_SIUL2_PD_PGPDIx_PPDI (RO) */
#define RBA_REG_SIUL2_PD_PGPDIx_PPDI_POS                                   RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_PGPDIx_PPDI_LEN                                   RBA_REG_SIUL2_UL(16)

/* RBA_REG_SIUL2_PD_MPGPDOx_MPPDO (RW) */
#define RBA_REG_SIUL2_PD_MPGPDOx_MPPDO_POS                                 RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_PD_MPGPDOx_MPPDO_LEN                                 RBA_REG_SIUL2_UL(16)

/* RBA_REG_SIUL2_PD_MPGPDOx_MASK (RW) */
#define RBA_REG_SIUL2_PD_MPGPDOx_MASK_POS                                  RBA_REG_SIUL2_UL(16)
#define RBA_REG_SIUL2_PD_MPGPDOx_MASK_LEN                                  RBA_REG_SIUL2_UL(16)

/*RBA_REG_SIUL2_BD_DIDR1_MASKNUM_MINOR (RO) */
#define RBA_REG_SIUL2_BD_DIDR1_MASKNUM_MINOR_POS                           RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_BD_DIDR1_MASKNUM_MINOR_LEN                           RBA_REG_SIUL2_UL(4)

/*RBA_REG_SIUL2_BD_DIDR1_MASKNUM_MAJOR (RO) */
#define RBA_REG_SIUL2_BD_DIDR1_MASKNUM_MAJOR_POS                           RBA_REG_SIUL2_UL(4)
#define RBA_REG_SIUL2_BD_DIDR1_MASKNUM_MAJOR_LEN                           RBA_REG_SIUL2_UL(4)

/*RBA_REG_SIUL2_BD_DIDR1_PARTNUM (RO) */
#define RBA_REG_SIUL2_BD_DIDR1_PARTNUM_POS                                 RBA_REG_SIUL2_UL(16)
#define RBA_REG_SIUL2_BD_DIDR1_PARTNUM_LEN                                 RBA_REG_SIUL2_UL(16)

/*RBA_REG_SIUL2_BD_DIDR2_PARTNUM (RO) */
#define RBA_REG_SIUL2_BD_DIDR2_PARTNUM_POS                                 RBA_REG_SIUL2_UL(8)
#define RBA_REG_SIUL2_BD_DIDR2_PARTNUM_LEN                                 RBA_REG_SIUL2_UL(8)

/*RBA_REG_SIUL2_BD_DIDR2_RAM_SIZE (RO) */
#define RBA_REG_SIUL2_BD_DIDR2_RAM_SIZE_POS                                RBA_REG_SIUL2_UL(16)
#define RBA_REG_SIUL2_BD_DIDR2_RAM_SIZE_LEN                                RBA_REG_SIUL2_UL(4)

/*RBA_REG_SIUL2_BD_ISR_BD_INIT (RW) */
#define RBA_REG_SIUL2_BD_ISR_BD_INIT_POS                                   RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_BD_ISR_BD_INIT_LEN                                   RBA_REG_SIUL2_UL(1)

/*RBA_REG_SIUL2_BD_RSR_PD_POR (RO) */
#define RBA_REG_SIUL2_BD_RSR_PD_POR_POS                                    RBA_REG_SIUL2_UL(0)
#define RBA_REG_SIUL2_BD_RSR_PD_POR_LEN                                    RBA_REG_SIUL2_UL(1)

/*RBA_REG_SIUL2_BD_RSR_PD_TRIM (RO) */
#define RBA_REG_SIUL2_BD_RSR_PD_TRIM_POS                                   RBA_REG_SIUL2_UL(1)
#define RBA_REG_SIUL2_BD_RSR_PD_TRIM_LEN                                   RBA_REG_SIUL2_UL(1)

/*RBA_REG_SIUL2_BD_RSR_PD_RST (RO) */
#define RBA_REG_SIUL2_BD_RSR_PD_RST_POS                                    RBA_REG_SIUL2_UL(2)
#define RBA_REG_SIUL2_BD_RSR_PD_RST_LEN                                    RBA_REG_SIUL2_UL(1)

#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/

