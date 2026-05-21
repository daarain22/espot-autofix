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

#ifndef RBA_QSPI_IFX_DEV3_H
#define RBA_QSPI_IFX_DEV3_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_QSPI_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module QSPI on TC27xA
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0001F00] : Clock Control Register
    volatile uint32 PISEL;                                           //[0xF0001F04] : Port Input Select Register
    volatile uint32 ID;                                              //[0xF0001F08] : Module Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF0001F0C...0xF0001F0F] : reserved space
    volatile uint32 GLOBALCON;                                       //[0xF0001F10] : Global Configuration Register
    volatile uint32 GLOBALCON1;                                      //[0xF0001F14] : Global Configuration Register 1
    volatile uint32 BACON;                                           //[0xF0001F18] : Basic Configuration Register
    volatile uint32 BACONPWM;                                        //[0xF0001F1C] : Basic Configuration Register 1
    volatile uint32 ECON[8];                                         //[0xF0001F20...0xF0001F3C] : Configuration Extension 0
    volatile uint32 STATUS;                                          //[0xF0001F40] : Status Register
    volatile uint32 STATUS1;                                         //[0xF0001F44] : Status Register 1
    volatile uint32 SSOC;                                            //[0xF0001F48] : Slave Select Output Control Register
    volatile uint32 MASK;                                            //[0xF0001F4C] : Mask Register
    volatile uint32 INJECT;                                          //[0xF0001F50] : Inject Register
    volatile uint32 FLAGSCLEAR;                                      //[0xF0001F54] : Flags Clear Register
    volatile uint32 RESERVED1[1];                                    //[0xF0001F58...0xF0001F5B] : reserved space
    volatile uint32 MIXENTRY;                                        //[0xF0001F5C] : MIX_ENTRY Register
    volatile uint32 BACONENTRY;                                      //[0xF0001F60] : BACON_ENTRY Register
    volatile uint32 DATAENTRY[8];                                    //[0xF0001F64...0xF0001F80] : DATA_ENTRY Register 0
    volatile uint32 RESERVED2[3];                                    //[0xF0001F84...0xF0001F8F] : reserved space
    volatile uint32 RXEXIT;                                          //[0xF0001F90] : RX_EXIT Register
    volatile uint32 RESERVED3[21];                                   //[0xF0001F94...0xF0001FE7] : reserved space
    volatile uint32 OCS;                                             //[0xF0001FE8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF0001FEC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF0001FF0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF0001FF4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF0001FF8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF0001FFC] : Access Enable Register 0
} rba_Reg_QSPI_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_QSPI_tst QSPI0           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_QSPI_tst QSPI1           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_QSPI_tst QSPI2           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_QSPI_tst QSPI3           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_QSPI_tst QSPI4           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_QSPI_tst QSPI[5]         RBA_REG_ATTR_MEM_ZBSS_SECTION;

/*
 ***************************************************************************************************
 * Definitions of bits and bitfields.
 * Each bit(field) is defined by its position and length.
 *
 * Example:
 *                       /- length -\
 *           0000 0000 00xx xxxx xxxx 0000 0000 0000
 *           |                      ^              |
 *      Bit 31                      |              Bit 0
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

/* RBA_REG_QSPI_CLC_DISR (rw) */
#define RBA_REG_QSPI_CLC_DISR_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_CLC_DISR_LEN                                          RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_CLC_DISS (rh) */
#define RBA_REG_QSPI_CLC_DISS_POS                                          RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI_CLC_DISS_LEN                                          RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_CLC_EDIS (rw) */
#define RBA_REG_QSPI_CLC_EDIS_POS                                          RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI_CLC_EDIS_LEN                                          RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_PISEL_MRIS (rw) */
#define RBA_REG_QSPI_PISEL_MRIS_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_PISEL_MRIS_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_PISEL_SRIS (rw) */
#define RBA_REG_QSPI_PISEL_SRIS_POS                                        RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI_PISEL_SRIS_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_PISEL_SCIS (rw) */
#define RBA_REG_QSPI_PISEL_SCIS_POS                                        RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI_PISEL_SCIS_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_PISEL_SLSIS (rw) */
#define RBA_REG_QSPI_PISEL_SLSIS_POS                                       RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_PISEL_SLSIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_ID_MODREV (r) */
#define RBA_REG_QSPI_ID_MODREV_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_ID_MODREV_LEN                                         RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI_ID_MODTYPE (r) */
#define RBA_REG_QSPI_ID_MODTYPE_POS                                        RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI_ID_MODTYPE_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI_ID_MODNUMBER (r) */
#define RBA_REG_QSPI_ID_MODNUMBER_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_ID_MODNUMBER_LEN                                      RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI_GLOBALCON_TQ (rw) */
#define RBA_REG_QSPI_GLOBALCON_TQ_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_GLOBALCON_TQ_LEN                                      RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI_GLOBALCON_SI (rw) */
#define RBA_REG_QSPI_GLOBALCON_SI_POS                                      RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI_GLOBALCON_SI_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_EXPECT (rw) */
#define RBA_REG_QSPI_GLOBALCON_EXPECT_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_GLOBALCON_EXPECT_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_GLOBALCON_LB (rw) */
#define RBA_REG_QSPI_GLOBALCON_LB_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI_GLOBALCON_LB_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_DEL0 (rw) */
#define RBA_REG_QSPI_GLOBALCON_DEL0_POS                                    RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI_GLOBALCON_DEL0_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_STROBE (rw) */
#define RBA_REG_QSPI_GLOBALCON_STROBE_POS                                  RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_GLOBALCON_STROBE_LEN                                  RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI_GLOBALCON_SRF (rw) */
#define RBA_REG_QSPI_GLOBALCON_SRF_POS                                     RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI_GLOBALCON_SRF_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_STIP (rw) */
#define RBA_REG_QSPI_GLOBALCON_STIP_POS                                    RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI_GLOBALCON_STIP_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_EN (rwh) */
#define RBA_REG_QSPI_GLOBALCON_EN_POS                                      RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI_GLOBALCON_EN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_MS (rw) */
#define RBA_REG_QSPI_GLOBALCON_MS_POS                                      RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI_GLOBALCON_MS_LEN                                      RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_GLOBALCON_AREN (rw) */
#define RBA_REG_QSPI_GLOBALCON_AREN_POS                                    RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI_GLOBALCON_AREN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_RESETS (w) */
#define RBA_REG_QSPI_GLOBALCON_RESETS_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_GLOBALCON_RESETS_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_GLOBALCON1_ERRORENS (rw) */
#define RBA_REG_QSPI_GLOBALCON1_ERRORENS_POS                               RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_GLOBALCON1_ERRORENS_LEN                               RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI_GLOBALCON1_TXEN (rw) */
#define RBA_REG_QSPI_GLOBALCON1_TXEN_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI_GLOBALCON1_TXEN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_RXEN (rw) */
#define RBA_REG_QSPI_GLOBALCON1_RXEN_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_GLOBALCON1_RXEN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_PT1EN (rw) */
#define RBA_REG_QSPI_GLOBALCON1_PT1EN_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI_GLOBALCON1_PT1EN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_PT2EN (rw) */
#define RBA_REG_QSPI_GLOBALCON1_PT2EN_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_GLOBALCON1_PT2EN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_HC1EN (rw) */
#define RBA_REG_QSPI_GLOBALCON1_HC1EN_POS                                  RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI_GLOBALCON1_HC1EN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_HC2EN (rw) */
#define RBA_REG_QSPI_GLOBALCON1_HC2EN_POS                                  RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI_GLOBALCON1_HC2EN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_USREN (rw) */
#define RBA_REG_QSPI_GLOBALCON1_USREN_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI_GLOBALCON1_USREN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_TXFIFOINT (rw) */
#define RBA_REG_QSPI_GLOBALCON1_TXFIFOINT_POS                              RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_GLOBALCON1_TXFIFOINT_LEN                              RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_GLOBALCON1_RXFIFOINT (rw) */
#define RBA_REG_QSPI_GLOBALCON1_RXFIFOINT_POS                              RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI_GLOBALCON1_RXFIFOINT_LEN                              RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_GLOBALCON1_PT1 (rw) */
#define RBA_REG_QSPI_GLOBALCON1_PT1_POS                                    RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI_GLOBALCON1_PT1_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_GLOBALCON1_PT2 (rw) */
#define RBA_REG_QSPI_GLOBALCON1_PT2_POS                                    RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI_GLOBALCON1_PT2_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_GLOBALCON1_TXFM (rw) */
#define RBA_REG_QSPI_GLOBALCON1_TXFM_POS                                   RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI_GLOBALCON1_TXFM_LEN                                   RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_GLOBALCON1_RXFM (rw) */
#define RBA_REG_QSPI_GLOBALCON1_RXFM_POS                                   RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_GLOBALCON1_RXFM_LEN                                   RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_GLOBALCON1_PWMVIOEN (rw) */
#define RBA_REG_QSPI_GLOBALCON1_PWMVIOEN_POS                               RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI_GLOBALCON1_PWMVIOEN_LEN                               RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_TVIOEN (rw) */
#define RBA_REG_QSPI_GLOBALCON1_TVIOEN_POS                                 RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI_GLOBALCON1_TVIOEN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACON_LAST (rh) */
#define RBA_REG_QSPI_BACON_LAST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_BACON_LAST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACON_IPRE (rh) */
#define RBA_REG_QSPI_BACON_IPRE_POS                                        RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI_BACON_IPRE_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACON_IDLE (rh) */
#define RBA_REG_QSPI_BACON_IDLE_POS                                        RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI_BACON_IDLE_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACON_LPRE (rh) */
#define RBA_REG_QSPI_BACON_LPRE_POS                                        RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI_BACON_LPRE_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACON_LEAD (rh) */
#define RBA_REG_QSPI_BACON_LEAD_POS                                        RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_BACON_LEAD_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACON_TPRE (rh) */
#define RBA_REG_QSPI_BACON_TPRE_POS                                        RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI_BACON_TPRE_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACON_TRAIL (rh) */
#define RBA_REG_QSPI_BACON_TRAIL_POS                                       RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_BACON_TRAIL_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACON_PARTYP (rh) */
#define RBA_REG_QSPI_BACON_PARTYP_POS                                      RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI_BACON_PARTYP_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACON_UINT (rh) */
#define RBA_REG_QSPI_BACON_UINT_POS                                        RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI_BACON_UINT_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACON_MSB (rh) */
#define RBA_REG_QSPI_BACON_MSB_POS                                         RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI_BACON_MSB_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACON_BYTE (rh) */
#define RBA_REG_QSPI_BACON_BYTE_POS                                        RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI_BACON_BYTE_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACON_DL (rh) */
#define RBA_REG_QSPI_BACON_DL_POS                                          RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI_BACON_DL_LEN                                          RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI_BACON_CS (rh) */
#define RBA_REG_QSPI_BACON_CS_POS                                          RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_BACON_CS_LEN                                          RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_BACONPWM_IPRE (rw) */
#define RBA_REG_QSPI_BACONPWM_IPRE_POS                                     RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI_BACONPWM_IPRE_LEN                                     RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACONPWM_IDLE (rw) */
#define RBA_REG_QSPI_BACONPWM_IDLE_POS                                     RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI_BACONPWM_IDLE_LEN                                     RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACONPWM_LPRE (rw) */
#define RBA_REG_QSPI_BACONPWM_LPRE_POS                                     RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI_BACONPWM_LPRE_LEN                                     RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACONPWM_LEAD (rw) */
#define RBA_REG_QSPI_BACONPWM_LEAD_POS                                     RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_BACONPWM_LEAD_LEN                                     RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACONPWM_TPRE (rw) */
#define RBA_REG_QSPI_BACONPWM_TPRE_POS                                     RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI_BACONPWM_TPRE_LEN                                     RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACONPWM_TRAIL (rw) */
#define RBA_REG_QSPI_BACONPWM_TRAIL_POS                                    RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_BACONPWM_TRAIL_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACONPWM_PARTYP (rw) */
#define RBA_REG_QSPI_BACONPWM_PARTYP_POS                                   RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI_BACONPWM_PARTYP_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACONPWM_MSB (rw) */
#define RBA_REG_QSPI_BACONPWM_MSB_POS                                      RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI_BACONPWM_MSB_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACONPWM_DL (rw) */
#define RBA_REG_QSPI_BACONPWM_DL_POS                                       RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI_BACONPWM_DL_LEN                                       RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI_BACONPWM_CS (rw) */
#define RBA_REG_QSPI_BACONPWM_CS_POS                                       RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_BACONPWM_CS_LEN                                       RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_ECONx_Q (rw) */
#define RBA_REG_QSPI_ECONx_Q_POS                                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_ECONx_Q_LEN                                           RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI_ECONx_A (rw) */
#define RBA_REG_QSPI_ECONx_A_POS                                           RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI_ECONx_A_LEN                                           RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_ECONx_B (rw) */
#define RBA_REG_QSPI_ECONx_B_POS                                           RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI_ECONx_B_LEN                                           RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_ECONx_C (rw) */
#define RBA_REG_QSPI_ECONx_C_POS                                           RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_ECONx_C_LEN                                           RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_ECONx_CPH (rw) */
#define RBA_REG_QSPI_ECONx_CPH_POS                                         RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_ECONx_CPH_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ECONx_CPOL (rw) */
#define RBA_REG_QSPI_ECONx_CPOL_POS                                        RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI_ECONx_CPOL_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ECONx_PAREN (rw) */
#define RBA_REG_QSPI_ECONx_PAREN_POS                                       RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI_ECONx_PAREN_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_ERRORFLAGS (rwh) */
#define RBA_REG_QSPI_STATUS_ERRORFLAGS_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_STATUS_ERRORFLAGS_LEN                                 RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI_STATUS_TXF (rwh) */
#define RBA_REG_QSPI_STATUS_TXF_POS                                        RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI_STATUS_TXF_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_RXF (rwh) */
#define RBA_REG_QSPI_STATUS_RXF_POS                                        RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_STATUS_RXF_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_PT1F (rwh) */
#define RBA_REG_QSPI_STATUS_PT1F_POS                                       RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI_STATUS_PT1F_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_PT2F (rwh) */
#define RBA_REG_QSPI_STATUS_PT2F_POS                                       RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_STATUS_PT2F_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_HC1F (rwh) */
#define RBA_REG_QSPI_STATUS_HC1F_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI_STATUS_HC1F_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_HC2F (rwh) */
#define RBA_REG_QSPI_STATUS_HC2F_POS                                       RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI_STATUS_HC2F_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_USRF (rwh) */
#define RBA_REG_QSPI_STATUS_USRF_POS                                       RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI_STATUS_USRF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_TXFIFOLEVEL (rh) */
#define RBA_REG_QSPI_STATUS_TXFIFOLEVEL_POS                                RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_STATUS_TXFIFOLEVEL_LEN                                RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_STATUS_RXFIFOLEVEL (rh) */
#define RBA_REG_QSPI_STATUS_RXFIFOLEVEL_POS                                RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI_STATUS_RXFIFOLEVEL_LEN                                RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_STATUS_SLAVESEL (rh) */
#define RBA_REG_QSPI_STATUS_SLAVESEL_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI_STATUS_SLAVESEL_LEN                                   RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_STATUS_RPV (rh) */
#define RBA_REG_QSPI_STATUS_RPV_POS                                        RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI_STATUS_RPV_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_TPV (rh) */
#define RBA_REG_QSPI_STATUS_TPV_POS                                        RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI_STATUS_TPV_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_PHASE (rh) */
#define RBA_REG_QSPI_STATUS_PHASE_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_STATUS_PHASE_LEN                                      RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_STATUS1_BITCOUNT (r) */
#define RBA_REG_QSPI_STATUS1_BITCOUNT_POS                                  RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_STATUS1_BITCOUNT_LEN                                  RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI_STATUS1_PWMVIO (rh) */
#define RBA_REG_QSPI_STATUS1_PWMVIO_POS                                    RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI_STATUS1_PWMVIO_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS1_MPWMVIO (w) */
#define RBA_REG_QSPI_STATUS1_MPWMVIO_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI_STATUS1_MPWMVIO_LEN                                   RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_STATUS1_TVIO (rh) */
#define RBA_REG_QSPI_STATUS1_TVIO_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI_STATUS1_TVIO_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS1_MTVIO (w) */
#define RBA_REG_QSPI_STATUS1_MTVIO_POS                                     RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_STATUS1_MTVIO_LEN                                     RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_SSOC_OEN (rw) */
#define RBA_REG_QSPI_SSOC_OEN_POS                                          RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_SSOC_OEN_LEN                                          RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI_SSOC_AOL (rw) */
#define RBA_REG_QSPI_SSOC_AOL_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_SSOC_AOL_LEN                                          RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI_MASK_MASK (rw) */
#define RBA_REG_QSPI_MASK_MASK_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_MASK_MASK_LEN                                         RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI_INJECT_INJECT (rw) */
#define RBA_REG_QSPI_INJECT_INJECT_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_INJECT_INJECT_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI_FLAGSCLEAR_ERRORCLEARS (w) */
#define RBA_REG_QSPI_FLAGSCLEAR_ERRORCLEARS_POS                            RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_FLAGSCLEAR_ERRORCLEARS_LEN                            RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI_FLAGSCLEAR_TXC (w) */
#define RBA_REG_QSPI_FLAGSCLEAR_TXC_POS                                    RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI_FLAGSCLEAR_TXC_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_FLAGSCLEAR_RXC (w) */
#define RBA_REG_QSPI_FLAGSCLEAR_RXC_POS                                    RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_FLAGSCLEAR_RXC_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_FLAGSCLEAR_PT1C (w) */
#define RBA_REG_QSPI_FLAGSCLEAR_PT1C_POS                                   RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI_FLAGSCLEAR_PT1C_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_FLAGSCLEAR_PT2C (w) */
#define RBA_REG_QSPI_FLAGSCLEAR_PT2C_POS                                   RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_FLAGSCLEAR_PT2C_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_FLAGSCLEAR_HC1C (w) */
#define RBA_REG_QSPI_FLAGSCLEAR_HC1C_POS                                   RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI_FLAGSCLEAR_HC1C_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_FLAGSCLEAR_HC2C (w) */
#define RBA_REG_QSPI_FLAGSCLEAR_HC2C_POS                                   RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI_FLAGSCLEAR_HC2C_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_FLAGSCLEAR_USRC (w) */
#define RBA_REG_QSPI_FLAGSCLEAR_USRC_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI_FLAGSCLEAR_USRC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_MIXENTRY_E (w) */
#define RBA_REG_QSPI_MIXENTRY_E_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_MIXENTRY_E_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI_BACONENTRY_E (w) */
#define RBA_REG_QSPI_BACONENTRY_E_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_BACONENTRY_E_LEN                                      RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI_DATAENTRYx_E (w) */
#define RBA_REG_QSPI_DATAENTRYx_E_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_DATAENTRYx_E_LEN                                      RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI_RXEXIT_E (r) */
#define RBA_REG_QSPI_RXEXIT_E_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_RXEXIT_E_LEN                                          RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI_OCS_SUS (rw) */
#define RBA_REG_QSPI_OCS_SUS_POS                                           RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI_OCS_SUS_LEN                                           RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_OCS_SUS_P (w) */
#define RBA_REG_QSPI_OCS_SUS_P_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_OCS_SUS_P_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_OCS_SUSSTA (rh) */
#define RBA_REG_QSPI_OCS_SUSSTA_POS                                        RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI_OCS_SUSSTA_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_KRSTCLR_CLR (w) */
#define RBA_REG_QSPI_KRSTCLR_CLR_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_KRSTCLR_CLR_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_KRST1_RST (rwh) */
#define RBA_REG_QSPI_KRST1_RST_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_KRST1_RST_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_KRST0_RST (rwh) */
#define RBA_REG_QSPI_KRST0_RST_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_KRST0_RST_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_KRST0_RSTSTAT (rh) */
#define RBA_REG_QSPI_KRST0_RSTSTAT_POS                                     RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI_KRST0_RSTSTAT_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN0 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN0_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_ACCEN0_EN0_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN1 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN1_POS                                        RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI_ACCEN0_EN1_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN2 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN2_POS                                        RBA_REG_QSPI_UL(2)
#define RBA_REG_QSPI_ACCEN0_EN2_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN3 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN3_POS                                        RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI_ACCEN0_EN3_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN4 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN4_POS                                        RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI_ACCEN0_EN4_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN5 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN5_POS                                        RBA_REG_QSPI_UL(5)
#define RBA_REG_QSPI_ACCEN0_EN5_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN6 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN6_POS                                        RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI_ACCEN0_EN6_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN7 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN7_POS                                        RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI_ACCEN0_EN7_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN8 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN8_POS                                        RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI_ACCEN0_EN8_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN9 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN9_POS                                        RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI_ACCEN0_EN9_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN10 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN10_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_ACCEN0_EN10_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN11 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN11_POS                                       RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI_ACCEN0_EN11_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN12 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN12_POS                                       RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_ACCEN0_EN12_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN13 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN13_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI_ACCEN0_EN13_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN14 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN14_POS                                       RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI_ACCEN0_EN14_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN15 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN15_POS                                       RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI_ACCEN0_EN15_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN16 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN16_POS                                       RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_ACCEN0_EN16_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN17 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN17_POS                                       RBA_REG_QSPI_UL(17)
#define RBA_REG_QSPI_ACCEN0_EN17_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN18 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN18_POS                                       RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI_ACCEN0_EN18_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN19 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN19_POS                                       RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI_ACCEN0_EN19_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN20 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN20_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI_ACCEN0_EN20_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN21 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN21_POS                                       RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI_ACCEN0_EN21_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN22 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN22_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI_ACCEN0_EN22_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN23 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN23_POS                                       RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI_ACCEN0_EN23_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN24 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN24_POS                                       RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI_ACCEN0_EN24_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN25 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN25_POS                                       RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI_ACCEN0_EN25_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN26 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN26_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI_ACCEN0_EN26_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN27 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN27_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI_ACCEN0_EN27_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN28 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN28_POS                                       RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_ACCEN0_EN28_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN29 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN29_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI_ACCEN0_EN29_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN30 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN30_POS                                       RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI_ACCEN0_EN30_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN31 (rw) */
#define RBA_REG_QSPI_ACCEN0_EN31_POS                                       RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI_ACCEN0_EN31_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_CLC_DISR (rw) */
#define RBA_REG_QSPI0_CLC_DISR_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_CLC_DISR_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_CLC_DISS (rh) */
#define RBA_REG_QSPI0_CLC_DISS_POS                                         RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI0_CLC_DISS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_CLC_EDIS (rw) */
#define RBA_REG_QSPI0_CLC_EDIS_POS                                         RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI0_CLC_EDIS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_PISEL_MRIS (rw) */
#define RBA_REG_QSPI0_PISEL_MRIS_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_PISEL_MRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_PISEL_SRIS (rw) */
#define RBA_REG_QSPI0_PISEL_SRIS_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI0_PISEL_SRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_PISEL_SCIS (rw) */
#define RBA_REG_QSPI0_PISEL_SCIS_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI0_PISEL_SCIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_PISEL_SLSIS (rw) */
#define RBA_REG_QSPI0_PISEL_SLSIS_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_PISEL_SLSIS_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_ID_MODREV (r) */
#define RBA_REG_QSPI0_ID_MODREV_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_ID_MODREV_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI0_ID_MODTYPE (r) */
#define RBA_REG_QSPI0_ID_MODTYPE_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI0_ID_MODTYPE_LEN                                       RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI0_ID_MODNUMBER (r) */
#define RBA_REG_QSPI0_ID_MODNUMBER_POS                                     RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_ID_MODNUMBER_LEN                                     RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI0_GLOBALCON_TQ (rw) */
#define RBA_REG_QSPI0_GLOBALCON_TQ_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_GLOBALCON_TQ_LEN                                     RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI0_GLOBALCON_SI (rw) */
#define RBA_REG_QSPI0_GLOBALCON_SI_POS                                     RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI0_GLOBALCON_SI_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_EXPECT (rw) */
#define RBA_REG_QSPI0_GLOBALCON_EXPECT_POS                                 RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_GLOBALCON_EXPECT_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_GLOBALCON_LB (rw) */
#define RBA_REG_QSPI0_GLOBALCON_LB_POS                                     RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI0_GLOBALCON_LB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_DEL0 (rw) */
#define RBA_REG_QSPI0_GLOBALCON_DEL0_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI0_GLOBALCON_DEL0_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_STROBE (rw) */
#define RBA_REG_QSPI0_GLOBALCON_STROBE_POS                                 RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_GLOBALCON_STROBE_LEN                                 RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI0_GLOBALCON_SRF (rw) */
#define RBA_REG_QSPI0_GLOBALCON_SRF_POS                                    RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI0_GLOBALCON_SRF_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_STIP (rw) */
#define RBA_REG_QSPI0_GLOBALCON_STIP_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI0_GLOBALCON_STIP_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_EN (rwh) */
#define RBA_REG_QSPI0_GLOBALCON_EN_POS                                     RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI0_GLOBALCON_EN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_MS (rw) */
#define RBA_REG_QSPI0_GLOBALCON_MS_POS                                     RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI0_GLOBALCON_MS_LEN                                     RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_GLOBALCON_AREN (rw) */
#define RBA_REG_QSPI0_GLOBALCON_AREN_POS                                   RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI0_GLOBALCON_AREN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_RESETS (w) */
#define RBA_REG_QSPI0_GLOBALCON_RESETS_POS                                 RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_GLOBALCON_RESETS_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_GLOBALCON1_ERRORENS (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_ERRORENS_POS                              RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_GLOBALCON1_ERRORENS_LEN                              RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI0_GLOBALCON1_TXEN (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_TXEN_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI0_GLOBALCON1_TXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_RXEN (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_RXEN_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_GLOBALCON1_RXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_PT1EN (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_PT1EN_POS                                 RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI0_GLOBALCON1_PT1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_PT2EN (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_PT2EN_POS                                 RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_GLOBALCON1_PT2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_HC1EN (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_HC1EN_POS                                 RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI0_GLOBALCON1_HC1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_HC2EN (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_HC2EN_POS                                 RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI0_GLOBALCON1_HC2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_USREN (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_USREN_POS                                 RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI0_GLOBALCON1_USREN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_TXFIFOINT (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_TXFIFOINT_POS                             RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_GLOBALCON1_TXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_GLOBALCON1_RXFIFOINT (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_RXFIFOINT_POS                             RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI0_GLOBALCON1_RXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_GLOBALCON1_PT1 (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_PT1_POS                                   RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI0_GLOBALCON1_PT1_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_GLOBALCON1_PT2 (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_PT2_POS                                   RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI0_GLOBALCON1_PT2_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_GLOBALCON1_TXFM (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_TXFM_POS                                  RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI0_GLOBALCON1_TXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_GLOBALCON1_RXFM (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_RXFM_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_GLOBALCON1_RXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_GLOBALCON1_PWMVIOEN (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_PWMVIOEN_POS                              RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI0_GLOBALCON1_PWMVIOEN_LEN                              RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_TVIOEN (rw) */
#define RBA_REG_QSPI0_GLOBALCON1_TVIOEN_POS                                RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI0_GLOBALCON1_TVIOEN_LEN                                RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACON_LAST (rh) */
#define RBA_REG_QSPI0_BACON_LAST_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_BACON_LAST_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACON_IPRE (rh) */
#define RBA_REG_QSPI0_BACON_IPRE_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI0_BACON_IPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACON_IDLE (rh) */
#define RBA_REG_QSPI0_BACON_IDLE_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI0_BACON_IDLE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACON_LPRE (rh) */
#define RBA_REG_QSPI0_BACON_LPRE_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI0_BACON_LPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACON_LEAD (rh) */
#define RBA_REG_QSPI0_BACON_LEAD_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_BACON_LEAD_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACON_TPRE (rh) */
#define RBA_REG_QSPI0_BACON_TPRE_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI0_BACON_TPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACON_TRAIL (rh) */
#define RBA_REG_QSPI0_BACON_TRAIL_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_BACON_TRAIL_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACON_PARTYP (rh) */
#define RBA_REG_QSPI0_BACON_PARTYP_POS                                     RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI0_BACON_PARTYP_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACON_UINT (rh) */
#define RBA_REG_QSPI0_BACON_UINT_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI0_BACON_UINT_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACON_MSB (rh) */
#define RBA_REG_QSPI0_BACON_MSB_POS                                        RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI0_BACON_MSB_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACON_BYTE (rh) */
#define RBA_REG_QSPI0_BACON_BYTE_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI0_BACON_BYTE_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACON_DL (rh) */
#define RBA_REG_QSPI0_BACON_DL_POS                                         RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI0_BACON_DL_LEN                                         RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI0_BACON_CS (rh) */
#define RBA_REG_QSPI0_BACON_CS_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_BACON_CS_LEN                                         RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_BACONPWM_IPRE (rw) */
#define RBA_REG_QSPI0_BACONPWM_IPRE_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI0_BACONPWM_IPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACONPWM_IDLE (rw) */
#define RBA_REG_QSPI0_BACONPWM_IDLE_POS                                    RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI0_BACONPWM_IDLE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACONPWM_LPRE (rw) */
#define RBA_REG_QSPI0_BACONPWM_LPRE_POS                                    RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI0_BACONPWM_LPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACONPWM_LEAD (rw) */
#define RBA_REG_QSPI0_BACONPWM_LEAD_POS                                    RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_BACONPWM_LEAD_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACONPWM_TPRE (rw) */
#define RBA_REG_QSPI0_BACONPWM_TPRE_POS                                    RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI0_BACONPWM_TPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACONPWM_TRAIL (rw) */
#define RBA_REG_QSPI0_BACONPWM_TRAIL_POS                                   RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_BACONPWM_TRAIL_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACONPWM_PARTYP (rw) */
#define RBA_REG_QSPI0_BACONPWM_PARTYP_POS                                  RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI0_BACONPWM_PARTYP_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACONPWM_MSB (rw) */
#define RBA_REG_QSPI0_BACONPWM_MSB_POS                                     RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI0_BACONPWM_MSB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACONPWM_DL (rw) */
#define RBA_REG_QSPI0_BACONPWM_DL_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI0_BACONPWM_DL_LEN                                      RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI0_BACONPWM_CS (rw) */
#define RBA_REG_QSPI0_BACONPWM_CS_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_BACONPWM_CS_LEN                                      RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_ECONx_Q (rw) */
#define RBA_REG_QSPI0_ECONx_Q_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_ECONx_Q_LEN                                          RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI0_ECONx_A (rw) */
#define RBA_REG_QSPI0_ECONx_A_POS                                          RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI0_ECONx_A_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_ECONx_B (rw) */
#define RBA_REG_QSPI0_ECONx_B_POS                                          RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI0_ECONx_B_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_ECONx_C (rw) */
#define RBA_REG_QSPI0_ECONx_C_POS                                          RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_ECONx_C_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_ECONx_CPH (rw) */
#define RBA_REG_QSPI0_ECONx_CPH_POS                                        RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_ECONx_CPH_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ECONx_CPOL (rw) */
#define RBA_REG_QSPI0_ECONx_CPOL_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI0_ECONx_CPOL_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ECONx_PAREN (rw) */
#define RBA_REG_QSPI0_ECONx_PAREN_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI0_ECONx_PAREN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_ERRORFLAGS (rwh) */
#define RBA_REG_QSPI0_STATUS_ERRORFLAGS_POS                                RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_STATUS_ERRORFLAGS_LEN                                RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI0_STATUS_TXF (rwh) */
#define RBA_REG_QSPI0_STATUS_TXF_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI0_STATUS_TXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_RXF (rwh) */
#define RBA_REG_QSPI0_STATUS_RXF_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_STATUS_RXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_PT1F (rwh) */
#define RBA_REG_QSPI0_STATUS_PT1F_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI0_STATUS_PT1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_PT2F (rwh) */
#define RBA_REG_QSPI0_STATUS_PT2F_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_STATUS_PT2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_HC1F (rwh) */
#define RBA_REG_QSPI0_STATUS_HC1F_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI0_STATUS_HC1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_HC2F (rwh) */
#define RBA_REG_QSPI0_STATUS_HC2F_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI0_STATUS_HC2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_USRF (rwh) */
#define RBA_REG_QSPI0_STATUS_USRF_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI0_STATUS_USRF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_TXFIFOLEVEL (rh) */
#define RBA_REG_QSPI0_STATUS_TXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_STATUS_TXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_STATUS_RXFIFOLEVEL (rh) */
#define RBA_REG_QSPI0_STATUS_RXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI0_STATUS_RXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_STATUS_SLAVESEL (rh) */
#define RBA_REG_QSPI0_STATUS_SLAVESEL_POS                                  RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI0_STATUS_SLAVESEL_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_STATUS_RPV (rh) */
#define RBA_REG_QSPI0_STATUS_RPV_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI0_STATUS_RPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_TPV (rh) */
#define RBA_REG_QSPI0_STATUS_TPV_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI0_STATUS_TPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_PHASE (rh) */
#define RBA_REG_QSPI0_STATUS_PHASE_POS                                     RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_STATUS_PHASE_LEN                                     RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_STATUS1_BITCOUNT (r) */
#define RBA_REG_QSPI0_STATUS1_BITCOUNT_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_STATUS1_BITCOUNT_LEN                                 RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI0_STATUS1_PWMVIO (rh) */
#define RBA_REG_QSPI0_STATUS1_PWMVIO_POS                                   RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI0_STATUS1_PWMVIO_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS1_MPWMVIO (w) */
#define RBA_REG_QSPI0_STATUS1_MPWMVIO_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI0_STATUS1_MPWMVIO_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_STATUS1_TVIO (rh) */
#define RBA_REG_QSPI0_STATUS1_TVIO_POS                                     RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI0_STATUS1_TVIO_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS1_MTVIO (w) */
#define RBA_REG_QSPI0_STATUS1_MTVIO_POS                                    RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_STATUS1_MTVIO_LEN                                    RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_SSOC_OEN (rw) */
#define RBA_REG_QSPI0_SSOC_OEN_POS                                         RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_SSOC_OEN_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI0_SSOC_AOL (rw) */
#define RBA_REG_QSPI0_SSOC_AOL_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_SSOC_AOL_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI0_MASK_MASK (rw) */
#define RBA_REG_QSPI0_MASK_MASK_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_MASK_MASK_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI0_INJECT_INJECT (rw) */
#define RBA_REG_QSPI0_INJECT_INJECT_POS                                    RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_INJECT_INJECT_LEN                                    RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI0_FLAGSCLEAR_ERRORCLEARS (w) */
#define RBA_REG_QSPI0_FLAGSCLEAR_ERRORCLEARS_POS                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_FLAGSCLEAR_ERRORCLEARS_LEN                           RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI0_FLAGSCLEAR_TXC (w) */
#define RBA_REG_QSPI0_FLAGSCLEAR_TXC_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI0_FLAGSCLEAR_TXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_FLAGSCLEAR_RXC (w) */
#define RBA_REG_QSPI0_FLAGSCLEAR_RXC_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_FLAGSCLEAR_RXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_FLAGSCLEAR_PT1C (w) */
#define RBA_REG_QSPI0_FLAGSCLEAR_PT1C_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI0_FLAGSCLEAR_PT1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_FLAGSCLEAR_PT2C (w) */
#define RBA_REG_QSPI0_FLAGSCLEAR_PT2C_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_FLAGSCLEAR_PT2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_FLAGSCLEAR_HC1C (w) */
#define RBA_REG_QSPI0_FLAGSCLEAR_HC1C_POS                                  RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI0_FLAGSCLEAR_HC1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_FLAGSCLEAR_HC2C (w) */
#define RBA_REG_QSPI0_FLAGSCLEAR_HC2C_POS                                  RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI0_FLAGSCLEAR_HC2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_FLAGSCLEAR_USRC (w) */
#define RBA_REG_QSPI0_FLAGSCLEAR_USRC_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI0_FLAGSCLEAR_USRC_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_MIXENTRY_E (w) */
#define RBA_REG_QSPI0_MIXENTRY_E_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_MIXENTRY_E_LEN                                       RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI0_BACONENTRY_E (w) */
#define RBA_REG_QSPI0_BACONENTRY_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_BACONENTRY_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI0_DATAENTRYx_E (w) */
#define RBA_REG_QSPI0_DATAENTRYx_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_DATAENTRYx_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI0_RXEXIT_E (r) */
#define RBA_REG_QSPI0_RXEXIT_E_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_RXEXIT_E_LEN                                         RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI0_OCS_SUS (rw) */
#define RBA_REG_QSPI0_OCS_SUS_POS                                          RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI0_OCS_SUS_LEN                                          RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_OCS_SUS_P (w) */
#define RBA_REG_QSPI0_OCS_SUS_P_POS                                        RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_OCS_SUS_P_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_OCS_SUSSTA (rh) */
#define RBA_REG_QSPI0_OCS_SUSSTA_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI0_OCS_SUSSTA_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_KRSTCLR_CLR (w) */
#define RBA_REG_QSPI0_KRSTCLR_CLR_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_KRSTCLR_CLR_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_KRST1_RST (rwh) */
#define RBA_REG_QSPI0_KRST1_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_KRST1_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_KRST0_RST (rwh) */
#define RBA_REG_QSPI0_KRST0_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_KRST0_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_KRST0_RSTSTAT (rh) */
#define RBA_REG_QSPI0_KRST0_RSTSTAT_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI0_KRST0_RSTSTAT_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN0 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN0_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_ACCEN0_EN0_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN1 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN1_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI0_ACCEN0_EN1_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN2 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN2_POS                                       RBA_REG_QSPI_UL(2)
#define RBA_REG_QSPI0_ACCEN0_EN2_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN3 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN3_POS                                       RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI0_ACCEN0_EN3_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN4 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN4_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI0_ACCEN0_EN4_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN5 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN5_POS                                       RBA_REG_QSPI_UL(5)
#define RBA_REG_QSPI0_ACCEN0_EN5_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN6 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN6_POS                                       RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI0_ACCEN0_EN6_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN7 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN7_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI0_ACCEN0_EN7_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN8 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN8_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI0_ACCEN0_EN8_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN9 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN9_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI0_ACCEN0_EN9_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN10 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN10_POS                                      RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_ACCEN0_EN10_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN11 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN11_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI0_ACCEN0_EN11_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN12 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN12_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_ACCEN0_EN12_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN13 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN13_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI0_ACCEN0_EN13_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN14 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN14_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI0_ACCEN0_EN14_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN15 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN15_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI0_ACCEN0_EN15_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN16 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN16_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_ACCEN0_EN16_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN17 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN17_POS                                      RBA_REG_QSPI_UL(17)
#define RBA_REG_QSPI0_ACCEN0_EN17_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN18 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN18_POS                                      RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI0_ACCEN0_EN18_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN19 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN19_POS                                      RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI0_ACCEN0_EN19_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN20 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN20_POS                                      RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI0_ACCEN0_EN20_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN21 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN21_POS                                      RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI0_ACCEN0_EN21_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN22 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN22_POS                                      RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI0_ACCEN0_EN22_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN23 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN23_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI0_ACCEN0_EN23_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN24 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN24_POS                                      RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI0_ACCEN0_EN24_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN25 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN25_POS                                      RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI0_ACCEN0_EN25_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN26 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN26_POS                                      RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI0_ACCEN0_EN26_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN27 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN27_POS                                      RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI0_ACCEN0_EN27_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN28 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN28_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_ACCEN0_EN28_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN29 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN29_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI0_ACCEN0_EN29_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN30 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN30_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI0_ACCEN0_EN30_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN31 (rw) */
#define RBA_REG_QSPI0_ACCEN0_EN31_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI0_ACCEN0_EN31_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_CLC_DISR (rw) */
#define RBA_REG_QSPI1_CLC_DISR_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_CLC_DISR_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_CLC_DISS (rh) */
#define RBA_REG_QSPI1_CLC_DISS_POS                                         RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI1_CLC_DISS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_CLC_EDIS (rw) */
#define RBA_REG_QSPI1_CLC_EDIS_POS                                         RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI1_CLC_EDIS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_PISEL_MRIS (rw) */
#define RBA_REG_QSPI1_PISEL_MRIS_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_PISEL_MRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_PISEL_SRIS (rw) */
#define RBA_REG_QSPI1_PISEL_SRIS_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI1_PISEL_SRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_PISEL_SCIS (rw) */
#define RBA_REG_QSPI1_PISEL_SCIS_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI1_PISEL_SCIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_PISEL_SLSIS (rw) */
#define RBA_REG_QSPI1_PISEL_SLSIS_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_PISEL_SLSIS_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_ID_MODREV (r) */
#define RBA_REG_QSPI1_ID_MODREV_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_ID_MODREV_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI1_ID_MODTYPE (r) */
#define RBA_REG_QSPI1_ID_MODTYPE_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI1_ID_MODTYPE_LEN                                       RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI1_ID_MODNUMBER (r) */
#define RBA_REG_QSPI1_ID_MODNUMBER_POS                                     RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_ID_MODNUMBER_LEN                                     RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI1_GLOBALCON_TQ (rw) */
#define RBA_REG_QSPI1_GLOBALCON_TQ_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_GLOBALCON_TQ_LEN                                     RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI1_GLOBALCON_SI (rw) */
#define RBA_REG_QSPI1_GLOBALCON_SI_POS                                     RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI1_GLOBALCON_SI_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_EXPECT (rw) */
#define RBA_REG_QSPI1_GLOBALCON_EXPECT_POS                                 RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_GLOBALCON_EXPECT_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_GLOBALCON_LB (rw) */
#define RBA_REG_QSPI1_GLOBALCON_LB_POS                                     RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI1_GLOBALCON_LB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_DEL0 (rw) */
#define RBA_REG_QSPI1_GLOBALCON_DEL0_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI1_GLOBALCON_DEL0_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_STROBE (rw) */
#define RBA_REG_QSPI1_GLOBALCON_STROBE_POS                                 RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_GLOBALCON_STROBE_LEN                                 RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI1_GLOBALCON_SRF (rw) */
#define RBA_REG_QSPI1_GLOBALCON_SRF_POS                                    RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI1_GLOBALCON_SRF_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_STIP (rw) */
#define RBA_REG_QSPI1_GLOBALCON_STIP_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI1_GLOBALCON_STIP_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_EN (rwh) */
#define RBA_REG_QSPI1_GLOBALCON_EN_POS                                     RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI1_GLOBALCON_EN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_MS (rw) */
#define RBA_REG_QSPI1_GLOBALCON_MS_POS                                     RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI1_GLOBALCON_MS_LEN                                     RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_GLOBALCON_AREN (rw) */
#define RBA_REG_QSPI1_GLOBALCON_AREN_POS                                   RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI1_GLOBALCON_AREN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_RESETS (w) */
#define RBA_REG_QSPI1_GLOBALCON_RESETS_POS                                 RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_GLOBALCON_RESETS_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_GLOBALCON1_ERRORENS (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_ERRORENS_POS                              RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_GLOBALCON1_ERRORENS_LEN                              RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI1_GLOBALCON1_TXEN (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_TXEN_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI1_GLOBALCON1_TXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_RXEN (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_RXEN_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_GLOBALCON1_RXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_PT1EN (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_PT1EN_POS                                 RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI1_GLOBALCON1_PT1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_PT2EN (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_PT2EN_POS                                 RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_GLOBALCON1_PT2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_HC1EN (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_HC1EN_POS                                 RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI1_GLOBALCON1_HC1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_HC2EN (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_HC2EN_POS                                 RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI1_GLOBALCON1_HC2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_USREN (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_USREN_POS                                 RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI1_GLOBALCON1_USREN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_TXFIFOINT (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_TXFIFOINT_POS                             RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_GLOBALCON1_TXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_GLOBALCON1_RXFIFOINT (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_RXFIFOINT_POS                             RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI1_GLOBALCON1_RXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_GLOBALCON1_PT1 (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_PT1_POS                                   RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI1_GLOBALCON1_PT1_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_GLOBALCON1_PT2 (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_PT2_POS                                   RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI1_GLOBALCON1_PT2_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_GLOBALCON1_TXFM (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_TXFM_POS                                  RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI1_GLOBALCON1_TXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_GLOBALCON1_RXFM (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_RXFM_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_GLOBALCON1_RXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_GLOBALCON1_PWMVIOEN (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_PWMVIOEN_POS                              RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI1_GLOBALCON1_PWMVIOEN_LEN                              RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_TVIOEN (rw) */
#define RBA_REG_QSPI1_GLOBALCON1_TVIOEN_POS                                RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI1_GLOBALCON1_TVIOEN_LEN                                RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACON_LAST (rh) */
#define RBA_REG_QSPI1_BACON_LAST_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_BACON_LAST_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACON_IPRE (rh) */
#define RBA_REG_QSPI1_BACON_IPRE_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI1_BACON_IPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACON_IDLE (rh) */
#define RBA_REG_QSPI1_BACON_IDLE_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI1_BACON_IDLE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACON_LPRE (rh) */
#define RBA_REG_QSPI1_BACON_LPRE_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI1_BACON_LPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACON_LEAD (rh) */
#define RBA_REG_QSPI1_BACON_LEAD_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_BACON_LEAD_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACON_TPRE (rh) */
#define RBA_REG_QSPI1_BACON_TPRE_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI1_BACON_TPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACON_TRAIL (rh) */
#define RBA_REG_QSPI1_BACON_TRAIL_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_BACON_TRAIL_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACON_PARTYP (rh) */
#define RBA_REG_QSPI1_BACON_PARTYP_POS                                     RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI1_BACON_PARTYP_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACON_UINT (rh) */
#define RBA_REG_QSPI1_BACON_UINT_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI1_BACON_UINT_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACON_MSB (rh) */
#define RBA_REG_QSPI1_BACON_MSB_POS                                        RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI1_BACON_MSB_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACON_BYTE (rh) */
#define RBA_REG_QSPI1_BACON_BYTE_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI1_BACON_BYTE_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACON_DL (rh) */
#define RBA_REG_QSPI1_BACON_DL_POS                                         RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI1_BACON_DL_LEN                                         RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI1_BACON_CS (rh) */
#define RBA_REG_QSPI1_BACON_CS_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_BACON_CS_LEN                                         RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_BACONPWM_IPRE (rw) */
#define RBA_REG_QSPI1_BACONPWM_IPRE_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI1_BACONPWM_IPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACONPWM_IDLE (rw) */
#define RBA_REG_QSPI1_BACONPWM_IDLE_POS                                    RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI1_BACONPWM_IDLE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACONPWM_LPRE (rw) */
#define RBA_REG_QSPI1_BACONPWM_LPRE_POS                                    RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI1_BACONPWM_LPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACONPWM_LEAD (rw) */
#define RBA_REG_QSPI1_BACONPWM_LEAD_POS                                    RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_BACONPWM_LEAD_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACONPWM_TPRE (rw) */
#define RBA_REG_QSPI1_BACONPWM_TPRE_POS                                    RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI1_BACONPWM_TPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACONPWM_TRAIL (rw) */
#define RBA_REG_QSPI1_BACONPWM_TRAIL_POS                                   RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_BACONPWM_TRAIL_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACONPWM_PARTYP (rw) */
#define RBA_REG_QSPI1_BACONPWM_PARTYP_POS                                  RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI1_BACONPWM_PARTYP_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACONPWM_MSB (rw) */
#define RBA_REG_QSPI1_BACONPWM_MSB_POS                                     RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI1_BACONPWM_MSB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACONPWM_DL (rw) */
#define RBA_REG_QSPI1_BACONPWM_DL_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI1_BACONPWM_DL_LEN                                      RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI1_BACONPWM_CS (rw) */
#define RBA_REG_QSPI1_BACONPWM_CS_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_BACONPWM_CS_LEN                                      RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_ECONx_Q (rw) */
#define RBA_REG_QSPI1_ECONx_Q_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_ECONx_Q_LEN                                          RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI1_ECONx_A (rw) */
#define RBA_REG_QSPI1_ECONx_A_POS                                          RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI1_ECONx_A_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_ECONx_B (rw) */
#define RBA_REG_QSPI1_ECONx_B_POS                                          RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI1_ECONx_B_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_ECONx_C (rw) */
#define RBA_REG_QSPI1_ECONx_C_POS                                          RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_ECONx_C_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_ECONx_CPH (rw) */
#define RBA_REG_QSPI1_ECONx_CPH_POS                                        RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_ECONx_CPH_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ECONx_CPOL (rw) */
#define RBA_REG_QSPI1_ECONx_CPOL_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI1_ECONx_CPOL_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ECONx_PAREN (rw) */
#define RBA_REG_QSPI1_ECONx_PAREN_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI1_ECONx_PAREN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_ERRORFLAGS (rwh) */
#define RBA_REG_QSPI1_STATUS_ERRORFLAGS_POS                                RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_STATUS_ERRORFLAGS_LEN                                RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI1_STATUS_TXF (rwh) */
#define RBA_REG_QSPI1_STATUS_TXF_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI1_STATUS_TXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_RXF (rwh) */
#define RBA_REG_QSPI1_STATUS_RXF_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_STATUS_RXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_PT1F (rwh) */
#define RBA_REG_QSPI1_STATUS_PT1F_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI1_STATUS_PT1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_PT2F (rwh) */
#define RBA_REG_QSPI1_STATUS_PT2F_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_STATUS_PT2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_HC1F (rwh) */
#define RBA_REG_QSPI1_STATUS_HC1F_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI1_STATUS_HC1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_HC2F (rwh) */
#define RBA_REG_QSPI1_STATUS_HC2F_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI1_STATUS_HC2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_USRF (rwh) */
#define RBA_REG_QSPI1_STATUS_USRF_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI1_STATUS_USRF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_TXFIFOLEVEL (rh) */
#define RBA_REG_QSPI1_STATUS_TXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_STATUS_TXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_STATUS_RXFIFOLEVEL (rh) */
#define RBA_REG_QSPI1_STATUS_RXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI1_STATUS_RXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_STATUS_SLAVESEL (rh) */
#define RBA_REG_QSPI1_STATUS_SLAVESEL_POS                                  RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI1_STATUS_SLAVESEL_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_STATUS_RPV (rh) */
#define RBA_REG_QSPI1_STATUS_RPV_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI1_STATUS_RPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_TPV (rh) */
#define RBA_REG_QSPI1_STATUS_TPV_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI1_STATUS_TPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_PHASE (rh) */
#define RBA_REG_QSPI1_STATUS_PHASE_POS                                     RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_STATUS_PHASE_LEN                                     RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_STATUS1_BITCOUNT (r) */
#define RBA_REG_QSPI1_STATUS1_BITCOUNT_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_STATUS1_BITCOUNT_LEN                                 RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI1_STATUS1_PWMVIO (rh) */
#define RBA_REG_QSPI1_STATUS1_PWMVIO_POS                                   RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI1_STATUS1_PWMVIO_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS1_MPWMVIO (w) */
#define RBA_REG_QSPI1_STATUS1_MPWMVIO_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI1_STATUS1_MPWMVIO_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_STATUS1_TVIO (rh) */
#define RBA_REG_QSPI1_STATUS1_TVIO_POS                                     RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI1_STATUS1_TVIO_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS1_MTVIO (w) */
#define RBA_REG_QSPI1_STATUS1_MTVIO_POS                                    RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_STATUS1_MTVIO_LEN                                    RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_SSOC_OEN (rw) */
#define RBA_REG_QSPI1_SSOC_OEN_POS                                         RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_SSOC_OEN_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI1_SSOC_AOL (rw) */
#define RBA_REG_QSPI1_SSOC_AOL_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_SSOC_AOL_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI1_MASK_MASK (rw) */
#define RBA_REG_QSPI1_MASK_MASK_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_MASK_MASK_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI1_INJECT_INJECT (rw) */
#define RBA_REG_QSPI1_INJECT_INJECT_POS                                    RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_INJECT_INJECT_LEN                                    RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI1_FLAGSCLEAR_ERRORCLEARS (w) */
#define RBA_REG_QSPI1_FLAGSCLEAR_ERRORCLEARS_POS                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_FLAGSCLEAR_ERRORCLEARS_LEN                           RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI1_FLAGSCLEAR_TXC (w) */
#define RBA_REG_QSPI1_FLAGSCLEAR_TXC_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI1_FLAGSCLEAR_TXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_FLAGSCLEAR_RXC (w) */
#define RBA_REG_QSPI1_FLAGSCLEAR_RXC_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_FLAGSCLEAR_RXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_FLAGSCLEAR_PT1C (w) */
#define RBA_REG_QSPI1_FLAGSCLEAR_PT1C_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI1_FLAGSCLEAR_PT1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_FLAGSCLEAR_PT2C (w) */
#define RBA_REG_QSPI1_FLAGSCLEAR_PT2C_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_FLAGSCLEAR_PT2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_FLAGSCLEAR_HC1C (w) */
#define RBA_REG_QSPI1_FLAGSCLEAR_HC1C_POS                                  RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI1_FLAGSCLEAR_HC1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_FLAGSCLEAR_HC2C (w) */
#define RBA_REG_QSPI1_FLAGSCLEAR_HC2C_POS                                  RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI1_FLAGSCLEAR_HC2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_FLAGSCLEAR_USRC (w) */
#define RBA_REG_QSPI1_FLAGSCLEAR_USRC_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI1_FLAGSCLEAR_USRC_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_MIXENTRY_E (w) */
#define RBA_REG_QSPI1_MIXENTRY_E_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_MIXENTRY_E_LEN                                       RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI1_BACONENTRY_E (w) */
#define RBA_REG_QSPI1_BACONENTRY_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_BACONENTRY_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI1_DATAENTRYx_E (w) */
#define RBA_REG_QSPI1_DATAENTRYx_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_DATAENTRYx_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI1_RXEXIT_E (r) */
#define RBA_REG_QSPI1_RXEXIT_E_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_RXEXIT_E_LEN                                         RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI1_OCS_SUS (rw) */
#define RBA_REG_QSPI1_OCS_SUS_POS                                          RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI1_OCS_SUS_LEN                                          RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_OCS_SUS_P (w) */
#define RBA_REG_QSPI1_OCS_SUS_P_POS                                        RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_OCS_SUS_P_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_OCS_SUSSTA (rh) */
#define RBA_REG_QSPI1_OCS_SUSSTA_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI1_OCS_SUSSTA_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_KRSTCLR_CLR (w) */
#define RBA_REG_QSPI1_KRSTCLR_CLR_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_KRSTCLR_CLR_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_KRST1_RST (rwh) */
#define RBA_REG_QSPI1_KRST1_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_KRST1_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_KRST0_RST (rwh) */
#define RBA_REG_QSPI1_KRST0_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_KRST0_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_KRST0_RSTSTAT (rh) */
#define RBA_REG_QSPI1_KRST0_RSTSTAT_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI1_KRST0_RSTSTAT_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN0 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN0_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_ACCEN0_EN0_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN1 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN1_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI1_ACCEN0_EN1_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN2 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN2_POS                                       RBA_REG_QSPI_UL(2)
#define RBA_REG_QSPI1_ACCEN0_EN2_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN3 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN3_POS                                       RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI1_ACCEN0_EN3_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN4 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN4_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI1_ACCEN0_EN4_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN5 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN5_POS                                       RBA_REG_QSPI_UL(5)
#define RBA_REG_QSPI1_ACCEN0_EN5_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN6 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN6_POS                                       RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI1_ACCEN0_EN6_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN7 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN7_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI1_ACCEN0_EN7_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN8 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN8_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI1_ACCEN0_EN8_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN9 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN9_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI1_ACCEN0_EN9_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN10 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN10_POS                                      RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_ACCEN0_EN10_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN11 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN11_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI1_ACCEN0_EN11_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN12 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN12_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_ACCEN0_EN12_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN13 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN13_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI1_ACCEN0_EN13_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN14 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN14_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI1_ACCEN0_EN14_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN15 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN15_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI1_ACCEN0_EN15_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN16 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN16_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_ACCEN0_EN16_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN17 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN17_POS                                      RBA_REG_QSPI_UL(17)
#define RBA_REG_QSPI1_ACCEN0_EN17_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN18 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN18_POS                                      RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI1_ACCEN0_EN18_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN19 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN19_POS                                      RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI1_ACCEN0_EN19_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN20 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN20_POS                                      RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI1_ACCEN0_EN20_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN21 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN21_POS                                      RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI1_ACCEN0_EN21_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN22 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN22_POS                                      RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI1_ACCEN0_EN22_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN23 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN23_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI1_ACCEN0_EN23_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN24 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN24_POS                                      RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI1_ACCEN0_EN24_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN25 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN25_POS                                      RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI1_ACCEN0_EN25_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN26 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN26_POS                                      RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI1_ACCEN0_EN26_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN27 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN27_POS                                      RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI1_ACCEN0_EN27_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN28 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN28_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_ACCEN0_EN28_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN29 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN29_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI1_ACCEN0_EN29_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN30 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN30_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI1_ACCEN0_EN30_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN31 (rw) */
#define RBA_REG_QSPI1_ACCEN0_EN31_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI1_ACCEN0_EN31_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_CLC_DISR (rw) */
#define RBA_REG_QSPI2_CLC_DISR_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_CLC_DISR_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_CLC_DISS (rh) */
#define RBA_REG_QSPI2_CLC_DISS_POS                                         RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI2_CLC_DISS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_CLC_EDIS (rw) */
#define RBA_REG_QSPI2_CLC_EDIS_POS                                         RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI2_CLC_EDIS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_PISEL_MRIS (rw) */
#define RBA_REG_QSPI2_PISEL_MRIS_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_PISEL_MRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_PISEL_SRIS (rw) */
#define RBA_REG_QSPI2_PISEL_SRIS_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI2_PISEL_SRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_PISEL_SCIS (rw) */
#define RBA_REG_QSPI2_PISEL_SCIS_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI2_PISEL_SCIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_PISEL_SLSIS (rw) */
#define RBA_REG_QSPI2_PISEL_SLSIS_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_PISEL_SLSIS_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_ID_MODREV (r) */
#define RBA_REG_QSPI2_ID_MODREV_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_ID_MODREV_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI2_ID_MODTYPE (r) */
#define RBA_REG_QSPI2_ID_MODTYPE_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI2_ID_MODTYPE_LEN                                       RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI2_ID_MODNUMBER (r) */
#define RBA_REG_QSPI2_ID_MODNUMBER_POS                                     RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_ID_MODNUMBER_LEN                                     RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI2_GLOBALCON_TQ (rw) */
#define RBA_REG_QSPI2_GLOBALCON_TQ_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_GLOBALCON_TQ_LEN                                     RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI2_GLOBALCON_SI (rw) */
#define RBA_REG_QSPI2_GLOBALCON_SI_POS                                     RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI2_GLOBALCON_SI_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_EXPECT (rw) */
#define RBA_REG_QSPI2_GLOBALCON_EXPECT_POS                                 RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_GLOBALCON_EXPECT_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_GLOBALCON_LB (rw) */
#define RBA_REG_QSPI2_GLOBALCON_LB_POS                                     RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI2_GLOBALCON_LB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_DEL0 (rw) */
#define RBA_REG_QSPI2_GLOBALCON_DEL0_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI2_GLOBALCON_DEL0_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_STROBE (rw) */
#define RBA_REG_QSPI2_GLOBALCON_STROBE_POS                                 RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_GLOBALCON_STROBE_LEN                                 RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI2_GLOBALCON_SRF (rw) */
#define RBA_REG_QSPI2_GLOBALCON_SRF_POS                                    RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI2_GLOBALCON_SRF_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_STIP (rw) */
#define RBA_REG_QSPI2_GLOBALCON_STIP_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI2_GLOBALCON_STIP_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_EN (rwh) */
#define RBA_REG_QSPI2_GLOBALCON_EN_POS                                     RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI2_GLOBALCON_EN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_MS (rw) */
#define RBA_REG_QSPI2_GLOBALCON_MS_POS                                     RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI2_GLOBALCON_MS_LEN                                     RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_GLOBALCON_AREN (rw) */
#define RBA_REG_QSPI2_GLOBALCON_AREN_POS                                   RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI2_GLOBALCON_AREN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_RESETS (w) */
#define RBA_REG_QSPI2_GLOBALCON_RESETS_POS                                 RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_GLOBALCON_RESETS_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_GLOBALCON1_ERRORENS (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_ERRORENS_POS                              RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_GLOBALCON1_ERRORENS_LEN                              RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI2_GLOBALCON1_TXEN (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_TXEN_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI2_GLOBALCON1_TXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_RXEN (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_RXEN_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_GLOBALCON1_RXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_PT1EN (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_PT1EN_POS                                 RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI2_GLOBALCON1_PT1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_PT2EN (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_PT2EN_POS                                 RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_GLOBALCON1_PT2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_HC1EN (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_HC1EN_POS                                 RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI2_GLOBALCON1_HC1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_HC2EN (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_HC2EN_POS                                 RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI2_GLOBALCON1_HC2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_USREN (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_USREN_POS                                 RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI2_GLOBALCON1_USREN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_TXFIFOINT (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_TXFIFOINT_POS                             RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_GLOBALCON1_TXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_GLOBALCON1_RXFIFOINT (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_RXFIFOINT_POS                             RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI2_GLOBALCON1_RXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_GLOBALCON1_PT1 (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_PT1_POS                                   RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI2_GLOBALCON1_PT1_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_GLOBALCON1_PT2 (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_PT2_POS                                   RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI2_GLOBALCON1_PT2_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_GLOBALCON1_TXFM (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_TXFM_POS                                  RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI2_GLOBALCON1_TXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_GLOBALCON1_RXFM (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_RXFM_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_GLOBALCON1_RXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_GLOBALCON1_PWMVIOEN (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_PWMVIOEN_POS                              RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI2_GLOBALCON1_PWMVIOEN_LEN                              RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_TVIOEN (rw) */
#define RBA_REG_QSPI2_GLOBALCON1_TVIOEN_POS                                RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI2_GLOBALCON1_TVIOEN_LEN                                RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACON_LAST (rh) */
#define RBA_REG_QSPI2_BACON_LAST_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_BACON_LAST_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACON_IPRE (rh) */
#define RBA_REG_QSPI2_BACON_IPRE_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI2_BACON_IPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACON_IDLE (rh) */
#define RBA_REG_QSPI2_BACON_IDLE_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI2_BACON_IDLE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACON_LPRE (rh) */
#define RBA_REG_QSPI2_BACON_LPRE_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI2_BACON_LPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACON_LEAD (rh) */
#define RBA_REG_QSPI2_BACON_LEAD_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_BACON_LEAD_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACON_TPRE (rh) */
#define RBA_REG_QSPI2_BACON_TPRE_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI2_BACON_TPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACON_TRAIL (rh) */
#define RBA_REG_QSPI2_BACON_TRAIL_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_BACON_TRAIL_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACON_PARTYP (rh) */
#define RBA_REG_QSPI2_BACON_PARTYP_POS                                     RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI2_BACON_PARTYP_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACON_UINT (rh) */
#define RBA_REG_QSPI2_BACON_UINT_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI2_BACON_UINT_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACON_MSB (rh) */
#define RBA_REG_QSPI2_BACON_MSB_POS                                        RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI2_BACON_MSB_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACON_BYTE (rh) */
#define RBA_REG_QSPI2_BACON_BYTE_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI2_BACON_BYTE_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACON_DL (rh) */
#define RBA_REG_QSPI2_BACON_DL_POS                                         RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI2_BACON_DL_LEN                                         RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI2_BACON_CS (rh) */
#define RBA_REG_QSPI2_BACON_CS_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_BACON_CS_LEN                                         RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_BACONPWM_IPRE (rw) */
#define RBA_REG_QSPI2_BACONPWM_IPRE_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI2_BACONPWM_IPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACONPWM_IDLE (rw) */
#define RBA_REG_QSPI2_BACONPWM_IDLE_POS                                    RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI2_BACONPWM_IDLE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACONPWM_LPRE (rw) */
#define RBA_REG_QSPI2_BACONPWM_LPRE_POS                                    RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI2_BACONPWM_LPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACONPWM_LEAD (rw) */
#define RBA_REG_QSPI2_BACONPWM_LEAD_POS                                    RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_BACONPWM_LEAD_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACONPWM_TPRE (rw) */
#define RBA_REG_QSPI2_BACONPWM_TPRE_POS                                    RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI2_BACONPWM_TPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACONPWM_TRAIL (rw) */
#define RBA_REG_QSPI2_BACONPWM_TRAIL_POS                                   RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_BACONPWM_TRAIL_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACONPWM_PARTYP (rw) */
#define RBA_REG_QSPI2_BACONPWM_PARTYP_POS                                  RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI2_BACONPWM_PARTYP_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACONPWM_MSB (rw) */
#define RBA_REG_QSPI2_BACONPWM_MSB_POS                                     RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI2_BACONPWM_MSB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACONPWM_DL (rw) */
#define RBA_REG_QSPI2_BACONPWM_DL_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI2_BACONPWM_DL_LEN                                      RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI2_BACONPWM_CS (rw) */
#define RBA_REG_QSPI2_BACONPWM_CS_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_BACONPWM_CS_LEN                                      RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_ECONx_Q (rw) */
#define RBA_REG_QSPI2_ECONx_Q_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_ECONx_Q_LEN                                          RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI2_ECONx_A (rw) */
#define RBA_REG_QSPI2_ECONx_A_POS                                          RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI2_ECONx_A_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_ECONx_B (rw) */
#define RBA_REG_QSPI2_ECONx_B_POS                                          RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI2_ECONx_B_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_ECONx_C (rw) */
#define RBA_REG_QSPI2_ECONx_C_POS                                          RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_ECONx_C_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_ECONx_CPH (rw) */
#define RBA_REG_QSPI2_ECONx_CPH_POS                                        RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_ECONx_CPH_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ECONx_CPOL (rw) */
#define RBA_REG_QSPI2_ECONx_CPOL_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI2_ECONx_CPOL_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ECONx_PAREN (rw) */
#define RBA_REG_QSPI2_ECONx_PAREN_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI2_ECONx_PAREN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_ERRORFLAGS (rwh) */
#define RBA_REG_QSPI2_STATUS_ERRORFLAGS_POS                                RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_STATUS_ERRORFLAGS_LEN                                RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI2_STATUS_TXF (rwh) */
#define RBA_REG_QSPI2_STATUS_TXF_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI2_STATUS_TXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_RXF (rwh) */
#define RBA_REG_QSPI2_STATUS_RXF_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_STATUS_RXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_PT1F (rwh) */
#define RBA_REG_QSPI2_STATUS_PT1F_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI2_STATUS_PT1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_PT2F (rwh) */
#define RBA_REG_QSPI2_STATUS_PT2F_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_STATUS_PT2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_HC1F (rwh) */
#define RBA_REG_QSPI2_STATUS_HC1F_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI2_STATUS_HC1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_HC2F (rwh) */
#define RBA_REG_QSPI2_STATUS_HC2F_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI2_STATUS_HC2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_USRF (rwh) */
#define RBA_REG_QSPI2_STATUS_USRF_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI2_STATUS_USRF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_TXFIFOLEVEL (rh) */
#define RBA_REG_QSPI2_STATUS_TXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_STATUS_TXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_STATUS_RXFIFOLEVEL (rh) */
#define RBA_REG_QSPI2_STATUS_RXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI2_STATUS_RXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_STATUS_SLAVESEL (rh) */
#define RBA_REG_QSPI2_STATUS_SLAVESEL_POS                                  RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI2_STATUS_SLAVESEL_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_STATUS_RPV (rh) */
#define RBA_REG_QSPI2_STATUS_RPV_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI2_STATUS_RPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_TPV (rh) */
#define RBA_REG_QSPI2_STATUS_TPV_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI2_STATUS_TPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_PHASE (rh) */
#define RBA_REG_QSPI2_STATUS_PHASE_POS                                     RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_STATUS_PHASE_LEN                                     RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_STATUS1_BITCOUNT (r) */
#define RBA_REG_QSPI2_STATUS1_BITCOUNT_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_STATUS1_BITCOUNT_LEN                                 RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI2_STATUS1_PWMVIO (rh) */
#define RBA_REG_QSPI2_STATUS1_PWMVIO_POS                                   RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI2_STATUS1_PWMVIO_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS1_MPWMVIO (w) */
#define RBA_REG_QSPI2_STATUS1_MPWMVIO_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI2_STATUS1_MPWMVIO_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_STATUS1_TVIO (rh) */
#define RBA_REG_QSPI2_STATUS1_TVIO_POS                                     RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI2_STATUS1_TVIO_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS1_MTVIO (w) */
#define RBA_REG_QSPI2_STATUS1_MTVIO_POS                                    RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_STATUS1_MTVIO_LEN                                    RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_SSOC_OEN (rw) */
#define RBA_REG_QSPI2_SSOC_OEN_POS                                         RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_SSOC_OEN_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI2_SSOC_AOL (rw) */
#define RBA_REG_QSPI2_SSOC_AOL_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_SSOC_AOL_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI2_MASK_MASK (rw) */
#define RBA_REG_QSPI2_MASK_MASK_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_MASK_MASK_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI2_INJECT_INJECT (rw) */
#define RBA_REG_QSPI2_INJECT_INJECT_POS                                    RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_INJECT_INJECT_LEN                                    RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI2_FLAGSCLEAR_ERRORCLEARS (w) */
#define RBA_REG_QSPI2_FLAGSCLEAR_ERRORCLEARS_POS                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_FLAGSCLEAR_ERRORCLEARS_LEN                           RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI2_FLAGSCLEAR_TXC (w) */
#define RBA_REG_QSPI2_FLAGSCLEAR_TXC_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI2_FLAGSCLEAR_TXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_FLAGSCLEAR_RXC (w) */
#define RBA_REG_QSPI2_FLAGSCLEAR_RXC_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_FLAGSCLEAR_RXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_FLAGSCLEAR_PT1C (w) */
#define RBA_REG_QSPI2_FLAGSCLEAR_PT1C_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI2_FLAGSCLEAR_PT1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_FLAGSCLEAR_PT2C (w) */
#define RBA_REG_QSPI2_FLAGSCLEAR_PT2C_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_FLAGSCLEAR_PT2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_FLAGSCLEAR_HC1C (w) */
#define RBA_REG_QSPI2_FLAGSCLEAR_HC1C_POS                                  RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI2_FLAGSCLEAR_HC1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_FLAGSCLEAR_HC2C (w) */
#define RBA_REG_QSPI2_FLAGSCLEAR_HC2C_POS                                  RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI2_FLAGSCLEAR_HC2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_FLAGSCLEAR_USRC (w) */
#define RBA_REG_QSPI2_FLAGSCLEAR_USRC_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI2_FLAGSCLEAR_USRC_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_MIXENTRY_E (w) */
#define RBA_REG_QSPI2_MIXENTRY_E_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_MIXENTRY_E_LEN                                       RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI2_BACONENTRY_E (w) */
#define RBA_REG_QSPI2_BACONENTRY_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_BACONENTRY_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI2_DATAENTRYx_E (w) */
#define RBA_REG_QSPI2_DATAENTRYx_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_DATAENTRYx_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI2_RXEXIT_E (r) */
#define RBA_REG_QSPI2_RXEXIT_E_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_RXEXIT_E_LEN                                         RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI2_OCS_SUS (rw) */
#define RBA_REG_QSPI2_OCS_SUS_POS                                          RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI2_OCS_SUS_LEN                                          RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_OCS_SUS_P (w) */
#define RBA_REG_QSPI2_OCS_SUS_P_POS                                        RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_OCS_SUS_P_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_OCS_SUSSTA (rh) */
#define RBA_REG_QSPI2_OCS_SUSSTA_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI2_OCS_SUSSTA_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_KRSTCLR_CLR (w) */
#define RBA_REG_QSPI2_KRSTCLR_CLR_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_KRSTCLR_CLR_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_KRST1_RST (rwh) */
#define RBA_REG_QSPI2_KRST1_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_KRST1_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_KRST0_RST (rwh) */
#define RBA_REG_QSPI2_KRST0_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_KRST0_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_KRST0_RSTSTAT (rh) */
#define RBA_REG_QSPI2_KRST0_RSTSTAT_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI2_KRST0_RSTSTAT_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN0 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN0_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_ACCEN0_EN0_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN1 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN1_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI2_ACCEN0_EN1_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN2 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN2_POS                                       RBA_REG_QSPI_UL(2)
#define RBA_REG_QSPI2_ACCEN0_EN2_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN3 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN3_POS                                       RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI2_ACCEN0_EN3_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN4 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN4_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI2_ACCEN0_EN4_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN5 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN5_POS                                       RBA_REG_QSPI_UL(5)
#define RBA_REG_QSPI2_ACCEN0_EN5_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN6 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN6_POS                                       RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI2_ACCEN0_EN6_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN7 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN7_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI2_ACCEN0_EN7_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN8 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN8_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI2_ACCEN0_EN8_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN9 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN9_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI2_ACCEN0_EN9_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN10 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN10_POS                                      RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_ACCEN0_EN10_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN11 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN11_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI2_ACCEN0_EN11_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN12 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN12_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_ACCEN0_EN12_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN13 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN13_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI2_ACCEN0_EN13_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN14 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN14_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI2_ACCEN0_EN14_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN15 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN15_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI2_ACCEN0_EN15_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN16 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN16_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_ACCEN0_EN16_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN17 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN17_POS                                      RBA_REG_QSPI_UL(17)
#define RBA_REG_QSPI2_ACCEN0_EN17_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN18 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN18_POS                                      RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI2_ACCEN0_EN18_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN19 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN19_POS                                      RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI2_ACCEN0_EN19_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN20 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN20_POS                                      RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI2_ACCEN0_EN20_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN21 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN21_POS                                      RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI2_ACCEN0_EN21_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN22 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN22_POS                                      RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI2_ACCEN0_EN22_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN23 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN23_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI2_ACCEN0_EN23_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN24 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN24_POS                                      RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI2_ACCEN0_EN24_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN25 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN25_POS                                      RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI2_ACCEN0_EN25_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN26 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN26_POS                                      RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI2_ACCEN0_EN26_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN27 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN27_POS                                      RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI2_ACCEN0_EN27_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN28 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN28_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_ACCEN0_EN28_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN29 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN29_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI2_ACCEN0_EN29_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN30 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN30_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI2_ACCEN0_EN30_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN31 (rw) */
#define RBA_REG_QSPI2_ACCEN0_EN31_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI2_ACCEN0_EN31_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_CLC_DISR (rw) */
#define RBA_REG_QSPI3_CLC_DISR_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_CLC_DISR_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_CLC_DISS (rh) */
#define RBA_REG_QSPI3_CLC_DISS_POS                                         RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI3_CLC_DISS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_CLC_EDIS (rw) */
#define RBA_REG_QSPI3_CLC_EDIS_POS                                         RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI3_CLC_EDIS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_PISEL_MRIS (rw) */
#define RBA_REG_QSPI3_PISEL_MRIS_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_PISEL_MRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_PISEL_SRIS (rw) */
#define RBA_REG_QSPI3_PISEL_SRIS_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI3_PISEL_SRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_PISEL_SCIS (rw) */
#define RBA_REG_QSPI3_PISEL_SCIS_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI3_PISEL_SCIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_PISEL_SLSIS (rw) */
#define RBA_REG_QSPI3_PISEL_SLSIS_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_PISEL_SLSIS_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_ID_MODREV (r) */
#define RBA_REG_QSPI3_ID_MODREV_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_ID_MODREV_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI3_ID_MODTYPE (r) */
#define RBA_REG_QSPI3_ID_MODTYPE_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI3_ID_MODTYPE_LEN                                       RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI3_ID_MODNUMBER (r) */
#define RBA_REG_QSPI3_ID_MODNUMBER_POS                                     RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_ID_MODNUMBER_LEN                                     RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI3_GLOBALCON_TQ (rw) */
#define RBA_REG_QSPI3_GLOBALCON_TQ_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_GLOBALCON_TQ_LEN                                     RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI3_GLOBALCON_SI (rw) */
#define RBA_REG_QSPI3_GLOBALCON_SI_POS                                     RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI3_GLOBALCON_SI_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_EXPECT (rw) */
#define RBA_REG_QSPI3_GLOBALCON_EXPECT_POS                                 RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_GLOBALCON_EXPECT_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_GLOBALCON_LB (rw) */
#define RBA_REG_QSPI3_GLOBALCON_LB_POS                                     RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI3_GLOBALCON_LB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_DEL0 (rw) */
#define RBA_REG_QSPI3_GLOBALCON_DEL0_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI3_GLOBALCON_DEL0_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_STROBE (rw) */
#define RBA_REG_QSPI3_GLOBALCON_STROBE_POS                                 RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_GLOBALCON_STROBE_LEN                                 RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI3_GLOBALCON_SRF (rw) */
#define RBA_REG_QSPI3_GLOBALCON_SRF_POS                                    RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI3_GLOBALCON_SRF_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_STIP (rw) */
#define RBA_REG_QSPI3_GLOBALCON_STIP_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI3_GLOBALCON_STIP_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_EN (rwh) */
#define RBA_REG_QSPI3_GLOBALCON_EN_POS                                     RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI3_GLOBALCON_EN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_MS (rw) */
#define RBA_REG_QSPI3_GLOBALCON_MS_POS                                     RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI3_GLOBALCON_MS_LEN                                     RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_GLOBALCON_AREN (rw) */
#define RBA_REG_QSPI3_GLOBALCON_AREN_POS                                   RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI3_GLOBALCON_AREN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_RESETS (w) */
#define RBA_REG_QSPI3_GLOBALCON_RESETS_POS                                 RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_GLOBALCON_RESETS_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_GLOBALCON1_ERRORENS (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_ERRORENS_POS                              RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_GLOBALCON1_ERRORENS_LEN                              RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI3_GLOBALCON1_TXEN (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_TXEN_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI3_GLOBALCON1_TXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_RXEN (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_RXEN_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_GLOBALCON1_RXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_PT1EN (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_PT1EN_POS                                 RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI3_GLOBALCON1_PT1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_PT2EN (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_PT2EN_POS                                 RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_GLOBALCON1_PT2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_HC1EN (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_HC1EN_POS                                 RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI3_GLOBALCON1_HC1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_HC2EN (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_HC2EN_POS                                 RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI3_GLOBALCON1_HC2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_USREN (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_USREN_POS                                 RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI3_GLOBALCON1_USREN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_TXFIFOINT (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_TXFIFOINT_POS                             RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_GLOBALCON1_TXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_GLOBALCON1_RXFIFOINT (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_RXFIFOINT_POS                             RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI3_GLOBALCON1_RXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_GLOBALCON1_PT1 (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_PT1_POS                                   RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI3_GLOBALCON1_PT1_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_GLOBALCON1_PT2 (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_PT2_POS                                   RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI3_GLOBALCON1_PT2_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_GLOBALCON1_TXFM (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_TXFM_POS                                  RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI3_GLOBALCON1_TXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_GLOBALCON1_RXFM (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_RXFM_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_GLOBALCON1_RXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_GLOBALCON1_PWMVIOEN (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_PWMVIOEN_POS                              RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI3_GLOBALCON1_PWMVIOEN_LEN                              RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_TVIOEN (rw) */
#define RBA_REG_QSPI3_GLOBALCON1_TVIOEN_POS                                RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI3_GLOBALCON1_TVIOEN_LEN                                RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACON_LAST (rh) */
#define RBA_REG_QSPI3_BACON_LAST_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_BACON_LAST_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACON_IPRE (rh) */
#define RBA_REG_QSPI3_BACON_IPRE_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI3_BACON_IPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACON_IDLE (rh) */
#define RBA_REG_QSPI3_BACON_IDLE_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI3_BACON_IDLE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACON_LPRE (rh) */
#define RBA_REG_QSPI3_BACON_LPRE_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI3_BACON_LPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACON_LEAD (rh) */
#define RBA_REG_QSPI3_BACON_LEAD_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_BACON_LEAD_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACON_TPRE (rh) */
#define RBA_REG_QSPI3_BACON_TPRE_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI3_BACON_TPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACON_TRAIL (rh) */
#define RBA_REG_QSPI3_BACON_TRAIL_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_BACON_TRAIL_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACON_PARTYP (rh) */
#define RBA_REG_QSPI3_BACON_PARTYP_POS                                     RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI3_BACON_PARTYP_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACON_UINT (rh) */
#define RBA_REG_QSPI3_BACON_UINT_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI3_BACON_UINT_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACON_MSB (rh) */
#define RBA_REG_QSPI3_BACON_MSB_POS                                        RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI3_BACON_MSB_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACON_BYTE (rh) */
#define RBA_REG_QSPI3_BACON_BYTE_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI3_BACON_BYTE_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACON_DL (rh) */
#define RBA_REG_QSPI3_BACON_DL_POS                                         RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI3_BACON_DL_LEN                                         RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI3_BACON_CS (rh) */
#define RBA_REG_QSPI3_BACON_CS_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_BACON_CS_LEN                                         RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_BACONPWM_IPRE (rw) */
#define RBA_REG_QSPI3_BACONPWM_IPRE_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI3_BACONPWM_IPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACONPWM_IDLE (rw) */
#define RBA_REG_QSPI3_BACONPWM_IDLE_POS                                    RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI3_BACONPWM_IDLE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACONPWM_LPRE (rw) */
#define RBA_REG_QSPI3_BACONPWM_LPRE_POS                                    RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI3_BACONPWM_LPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACONPWM_LEAD (rw) */
#define RBA_REG_QSPI3_BACONPWM_LEAD_POS                                    RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_BACONPWM_LEAD_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACONPWM_TPRE (rw) */
#define RBA_REG_QSPI3_BACONPWM_TPRE_POS                                    RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI3_BACONPWM_TPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACONPWM_TRAIL (rw) */
#define RBA_REG_QSPI3_BACONPWM_TRAIL_POS                                   RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_BACONPWM_TRAIL_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACONPWM_PARTYP (rw) */
#define RBA_REG_QSPI3_BACONPWM_PARTYP_POS                                  RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI3_BACONPWM_PARTYP_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACONPWM_MSB (rw) */
#define RBA_REG_QSPI3_BACONPWM_MSB_POS                                     RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI3_BACONPWM_MSB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACONPWM_DL (rw) */
#define RBA_REG_QSPI3_BACONPWM_DL_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI3_BACONPWM_DL_LEN                                      RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI3_BACONPWM_CS (rw) */
#define RBA_REG_QSPI3_BACONPWM_CS_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_BACONPWM_CS_LEN                                      RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_ECONx_Q (rw) */
#define RBA_REG_QSPI3_ECONx_Q_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_ECONx_Q_LEN                                          RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI3_ECONx_A (rw) */
#define RBA_REG_QSPI3_ECONx_A_POS                                          RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI3_ECONx_A_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_ECONx_B (rw) */
#define RBA_REG_QSPI3_ECONx_B_POS                                          RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI3_ECONx_B_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_ECONx_C (rw) */
#define RBA_REG_QSPI3_ECONx_C_POS                                          RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_ECONx_C_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_ECONx_CPH (rw) */
#define RBA_REG_QSPI3_ECONx_CPH_POS                                        RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_ECONx_CPH_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ECONx_CPOL (rw) */
#define RBA_REG_QSPI3_ECONx_CPOL_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI3_ECONx_CPOL_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ECONx_PAREN (rw) */
#define RBA_REG_QSPI3_ECONx_PAREN_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI3_ECONx_PAREN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_ERRORFLAGS (rwh) */
#define RBA_REG_QSPI3_STATUS_ERRORFLAGS_POS                                RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_STATUS_ERRORFLAGS_LEN                                RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI3_STATUS_TXF (rwh) */
#define RBA_REG_QSPI3_STATUS_TXF_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI3_STATUS_TXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_RXF (rwh) */
#define RBA_REG_QSPI3_STATUS_RXF_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_STATUS_RXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_PT1F (rwh) */
#define RBA_REG_QSPI3_STATUS_PT1F_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI3_STATUS_PT1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_PT2F (rwh) */
#define RBA_REG_QSPI3_STATUS_PT2F_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_STATUS_PT2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_HC1F (rwh) */
#define RBA_REG_QSPI3_STATUS_HC1F_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI3_STATUS_HC1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_HC2F (rwh) */
#define RBA_REG_QSPI3_STATUS_HC2F_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI3_STATUS_HC2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_USRF (rwh) */
#define RBA_REG_QSPI3_STATUS_USRF_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI3_STATUS_USRF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_TXFIFOLEVEL (rh) */
#define RBA_REG_QSPI3_STATUS_TXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_STATUS_TXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_STATUS_RXFIFOLEVEL (rh) */
#define RBA_REG_QSPI3_STATUS_RXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI3_STATUS_RXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_STATUS_SLAVESEL (rh) */
#define RBA_REG_QSPI3_STATUS_SLAVESEL_POS                                  RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI3_STATUS_SLAVESEL_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_STATUS_RPV (rh) */
#define RBA_REG_QSPI3_STATUS_RPV_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI3_STATUS_RPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_TPV (rh) */
#define RBA_REG_QSPI3_STATUS_TPV_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI3_STATUS_TPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_PHASE (rh) */
#define RBA_REG_QSPI3_STATUS_PHASE_POS                                     RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_STATUS_PHASE_LEN                                     RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_STATUS1_BITCOUNT (r) */
#define RBA_REG_QSPI3_STATUS1_BITCOUNT_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_STATUS1_BITCOUNT_LEN                                 RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI3_STATUS1_PWMVIO (rh) */
#define RBA_REG_QSPI3_STATUS1_PWMVIO_POS                                   RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI3_STATUS1_PWMVIO_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS1_MPWMVIO (w) */
#define RBA_REG_QSPI3_STATUS1_MPWMVIO_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI3_STATUS1_MPWMVIO_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_STATUS1_TVIO (rh) */
#define RBA_REG_QSPI3_STATUS1_TVIO_POS                                     RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI3_STATUS1_TVIO_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS1_MTVIO (w) */
#define RBA_REG_QSPI3_STATUS1_MTVIO_POS                                    RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_STATUS1_MTVIO_LEN                                    RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_SSOC_OEN (rw) */
#define RBA_REG_QSPI3_SSOC_OEN_POS                                         RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_SSOC_OEN_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI3_SSOC_AOL (rw) */
#define RBA_REG_QSPI3_SSOC_AOL_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_SSOC_AOL_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI3_MASK_MASK (rw) */
#define RBA_REG_QSPI3_MASK_MASK_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_MASK_MASK_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI3_INJECT_INJECT (rw) */
#define RBA_REG_QSPI3_INJECT_INJECT_POS                                    RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_INJECT_INJECT_LEN                                    RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI3_FLAGSCLEAR_ERRORCLEARS (w) */
#define RBA_REG_QSPI3_FLAGSCLEAR_ERRORCLEARS_POS                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_FLAGSCLEAR_ERRORCLEARS_LEN                           RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI3_FLAGSCLEAR_TXC (w) */
#define RBA_REG_QSPI3_FLAGSCLEAR_TXC_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI3_FLAGSCLEAR_TXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_FLAGSCLEAR_RXC (w) */
#define RBA_REG_QSPI3_FLAGSCLEAR_RXC_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_FLAGSCLEAR_RXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_FLAGSCLEAR_PT1C (w) */
#define RBA_REG_QSPI3_FLAGSCLEAR_PT1C_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI3_FLAGSCLEAR_PT1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_FLAGSCLEAR_PT2C (w) */
#define RBA_REG_QSPI3_FLAGSCLEAR_PT2C_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_FLAGSCLEAR_PT2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_FLAGSCLEAR_HC1C (w) */
#define RBA_REG_QSPI3_FLAGSCLEAR_HC1C_POS                                  RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI3_FLAGSCLEAR_HC1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_FLAGSCLEAR_HC2C (w) */
#define RBA_REG_QSPI3_FLAGSCLEAR_HC2C_POS                                  RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI3_FLAGSCLEAR_HC2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_FLAGSCLEAR_USRC (w) */
#define RBA_REG_QSPI3_FLAGSCLEAR_USRC_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI3_FLAGSCLEAR_USRC_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_MIXENTRY_E (w) */
#define RBA_REG_QSPI3_MIXENTRY_E_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_MIXENTRY_E_LEN                                       RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI3_BACONENTRY_E (w) */
#define RBA_REG_QSPI3_BACONENTRY_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_BACONENTRY_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI3_DATAENTRYx_E (w) */
#define RBA_REG_QSPI3_DATAENTRYx_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_DATAENTRYx_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI3_RXEXIT_E (r) */
#define RBA_REG_QSPI3_RXEXIT_E_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_RXEXIT_E_LEN                                         RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI3_OCS_SUS (rw) */
#define RBA_REG_QSPI3_OCS_SUS_POS                                          RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI3_OCS_SUS_LEN                                          RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_OCS_SUS_P (w) */
#define RBA_REG_QSPI3_OCS_SUS_P_POS                                        RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_OCS_SUS_P_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_OCS_SUSSTA (rh) */
#define RBA_REG_QSPI3_OCS_SUSSTA_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI3_OCS_SUSSTA_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_KRSTCLR_CLR (w) */
#define RBA_REG_QSPI3_KRSTCLR_CLR_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_KRSTCLR_CLR_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_KRST1_RST (rwh) */
#define RBA_REG_QSPI3_KRST1_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_KRST1_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_KRST0_RST (rwh) */
#define RBA_REG_QSPI3_KRST0_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_KRST0_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_KRST0_RSTSTAT (rh) */
#define RBA_REG_QSPI3_KRST0_RSTSTAT_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI3_KRST0_RSTSTAT_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN0 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN0_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_ACCEN0_EN0_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN1 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN1_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI3_ACCEN0_EN1_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN2 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN2_POS                                       RBA_REG_QSPI_UL(2)
#define RBA_REG_QSPI3_ACCEN0_EN2_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN3 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN3_POS                                       RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI3_ACCEN0_EN3_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN4 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN4_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI3_ACCEN0_EN4_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN5 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN5_POS                                       RBA_REG_QSPI_UL(5)
#define RBA_REG_QSPI3_ACCEN0_EN5_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN6 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN6_POS                                       RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI3_ACCEN0_EN6_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN7 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN7_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI3_ACCEN0_EN7_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN8 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN8_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI3_ACCEN0_EN8_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN9 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN9_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI3_ACCEN0_EN9_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN10 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN10_POS                                      RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_ACCEN0_EN10_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN11 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN11_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI3_ACCEN0_EN11_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN12 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN12_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_ACCEN0_EN12_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN13 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN13_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI3_ACCEN0_EN13_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN14 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN14_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI3_ACCEN0_EN14_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN15 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN15_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI3_ACCEN0_EN15_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN16 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN16_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_ACCEN0_EN16_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN17 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN17_POS                                      RBA_REG_QSPI_UL(17)
#define RBA_REG_QSPI3_ACCEN0_EN17_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN18 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN18_POS                                      RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI3_ACCEN0_EN18_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN19 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN19_POS                                      RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI3_ACCEN0_EN19_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN20 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN20_POS                                      RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI3_ACCEN0_EN20_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN21 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN21_POS                                      RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI3_ACCEN0_EN21_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN22 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN22_POS                                      RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI3_ACCEN0_EN22_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN23 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN23_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI3_ACCEN0_EN23_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN24 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN24_POS                                      RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI3_ACCEN0_EN24_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN25 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN25_POS                                      RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI3_ACCEN0_EN25_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN26 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN26_POS                                      RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI3_ACCEN0_EN26_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN27 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN27_POS                                      RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI3_ACCEN0_EN27_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN28 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN28_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_ACCEN0_EN28_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN29 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN29_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI3_ACCEN0_EN29_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN30 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN30_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI3_ACCEN0_EN30_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN31 (rw) */
#define RBA_REG_QSPI3_ACCEN0_EN31_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI3_ACCEN0_EN31_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_CLC_DISR (rw) */
#define RBA_REG_QSPI4_CLC_DISR_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_CLC_DISR_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_CLC_DISS (rh) */
#define RBA_REG_QSPI4_CLC_DISS_POS                                         RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI4_CLC_DISS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_CLC_EDIS (rw) */
#define RBA_REG_QSPI4_CLC_EDIS_POS                                         RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI4_CLC_EDIS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_PISEL_MRIS (rw) */
#define RBA_REG_QSPI4_PISEL_MRIS_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_PISEL_MRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_PISEL_SRIS (rw) */
#define RBA_REG_QSPI4_PISEL_SRIS_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI4_PISEL_SRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_PISEL_SCIS (rw) */
#define RBA_REG_QSPI4_PISEL_SCIS_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI4_PISEL_SCIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_PISEL_SLSIS (rw) */
#define RBA_REG_QSPI4_PISEL_SLSIS_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI4_PISEL_SLSIS_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_ID_MODREV (r) */
#define RBA_REG_QSPI4_ID_MODREV_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_ID_MODREV_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI4_ID_MODTYPE (r) */
#define RBA_REG_QSPI4_ID_MODTYPE_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI4_ID_MODTYPE_LEN                                       RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI4_ID_MODNUMBER (r) */
#define RBA_REG_QSPI4_ID_MODNUMBER_POS                                     RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_ID_MODNUMBER_LEN                                     RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI4_GLOBALCON_TQ (rw) */
#define RBA_REG_QSPI4_GLOBALCON_TQ_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_GLOBALCON_TQ_LEN                                     RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI4_GLOBALCON_SI (rw) */
#define RBA_REG_QSPI4_GLOBALCON_SI_POS                                     RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI4_GLOBALCON_SI_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_EXPECT (rw) */
#define RBA_REG_QSPI4_GLOBALCON_EXPECT_POS                                 RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_GLOBALCON_EXPECT_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI4_GLOBALCON_LB (rw) */
#define RBA_REG_QSPI4_GLOBALCON_LB_POS                                     RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI4_GLOBALCON_LB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_DEL0 (rw) */
#define RBA_REG_QSPI4_GLOBALCON_DEL0_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI4_GLOBALCON_DEL0_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_STROBE (rw) */
#define RBA_REG_QSPI4_GLOBALCON_STROBE_POS                                 RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_GLOBALCON_STROBE_LEN                                 RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI4_GLOBALCON_SRF (rw) */
#define RBA_REG_QSPI4_GLOBALCON_SRF_POS                                    RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI4_GLOBALCON_SRF_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_STIP (rw) */
#define RBA_REG_QSPI4_GLOBALCON_STIP_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI4_GLOBALCON_STIP_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_EN (rwh) */
#define RBA_REG_QSPI4_GLOBALCON_EN_POS                                     RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI4_GLOBALCON_EN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_MS (rw) */
#define RBA_REG_QSPI4_GLOBALCON_MS_POS                                     RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI4_GLOBALCON_MS_LEN                                     RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_GLOBALCON_AREN (rw) */
#define RBA_REG_QSPI4_GLOBALCON_AREN_POS                                   RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI4_GLOBALCON_AREN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_RESETS (w) */
#define RBA_REG_QSPI4_GLOBALCON_RESETS_POS                                 RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_GLOBALCON_RESETS_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI4_GLOBALCON1_ERRORENS (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_ERRORENS_POS                              RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_GLOBALCON1_ERRORENS_LEN                              RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI4_GLOBALCON1_TXEN (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_TXEN_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI4_GLOBALCON1_TXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_RXEN (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_RXEN_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_GLOBALCON1_RXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_PT1EN (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_PT1EN_POS                                 RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI4_GLOBALCON1_PT1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_PT2EN (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_PT2EN_POS                                 RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI4_GLOBALCON1_PT2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_HC1EN (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_HC1EN_POS                                 RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI4_GLOBALCON1_HC1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_HC2EN (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_HC2EN_POS                                 RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI4_GLOBALCON1_HC2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_USREN (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_USREN_POS                                 RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI4_GLOBALCON1_USREN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_TXFIFOINT (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_TXFIFOINT_POS                             RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_GLOBALCON1_TXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_GLOBALCON1_RXFIFOINT (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_RXFIFOINT_POS                             RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI4_GLOBALCON1_RXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_GLOBALCON1_PT1 (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_PT1_POS                                   RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI4_GLOBALCON1_PT1_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_GLOBALCON1_PT2 (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_PT2_POS                                   RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI4_GLOBALCON1_PT2_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_GLOBALCON1_TXFM (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_TXFM_POS                                  RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI4_GLOBALCON1_TXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_GLOBALCON1_RXFM (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_RXFM_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_GLOBALCON1_RXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_GLOBALCON1_PWMVIOEN (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_PWMVIOEN_POS                              RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI4_GLOBALCON1_PWMVIOEN_LEN                              RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_TVIOEN (rw) */
#define RBA_REG_QSPI4_GLOBALCON1_TVIOEN_POS                                RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI4_GLOBALCON1_TVIOEN_LEN                                RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACON_LAST (rh) */
#define RBA_REG_QSPI4_BACON_LAST_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_BACON_LAST_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACON_IPRE (rh) */
#define RBA_REG_QSPI4_BACON_IPRE_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI4_BACON_IPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACON_IDLE (rh) */
#define RBA_REG_QSPI4_BACON_IDLE_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI4_BACON_IDLE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACON_LPRE (rh) */
#define RBA_REG_QSPI4_BACON_LPRE_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI4_BACON_LPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACON_LEAD (rh) */
#define RBA_REG_QSPI4_BACON_LEAD_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_BACON_LEAD_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACON_TPRE (rh) */
#define RBA_REG_QSPI4_BACON_TPRE_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI4_BACON_TPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACON_TRAIL (rh) */
#define RBA_REG_QSPI4_BACON_TRAIL_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_BACON_TRAIL_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACON_PARTYP (rh) */
#define RBA_REG_QSPI4_BACON_PARTYP_POS                                     RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI4_BACON_PARTYP_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACON_UINT (rh) */
#define RBA_REG_QSPI4_BACON_UINT_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI4_BACON_UINT_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACON_MSB (rh) */
#define RBA_REG_QSPI4_BACON_MSB_POS                                        RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI4_BACON_MSB_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACON_BYTE (rh) */
#define RBA_REG_QSPI4_BACON_BYTE_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI4_BACON_BYTE_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACON_DL (rh) */
#define RBA_REG_QSPI4_BACON_DL_POS                                         RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI4_BACON_DL_LEN                                         RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI4_BACON_CS (rh) */
#define RBA_REG_QSPI4_BACON_CS_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_BACON_CS_LEN                                         RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI4_BACONPWM_IPRE (rw) */
#define RBA_REG_QSPI4_BACONPWM_IPRE_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI4_BACONPWM_IPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACONPWM_IDLE (rw) */
#define RBA_REG_QSPI4_BACONPWM_IDLE_POS                                    RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI4_BACONPWM_IDLE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACONPWM_LPRE (rw) */
#define RBA_REG_QSPI4_BACONPWM_LPRE_POS                                    RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI4_BACONPWM_LPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACONPWM_LEAD (rw) */
#define RBA_REG_QSPI4_BACONPWM_LEAD_POS                                    RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_BACONPWM_LEAD_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACONPWM_TPRE (rw) */
#define RBA_REG_QSPI4_BACONPWM_TPRE_POS                                    RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI4_BACONPWM_TPRE_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACONPWM_TRAIL (rw) */
#define RBA_REG_QSPI4_BACONPWM_TRAIL_POS                                   RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_BACONPWM_TRAIL_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACONPWM_PARTYP (rw) */
#define RBA_REG_QSPI4_BACONPWM_PARTYP_POS                                  RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI4_BACONPWM_PARTYP_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACONPWM_MSB (rw) */
#define RBA_REG_QSPI4_BACONPWM_MSB_POS                                     RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI4_BACONPWM_MSB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACONPWM_DL (rw) */
#define RBA_REG_QSPI4_BACONPWM_DL_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI4_BACONPWM_DL_LEN                                      RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI4_BACONPWM_CS (rw) */
#define RBA_REG_QSPI4_BACONPWM_CS_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_BACONPWM_CS_LEN                                      RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI4_ECONx_Q (rw) */
#define RBA_REG_QSPI4_ECONx_Q_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_ECONx_Q_LEN                                          RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI4_ECONx_A (rw) */
#define RBA_REG_QSPI4_ECONx_A_POS                                          RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI4_ECONx_A_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_ECONx_B (rw) */
#define RBA_REG_QSPI4_ECONx_B_POS                                          RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI4_ECONx_B_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_ECONx_C (rw) */
#define RBA_REG_QSPI4_ECONx_C_POS                                          RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_ECONx_C_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_ECONx_CPH (rw) */
#define RBA_REG_QSPI4_ECONx_CPH_POS                                        RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI4_ECONx_CPH_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ECONx_CPOL (rw) */
#define RBA_REG_QSPI4_ECONx_CPOL_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI4_ECONx_CPOL_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ECONx_PAREN (rw) */
#define RBA_REG_QSPI4_ECONx_PAREN_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI4_ECONx_PAREN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_ERRORFLAGS (rwh) */
#define RBA_REG_QSPI4_STATUS_ERRORFLAGS_POS                                RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_STATUS_ERRORFLAGS_LEN                                RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI4_STATUS_TXF (rwh) */
#define RBA_REG_QSPI4_STATUS_TXF_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI4_STATUS_TXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_RXF (rwh) */
#define RBA_REG_QSPI4_STATUS_RXF_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_STATUS_RXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_PT1F (rwh) */
#define RBA_REG_QSPI4_STATUS_PT1F_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI4_STATUS_PT1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_PT2F (rwh) */
#define RBA_REG_QSPI4_STATUS_PT2F_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI4_STATUS_PT2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_HC1F (rwh) */
#define RBA_REG_QSPI4_STATUS_HC1F_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI4_STATUS_HC1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_HC2F (rwh) */
#define RBA_REG_QSPI4_STATUS_HC2F_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI4_STATUS_HC2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_USRF (rwh) */
#define RBA_REG_QSPI4_STATUS_USRF_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI4_STATUS_USRF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_TXFIFOLEVEL (rh) */
#define RBA_REG_QSPI4_STATUS_TXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_STATUS_TXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_STATUS_RXFIFOLEVEL (rh) */
#define RBA_REG_QSPI4_STATUS_RXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI4_STATUS_RXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_STATUS_SLAVESEL (rh) */
#define RBA_REG_QSPI4_STATUS_SLAVESEL_POS                                  RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI4_STATUS_SLAVESEL_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI4_STATUS_RPV (rh) */
#define RBA_REG_QSPI4_STATUS_RPV_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI4_STATUS_RPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_TPV (rh) */
#define RBA_REG_QSPI4_STATUS_TPV_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI4_STATUS_TPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_PHASE (rh) */
#define RBA_REG_QSPI4_STATUS_PHASE_POS                                     RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_STATUS_PHASE_LEN                                     RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI4_STATUS1_BITCOUNT (r) */
#define RBA_REG_QSPI4_STATUS1_BITCOUNT_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_STATUS1_BITCOUNT_LEN                                 RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI4_STATUS1_PWMVIO (rh) */
#define RBA_REG_QSPI4_STATUS1_PWMVIO_POS                                   RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI4_STATUS1_PWMVIO_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS1_MPWMVIO (w) */
#define RBA_REG_QSPI4_STATUS1_MPWMVIO_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI4_STATUS1_MPWMVIO_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_STATUS1_TVIO (rh) */
#define RBA_REG_QSPI4_STATUS1_TVIO_POS                                     RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI4_STATUS1_TVIO_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS1_MTVIO (w) */
#define RBA_REG_QSPI4_STATUS1_MTVIO_POS                                    RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI4_STATUS1_MTVIO_LEN                                    RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_SSOC_OEN (rw) */
#define RBA_REG_QSPI4_SSOC_OEN_POS                                         RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_SSOC_OEN_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI4_SSOC_AOL (rw) */
#define RBA_REG_QSPI4_SSOC_AOL_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_SSOC_AOL_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI4_MASK_MASK (rw) */
#define RBA_REG_QSPI4_MASK_MASK_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_MASK_MASK_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_INJECT_INJECT (rw) */
#define RBA_REG_QSPI4_INJECT_INJECT_POS                                    RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_INJECT_INJECT_LEN                                    RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_FLAGSCLEAR_ERRORCLEARS (w) */
#define RBA_REG_QSPI4_FLAGSCLEAR_ERRORCLEARS_POS                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_FLAGSCLEAR_ERRORCLEARS_LEN                           RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI4_FLAGSCLEAR_TXC (w) */
#define RBA_REG_QSPI4_FLAGSCLEAR_TXC_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI4_FLAGSCLEAR_TXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_FLAGSCLEAR_RXC (w) */
#define RBA_REG_QSPI4_FLAGSCLEAR_RXC_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_FLAGSCLEAR_RXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_FLAGSCLEAR_PT1C (w) */
#define RBA_REG_QSPI4_FLAGSCLEAR_PT1C_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI4_FLAGSCLEAR_PT1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_FLAGSCLEAR_PT2C (w) */
#define RBA_REG_QSPI4_FLAGSCLEAR_PT2C_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI4_FLAGSCLEAR_PT2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_FLAGSCLEAR_HC1C (w) */
#define RBA_REG_QSPI4_FLAGSCLEAR_HC1C_POS                                  RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI4_FLAGSCLEAR_HC1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_FLAGSCLEAR_HC2C (w) */
#define RBA_REG_QSPI4_FLAGSCLEAR_HC2C_POS                                  RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI4_FLAGSCLEAR_HC2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_FLAGSCLEAR_USRC (w) */
#define RBA_REG_QSPI4_FLAGSCLEAR_USRC_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI4_FLAGSCLEAR_USRC_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_MIXENTRY_E (w) */
#define RBA_REG_QSPI4_MIXENTRY_E_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_MIXENTRY_E_LEN                                       RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_BACONENTRY_E (w) */
#define RBA_REG_QSPI4_BACONENTRY_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_BACONENTRY_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_DATAENTRYx_E (w) */
#define RBA_REG_QSPI4_DATAENTRYx_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_DATAENTRYx_E_LEN                                     RBA_REG_QSPI_UL(32)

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
