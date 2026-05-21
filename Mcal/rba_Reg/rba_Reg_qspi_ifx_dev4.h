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

#ifndef RBA_QSPI_IFX_DEV4_H
#define RBA_QSPI_IFX_DEV4_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_QSPI_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module QSPI on tc29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */

typedef struct
{
    volatile uint32 CLC;                                             //[0xF0002100] : Clock Control Register
    volatile uint32 PISEL;                                           //[0xF0002104] : Port Input Select Register
    volatile uint32 ID;                                              //[0xF0002108] : Module Identification Register
    volatile uint32 RESERVED0[1];                                    //[0xF000210C...0xF000210F] : reserved space
    volatile uint32 GLOBALCON;                                       //[0xF0002110] : Global Configuration Register
    volatile uint32 GLOBALCON1;                                      //[0xF0002114] : Global Configuration Register 1
    volatile uint32 BACON;                                           //[0xF0002118] : Basic Configuration Register
    volatile uint32 RESERVED1[1];                                    //[0xF000211C...0xF000211F] : reserved space
    volatile uint32 ECON[8];                                         //[0xF0002120...0xF000213C] : Configuration Extension 0
    volatile uint32 STATUS;                                          //[0xF0002140] : Status Register
    volatile uint32 STATUS1;                                         //[0xF0002144] : Status Register 1
    volatile uint32 SSOC;                                            //[0xF0002148] : Slave Select Output Control Register
    volatile uint32 RESERVED2[2];                                    //[0xF000214C...0xF0002153] : reserved space
    volatile uint32 FLAGSCLEAR;                                      //[0xF0002154] : Flags Clear Register
    volatile uint32 RESERVED3[1];                                    //[0xF0002158...0xF000215B] : reserved space
    volatile uint32 MIXENTRY;                                        //[0xF000215C] : MIX_ENTRY Register
    volatile uint32 BACONENTRY;                                      //[0xF0002160] : BACON_ENTRY Register
    volatile uint32 DATAENTRY[8];                                    //[0xF0002164...0xF0002180] : DATA_ENTRY Register 0
    volatile uint32 RESERVED4[3];                                    //[0xF0002184...0xF000218F] : reserved space
    volatile uint32 RXEXIT;                                          //[0xF0002190] : RX_EXIT Register
    volatile uint32 RXEXITD;                                         //[0xF0002194] : RX_EXIT Debug Register
    volatile uint32 RESERVED5[2];                                    //[0xF0002198...0xF000219F] : reserved space
    volatile uint32 CAPCON;                                          //[0xF00021A0] : Capture Control Register
    volatile uint32 RESERVED6[17];                                   //[0xF00021A4...0xF00021E7] : reserved space
    volatile uint32 OCS;                                             //[0xF00021E8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF00021EC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF00021F0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF00021F4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF00021F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00021FC] : Access Enable Register 0
} rba_Reg_QSPI_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_QSPI_tst QSPI0           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_QSPI_tst QSPI1           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_QSPI_tst QSPI2           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_QSPI_tst QSPI3           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_QSPI_tst QSPI4           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_QSPI_tst QSPI5           RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_QSPI_tst QSPI[6]         RBA_REG_ATTR_MEM_ZBSS_SECTION;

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

/* RBA_REG_QSPI_CLC_DISR (RW) */
#define RBA_REG_QSPI_CLC_DISR_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_CLC_DISR_LEN                                          RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_CLC_DISS (RH) */
#define RBA_REG_QSPI_CLC_DISS_POS                                          RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI_CLC_DISS_LEN                                          RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_CLC_EDIS (RW) */
#define RBA_REG_QSPI_CLC_EDIS_POS                                          RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI_CLC_EDIS_LEN                                          RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_PISEL_MRIS (RW) */
#define RBA_REG_QSPI_PISEL_MRIS_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_PISEL_MRIS_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_PISEL_SRIS (RW) */
#define RBA_REG_QSPI_PISEL_SRIS_POS                                        RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI_PISEL_SRIS_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_PISEL_SCIS (RW) */
#define RBA_REG_QSPI_PISEL_SCIS_POS                                        RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI_PISEL_SCIS_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_PISEL_SLSIS (RW) */
#define RBA_REG_QSPI_PISEL_SLSIS_POS                                       RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_PISEL_SLSIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_ID_MODREV (R) */
#define RBA_REG_QSPI_ID_MODREV_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_ID_MODREV_LEN                                         RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI_ID_MODTYPE (R) */
#define RBA_REG_QSPI_ID_MODTYPE_POS                                        RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI_ID_MODTYPE_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI_ID_MODNUMBER (R) */
#define RBA_REG_QSPI_ID_MODNUMBER_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_ID_MODNUMBER_LEN                                      RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI_GLOBALCON_TQ (RW) */
#define RBA_REG_QSPI_GLOBALCON_TQ_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_GLOBALCON_TQ_LEN                                      RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI_GLOBALCON_SI (RW) */
#define RBA_REG_QSPI_GLOBALCON_SI_POS                                      RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI_GLOBALCON_SI_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_EXPECT (RW) */
#define RBA_REG_QSPI_GLOBALCON_EXPECT_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_GLOBALCON_EXPECT_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_GLOBALCON_LB (RW) */
#define RBA_REG_QSPI_GLOBALCON_LB_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI_GLOBALCON_LB_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_DEL0 (RW) */
#define RBA_REG_QSPI_GLOBALCON_DEL0_POS                                    RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI_GLOBALCON_DEL0_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_STROBE (RW) */
#define RBA_REG_QSPI_GLOBALCON_STROBE_POS                                  RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_GLOBALCON_STROBE_LEN                                  RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI_GLOBALCON_SRF (RW) */
#define RBA_REG_QSPI_GLOBALCON_SRF_POS                                     RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI_GLOBALCON_SRF_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_STIP (RW) */
#define RBA_REG_QSPI_GLOBALCON_STIP_POS                                    RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI_GLOBALCON_STIP_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_EN (RWH) */
#define RBA_REG_QSPI_GLOBALCON_EN_POS                                      RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI_GLOBALCON_EN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_MS (RW) */
#define RBA_REG_QSPI_GLOBALCON_MS_POS                                      RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI_GLOBALCON_MS_LEN                                      RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_GLOBALCON_AREN (RW) */
#define RBA_REG_QSPI_GLOBALCON_AREN_POS                                    RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI_GLOBALCON_AREN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON_RESETS (W) */
#define RBA_REG_QSPI_GLOBALCON_RESETS_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_GLOBALCON_RESETS_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_GLOBALCON1_ERRORENS (RW) */
#define RBA_REG_QSPI_GLOBALCON1_ERRORENS_POS                               RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_GLOBALCON1_ERRORENS_LEN                               RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI_GLOBALCON1_TXEN (RW) */
#define RBA_REG_QSPI_GLOBALCON1_TXEN_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI_GLOBALCON1_TXEN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_RXEN (RW) */
#define RBA_REG_QSPI_GLOBALCON1_RXEN_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_GLOBALCON1_RXEN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_PT1EN (RW) */
#define RBA_REG_QSPI_GLOBALCON1_PT1EN_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI_GLOBALCON1_PT1EN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_PT2EN (RW) */
#define RBA_REG_QSPI_GLOBALCON1_PT2EN_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_GLOBALCON1_PT2EN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_USREN (RW) */
#define RBA_REG_QSPI_GLOBALCON1_USREN_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI_GLOBALCON1_USREN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_GLOBALCON1_TXFIFOINT (RW) */
#define RBA_REG_QSPI_GLOBALCON1_TXFIFOINT_POS                              RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_GLOBALCON1_TXFIFOINT_LEN                              RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_GLOBALCON1_RXFIFOINT (RW) */
#define RBA_REG_QSPI_GLOBALCON1_RXFIFOINT_POS                              RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI_GLOBALCON1_RXFIFOINT_LEN                              RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_GLOBALCON1_PT1 (RW) */
#define RBA_REG_QSPI_GLOBALCON1_PT1_POS                                    RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI_GLOBALCON1_PT1_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_GLOBALCON1_PT2 (RW) */
#define RBA_REG_QSPI_GLOBALCON1_PT2_POS                                    RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI_GLOBALCON1_PT2_LEN                                    RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_GLOBALCON1_TXFM (RW) */
#define RBA_REG_QSPI_GLOBALCON1_TXFM_POS                                   RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI_GLOBALCON1_TXFM_LEN                                   RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_GLOBALCON1_RXFM (RW) */
#define RBA_REG_QSPI_GLOBALCON1_RXFM_POS                                   RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_GLOBALCON1_RXFM_LEN                                   RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_BACON_LAST (RH) */
#define RBA_REG_QSPI_BACON_LAST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_BACON_LAST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACON_IPRE (RH) */
#define RBA_REG_QSPI_BACON_IPRE_POS                                        RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI_BACON_IPRE_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACON_IDLE (RH) */
#define RBA_REG_QSPI_BACON_IDLE_POS                                        RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI_BACON_IDLE_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACON_LPRE (RH) */
#define RBA_REG_QSPI_BACON_LPRE_POS                                        RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI_BACON_LPRE_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACON_LEAD (RH) */
#define RBA_REG_QSPI_BACON_LEAD_POS                                        RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_BACON_LEAD_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACON_TPRE (RH) */
#define RBA_REG_QSPI_BACON_TPRE_POS                                        RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI_BACON_TPRE_LEN                                        RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACON_TRAIL (RH) */
#define RBA_REG_QSPI_BACON_TRAIL_POS                                       RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_BACON_TRAIL_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_BACON_PARTYP (RH) */
#define RBA_REG_QSPI_BACON_PARTYP_POS                                      RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI_BACON_PARTYP_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACON_UINT (RH) */
#define RBA_REG_QSPI_BACON_UINT_POS                                        RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI_BACON_UINT_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACON_MSB (RH) */
#define RBA_REG_QSPI_BACON_MSB_POS                                         RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI_BACON_MSB_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACON_BYTE (RH) */
#define RBA_REG_QSPI_BACON_BYTE_POS                                        RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI_BACON_BYTE_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_BACON_DL (RH) */
#define RBA_REG_QSPI_BACON_DL_POS                                          RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI_BACON_DL_LEN                                          RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI_BACON_CS (RH) */
#define RBA_REG_QSPI_BACON_CS_POS                                          RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_BACON_CS_LEN                                          RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_ECONx_Q (RW) */
#define RBA_REG_QSPI_ECONx_Q_POS                                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_ECONx_Q_LEN                                           RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI_ECONx_A (RW) */
#define RBA_REG_QSPI_ECONx_A_POS                                           RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI_ECONx_A_LEN                                           RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_ECONx_B (RW) */
#define RBA_REG_QSPI_ECONx_B_POS                                           RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI_ECONx_B_LEN                                           RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_ECONx_C (RW) */
#define RBA_REG_QSPI_ECONx_C_POS                                           RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_ECONx_C_LEN                                           RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_ECONx_CPH (RW) */
#define RBA_REG_QSPI_ECONx_CPH_POS                                         RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_ECONx_CPH_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ECONx_CPOL (RW) */
#define RBA_REG_QSPI_ECONx_CPOL_POS                                        RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI_ECONx_CPOL_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ECONx_PAREN (RW) */
#define RBA_REG_QSPI_ECONx_PAREN_POS                                       RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI_ECONx_PAREN_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_ERRORFLAGS (RWH) */
#define RBA_REG_QSPI_STATUS_ERRORFLAGS_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_STATUS_ERRORFLAGS_LEN                                 RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI_STATUS_TXF (RWH) */
#define RBA_REG_QSPI_STATUS_TXF_POS                                        RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI_STATUS_TXF_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_RXF (RWH) */
#define RBA_REG_QSPI_STATUS_RXF_POS                                        RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_STATUS_RXF_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_PT1F (RWH) */
#define RBA_REG_QSPI_STATUS_PT1F_POS                                       RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI_STATUS_PT1F_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_PT2F (RWH) */
#define RBA_REG_QSPI_STATUS_PT2F_POS                                       RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_STATUS_PT2F_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_USRF (RWH) */
#define RBA_REG_QSPI_STATUS_USRF_POS                                       RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI_STATUS_USRF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_TXFIFOLEVEL (RH) */
#define RBA_REG_QSPI_STATUS_TXFIFOLEVEL_POS                                RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_STATUS_TXFIFOLEVEL_LEN                                RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_STATUS_RXFIFOLEVEL (RH) */
#define RBA_REG_QSPI_STATUS_RXFIFOLEVEL_POS                                RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI_STATUS_RXFIFOLEVEL_LEN                                RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI_STATUS_SLAVESEL (RH) */
#define RBA_REG_QSPI_STATUS_SLAVESEL_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI_STATUS_SLAVESEL_LEN                                   RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_STATUS_RPV (RH) */
#define RBA_REG_QSPI_STATUS_RPV_POS                                        RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI_STATUS_RPV_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_TPV (RH) */
#define RBA_REG_QSPI_STATUS_TPV_POS                                        RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI_STATUS_TPV_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS_PHASE (RH) */
#define RBA_REG_QSPI_STATUS_PHASE_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_STATUS_PHASE_LEN                                      RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_STATUS1_BITCOUNT (R) */
#define RBA_REG_QSPI_STATUS1_BITCOUNT_POS                                  RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_STATUS1_BITCOUNT_LEN                                  RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI_STATUS1_BRDEN (RW) */
#define RBA_REG_QSPI_STATUS1_BRDEN_POS                                     RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_STATUS1_BRDEN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS1_BRD (RWH) */
#define RBA_REG_QSPI_STATUS1_BRD_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI_STATUS1_BRD_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS1_SPDEN (RW) */
#define RBA_REG_QSPI_STATUS1_SPDEN_POS                                     RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI_STATUS1_SPDEN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_STATUS1_SPD (RWH) */
#define RBA_REG_QSPI_STATUS1_SPD_POS                                       RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI_STATUS1_SPD_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_SSOC_AOL (RW) */
#define RBA_REG_QSPI_SSOC_AOL_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_SSOC_AOL_LEN                                          RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI_SSOC_OEN (RW) */
#define RBA_REG_QSPI_SSOC_OEN_POS                                          RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_SSOC_OEN_LEN                                          RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI_FLAGSCLEAR_ERRORCLEARS (W) */
#define RBA_REG_QSPI_FLAGSCLEAR_ERRORCLEARS_POS                            RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_FLAGSCLEAR_ERRORCLEARS_LEN                            RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI_FLAGSCLEAR_TXC (W) */
#define RBA_REG_QSPI_FLAGSCLEAR_TXC_POS                                    RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI_FLAGSCLEAR_TXC_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_FLAGSCLEAR_RXC (W) */
#define RBA_REG_QSPI_FLAGSCLEAR_RXC_POS                                    RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_FLAGSCLEAR_RXC_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_FLAGSCLEAR_PT1C (W) */
#define RBA_REG_QSPI_FLAGSCLEAR_PT1C_POS                                   RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI_FLAGSCLEAR_PT1C_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_FLAGSCLEAR_PT2C (W) */
#define RBA_REG_QSPI_FLAGSCLEAR_PT2C_POS                                   RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_FLAGSCLEAR_PT2C_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_FLAGSCLEAR_HC1C (W) */
#define RBA_REG_QSPI_FLAGSCLEAR_HC1C_POS                                   RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI_FLAGSCLEAR_HC1C_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_FLAGSCLEAR_HC2C (W) */
#define RBA_REG_QSPI_FLAGSCLEAR_HC2C_POS                                   RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI_FLAGSCLEAR_HC2C_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_FLAGSCLEAR_USRC (W) */
#define RBA_REG_QSPI_FLAGSCLEAR_USRC_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI_FLAGSCLEAR_USRC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_MIXENTRY_E (W) */
#define RBA_REG_QSPI_MIXENTRY_E_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_MIXENTRY_E_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI_BACONENTRY_E (W) */
#define RBA_REG_QSPI_BACONENTRY_E_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_BACONENTRY_E_LEN                                      RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI_DATAENTRYx_E (W) */
#define RBA_REG_QSPI_DATAENTRYx_E_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_DATAENTRYx_E_LEN                                      RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI_RXEXIT_E (R) */
#define RBA_REG_QSPI_RXEXIT_E_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_RXEXIT_E_LEN                                          RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI_RXEXITD_E (R) */
#define RBA_REG_QSPI_RXEXITD_E_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_RXEXITD_E_LEN                                         RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI_CAPCON_CAP (RH) */
#define RBA_REG_QSPI_CAPCON_CAP_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_CAPCON_CAP_LEN                                        RBA_REG_QSPI_UL(15)

/* RBA_REG_QSPI_CAPCON_OVF (RH) */
#define RBA_REG_QSPI_CAPCON_OVF_POS                                        RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI_CAPCON_OVF_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_CAPCON_EDGECON (RW) */
#define RBA_REG_QSPI_CAPCON_EDGECON_POS                                    RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_CAPCON_EDGECON_LEN                                    RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_CAPCON_INS (RW) */
#define RBA_REG_QSPI_CAPCON_INS_POS                                        RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI_CAPCON_INS_LEN                                        RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI_CAPCON_EN (RW) */
#define RBA_REG_QSPI_CAPCON_EN_POS                                         RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI_CAPCON_EN_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_CAPCON_CAPC (W) */
#define RBA_REG_QSPI_CAPCON_CAPC_POS                                       RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_CAPCON_CAPC_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_CAPCON_CAPS (W) */
#define RBA_REG_QSPI_CAPCON_CAPS_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI_CAPCON_CAPS_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_CAPCON_CAPF (RH) */
#define RBA_REG_QSPI_CAPCON_CAPF_POS                                       RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI_CAPCON_CAPF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_CAPCON_CAPSEL (RW) */
#define RBA_REG_QSPI_CAPCON_CAPSEL_POS                                     RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI_CAPCON_CAPSEL_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_OCS_SUS (RW) */
#define RBA_REG_QSPI_OCS_SUS_POS                                           RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI_OCS_SUS_LEN                                           RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI_OCS_SUS_P (W) */
#define RBA_REG_QSPI_OCS_SUS_P_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_OCS_SUS_P_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_OCS_SUSSTA (RH) */
#define RBA_REG_QSPI_OCS_SUSSTA_POS                                        RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI_OCS_SUSSTA_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_KRSTCLR_CLR (W) */
#define RBA_REG_QSPI_KRSTCLR_CLR_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_KRSTCLR_CLR_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_KRST1_RST (RWH) */
#define RBA_REG_QSPI_KRST1_RST_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_KRST1_RST_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_KRST0_RST (RWH) */
#define RBA_REG_QSPI_KRST0_RST_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_KRST0_RST_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_KRST0_RSTSTAT (RH) */
#define RBA_REG_QSPI_KRST0_RSTSTAT_POS                                     RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI_KRST0_RSTSTAT_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN0 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN0_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI_ACCEN0_EN0_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN1 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN1_POS                                        RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI_ACCEN0_EN1_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN2 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN2_POS                                        RBA_REG_QSPI_UL(2)
#define RBA_REG_QSPI_ACCEN0_EN2_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN3 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN3_POS                                        RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI_ACCEN0_EN3_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN4 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN4_POS                                        RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI_ACCEN0_EN4_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN5 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN5_POS                                        RBA_REG_QSPI_UL(5)
#define RBA_REG_QSPI_ACCEN0_EN5_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN6 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN6_POS                                        RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI_ACCEN0_EN6_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN7 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN7_POS                                        RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI_ACCEN0_EN7_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN8 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN8_POS                                        RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI_ACCEN0_EN8_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN9 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN9_POS                                        RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI_ACCEN0_EN9_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN10 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN10_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI_ACCEN0_EN10_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN11 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN11_POS                                       RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI_ACCEN0_EN11_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN12 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN12_POS                                       RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI_ACCEN0_EN12_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN13 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN13_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI_ACCEN0_EN13_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN14 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN14_POS                                       RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI_ACCEN0_EN14_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN15 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN15_POS                                       RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI_ACCEN0_EN15_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN16 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN16_POS                                       RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI_ACCEN0_EN16_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN17 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN17_POS                                       RBA_REG_QSPI_UL(17)
#define RBA_REG_QSPI_ACCEN0_EN17_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN18 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN18_POS                                       RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI_ACCEN0_EN18_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN19 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN19_POS                                       RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI_ACCEN0_EN19_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN20 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN20_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI_ACCEN0_EN20_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN21 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN21_POS                                       RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI_ACCEN0_EN21_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN22 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN22_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI_ACCEN0_EN22_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN23 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN23_POS                                       RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI_ACCEN0_EN23_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN24 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN24_POS                                       RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI_ACCEN0_EN24_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN25 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN25_POS                                       RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI_ACCEN0_EN25_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN26 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN26_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI_ACCEN0_EN26_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN27 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN27_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI_ACCEN0_EN27_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN28 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN28_POS                                       RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI_ACCEN0_EN28_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN29 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN29_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI_ACCEN0_EN29_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN30 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN30_POS                                       RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI_ACCEN0_EN30_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI_ACCEN0_EN31 (RW) */
#define RBA_REG_QSPI_ACCEN0_EN31_POS                                       RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI_ACCEN0_EN31_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_CLC_DISR (RW) */
#define RBA_REG_QSPI0_CLC_DISR_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_CLC_DISR_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_CLC_DISS (RH) */
#define RBA_REG_QSPI0_CLC_DISS_POS                                         RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI0_CLC_DISS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_CLC_EDIS (RW) */
#define RBA_REG_QSPI0_CLC_EDIS_POS                                         RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI0_CLC_EDIS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_PISEL_MRIS (RW) */
#define RBA_REG_QSPI0_PISEL_MRIS_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_PISEL_MRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_PISEL_SRIS (RW) */
#define RBA_REG_QSPI0_PISEL_SRIS_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI0_PISEL_SRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_PISEL_SCIS (RW) */
#define RBA_REG_QSPI0_PISEL_SCIS_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI0_PISEL_SCIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_PISEL_SLSIS (RW) */
#define RBA_REG_QSPI0_PISEL_SLSIS_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_PISEL_SLSIS_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_ID_MODREV (R) */
#define RBA_REG_QSPI0_ID_MODREV_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_ID_MODREV_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI0_ID_MODTYPE (R) */
#define RBA_REG_QSPI0_ID_MODTYPE_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI0_ID_MODTYPE_LEN                                       RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI0_ID_MODNUMBER (R) */
#define RBA_REG_QSPI0_ID_MODNUMBER_POS                                     RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_ID_MODNUMBER_LEN                                     RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI0_GLOBALCON_TQ (RW) */
#define RBA_REG_QSPI0_GLOBALCON_TQ_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_GLOBALCON_TQ_LEN                                     RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI0_GLOBALCON_SI (RW) */
#define RBA_REG_QSPI0_GLOBALCON_SI_POS                                     RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI0_GLOBALCON_SI_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_EXPECT (RW) */
#define RBA_REG_QSPI0_GLOBALCON_EXPECT_POS                                 RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_GLOBALCON_EXPECT_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_GLOBALCON_LB (RW) */
#define RBA_REG_QSPI0_GLOBALCON_LB_POS                                     RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI0_GLOBALCON_LB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_DEL0 (RW) */
#define RBA_REG_QSPI0_GLOBALCON_DEL0_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI0_GLOBALCON_DEL0_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_STROBE (RW) */
#define RBA_REG_QSPI0_GLOBALCON_STROBE_POS                                 RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_GLOBALCON_STROBE_LEN                                 RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI0_GLOBALCON_SRF (RW) */
#define RBA_REG_QSPI0_GLOBALCON_SRF_POS                                    RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI0_GLOBALCON_SRF_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_STIP (RW) */
#define RBA_REG_QSPI0_GLOBALCON_STIP_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI0_GLOBALCON_STIP_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_EN (RWH) */
#define RBA_REG_QSPI0_GLOBALCON_EN_POS                                     RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI0_GLOBALCON_EN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_MS (RW) */
#define RBA_REG_QSPI0_GLOBALCON_MS_POS                                     RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI0_GLOBALCON_MS_LEN                                     RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_GLOBALCON_AREN (RW) */
#define RBA_REG_QSPI0_GLOBALCON_AREN_POS                                   RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI0_GLOBALCON_AREN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON_RESETS (W) */
#define RBA_REG_QSPI0_GLOBALCON_RESETS_POS                                 RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_GLOBALCON_RESETS_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_GLOBALCON1_ERRORENS (RW) */
#define RBA_REG_QSPI0_GLOBALCON1_ERRORENS_POS                              RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_GLOBALCON1_ERRORENS_LEN                              RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI0_GLOBALCON1_TXEN (RW) */
#define RBA_REG_QSPI0_GLOBALCON1_TXEN_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI0_GLOBALCON1_TXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_RXEN (RW) */
#define RBA_REG_QSPI0_GLOBALCON1_RXEN_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_GLOBALCON1_RXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_PT1EN (RW) */
#define RBA_REG_QSPI0_GLOBALCON1_PT1EN_POS                                 RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI0_GLOBALCON1_PT1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_PT2EN (RW) */
#define RBA_REG_QSPI0_GLOBALCON1_PT2EN_POS                                 RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_GLOBALCON1_PT2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_USREN (RW) */
#define RBA_REG_QSPI0_GLOBALCON1_USREN_POS                                 RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI0_GLOBALCON1_USREN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_GLOBALCON1_TXFIFOINT (RW) */
#define RBA_REG_QSPI0_GLOBALCON1_TXFIFOINT_POS                             RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_GLOBALCON1_TXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_GLOBALCON1_RXFIFOINT (RW) */
#define RBA_REG_QSPI0_GLOBALCON1_RXFIFOINT_POS                             RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI0_GLOBALCON1_RXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_GLOBALCON1_PT1 (RW) */
#define RBA_REG_QSPI0_GLOBALCON1_PT1_POS                                   RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI0_GLOBALCON1_PT1_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_GLOBALCON1_PT2 (RW) */
#define RBA_REG_QSPI0_GLOBALCON1_PT2_POS                                   RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI0_GLOBALCON1_PT2_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_GLOBALCON1_TXFM (RW) */
#define RBA_REG_QSPI0_GLOBALCON1_TXFM_POS                                  RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI0_GLOBALCON1_TXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_GLOBALCON1_RXFM (RW) */
#define RBA_REG_QSPI0_GLOBALCON1_RXFM_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_GLOBALCON1_RXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_BACON_LAST (RH) */
#define RBA_REG_QSPI0_BACON_LAST_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_BACON_LAST_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACON_IPRE (RH) */
#define RBA_REG_QSPI0_BACON_IPRE_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI0_BACON_IPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACON_IDLE (RH) */
#define RBA_REG_QSPI0_BACON_IDLE_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI0_BACON_IDLE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACON_LPRE (RH) */
#define RBA_REG_QSPI0_BACON_LPRE_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI0_BACON_LPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACON_LEAD (RH) */
#define RBA_REG_QSPI0_BACON_LEAD_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_BACON_LEAD_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACON_TPRE (RH) */
#define RBA_REG_QSPI0_BACON_TPRE_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI0_BACON_TPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACON_TRAIL (RH) */
#define RBA_REG_QSPI0_BACON_TRAIL_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_BACON_TRAIL_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_BACON_PARTYP (RH) */
#define RBA_REG_QSPI0_BACON_PARTYP_POS                                     RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI0_BACON_PARTYP_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACON_UINT (RH) */
#define RBA_REG_QSPI0_BACON_UINT_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI0_BACON_UINT_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACON_MSB (RH) */
#define RBA_REG_QSPI0_BACON_MSB_POS                                        RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI0_BACON_MSB_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACON_BYTE (RH) */
#define RBA_REG_QSPI0_BACON_BYTE_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI0_BACON_BYTE_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_BACON_DL (RH) */
#define RBA_REG_QSPI0_BACON_DL_POS                                         RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI0_BACON_DL_LEN                                         RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI0_BACON_CS (RH) */
#define RBA_REG_QSPI0_BACON_CS_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_BACON_CS_LEN                                         RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_ECONx_Q (RW) */
#define RBA_REG_QSPI0_ECONx_Q_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_ECONx_Q_LEN                                          RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI0_ECONx_A (RW) */
#define RBA_REG_QSPI0_ECONx_A_POS                                          RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI0_ECONx_A_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_ECONx_B (RW) */
#define RBA_REG_QSPI0_ECONx_B_POS                                          RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI0_ECONx_B_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_ECONx_C (RW) */
#define RBA_REG_QSPI0_ECONx_C_POS                                          RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_ECONx_C_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_ECONx_CPH (RW) */
#define RBA_REG_QSPI0_ECONx_CPH_POS                                        RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_ECONx_CPH_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ECONx_CPOL (RW) */
#define RBA_REG_QSPI0_ECONx_CPOL_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI0_ECONx_CPOL_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ECONx_PAREN (RW) */
#define RBA_REG_QSPI0_ECONx_PAREN_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI0_ECONx_PAREN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_ERRORFLAGS (RWH) */
#define RBA_REG_QSPI0_STATUS_ERRORFLAGS_POS                                RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_STATUS_ERRORFLAGS_LEN                                RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI0_STATUS_TXF (RWH) */
#define RBA_REG_QSPI0_STATUS_TXF_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI0_STATUS_TXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_RXF (RWH) */
#define RBA_REG_QSPI0_STATUS_RXF_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_STATUS_RXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_PT1F (RWH) */
#define RBA_REG_QSPI0_STATUS_PT1F_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI0_STATUS_PT1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_PT2F (RWH) */
#define RBA_REG_QSPI0_STATUS_PT2F_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_STATUS_PT2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_USRF (RWH) */
#define RBA_REG_QSPI0_STATUS_USRF_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI0_STATUS_USRF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_TXFIFOLEVEL (RH) */
#define RBA_REG_QSPI0_STATUS_TXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_STATUS_TXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_STATUS_RXFIFOLEVEL (RH) */
#define RBA_REG_QSPI0_STATUS_RXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI0_STATUS_RXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI0_STATUS_SLAVESEL (RH) */
#define RBA_REG_QSPI0_STATUS_SLAVESEL_POS                                  RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI0_STATUS_SLAVESEL_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_STATUS_RPV (RH) */
#define RBA_REG_QSPI0_STATUS_RPV_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI0_STATUS_RPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_TPV (RH) */
#define RBA_REG_QSPI0_STATUS_TPV_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI0_STATUS_TPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS_PHASE (RH) */
#define RBA_REG_QSPI0_STATUS_PHASE_POS                                     RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_STATUS_PHASE_LEN                                     RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_STATUS1_BITCOUNT (R) */
#define RBA_REG_QSPI0_STATUS1_BITCOUNT_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_STATUS1_BITCOUNT_LEN                                 RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI0_STATUS1_BRDEN (RW) */
#define RBA_REG_QSPI0_STATUS1_BRDEN_POS                                    RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_STATUS1_BRDEN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS1_BRD (RWH) */
#define RBA_REG_QSPI0_STATUS1_BRD_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI0_STATUS1_BRD_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS1_SPDEN (RW) */
#define RBA_REG_QSPI0_STATUS1_SPDEN_POS                                    RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI0_STATUS1_SPDEN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_STATUS1_SPD (RWH) */
#define RBA_REG_QSPI0_STATUS1_SPD_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI0_STATUS1_SPD_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_SSOC_AOL (RW) */
#define RBA_REG_QSPI0_SSOC_AOL_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_SSOC_AOL_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI0_SSOC_OEN (RW) */
#define RBA_REG_QSPI0_SSOC_OEN_POS                                         RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_SSOC_OEN_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI0_FLAGSCLEAR_ERRORCLEARS (W) */
#define RBA_REG_QSPI0_FLAGSCLEAR_ERRORCLEARS_POS                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_FLAGSCLEAR_ERRORCLEARS_LEN                           RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI0_FLAGSCLEAR_TXC (W) */
#define RBA_REG_QSPI0_FLAGSCLEAR_TXC_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI0_FLAGSCLEAR_TXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_FLAGSCLEAR_RXC (W) */
#define RBA_REG_QSPI0_FLAGSCLEAR_RXC_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_FLAGSCLEAR_RXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_FLAGSCLEAR_PT1C (W) */
#define RBA_REG_QSPI0_FLAGSCLEAR_PT1C_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI0_FLAGSCLEAR_PT1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_FLAGSCLEAR_PT2C (W) */
#define RBA_REG_QSPI0_FLAGSCLEAR_PT2C_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_FLAGSCLEAR_PT2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_FLAGSCLEAR_HC1C (W) */
#define RBA_REG_QSPI0_FLAGSCLEAR_HC1C_POS                                  RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI0_FLAGSCLEAR_HC1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_FLAGSCLEAR_HC2C (W) */
#define RBA_REG_QSPI0_FLAGSCLEAR_HC2C_POS                                  RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI0_FLAGSCLEAR_HC2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_FLAGSCLEAR_USRC (W) */
#define RBA_REG_QSPI0_FLAGSCLEAR_USRC_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI0_FLAGSCLEAR_USRC_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_MIXENTRY_E (W) */
#define RBA_REG_QSPI0_MIXENTRY_E_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_MIXENTRY_E_LEN                                       RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI0_BACONENTRY_E (W) */
#define RBA_REG_QSPI0_BACONENTRY_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_BACONENTRY_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI0_DATAENTRYx_E (W) */
#define RBA_REG_QSPI0_DATAENTRYx_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_DATAENTRYx_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI0_RXEXIT_E (R) */
#define RBA_REG_QSPI0_RXEXIT_E_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_RXEXIT_E_LEN                                         RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI0_RXEXITD_E (R) */
#define RBA_REG_QSPI0_RXEXITD_E_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_RXEXITD_E_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI0_CAPCON_CAP (RH) */
#define RBA_REG_QSPI0_CAPCON_CAP_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_CAPCON_CAP_LEN                                       RBA_REG_QSPI_UL(15)

/* RBA_REG_QSPI0_CAPCON_OVF (RH) */
#define RBA_REG_QSPI0_CAPCON_OVF_POS                                       RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI0_CAPCON_OVF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_CAPCON_EDGECON (RW) */
#define RBA_REG_QSPI0_CAPCON_EDGECON_POS                                   RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_CAPCON_EDGECON_LEN                                   RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_CAPCON_INS (RW) */
#define RBA_REG_QSPI0_CAPCON_INS_POS                                       RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI0_CAPCON_INS_LEN                                       RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI0_CAPCON_EN (RW) */
#define RBA_REG_QSPI0_CAPCON_EN_POS                                        RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI0_CAPCON_EN_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_CAPCON_CAPC (W) */
#define RBA_REG_QSPI0_CAPCON_CAPC_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_CAPCON_CAPC_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_CAPCON_CAPS (W) */
#define RBA_REG_QSPI0_CAPCON_CAPS_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI0_CAPCON_CAPS_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_CAPCON_CAPF (RH) */
#define RBA_REG_QSPI0_CAPCON_CAPF_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI0_CAPCON_CAPF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_CAPCON_CAPSEL (RW) */
#define RBA_REG_QSPI0_CAPCON_CAPSEL_POS                                    RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI0_CAPCON_CAPSEL_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_OCS_SUS (RW) */
#define RBA_REG_QSPI0_OCS_SUS_POS                                          RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI0_OCS_SUS_LEN                                          RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI0_OCS_SUS_P (W) */
#define RBA_REG_QSPI0_OCS_SUS_P_POS                                        RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_OCS_SUS_P_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_OCS_SUSSTA (RH) */
#define RBA_REG_QSPI0_OCS_SUSSTA_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI0_OCS_SUSSTA_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_KRSTCLR_CLR (W) */
#define RBA_REG_QSPI0_KRSTCLR_CLR_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_KRSTCLR_CLR_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_KRST1_RST (RWH) */
#define RBA_REG_QSPI0_KRST1_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_KRST1_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_KRST0_RST (RWH) */
#define RBA_REG_QSPI0_KRST0_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_KRST0_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_KRST0_RSTSTAT (RH) */
#define RBA_REG_QSPI0_KRST0_RSTSTAT_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI0_KRST0_RSTSTAT_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN0 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN0_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI0_ACCEN0_EN0_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN1 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN1_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI0_ACCEN0_EN1_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN2 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN2_POS                                       RBA_REG_QSPI_UL(2)
#define RBA_REG_QSPI0_ACCEN0_EN2_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN3 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN3_POS                                       RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI0_ACCEN0_EN3_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN4 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN4_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI0_ACCEN0_EN4_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN5 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN5_POS                                       RBA_REG_QSPI_UL(5)
#define RBA_REG_QSPI0_ACCEN0_EN5_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN6 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN6_POS                                       RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI0_ACCEN0_EN6_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN7 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN7_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI0_ACCEN0_EN7_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN8 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN8_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI0_ACCEN0_EN8_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN9 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN9_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI0_ACCEN0_EN9_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN10 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN10_POS                                      RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI0_ACCEN0_EN10_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN11 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN11_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI0_ACCEN0_EN11_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN12 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN12_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI0_ACCEN0_EN12_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN13 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN13_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI0_ACCEN0_EN13_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN14 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN14_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI0_ACCEN0_EN14_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN15 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN15_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI0_ACCEN0_EN15_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN16 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN16_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI0_ACCEN0_EN16_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN17 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN17_POS                                      RBA_REG_QSPI_UL(17)
#define RBA_REG_QSPI0_ACCEN0_EN17_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN18 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN18_POS                                      RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI0_ACCEN0_EN18_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN19 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN19_POS                                      RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI0_ACCEN0_EN19_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN20 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN20_POS                                      RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI0_ACCEN0_EN20_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN21 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN21_POS                                      RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI0_ACCEN0_EN21_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN22 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN22_POS                                      RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI0_ACCEN0_EN22_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN23 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN23_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI0_ACCEN0_EN23_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN24 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN24_POS                                      RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI0_ACCEN0_EN24_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN25 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN25_POS                                      RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI0_ACCEN0_EN25_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN26 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN26_POS                                      RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI0_ACCEN0_EN26_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN27 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN27_POS                                      RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI0_ACCEN0_EN27_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN28 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN28_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI0_ACCEN0_EN28_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN29 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN29_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI0_ACCEN0_EN29_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN30 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN30_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI0_ACCEN0_EN30_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI0_ACCEN0_EN31 (RW) */
#define RBA_REG_QSPI0_ACCEN0_EN31_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI0_ACCEN0_EN31_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_CLC_DISR (RW) */
#define RBA_REG_QSPI1_CLC_DISR_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_CLC_DISR_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_CLC_DISS (RH) */
#define RBA_REG_QSPI1_CLC_DISS_POS                                         RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI1_CLC_DISS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_CLC_EDIS (RW) */
#define RBA_REG_QSPI1_CLC_EDIS_POS                                         RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI1_CLC_EDIS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_PISEL_MRIS (RW) */
#define RBA_REG_QSPI1_PISEL_MRIS_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_PISEL_MRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_PISEL_SRIS (RW) */
#define RBA_REG_QSPI1_PISEL_SRIS_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI1_PISEL_SRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_PISEL_SCIS (RW) */
#define RBA_REG_QSPI1_PISEL_SCIS_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI1_PISEL_SCIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_PISEL_SLSIS (RW) */
#define RBA_REG_QSPI1_PISEL_SLSIS_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_PISEL_SLSIS_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_ID_MODREV (R) */
#define RBA_REG_QSPI1_ID_MODREV_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_ID_MODREV_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI1_ID_MODTYPE (R) */
#define RBA_REG_QSPI1_ID_MODTYPE_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI1_ID_MODTYPE_LEN                                       RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI1_ID_MODNUMBER (R) */
#define RBA_REG_QSPI1_ID_MODNUMBER_POS                                     RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_ID_MODNUMBER_LEN                                     RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI1_GLOBALCON_TQ (RW) */
#define RBA_REG_QSPI1_GLOBALCON_TQ_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_GLOBALCON_TQ_LEN                                     RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI1_GLOBALCON_SI (RW) */
#define RBA_REG_QSPI1_GLOBALCON_SI_POS                                     RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI1_GLOBALCON_SI_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_EXPECT (RW) */
#define RBA_REG_QSPI1_GLOBALCON_EXPECT_POS                                 RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_GLOBALCON_EXPECT_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_GLOBALCON_LB (RW) */
#define RBA_REG_QSPI1_GLOBALCON_LB_POS                                     RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI1_GLOBALCON_LB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_DEL0 (RW) */
#define RBA_REG_QSPI1_GLOBALCON_DEL0_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI1_GLOBALCON_DEL0_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_STROBE (RW) */
#define RBA_REG_QSPI1_GLOBALCON_STROBE_POS                                 RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_GLOBALCON_STROBE_LEN                                 RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI1_GLOBALCON_SRF (RW) */
#define RBA_REG_QSPI1_GLOBALCON_SRF_POS                                    RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI1_GLOBALCON_SRF_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_STIP (RW) */
#define RBA_REG_QSPI1_GLOBALCON_STIP_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI1_GLOBALCON_STIP_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_EN (RWH) */
#define RBA_REG_QSPI1_GLOBALCON_EN_POS                                     RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI1_GLOBALCON_EN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_MS (RW) */
#define RBA_REG_QSPI1_GLOBALCON_MS_POS                                     RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI1_GLOBALCON_MS_LEN                                     RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_GLOBALCON_AREN (RW) */
#define RBA_REG_QSPI1_GLOBALCON_AREN_POS                                   RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI1_GLOBALCON_AREN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON_RESETS (W) */
#define RBA_REG_QSPI1_GLOBALCON_RESETS_POS                                 RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_GLOBALCON_RESETS_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_GLOBALCON1_ERRORENS (RW) */
#define RBA_REG_QSPI1_GLOBALCON1_ERRORENS_POS                              RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_GLOBALCON1_ERRORENS_LEN                              RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI1_GLOBALCON1_TXEN (RW) */
#define RBA_REG_QSPI1_GLOBALCON1_TXEN_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI1_GLOBALCON1_TXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_RXEN (RW) */
#define RBA_REG_QSPI1_GLOBALCON1_RXEN_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_GLOBALCON1_RXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_PT1EN (RW) */
#define RBA_REG_QSPI1_GLOBALCON1_PT1EN_POS                                 RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI1_GLOBALCON1_PT1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_PT2EN (RW) */
#define RBA_REG_QSPI1_GLOBALCON1_PT2EN_POS                                 RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_GLOBALCON1_PT2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_USREN (RW) */
#define RBA_REG_QSPI1_GLOBALCON1_USREN_POS                                 RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI1_GLOBALCON1_USREN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_GLOBALCON1_TXFIFOINT (RW) */
#define RBA_REG_QSPI1_GLOBALCON1_TXFIFOINT_POS                             RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_GLOBALCON1_TXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_GLOBALCON1_RXFIFOINT (RW) */
#define RBA_REG_QSPI1_GLOBALCON1_RXFIFOINT_POS                             RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI1_GLOBALCON1_RXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_GLOBALCON1_PT1 (RW) */
#define RBA_REG_QSPI1_GLOBALCON1_PT1_POS                                   RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI1_GLOBALCON1_PT1_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_GLOBALCON1_PT2 (RW) */
#define RBA_REG_QSPI1_GLOBALCON1_PT2_POS                                   RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI1_GLOBALCON1_PT2_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_GLOBALCON1_TXFM (RW) */
#define RBA_REG_QSPI1_GLOBALCON1_TXFM_POS                                  RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI1_GLOBALCON1_TXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_GLOBALCON1_RXFM (RW) */
#define RBA_REG_QSPI1_GLOBALCON1_RXFM_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_GLOBALCON1_RXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_BACON_LAST (RH) */
#define RBA_REG_QSPI1_BACON_LAST_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_BACON_LAST_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACON_IPRE (RH) */
#define RBA_REG_QSPI1_BACON_IPRE_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI1_BACON_IPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACON_IDLE (RH) */
#define RBA_REG_QSPI1_BACON_IDLE_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI1_BACON_IDLE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACON_LPRE (RH) */
#define RBA_REG_QSPI1_BACON_LPRE_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI1_BACON_LPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACON_LEAD (RH) */
#define RBA_REG_QSPI1_BACON_LEAD_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_BACON_LEAD_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACON_TPRE (RH) */
#define RBA_REG_QSPI1_BACON_TPRE_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI1_BACON_TPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACON_TRAIL (RH) */
#define RBA_REG_QSPI1_BACON_TRAIL_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_BACON_TRAIL_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_BACON_PARTYP (RH) */
#define RBA_REG_QSPI1_BACON_PARTYP_POS                                     RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI1_BACON_PARTYP_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACON_UINT (RH) */
#define RBA_REG_QSPI1_BACON_UINT_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI1_BACON_UINT_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACON_MSB (RH) */
#define RBA_REG_QSPI1_BACON_MSB_POS                                        RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI1_BACON_MSB_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACON_BYTE (RH) */
#define RBA_REG_QSPI1_BACON_BYTE_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI1_BACON_BYTE_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_BACON_DL (RH) */
#define RBA_REG_QSPI1_BACON_DL_POS                                         RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI1_BACON_DL_LEN                                         RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI1_BACON_CS (RH) */
#define RBA_REG_QSPI1_BACON_CS_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_BACON_CS_LEN                                         RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_ECONx_Q (RW) */
#define RBA_REG_QSPI1_ECONx_Q_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_ECONx_Q_LEN                                          RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI1_ECONx_A (RW) */
#define RBA_REG_QSPI1_ECONx_A_POS                                          RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI1_ECONx_A_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_ECONx_B (RW) */
#define RBA_REG_QSPI1_ECONx_B_POS                                          RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI1_ECONx_B_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_ECONx_C (RW) */
#define RBA_REG_QSPI1_ECONx_C_POS                                          RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_ECONx_C_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_ECONx_CPH (RW) */
#define RBA_REG_QSPI1_ECONx_CPH_POS                                        RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_ECONx_CPH_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ECONx_CPOL (RW) */
#define RBA_REG_QSPI1_ECONx_CPOL_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI1_ECONx_CPOL_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ECONx_PAREN (RW) */
#define RBA_REG_QSPI1_ECONx_PAREN_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI1_ECONx_PAREN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_ERRORFLAGS (RWH) */
#define RBA_REG_QSPI1_STATUS_ERRORFLAGS_POS                                RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_STATUS_ERRORFLAGS_LEN                                RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI1_STATUS_TXF (RWH) */
#define RBA_REG_QSPI1_STATUS_TXF_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI1_STATUS_TXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_RXF (RWH) */
#define RBA_REG_QSPI1_STATUS_RXF_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_STATUS_RXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_PT1F (RWH) */
#define RBA_REG_QSPI1_STATUS_PT1F_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI1_STATUS_PT1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_PT2F (RWH) */
#define RBA_REG_QSPI1_STATUS_PT2F_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_STATUS_PT2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_USRF (RWH) */
#define RBA_REG_QSPI1_STATUS_USRF_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI1_STATUS_USRF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_TXFIFOLEVEL (RH) */
#define RBA_REG_QSPI1_STATUS_TXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_STATUS_TXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_STATUS_RXFIFOLEVEL (RH) */
#define RBA_REG_QSPI1_STATUS_RXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI1_STATUS_RXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI1_STATUS_SLAVESEL (RH) */
#define RBA_REG_QSPI1_STATUS_SLAVESEL_POS                                  RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI1_STATUS_SLAVESEL_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_STATUS_RPV (RH) */
#define RBA_REG_QSPI1_STATUS_RPV_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI1_STATUS_RPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_TPV (RH) */
#define RBA_REG_QSPI1_STATUS_TPV_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI1_STATUS_TPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS_PHASE (RH) */
#define RBA_REG_QSPI1_STATUS_PHASE_POS                                     RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_STATUS_PHASE_LEN                                     RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_STATUS1_BITCOUNT (R) */
#define RBA_REG_QSPI1_STATUS1_BITCOUNT_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_STATUS1_BITCOUNT_LEN                                 RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI1_STATUS1_BRDEN (RW) */
#define RBA_REG_QSPI1_STATUS1_BRDEN_POS                                    RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_STATUS1_BRDEN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS1_BRD (RWH) */
#define RBA_REG_QSPI1_STATUS1_BRD_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI1_STATUS1_BRD_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS1_SPDEN (RW) */
#define RBA_REG_QSPI1_STATUS1_SPDEN_POS                                    RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI1_STATUS1_SPDEN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_STATUS1_SPD (RWH) */
#define RBA_REG_QSPI1_STATUS1_SPD_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI1_STATUS1_SPD_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_SSOC_AOL (RW) */
#define RBA_REG_QSPI1_SSOC_AOL_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_SSOC_AOL_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI1_SSOC_OEN (RW) */
#define RBA_REG_QSPI1_SSOC_OEN_POS                                         RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_SSOC_OEN_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI1_FLAGSCLEAR_ERRORCLEARS (W) */
#define RBA_REG_QSPI1_FLAGSCLEAR_ERRORCLEARS_POS                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_FLAGSCLEAR_ERRORCLEARS_LEN                           RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI1_FLAGSCLEAR_TXC (W) */
#define RBA_REG_QSPI1_FLAGSCLEAR_TXC_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI1_FLAGSCLEAR_TXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_FLAGSCLEAR_RXC (W) */
#define RBA_REG_QSPI1_FLAGSCLEAR_RXC_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_FLAGSCLEAR_RXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_FLAGSCLEAR_PT1C (W) */
#define RBA_REG_QSPI1_FLAGSCLEAR_PT1C_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI1_FLAGSCLEAR_PT1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_FLAGSCLEAR_PT2C (W) */
#define RBA_REG_QSPI1_FLAGSCLEAR_PT2C_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_FLAGSCLEAR_PT2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_FLAGSCLEAR_HC1C (W) */
#define RBA_REG_QSPI1_FLAGSCLEAR_HC1C_POS                                  RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI1_FLAGSCLEAR_HC1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_FLAGSCLEAR_HC2C (W) */
#define RBA_REG_QSPI1_FLAGSCLEAR_HC2C_POS                                  RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI1_FLAGSCLEAR_HC2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_FLAGSCLEAR_USRC (W) */
#define RBA_REG_QSPI1_FLAGSCLEAR_USRC_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI1_FLAGSCLEAR_USRC_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_MIXENTRY_E (W) */
#define RBA_REG_QSPI1_MIXENTRY_E_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_MIXENTRY_E_LEN                                       RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI1_BACONENTRY_E (W) */
#define RBA_REG_QSPI1_BACONENTRY_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_BACONENTRY_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI1_DATAENTRYx_E (W) */
#define RBA_REG_QSPI1_DATAENTRYx_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_DATAENTRYx_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI1_RXEXIT_E (R) */
#define RBA_REG_QSPI1_RXEXIT_E_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_RXEXIT_E_LEN                                         RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI1_RXEXITD_E (R) */
#define RBA_REG_QSPI1_RXEXITD_E_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_RXEXITD_E_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI1_CAPCON_CAP (RH) */
#define RBA_REG_QSPI1_CAPCON_CAP_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_CAPCON_CAP_LEN                                       RBA_REG_QSPI_UL(15)

/* RBA_REG_QSPI1_CAPCON_OVF (RH) */
#define RBA_REG_QSPI1_CAPCON_OVF_POS                                       RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI1_CAPCON_OVF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_CAPCON_EDGECON (RW) */
#define RBA_REG_QSPI1_CAPCON_EDGECON_POS                                   RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_CAPCON_EDGECON_LEN                                   RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_CAPCON_INS (RW) */
#define RBA_REG_QSPI1_CAPCON_INS_POS                                       RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI1_CAPCON_INS_LEN                                       RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI1_CAPCON_EN (RW) */
#define RBA_REG_QSPI1_CAPCON_EN_POS                                        RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI1_CAPCON_EN_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_CAPCON_CAPC (W) */
#define RBA_REG_QSPI1_CAPCON_CAPC_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_CAPCON_CAPC_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_CAPCON_CAPS (W) */
#define RBA_REG_QSPI1_CAPCON_CAPS_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI1_CAPCON_CAPS_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_CAPCON_CAPF (RH) */
#define RBA_REG_QSPI1_CAPCON_CAPF_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI1_CAPCON_CAPF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_CAPCON_CAPSEL (RW) */
#define RBA_REG_QSPI1_CAPCON_CAPSEL_POS                                    RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI1_CAPCON_CAPSEL_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_OCS_SUS (RW) */
#define RBA_REG_QSPI1_OCS_SUS_POS                                          RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI1_OCS_SUS_LEN                                          RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI1_OCS_SUS_P (W) */
#define RBA_REG_QSPI1_OCS_SUS_P_POS                                        RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_OCS_SUS_P_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_OCS_SUSSTA (RH) */
#define RBA_REG_QSPI1_OCS_SUSSTA_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI1_OCS_SUSSTA_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_KRSTCLR_CLR (W) */
#define RBA_REG_QSPI1_KRSTCLR_CLR_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_KRSTCLR_CLR_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_KRST1_RST (RWH) */
#define RBA_REG_QSPI1_KRST1_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_KRST1_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_KRST0_RST (RWH) */
#define RBA_REG_QSPI1_KRST0_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_KRST0_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_KRST0_RSTSTAT (RH) */
#define RBA_REG_QSPI1_KRST0_RSTSTAT_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI1_KRST0_RSTSTAT_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN0 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN0_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI1_ACCEN0_EN0_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN1 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN1_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI1_ACCEN0_EN1_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN2 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN2_POS                                       RBA_REG_QSPI_UL(2)
#define RBA_REG_QSPI1_ACCEN0_EN2_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN3 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN3_POS                                       RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI1_ACCEN0_EN3_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN4 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN4_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI1_ACCEN0_EN4_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN5 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN5_POS                                       RBA_REG_QSPI_UL(5)
#define RBA_REG_QSPI1_ACCEN0_EN5_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN6 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN6_POS                                       RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI1_ACCEN0_EN6_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN7 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN7_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI1_ACCEN0_EN7_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN8 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN8_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI1_ACCEN0_EN8_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN9 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN9_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI1_ACCEN0_EN9_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN10 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN10_POS                                      RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI1_ACCEN0_EN10_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN11 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN11_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI1_ACCEN0_EN11_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN12 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN12_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI1_ACCEN0_EN12_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN13 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN13_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI1_ACCEN0_EN13_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN14 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN14_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI1_ACCEN0_EN14_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN15 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN15_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI1_ACCEN0_EN15_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN16 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN16_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI1_ACCEN0_EN16_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN17 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN17_POS                                      RBA_REG_QSPI_UL(17)
#define RBA_REG_QSPI1_ACCEN0_EN17_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN18 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN18_POS                                      RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI1_ACCEN0_EN18_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN19 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN19_POS                                      RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI1_ACCEN0_EN19_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN20 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN20_POS                                      RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI1_ACCEN0_EN20_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN21 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN21_POS                                      RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI1_ACCEN0_EN21_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN22 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN22_POS                                      RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI1_ACCEN0_EN22_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN23 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN23_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI1_ACCEN0_EN23_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN24 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN24_POS                                      RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI1_ACCEN0_EN24_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN25 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN25_POS                                      RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI1_ACCEN0_EN25_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN26 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN26_POS                                      RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI1_ACCEN0_EN26_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN27 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN27_POS                                      RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI1_ACCEN0_EN27_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN28 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN28_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI1_ACCEN0_EN28_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN29 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN29_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI1_ACCEN0_EN29_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN30 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN30_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI1_ACCEN0_EN30_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI1_ACCEN0_EN31 (RW) */
#define RBA_REG_QSPI1_ACCEN0_EN31_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI1_ACCEN0_EN31_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_CLC_DISR (RW) */
#define RBA_REG_QSPI2_CLC_DISR_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_CLC_DISR_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_CLC_DISS (RH) */
#define RBA_REG_QSPI2_CLC_DISS_POS                                         RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI2_CLC_DISS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_CLC_EDIS (RW) */
#define RBA_REG_QSPI2_CLC_EDIS_POS                                         RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI2_CLC_EDIS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_PISEL_MRIS (RW) */
#define RBA_REG_QSPI2_PISEL_MRIS_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_PISEL_MRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_PISEL_SRIS (RW) */
#define RBA_REG_QSPI2_PISEL_SRIS_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI2_PISEL_SRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_PISEL_SCIS (RW) */
#define RBA_REG_QSPI2_PISEL_SCIS_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI2_PISEL_SCIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_PISEL_SLSIS (RW) */
#define RBA_REG_QSPI2_PISEL_SLSIS_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_PISEL_SLSIS_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_ID_MODREV (R) */
#define RBA_REG_QSPI2_ID_MODREV_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_ID_MODREV_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI2_ID_MODTYPE (R) */
#define RBA_REG_QSPI2_ID_MODTYPE_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI2_ID_MODTYPE_LEN                                       RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI2_ID_MODNUMBER (R) */
#define RBA_REG_QSPI2_ID_MODNUMBER_POS                                     RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_ID_MODNUMBER_LEN                                     RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI2_GLOBALCON_TQ (RW) */
#define RBA_REG_QSPI2_GLOBALCON_TQ_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_GLOBALCON_TQ_LEN                                     RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI2_GLOBALCON_SI (RW) */
#define RBA_REG_QSPI2_GLOBALCON_SI_POS                                     RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI2_GLOBALCON_SI_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_EXPECT (RW) */
#define RBA_REG_QSPI2_GLOBALCON_EXPECT_POS                                 RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_GLOBALCON_EXPECT_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_GLOBALCON_LB (RW) */
#define RBA_REG_QSPI2_GLOBALCON_LB_POS                                     RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI2_GLOBALCON_LB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_DEL0 (RW) */
#define RBA_REG_QSPI2_GLOBALCON_DEL0_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI2_GLOBALCON_DEL0_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_STROBE (RW) */
#define RBA_REG_QSPI2_GLOBALCON_STROBE_POS                                 RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_GLOBALCON_STROBE_LEN                                 RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI2_GLOBALCON_SRF (RW) */
#define RBA_REG_QSPI2_GLOBALCON_SRF_POS                                    RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI2_GLOBALCON_SRF_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_STIP (RW) */
#define RBA_REG_QSPI2_GLOBALCON_STIP_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI2_GLOBALCON_STIP_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_EN (RWH) */
#define RBA_REG_QSPI2_GLOBALCON_EN_POS                                     RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI2_GLOBALCON_EN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_MS (RW) */
#define RBA_REG_QSPI2_GLOBALCON_MS_POS                                     RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI2_GLOBALCON_MS_LEN                                     RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_GLOBALCON_AREN (RW) */
#define RBA_REG_QSPI2_GLOBALCON_AREN_POS                                   RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI2_GLOBALCON_AREN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON_RESETS (W) */
#define RBA_REG_QSPI2_GLOBALCON_RESETS_POS                                 RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_GLOBALCON_RESETS_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_GLOBALCON1_ERRORENS (RW) */
#define RBA_REG_QSPI2_GLOBALCON1_ERRORENS_POS                              RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_GLOBALCON1_ERRORENS_LEN                              RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI2_GLOBALCON1_TXEN (RW) */
#define RBA_REG_QSPI2_GLOBALCON1_TXEN_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI2_GLOBALCON1_TXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_RXEN (RW) */
#define RBA_REG_QSPI2_GLOBALCON1_RXEN_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_GLOBALCON1_RXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_PT1EN (RW) */
#define RBA_REG_QSPI2_GLOBALCON1_PT1EN_POS                                 RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI2_GLOBALCON1_PT1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_PT2EN (RW) */
#define RBA_REG_QSPI2_GLOBALCON1_PT2EN_POS                                 RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_GLOBALCON1_PT2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_USREN (RW) */
#define RBA_REG_QSPI2_GLOBALCON1_USREN_POS                                 RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI2_GLOBALCON1_USREN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_GLOBALCON1_TXFIFOINT (RW) */
#define RBA_REG_QSPI2_GLOBALCON1_TXFIFOINT_POS                             RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_GLOBALCON1_TXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_GLOBALCON1_RXFIFOINT (RW) */
#define RBA_REG_QSPI2_GLOBALCON1_RXFIFOINT_POS                             RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI2_GLOBALCON1_RXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_GLOBALCON1_PT1 (RW) */
#define RBA_REG_QSPI2_GLOBALCON1_PT1_POS                                   RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI2_GLOBALCON1_PT1_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_GLOBALCON1_PT2 (RW) */
#define RBA_REG_QSPI2_GLOBALCON1_PT2_POS                                   RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI2_GLOBALCON1_PT2_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_GLOBALCON1_TXFM (RW) */
#define RBA_REG_QSPI2_GLOBALCON1_TXFM_POS                                  RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI2_GLOBALCON1_TXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_GLOBALCON1_RXFM (RW) */
#define RBA_REG_QSPI2_GLOBALCON1_RXFM_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_GLOBALCON1_RXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_BACON_LAST (RH) */
#define RBA_REG_QSPI2_BACON_LAST_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_BACON_LAST_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACON_IPRE (RH) */
#define RBA_REG_QSPI2_BACON_IPRE_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI2_BACON_IPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACON_IDLE (RH) */
#define RBA_REG_QSPI2_BACON_IDLE_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI2_BACON_IDLE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACON_LPRE (RH) */
#define RBA_REG_QSPI2_BACON_LPRE_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI2_BACON_LPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACON_LEAD (RH) */
#define RBA_REG_QSPI2_BACON_LEAD_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_BACON_LEAD_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACON_TPRE (RH) */
#define RBA_REG_QSPI2_BACON_TPRE_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI2_BACON_TPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACON_TRAIL (RH) */
#define RBA_REG_QSPI2_BACON_TRAIL_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_BACON_TRAIL_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_BACON_PARTYP (RH) */
#define RBA_REG_QSPI2_BACON_PARTYP_POS                                     RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI2_BACON_PARTYP_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACON_UINT (RH) */
#define RBA_REG_QSPI2_BACON_UINT_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI2_BACON_UINT_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACON_MSB (RH) */
#define RBA_REG_QSPI2_BACON_MSB_POS                                        RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI2_BACON_MSB_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACON_BYTE (RH) */
#define RBA_REG_QSPI2_BACON_BYTE_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI2_BACON_BYTE_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_BACON_DL (RH) */
#define RBA_REG_QSPI2_BACON_DL_POS                                         RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI2_BACON_DL_LEN                                         RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI2_BACON_CS (RH) */
#define RBA_REG_QSPI2_BACON_CS_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_BACON_CS_LEN                                         RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_ECONx_Q (RW) */
#define RBA_REG_QSPI2_ECONx_Q_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_ECONx_Q_LEN                                          RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI2_ECONx_A (RW) */
#define RBA_REG_QSPI2_ECONx_A_POS                                          RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI2_ECONx_A_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_ECONx_B (RW) */
#define RBA_REG_QSPI2_ECONx_B_POS                                          RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI2_ECONx_B_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_ECONx_C (RW) */
#define RBA_REG_QSPI2_ECONx_C_POS                                          RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_ECONx_C_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_ECONx_CPH (RW) */
#define RBA_REG_QSPI2_ECONx_CPH_POS                                        RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_ECONx_CPH_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ECONx_CPOL (RW) */
#define RBA_REG_QSPI2_ECONx_CPOL_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI2_ECONx_CPOL_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ECONx_PAREN (RW) */
#define RBA_REG_QSPI2_ECONx_PAREN_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI2_ECONx_PAREN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_ERRORFLAGS (RWH) */
#define RBA_REG_QSPI2_STATUS_ERRORFLAGS_POS                                RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_STATUS_ERRORFLAGS_LEN                                RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI2_STATUS_TXF (RWH) */
#define RBA_REG_QSPI2_STATUS_TXF_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI2_STATUS_TXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_RXF (RWH) */
#define RBA_REG_QSPI2_STATUS_RXF_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_STATUS_RXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_PT1F (RWH) */
#define RBA_REG_QSPI2_STATUS_PT1F_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI2_STATUS_PT1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_PT2F (RWH) */
#define RBA_REG_QSPI2_STATUS_PT2F_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_STATUS_PT2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_USRF (RWH) */
#define RBA_REG_QSPI2_STATUS_USRF_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI2_STATUS_USRF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_TXFIFOLEVEL (RH) */
#define RBA_REG_QSPI2_STATUS_TXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_STATUS_TXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_STATUS_RXFIFOLEVEL (RH) */
#define RBA_REG_QSPI2_STATUS_RXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI2_STATUS_RXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI2_STATUS_SLAVESEL (RH) */
#define RBA_REG_QSPI2_STATUS_SLAVESEL_POS                                  RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI2_STATUS_SLAVESEL_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_STATUS_RPV (RH) */
#define RBA_REG_QSPI2_STATUS_RPV_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI2_STATUS_RPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_TPV (RH) */
#define RBA_REG_QSPI2_STATUS_TPV_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI2_STATUS_TPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS_PHASE (RH) */
#define RBA_REG_QSPI2_STATUS_PHASE_POS                                     RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_STATUS_PHASE_LEN                                     RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_STATUS1_BITCOUNT (R) */
#define RBA_REG_QSPI2_STATUS1_BITCOUNT_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_STATUS1_BITCOUNT_LEN                                 RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI2_STATUS1_BRDEN (RW) */
#define RBA_REG_QSPI2_STATUS1_BRDEN_POS                                    RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_STATUS1_BRDEN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS1_BRD (RWH) */
#define RBA_REG_QSPI2_STATUS1_BRD_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI2_STATUS1_BRD_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS1_SPDEN (RW) */
#define RBA_REG_QSPI2_STATUS1_SPDEN_POS                                    RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI2_STATUS1_SPDEN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_STATUS1_SPD (RWH) */
#define RBA_REG_QSPI2_STATUS1_SPD_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI2_STATUS1_SPD_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_SSOC_AOL (RW) */
#define RBA_REG_QSPI2_SSOC_AOL_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_SSOC_AOL_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI2_SSOC_OEN (RW) */
#define RBA_REG_QSPI2_SSOC_OEN_POS                                         RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_SSOC_OEN_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI2_FLAGSCLEAR_ERRORCLEARS (W) */
#define RBA_REG_QSPI2_FLAGSCLEAR_ERRORCLEARS_POS                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_FLAGSCLEAR_ERRORCLEARS_LEN                           RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI2_FLAGSCLEAR_TXC (W) */
#define RBA_REG_QSPI2_FLAGSCLEAR_TXC_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI2_FLAGSCLEAR_TXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_FLAGSCLEAR_RXC (W) */
#define RBA_REG_QSPI2_FLAGSCLEAR_RXC_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_FLAGSCLEAR_RXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_FLAGSCLEAR_PT1C (W) */
#define RBA_REG_QSPI2_FLAGSCLEAR_PT1C_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI2_FLAGSCLEAR_PT1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_FLAGSCLEAR_PT2C (W) */
#define RBA_REG_QSPI2_FLAGSCLEAR_PT2C_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_FLAGSCLEAR_PT2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_FLAGSCLEAR_HC1C (W) */
#define RBA_REG_QSPI2_FLAGSCLEAR_HC1C_POS                                  RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI2_FLAGSCLEAR_HC1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_FLAGSCLEAR_HC2C (W) */
#define RBA_REG_QSPI2_FLAGSCLEAR_HC2C_POS                                  RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI2_FLAGSCLEAR_HC2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_FLAGSCLEAR_USRC (W) */
#define RBA_REG_QSPI2_FLAGSCLEAR_USRC_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI2_FLAGSCLEAR_USRC_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_MIXENTRY_E (W) */
#define RBA_REG_QSPI2_MIXENTRY_E_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_MIXENTRY_E_LEN                                       RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI2_BACONENTRY_E (W) */
#define RBA_REG_QSPI2_BACONENTRY_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_BACONENTRY_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI2_DATAENTRYx_E (W) */
#define RBA_REG_QSPI2_DATAENTRYx_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_DATAENTRYx_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI2_RXEXIT_E (R) */
#define RBA_REG_QSPI2_RXEXIT_E_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_RXEXIT_E_LEN                                         RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI2_RXEXITD_E (R) */
#define RBA_REG_QSPI2_RXEXITD_E_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_RXEXITD_E_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI2_CAPCON_CAP (RH) */
#define RBA_REG_QSPI2_CAPCON_CAP_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_CAPCON_CAP_LEN                                       RBA_REG_QSPI_UL(15)

/* RBA_REG_QSPI2_CAPCON_OVF (RH) */
#define RBA_REG_QSPI2_CAPCON_OVF_POS                                       RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI2_CAPCON_OVF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_CAPCON_EDGECON (RW) */
#define RBA_REG_QSPI2_CAPCON_EDGECON_POS                                   RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_CAPCON_EDGECON_LEN                                   RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_CAPCON_INS (RW) */
#define RBA_REG_QSPI2_CAPCON_INS_POS                                       RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI2_CAPCON_INS_LEN                                       RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI2_CAPCON_EN (RW) */
#define RBA_REG_QSPI2_CAPCON_EN_POS                                        RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI2_CAPCON_EN_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_CAPCON_CAPC (W) */
#define RBA_REG_QSPI2_CAPCON_CAPC_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_CAPCON_CAPC_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_CAPCON_CAPS (W) */
#define RBA_REG_QSPI2_CAPCON_CAPS_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI2_CAPCON_CAPS_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_CAPCON_CAPF (RH) */
#define RBA_REG_QSPI2_CAPCON_CAPF_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI2_CAPCON_CAPF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_CAPCON_CAPSEL (RW) */
#define RBA_REG_QSPI2_CAPCON_CAPSEL_POS                                    RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI2_CAPCON_CAPSEL_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_OCS_SUS (RW) */
#define RBA_REG_QSPI2_OCS_SUS_POS                                          RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI2_OCS_SUS_LEN                                          RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI2_OCS_SUS_P (W) */
#define RBA_REG_QSPI2_OCS_SUS_P_POS                                        RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_OCS_SUS_P_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_OCS_SUSSTA (RH) */
#define RBA_REG_QSPI2_OCS_SUSSTA_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI2_OCS_SUSSTA_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_KRSTCLR_CLR (W) */
#define RBA_REG_QSPI2_KRSTCLR_CLR_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_KRSTCLR_CLR_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_KRST1_RST (RWH) */
#define RBA_REG_QSPI2_KRST1_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_KRST1_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_KRST0_RST (RWH) */
#define RBA_REG_QSPI2_KRST0_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_KRST0_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_KRST0_RSTSTAT (RH) */
#define RBA_REG_QSPI2_KRST0_RSTSTAT_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI2_KRST0_RSTSTAT_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN0 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN0_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI2_ACCEN0_EN0_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN1 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN1_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI2_ACCEN0_EN1_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN2 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN2_POS                                       RBA_REG_QSPI_UL(2)
#define RBA_REG_QSPI2_ACCEN0_EN2_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN3 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN3_POS                                       RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI2_ACCEN0_EN3_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN4 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN4_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI2_ACCEN0_EN4_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN5 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN5_POS                                       RBA_REG_QSPI_UL(5)
#define RBA_REG_QSPI2_ACCEN0_EN5_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN6 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN6_POS                                       RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI2_ACCEN0_EN6_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN7 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN7_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI2_ACCEN0_EN7_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN8 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN8_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI2_ACCEN0_EN8_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN9 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN9_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI2_ACCEN0_EN9_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN10 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN10_POS                                      RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI2_ACCEN0_EN10_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN11 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN11_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI2_ACCEN0_EN11_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN12 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN12_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI2_ACCEN0_EN12_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN13 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN13_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI2_ACCEN0_EN13_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN14 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN14_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI2_ACCEN0_EN14_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN15 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN15_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI2_ACCEN0_EN15_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN16 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN16_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI2_ACCEN0_EN16_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN17 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN17_POS                                      RBA_REG_QSPI_UL(17)
#define RBA_REG_QSPI2_ACCEN0_EN17_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN18 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN18_POS                                      RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI2_ACCEN0_EN18_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN19 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN19_POS                                      RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI2_ACCEN0_EN19_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN20 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN20_POS                                      RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI2_ACCEN0_EN20_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN21 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN21_POS                                      RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI2_ACCEN0_EN21_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN22 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN22_POS                                      RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI2_ACCEN0_EN22_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN23 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN23_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI2_ACCEN0_EN23_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN24 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN24_POS                                      RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI2_ACCEN0_EN24_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN25 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN25_POS                                      RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI2_ACCEN0_EN25_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN26 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN26_POS                                      RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI2_ACCEN0_EN26_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN27 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN27_POS                                      RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI2_ACCEN0_EN27_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN28 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN28_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI2_ACCEN0_EN28_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN29 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN29_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI2_ACCEN0_EN29_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN30 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN30_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI2_ACCEN0_EN30_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI2_ACCEN0_EN31 (RW) */
#define RBA_REG_QSPI2_ACCEN0_EN31_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI2_ACCEN0_EN31_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_CLC_DISR (RW) */
#define RBA_REG_QSPI3_CLC_DISR_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_CLC_DISR_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_CLC_DISS (RH) */
#define RBA_REG_QSPI3_CLC_DISS_POS                                         RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI3_CLC_DISS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_CLC_EDIS (RW) */
#define RBA_REG_QSPI3_CLC_EDIS_POS                                         RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI3_CLC_EDIS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_PISEL_MRIS (RW) */
#define RBA_REG_QSPI3_PISEL_MRIS_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_PISEL_MRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_PISEL_SRIS (RW) */
#define RBA_REG_QSPI3_PISEL_SRIS_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI3_PISEL_SRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_PISEL_SCIS (RW) */
#define RBA_REG_QSPI3_PISEL_SCIS_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI3_PISEL_SCIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_PISEL_SLSIS (RW) */
#define RBA_REG_QSPI3_PISEL_SLSIS_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_PISEL_SLSIS_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_ID_MODREV (R) */
#define RBA_REG_QSPI3_ID_MODREV_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_ID_MODREV_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI3_ID_MODTYPE (R) */
#define RBA_REG_QSPI3_ID_MODTYPE_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI3_ID_MODTYPE_LEN                                       RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI3_ID_MODNUMBER (R) */
#define RBA_REG_QSPI3_ID_MODNUMBER_POS                                     RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_ID_MODNUMBER_LEN                                     RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI3_GLOBALCON_TQ (RW) */
#define RBA_REG_QSPI3_GLOBALCON_TQ_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_GLOBALCON_TQ_LEN                                     RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI3_GLOBALCON_SI (RW) */
#define RBA_REG_QSPI3_GLOBALCON_SI_POS                                     RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI3_GLOBALCON_SI_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_EXPECT (RW) */
#define RBA_REG_QSPI3_GLOBALCON_EXPECT_POS                                 RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_GLOBALCON_EXPECT_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_GLOBALCON_LB (RW) */
#define RBA_REG_QSPI3_GLOBALCON_LB_POS                                     RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI3_GLOBALCON_LB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_DEL0 (RW) */
#define RBA_REG_QSPI3_GLOBALCON_DEL0_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI3_GLOBALCON_DEL0_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_STROBE (RW) */
#define RBA_REG_QSPI3_GLOBALCON_STROBE_POS                                 RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_GLOBALCON_STROBE_LEN                                 RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI3_GLOBALCON_SRF (RW) */
#define RBA_REG_QSPI3_GLOBALCON_SRF_POS                                    RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI3_GLOBALCON_SRF_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_STIP (RW) */
#define RBA_REG_QSPI3_GLOBALCON_STIP_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI3_GLOBALCON_STIP_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_EN (RWH) */
#define RBA_REG_QSPI3_GLOBALCON_EN_POS                                     RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI3_GLOBALCON_EN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_MS (RW) */
#define RBA_REG_QSPI3_GLOBALCON_MS_POS                                     RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI3_GLOBALCON_MS_LEN                                     RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_GLOBALCON_AREN (RW) */
#define RBA_REG_QSPI3_GLOBALCON_AREN_POS                                   RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI3_GLOBALCON_AREN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON_RESETS (W) */
#define RBA_REG_QSPI3_GLOBALCON_RESETS_POS                                 RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_GLOBALCON_RESETS_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_GLOBALCON1_ERRORENS (RW) */
#define RBA_REG_QSPI3_GLOBALCON1_ERRORENS_POS                              RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_GLOBALCON1_ERRORENS_LEN                              RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI3_GLOBALCON1_TXEN (RW) */
#define RBA_REG_QSPI3_GLOBALCON1_TXEN_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI3_GLOBALCON1_TXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_RXEN (RW) */
#define RBA_REG_QSPI3_GLOBALCON1_RXEN_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_GLOBALCON1_RXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_PT1EN (RW) */
#define RBA_REG_QSPI3_GLOBALCON1_PT1EN_POS                                 RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI3_GLOBALCON1_PT1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_PT2EN (RW) */
#define RBA_REG_QSPI3_GLOBALCON1_PT2EN_POS                                 RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_GLOBALCON1_PT2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_USREN (RW) */
#define RBA_REG_QSPI3_GLOBALCON1_USREN_POS                                 RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI3_GLOBALCON1_USREN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_GLOBALCON1_TXFIFOINT (RW) */
#define RBA_REG_QSPI3_GLOBALCON1_TXFIFOINT_POS                             RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_GLOBALCON1_TXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_GLOBALCON1_RXFIFOINT (RW) */
#define RBA_REG_QSPI3_GLOBALCON1_RXFIFOINT_POS                             RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI3_GLOBALCON1_RXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_GLOBALCON1_PT1 (RW) */
#define RBA_REG_QSPI3_GLOBALCON1_PT1_POS                                   RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI3_GLOBALCON1_PT1_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_GLOBALCON1_PT2 (RW) */
#define RBA_REG_QSPI3_GLOBALCON1_PT2_POS                                   RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI3_GLOBALCON1_PT2_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_GLOBALCON1_TXFM (RW) */
#define RBA_REG_QSPI3_GLOBALCON1_TXFM_POS                                  RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI3_GLOBALCON1_TXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_GLOBALCON1_RXFM (RW) */
#define RBA_REG_QSPI3_GLOBALCON1_RXFM_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_GLOBALCON1_RXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_BACON_LAST (RH) */
#define RBA_REG_QSPI3_BACON_LAST_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_BACON_LAST_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACON_IPRE (RH) */
#define RBA_REG_QSPI3_BACON_IPRE_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI3_BACON_IPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACON_IDLE (RH) */
#define RBA_REG_QSPI3_BACON_IDLE_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI3_BACON_IDLE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACON_LPRE (RH) */
#define RBA_REG_QSPI3_BACON_LPRE_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI3_BACON_LPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACON_LEAD (RH) */
#define RBA_REG_QSPI3_BACON_LEAD_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_BACON_LEAD_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACON_TPRE (RH) */
#define RBA_REG_QSPI3_BACON_TPRE_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI3_BACON_TPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACON_TRAIL (RH) */
#define RBA_REG_QSPI3_BACON_TRAIL_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_BACON_TRAIL_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_BACON_PARTYP (RH) */
#define RBA_REG_QSPI3_BACON_PARTYP_POS                                     RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI3_BACON_PARTYP_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACON_UINT (RH) */
#define RBA_REG_QSPI3_BACON_UINT_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI3_BACON_UINT_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACON_MSB (RH) */
#define RBA_REG_QSPI3_BACON_MSB_POS                                        RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI3_BACON_MSB_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACON_BYTE (RH) */
#define RBA_REG_QSPI3_BACON_BYTE_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI3_BACON_BYTE_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_BACON_DL (RH) */
#define RBA_REG_QSPI3_BACON_DL_POS                                         RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI3_BACON_DL_LEN                                         RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI3_BACON_CS (RH) */
#define RBA_REG_QSPI3_BACON_CS_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_BACON_CS_LEN                                         RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_ECONx_Q (RW) */
#define RBA_REG_QSPI3_ECONx_Q_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_ECONx_Q_LEN                                          RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI3_ECONx_A (RW) */
#define RBA_REG_QSPI3_ECONx_A_POS                                          RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI3_ECONx_A_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_ECONx_B (RW) */
#define RBA_REG_QSPI3_ECONx_B_POS                                          RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI3_ECONx_B_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_ECONx_C (RW) */
#define RBA_REG_QSPI3_ECONx_C_POS                                          RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_ECONx_C_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_ECONx_CPH (RW) */
#define RBA_REG_QSPI3_ECONx_CPH_POS                                        RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_ECONx_CPH_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ECONx_CPOL (RW) */
#define RBA_REG_QSPI3_ECONx_CPOL_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI3_ECONx_CPOL_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ECONx_PAREN (RW) */
#define RBA_REG_QSPI3_ECONx_PAREN_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI3_ECONx_PAREN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_ERRORFLAGS (RWH) */
#define RBA_REG_QSPI3_STATUS_ERRORFLAGS_POS                                RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_STATUS_ERRORFLAGS_LEN                                RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI3_STATUS_TXF (RWH) */
#define RBA_REG_QSPI3_STATUS_TXF_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI3_STATUS_TXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_RXF (RWH) */
#define RBA_REG_QSPI3_STATUS_RXF_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_STATUS_RXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_PT1F (RWH) */
#define RBA_REG_QSPI3_STATUS_PT1F_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI3_STATUS_PT1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_PT2F (RWH) */
#define RBA_REG_QSPI3_STATUS_PT2F_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_STATUS_PT2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_USRF (RWH) */
#define RBA_REG_QSPI3_STATUS_USRF_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI3_STATUS_USRF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_TXFIFOLEVEL (RH) */
#define RBA_REG_QSPI3_STATUS_TXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_STATUS_TXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_STATUS_RXFIFOLEVEL (RH) */
#define RBA_REG_QSPI3_STATUS_RXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI3_STATUS_RXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI3_STATUS_SLAVESEL (RH) */
#define RBA_REG_QSPI3_STATUS_SLAVESEL_POS                                  RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI3_STATUS_SLAVESEL_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_STATUS_RPV (RH) */
#define RBA_REG_QSPI3_STATUS_RPV_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI3_STATUS_RPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_TPV (RH) */
#define RBA_REG_QSPI3_STATUS_TPV_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI3_STATUS_TPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS_PHASE (RH) */
#define RBA_REG_QSPI3_STATUS_PHASE_POS                                     RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_STATUS_PHASE_LEN                                     RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_STATUS1_BITCOUNT (R) */
#define RBA_REG_QSPI3_STATUS1_BITCOUNT_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_STATUS1_BITCOUNT_LEN                                 RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI3_STATUS1_BRDEN (RW) */
#define RBA_REG_QSPI3_STATUS1_BRDEN_POS                                    RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_STATUS1_BRDEN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS1_BRD (RWH) */
#define RBA_REG_QSPI3_STATUS1_BRD_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI3_STATUS1_BRD_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS1_SPDEN (RW) */
#define RBA_REG_QSPI3_STATUS1_SPDEN_POS                                    RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI3_STATUS1_SPDEN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_STATUS1_SPD (RWH) */
#define RBA_REG_QSPI3_STATUS1_SPD_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI3_STATUS1_SPD_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_SSOC_AOL (RW) */
#define RBA_REG_QSPI3_SSOC_AOL_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_SSOC_AOL_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI3_SSOC_OEN (RW) */
#define RBA_REG_QSPI3_SSOC_OEN_POS                                         RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_SSOC_OEN_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI3_FLAGSCLEAR_ERRORCLEARS (W) */
#define RBA_REG_QSPI3_FLAGSCLEAR_ERRORCLEARS_POS                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_FLAGSCLEAR_ERRORCLEARS_LEN                           RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI3_FLAGSCLEAR_TXC (W) */
#define RBA_REG_QSPI3_FLAGSCLEAR_TXC_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI3_FLAGSCLEAR_TXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_FLAGSCLEAR_RXC (W) */
#define RBA_REG_QSPI3_FLAGSCLEAR_RXC_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_FLAGSCLEAR_RXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_FLAGSCLEAR_PT1C (W) */
#define RBA_REG_QSPI3_FLAGSCLEAR_PT1C_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI3_FLAGSCLEAR_PT1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_FLAGSCLEAR_PT2C (W) */
#define RBA_REG_QSPI3_FLAGSCLEAR_PT2C_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_FLAGSCLEAR_PT2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_FLAGSCLEAR_HC1C (W) */
#define RBA_REG_QSPI3_FLAGSCLEAR_HC1C_POS                                  RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI3_FLAGSCLEAR_HC1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_FLAGSCLEAR_HC2C (W) */
#define RBA_REG_QSPI3_FLAGSCLEAR_HC2C_POS                                  RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI3_FLAGSCLEAR_HC2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_FLAGSCLEAR_USRC (W) */
#define RBA_REG_QSPI3_FLAGSCLEAR_USRC_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI3_FLAGSCLEAR_USRC_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_MIXENTRY_E (W) */
#define RBA_REG_QSPI3_MIXENTRY_E_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_MIXENTRY_E_LEN                                       RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI3_BACONENTRY_E (W) */
#define RBA_REG_QSPI3_BACONENTRY_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_BACONENTRY_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI3_DATAENTRYx_E (W) */
#define RBA_REG_QSPI3_DATAENTRYx_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_DATAENTRYx_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI3_RXEXIT_E (R) */
#define RBA_REG_QSPI3_RXEXIT_E_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_RXEXIT_E_LEN                                         RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI3_RXEXITD_E (R) */
#define RBA_REG_QSPI3_RXEXITD_E_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_RXEXITD_E_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI3_CAPCON_CAP (RH) */
#define RBA_REG_QSPI3_CAPCON_CAP_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_CAPCON_CAP_LEN                                       RBA_REG_QSPI_UL(15)

/* RBA_REG_QSPI3_CAPCON_OVF (RH) */
#define RBA_REG_QSPI3_CAPCON_OVF_POS                                       RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI3_CAPCON_OVF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_CAPCON_EDGECON (RW) */
#define RBA_REG_QSPI3_CAPCON_EDGECON_POS                                   RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_CAPCON_EDGECON_LEN                                   RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_CAPCON_INS (RW) */
#define RBA_REG_QSPI3_CAPCON_INS_POS                                       RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI3_CAPCON_INS_LEN                                       RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI3_CAPCON_EN (RW) */
#define RBA_REG_QSPI3_CAPCON_EN_POS                                        RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI3_CAPCON_EN_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_CAPCON_CAPC (W) */
#define RBA_REG_QSPI3_CAPCON_CAPC_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_CAPCON_CAPC_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_CAPCON_CAPS (W) */
#define RBA_REG_QSPI3_CAPCON_CAPS_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI3_CAPCON_CAPS_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_CAPCON_CAPF (RH) */
#define RBA_REG_QSPI3_CAPCON_CAPF_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI3_CAPCON_CAPF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_CAPCON_CAPSEL (RW) */
#define RBA_REG_QSPI3_CAPCON_CAPSEL_POS                                    RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI3_CAPCON_CAPSEL_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_OCS_SUS (RW) */
#define RBA_REG_QSPI3_OCS_SUS_POS                                          RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI3_OCS_SUS_LEN                                          RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI3_OCS_SUS_P (W) */
#define RBA_REG_QSPI3_OCS_SUS_P_POS                                        RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_OCS_SUS_P_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_OCS_SUSSTA (RH) */
#define RBA_REG_QSPI3_OCS_SUSSTA_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI3_OCS_SUSSTA_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_KRSTCLR_CLR (W) */
#define RBA_REG_QSPI3_KRSTCLR_CLR_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_KRSTCLR_CLR_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_KRST1_RST (RWH) */
#define RBA_REG_QSPI3_KRST1_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_KRST1_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_KRST0_RST (RWH) */
#define RBA_REG_QSPI3_KRST0_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_KRST0_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_KRST0_RSTSTAT (RH) */
#define RBA_REG_QSPI3_KRST0_RSTSTAT_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI3_KRST0_RSTSTAT_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN0 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN0_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI3_ACCEN0_EN0_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN1 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN1_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI3_ACCEN0_EN1_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN2 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN2_POS                                       RBA_REG_QSPI_UL(2)
#define RBA_REG_QSPI3_ACCEN0_EN2_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN3 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN3_POS                                       RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI3_ACCEN0_EN3_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN4 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN4_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI3_ACCEN0_EN4_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN5 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN5_POS                                       RBA_REG_QSPI_UL(5)
#define RBA_REG_QSPI3_ACCEN0_EN5_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN6 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN6_POS                                       RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI3_ACCEN0_EN6_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN7 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN7_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI3_ACCEN0_EN7_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN8 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN8_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI3_ACCEN0_EN8_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN9 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN9_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI3_ACCEN0_EN9_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN10 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN10_POS                                      RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI3_ACCEN0_EN10_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN11 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN11_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI3_ACCEN0_EN11_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN12 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN12_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI3_ACCEN0_EN12_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN13 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN13_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI3_ACCEN0_EN13_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN14 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN14_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI3_ACCEN0_EN14_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN15 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN15_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI3_ACCEN0_EN15_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN16 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN16_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI3_ACCEN0_EN16_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN17 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN17_POS                                      RBA_REG_QSPI_UL(17)
#define RBA_REG_QSPI3_ACCEN0_EN17_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN18 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN18_POS                                      RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI3_ACCEN0_EN18_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN19 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN19_POS                                      RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI3_ACCEN0_EN19_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN20 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN20_POS                                      RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI3_ACCEN0_EN20_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN21 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN21_POS                                      RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI3_ACCEN0_EN21_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN22 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN22_POS                                      RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI3_ACCEN0_EN22_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN23 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN23_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI3_ACCEN0_EN23_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN24 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN24_POS                                      RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI3_ACCEN0_EN24_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN25 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN25_POS                                      RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI3_ACCEN0_EN25_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN26 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN26_POS                                      RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI3_ACCEN0_EN26_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN27 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN27_POS                                      RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI3_ACCEN0_EN27_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN28 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN28_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI3_ACCEN0_EN28_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN29 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN29_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI3_ACCEN0_EN29_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN30 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN30_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI3_ACCEN0_EN30_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI3_ACCEN0_EN31 (RW) */
#define RBA_REG_QSPI3_ACCEN0_EN31_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI3_ACCEN0_EN31_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_CLC_DISR (RW) */
#define RBA_REG_QSPI4_CLC_DISR_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_CLC_DISR_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_CLC_DISS (RH) */
#define RBA_REG_QSPI4_CLC_DISS_POS                                         RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI4_CLC_DISS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_CLC_EDIS (RW) */
#define RBA_REG_QSPI4_CLC_EDIS_POS                                         RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI4_CLC_EDIS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_PISEL_MRIS (RW) */
#define RBA_REG_QSPI4_PISEL_MRIS_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_PISEL_MRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_PISEL_SRIS (RW) */
#define RBA_REG_QSPI4_PISEL_SRIS_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI4_PISEL_SRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_PISEL_SCIS (RW) */
#define RBA_REG_QSPI4_PISEL_SCIS_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI4_PISEL_SCIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_PISEL_SLSIS (RW) */
#define RBA_REG_QSPI4_PISEL_SLSIS_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI4_PISEL_SLSIS_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_ID_MODREV (R) */
#define RBA_REG_QSPI4_ID_MODREV_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_ID_MODREV_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI4_ID_MODTYPE (R) */
#define RBA_REG_QSPI4_ID_MODTYPE_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI4_ID_MODTYPE_LEN                                       RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI4_ID_MODNUMBER (R) */
#define RBA_REG_QSPI4_ID_MODNUMBER_POS                                     RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_ID_MODNUMBER_LEN                                     RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI4_GLOBALCON_TQ (RW) */
#define RBA_REG_QSPI4_GLOBALCON_TQ_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_GLOBALCON_TQ_LEN                                     RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI4_GLOBALCON_SI (RW) */
#define RBA_REG_QSPI4_GLOBALCON_SI_POS                                     RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI4_GLOBALCON_SI_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_EXPECT (RW) */
#define RBA_REG_QSPI4_GLOBALCON_EXPECT_POS                                 RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_GLOBALCON_EXPECT_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI4_GLOBALCON_LB (RW) */
#define RBA_REG_QSPI4_GLOBALCON_LB_POS                                     RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI4_GLOBALCON_LB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_DEL0 (RW) */
#define RBA_REG_QSPI4_GLOBALCON_DEL0_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI4_GLOBALCON_DEL0_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_STROBE (RW) */
#define RBA_REG_QSPI4_GLOBALCON_STROBE_POS                                 RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_GLOBALCON_STROBE_LEN                                 RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI4_GLOBALCON_SRF (RW) */
#define RBA_REG_QSPI4_GLOBALCON_SRF_POS                                    RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI4_GLOBALCON_SRF_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_STIP (RW) */
#define RBA_REG_QSPI4_GLOBALCON_STIP_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI4_GLOBALCON_STIP_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_EN (RWH) */
#define RBA_REG_QSPI4_GLOBALCON_EN_POS                                     RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI4_GLOBALCON_EN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_MS (RW) */
#define RBA_REG_QSPI4_GLOBALCON_MS_POS                                     RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI4_GLOBALCON_MS_LEN                                     RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_GLOBALCON_AREN (RW) */
#define RBA_REG_QSPI4_GLOBALCON_AREN_POS                                   RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI4_GLOBALCON_AREN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON_RESETS (W) */
#define RBA_REG_QSPI4_GLOBALCON_RESETS_POS                                 RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_GLOBALCON_RESETS_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI4_GLOBALCON1_ERRORENS (RW) */
#define RBA_REG_QSPI4_GLOBALCON1_ERRORENS_POS                              RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_GLOBALCON1_ERRORENS_LEN                              RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI4_GLOBALCON1_TXEN (RW) */
#define RBA_REG_QSPI4_GLOBALCON1_TXEN_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI4_GLOBALCON1_TXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_RXEN (RW) */
#define RBA_REG_QSPI4_GLOBALCON1_RXEN_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_GLOBALCON1_RXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_PT1EN (RW) */
#define RBA_REG_QSPI4_GLOBALCON1_PT1EN_POS                                 RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI4_GLOBALCON1_PT1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_PT2EN (RW) */
#define RBA_REG_QSPI4_GLOBALCON1_PT2EN_POS                                 RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI4_GLOBALCON1_PT2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_USREN (RW) */
#define RBA_REG_QSPI4_GLOBALCON1_USREN_POS                                 RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI4_GLOBALCON1_USREN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_GLOBALCON1_TXFIFOINT (RW) */
#define RBA_REG_QSPI4_GLOBALCON1_TXFIFOINT_POS                             RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_GLOBALCON1_TXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_GLOBALCON1_RXFIFOINT (RW) */
#define RBA_REG_QSPI4_GLOBALCON1_RXFIFOINT_POS                             RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI4_GLOBALCON1_RXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_GLOBALCON1_PT1 (RW) */
#define RBA_REG_QSPI4_GLOBALCON1_PT1_POS                                   RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI4_GLOBALCON1_PT1_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_GLOBALCON1_PT2 (RW) */
#define RBA_REG_QSPI4_GLOBALCON1_PT2_POS                                   RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI4_GLOBALCON1_PT2_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_GLOBALCON1_TXFM (RW) */
#define RBA_REG_QSPI4_GLOBALCON1_TXFM_POS                                  RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI4_GLOBALCON1_TXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_GLOBALCON1_RXFM (RW) */
#define RBA_REG_QSPI4_GLOBALCON1_RXFM_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_GLOBALCON1_RXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_BACON_LAST (RH) */
#define RBA_REG_QSPI4_BACON_LAST_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_BACON_LAST_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACON_IPRE (RH) */
#define RBA_REG_QSPI4_BACON_IPRE_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI4_BACON_IPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACON_IDLE (RH) */
#define RBA_REG_QSPI4_BACON_IDLE_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI4_BACON_IDLE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACON_LPRE (RH) */
#define RBA_REG_QSPI4_BACON_LPRE_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI4_BACON_LPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACON_LEAD (RH) */
#define RBA_REG_QSPI4_BACON_LEAD_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_BACON_LEAD_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACON_TPRE (RH) */
#define RBA_REG_QSPI4_BACON_TPRE_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI4_BACON_TPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACON_TRAIL (RH) */
#define RBA_REG_QSPI4_BACON_TRAIL_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_BACON_TRAIL_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_BACON_PARTYP (RH) */
#define RBA_REG_QSPI4_BACON_PARTYP_POS                                     RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI4_BACON_PARTYP_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACON_UINT (RH) */
#define RBA_REG_QSPI4_BACON_UINT_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI4_BACON_UINT_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACON_MSB (RH) */
#define RBA_REG_QSPI4_BACON_MSB_POS                                        RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI4_BACON_MSB_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACON_BYTE (RH) */
#define RBA_REG_QSPI4_BACON_BYTE_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI4_BACON_BYTE_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_BACON_DL (RH) */
#define RBA_REG_QSPI4_BACON_DL_POS                                         RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI4_BACON_DL_LEN                                         RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI4_BACON_CS (RH) */
#define RBA_REG_QSPI4_BACON_CS_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_BACON_CS_LEN                                         RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI4_ECONx_Q (RW) */
#define RBA_REG_QSPI4_ECONx_Q_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_ECONx_Q_LEN                                          RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI4_ECONx_A (RW) */
#define RBA_REG_QSPI4_ECONx_A_POS                                          RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI4_ECONx_A_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_ECONx_B (RW) */
#define RBA_REG_QSPI4_ECONx_B_POS                                          RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI4_ECONx_B_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_ECONx_C (RW) */
#define RBA_REG_QSPI4_ECONx_C_POS                                          RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_ECONx_C_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_ECONx_CPH (RW) */
#define RBA_REG_QSPI4_ECONx_CPH_POS                                        RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI4_ECONx_CPH_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ECONx_CPOL (RW) */
#define RBA_REG_QSPI4_ECONx_CPOL_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI4_ECONx_CPOL_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ECONx_PAREN (RW) */
#define RBA_REG_QSPI4_ECONx_PAREN_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI4_ECONx_PAREN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_ERRORFLAGS (RWH) */
#define RBA_REG_QSPI4_STATUS_ERRORFLAGS_POS                                RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_STATUS_ERRORFLAGS_LEN                                RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI4_STATUS_TXF (RWH) */
#define RBA_REG_QSPI4_STATUS_TXF_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI4_STATUS_TXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_RXF (RWH) */
#define RBA_REG_QSPI4_STATUS_RXF_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_STATUS_RXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_PT1F (RWH) */
#define RBA_REG_QSPI4_STATUS_PT1F_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI4_STATUS_PT1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_PT2F (RWH) */
#define RBA_REG_QSPI4_STATUS_PT2F_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI4_STATUS_PT2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_USRF (RWH) */
#define RBA_REG_QSPI4_STATUS_USRF_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI4_STATUS_USRF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_TXFIFOLEVEL (RH) */
#define RBA_REG_QSPI4_STATUS_TXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_STATUS_TXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_STATUS_RXFIFOLEVEL (RH) */
#define RBA_REG_QSPI4_STATUS_RXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI4_STATUS_RXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI4_STATUS_SLAVESEL (RH) */
#define RBA_REG_QSPI4_STATUS_SLAVESEL_POS                                  RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI4_STATUS_SLAVESEL_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI4_STATUS_RPV (RH) */
#define RBA_REG_QSPI4_STATUS_RPV_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI4_STATUS_RPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_TPV (RH) */
#define RBA_REG_QSPI4_STATUS_TPV_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI4_STATUS_TPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS_PHASE (RH) */
#define RBA_REG_QSPI4_STATUS_PHASE_POS                                     RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_STATUS_PHASE_LEN                                     RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI4_STATUS1_BITCOUNT (R) */
#define RBA_REG_QSPI4_STATUS1_BITCOUNT_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_STATUS1_BITCOUNT_LEN                                 RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI4_STATUS1_BRDEN (RW) */
#define RBA_REG_QSPI4_STATUS1_BRDEN_POS                                    RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_STATUS1_BRDEN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS1_BRD (RWH) */
#define RBA_REG_QSPI4_STATUS1_BRD_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI4_STATUS1_BRD_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS1_SPDEN (RW) */
#define RBA_REG_QSPI4_STATUS1_SPDEN_POS                                    RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI4_STATUS1_SPDEN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_STATUS1_SPD (RWH) */
#define RBA_REG_QSPI4_STATUS1_SPD_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI4_STATUS1_SPD_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_SSOC_AOL (RW) */
#define RBA_REG_QSPI4_SSOC_AOL_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_SSOC_AOL_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI4_SSOC_OEN (RW) */
#define RBA_REG_QSPI4_SSOC_OEN_POS                                         RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_SSOC_OEN_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI4_FLAGSCLEAR_ERRORCLEARS (W) */
#define RBA_REG_QSPI4_FLAGSCLEAR_ERRORCLEARS_POS                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_FLAGSCLEAR_ERRORCLEARS_LEN                           RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI4_FLAGSCLEAR_TXC (W) */
#define RBA_REG_QSPI4_FLAGSCLEAR_TXC_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI4_FLAGSCLEAR_TXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_FLAGSCLEAR_RXC (W) */
#define RBA_REG_QSPI4_FLAGSCLEAR_RXC_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_FLAGSCLEAR_RXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_FLAGSCLEAR_PT1C (W) */
#define RBA_REG_QSPI4_FLAGSCLEAR_PT1C_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI4_FLAGSCLEAR_PT1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_FLAGSCLEAR_PT2C (W) */
#define RBA_REG_QSPI4_FLAGSCLEAR_PT2C_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI4_FLAGSCLEAR_PT2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_FLAGSCLEAR_HC1C (W) */
#define RBA_REG_QSPI4_FLAGSCLEAR_HC1C_POS                                  RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI4_FLAGSCLEAR_HC1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_FLAGSCLEAR_HC2C (W) */
#define RBA_REG_QSPI4_FLAGSCLEAR_HC2C_POS                                  RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI4_FLAGSCLEAR_HC2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_FLAGSCLEAR_USRC (W) */
#define RBA_REG_QSPI4_FLAGSCLEAR_USRC_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI4_FLAGSCLEAR_USRC_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_MIXENTRY_E (W) */
#define RBA_REG_QSPI4_MIXENTRY_E_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_MIXENTRY_E_LEN                                       RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_BACONENTRY_E (W) */
#define RBA_REG_QSPI4_BACONENTRY_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_BACONENTRY_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_DATAENTRY0_E (W) */
#define RBA_REG_QSPI4_DATAENTRY0_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_DATAENTRY0_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_DATAENTRY1_E (W) */
#define RBA_REG_QSPI4_DATAENTRY1_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_DATAENTRY1_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_DATAENTRY2_E (W) */
#define RBA_REG_QSPI4_DATAENTRY2_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_DATAENTRY2_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_DATAENTRY3_E (W) */
#define RBA_REG_QSPI4_DATAENTRY3_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_DATAENTRY3_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_DATAENTRY4_E (W) */
#define RBA_REG_QSPI4_DATAENTRY4_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_DATAENTRY4_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_DATAENTRY5_E (W) */
#define RBA_REG_QSPI4_DATAENTRY5_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_DATAENTRY5_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_DATAENTRY6_E (W) */
#define RBA_REG_QSPI4_DATAENTRY6_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_DATAENTRY6_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_DATAENTRY7_E (W) */
#define RBA_REG_QSPI4_DATAENTRY7_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_DATAENTRY7_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_RXEXIT_E (R) */
#define RBA_REG_QSPI4_RXEXIT_E_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_RXEXIT_E_LEN                                         RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_RXEXITD_E (R) */
#define RBA_REG_QSPI4_RXEXITD_E_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_RXEXITD_E_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI4_CAPCON_CAP (RH) */
#define RBA_REG_QSPI4_CAPCON_CAP_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_CAPCON_CAP_LEN                                       RBA_REG_QSPI_UL(15)

/* RBA_REG_QSPI4_CAPCON_OVF (RH) */
#define RBA_REG_QSPI4_CAPCON_OVF_POS                                       RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI4_CAPCON_OVF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_CAPCON_EDGECON (RW) */
#define RBA_REG_QSPI4_CAPCON_EDGECON_POS                                   RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_CAPCON_EDGECON_LEN                                   RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_CAPCON_INS (RW) */
#define RBA_REG_QSPI4_CAPCON_INS_POS                                       RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI4_CAPCON_INS_LEN                                       RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI4_CAPCON_EN (RW) */
#define RBA_REG_QSPI4_CAPCON_EN_POS                                        RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI4_CAPCON_EN_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_CAPCON_CAPC (W) */
#define RBA_REG_QSPI4_CAPCON_CAPC_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_CAPCON_CAPC_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_CAPCON_CAPS (W) */
#define RBA_REG_QSPI4_CAPCON_CAPS_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI4_CAPCON_CAPS_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_CAPCON_CAPF (RH) */
#define RBA_REG_QSPI4_CAPCON_CAPF_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI4_CAPCON_CAPF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_CAPCON_CAPSEL (RW) */
#define RBA_REG_QSPI4_CAPCON_CAPSEL_POS                                    RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI4_CAPCON_CAPSEL_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_OCS_SUS (RW) */
#define RBA_REG_QSPI4_OCS_SUS_POS                                          RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI4_OCS_SUS_LEN                                          RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI4_OCS_SUS_P (W) */
#define RBA_REG_QSPI4_OCS_SUS_P_POS                                        RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_OCS_SUS_P_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_OCS_SUSSTA (RH) */
#define RBA_REG_QSPI4_OCS_SUSSTA_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI4_OCS_SUSSTA_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_KRSTCLR_CLR (W) */
#define RBA_REG_QSPI4_KRSTCLR_CLR_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_KRSTCLR_CLR_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_KRST1_RST (RWH) */
#define RBA_REG_QSPI4_KRST1_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_KRST1_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_KRST0_RST (RWH) */
#define RBA_REG_QSPI4_KRST0_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_KRST0_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_KRST0_RSTSTAT (RH) */
#define RBA_REG_QSPI4_KRST0_RSTSTAT_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI4_KRST0_RSTSTAT_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN0 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN0_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI4_ACCEN0_EN0_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN1 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN1_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI4_ACCEN0_EN1_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN2 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN2_POS                                       RBA_REG_QSPI_UL(2)
#define RBA_REG_QSPI4_ACCEN0_EN2_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN3 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN3_POS                                       RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI4_ACCEN0_EN3_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN4 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN4_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI4_ACCEN0_EN4_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN5 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN5_POS                                       RBA_REG_QSPI_UL(5)
#define RBA_REG_QSPI4_ACCEN0_EN5_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN6 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN6_POS                                       RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI4_ACCEN0_EN6_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN7 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN7_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI4_ACCEN0_EN7_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN8 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN8_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI4_ACCEN0_EN8_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN9 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN9_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI4_ACCEN0_EN9_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN10 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN10_POS                                      RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI4_ACCEN0_EN10_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN11 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN11_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI4_ACCEN0_EN11_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN12 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN12_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI4_ACCEN0_EN12_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN13 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN13_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI4_ACCEN0_EN13_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN14 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN14_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI4_ACCEN0_EN14_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN15 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN15_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI4_ACCEN0_EN15_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN16 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN16_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI4_ACCEN0_EN16_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN17 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN17_POS                                      RBA_REG_QSPI_UL(17)
#define RBA_REG_QSPI4_ACCEN0_EN17_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN18 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN18_POS                                      RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI4_ACCEN0_EN18_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN19 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN19_POS                                      RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI4_ACCEN0_EN19_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN20 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN20_POS                                      RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI4_ACCEN0_EN20_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN21 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN21_POS                                      RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI4_ACCEN0_EN21_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN22 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN22_POS                                      RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI4_ACCEN0_EN22_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN23 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN23_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI4_ACCEN0_EN23_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN24 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN24_POS                                      RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI4_ACCEN0_EN24_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN25 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN25_POS                                      RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI4_ACCEN0_EN25_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN26 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN26_POS                                      RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI4_ACCEN0_EN26_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN27 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN27_POS                                      RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI4_ACCEN0_EN27_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN28 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN28_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI4_ACCEN0_EN28_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN29 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN29_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI4_ACCEN0_EN29_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN30 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN30_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI4_ACCEN0_EN30_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI4_ACCEN0_EN31 (RW) */
#define RBA_REG_QSPI4_ACCEN0_EN31_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI4_ACCEN0_EN31_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_CLC_DISR (RW) */
#define RBA_REG_QSPI5_CLC_DISR_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_CLC_DISR_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_CLC_DISS (RH) */
#define RBA_REG_QSPI5_CLC_DISS_POS                                         RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI5_CLC_DISS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_CLC_EDIS (RW) */
#define RBA_REG_QSPI5_CLC_EDIS_POS                                         RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI5_CLC_EDIS_LEN                                         RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_PISEL_MRIS (RW) */
#define RBA_REG_QSPI5_PISEL_MRIS_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_PISEL_MRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_PISEL_SRIS (RW) */
#define RBA_REG_QSPI5_PISEL_SRIS_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI5_PISEL_SRIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_PISEL_SCIS (RW) */
#define RBA_REG_QSPI5_PISEL_SCIS_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI5_PISEL_SCIS_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_PISEL_SLSIS (RW) */
#define RBA_REG_QSPI5_PISEL_SLSIS_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI5_PISEL_SLSIS_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_ID_MODREV (R) */
#define RBA_REG_QSPI5_ID_MODREV_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_ID_MODREV_LEN                                        RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI5_ID_MODTYPE (R) */
#define RBA_REG_QSPI5_ID_MODTYPE_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI5_ID_MODTYPE_LEN                                       RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI5_ID_MODNUMBER (R) */
#define RBA_REG_QSPI5_ID_MODNUMBER_POS                                     RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI5_ID_MODNUMBER_LEN                                     RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI5_GLOBALCON_TQ (RW) */
#define RBA_REG_QSPI5_GLOBALCON_TQ_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_GLOBALCON_TQ_LEN                                     RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI5_GLOBALCON_SI (RW) */
#define RBA_REG_QSPI5_GLOBALCON_SI_POS                                     RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI5_GLOBALCON_SI_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_GLOBALCON_EXPECT (RW) */
#define RBA_REG_QSPI5_GLOBALCON_EXPECT_POS                                 RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI5_GLOBALCON_EXPECT_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI5_GLOBALCON_LB (RW) */
#define RBA_REG_QSPI5_GLOBALCON_LB_POS                                     RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI5_GLOBALCON_LB_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_GLOBALCON_DEL0 (RW) */
#define RBA_REG_QSPI5_GLOBALCON_DEL0_POS                                   RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI5_GLOBALCON_DEL0_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_GLOBALCON_STROBE (RW) */
#define RBA_REG_QSPI5_GLOBALCON_STROBE_POS                                 RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI5_GLOBALCON_STROBE_LEN                                 RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI5_GLOBALCON_SRF (RW) */
#define RBA_REG_QSPI5_GLOBALCON_SRF_POS                                    RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI5_GLOBALCON_SRF_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_GLOBALCON_STIP (RW) */
#define RBA_REG_QSPI5_GLOBALCON_STIP_POS                                   RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI5_GLOBALCON_STIP_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_GLOBALCON_EN (RWH) */
#define RBA_REG_QSPI5_GLOBALCON_EN_POS                                     RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI5_GLOBALCON_EN_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_GLOBALCON_MS (RW) */
#define RBA_REG_QSPI5_GLOBALCON_MS_POS                                     RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI5_GLOBALCON_MS_LEN                                     RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI5_GLOBALCON_AREN (RW) */
#define RBA_REG_QSPI5_GLOBALCON_AREN_POS                                   RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI5_GLOBALCON_AREN_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_GLOBALCON_RESETS (W) */
#define RBA_REG_QSPI5_GLOBALCON_RESETS_POS                                 RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI5_GLOBALCON_RESETS_LEN                                 RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI5_GLOBALCON1_ERRORENS (RW) */
#define RBA_REG_QSPI5_GLOBALCON1_ERRORENS_POS                              RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_GLOBALCON1_ERRORENS_LEN                              RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI5_GLOBALCON1_TXEN (RW) */
#define RBA_REG_QSPI5_GLOBALCON1_TXEN_POS                                  RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI5_GLOBALCON1_TXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_GLOBALCON1_RXEN (RW) */
#define RBA_REG_QSPI5_GLOBALCON1_RXEN_POS                                  RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI5_GLOBALCON1_RXEN_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_GLOBALCON1_PT1EN (RW) */
#define RBA_REG_QSPI5_GLOBALCON1_PT1EN_POS                                 RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI5_GLOBALCON1_PT1EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_GLOBALCON1_PT2EN (RW) */
#define RBA_REG_QSPI5_GLOBALCON1_PT2EN_POS                                 RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI5_GLOBALCON1_PT2EN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_GLOBALCON1_USREN (RW) */
#define RBA_REG_QSPI5_GLOBALCON1_USREN_POS                                 RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI5_GLOBALCON1_USREN_LEN                                 RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_GLOBALCON1_TXFIFOINT (RW) */
#define RBA_REG_QSPI5_GLOBALCON1_TXFIFOINT_POS                             RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI5_GLOBALCON1_TXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI5_GLOBALCON1_RXFIFOINT (RW) */
#define RBA_REG_QSPI5_GLOBALCON1_RXFIFOINT_POS                             RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI5_GLOBALCON1_RXFIFOINT_LEN                             RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI5_GLOBALCON1_PT1 (RW) */
#define RBA_REG_QSPI5_GLOBALCON1_PT1_POS                                   RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI5_GLOBALCON1_PT1_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_GLOBALCON1_PT2 (RW) */
#define RBA_REG_QSPI5_GLOBALCON1_PT2_POS                                   RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI5_GLOBALCON1_PT2_LEN                                   RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_GLOBALCON1_TXFM (RW) */
#define RBA_REG_QSPI5_GLOBALCON1_TXFM_POS                                  RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI5_GLOBALCON1_TXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI5_GLOBALCON1_RXFM (RW) */
#define RBA_REG_QSPI5_GLOBALCON1_RXFM_POS                                  RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI5_GLOBALCON1_RXFM_LEN                                  RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI5_BACON_LAST (RH) */
#define RBA_REG_QSPI5_BACON_LAST_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_BACON_LAST_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_BACON_IPRE (RH) */
#define RBA_REG_QSPI5_BACON_IPRE_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI5_BACON_IPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_BACON_IDLE (RH) */
#define RBA_REG_QSPI5_BACON_IDLE_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI5_BACON_IDLE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_BACON_LPRE (RH) */
#define RBA_REG_QSPI5_BACON_LPRE_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI5_BACON_LPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_BACON_LEAD (RH) */
#define RBA_REG_QSPI5_BACON_LEAD_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI5_BACON_LEAD_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_BACON_TPRE (RH) */
#define RBA_REG_QSPI5_BACON_TPRE_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI5_BACON_TPRE_LEN                                       RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_BACON_TRAIL (RH) */
#define RBA_REG_QSPI5_BACON_TRAIL_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI5_BACON_TRAIL_LEN                                      RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_BACON_PARTYP (RH) */
#define RBA_REG_QSPI5_BACON_PARTYP_POS                                     RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI5_BACON_PARTYP_LEN                                     RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_BACON_UINT (RH) */
#define RBA_REG_QSPI5_BACON_UINT_POS                                       RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI5_BACON_UINT_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_BACON_MSB (RH) */
#define RBA_REG_QSPI5_BACON_MSB_POS                                        RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI5_BACON_MSB_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_BACON_BYTE (RH) */
#define RBA_REG_QSPI5_BACON_BYTE_POS                                       RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI5_BACON_BYTE_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_BACON_DL (RH) */
#define RBA_REG_QSPI5_BACON_DL_POS                                         RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI5_BACON_DL_LEN                                         RBA_REG_QSPI_UL(5)

/* RBA_REG_QSPI5_BACON_CS (RH) */
#define RBA_REG_QSPI5_BACON_CS_POS                                         RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI5_BACON_CS_LEN                                         RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI5_ECONx_Q (RW) */
#define RBA_REG_QSPI5_ECONx_Q_POS                                          RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_ECONx_Q_LEN                                          RBA_REG_QSPI_UL(6)

/* RBA_REG_QSPI5_ECONx_A (RW) */
#define RBA_REG_QSPI5_ECONx_A_POS                                          RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI5_ECONx_A_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI5_ECONx_B (RW) */
#define RBA_REG_QSPI5_ECONx_B_POS                                          RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI5_ECONx_B_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI5_ECONx_C (RW) */
#define RBA_REG_QSPI5_ECONx_C_POS                                          RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI5_ECONx_C_LEN                                          RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI5_ECONx_CPH (RW) */
#define RBA_REG_QSPI5_ECONx_CPH_POS                                        RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI5_ECONx_CPH_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ECONx_CPOL (RW) */
#define RBA_REG_QSPI5_ECONx_CPOL_POS                                       RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI5_ECONx_CPOL_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ECONx_PAREN (RW) */
#define RBA_REG_QSPI5_ECONx_PAREN_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI5_ECONx_PAREN_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_STATUS_ERRORFLAGS (RWH) */
#define RBA_REG_QSPI5_STATUS_ERRORFLAGS_POS                                RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_STATUS_ERRORFLAGS_LEN                                RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI5_STATUS_TXF (RWH) */
#define RBA_REG_QSPI5_STATUS_TXF_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI5_STATUS_TXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_STATUS_RXF (RWH) */
#define RBA_REG_QSPI5_STATUS_RXF_POS                                       RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI5_STATUS_RXF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_STATUS_PT1F (RWH) */
#define RBA_REG_QSPI5_STATUS_PT1F_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI5_STATUS_PT1F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_STATUS_PT2F (RWH) */
#define RBA_REG_QSPI5_STATUS_PT2F_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI5_STATUS_PT2F_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_STATUS_USRF (RWH) */
#define RBA_REG_QSPI5_STATUS_USRF_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI5_STATUS_USRF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_STATUS_TXFIFOLEVEL (RH) */
#define RBA_REG_QSPI5_STATUS_TXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI5_STATUS_TXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_STATUS_RXFIFOLEVEL (RH) */
#define RBA_REG_QSPI5_STATUS_RXFIFOLEVEL_POS                               RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI5_STATUS_RXFIFOLEVEL_LEN                               RBA_REG_QSPI_UL(3)

/* RBA_REG_QSPI5_STATUS_SLAVESEL (RH) */
#define RBA_REG_QSPI5_STATUS_SLAVESEL_POS                                  RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI5_STATUS_SLAVESEL_LEN                                  RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI5_STATUS_RPV (RH) */
#define RBA_REG_QSPI5_STATUS_RPV_POS                                       RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI5_STATUS_RPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_STATUS_TPV (RH) */
#define RBA_REG_QSPI5_STATUS_TPV_POS                                       RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI5_STATUS_TPV_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_STATUS_PHASE (RH) */
#define RBA_REG_QSPI5_STATUS_PHASE_POS                                     RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI5_STATUS_PHASE_LEN                                     RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI5_STATUS1_BITCOUNT (R) */
#define RBA_REG_QSPI5_STATUS1_BITCOUNT_POS                                 RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_STATUS1_BITCOUNT_LEN                                 RBA_REG_QSPI_UL(8)

/* RBA_REG_QSPI5_STATUS1_BRDEN (RW) */
#define RBA_REG_QSPI5_STATUS1_BRDEN_POS                                    RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI5_STATUS1_BRDEN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_STATUS1_BRD (RWH) */
#define RBA_REG_QSPI5_STATUS1_BRD_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI5_STATUS1_BRD_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_STATUS1_SPDEN (RW) */
#define RBA_REG_QSPI5_STATUS1_SPDEN_POS                                    RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI5_STATUS1_SPDEN_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_STATUS1_SPD (RWH) */
#define RBA_REG_QSPI5_STATUS1_SPD_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI5_STATUS1_SPD_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_SSOC_AOL (RW) */
#define RBA_REG_QSPI5_SSOC_AOL_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_SSOC_AOL_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI5_SSOC_OEN (RW) */
#define RBA_REG_QSPI5_SSOC_OEN_POS                                         RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI5_SSOC_OEN_LEN                                         RBA_REG_QSPI_UL(16)

/* RBA_REG_QSPI5_FLAGSCLEAR_ERRORCLEARS (W) */
#define RBA_REG_QSPI5_FLAGSCLEAR_ERRORCLEARS_POS                           RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_FLAGSCLEAR_ERRORCLEARS_LEN                           RBA_REG_QSPI_UL(9)

/* RBA_REG_QSPI5_FLAGSCLEAR_TXC (W) */
#define RBA_REG_QSPI5_FLAGSCLEAR_TXC_POS                                   RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI5_FLAGSCLEAR_TXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_FLAGSCLEAR_RXC (W) */
#define RBA_REG_QSPI5_FLAGSCLEAR_RXC_POS                                   RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI5_FLAGSCLEAR_RXC_LEN                                   RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_FLAGSCLEAR_PT1C (W) */
#define RBA_REG_QSPI5_FLAGSCLEAR_PT1C_POS                                  RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI5_FLAGSCLEAR_PT1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_FLAGSCLEAR_PT2C (W) */
#define RBA_REG_QSPI5_FLAGSCLEAR_PT2C_POS                                  RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI5_FLAGSCLEAR_PT2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_FLAGSCLEAR_HC1C (W) */
#define RBA_REG_QSPI5_FLAGSCLEAR_HC1C_POS                                  RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI5_FLAGSCLEAR_HC1C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_FLAGSCLEAR_HC2C (W) */
#define RBA_REG_QSPI5_FLAGSCLEAR_HC2C_POS                                  RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI5_FLAGSCLEAR_HC2C_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_FLAGSCLEAR_USRC (W) */
#define RBA_REG_QSPI5_FLAGSCLEAR_USRC_POS                                  RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI5_FLAGSCLEAR_USRC_LEN                                  RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_MIXENTRY_E (W) */
#define RBA_REG_QSPI5_MIXENTRY_E_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_MIXENTRY_E_LEN                                       RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI5_BACONENTRY_E (W) */
#define RBA_REG_QSPI5_BACONENTRY_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_BACONENTRY_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI5_DATAENTRY0_E (W) */
#define RBA_REG_QSPI5_DATAENTRY0_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_DATAENTRY0_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI5_DATAENTRY1_E (W) */
#define RBA_REG_QSPI5_DATAENTRY1_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_DATAENTRY1_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI5_DATAENTRY2_E (W) */
#define RBA_REG_QSPI5_DATAENTRY2_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_DATAENTRY2_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI5_DATAENTRY3_E (W) */
#define RBA_REG_QSPI5_DATAENTRY3_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_DATAENTRY3_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI5_DATAENTRY4_E (W) */
#define RBA_REG_QSPI5_DATAENTRY4_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_DATAENTRY4_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI5_DATAENTRY5_E (W) */
#define RBA_REG_QSPI5_DATAENTRY5_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_DATAENTRY5_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI5_DATAENTRY6_E (W) */
#define RBA_REG_QSPI5_DATAENTRY6_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_DATAENTRY6_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI5_DATAENTRY7_E (W) */
#define RBA_REG_QSPI5_DATAENTRY7_E_POS                                     RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_DATAENTRY7_E_LEN                                     RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI5_RXEXIT_E (R) */
#define RBA_REG_QSPI5_RXEXIT_E_POS                                         RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_RXEXIT_E_LEN                                         RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI5_RXEXITD_E (R) */
#define RBA_REG_QSPI5_RXEXITD_E_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_RXEXITD_E_LEN                                        RBA_REG_QSPI_UL(32)

/* RBA_REG_QSPI5_CAPCON_CAP (RH) */
#define RBA_REG_QSPI5_CAPCON_CAP_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_CAPCON_CAP_LEN                                       RBA_REG_QSPI_UL(15)

/* RBA_REG_QSPI5_CAPCON_OVF (RH) */
#define RBA_REG_QSPI5_CAPCON_OVF_POS                                       RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI5_CAPCON_OVF_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_CAPCON_EDGECON (RW) */
#define RBA_REG_QSPI5_CAPCON_EDGECON_POS                                   RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI5_CAPCON_EDGECON_LEN                                   RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI5_CAPCON_INS (RW) */
#define RBA_REG_QSPI5_CAPCON_INS_POS                                       RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI5_CAPCON_INS_LEN                                       RBA_REG_QSPI_UL(2)

/* RBA_REG_QSPI5_CAPCON_EN (RW) */
#define RBA_REG_QSPI5_CAPCON_EN_POS                                        RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI5_CAPCON_EN_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_CAPCON_CAPC (W) */
#define RBA_REG_QSPI5_CAPCON_CAPC_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI5_CAPCON_CAPC_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_CAPCON_CAPS (W) */
#define RBA_REG_QSPI5_CAPCON_CAPS_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI5_CAPCON_CAPS_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_CAPCON_CAPF (RH) */
#define RBA_REG_QSPI5_CAPCON_CAPF_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI5_CAPCON_CAPF_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_CAPCON_CAPSEL (RW) */
#define RBA_REG_QSPI5_CAPCON_CAPSEL_POS                                    RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI5_CAPCON_CAPSEL_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_OCS_SUS (RW) */
#define RBA_REG_QSPI5_OCS_SUS_POS                                          RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI5_OCS_SUS_LEN                                          RBA_REG_QSPI_UL(4)

/* RBA_REG_QSPI5_OCS_SUS_P (W) */
#define RBA_REG_QSPI5_OCS_SUS_P_POS                                        RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI5_OCS_SUS_P_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_OCS_SUSSTA (RH) */
#define RBA_REG_QSPI5_OCS_SUSSTA_POS                                       RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI5_OCS_SUSSTA_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_KRSTCLR_CLR (W) */
#define RBA_REG_QSPI5_KRSTCLR_CLR_POS                                      RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_KRSTCLR_CLR_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_KRST1_RST (RWH) */
#define RBA_REG_QSPI5_KRST1_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_KRST1_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_KRST0_RST (RWH) */
#define RBA_REG_QSPI5_KRST0_RST_POS                                        RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_KRST0_RST_LEN                                        RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_KRST0_RSTSTAT (RH) */
#define RBA_REG_QSPI5_KRST0_RSTSTAT_POS                                    RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI5_KRST0_RSTSTAT_LEN                                    RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN0 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN0_POS                                       RBA_REG_QSPI_UL(0)
#define RBA_REG_QSPI5_ACCEN0_EN0_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN1 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN1_POS                                       RBA_REG_QSPI_UL(1)
#define RBA_REG_QSPI5_ACCEN0_EN1_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN2 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN2_POS                                       RBA_REG_QSPI_UL(2)
#define RBA_REG_QSPI5_ACCEN0_EN2_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN3 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN3_POS                                       RBA_REG_QSPI_UL(3)
#define RBA_REG_QSPI5_ACCEN0_EN3_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN4 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN4_POS                                       RBA_REG_QSPI_UL(4)
#define RBA_REG_QSPI5_ACCEN0_EN4_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN5 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN5_POS                                       RBA_REG_QSPI_UL(5)
#define RBA_REG_QSPI5_ACCEN0_EN5_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN6 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN6_POS                                       RBA_REG_QSPI_UL(6)
#define RBA_REG_QSPI5_ACCEN0_EN6_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN7 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN7_POS                                       RBA_REG_QSPI_UL(7)
#define RBA_REG_QSPI5_ACCEN0_EN7_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN8 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN8_POS                                       RBA_REG_QSPI_UL(8)
#define RBA_REG_QSPI5_ACCEN0_EN8_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN9 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN9_POS                                       RBA_REG_QSPI_UL(9)
#define RBA_REG_QSPI5_ACCEN0_EN9_LEN                                       RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN10 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN10_POS                                      RBA_REG_QSPI_UL(10)
#define RBA_REG_QSPI5_ACCEN0_EN10_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN11 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN11_POS                                      RBA_REG_QSPI_UL(11)
#define RBA_REG_QSPI5_ACCEN0_EN11_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN12 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN12_POS                                      RBA_REG_QSPI_UL(12)
#define RBA_REG_QSPI5_ACCEN0_EN12_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN13 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN13_POS                                      RBA_REG_QSPI_UL(13)
#define RBA_REG_QSPI5_ACCEN0_EN13_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN14 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN14_POS                                      RBA_REG_QSPI_UL(14)
#define RBA_REG_QSPI5_ACCEN0_EN14_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN15 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN15_POS                                      RBA_REG_QSPI_UL(15)
#define RBA_REG_QSPI5_ACCEN0_EN15_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN16 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN16_POS                                      RBA_REG_QSPI_UL(16)
#define RBA_REG_QSPI5_ACCEN0_EN16_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN17 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN17_POS                                      RBA_REG_QSPI_UL(17)
#define RBA_REG_QSPI5_ACCEN0_EN17_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN18 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN18_POS                                      RBA_REG_QSPI_UL(18)
#define RBA_REG_QSPI5_ACCEN0_EN18_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN19 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN19_POS                                      RBA_REG_QSPI_UL(19)
#define RBA_REG_QSPI5_ACCEN0_EN19_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN20 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN20_POS                                      RBA_REG_QSPI_UL(20)
#define RBA_REG_QSPI5_ACCEN0_EN20_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN21 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN21_POS                                      RBA_REG_QSPI_UL(21)
#define RBA_REG_QSPI5_ACCEN0_EN21_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN22 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN22_POS                                      RBA_REG_QSPI_UL(22)
#define RBA_REG_QSPI5_ACCEN0_EN22_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN23 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN23_POS                                      RBA_REG_QSPI_UL(23)
#define RBA_REG_QSPI5_ACCEN0_EN23_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN24 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN24_POS                                      RBA_REG_QSPI_UL(24)
#define RBA_REG_QSPI5_ACCEN0_EN24_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN25 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN25_POS                                      RBA_REG_QSPI_UL(25)
#define RBA_REG_QSPI5_ACCEN0_EN25_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN26 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN26_POS                                      RBA_REG_QSPI_UL(26)
#define RBA_REG_QSPI5_ACCEN0_EN26_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN27 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN27_POS                                      RBA_REG_QSPI_UL(27)
#define RBA_REG_QSPI5_ACCEN0_EN27_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN28 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN28_POS                                      RBA_REG_QSPI_UL(28)
#define RBA_REG_QSPI5_ACCEN0_EN28_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN29 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN29_POS                                      RBA_REG_QSPI_UL(29)
#define RBA_REG_QSPI5_ACCEN0_EN29_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN30 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN30_POS                                      RBA_REG_QSPI_UL(30)
#define RBA_REG_QSPI5_ACCEN0_EN30_LEN                                      RBA_REG_QSPI_UL(1)

/* RBA_REG_QSPI5_ACCEN0_EN31 (RW) */
#define RBA_REG_QSPI5_ACCEN0_EN31_POS                                      RBA_REG_QSPI_UL(31)
#define RBA_REG_QSPI5_ACCEN0_EN31_LEN                                      RBA_REG_QSPI_UL(1)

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
