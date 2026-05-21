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

#ifndef RBA_SDADC_JDP_DEV3_H
#define RBA_SDADC_JDP_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SDADC_UL(x) x##UL

#define RBA_REG_SDADC_NUM_UNIT      (6)

/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module SDADC on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 MCR;                                             //[0xFFF10000] : Module Configuration Register
    volatile uint32 CSR;                                             //[0xFFF10004] : Channel Selection Register
    volatile uint32 RKR;                                             //[0xFFF10008] : Reset Key Register
    volatile uint32 SFR;                                             //[0xFFF1000C] : Status Flag Register
    volatile uint32 RSER;                                            //[0xFFF10010] : Request Select and Enable Register
    volatile uint32 OSDR;                                            //[0xFFF10014] : Output Settling Delay Register
    volatile uint32 FCR;                                             //[0xFFF10018] : FIFO Control Register
    volatile uint32 STKR;                                            //[0xFFF1001C] : Software Trigger Key Register
    volatile uint32 CDRODA0;                                         //[0xFFF10020] : Converted Data Register ODA=0
} rba_Reg_SDADC_tst;

/* C-structure definition for hardware module */
typedef struct
{
    rba_Reg_SDADC_tst* UNIT[RBA_REG_SDADC_NUM_UNIT];
} rba_Reg_SDADC_Unit_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_SDADC_tst SDADC_1        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_2        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_0        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_4        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_5        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_3        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SDADC_MCR_EN (RW) */
#define RBA_REG_SDADC_MCR_EN_POS                                           RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_MCR_EN_LEN                                           RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_MODE (RW) */
#define RBA_REG_SDADC_MCR_MODE_POS                                         RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_MCR_MODE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_GECEN (RW) */
#define RBA_REG_SDADC_MCR_GECEN_POS                                        RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_MCR_GECEN_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_VCOMSEL (RW) */
#define RBA_REG_SDADC_MCR_VCOMSEL_POS                                      RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_MCR_VCOMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_FRZ (RW) */
#define RBA_REG_SDADC_MCR_FRZ_POS                                          RBA_REG_SDADC_UL(7)
#define RBA_REG_SDADC_MCR_FRZ_LEN                                          RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_TRIGSEL (RW) */
#define RBA_REG_SDADC_MCR_TRIGSEL_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_MCR_TRIGSEL_LEN                                      RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_MCR_TRIGEN (RW) */
#define RBA_REG_SDADC_MCR_TRIGEN_POS                                       RBA_REG_SDADC_UL(12)
#define RBA_REG_SDADC_MCR_TRIGEN_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_TRIGEDSEL (RW) */
#define RBA_REG_SDADC_MCR_TRIGEDSEL_POS                                    RBA_REG_SDADC_UL(13)
#define RBA_REG_SDADC_MCR_TRIGEDSEL_LEN                                    RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_MCR_HPFEN_POS                                        RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_MCR_HPFEN_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_MCR_EMSEL_POS                                        RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_MCR_EMSEL_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_ODA (RW) */
#define RBA_REG_SDADC_MCR_ODA_POS                                          RBA_REG_SDADC_UL(18)
#define RBA_REG_SDADC_MCR_ODA_LEN                                          RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_ODF (RW) */
#define RBA_REG_SDADC_MCR_ODF_POS                                          RBA_REG_SDADC_UL(19)
#define RBA_REG_SDADC_MCR_ODF_LEN                                          RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_PGAN (RW) */
#define RBA_REG_SDADC_MCR_PGAN_POS                                         RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_MCR_PGAN_LEN                                         RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_MCR_PDR (RW) */
#define RBA_REG_SDADC_MCR_PDR_POS                                          RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_MCR_PDR_LEN                                          RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_CSR_ANCHSEL_POS                                      RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_CSR_ANCHSEL_LEN                                      RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_CSR_BIASEN_POS                                       RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_CSR_BIASEN_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_RKR_RESET_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_RKR_RESET_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_SFR_DFFF (RW) */
#define RBA_REG_SDADC_SFR_DFFF_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_SFR_DFFF_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_SFR_DFORF (RW) */
#define RBA_REG_SDADC_SFR_DFORF_POS                                        RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_SFR_DFORF_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_SFR_CDVF (RW) */
#define RBA_REG_SDADC_SFR_CDVF_POS                                         RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_SFR_CDVF_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_SFR_DFEF (RW) */
#define RBA_REG_SDADC_SFR_DFEF_POS                                         RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_SFR_DFEF_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_RSER_DFFDIRE_POS                                     RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_RSER_DFFDIRE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_RSER_DFORIE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_RSER_DFORIE_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_RSER_CDVEE_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_RSER_CDVEE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_RSER_GDIGE_POS                                       RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_RSER_GDIGE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_RSER_DFFDIRS_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_RSER_DFFDIRS_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_OSDR_OSD (RW) */
#define RBA_REG_SDADC_OSDR_OSD_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_OSDR_OSD_LEN                                         RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_FCR_FE (RW) */
#define RBA_REG_SDADC_FCR_FE_POS                                           RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_FCR_FE_LEN                                           RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_FCR_FSIZE (RW) */
#define RBA_REG_SDADC_FCR_FSIZE_POS                                        RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_FCR_FSIZE_LEN                                        RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_FCR_FTHLD_POS                                        RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_FCR_FTHLD_LEN                                        RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_STKR_ST_KEY_POS                                      RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_STKR_ST_KEY_LEN                                      RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_CDRODA0_CDATA (RW) */
#define RBA_REG_SDADC_CDRODA0_CDATA_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_CDRODA0_CDATA_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_1_MCR_EN (RW) */
#define RBA_REG_SDADC_1_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_MODE (RW) */
#define RBA_REG_SDADC_1_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_1_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_GECEN (RW) */
#define RBA_REG_SDADC_1_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_1_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_VCOMSEL (RW) */
#define RBA_REG_SDADC_1_MCR_VCOMSEL_POS                                    RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_1_MCR_VCOMSEL_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_FRZ (RW) */
#define RBA_REG_SDADC_1_MCR_FRZ_POS                                        RBA_REG_SDADC_UL(7)
#define RBA_REG_SDADC_1_MCR_FRZ_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_TRIGSEL (RW) */
#define RBA_REG_SDADC_1_MCR_TRIGSEL_POS                                    RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_1_MCR_TRIGSEL_LEN                                    RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_1_MCR_TRIGEN (RW) */
#define RBA_REG_SDADC_1_MCR_TRIGEN_POS                                     RBA_REG_SDADC_UL(12)
#define RBA_REG_SDADC_1_MCR_TRIGEN_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_TRIGEDSEL (RW) */
#define RBA_REG_SDADC_1_MCR_TRIGEDSEL_POS                                  RBA_REG_SDADC_UL(13)
#define RBA_REG_SDADC_1_MCR_TRIGEDSEL_LEN                                  RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_1_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_1_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_1_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_1_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_1_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_ODA (RW) */
#define RBA_REG_SDADC_1_MCR_ODA_POS                                        RBA_REG_SDADC_UL(18)
#define RBA_REG_SDADC_1_MCR_ODA_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_ODF (RW) */
#define RBA_REG_SDADC_1_MCR_ODF_POS                                        RBA_REG_SDADC_UL(19)
#define RBA_REG_SDADC_1_MCR_ODF_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_PGAN (RW) */
#define RBA_REG_SDADC_1_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_1_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_1_MCR_PDR (RW) */
#define RBA_REG_SDADC_1_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_1_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_1_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_1_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_1_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_1_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_1_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_1_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_1_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_1_SFR_DFFF (RW) */
#define RBA_REG_SDADC_1_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_SFR_DFORF (RW) */
#define RBA_REG_SDADC_1_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_1_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_SFR_CDVF (RW) */
#define RBA_REG_SDADC_1_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_1_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_SFR_DFEF (RW) */
#define RBA_REG_SDADC_1_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_1_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_1_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_1_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_1_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_1_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_1_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_1_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_1_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_1_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_1_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_OSDR_OSD (RW) */
#define RBA_REG_SDADC_1_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_1_FCR_FE (RW) */
#define RBA_REG_SDADC_1_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_FCR_FSIZE (RW) */
#define RBA_REG_SDADC_1_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_1_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_1_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_1_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_1_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_1_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_1_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_1_CDRODA0_CDATA (RW) */
#define RBA_REG_SDADC_1_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_2_MCR_EN (RW) */
#define RBA_REG_SDADC_2_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_MODE (RW) */
#define RBA_REG_SDADC_2_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_2_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_GECEN (RW) */
#define RBA_REG_SDADC_2_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_2_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_VCOMSEL (RW) */
#define RBA_REG_SDADC_2_MCR_VCOMSEL_POS                                    RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_2_MCR_VCOMSEL_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_FRZ (RW) */
#define RBA_REG_SDADC_2_MCR_FRZ_POS                                        RBA_REG_SDADC_UL(7)
#define RBA_REG_SDADC_2_MCR_FRZ_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_TRIGSEL (RW) */
#define RBA_REG_SDADC_2_MCR_TRIGSEL_POS                                    RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_2_MCR_TRIGSEL_LEN                                    RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_2_MCR_TRIGEN (RW) */
#define RBA_REG_SDADC_2_MCR_TRIGEN_POS                                     RBA_REG_SDADC_UL(12)
#define RBA_REG_SDADC_2_MCR_TRIGEN_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_TRIGEDSEL (RW) */
#define RBA_REG_SDADC_2_MCR_TRIGEDSEL_POS                                  RBA_REG_SDADC_UL(13)
#define RBA_REG_SDADC_2_MCR_TRIGEDSEL_LEN                                  RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_2_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_2_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_2_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_2_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_2_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_ODA (RW) */
#define RBA_REG_SDADC_2_MCR_ODA_POS                                        RBA_REG_SDADC_UL(18)
#define RBA_REG_SDADC_2_MCR_ODA_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_ODF (RW) */
#define RBA_REG_SDADC_2_MCR_ODF_POS                                        RBA_REG_SDADC_UL(19)
#define RBA_REG_SDADC_2_MCR_ODF_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_PGAN (RW) */
#define RBA_REG_SDADC_2_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_2_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_2_MCR_PDR (RW) */
#define RBA_REG_SDADC_2_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_2_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_2_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_2_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_2_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_2_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_2_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_2_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_2_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_2_SFR_DFFF (RW) */
#define RBA_REG_SDADC_2_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_SFR_DFORF (RW) */
#define RBA_REG_SDADC_2_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_2_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_SFR_CDVF (RW) */
#define RBA_REG_SDADC_2_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_2_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_SFR_DFEF (RW) */
#define RBA_REG_SDADC_2_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_2_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_2_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_2_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_2_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_2_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_2_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_2_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_2_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_2_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_2_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_OSDR_OSD (RW) */
#define RBA_REG_SDADC_2_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_2_FCR_FE (RW) */
#define RBA_REG_SDADC_2_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_FCR_FSIZE (RW) */
#define RBA_REG_SDADC_2_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_2_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_2_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_2_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_2_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_2_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_2_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_2_CDRODA0_CDATA (RW) */
#define RBA_REG_SDADC_2_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_0_MCR_EN (RW) */
#define RBA_REG_SDADC_0_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_MODE (RW) */
#define RBA_REG_SDADC_0_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_0_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_GECEN (RW) */
#define RBA_REG_SDADC_0_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_0_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_VCOMSEL (RW) */
#define RBA_REG_SDADC_0_MCR_VCOMSEL_POS                                    RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_0_MCR_VCOMSEL_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_FRZ (RW) */
#define RBA_REG_SDADC_0_MCR_FRZ_POS                                        RBA_REG_SDADC_UL(7)
#define RBA_REG_SDADC_0_MCR_FRZ_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_TRIGSEL (RW) */
#define RBA_REG_SDADC_0_MCR_TRIGSEL_POS                                    RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_0_MCR_TRIGSEL_LEN                                    RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_0_MCR_TRIGEN (RW) */
#define RBA_REG_SDADC_0_MCR_TRIGEN_POS                                     RBA_REG_SDADC_UL(12)
#define RBA_REG_SDADC_0_MCR_TRIGEN_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_TRIGEDSEL (RW) */
#define RBA_REG_SDADC_0_MCR_TRIGEDSEL_POS                                  RBA_REG_SDADC_UL(13)
#define RBA_REG_SDADC_0_MCR_TRIGEDSEL_LEN                                  RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_0_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_0_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_0_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_0_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_0_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_ODA (RW) */
#define RBA_REG_SDADC_0_MCR_ODA_POS                                        RBA_REG_SDADC_UL(18)
#define RBA_REG_SDADC_0_MCR_ODA_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_ODF (RW) */
#define RBA_REG_SDADC_0_MCR_ODF_POS                                        RBA_REG_SDADC_UL(19)
#define RBA_REG_SDADC_0_MCR_ODF_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_PGAN (RW) */
#define RBA_REG_SDADC_0_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_0_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_0_MCR_PDR (RW) */
#define RBA_REG_SDADC_0_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_0_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_0_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_0_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_0_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_0_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_0_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_0_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_0_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_0_SFR_DFFF (RW) */
#define RBA_REG_SDADC_0_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_SFR_DFORF (RW) */
#define RBA_REG_SDADC_0_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_0_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_SFR_CDVF (RW) */
#define RBA_REG_SDADC_0_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_0_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_SFR_DFEF (RW) */
#define RBA_REG_SDADC_0_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_0_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_0_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_0_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_0_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_0_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_0_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_0_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_0_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_0_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_0_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_OSDR_OSD (RW) */
#define RBA_REG_SDADC_0_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_0_FCR_FE (RW) */
#define RBA_REG_SDADC_0_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_FCR_FSIZE (RW) */
#define RBA_REG_SDADC_0_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_0_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_0_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_0_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_0_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_0_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_0_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_0_CDRODA0_CDATA (RW) */
#define RBA_REG_SDADC_0_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_4_MCR_EN (RW) */
#define RBA_REG_SDADC_4_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_MODE (RW) */
#define RBA_REG_SDADC_4_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_4_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_GECEN (RW) */
#define RBA_REG_SDADC_4_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_4_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_VCOMSEL (RW) */
#define RBA_REG_SDADC_4_MCR_VCOMSEL_POS                                    RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_4_MCR_VCOMSEL_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_FRZ (RW) */
#define RBA_REG_SDADC_4_MCR_FRZ_POS                                        RBA_REG_SDADC_UL(7)
#define RBA_REG_SDADC_4_MCR_FRZ_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_TRIGSEL (RW) */
#define RBA_REG_SDADC_4_MCR_TRIGSEL_POS                                    RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_4_MCR_TRIGSEL_LEN                                    RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_4_MCR_TRIGEN (RW) */
#define RBA_REG_SDADC_4_MCR_TRIGEN_POS                                     RBA_REG_SDADC_UL(12)
#define RBA_REG_SDADC_4_MCR_TRIGEN_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_TRIGEDSEL (RW) */
#define RBA_REG_SDADC_4_MCR_TRIGEDSEL_POS                                  RBA_REG_SDADC_UL(13)
#define RBA_REG_SDADC_4_MCR_TRIGEDSEL_LEN                                  RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_4_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_4_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_4_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_4_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_4_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_ODA (RW) */
#define RBA_REG_SDADC_4_MCR_ODA_POS                                        RBA_REG_SDADC_UL(18)
#define RBA_REG_SDADC_4_MCR_ODA_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_ODF (RW) */
#define RBA_REG_SDADC_4_MCR_ODF_POS                                        RBA_REG_SDADC_UL(19)
#define RBA_REG_SDADC_4_MCR_ODF_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_PGAN (RW) */
#define RBA_REG_SDADC_4_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_4_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_4_MCR_PDR (RW) */
#define RBA_REG_SDADC_4_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_4_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_4_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_4_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_4_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_4_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_4_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_4_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_4_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_4_SFR_DFFF (RW) */
#define RBA_REG_SDADC_4_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_SFR_DFORF (RW) */
#define RBA_REG_SDADC_4_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_4_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_SFR_CDVF (RW) */
#define RBA_REG_SDADC_4_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_4_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_SFR_DFEF (RW) */
#define RBA_REG_SDADC_4_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_4_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_4_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_4_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_4_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_4_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_4_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_4_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_4_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_4_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_4_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_OSDR_OSD (RW) */
#define RBA_REG_SDADC_4_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_4_FCR_FE (RW) */
#define RBA_REG_SDADC_4_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_FCR_FSIZE (RW) */
#define RBA_REG_SDADC_4_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_4_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_4_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_4_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_4_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_4_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_4_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_4_CDRODA0_CDATA (RW) */
#define RBA_REG_SDADC_4_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_5_MCR_EN (RW) */
#define RBA_REG_SDADC_5_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_MODE (RW) */
#define RBA_REG_SDADC_5_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_5_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_GECEN (RW) */
#define RBA_REG_SDADC_5_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_5_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_VCOMSEL (RW) */
#define RBA_REG_SDADC_5_MCR_VCOMSEL_POS                                    RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_5_MCR_VCOMSEL_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_FRZ (RW) */
#define RBA_REG_SDADC_5_MCR_FRZ_POS                                        RBA_REG_SDADC_UL(7)
#define RBA_REG_SDADC_5_MCR_FRZ_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_TRIGSEL (RW) */
#define RBA_REG_SDADC_5_MCR_TRIGSEL_POS                                    RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_5_MCR_TRIGSEL_LEN                                    RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_5_MCR_TRIGEN (RW) */
#define RBA_REG_SDADC_5_MCR_TRIGEN_POS                                     RBA_REG_SDADC_UL(12)
#define RBA_REG_SDADC_5_MCR_TRIGEN_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_TRIGEDSEL (RW) */
#define RBA_REG_SDADC_5_MCR_TRIGEDSEL_POS                                  RBA_REG_SDADC_UL(13)
#define RBA_REG_SDADC_5_MCR_TRIGEDSEL_LEN                                  RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_5_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_5_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_5_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_5_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_5_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_ODA (RW) */
#define RBA_REG_SDADC_5_MCR_ODA_POS                                        RBA_REG_SDADC_UL(18)
#define RBA_REG_SDADC_5_MCR_ODA_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_ODF (RW) */
#define RBA_REG_SDADC_5_MCR_ODF_POS                                        RBA_REG_SDADC_UL(19)
#define RBA_REG_SDADC_5_MCR_ODF_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_PGAN (RW) */
#define RBA_REG_SDADC_5_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_5_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_5_MCR_PDR (RW) */
#define RBA_REG_SDADC_5_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_5_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_5_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_5_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_5_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_5_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_5_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_5_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_5_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_5_SFR_DFFF (RW) */
#define RBA_REG_SDADC_5_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_SFR_DFORF (RW) */
#define RBA_REG_SDADC_5_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_5_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_SFR_CDVF (RW) */
#define RBA_REG_SDADC_5_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_5_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_SFR_DFEF (RW) */
#define RBA_REG_SDADC_5_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_5_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_5_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_5_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_5_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_5_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_5_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_5_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_5_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_5_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_5_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_OSDR_OSD (RW) */
#define RBA_REG_SDADC_5_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_5_FCR_FE (RW) */
#define RBA_REG_SDADC_5_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_FCR_FSIZE (RW) */
#define RBA_REG_SDADC_5_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_5_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_5_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_5_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_5_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_5_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_5_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_5_CDRODA0_CDATA (RW) */
#define RBA_REG_SDADC_5_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_3_MCR_EN (RW) */
#define RBA_REG_SDADC_3_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_MODE (RW) */
#define RBA_REG_SDADC_3_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_3_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_GECEN (RW) */
#define RBA_REG_SDADC_3_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_3_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_VCOMSEL (RW) */
#define RBA_REG_SDADC_3_MCR_VCOMSEL_POS                                    RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_3_MCR_VCOMSEL_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_FRZ (RW) */
#define RBA_REG_SDADC_3_MCR_FRZ_POS                                        RBA_REG_SDADC_UL(7)
#define RBA_REG_SDADC_3_MCR_FRZ_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_TRIGSEL (RW) */
#define RBA_REG_SDADC_3_MCR_TRIGSEL_POS                                    RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_3_MCR_TRIGSEL_LEN                                    RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_3_MCR_TRIGEN (RW) */
#define RBA_REG_SDADC_3_MCR_TRIGEN_POS                                     RBA_REG_SDADC_UL(12)
#define RBA_REG_SDADC_3_MCR_TRIGEN_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_TRIGEDSEL (RW) */
#define RBA_REG_SDADC_3_MCR_TRIGEDSEL_POS                                  RBA_REG_SDADC_UL(13)
#define RBA_REG_SDADC_3_MCR_TRIGEDSEL_LEN                                  RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_3_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_3_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_3_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_3_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_3_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_ODA (RW) */
#define RBA_REG_SDADC_3_MCR_ODA_POS                                        RBA_REG_SDADC_UL(18)
#define RBA_REG_SDADC_3_MCR_ODA_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_ODF (RW) */
#define RBA_REG_SDADC_3_MCR_ODF_POS                                        RBA_REG_SDADC_UL(19)
#define RBA_REG_SDADC_3_MCR_ODF_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_PGAN (RW) */
#define RBA_REG_SDADC_3_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_3_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_3_MCR_PDR (RW) */
#define RBA_REG_SDADC_3_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_3_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_3_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_3_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_3_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_3_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_3_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_3_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_3_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_3_SFR_DFFF (RW) */
#define RBA_REG_SDADC_3_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_SFR_DFORF (RW) */
#define RBA_REG_SDADC_3_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_3_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_SFR_CDVF (RW) */
#define RBA_REG_SDADC_3_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_3_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_SFR_DFEF (RW) */
#define RBA_REG_SDADC_3_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_3_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_3_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_3_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_3_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_3_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_3_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_3_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_3_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_3_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_3_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_OSDR_OSD (RW) */
#define RBA_REG_SDADC_3_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_3_FCR_FE (RW) */
#define RBA_REG_SDADC_3_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_FCR_FSIZE (RW) */
#define RBA_REG_SDADC_3_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_3_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_3_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_3_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_3_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_3_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_3_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_3_CDRODA0_CDATA (RW) */
#define RBA_REG_SDADC_3_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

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
