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

 #ifndef RBA_SDADC_JDP_DEV4_C2_H
 #define RBA_SDADC_JDP_DEV4_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_SDADC_UL(x) x##UL

#define RBA_REG_SDADC_NUM_UNIT      (10)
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
    volatile uint32 CDRODA0;                                         //[0xFFF10020] : Converted Data Register
    volatile uint32 WTHHLR;                                          //[0xFFF10024] : WDG Threshold Register
} rba_Reg_SDADC_tst;

/* C-structure definition for hardware module */
typedef struct
{
    rba_Reg_SDADC_tst* UNIT[RBA_REG_SDADC_NUM_UNIT];
} rba_Reg_SDADC_Unit_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */

extern rba_Reg_SDADC_tst SDADC_1        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_6        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_5        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_9        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_3        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_8        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_2        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_7        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_0        RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_SDADC_tst SDADC_4        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_SDADC_MCR_WRMODE (RW) */
#define RBA_REG_SDADC_MCR_WRMODE_POS                                       RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_MCR_WRMODE_LEN                                       RBA_REG_SDADC_UL(1)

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

/* RBA_REG_SDADC_MCR_WDGEN (RW) */
#define RBA_REG_SDADC_MCR_WDGEN_POS                                        RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_MCR_WDGEN_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_MCR_HPFEN_POS                                        RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_MCR_HPFEN_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_MCR_EMSEL_POS                                        RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_MCR_EMSEL_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_MCR_PGAN (RW) */
#define RBA_REG_SDADC_MCR_PGAN_POS                                         RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_MCR_PGAN_LEN                                         RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_MCR_PDR (RW) */
#define RBA_REG_SDADC_MCR_PDR_POS                                          RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_MCR_PDR_LEN                                          RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_CSR_ANCHSEL_POS                                      RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_CSR_ANCHSEL_LEN                                      RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_CSR_ANCHSEL_WRAP (RW) */
#define RBA_REG_SDADC_CSR_ANCHSEL_WRAP_POS                                 RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_CSR_ANCHSEL_WRAP_LEN                                 RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_CSR_BIASEN_POS                                       RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_CSR_BIASEN_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_RKR_RESET_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_RKR_RESET_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_SFR_DFFF (W1C) */
#define RBA_REG_SDADC_SFR_DFFF_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_SFR_DFFF_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_SFR_DFORF (W1C) */
#define RBA_REG_SDADC_SFR_DFORF_POS                                        RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_SFR_DFORF_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_SFR_CDVF (RO) */
#define RBA_REG_SDADC_SFR_CDVF_POS                                         RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_SFR_CDVF_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_SFR_WTHL (W1C) */
#define RBA_REG_SDADC_SFR_WTHL_POS                                         RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_SFR_WTHL_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_SFR_WTHH (W1C) */
#define RBA_REG_SDADC_SFR_WTHH_POS                                         RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_SFR_WTHH_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_SFR_DFEF (RO) */
#define RBA_REG_SDADC_SFR_DFEF_POS                                         RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_SFR_DFEF_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_SFR_ANCHSEL_CNT (RO) */
#define RBA_REG_SDADC_SFR_ANCHSEL_CNT_POS                                  RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_SFR_ANCHSEL_CNT_LEN                                  RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_RSER_DFFDIRE_POS                                     RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_RSER_DFFDIRE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_RSER_DFORIE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_RSER_DFORIE_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_RSER_CDVEE_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_RSER_CDVEE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_RSER_WTHDIRE (RW) */
#define RBA_REG_SDADC_RSER_WTHDIRE_POS                                     RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_RSER_WTHDIRE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_RSER_GDIGE_POS                                       RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_RSER_GDIGE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_RSER_DFFDIRS_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_RSER_DFFDIRS_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_RSER_WTHDIRS (RW) */
#define RBA_REG_SDADC_RSER_WTHDIRS_POS                                     RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_RSER_WTHDIRS_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_OSDR_OSD (RW) */
#define RBA_REG_SDADC_OSDR_OSD_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_OSDR_OSD_LEN                                         RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_FCR_FE (RW) */
#define RBA_REG_SDADC_FCR_FE_POS                                           RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_FCR_FE_LEN                                           RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_FCR_FSIZE (RO) */
#define RBA_REG_SDADC_FCR_FSIZE_POS                                        RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_FCR_FSIZE_LEN                                        RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_FCR_FOWEN (RW) */
#define RBA_REG_SDADC_FCR_FOWEN_POS                                        RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_FCR_FOWEN_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_FCR_FTHLD_POS                                        RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_FCR_FTHLD_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_FCR_FRST (WORZ) */
#define RBA_REG_SDADC_FCR_FRST_POS                                         RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_FCR_FRST_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_STKR_ST_KEY_POS                                      RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_STKR_ST_KEY_LEN                                      RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_CDRODA0_CDATA (RO) */
#define RBA_REG_SDADC_CDRODA0_CDATA_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_CDRODA0_CDATA_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_WTHHLR_THRL (RW) */
#define RBA_REG_SDADC_WTHHLR_THRL_POS                                      RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_WTHHLR_THRL_LEN                                      RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_WTHHLR_THRH (RW) */
#define RBA_REG_SDADC_WTHHLR_THRH_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_WTHHLR_THRH_LEN                                      RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_1_MCR_EN (RW) */
#define RBA_REG_SDADC_1_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_MODE (RW) */
#define RBA_REG_SDADC_1_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_1_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_GECEN (RW) */
#define RBA_REG_SDADC_1_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_1_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_WRMODE (RW) */
#define RBA_REG_SDADC_1_MCR_WRMODE_POS                                     RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_1_MCR_WRMODE_LEN                                     RBA_REG_SDADC_UL(1)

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

/* RBA_REG_SDADC_1_MCR_WDGEN (RW) */
#define RBA_REG_SDADC_1_MCR_WDGEN_POS                                      RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_1_MCR_WDGEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_1_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_1_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_1_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_1_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_MCR_PGAN (RW) */
#define RBA_REG_SDADC_1_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_1_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_1_MCR_PDR (RW) */
#define RBA_REG_SDADC_1_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_1_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_1_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_1_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_1_CSR_ANCHSEL_WRAP (RW) */
#define RBA_REG_SDADC_1_CSR_ANCHSEL_WRAP_POS                               RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_1_CSR_ANCHSEL_WRAP_LEN                               RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_1_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_1_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_1_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_1_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_1_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_1_SFR_DFFF (W1C) */
#define RBA_REG_SDADC_1_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_SFR_DFORF (W1C) */
#define RBA_REG_SDADC_1_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_1_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_SFR_CDVF (RO) */
#define RBA_REG_SDADC_1_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_1_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_SFR_WTHL (W1C) */
#define RBA_REG_SDADC_1_SFR_WTHL_POS                                       RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_1_SFR_WTHL_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_SFR_WTHH (W1C) */
#define RBA_REG_SDADC_1_SFR_WTHH_POS                                       RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_1_SFR_WTHH_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_SFR_DFEF (RO) */
#define RBA_REG_SDADC_1_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_1_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_SFR_ANCHSEL_CNT (RO) */
#define RBA_REG_SDADC_1_SFR_ANCHSEL_CNT_POS                                RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_1_SFR_ANCHSEL_CNT_LEN                                RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_1_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_1_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_1_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_1_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_1_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_1_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_RSER_WTHDIRE (RW) */
#define RBA_REG_SDADC_1_RSER_WTHDIRE_POS                                   RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_1_RSER_WTHDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_1_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_1_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_1_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_1_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_RSER_WTHDIRS (RW) */
#define RBA_REG_SDADC_1_RSER_WTHDIRS_POS                                   RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_1_RSER_WTHDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_OSDR_OSD (RW) */
#define RBA_REG_SDADC_1_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_1_FCR_FE (RW) */
#define RBA_REG_SDADC_1_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_FCR_FSIZE (RO) */
#define RBA_REG_SDADC_1_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_1_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_1_FCR_FOWEN (RW) */
#define RBA_REG_SDADC_1_FCR_FOWEN_POS                                      RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_1_FCR_FOWEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_1_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_1_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_1_FCR_FRST (WORZ) */
#define RBA_REG_SDADC_1_FCR_FRST_POS                                       RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_1_FCR_FRST_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_1_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_1_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_1_CDRODA0_CDATA (RO) */
#define RBA_REG_SDADC_1_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_1_WTHHLR_THRL (RW) */
#define RBA_REG_SDADC_1_WTHHLR_THRL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_1_WTHHLR_THRL_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_1_WTHHLR_THRH (RW) */
#define RBA_REG_SDADC_1_WTHHLR_THRH_POS                                    RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_1_WTHHLR_THRH_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_6_MCR_EN (RW) */
#define RBA_REG_SDADC_6_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_6_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_MCR_MODE (RW) */
#define RBA_REG_SDADC_6_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_6_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_MCR_GECEN (RW) */
#define RBA_REG_SDADC_6_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_6_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_MCR_WRMODE (RW) */
#define RBA_REG_SDADC_6_MCR_WRMODE_POS                                     RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_6_MCR_WRMODE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_MCR_VCOMSEL (RW) */
#define RBA_REG_SDADC_6_MCR_VCOMSEL_POS                                    RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_6_MCR_VCOMSEL_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_MCR_FRZ (RW) */
#define RBA_REG_SDADC_6_MCR_FRZ_POS                                        RBA_REG_SDADC_UL(7)
#define RBA_REG_SDADC_6_MCR_FRZ_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_MCR_TRIGSEL (RW) */
#define RBA_REG_SDADC_6_MCR_TRIGSEL_POS                                    RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_6_MCR_TRIGSEL_LEN                                    RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_6_MCR_TRIGEN (RW) */
#define RBA_REG_SDADC_6_MCR_TRIGEN_POS                                     RBA_REG_SDADC_UL(12)
#define RBA_REG_SDADC_6_MCR_TRIGEN_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_MCR_TRIGEDSEL (RW) */
#define RBA_REG_SDADC_6_MCR_TRIGEDSEL_POS                                  RBA_REG_SDADC_UL(13)
#define RBA_REG_SDADC_6_MCR_TRIGEDSEL_LEN                                  RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_6_MCR_WDGEN (RW) */
#define RBA_REG_SDADC_6_MCR_WDGEN_POS                                      RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_6_MCR_WDGEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_6_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_6_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_6_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_6_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_MCR_PGAN (RW) */
#define RBA_REG_SDADC_6_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_6_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_6_MCR_PDR (RW) */
#define RBA_REG_SDADC_6_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_6_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_6_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_6_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_6_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_6_CSR_ANCHSEL_WRAP (RW) */
#define RBA_REG_SDADC_6_CSR_ANCHSEL_WRAP_POS                               RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_6_CSR_ANCHSEL_WRAP_LEN                               RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_6_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_6_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_6_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_6_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_6_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_6_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_6_SFR_DFFF (W1C) */
#define RBA_REG_SDADC_6_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_6_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_SFR_DFORF (W1C) */
#define RBA_REG_SDADC_6_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_6_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_SFR_CDVF (RO) */
#define RBA_REG_SDADC_6_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_6_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_SFR_WTHL (W1C) */
#define RBA_REG_SDADC_6_SFR_WTHL_POS                                       RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_6_SFR_WTHL_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_SFR_WTHH (W1C) */
#define RBA_REG_SDADC_6_SFR_WTHH_POS                                       RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_6_SFR_WTHH_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_SFR_DFEF (RO) */
#define RBA_REG_SDADC_6_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_6_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_SFR_ANCHSEL_CNT (RO) */
#define RBA_REG_SDADC_6_SFR_ANCHSEL_CNT_POS                                RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_6_SFR_ANCHSEL_CNT_LEN                                RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_6_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_6_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_6_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_6_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_6_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_6_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_6_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_RSER_WTHDIRE (RW) */
#define RBA_REG_SDADC_6_RSER_WTHDIRE_POS                                   RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_6_RSER_WTHDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_6_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_6_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_6_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_6_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_RSER_WTHDIRS (RW) */
#define RBA_REG_SDADC_6_RSER_WTHDIRS_POS                                   RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_6_RSER_WTHDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_OSDR_OSD (RW) */
#define RBA_REG_SDADC_6_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_6_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_6_FCR_FE (RW) */
#define RBA_REG_SDADC_6_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_6_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_FCR_FSIZE (RO) */
#define RBA_REG_SDADC_6_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_6_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_6_FCR_FOWEN (RW) */
#define RBA_REG_SDADC_6_FCR_FOWEN_POS                                      RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_6_FCR_FOWEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_6_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_6_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_6_FCR_FRST (WORZ) */
#define RBA_REG_SDADC_6_FCR_FRST_POS                                       RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_6_FCR_FRST_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_6_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_6_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_6_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_6_CDRODA0_CDATA (RO) */
#define RBA_REG_SDADC_6_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_6_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_6_WTHHLR_THRL (RW) */
#define RBA_REG_SDADC_6_WTHHLR_THRL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_6_WTHHLR_THRL_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_6_WTHHLR_THRH (RW) */
#define RBA_REG_SDADC_6_WTHHLR_THRH_POS                                    RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_6_WTHHLR_THRH_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_5_MCR_EN (RW) */
#define RBA_REG_SDADC_5_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_MODE (RW) */
#define RBA_REG_SDADC_5_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_5_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_GECEN (RW) */
#define RBA_REG_SDADC_5_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_5_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_WRMODE (RW) */
#define RBA_REG_SDADC_5_MCR_WRMODE_POS                                     RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_5_MCR_WRMODE_LEN                                     RBA_REG_SDADC_UL(1)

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

/* RBA_REG_SDADC_5_MCR_WDGEN (RW) */
#define RBA_REG_SDADC_5_MCR_WDGEN_POS                                      RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_5_MCR_WDGEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_5_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_5_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_5_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_5_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_MCR_PGAN (RW) */
#define RBA_REG_SDADC_5_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_5_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_5_MCR_PDR (RW) */
#define RBA_REG_SDADC_5_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_5_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_5_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_5_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_5_CSR_ANCHSEL_WRAP (RW) */
#define RBA_REG_SDADC_5_CSR_ANCHSEL_WRAP_POS                               RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_5_CSR_ANCHSEL_WRAP_LEN                               RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_5_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_5_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_5_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_5_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_5_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_5_SFR_DFFF (W1C) */
#define RBA_REG_SDADC_5_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_SFR_DFORF (W1C) */
#define RBA_REG_SDADC_5_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_5_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_SFR_CDVF (RO) */
#define RBA_REG_SDADC_5_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_5_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_SFR_WTHL (W1C) */
#define RBA_REG_SDADC_5_SFR_WTHL_POS                                       RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_5_SFR_WTHL_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_SFR_WTHH (W1C) */
#define RBA_REG_SDADC_5_SFR_WTHH_POS                                       RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_5_SFR_WTHH_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_SFR_DFEF (RO) */
#define RBA_REG_SDADC_5_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_5_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_SFR_ANCHSEL_CNT (RO) */
#define RBA_REG_SDADC_5_SFR_ANCHSEL_CNT_POS                                RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_5_SFR_ANCHSEL_CNT_LEN                                RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_5_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_5_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_5_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_5_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_5_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_5_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_RSER_WTHDIRE (RW) */
#define RBA_REG_SDADC_5_RSER_WTHDIRE_POS                                   RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_5_RSER_WTHDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_5_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_5_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_5_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_5_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_RSER_WTHDIRS (RW) */
#define RBA_REG_SDADC_5_RSER_WTHDIRS_POS                                   RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_5_RSER_WTHDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_OSDR_OSD (RW) */
#define RBA_REG_SDADC_5_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_5_FCR_FE (RW) */
#define RBA_REG_SDADC_5_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_FCR_FSIZE (RO) */
#define RBA_REG_SDADC_5_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_5_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_5_FCR_FOWEN (RW) */
#define RBA_REG_SDADC_5_FCR_FOWEN_POS                                      RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_5_FCR_FOWEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_5_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_5_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_5_FCR_FRST (WORZ) */
#define RBA_REG_SDADC_5_FCR_FRST_POS                                       RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_5_FCR_FRST_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_5_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_5_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_5_CDRODA0_CDATA (RO) */
#define RBA_REG_SDADC_5_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_5_WTHHLR_THRL (RW) */
#define RBA_REG_SDADC_5_WTHHLR_THRL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_5_WTHHLR_THRL_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_5_WTHHLR_THRH (RW) */
#define RBA_REG_SDADC_5_WTHHLR_THRH_POS                                    RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_5_WTHHLR_THRH_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_9_MCR_EN (RW) */
#define RBA_REG_SDADC_9_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_9_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_MCR_MODE (RW) */
#define RBA_REG_SDADC_9_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_9_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_MCR_GECEN (RW) */
#define RBA_REG_SDADC_9_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_9_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_MCR_WRMODE (RW) */
#define RBA_REG_SDADC_9_MCR_WRMODE_POS                                     RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_9_MCR_WRMODE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_MCR_VCOMSEL (RW) */
#define RBA_REG_SDADC_9_MCR_VCOMSEL_POS                                    RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_9_MCR_VCOMSEL_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_MCR_FRZ (RW) */
#define RBA_REG_SDADC_9_MCR_FRZ_POS                                        RBA_REG_SDADC_UL(7)
#define RBA_REG_SDADC_9_MCR_FRZ_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_MCR_TRIGSEL (RW) */
#define RBA_REG_SDADC_9_MCR_TRIGSEL_POS                                    RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_9_MCR_TRIGSEL_LEN                                    RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_9_MCR_TRIGEN (RW) */
#define RBA_REG_SDADC_9_MCR_TRIGEN_POS                                     RBA_REG_SDADC_UL(12)
#define RBA_REG_SDADC_9_MCR_TRIGEN_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_MCR_TRIGEDSEL (RW) */
#define RBA_REG_SDADC_9_MCR_TRIGEDSEL_POS                                  RBA_REG_SDADC_UL(13)
#define RBA_REG_SDADC_9_MCR_TRIGEDSEL_LEN                                  RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_9_MCR_WDGEN (RW) */
#define RBA_REG_SDADC_9_MCR_WDGEN_POS                                      RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_9_MCR_WDGEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_9_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_9_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_9_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_9_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_MCR_PGAN (RW) */
#define RBA_REG_SDADC_9_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_9_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_9_MCR_PDR (RW) */
#define RBA_REG_SDADC_9_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_9_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_9_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_9_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_9_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_9_CSR_ANCHSEL_WRAP (RW) */
#define RBA_REG_SDADC_9_CSR_ANCHSEL_WRAP_POS                               RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_9_CSR_ANCHSEL_WRAP_LEN                               RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_9_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_9_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_9_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_9_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_9_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_9_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_9_SFR_DFFF (W1C) */
#define RBA_REG_SDADC_9_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_9_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_SFR_DFORF (W1C) */
#define RBA_REG_SDADC_9_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_9_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_SFR_CDVF (RO) */
#define RBA_REG_SDADC_9_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_9_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_SFR_WTHL (W1C) */
#define RBA_REG_SDADC_9_SFR_WTHL_POS                                       RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_9_SFR_WTHL_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_SFR_WTHH (W1C) */
#define RBA_REG_SDADC_9_SFR_WTHH_POS                                       RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_9_SFR_WTHH_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_SFR_DFEF (RO) */
#define RBA_REG_SDADC_9_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_9_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_SFR_ANCHSEL_CNT (RO) */
#define RBA_REG_SDADC_9_SFR_ANCHSEL_CNT_POS                                RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_9_SFR_ANCHSEL_CNT_LEN                                RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_9_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_9_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_9_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_9_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_9_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_9_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_9_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_RSER_WTHDIRE (RW) */
#define RBA_REG_SDADC_9_RSER_WTHDIRE_POS                                   RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_9_RSER_WTHDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_9_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_9_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_9_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_9_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_RSER_WTHDIRS (RW) */
#define RBA_REG_SDADC_9_RSER_WTHDIRS_POS                                   RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_9_RSER_WTHDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_OSDR_OSD (RW) */
#define RBA_REG_SDADC_9_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_9_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_9_FCR_FE (RW) */
#define RBA_REG_SDADC_9_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_9_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_FCR_FSIZE (RO) */
#define RBA_REG_SDADC_9_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_9_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_9_FCR_FOWEN (RW) */
#define RBA_REG_SDADC_9_FCR_FOWEN_POS                                      RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_9_FCR_FOWEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_9_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_9_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_9_FCR_FRST (WORZ) */
#define RBA_REG_SDADC_9_FCR_FRST_POS                                       RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_9_FCR_FRST_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_9_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_9_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_9_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_9_CDRODA0_CDATA (RO) */
#define RBA_REG_SDADC_9_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_9_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_9_WTHHLR_THRL (RW) */
#define RBA_REG_SDADC_9_WTHHLR_THRL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_9_WTHHLR_THRL_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_9_WTHHLR_THRH (RW) */
#define RBA_REG_SDADC_9_WTHHLR_THRH_POS                                    RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_9_WTHHLR_THRH_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_3_MCR_EN (RW) */
#define RBA_REG_SDADC_3_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_MODE (RW) */
#define RBA_REG_SDADC_3_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_3_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_GECEN (RW) */
#define RBA_REG_SDADC_3_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_3_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_WRMODE (RW) */
#define RBA_REG_SDADC_3_MCR_WRMODE_POS                                     RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_3_MCR_WRMODE_LEN                                     RBA_REG_SDADC_UL(1)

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

/* RBA_REG_SDADC_3_MCR_WDGEN (RW) */
#define RBA_REG_SDADC_3_MCR_WDGEN_POS                                      RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_3_MCR_WDGEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_3_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_3_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_3_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_3_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_MCR_PGAN (RW) */
#define RBA_REG_SDADC_3_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_3_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_3_MCR_PDR (RW) */
#define RBA_REG_SDADC_3_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_3_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_3_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_3_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_3_CSR_ANCHSEL_WRAP (RW) */
#define RBA_REG_SDADC_3_CSR_ANCHSEL_WRAP_POS                               RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_3_CSR_ANCHSEL_WRAP_LEN                               RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_3_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_3_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_3_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_3_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_3_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_3_SFR_DFFF (W1C) */
#define RBA_REG_SDADC_3_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_SFR_DFORF (W1C) */
#define RBA_REG_SDADC_3_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_3_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_SFR_CDVF (RO) */
#define RBA_REG_SDADC_3_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_3_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_SFR_WTHL (W1C) */
#define RBA_REG_SDADC_3_SFR_WTHL_POS                                       RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_3_SFR_WTHL_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_SFR_WTHH (W1C) */
#define RBA_REG_SDADC_3_SFR_WTHH_POS                                       RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_3_SFR_WTHH_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_SFR_DFEF (RO) */
#define RBA_REG_SDADC_3_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_3_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_SFR_ANCHSEL_CNT (RO) */
#define RBA_REG_SDADC_3_SFR_ANCHSEL_CNT_POS                                RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_3_SFR_ANCHSEL_CNT_LEN                                RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_3_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_3_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_3_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_3_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_3_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_3_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_RSER_WTHDIRE (RW) */
#define RBA_REG_SDADC_3_RSER_WTHDIRE_POS                                   RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_3_RSER_WTHDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_3_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_3_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_3_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_3_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_RSER_WTHDIRS (RW) */
#define RBA_REG_SDADC_3_RSER_WTHDIRS_POS                                   RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_3_RSER_WTHDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_OSDR_OSD (RW) */
#define RBA_REG_SDADC_3_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_3_FCR_FE (RW) */
#define RBA_REG_SDADC_3_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_FCR_FSIZE (RO) */
#define RBA_REG_SDADC_3_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_3_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_3_FCR_FOWEN (RW) */
#define RBA_REG_SDADC_3_FCR_FOWEN_POS                                      RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_3_FCR_FOWEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_3_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_3_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_3_FCR_FRST (WORZ) */
#define RBA_REG_SDADC_3_FCR_FRST_POS                                       RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_3_FCR_FRST_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_3_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_3_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_3_CDRODA0_CDATA (RO) */
#define RBA_REG_SDADC_3_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_3_WTHHLR_THRL (RW) */
#define RBA_REG_SDADC_3_WTHHLR_THRL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_3_WTHHLR_THRL_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_3_WTHHLR_THRH (RW) */
#define RBA_REG_SDADC_3_WTHHLR_THRH_POS                                    RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_3_WTHHLR_THRH_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_8_MCR_EN (RW) */
#define RBA_REG_SDADC_8_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_8_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_MCR_MODE (RW) */
#define RBA_REG_SDADC_8_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_8_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_MCR_GECEN (RW) */
#define RBA_REG_SDADC_8_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_8_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_MCR_WRMODE (RW) */
#define RBA_REG_SDADC_8_MCR_WRMODE_POS                                     RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_8_MCR_WRMODE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_MCR_VCOMSEL (RW) */
#define RBA_REG_SDADC_8_MCR_VCOMSEL_POS                                    RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_8_MCR_VCOMSEL_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_MCR_FRZ (RW) */
#define RBA_REG_SDADC_8_MCR_FRZ_POS                                        RBA_REG_SDADC_UL(7)
#define RBA_REG_SDADC_8_MCR_FRZ_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_MCR_TRIGSEL (RW) */
#define RBA_REG_SDADC_8_MCR_TRIGSEL_POS                                    RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_8_MCR_TRIGSEL_LEN                                    RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_8_MCR_TRIGEN (RW) */
#define RBA_REG_SDADC_8_MCR_TRIGEN_POS                                     RBA_REG_SDADC_UL(12)
#define RBA_REG_SDADC_8_MCR_TRIGEN_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_MCR_TRIGEDSEL (RW) */
#define RBA_REG_SDADC_8_MCR_TRIGEDSEL_POS                                  RBA_REG_SDADC_UL(13)
#define RBA_REG_SDADC_8_MCR_TRIGEDSEL_LEN                                  RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_8_MCR_WDGEN (RW) */
#define RBA_REG_SDADC_8_MCR_WDGEN_POS                                      RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_8_MCR_WDGEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_8_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_8_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_8_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_8_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_MCR_PGAN (RW) */
#define RBA_REG_SDADC_8_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_8_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_8_MCR_PDR (RW) */
#define RBA_REG_SDADC_8_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_8_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_8_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_8_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_8_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_8_CSR_ANCHSEL_WRAP (RW) */
#define RBA_REG_SDADC_8_CSR_ANCHSEL_WRAP_POS                               RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_8_CSR_ANCHSEL_WRAP_LEN                               RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_8_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_8_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_8_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_8_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_8_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_8_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_8_SFR_DFFF (W1C) */
#define RBA_REG_SDADC_8_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_8_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_SFR_DFORF (W1C) */
#define RBA_REG_SDADC_8_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_8_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_SFR_CDVF (RO) */
#define RBA_REG_SDADC_8_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_8_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_SFR_WTHL (W1C) */
#define RBA_REG_SDADC_8_SFR_WTHL_POS                                       RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_8_SFR_WTHL_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_SFR_WTHH (W1C) */
#define RBA_REG_SDADC_8_SFR_WTHH_POS                                       RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_8_SFR_WTHH_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_SFR_DFEF (RO) */
#define RBA_REG_SDADC_8_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_8_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_SFR_ANCHSEL_CNT (RO) */
#define RBA_REG_SDADC_8_SFR_ANCHSEL_CNT_POS                                RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_8_SFR_ANCHSEL_CNT_LEN                                RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_8_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_8_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_8_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_8_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_8_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_8_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_8_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_RSER_WTHDIRE (RW) */
#define RBA_REG_SDADC_8_RSER_WTHDIRE_POS                                   RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_8_RSER_WTHDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_8_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_8_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_8_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_8_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_RSER_WTHDIRS (RW) */
#define RBA_REG_SDADC_8_RSER_WTHDIRS_POS                                   RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_8_RSER_WTHDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_OSDR_OSD (RW) */
#define RBA_REG_SDADC_8_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_8_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_8_FCR_FE (RW) */
#define RBA_REG_SDADC_8_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_8_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_FCR_FSIZE (RO) */
#define RBA_REG_SDADC_8_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_8_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_8_FCR_FOWEN (RW) */
#define RBA_REG_SDADC_8_FCR_FOWEN_POS                                      RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_8_FCR_FOWEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_8_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_8_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_8_FCR_FRST (WORZ) */
#define RBA_REG_SDADC_8_FCR_FRST_POS                                       RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_8_FCR_FRST_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_8_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_8_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_8_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_8_CDRODA0_CDATA (RO) */
#define RBA_REG_SDADC_8_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_8_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_8_WTHHLR_THRL (RW) */
#define RBA_REG_SDADC_8_WTHHLR_THRL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_8_WTHHLR_THRL_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_8_WTHHLR_THRH (RW) */
#define RBA_REG_SDADC_8_WTHHLR_THRH_POS                                    RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_8_WTHHLR_THRH_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_2_MCR_EN (RW) */
#define RBA_REG_SDADC_2_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_MODE (RW) */
#define RBA_REG_SDADC_2_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_2_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_GECEN (RW) */
#define RBA_REG_SDADC_2_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_2_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_WRMODE (RW) */
#define RBA_REG_SDADC_2_MCR_WRMODE_POS                                     RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_2_MCR_WRMODE_LEN                                     RBA_REG_SDADC_UL(1)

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

/* RBA_REG_SDADC_2_MCR_WDGEN (RW) */
#define RBA_REG_SDADC_2_MCR_WDGEN_POS                                      RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_2_MCR_WDGEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_2_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_2_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_2_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_2_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_MCR_PGAN (RW) */
#define RBA_REG_SDADC_2_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_2_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_2_MCR_PDR (RW) */
#define RBA_REG_SDADC_2_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_2_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_2_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_2_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_2_CSR_ANCHSEL_WRAP (RW) */
#define RBA_REG_SDADC_2_CSR_ANCHSEL_WRAP_POS                               RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_2_CSR_ANCHSEL_WRAP_LEN                               RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_2_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_2_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_2_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_2_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_2_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_2_SFR_DFFF (W1C) */
#define RBA_REG_SDADC_2_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_SFR_DFORF (W1C) */
#define RBA_REG_SDADC_2_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_2_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_SFR_CDVF (RO) */
#define RBA_REG_SDADC_2_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_2_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_SFR_WTHL (W1C) */
#define RBA_REG_SDADC_2_SFR_WTHL_POS                                       RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_2_SFR_WTHL_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_SFR_WTHH (W1C) */
#define RBA_REG_SDADC_2_SFR_WTHH_POS                                       RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_2_SFR_WTHH_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_SFR_DFEF (RO) */
#define RBA_REG_SDADC_2_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_2_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_SFR_ANCHSEL_CNT (RO) */
#define RBA_REG_SDADC_2_SFR_ANCHSEL_CNT_POS                                RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_2_SFR_ANCHSEL_CNT_LEN                                RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_2_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_2_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_2_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_2_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_2_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_2_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_RSER_WTHDIRE (RW) */
#define RBA_REG_SDADC_2_RSER_WTHDIRE_POS                                   RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_2_RSER_WTHDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_2_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_2_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_2_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_2_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_RSER_WTHDIRS (RW) */
#define RBA_REG_SDADC_2_RSER_WTHDIRS_POS                                   RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_2_RSER_WTHDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_OSDR_OSD (RW) */
#define RBA_REG_SDADC_2_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_2_FCR_FE (RW) */
#define RBA_REG_SDADC_2_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_FCR_FSIZE (RO) */
#define RBA_REG_SDADC_2_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_2_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_2_FCR_FOWEN (RW) */
#define RBA_REG_SDADC_2_FCR_FOWEN_POS                                      RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_2_FCR_FOWEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_2_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_2_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_2_FCR_FRST (WORZ) */
#define RBA_REG_SDADC_2_FCR_FRST_POS                                       RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_2_FCR_FRST_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_2_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_2_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_2_CDRODA0_CDATA (RO) */
#define RBA_REG_SDADC_2_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_2_WTHHLR_THRL (RW) */
#define RBA_REG_SDADC_2_WTHHLR_THRL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_2_WTHHLR_THRL_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_2_WTHHLR_THRH (RW) */
#define RBA_REG_SDADC_2_WTHHLR_THRH_POS                                    RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_2_WTHHLR_THRH_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_7_MCR_EN (RW) */
#define RBA_REG_SDADC_7_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_7_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_MCR_MODE (RW) */
#define RBA_REG_SDADC_7_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_7_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_MCR_GECEN (RW) */
#define RBA_REG_SDADC_7_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_7_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_MCR_WRMODE (RW) */
#define RBA_REG_SDADC_7_MCR_WRMODE_POS                                     RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_7_MCR_WRMODE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_MCR_VCOMSEL (RW) */
#define RBA_REG_SDADC_7_MCR_VCOMSEL_POS                                    RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_7_MCR_VCOMSEL_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_MCR_FRZ (RW) */
#define RBA_REG_SDADC_7_MCR_FRZ_POS                                        RBA_REG_SDADC_UL(7)
#define RBA_REG_SDADC_7_MCR_FRZ_LEN                                        RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_MCR_TRIGSEL (RW) */
#define RBA_REG_SDADC_7_MCR_TRIGSEL_POS                                    RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_7_MCR_TRIGSEL_LEN                                    RBA_REG_SDADC_UL(4)

/* RBA_REG_SDADC_7_MCR_TRIGEN (RW) */
#define RBA_REG_SDADC_7_MCR_TRIGEN_POS                                     RBA_REG_SDADC_UL(12)
#define RBA_REG_SDADC_7_MCR_TRIGEN_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_MCR_TRIGEDSEL (RW) */
#define RBA_REG_SDADC_7_MCR_TRIGEDSEL_POS                                  RBA_REG_SDADC_UL(13)
#define RBA_REG_SDADC_7_MCR_TRIGEDSEL_LEN                                  RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_7_MCR_WDGEN (RW) */
#define RBA_REG_SDADC_7_MCR_WDGEN_POS                                      RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_7_MCR_WDGEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_7_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_7_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_7_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_7_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_MCR_PGAN (RW) */
#define RBA_REG_SDADC_7_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_7_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_7_MCR_PDR (RW) */
#define RBA_REG_SDADC_7_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_7_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_7_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_7_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_7_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_7_CSR_ANCHSEL_WRAP (RW) */
#define RBA_REG_SDADC_7_CSR_ANCHSEL_WRAP_POS                               RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_7_CSR_ANCHSEL_WRAP_LEN                               RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_7_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_7_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_7_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_7_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_7_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_7_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_7_SFR_DFFF (W1C) */
#define RBA_REG_SDADC_7_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_7_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_SFR_DFORF (W1C) */
#define RBA_REG_SDADC_7_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_7_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_SFR_CDVF (RO) */
#define RBA_REG_SDADC_7_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_7_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_SFR_WTHL (W1C) */
#define RBA_REG_SDADC_7_SFR_WTHL_POS                                       RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_7_SFR_WTHL_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_SFR_WTHH (W1C) */
#define RBA_REG_SDADC_7_SFR_WTHH_POS                                       RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_7_SFR_WTHH_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_SFR_DFEF (RO) */
#define RBA_REG_SDADC_7_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_7_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_SFR_ANCHSEL_CNT (RO) */
#define RBA_REG_SDADC_7_SFR_ANCHSEL_CNT_POS                                RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_7_SFR_ANCHSEL_CNT_LEN                                RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_7_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_7_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_7_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_7_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_7_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_7_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_7_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_RSER_WTHDIRE (RW) */
#define RBA_REG_SDADC_7_RSER_WTHDIRE_POS                                   RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_7_RSER_WTHDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_7_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_7_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_7_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_7_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_RSER_WTHDIRS (RW) */
#define RBA_REG_SDADC_7_RSER_WTHDIRS_POS                                   RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_7_RSER_WTHDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_OSDR_OSD (RW) */
#define RBA_REG_SDADC_7_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_7_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_7_FCR_FE (RW) */
#define RBA_REG_SDADC_7_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_7_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_FCR_FSIZE (RO) */
#define RBA_REG_SDADC_7_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_7_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_7_FCR_FOWEN (RW) */
#define RBA_REG_SDADC_7_FCR_FOWEN_POS                                      RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_7_FCR_FOWEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_7_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_7_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_7_FCR_FRST (WORZ) */
#define RBA_REG_SDADC_7_FCR_FRST_POS                                       RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_7_FCR_FRST_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_7_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_7_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_7_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_7_CDRODA0_CDATA (RO) */
#define RBA_REG_SDADC_7_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_7_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_7_WTHHLR_THRL (RW) */
#define RBA_REG_SDADC_7_WTHHLR_THRL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_7_WTHHLR_THRL_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_7_WTHHLR_THRH (RW) */
#define RBA_REG_SDADC_7_WTHHLR_THRH_POS                                    RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_7_WTHHLR_THRH_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_0_MCR_EN (RW) */
#define RBA_REG_SDADC_0_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_MODE (RW) */
#define RBA_REG_SDADC_0_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_0_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_GECEN (RW) */
#define RBA_REG_SDADC_0_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_0_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_WRMODE (RW) */
#define RBA_REG_SDADC_0_MCR_WRMODE_POS                                     RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_0_MCR_WRMODE_LEN                                     RBA_REG_SDADC_UL(1)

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

/* RBA_REG_SDADC_0_MCR_WDGEN (RW) */
#define RBA_REG_SDADC_0_MCR_WDGEN_POS                                      RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_0_MCR_WDGEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_0_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_0_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_0_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_0_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_MCR_PGAN (RW) */
#define RBA_REG_SDADC_0_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_0_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_0_MCR_PDR (RW) */
#define RBA_REG_SDADC_0_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_0_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_0_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_0_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_0_CSR_ANCHSEL_WRAP (RW) */
#define RBA_REG_SDADC_0_CSR_ANCHSEL_WRAP_POS                               RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_0_CSR_ANCHSEL_WRAP_LEN                               RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_0_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_0_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_0_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_0_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_0_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_0_SFR_DFFF (W1C) */
#define RBA_REG_SDADC_0_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_SFR_DFORF (W1C) */
#define RBA_REG_SDADC_0_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_0_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_SFR_CDVF (RO) */
#define RBA_REG_SDADC_0_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_0_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_SFR_WTHL (W1C) */
#define RBA_REG_SDADC_0_SFR_WTHL_POS                                       RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_0_SFR_WTHL_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_SFR_WTHH (W1C) */
#define RBA_REG_SDADC_0_SFR_WTHH_POS                                       RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_0_SFR_WTHH_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_SFR_DFEF (RO) */
#define RBA_REG_SDADC_0_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_0_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_SFR_ANCHSEL_CNT (RO) */
#define RBA_REG_SDADC_0_SFR_ANCHSEL_CNT_POS                                RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_0_SFR_ANCHSEL_CNT_LEN                                RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_0_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_0_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_0_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_0_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_0_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_0_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_RSER_WTHDIRE (RW) */
#define RBA_REG_SDADC_0_RSER_WTHDIRE_POS                                   RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_0_RSER_WTHDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_0_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_0_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_0_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_0_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_RSER_WTHDIRS (RW) */
#define RBA_REG_SDADC_0_RSER_WTHDIRS_POS                                   RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_0_RSER_WTHDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_OSDR_OSD (RW) */
#define RBA_REG_SDADC_0_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_0_FCR_FE (RW) */
#define RBA_REG_SDADC_0_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_FCR_FSIZE (RO) */
#define RBA_REG_SDADC_0_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_0_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_0_FCR_FOWEN (RW) */
#define RBA_REG_SDADC_0_FCR_FOWEN_POS                                      RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_0_FCR_FOWEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_0_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_0_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_0_FCR_FRST (WORZ) */
#define RBA_REG_SDADC_0_FCR_FRST_POS                                       RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_0_FCR_FRST_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_0_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_0_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_0_CDRODA0_CDATA (RO) */
#define RBA_REG_SDADC_0_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_0_WTHHLR_THRL (RW) */
#define RBA_REG_SDADC_0_WTHHLR_THRL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_0_WTHHLR_THRL_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_0_WTHHLR_THRH (RW) */
#define RBA_REG_SDADC_0_WTHHLR_THRH_POS                                    RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_0_WTHHLR_THRH_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_4_MCR_EN (RW) */
#define RBA_REG_SDADC_4_MCR_EN_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_MCR_EN_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_MODE (RW) */
#define RBA_REG_SDADC_4_MCR_MODE_POS                                       RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_4_MCR_MODE_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_GECEN (RW) */
#define RBA_REG_SDADC_4_MCR_GECEN_POS                                      RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_4_MCR_GECEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_WRMODE (RW) */
#define RBA_REG_SDADC_4_MCR_WRMODE_POS                                     RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_4_MCR_WRMODE_LEN                                     RBA_REG_SDADC_UL(1)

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

/* RBA_REG_SDADC_4_MCR_WDGEN (RW) */
#define RBA_REG_SDADC_4_MCR_WDGEN_POS                                      RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_4_MCR_WDGEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_HPFEN (RW) */
#define RBA_REG_SDADC_4_MCR_HPFEN_POS                                      RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_4_MCR_HPFEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_EMSEL (RW) */
#define RBA_REG_SDADC_4_MCR_EMSEL_POS                                      RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_4_MCR_EMSEL_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_MCR_PGAN (RW) */
#define RBA_REG_SDADC_4_MCR_PGAN_POS                                       RBA_REG_SDADC_UL(20)
#define RBA_REG_SDADC_4_MCR_PGAN_LEN                                       RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_4_MCR_PDR (RW) */
#define RBA_REG_SDADC_4_MCR_PDR_POS                                        RBA_REG_SDADC_UL(24)
#define RBA_REG_SDADC_4_MCR_PDR_LEN                                        RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_4_CSR_ANCHSEL (RW) */
#define RBA_REG_SDADC_4_CSR_ANCHSEL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_CSR_ANCHSEL_LEN                                    RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_4_CSR_ANCHSEL_WRAP (RW) */
#define RBA_REG_SDADC_4_CSR_ANCHSEL_WRAP_POS                               RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_4_CSR_ANCHSEL_WRAP_LEN                               RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_4_CSR_BIASEN (RW) */
#define RBA_REG_SDADC_4_CSR_BIASEN_POS                                     RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_4_CSR_BIASEN_LEN                                     RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_4_RKR_RESET_KEY (RW) */
#define RBA_REG_SDADC_4_RKR_RESET_KEY_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_RKR_RESET_KEY_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_4_SFR_DFFF (W1C) */
#define RBA_REG_SDADC_4_SFR_DFFF_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_SFR_DFFF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_SFR_DFORF (W1C) */
#define RBA_REG_SDADC_4_SFR_DFORF_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_4_SFR_DFORF_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_SFR_CDVF (RO) */
#define RBA_REG_SDADC_4_SFR_CDVF_POS                                       RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_4_SFR_CDVF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_SFR_WTHL (W1C) */
#define RBA_REG_SDADC_4_SFR_WTHL_POS                                       RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_4_SFR_WTHL_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_SFR_WTHH (W1C) */
#define RBA_REG_SDADC_4_SFR_WTHH_POS                                       RBA_REG_SDADC_UL(4)
#define RBA_REG_SDADC_4_SFR_WTHH_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_SFR_DFEF (RO) */
#define RBA_REG_SDADC_4_SFR_DFEF_POS                                       RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_4_SFR_DFEF_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_SFR_ANCHSEL_CNT (RO) */
#define RBA_REG_SDADC_4_SFR_ANCHSEL_CNT_POS                                RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_4_SFR_ANCHSEL_CNT_LEN                                RBA_REG_SDADC_UL(3)

/* RBA_REG_SDADC_4_RSER_DFFDIRE (RW) */
#define RBA_REG_SDADC_4_RSER_DFFDIRE_POS                                   RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_RSER_DFFDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_RSER_DFORIE (RW) */
#define RBA_REG_SDADC_4_RSER_DFORIE_POS                                    RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_4_RSER_DFORIE_LEN                                    RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_RSER_CDVEE (RW) */
#define RBA_REG_SDADC_4_RSER_CDVEE_POS                                     RBA_REG_SDADC_UL(2)
#define RBA_REG_SDADC_4_RSER_CDVEE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_RSER_WTHDIRE (RW) */
#define RBA_REG_SDADC_4_RSER_WTHDIRE_POS                                   RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_4_RSER_WTHDIRE_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_RSER_GDIGE (RW) */
#define RBA_REG_SDADC_4_RSER_GDIGE_POS                                     RBA_REG_SDADC_UL(15)
#define RBA_REG_SDADC_4_RSER_GDIGE_LEN                                     RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_RSER_DFFDIRS (RW) */
#define RBA_REG_SDADC_4_RSER_DFFDIRS_POS                                   RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_4_RSER_DFFDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_RSER_WTHDIRS (RW) */
#define RBA_REG_SDADC_4_RSER_WTHDIRS_POS                                   RBA_REG_SDADC_UL(17)
#define RBA_REG_SDADC_4_RSER_WTHDIRS_LEN                                   RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_OSDR_OSD (RW) */
#define RBA_REG_SDADC_4_OSDR_OSD_POS                                       RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_OSDR_OSD_LEN                                       RBA_REG_SDADC_UL(8)

/* RBA_REG_SDADC_4_FCR_FE (RW) */
#define RBA_REG_SDADC_4_FCR_FE_POS                                         RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_FCR_FE_LEN                                         RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_FCR_FSIZE (RO) */
#define RBA_REG_SDADC_4_FCR_FSIZE_POS                                      RBA_REG_SDADC_UL(1)
#define RBA_REG_SDADC_4_FCR_FSIZE_LEN                                      RBA_REG_SDADC_UL(2)

/* RBA_REG_SDADC_4_FCR_FOWEN (RW) */
#define RBA_REG_SDADC_4_FCR_FOWEN_POS                                      RBA_REG_SDADC_UL(3)
#define RBA_REG_SDADC_4_FCR_FOWEN_LEN                                      RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_FCR_FTHLD (RW) */
#define RBA_REG_SDADC_4_FCR_FTHLD_POS                                      RBA_REG_SDADC_UL(8)
#define RBA_REG_SDADC_4_FCR_FTHLD_LEN                                      RBA_REG_SDADC_UL(5)

/* RBA_REG_SDADC_4_FCR_FRST (WORZ) */
#define RBA_REG_SDADC_4_FCR_FRST_POS                                       RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_4_FCR_FRST_LEN                                       RBA_REG_SDADC_UL(1)

/* RBA_REG_SDADC_4_STKR_ST_KEY (RW) */
#define RBA_REG_SDADC_4_STKR_ST_KEY_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_STKR_ST_KEY_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_4_CDRODA0_CDATA (RO) */
#define RBA_REG_SDADC_4_CDRODA0_CDATA_POS                                  RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_CDRODA0_CDATA_LEN                                  RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_4_WTHHLR_THRL (RW) */
#define RBA_REG_SDADC_4_WTHHLR_THRL_POS                                    RBA_REG_SDADC_UL(0)
#define RBA_REG_SDADC_4_WTHHLR_THRL_LEN                                    RBA_REG_SDADC_UL(16)

/* RBA_REG_SDADC_4_WTHHLR_THRH (RW) */
#define RBA_REG_SDADC_4_WTHHLR_THRH_POS                                    RBA_REG_SDADC_UL(16)
#define RBA_REG_SDADC_4_WTHHLR_THRH_LEN                                    RBA_REG_SDADC_UL(16)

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
