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

#ifndef RBA_FR_ST_DEV3PLUS_C1_H
#define RBA_FR_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_FR_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module FR on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint16 MBCCSR;
    volatile uint16 MBCCFR;
    volatile uint16 MBFIDR;
    volatile uint16 MBIDXR;
} rba_Reg_Fr_Channel_tst;

typedef struct
{
    volatile uint16 MVR;                                             //[0xFBE50000] : Module Version Register
    volatile uint16 MCR;                                             //[0xFBE50002] : Module Configuration Register
    volatile uint16 SYMBADHR;                                        //[0xFBE50004] : System Memory Base Address High Register
    volatile uint16 SYMBADLR;                                        //[0xFBE50006] : System Memory Base Address Low Register
    volatile uint16 STBSCR;                                          //[0xFBE50008] : Strobe Signal Control Register
    volatile uint16 RESERVED0[1];                                    //[0xFBE5000A...0xFBE5000B] : reserved space
    volatile uint16 MBDSR;                                           //[0xFBE5000C] : Message Buffer Data Size Register
    volatile uint16 MBSSUTR;                                         //[0xFBE5000E] : Message Buffer Segment Size and Utilization Register
    volatile uint16 PEDRAR;                                          //[0xFBE50010] : PE DRAM Access Register
    volatile uint16 PEDRDR;                                          //[0xFBE50012] : PE DRAM Data Register
    volatile uint16 POCR;                                            //[0xFBE50014] : Protocol Operation Control Register
    volatile uint16 GIFER;                                           //[0xFBE50016] : Global Interrupt Flag and Enable Register
    volatile uint16 PIFR[2];                                         //[0xFBE50018...0xFBE5001A] : Protocol Interrupt Flag Register 0
    volatile uint16 PIER[2];                                         //[0xFBE5001C...0xFBE5001E] : Protocol Interrupt Enable Register 0
    volatile uint16 CHIERFR;                                         //[0xFBE50020] : CHI Error Flag Register
    volatile uint16 MBIVEC;                                          //[0xFBE50022] : Message Buffer Interrupt Vector Register
    volatile uint16 CASERCR;                                         //[0xFBE50024] : Channel A Status Error Counter Register
    volatile uint16 CBSERCR;                                         //[0xFBE50026] : Channel B Status Error Counter Register
    volatile uint16 PSR[4];                                          //[0xFBE50028...0xFBE5002E] : Protocol Status Register 0
    volatile uint16 MTCTR;                                           //[0xFBE50030] : Macrotick Counter Register
    volatile uint16 CYCTR;                                           //[0xFBE50032] : Cycle Counter Register
    volatile uint16 SLTCTAR;                                         //[0xFBE50034] : Slot Counter Channel A Register
    volatile uint16 SLTCTBR;                                         //[0xFBE50036] : Slot Counter Channel B Register
    volatile uint16 RTCORVR;                                         //[0xFBE50038] : Rate Correction Value Register
    volatile uint16 OFCORVR;                                         //[0xFBE5003A] : Offset Correction Value Register
    volatile uint16 CIFR;                                            //[0xFBE5003C] : Combined Interrupt Flag Register
    volatile uint16 SYMATOR;                                         //[0xFBE5003E] : System Memory Access Time-Out Register
    volatile uint16 SFCNTR;                                          //[0xFBE50040] : Sync Frame Counter Register
    volatile uint16 SFTOR;                                           //[0xFBE50042] : Sync Frame Table Offset Register
    volatile uint16 SFTCCSR;                                         //[0xFBE50044] : Sync Frame Table Configuration, Control, Status Register
    volatile uint16 SFIDRFR;                                         //[0xFBE50046] : Sync Frame ID Rejection Filter Register
    volatile uint16 SFIDAFVR;                                        //[0xFBE50048] : Sync Frame ID Acceptance Filter Value Register
    volatile uint16 SFIDAFMR;                                        //[0xFBE5004A] : Sync Frame ID Acceptance Filter Mask Register
    volatile uint16 NMVR[6];                                         //[0xFBE5004C...0xFBE50056] : Network Management Vector Register
    volatile uint16 NMVLR;                                           //[0xFBE50058] : Network Management Vector Length Register
    volatile uint16 TICCR;                                           //[0xFBE5005A] : Timer Configuration and Control Register
    volatile uint16 TI1CYSR;                                         //[0xFBE5005C] : Timer 1 Cycle Set Register
    volatile uint16 TI1MTOR;                                         //[0xFBE5005E] : Timer 1 Macrotick Offset Register
    volatile uint16 TI2CR0_REL;                                      //[0xFBE50060] : Timer 2 Configuration Register 0 (Relative Timer Configuration)
    volatile uint16 TI2CR1_REL;                                      //[0xFBE50062] : Timer 2 Configuration Register 1 (Relative Timer Configuration)
    volatile uint16 SSSR;                                            //[0xFBE50064] : Slot Status Selection Register
    volatile uint16 SSCCR;                                           //[0xFBE50066] : Slot Status Counter Condition Register
    volatile uint16 SSR[8];                                          //[0xFBE50068...0xFBE50076] : Slot Status Register
    volatile uint16 SSCR[4];                                         //[0xFBE50078...0xFBE5007E] : Slot Status Counter Register
    volatile uint16 MTSACFR;                                         //[0xFBE50080] : MTS A Configuration Register
    volatile uint16 MTSBCFR;                                         //[0xFBE50082] : MTS B Configuration Register
    volatile uint16 RSBIR;                                           //[0xFBE50084] : Receive Shadow Buffer Index Register
    volatile uint16 RFWMSR;                                          //[0xFBE50086] : Receive FIFO Watermark and Selection Register
    volatile uint16 RFSIR;                                           //[0xFBE50088] : Receive FIFO Start Index Register
    volatile uint16 RFDSR;                                           //[0xFBE5008A] : Receive FIFO Depth and Size Register
    volatile uint16 RFARIR;                                          //[0xFBE5008C] : Receive FIFO A Read Index Register
    volatile uint16 RFBRIR;                                          //[0xFBE5008E] : Receive FIFO B Read Index Register
    volatile uint16 RFMIDAFVR;                                       //[0xFBE50090] : Receive FIFO Message ID Acceptance Filter Value Register
    volatile uint16 RFMIDAFMR;                                       //[0xFBE50092] : Receive FIFO Message ID Acceptance Filter Mask Register
    volatile uint16 RFFIDRFVR;                                       //[0xFBE50094] : Receive FIFO Frame ID Rejection Filter Value Register
    volatile uint16 RFFIDRFMR;                                       //[0xFBE50096] : Receive FIFO Frame ID Rejection Filter Mask Register
    volatile uint16 RFRFCFR;                                         //[0xFBE50098] : Receive FIFO Range Filter Configuration Register
    volatile uint16 RFRFCTR;                                         //[0xFBE5009A] : Receive FIFO Range Filter Control Register
    volatile uint16 LDTXSLAR;                                        //[0xFBE5009C] : Last Dynamic Transmit Slot Channel A Register
    volatile uint16 LDTXSLBR;                                        //[0xFBE5009E] : Last Dynamic Transmit Slot Channel B Register
    volatile uint16 PCR[31];                                         //[0xFBE500A0...0xFBE500DC] : Protocol Configuration Register 0
    volatile uint16 STPWR;                                           //[0xFBE500DE] : StopWatch Count Register
    volatile uint16 RESERVED1[1];                                    //[0xFBE500E0...0xFBE500E1] : reserved space
    volatile uint16 PEOER;                                           //[0xFBE500E2] : Protocol Event Output Enable and StopWatch Control Register
    volatile uint16 RESERVED2[1];                                    //[0xFBE500E4...0xFBE500E5] : reserved space
    volatile uint16 RFSDOR;                                          //[0xFBE500E6] : Receive FIFO Start Data Offset Register
    volatile uint16 RFSYMBADHR;                                      //[0xFBE500E8] : Receive FIFO System Memory Base Address High Register
    volatile uint16 RFSYMBADLR;                                      //[0xFBE500EA] : Receive FIFO System Memory Base Address Low Register
    volatile uint16 RFPTR;                                           //[0xFBE500EC] : Receive FIFO Periodic Timer Register
    volatile uint16 RFFLPCR;                                         //[0xFBE500EE] : Receive FIFO Fill Level and POP Count Register
    volatile uint16 EEIFER;                                          //[0xFBE500F0] : ECC Error Interrupt Flag and Enable Register
    volatile uint16 EERICR;                                          //[0xFBE500F2] : ECC Error Report and Injection Control Register
    volatile uint16 EERAR;                                           //[0xFBE500F4] : ECC Error Report Address Register
    volatile uint16 EERDR;                                           //[0xFBE500F6] : ECC Error Report Data Register
    volatile uint16 EERCR;                                           //[0xFBE500F8] : ECC Error Report Code Register
    volatile uint16 EEIAR;                                           //[0xFBE500FA] : ECC Error Injection Address Register
    volatile uint16 EEIDR;                                           //[0xFBE500FC] : ECC Error Injection Data Register
    volatile uint16 EEICR;                                           //[0xFBE500FE] : ECC Error Injection Code Register
    volatile uint16 RESERVED3[896];                                  //[0xFBE50100...0xFBE507FF] : reserved space
    rba_Reg_Fr_Channel_tst         CHANNEL[128];
    volatile uint16 RESERVED4[512];                                  //[0xFBE50C00...0xFBE50FFF] : reserved space
    volatile uint16 MBDOR[132];                                      //[0xFBE51000...0xFBE51106] : Message Buffer Data Field Offset Register
    volatile uint16 LEETR[6];                                        //[0xFBE51108...0xFBE51110] : LRAM ECC Error Test Register
} rba_Reg_FR_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_FR_tst FR0               RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_FR_tst FR1               RBA_REG_ATTR_MEM_BSS_SECTION;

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
/* Register name compatibility */
#define  TI2CR0_ABS TI2CR0_REL

/* RBA_REG_FR_MVR_PEVER (RO) */
#define RBA_REG_FR_MVR_PEVER_POS                                           RBA_REG_FR_UL(0)
#define RBA_REG_FR_MVR_PEVER_LEN                                           RBA_REG_FR_UL(8)

/* RBA_REG_FR_MVR_CHIVER (RO) */
#define RBA_REG_FR_MVR_CHIVER_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR_MVR_CHIVER_LEN                                          RBA_REG_FR_UL(8)

/* RBA_REG_FR_MCR_BITRATE (RW) */
#define RBA_REG_FR_MCR_BITRATE_POS                                         RBA_REG_FR_UL(1)
#define RBA_REG_FR_MCR_BITRATE_LEN                                         RBA_REG_FR_UL(3)

/* RBA_REG_FR_MCR_CLKSEL (RW) */
#define RBA_REG_FR_MCR_CLKSEL_POS                                          RBA_REG_FR_UL(4)
#define RBA_REG_FR_MCR_CLKSEL_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_MCR_FAM (RW) */
#define RBA_REG_FR_MCR_FAM_POS                                             RBA_REG_FR_UL(6)
#define RBA_REG_FR_MCR_FAM_LEN                                             RBA_REG_FR_UL(1)

/* RBA_REG_FR_MCR_FUM (RW) */
#define RBA_REG_FR_MCR_FUM_POS                                             RBA_REG_FR_UL(7)
#define RBA_REG_FR_MCR_FUM_LEN                                             RBA_REG_FR_UL(1)

/* RBA_REG_FR_MCR_ECCE (RW) */
#define RBA_REG_FR_MCR_ECCE_POS                                            RBA_REG_FR_UL(9)
#define RBA_REG_FR_MCR_ECCE_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_MCR_SFFE (RW) */
#define RBA_REG_FR_MCR_SFFE_POS                                            RBA_REG_FR_UL(10)
#define RBA_REG_FR_MCR_SFFE_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_MCR_CHA (RW) */
#define RBA_REG_FR_MCR_CHA_POS                                             RBA_REG_FR_UL(11)
#define RBA_REG_FR_MCR_CHA_LEN                                             RBA_REG_FR_UL(1)

/* RBA_REG_FR_MCR_CHB (RW) */
#define RBA_REG_FR_MCR_CHB_POS                                             RBA_REG_FR_UL(12)
#define RBA_REG_FR_MCR_CHB_LEN                                             RBA_REG_FR_UL(1)

/* RBA_REG_FR_MCR_SCM (RW) */
#define RBA_REG_FR_MCR_SCM_POS                                             RBA_REG_FR_UL(13)
#define RBA_REG_FR_MCR_SCM_LEN                                             RBA_REG_FR_UL(1)

/* RBA_REG_FR_MCR_SBFF (RW) */
#define RBA_REG_FR_MCR_SBFF_POS                                            RBA_REG_FR_UL(14)
#define RBA_REG_FR_MCR_SBFF_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_MCR_MEN (RW) */
#define RBA_REG_FR_MCR_MEN_POS                                             RBA_REG_FR_UL(15)
#define RBA_REG_FR_MCR_MEN_LEN                                             RBA_REG_FR_UL(1)

/* RBA_REG_FR_SYMBADHR_SMBA (RW) */
#define RBA_REG_FR_SYMBADHR_SMBA_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR_SYMBADHR_SMBA_LEN                                       RBA_REG_FR_UL(16)

/* RBA_REG_FR_SYMBADLR_SMBA (RW) */
#define RBA_REG_FR_SYMBADLR_SMBA_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR_SYMBADLR_SMBA_LEN                                       RBA_REG_FR_UL(12)

/* RBA_REG_FR_STBSCR_STBPSEL (RW) */
#define RBA_REG_FR_STBSCR_STBPSEL_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR_STBSCR_STBPSEL_LEN                                      RBA_REG_FR_UL(2)

/* RBA_REG_FR_STBSCR_ENB (RW) */
#define RBA_REG_FR_STBSCR_ENB_POS                                          RBA_REG_FR_UL(4)
#define RBA_REG_FR_STBSCR_ENB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_STBSCR_SEL (RW) */
#define RBA_REG_FR_STBSCR_SEL_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR_STBSCR_SEL_LEN                                          RBA_REG_FR_UL(4)

/* RBA_REG_FR_STBSCR_WMD (WORZ) */
#define RBA_REG_FR_STBSCR_WMD_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR_STBSCR_WMD_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBDSR_MBSEG1DS (RW) */
#define RBA_REG_FR_MBDSR_MBSEG1DS_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR_MBDSR_MBSEG1DS_LEN                                      RBA_REG_FR_UL(7)

/* RBA_REG_FR_MBDSR_MBSEG2DS (RW) */
#define RBA_REG_FR_MBDSR_MBSEG2DS_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR_MBDSR_MBSEG2DS_LEN                                      RBA_REG_FR_UL(7)

/* RBA_REG_FR_MBSSUTR_LAST_MB_UTIL (RW) */
#define RBA_REG_FR_MBSSUTR_LAST_MB_UTIL_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR_MBSSUTR_LAST_MB_UTIL_LEN                                RBA_REG_FR_UL(7)

/* RBA_REG_FR_MBSSUTR_LAST_MB_SEG1 (RW) */
#define RBA_REG_FR_MBSSUTR_LAST_MB_SEG1_POS                                RBA_REG_FR_UL(8)
#define RBA_REG_FR_MBSSUTR_LAST_MB_SEG1_LEN                                RBA_REG_FR_UL(7)

/* RBA_REG_FR_PEDRAR_DAD (RO) */
#define RBA_REG_FR_PEDRAR_DAD_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_PEDRAR_DAD_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_PEDRAR_ADDR (RW) */
#define RBA_REG_FR_PEDRAR_ADDR_POS                                         RBA_REG_FR_UL(1)
#define RBA_REG_FR_PEDRAR_ADDR_LEN                                         RBA_REG_FR_UL(11)

/* RBA_REG_FR_PEDRAR_INST (RW) */
#define RBA_REG_FR_PEDRAR_INST_POS                                         RBA_REG_FR_UL(12)
#define RBA_REG_FR_PEDRAR_INST_LEN                                         RBA_REG_FR_UL(4)

/* RBA_REG_FR_PEDRDR_DATA (RW) */
#define RBA_REG_FR_PEDRDR_DATA_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR_PEDRDR_DATA_LEN                                         RBA_REG_FR_UL(16)

/* RBA_REG_FR_POCR_POCCMD (RW) */
#define RBA_REG_FR_POCR_POCCMD_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR_POCR_POCCMD_LEN                                         RBA_REG_FR_UL(4)

/* RBA_REG_FR_POCR_BSY_WMC (RW) */
#define RBA_REG_FR_POCR_BSY_WMC_POS                                        RBA_REG_FR_UL(7)
#define RBA_REG_FR_POCR_BSY_WMC_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_POCR_ERC_AP (RW) */
#define RBA_REG_FR_POCR_ERC_AP_POS                                         RBA_REG_FR_UL(8)
#define RBA_REG_FR_POCR_ERC_AP_LEN                                         RBA_REG_FR_UL(2)

/* RBA_REG_FR_POCR_EOC_AP (RW) */
#define RBA_REG_FR_POCR_EOC_AP_POS                                         RBA_REG_FR_UL(10)
#define RBA_REG_FR_POCR_EOC_AP_LEN                                         RBA_REG_FR_UL(2)

/* RBA_REG_FR_POCR_WME (WORZ) */
#define RBA_REG_FR_POCR_WME_POS                                            RBA_REG_FR_UL(15)
#define RBA_REG_FR_POCR_WME_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_TBIE (RW) */
#define RBA_REG_FR_GIFER_TBIE_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_GIFER_TBIE_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_RBIE (RW) */
#define RBA_REG_FR_GIFER_RBIE_POS                                          RBA_REG_FR_UL(1)
#define RBA_REG_FR_GIFER_RBIE_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_FAFAIE (RW) */
#define RBA_REG_FR_GIFER_FAFAIE_POS                                        RBA_REG_FR_UL(2)
#define RBA_REG_FR_GIFER_FAFAIE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_FAFBIE (RW) */
#define RBA_REG_FR_GIFER_FAFBIE_POS                                        RBA_REG_FR_UL(3)
#define RBA_REG_FR_GIFER_FAFBIE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_WUPIE (RW) */
#define RBA_REG_FR_GIFER_WUPIE_POS                                         RBA_REG_FR_UL(4)
#define RBA_REG_FR_GIFER_WUPIE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_CHIE (RW) */
#define RBA_REG_FR_GIFER_CHIE_POS                                          RBA_REG_FR_UL(5)
#define RBA_REG_FR_GIFER_CHIE_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_PRIE (RW) */
#define RBA_REG_FR_GIFER_PRIE_POS                                          RBA_REG_FR_UL(6)
#define RBA_REG_FR_GIFER_PRIE_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_MIE (RW) */
#define RBA_REG_FR_GIFER_MIE_POS                                           RBA_REG_FR_UL(7)
#define RBA_REG_FR_GIFER_MIE_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_TBIF (RO) */
#define RBA_REG_FR_GIFER_TBIF_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR_GIFER_TBIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_RBIF (RO) */
#define RBA_REG_FR_GIFER_RBIF_POS                                          RBA_REG_FR_UL(9)
#define RBA_REG_FR_GIFER_RBIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_FAFAIF (W1C) */
#define RBA_REG_FR_GIFER_FAFAIF_POS                                        RBA_REG_FR_UL(10)
#define RBA_REG_FR_GIFER_FAFAIF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_FAFBIF (W1C) */
#define RBA_REG_FR_GIFER_FAFBIF_POS                                        RBA_REG_FR_UL(11)
#define RBA_REG_FR_GIFER_FAFBIF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_WUPIF (W1C) */
#define RBA_REG_FR_GIFER_WUPIF_POS                                         RBA_REG_FR_UL(12)
#define RBA_REG_FR_GIFER_WUPIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_CHIF (RO) */
#define RBA_REG_FR_GIFER_CHIF_POS                                          RBA_REG_FR_UL(13)
#define RBA_REG_FR_GIFER_CHIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_PRIF (RO) */
#define RBA_REG_FR_GIFER_PRIF_POS                                          RBA_REG_FR_UL(14)
#define RBA_REG_FR_GIFER_PRIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_GIFER_MIF (RO) */
#define RBA_REG_FR_GIFER_MIF_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR_GIFER_MIF_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_CYS_IF (W1C) */
#define RBA_REG_FR_PIFR0_CYS_IF_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_PIFR0_CYS_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_TI1_IF (W1C) */
#define RBA_REG_FR_PIFR0_TI1_IF_POS                                        RBA_REG_FR_UL(1)
#define RBA_REG_FR_PIFR0_TI1_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_TI2_IF (W1C) */
#define RBA_REG_FR_PIFR0_TI2_IF_POS                                        RBA_REG_FR_UL(2)
#define RBA_REG_FR_PIFR0_TI2_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_TBVA_IF (W1C) */
#define RBA_REG_FR_PIFR0_TBVA_IF_POS                                       RBA_REG_FR_UL(3)
#define RBA_REG_FR_PIFR0_TBVA_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_TBVB_IF (W1C) */
#define RBA_REG_FR_PIFR0_TBVB_IF_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR_PIFR0_TBVB_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_LTXA_IF (W1C) */
#define RBA_REG_FR_PIFR0_LTXA_IF_POS                                       RBA_REG_FR_UL(5)
#define RBA_REG_FR_PIFR0_LTXA_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_LTXB_IF (W1C) */
#define RBA_REG_FR_PIFR0_LTXB_IF_POS                                       RBA_REG_FR_UL(6)
#define RBA_REG_FR_PIFR0_LTXB_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_MTX_IF (W1C) */
#define RBA_REG_FR_PIFR0_MTX_IF_POS                                        RBA_REG_FR_UL(7)
#define RBA_REG_FR_PIFR0_MTX_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_MXS_IF (W1C) */
#define RBA_REG_FR_PIFR0_MXS_IF_POS                                        RBA_REG_FR_UL(8)
#define RBA_REG_FR_PIFR0_MXS_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_CCL_IF (W1C) */
#define RBA_REG_FR_PIFR0_CCL_IF_POS                                        RBA_REG_FR_UL(9)
#define RBA_REG_FR_PIFR0_CCL_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_MOC_IF (W1C) */
#define RBA_REG_FR_PIFR0_MOC_IF_POS                                        RBA_REG_FR_UL(10)
#define RBA_REG_FR_PIFR0_MOC_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_MRC_IF (W1C) */
#define RBA_REG_FR_PIFR0_MRC_IF_POS                                        RBA_REG_FR_UL(11)
#define RBA_REG_FR_PIFR0_MRC_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_CSA_IF (W1C) */
#define RBA_REG_FR_PIFR0_CSA_IF_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR_PIFR0_CSA_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_ILCF_IF (W1C) */
#define RBA_REG_FR_PIFR0_ILCF_IF_POS                                       RBA_REG_FR_UL(13)
#define RBA_REG_FR_PIFR0_ILCF_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_INTL_IF (W1C) */
#define RBA_REG_FR_PIFR0_INTL_IF_POS                                       RBA_REG_FR_UL(14)
#define RBA_REG_FR_PIFR0_INTL_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR0_FATL_IF (W1C) */
#define RBA_REG_FR_PIFR0_FATL_IF_POS                                       RBA_REG_FR_UL(15)
#define RBA_REG_FR_PIFR0_FATL_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR1_ODT_IF (W1C) */
#define RBA_REG_FR_PIFR1_ODT_IF_POS                                        RBA_REG_FR_UL(4)
#define RBA_REG_FR_PIFR1_ODT_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR1_EVT_IF (W1C) */
#define RBA_REG_FR_PIFR1_EVT_IF_POS                                        RBA_REG_FR_UL(5)
#define RBA_REG_FR_PIFR1_EVT_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR1_SSI0_IF (W1C) */
#define RBA_REG_FR_PIFR1_SSI0_IF_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR_PIFR1_SSI0_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR1_SSI1_IF (W1C) */
#define RBA_REG_FR_PIFR1_SSI1_IF_POS                                       RBA_REG_FR_UL(9)
#define RBA_REG_FR_PIFR1_SSI1_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR1_SSI2_IF (W1C) */
#define RBA_REG_FR_PIFR1_SSI2_IF_POS                                       RBA_REG_FR_UL(10)
#define RBA_REG_FR_PIFR1_SSI2_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR1_SSI3_IF (W1C) */
#define RBA_REG_FR_PIFR1_SSI3_IF_POS                                       RBA_REG_FR_UL(11)
#define RBA_REG_FR_PIFR1_SSI3_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR1_PSC_IF (W1C) */
#define RBA_REG_FR_PIFR1_PSC_IF_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR_PIFR1_PSC_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR1_PECF_IF (W1C) */
#define RBA_REG_FR_PIFR1_PECF_IF_POS                                       RBA_REG_FR_UL(13)
#define RBA_REG_FR_PIFR1_PECF_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR1_IPC_IF (W1C) */
#define RBA_REG_FR_PIFR1_IPC_IF_POS                                        RBA_REG_FR_UL(14)
#define RBA_REG_FR_PIFR1_IPC_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIFR1_EMC_IF (W1C) */
#define RBA_REG_FR_PIFR1_EMC_IF_POS                                        RBA_REG_FR_UL(15)
#define RBA_REG_FR_PIFR1_EMC_IF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_CYS_IE (RW) */
#define RBA_REG_FR_PIER0_CYS_IE_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_PIER0_CYS_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_TI1_IE (RW) */
#define RBA_REG_FR_PIER0_TI1_IE_POS                                        RBA_REG_FR_UL(1)
#define RBA_REG_FR_PIER0_TI1_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_TI2_IE (RW) */
#define RBA_REG_FR_PIER0_TI2_IE_POS                                        RBA_REG_FR_UL(2)
#define RBA_REG_FR_PIER0_TI2_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_TBVA_IE (RW) */
#define RBA_REG_FR_PIER0_TBVA_IE_POS                                       RBA_REG_FR_UL(3)
#define RBA_REG_FR_PIER0_TBVA_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_TBVB_IE (RW) */
#define RBA_REG_FR_PIER0_TBVB_IE_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR_PIER0_TBVB_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_LTXA_IE (RW) */
#define RBA_REG_FR_PIER0_LTXA_IE_POS                                       RBA_REG_FR_UL(5)
#define RBA_REG_FR_PIER0_LTXA_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_LTXB_IE (RW) */
#define RBA_REG_FR_PIER0_LTXB_IE_POS                                       RBA_REG_FR_UL(6)
#define RBA_REG_FR_PIER0_LTXB_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_MTX_IE (RW) */
#define RBA_REG_FR_PIER0_MTX_IE_POS                                        RBA_REG_FR_UL(7)
#define RBA_REG_FR_PIER0_MTX_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_MXS_IE (RW) */
#define RBA_REG_FR_PIER0_MXS_IE_POS                                        RBA_REG_FR_UL(8)
#define RBA_REG_FR_PIER0_MXS_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_CCL_IE (RW) */
#define RBA_REG_FR_PIER0_CCL_IE_POS                                        RBA_REG_FR_UL(9)
#define RBA_REG_FR_PIER0_CCL_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_MOC_IE (RW) */
#define RBA_REG_FR_PIER0_MOC_IE_POS                                        RBA_REG_FR_UL(10)
#define RBA_REG_FR_PIER0_MOC_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_MRC_IE (RW) */
#define RBA_REG_FR_PIER0_MRC_IE_POS                                        RBA_REG_FR_UL(11)
#define RBA_REG_FR_PIER0_MRC_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_CSA_IE (RW) */
#define RBA_REG_FR_PIER0_CSA_IE_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR_PIER0_CSA_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_ILCF_IE (RW) */
#define RBA_REG_FR_PIER0_ILCF_IE_POS                                       RBA_REG_FR_UL(13)
#define RBA_REG_FR_PIER0_ILCF_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_INTL_IE (RW) */
#define RBA_REG_FR_PIER0_INTL_IE_POS                                       RBA_REG_FR_UL(14)
#define RBA_REG_FR_PIER0_INTL_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER0_FATL_IE (RW) */
#define RBA_REG_FR_PIER0_FATL_IE_POS                                       RBA_REG_FR_UL(15)
#define RBA_REG_FR_PIER0_FATL_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER1_ODT_IE (RW) */
#define RBA_REG_FR_PIER1_ODT_IE_POS                                        RBA_REG_FR_UL(4)
#define RBA_REG_FR_PIER1_ODT_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER1_EVT_IE (RW) */
#define RBA_REG_FR_PIER1_EVT_IE_POS                                        RBA_REG_FR_UL(5)
#define RBA_REG_FR_PIER1_EVT_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER1_SSI0_IE (RW) */
#define RBA_REG_FR_PIER1_SSI0_IE_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR_PIER1_SSI0_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER1_SSI1_IE (RW) */
#define RBA_REG_FR_PIER1_SSI1_IE_POS                                       RBA_REG_FR_UL(9)
#define RBA_REG_FR_PIER1_SSI1_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER1_SSI2_IE (RW) */
#define RBA_REG_FR_PIER1_SSI2_IE_POS                                       RBA_REG_FR_UL(10)
#define RBA_REG_FR_PIER1_SSI2_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER1_SSI3_IE (RW) */
#define RBA_REG_FR_PIER1_SSI3_IE_POS                                       RBA_REG_FR_UL(11)
#define RBA_REG_FR_PIER1_SSI3_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER1_PSC_IE (RW) */
#define RBA_REG_FR_PIER1_PSC_IE_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR_PIER1_PSC_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER1_PECF_IE (RW) */
#define RBA_REG_FR_PIER1_PECF_IE_POS                                       RBA_REG_FR_UL(13)
#define RBA_REG_FR_PIER1_PECF_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER1_IPC_IE (RW) */
#define RBA_REG_FR_PIER1_IPC_IE_POS                                        RBA_REG_FR_UL(14)
#define RBA_REG_FR_PIER1_IPC_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PIER1_EMC_IE (RW) */
#define RBA_REG_FR_PIER1_EMC_IE_POS                                        RBA_REG_FR_UL(15)
#define RBA_REG_FR_PIER1_EMC_IE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_ILSA_EF (W1C) */
#define RBA_REG_FR_CHIERFR_ILSA_EF_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR_CHIERFR_ILSA_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_NMF_EF (W1C) */
#define RBA_REG_FR_CHIERFR_NMF_EF_POS                                      RBA_REG_FR_UL(1)
#define RBA_REG_FR_CHIERFR_NMF_EF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_NML_EF (W1C) */
#define RBA_REG_FR_CHIERFR_NML_EF_POS                                      RBA_REG_FR_UL(2)
#define RBA_REG_FR_CHIERFR_NML_EF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_SPL_EF (W1C) */
#define RBA_REG_FR_CHIERFR_SPL_EF_POS                                      RBA_REG_FR_UL(3)
#define RBA_REG_FR_CHIERFR_SPL_EF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_DPL_EF (W1C) */
#define RBA_REG_FR_CHIERFR_DPL_EF_POS                                      RBA_REG_FR_UL(4)
#define RBA_REG_FR_CHIERFR_DPL_EF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_FID_EF (W1C) */
#define RBA_REG_FR_CHIERFR_FID_EF_POS                                      RBA_REG_FR_UL(5)
#define RBA_REG_FR_CHIERFR_FID_EF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_SBCF_EF (W1C) */
#define RBA_REG_FR_CHIERFR_SBCF_EF_POS                                     RBA_REG_FR_UL(6)
#define RBA_REG_FR_CHIERFR_SBCF_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_LCK_EF (W1C) */
#define RBA_REG_FR_CHIERFR_LCK_EF_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR_CHIERFR_LCK_EF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_MBU_EF (W1C) */
#define RBA_REG_FR_CHIERFR_MBU_EF_POS                                      RBA_REG_FR_UL(9)
#define RBA_REG_FR_CHIERFR_MBU_EF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_MBS_EF (W1C) */
#define RBA_REG_FR_CHIERFR_MBS_EF_POS                                      RBA_REG_FR_UL(10)
#define RBA_REG_FR_CHIERFR_MBS_EF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_FOVA_EF (W1C) */
#define RBA_REG_FR_CHIERFR_FOVA_EF_POS                                     RBA_REG_FR_UL(11)
#define RBA_REG_FR_CHIERFR_FOVA_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_FOVB_EF (W1C) */
#define RBA_REG_FR_CHIERFR_FOVB_EF_POS                                     RBA_REG_FR_UL(12)
#define RBA_REG_FR_CHIERFR_FOVB_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_PCMI_EF (W1C) */
#define RBA_REG_FR_CHIERFR_PCMI_EF_POS                                     RBA_REG_FR_UL(13)
#define RBA_REG_FR_CHIERFR_PCMI_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_FRLA_EF (W1C) */
#define RBA_REG_FR_CHIERFR_FRLA_EF_POS                                     RBA_REG_FR_UL(14)
#define RBA_REG_FR_CHIERFR_FRLA_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR_CHIERFR_FRLB_EF (W1C) */
#define RBA_REG_FR_CHIERFR_FRLB_EF_POS                                     RBA_REG_FR_UL(15)
#define RBA_REG_FR_CHIERFR_FRLB_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBIVEC_RBIVEC (RW) */
#define RBA_REG_FR_MBIVEC_RBIVEC_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR_MBIVEC_RBIVEC_LEN                                       RBA_REG_FR_UL(7)

/* RBA_REG_FR_MBIVEC_TBIVEC (RW) */
#define RBA_REG_FR_MBIVEC_TBIVEC_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR_MBIVEC_TBIVEC_LEN                                       RBA_REG_FR_UL(7)

/* RBA_REG_FR_CASERCR_CHAERSCNT (RO) */
#define RBA_REG_FR_CASERCR_CHAERSCNT_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR_CASERCR_CHAERSCNT_LEN                                   RBA_REG_FR_UL(16)

/* RBA_REG_FR_CBSERCR_CHBERSCNT (RO) */
#define RBA_REG_FR_CBSERCR_CHBERSCNT_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR_CBSERCR_CHBERSCNT_LEN                                   RBA_REG_FR_UL(16)

/* RBA_REG_FR_PSR0_WAKEUPSTATUS (RO) */
#define RBA_REG_FR_PSR0_WAKEUPSTATUS_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR_PSR0_WAKEUPSTATUS_LEN                                   RBA_REG_FR_UL(3)

/* RBA_REG_FR_PSR0_STARTUPSTATE (RO) */
#define RBA_REG_FR_PSR0_STARTUPSTATE_POS                                   RBA_REG_FR_UL(4)
#define RBA_REG_FR_PSR0_STARTUPSTATE_LEN                                   RBA_REG_FR_UL(4)

/* RBA_REG_FR_PSR0_PROTSTATE (RO) */
#define RBA_REG_FR_PSR0_PROTSTATE_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR_PSR0_PROTSTATE_LEN                                      RBA_REG_FR_UL(3)

/* RBA_REG_FR_PSR0_SLOTMODE (RO) */
#define RBA_REG_FR_PSR0_SLOTMODE_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR_PSR0_SLOTMODE_LEN                                       RBA_REG_FR_UL(2)

/* RBA_REG_FR_PSR0_ERRMODE (RO) */
#define RBA_REG_FR_PSR0_ERRMODE_POS                                        RBA_REG_FR_UL(14)
#define RBA_REG_FR_PSR0_ERRMODE_LEN                                        RBA_REG_FR_UL(2)

/* RBA_REG_FR_PSR1_APTAC (RO) */
#define RBA_REG_FR_PSR1_APTAC_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_PSR1_APTAC_LEN                                          RBA_REG_FR_UL(5)

/* RBA_REG_FR_PSR1_FRZ (RO) */
#define RBA_REG_FR_PSR1_FRZ_POS                                            RBA_REG_FR_UL(5)
#define RBA_REG_FR_PSR1_FRZ_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR1_HHR (RO) */
#define RBA_REG_FR_PSR1_HHR_POS                                            RBA_REG_FR_UL(6)
#define RBA_REG_FR_PSR1_HHR_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR1_CPN (RO) */
#define RBA_REG_FR_PSR1_CPN_POS                                            RBA_REG_FR_UL(7)
#define RBA_REG_FR_PSR1_CPN_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR1_REMCSAT (RO) */
#define RBA_REG_FR_PSR1_REMCSAT_POS                                        RBA_REG_FR_UL(8)
#define RBA_REG_FR_PSR1_REMCSAT_LEN                                        RBA_REG_FR_UL(5)

/* RBA_REG_FR_PSR1_CSP (RO) */
#define RBA_REG_FR_PSR1_CSP_POS                                            RBA_REG_FR_UL(14)
#define RBA_REG_FR_PSR1_CSP_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR1_CSAA (W1C) */
#define RBA_REG_FR_PSR1_CSAA_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR_PSR1_CSAA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR2_CKCORFCNT (RO) */
#define RBA_REG_FR_PSR2_CKCORFCNT_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR_PSR2_CKCORFCNT_LEN                                      RBA_REG_FR_UL(4)

/* RBA_REG_FR_PSR2_MTA (RO) */
#define RBA_REG_FR_PSR2_MTA_POS                                            RBA_REG_FR_UL(4)
#define RBA_REG_FR_PSR2_MTA_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR2_SSEA (RO) */
#define RBA_REG_FR_PSR2_SSEA_POS                                           RBA_REG_FR_UL(5)
#define RBA_REG_FR_PSR2_SSEA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR2_SBVA (RO) */
#define RBA_REG_FR_PSR2_SBVA_POS                                           RBA_REG_FR_UL(6)
#define RBA_REG_FR_PSR2_SBVA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR2_STCA (RO) */
#define RBA_REG_FR_PSR2_STCA_POS                                           RBA_REG_FR_UL(7)
#define RBA_REG_FR_PSR2_STCA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR2_NSEA (RO) */
#define RBA_REG_FR_PSR2_NSEA_POS                                           RBA_REG_FR_UL(8)
#define RBA_REG_FR_PSR2_NSEA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR2_NBVA (RO) */
#define RBA_REG_FR_PSR2_NBVA_POS                                           RBA_REG_FR_UL(9)
#define RBA_REG_FR_PSR2_NBVA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR2_MTB (RO) */
#define RBA_REG_FR_PSR2_MTB_POS                                            RBA_REG_FR_UL(10)
#define RBA_REG_FR_PSR2_MTB_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR2_SSEB (RO) */
#define RBA_REG_FR_PSR2_SSEB_POS                                           RBA_REG_FR_UL(11)
#define RBA_REG_FR_PSR2_SSEB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR2_SBVB (RO) */
#define RBA_REG_FR_PSR2_SBVB_POS                                           RBA_REG_FR_UL(12)
#define RBA_REG_FR_PSR2_SBVB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR2_STCB (RO) */
#define RBA_REG_FR_PSR2_STCB_POS                                           RBA_REG_FR_UL(13)
#define RBA_REG_FR_PSR2_STCB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR2_NSEB (RO) */
#define RBA_REG_FR_PSR2_NSEB_POS                                           RBA_REG_FR_UL(14)
#define RBA_REG_FR_PSR2_NSEB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR2_NBVB (RO) */
#define RBA_REG_FR_PSR2_NBVB_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR_PSR2_NBVB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR3_AVFA (W1C) */
#define RBA_REG_FR_PSR3_AVFA_POS                                           RBA_REG_FR_UL(0)
#define RBA_REG_FR_PSR3_AVFA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR3_ASEA (W1C) */
#define RBA_REG_FR_PSR3_ASEA_POS                                           RBA_REG_FR_UL(1)
#define RBA_REG_FR_PSR3_ASEA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR3_ACEA (W1C) */
#define RBA_REG_FR_PSR3_ACEA_POS                                           RBA_REG_FR_UL(2)
#define RBA_REG_FR_PSR3_ACEA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR3_AACA (W1C) */
#define RBA_REG_FR_PSR3_AACA_POS                                           RBA_REG_FR_UL(3)
#define RBA_REG_FR_PSR3_AACA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR3_ABVA (W1C) */
#define RBA_REG_FR_PSR3_ABVA_POS                                           RBA_REG_FR_UL(4)
#define RBA_REG_FR_PSR3_ABVA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR3_WUA (W1C) */
#define RBA_REG_FR_PSR3_WUA_POS                                            RBA_REG_FR_UL(5)
#define RBA_REG_FR_PSR3_WUA_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR3_AVFB (W1C) */
#define RBA_REG_FR_PSR3_AVFB_POS                                           RBA_REG_FR_UL(8)
#define RBA_REG_FR_PSR3_AVFB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR3_ASEB (W1C) */
#define RBA_REG_FR_PSR3_ASEB_POS                                           RBA_REG_FR_UL(9)
#define RBA_REG_FR_PSR3_ASEB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR3_ACEB (W1C) */
#define RBA_REG_FR_PSR3_ACEB_POS                                           RBA_REG_FR_UL(10)
#define RBA_REG_FR_PSR3_ACEB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR3_AACB (W1C) */
#define RBA_REG_FR_PSR3_AACB_POS                                           RBA_REG_FR_UL(11)
#define RBA_REG_FR_PSR3_AACB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR3_ABVB (W1C) */
#define RBA_REG_FR_PSR3_ABVB_POS                                           RBA_REG_FR_UL(12)
#define RBA_REG_FR_PSR3_ABVB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PSR3_WUB (W1C) */
#define RBA_REG_FR_PSR3_WUB_POS                                            RBA_REG_FR_UL(13)
#define RBA_REG_FR_PSR3_WUB_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_MTCTR_MTCT (RO) */
#define RBA_REG_FR_MTCTR_MTCT_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_MTCTR_MTCT_LEN                                          RBA_REG_FR_UL(14)

/* RBA_REG_FR_CYCTR_CYCCNT (RO) */
#define RBA_REG_FR_CYCTR_CYCCNT_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_CYCTR_CYCCNT_LEN                                        RBA_REG_FR_UL(6)

/* RBA_REG_FR_SLTCTAR_SLOTCNTA (RO) */
#define RBA_REG_FR_SLTCTAR_SLOTCNTA_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR_SLTCTAR_SLOTCNTA_LEN                                    RBA_REG_FR_UL(11)

/* RBA_REG_FR_SLTCTBR_SLOTCNTB (RO) */
#define RBA_REG_FR_SLTCTBR_SLOTCNTB_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR_SLTCTBR_SLOTCNTB_LEN                                    RBA_REG_FR_UL(11)

/* RBA_REG_FR_RTCORVR_RATECORR (RO) */
#define RBA_REG_FR_RTCORVR_RATECORR_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR_RTCORVR_RATECORR_LEN                                    RBA_REG_FR_UL(16)

/* RBA_REG_FR_OFCORVR_OFFSETCORR (RO) */
#define RBA_REG_FR_OFCORVR_OFFSETCORR_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR_OFCORVR_OFFSETCORR_LEN                                  RBA_REG_FR_UL(16)

/* RBA_REG_FR_CIFR_TBIF (RO) */
#define RBA_REG_FR_CIFR_TBIF_POS                                           RBA_REG_FR_UL(0)
#define RBA_REG_FR_CIFR_TBIF_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_CIFR_RBIF (RO) */
#define RBA_REG_FR_CIFR_RBIF_POS                                           RBA_REG_FR_UL(1)
#define RBA_REG_FR_CIFR_RBIF_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_CIFR_FAFAIF (RO) */
#define RBA_REG_FR_CIFR_FAFAIF_POS                                         RBA_REG_FR_UL(2)
#define RBA_REG_FR_CIFR_FAFAIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_CIFR_FAFBIF (RO) */
#define RBA_REG_FR_CIFR_FAFBIF_POS                                         RBA_REG_FR_UL(3)
#define RBA_REG_FR_CIFR_FAFBIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_CIFR_WUPIF (RO) */
#define RBA_REG_FR_CIFR_WUPIF_POS                                          RBA_REG_FR_UL(4)
#define RBA_REG_FR_CIFR_WUPIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_CIFR_CHIF (RO) */
#define RBA_REG_FR_CIFR_CHIF_POS                                           RBA_REG_FR_UL(5)
#define RBA_REG_FR_CIFR_CHIF_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_CIFR_PRIF (RO) */
#define RBA_REG_FR_CIFR_PRIF_POS                                           RBA_REG_FR_UL(6)
#define RBA_REG_FR_CIFR_PRIF_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_CIFR_MIF (RO) */
#define RBA_REG_FR_CIFR_MIF_POS                                            RBA_REG_FR_UL(7)
#define RBA_REG_FR_CIFR_MIF_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SYMATOR_TIMEOUT (RW) */
#define RBA_REG_FR_SYMATOR_TIMEOUT_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR_SYMATOR_TIMEOUT_LEN                                     RBA_REG_FR_UL(8)

/* RBA_REG_FR_SFCNTR_SFODA (RO) */
#define RBA_REG_FR_SFCNTR_SFODA_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_SFCNTR_SFODA_LEN                                        RBA_REG_FR_UL(4)

/* RBA_REG_FR_SFCNTR_SFODB (RO) */
#define RBA_REG_FR_SFCNTR_SFODB_POS                                        RBA_REG_FR_UL(4)
#define RBA_REG_FR_SFCNTR_SFODB_LEN                                        RBA_REG_FR_UL(4)

/* RBA_REG_FR_SFCNTR_SFEVA (RO) */
#define RBA_REG_FR_SFCNTR_SFEVA_POS                                        RBA_REG_FR_UL(8)
#define RBA_REG_FR_SFCNTR_SFEVA_LEN                                        RBA_REG_FR_UL(4)

/* RBA_REG_FR_SFCNTR_SFEVB (RO) */
#define RBA_REG_FR_SFCNTR_SFEVB_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR_SFCNTR_SFEVB_LEN                                        RBA_REG_FR_UL(4)

/* RBA_REG_FR_SFTOR_SFT_OFFSET (RW) */
#define RBA_REG_FR_SFTOR_SFT_OFFSET_POS                                    RBA_REG_FR_UL(1)
#define RBA_REG_FR_SFTOR_SFT_OFFSET_LEN                                    RBA_REG_FR_UL(15)

/* RBA_REG_FR_SFTCCSR_SIDEN (RW) */
#define RBA_REG_FR_SFTCCSR_SIDEN_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR_SFTCCSR_SIDEN_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_SFTCCSR_SDVEN (RW) */
#define RBA_REG_FR_SFTCCSR_SDVEN_POS                                       RBA_REG_FR_UL(1)
#define RBA_REG_FR_SFTCCSR_SDVEN_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_SFTCCSR_OPT (WORZ) */
#define RBA_REG_FR_SFTCCSR_OPT_POS                                         RBA_REG_FR_UL(2)
#define RBA_REG_FR_SFTCCSR_OPT_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_SFTCCSR_OVAL (RO) */
#define RBA_REG_FR_SFTCCSR_OVAL_POS                                        RBA_REG_FR_UL(4)
#define RBA_REG_FR_SFTCCSR_OVAL_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_SFTCCSR_EVAL (RO) */
#define RBA_REG_FR_SFTCCSR_EVAL_POS                                        RBA_REG_FR_UL(5)
#define RBA_REG_FR_SFTCCSR_EVAL_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_SFTCCSR_OLKS (RO) */
#define RBA_REG_FR_SFTCCSR_OLKS_POS                                        RBA_REG_FR_UL(6)
#define RBA_REG_FR_SFTCCSR_OLKS_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_SFTCCSR_ELKS (RO) */
#define RBA_REG_FR_SFTCCSR_ELKS_POS                                        RBA_REG_FR_UL(7)
#define RBA_REG_FR_SFTCCSR_ELKS_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_SFTCCSR_CYCNUM (RO) */
#define RBA_REG_FR_SFTCCSR_CYCNUM_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR_SFTCCSR_CYCNUM_LEN                                      RBA_REG_FR_UL(6)

/* RBA_REG_FR_SFTCCSR_OLKT (WORZ) */
#define RBA_REG_FR_SFTCCSR_OLKT_POS                                        RBA_REG_FR_UL(14)
#define RBA_REG_FR_SFTCCSR_OLKT_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_SFTCCSR_ELKT (WORZ) */
#define RBA_REG_FR_SFTCCSR_ELKT_POS                                        RBA_REG_FR_UL(15)
#define RBA_REG_FR_SFTCCSR_ELKT_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_SFIDRFR_SYNFRID (RW) */
#define RBA_REG_FR_SFIDRFR_SYNFRID_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR_SFIDRFR_SYNFRID_LEN                                     RBA_REG_FR_UL(10)

/* RBA_REG_FR_SFIDAFVR_FVAL (RW) */
#define RBA_REG_FR_SFIDAFVR_FVAL_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR_SFIDAFVR_FVAL_LEN                                       RBA_REG_FR_UL(10)

/* RBA_REG_FR_SFIDAFMR_FMSK (RW) */
#define RBA_REG_FR_SFIDAFMR_FMSK_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR_SFIDAFMR_FMSK_LEN                                       RBA_REG_FR_UL(10)

/* RBA_REG_FR_NMVRx_NMVP (RO) */
#define RBA_REG_FR_NMVRx_NMVP_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_NMVRx_NMVP_LEN                                          RBA_REG_FR_UL(16)

/* RBA_REG_FR_NMVLR_NMVL (RW) */
#define RBA_REG_FR_NMVLR_NMVL_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_NMVLR_NMVL_LEN                                          RBA_REG_FR_UL(4)

/* RBA_REG_FR_TICCR_T1ST (RO) */
#define RBA_REG_FR_TICCR_T1ST_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_TICCR_T1ST_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_TICCR_T1TR (WORZ) */
#define RBA_REG_FR_TICCR_T1TR_POS                                          RBA_REG_FR_UL(1)
#define RBA_REG_FR_TICCR_T1TR_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_TICCR_T1SP (WORZ) */
#define RBA_REG_FR_TICCR_T1SP_POS                                          RBA_REG_FR_UL(2)
#define RBA_REG_FR_TICCR_T1SP_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_TICCR_T1_REP (RW) */
#define RBA_REG_FR_TICCR_T1_REP_POS                                        RBA_REG_FR_UL(4)
#define RBA_REG_FR_TICCR_T1_REP_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_TICCR_T2ST (RO) */
#define RBA_REG_FR_TICCR_T2ST_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR_TICCR_T2ST_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_TICCR_T2TR (WORZ) */
#define RBA_REG_FR_TICCR_T2TR_POS                                          RBA_REG_FR_UL(9)
#define RBA_REG_FR_TICCR_T2TR_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_TICCR_T2SP (WORZ) */
#define RBA_REG_FR_TICCR_T2SP_POS                                          RBA_REG_FR_UL(10)
#define RBA_REG_FR_TICCR_T2SP_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_TICCR_T2_REP (RW) */
#define RBA_REG_FR_TICCR_T2_REP_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR_TICCR_T2_REP_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_TICCR_T2_CFG (RW) */
#define RBA_REG_FR_TICCR_T2_CFG_POS                                        RBA_REG_FR_UL(13)
#define RBA_REG_FR_TICCR_T2_CFG_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_TI1CYSR_T1_CYC_MSK (RW) */
#define RBA_REG_FR_TI1CYSR_T1_CYC_MSK_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR_TI1CYSR_T1_CYC_MSK_LEN                                  RBA_REG_FR_UL(6)

/* RBA_REG_FR_TI1CYSR_T1_CYC_VAL (RW) */
#define RBA_REG_FR_TI1CYSR_T1_CYC_VAL_POS                                  RBA_REG_FR_UL(8)
#define RBA_REG_FR_TI1CYSR_T1_CYC_VAL_LEN                                  RBA_REG_FR_UL(6)

/* RBA_REG_FR_TI1MTOR_T1_MTOFFSET (RW) */
#define RBA_REG_FR_TI1MTOR_T1_MTOFFSET_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR_TI1MTOR_T1_MTOFFSET_LEN                                 RBA_REG_FR_UL(14)

/* RBA_REG_FR_TI2CR0_REL_T2MTCNT (RW) */
#define RBA_REG_FR_TI2CR0_REL_T2MTCNT_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR_TI2CR0_REL_T2MTCNT_LEN                                  RBA_REG_FR_UL(16)

/*Comapatibility bit field */
/* RBA_REG_FR_TI2CR0_ABS_T2MTCNT (RW) */
#define RBA_REG_FR_TI2CR0_ABS_T2MTCNT_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR_TI2CR0_ABS_T2MTCNT_LEN                                  RBA_REG_FR_UL(16)

/* RBA_REG_FR0_TI2CR0_ABS_T2MTCNT (RW) */
#define RBA_REG_FR0_TI2CR0_ABS_T2MTCNT_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR0_TI2CR0_ABS_T2MTCNT_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR1_TI2CR0_ABS_T2MTCNT (RW) */
#define RBA_REG_FR1_TI2CR0_ABS_T2MTCNT_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR1_TI2CR0_ABS_T2MTCNT_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR_TI2CR1_REL_T2MTCNT (RW) */
#define RBA_REG_FR_TI2CR1_REL_T2MTCNT_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR_TI2CR1_REL_T2MTCNT_LEN                                  RBA_REG_FR_UL(16)

/* RBA_REG_FR_SSSR_SLOTNUMBER (RW) */
#define RBA_REG_FR_SSSR_SLOTNUMBER_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR_SSSR_SLOTNUMBER_LEN                                     RBA_REG_FR_UL(11)

/* RBA_REG_FR_SSSR_SEL (RW) */
#define RBA_REG_FR_SSSR_SEL_POS                                            RBA_REG_FR_UL(12)
#define RBA_REG_FR_SSSR_SEL_LEN                                            RBA_REG_FR_UL(2)

/* RBA_REG_FR_SSSR_WMD (WORZ) */
#define RBA_REG_FR_SSSR_WMD_POS                                            RBA_REG_FR_UL(15)
#define RBA_REG_FR_SSSR_WMD_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSCCR_STATUSMASK (RW) */
#define RBA_REG_FR_SSCCR_STATUSMASK_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR_SSCCR_STATUSMASK_LEN                                    RBA_REG_FR_UL(4)

/* RBA_REG_FR_SSCCR_SUF (RW) */
#define RBA_REG_FR_SSCCR_SUF_POS                                           RBA_REG_FR_UL(4)
#define RBA_REG_FR_SSCCR_SUF_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSCCR_NUF (RW) */
#define RBA_REG_FR_SSCCR_NUF_POS                                           RBA_REG_FR_UL(5)
#define RBA_REG_FR_SSCCR_NUF_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSCCR_SYF (RW) */
#define RBA_REG_FR_SSCCR_SYF_POS                                           RBA_REG_FR_UL(6)
#define RBA_REG_FR_SSCCR_SYF_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSCCR_VFR (RW) */
#define RBA_REG_FR_SSCCR_VFR_POS                                           RBA_REG_FR_UL(7)
#define RBA_REG_FR_SSCCR_VFR_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSCCR_MCY (RW) */
#define RBA_REG_FR_SSCCR_MCY_POS                                           RBA_REG_FR_UL(8)
#define RBA_REG_FR_SSCCR_MCY_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSCCR_CNTCFG (RW) */
#define RBA_REG_FR_SSCCR_CNTCFG_POS                                        RBA_REG_FR_UL(9)
#define RBA_REG_FR_SSCCR_CNTCFG_LEN                                        RBA_REG_FR_UL(2)

/* RBA_REG_FR_SSCCR_SEL (RW) */
#define RBA_REG_FR_SSCCR_SEL_POS                                           RBA_REG_FR_UL(12)
#define RBA_REG_FR_SSCCR_SEL_LEN                                           RBA_REG_FR_UL(2)

/* RBA_REG_FR_SSCCR_WMD (WORZ) */
#define RBA_REG_FR_SSCCR_WMD_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR_SSCCR_WMD_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_TCA (RO) */
#define RBA_REG_FR_SSRx_TCA_POS                                            RBA_REG_FR_UL(0)
#define RBA_REG_FR_SSRx_TCA_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_BVA (RO) */
#define RBA_REG_FR_SSRx_BVA_POS                                            RBA_REG_FR_UL(1)
#define RBA_REG_FR_SSRx_BVA_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_CEA (RO) */
#define RBA_REG_FR_SSRx_CEA_POS                                            RBA_REG_FR_UL(2)
#define RBA_REG_FR_SSRx_CEA_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_SEA (RO) */
#define RBA_REG_FR_SSRx_SEA_POS                                            RBA_REG_FR_UL(3)
#define RBA_REG_FR_SSRx_SEA_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_SUA (RO) */
#define RBA_REG_FR_SSRx_SUA_POS                                            RBA_REG_FR_UL(4)
#define RBA_REG_FR_SSRx_SUA_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_NFA (RO) */
#define RBA_REG_FR_SSRx_NFA_POS                                            RBA_REG_FR_UL(5)
#define RBA_REG_FR_SSRx_NFA_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_SYA (RO) */
#define RBA_REG_FR_SSRx_SYA_POS                                            RBA_REG_FR_UL(6)
#define RBA_REG_FR_SSRx_SYA_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_VFA (RO) */
#define RBA_REG_FR_SSRx_VFA_POS                                            RBA_REG_FR_UL(7)
#define RBA_REG_FR_SSRx_VFA_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_TCB (RO) */
#define RBA_REG_FR_SSRx_TCB_POS                                            RBA_REG_FR_UL(8)
#define RBA_REG_FR_SSRx_TCB_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_BVB (RO) */
#define RBA_REG_FR_SSRx_BVB_POS                                            RBA_REG_FR_UL(9)
#define RBA_REG_FR_SSRx_BVB_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_CEB (RO) */
#define RBA_REG_FR_SSRx_CEB_POS                                            RBA_REG_FR_UL(10)
#define RBA_REG_FR_SSRx_CEB_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_SEB (RO) */
#define RBA_REG_FR_SSRx_SEB_POS                                            RBA_REG_FR_UL(11)
#define RBA_REG_FR_SSRx_SEB_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_SUB (RO) */
#define RBA_REG_FR_SSRx_SUB_POS                                            RBA_REG_FR_UL(12)
#define RBA_REG_FR_SSRx_SUB_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_NFB (RO) */
#define RBA_REG_FR_SSRx_NFB_POS                                            RBA_REG_FR_UL(13)
#define RBA_REG_FR_SSRx_NFB_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_SYB (RO) */
#define RBA_REG_FR_SSRx_SYB_POS                                            RBA_REG_FR_UL(14)
#define RBA_REG_FR_SSRx_SYB_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSRx_VFB (RO) */
#define RBA_REG_FR_SSRx_VFB_POS                                            RBA_REG_FR_UL(15)
#define RBA_REG_FR_SSRx_VFB_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR_SSCRx_SLOTSTATUSCNT (RO) */
#define RBA_REG_FR_SSCRx_SLOTSTATUSCNT_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR_SSCRx_SLOTSTATUSCNT_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR_MTSACFR_CYCCNTVAL (RW) */
#define RBA_REG_FR_MTSACFR_CYCCNTVAL_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR_MTSACFR_CYCCNTVAL_LEN                                   RBA_REG_FR_UL(6)

/* RBA_REG_FR_MTSACFR_CYCCNTMSK (RW) */
#define RBA_REG_FR_MTSACFR_CYCCNTMSK_POS                                   RBA_REG_FR_UL(8)
#define RBA_REG_FR_MTSACFR_CYCCNTMSK_LEN                                   RBA_REG_FR_UL(6)

/* RBA_REG_FR_MTSACFR_MTE (RW) */
#define RBA_REG_FR_MTSACFR_MTE_POS                                         RBA_REG_FR_UL(15)
#define RBA_REG_FR_MTSACFR_MTE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_MTSBCFR_CYCCNTVAL (RW) */
#define RBA_REG_FR_MTSBCFR_CYCCNTVAL_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR_MTSBCFR_CYCCNTVAL_LEN                                   RBA_REG_FR_UL(6)

/* RBA_REG_FR_MTSBCFR_CYCCNTMSK (RW) */
#define RBA_REG_FR_MTSBCFR_CYCCNTMSK_POS                                   RBA_REG_FR_UL(8)
#define RBA_REG_FR_MTSBCFR_CYCCNTMSK_LEN                                   RBA_REG_FR_UL(6)

/* RBA_REG_FR_MTSBCFR_MTE (RW) */
#define RBA_REG_FR_MTSBCFR_MTE_POS                                         RBA_REG_FR_UL(15)
#define RBA_REG_FR_MTSBCFR_MTE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_RSBIR_RSBIDX (RW) */
#define RBA_REG_FR_RSBIR_RSBIDX_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_RSBIR_RSBIDX_LEN                                        RBA_REG_FR_UL(8)

/* RBA_REG_FR_RSBIR_SEL (RW) */
#define RBA_REG_FR_RSBIR_SEL_POS                                           RBA_REG_FR_UL(12)
#define RBA_REG_FR_RSBIR_SEL_LEN                                           RBA_REG_FR_UL(2)

/* RBA_REG_FR_RSBIR_WMD (RW) */
#define RBA_REG_FR_RSBIR_WMD_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR_RSBIR_WMD_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_RFWMSR_SEL (RW) */
#define RBA_REG_FR_RFWMSR_SEL_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFWMSR_SEL_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_RFWMSR_WM (RW) */
#define RBA_REG_FR_RFWMSR_WM_POS                                           RBA_REG_FR_UL(8)
#define RBA_REG_FR_RFWMSR_WM_LEN                                           RBA_REG_FR_UL(8)

/* RBA_REG_FR_RFSIR_SIDX (RW) */
#define RBA_REG_FR_RFSIR_SIDX_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFSIR_SIDX_LEN                                          RBA_REG_FR_UL(10)

/* RBA_REG_FR_RFDSR_ENTRY_SIZE (RW) */
#define RBA_REG_FR_RFDSR_ENTRY_SIZE_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFDSR_ENTRY_SIZE_LEN                                    RBA_REG_FR_UL(7)

/* RBA_REG_FR_RFDSR_FIFO_DEPTH (RW) */
#define RBA_REG_FR_RFDSR_FIFO_DEPTH_POS                                    RBA_REG_FR_UL(8)
#define RBA_REG_FR_RFDSR_FIFO_DEPTH_LEN                                    RBA_REG_FR_UL(8)

/* RBA_REG_FR_RFARIR_RDIDX (RO) */
#define RBA_REG_FR_RFARIR_RDIDX_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFARIR_RDIDX_LEN                                        RBA_REG_FR_UL(10)

/* RBA_REG_FR_RFBRIR_RDIDX (RO) */
#define RBA_REG_FR_RFBRIR_RDIDX_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFBRIR_RDIDX_LEN                                        RBA_REG_FR_UL(10)

/* RBA_REG_FR_RFMIDAFVR_MIDAFVAL (RW) */
#define RBA_REG_FR_RFMIDAFVR_MIDAFVAL_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFMIDAFVR_MIDAFVAL_LEN                                  RBA_REG_FR_UL(16)

/* RBA_REG_FR_RFMIDAFMR_MIDAFMSK (RW) */
#define RBA_REG_FR_RFMIDAFMR_MIDAFMSK_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFMIDAFMR_MIDAFMSK_LEN                                  RBA_REG_FR_UL(16)

/* RBA_REG_FR_RFFIDRFVR_FIDRFVAL (RW) */
#define RBA_REG_FR_RFFIDRFVR_FIDRFVAL_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFFIDRFVR_FIDRFVAL_LEN                                  RBA_REG_FR_UL(11)

/* RBA_REG_FR_RFFIDRFMR_FIDRFMSK (RW) */
#define RBA_REG_FR_RFFIDRFMR_FIDRFMSK_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFFIDRFMR_FIDRFMSK_LEN                                  RBA_REG_FR_UL(11)

/* RBA_REG_FR_RFRFCFR_SID (RW) */
#define RBA_REG_FR_RFRFCFR_SID_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFRFCFR_SID_LEN                                         RBA_REG_FR_UL(11)

/* RBA_REG_FR_RFRFCFR_SEL (RW) */
#define RBA_REG_FR_RFRFCFR_SEL_POS                                         RBA_REG_FR_UL(12)
#define RBA_REG_FR_RFRFCFR_SEL_LEN                                         RBA_REG_FR_UL(2)

/* RBA_REG_FR_RFRFCFR_IBD (RW) */
#define RBA_REG_FR_RFRFCFR_IBD_POS                                         RBA_REG_FR_UL(14)
#define RBA_REG_FR_RFRFCFR_IBD_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_RFRFCFR_WMD (WORZ) */
#define RBA_REG_FR_RFRFCFR_WMD_POS                                         RBA_REG_FR_UL(15)
#define RBA_REG_FR_RFRFCFR_WMD_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_RFRFCTR_F0EN (RW) */
#define RBA_REG_FR_RFRFCTR_F0EN_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFRFCTR_F0EN_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_RFRFCTR_F1EN (RW) */
#define RBA_REG_FR_RFRFCTR_F1EN_POS                                        RBA_REG_FR_UL(1)
#define RBA_REG_FR_RFRFCTR_F1EN_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_RFRFCTR_F2EN (RW) */
#define RBA_REG_FR_RFRFCTR_F2EN_POS                                        RBA_REG_FR_UL(2)
#define RBA_REG_FR_RFRFCTR_F2EN_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_RFRFCTR_F3EN (RW) */
#define RBA_REG_FR_RFRFCTR_F3EN_POS                                        RBA_REG_FR_UL(3)
#define RBA_REG_FR_RFRFCTR_F3EN_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_RFRFCTR_F0MD (RW) */
#define RBA_REG_FR_RFRFCTR_F0MD_POS                                        RBA_REG_FR_UL(8)
#define RBA_REG_FR_RFRFCTR_F0MD_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_RFRFCTR_F1MD (RW) */
#define RBA_REG_FR_RFRFCTR_F1MD_POS                                        RBA_REG_FR_UL(9)
#define RBA_REG_FR_RFRFCTR_F1MD_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_RFRFCTR_F2MD (RW) */
#define RBA_REG_FR_RFRFCTR_F2MD_POS                                        RBA_REG_FR_UL(10)
#define RBA_REG_FR_RFRFCTR_F2MD_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_RFRFCTR_F3MD (RW) */
#define RBA_REG_FR_RFRFCTR_F3MD_POS                                        RBA_REG_FR_UL(11)
#define RBA_REG_FR_RFRFCTR_F3MD_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_LDTXSLAR_LDYNTXSLOTA (RO) */
#define RBA_REG_FR_LDTXSLAR_LDYNTXSLOTA_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR_LDTXSLAR_LDYNTXSLOTA_LEN                                RBA_REG_FR_UL(11)

/* RBA_REG_FR_LDTXSLBR_LDYNTXSLOTB (RO) */
#define RBA_REG_FR_LDTXSLBR_LDYNTXSLOTB_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR_LDTXSLBR_LDYNTXSLOTB_LEN                                RBA_REG_FR_UL(11)

/* RBA_REG_FR_PCR0_STATIC_SLOT_LENGTH (RW) */
#define RBA_REG_FR_PCR0_STATIC_SLOT_LENGTH_POS                             RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR0_STATIC_SLOT_LENGTH_LEN                             RBA_REG_FR_UL(10)

/* RBA_REG_FR_PCR0_ACTION_POINT_OFFSET (RW) */
#define RBA_REG_FR_PCR0_ACTION_POINT_OFFSET_POS                            RBA_REG_FR_UL(10)
#define RBA_REG_FR_PCR0_ACTION_POINT_OFFSET_LEN                            RBA_REG_FR_UL(6)

/* RBA_REG_FR_PCR1_MACRO_AFTER_FIRST_STATIC_SLOT (RW) */
#define RBA_REG_FR_PCR1_MACRO_AFTER_FIRST_STATIC_SLOT_POS                  RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR1_MACRO_AFTER_FIRST_STATIC_SLOT_LEN                  RBA_REG_FR_UL(14)

/* RBA_REG_FR_PCR2_NUMBER_OF_STATIC_SLOTS (RW) */
#define RBA_REG_FR_PCR2_NUMBER_OF_STATIC_SLOTS_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR2_NUMBER_OF_STATIC_SLOTS_LEN                         RBA_REG_FR_UL(10)

/* RBA_REG_FR_PCR2_MINISLOT_AFTER_ACTION_POINT (RW) */
#define RBA_REG_FR_PCR2_MINISLOT_AFTER_ACTION_POINT_POS                    RBA_REG_FR_UL(10)
#define RBA_REG_FR_PCR2_MINISLOT_AFTER_ACTION_POINT_LEN                    RBA_REG_FR_UL(6)

/* RBA_REG_FR_PCR3_COLDSTART_ATTEMPTS (RW) */
#define RBA_REG_FR_PCR3_COLDSTART_ATTEMPTS_POS                             RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR3_COLDSTART_ATTEMPTS_LEN                             RBA_REG_FR_UL(5)

/* RBA_REG_FR_PCR3_MINISLOT_ACTION_POINT_OFFSET (RW) */
#define RBA_REG_FR_PCR3_MINISLOT_ACTION_POINT_OFFSET_POS                   RBA_REG_FR_UL(5)
#define RBA_REG_FR_PCR3_MINISLOT_ACTION_POINT_OFFSET_LEN                   RBA_REG_FR_UL(5)

/* RBA_REG_FR_PCR3_WAKEUP_SYMBOL_RX_LOW (RW) */
#define RBA_REG_FR_PCR3_WAKEUP_SYMBOL_RX_LOW_POS                           RBA_REG_FR_UL(10)
#define RBA_REG_FR_PCR3_WAKEUP_SYMBOL_RX_LOW_LEN                           RBA_REG_FR_UL(6)

/* RBA_REG_FR_PCR4_WAKEUP_SYMBOL_RX_WINDOW (RW) */
#define RBA_REG_FR_PCR4_WAKEUP_SYMBOL_RX_WINDOW_POS                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR4_WAKEUP_SYMBOL_RX_WINDOW_LEN                        RBA_REG_FR_UL(9)

/* RBA_REG_FR_PCR4_CAS_RX_LOW_MAX (RW) */
#define RBA_REG_FR_PCR4_CAS_RX_LOW_MAX_POS                                 RBA_REG_FR_UL(9)
#define RBA_REG_FR_PCR4_CAS_RX_LOW_MAX_LEN                                 RBA_REG_FR_UL(7)

/* RBA_REG_FR_PCR5_WAKEUP_SYMBOL_RX_IDLE (RW) */
#define RBA_REG_FR_PCR5_WAKEUP_SYMBOL_RX_IDLE_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR5_WAKEUP_SYMBOL_RX_IDLE_LEN                          RBA_REG_FR_UL(6)

/* RBA_REG_FR_PCR5_WAKEUP_SYMBOL_TX_LOW (RW) */
#define RBA_REG_FR_PCR5_WAKEUP_SYMBOL_TX_LOW_POS                           RBA_REG_FR_UL(6)
#define RBA_REG_FR_PCR5_WAKEUP_SYMBOL_TX_LOW_LEN                           RBA_REG_FR_UL(6)

/* RBA_REG_FR_PCR5_TSS_TRANSMITTER (RW) */
#define RBA_REG_FR_PCR5_TSS_TRANSMITTER_POS                                RBA_REG_FR_UL(12)
#define RBA_REG_FR_PCR5_TSS_TRANSMITTER_LEN                                RBA_REG_FR_UL(4)

/* RBA_REG_FR_PCR6_MACRO_INITIAL_OFFSET_A (RW) */
#define RBA_REG_FR_PCR6_MACRO_INITIAL_OFFSET_A_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR6_MACRO_INITIAL_OFFSET_A_LEN                         RBA_REG_FR_UL(7)

/* RBA_REG_FR_PCR6_SYMBOL_WINDOW_AFTER_ACTION_POINT (RW) */
#define RBA_REG_FR_PCR6_SYMBOL_WINDOW_AFTER_ACTION_POINT_POS               RBA_REG_FR_UL(7)
#define RBA_REG_FR_PCR6_SYMBOL_WINDOW_AFTER_ACTION_POINT_LEN               RBA_REG_FR_UL(8)

/* RBA_REG_FR_PCR7_MICRO_PER_MACRO_NOM_HALF (RW) */
#define RBA_REG_FR_PCR7_MICRO_PER_MACRO_NOM_HALF_POS                       RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR7_MICRO_PER_MACRO_NOM_HALF_LEN                       RBA_REG_FR_UL(7)

/* RBA_REG_FR_PCR7_DECODING_CORRECTION_B (RW) */
#define RBA_REG_FR_PCR7_DECODING_CORRECTION_B_POS                          RBA_REG_FR_UL(7)
#define RBA_REG_FR_PCR7_DECODING_CORRECTION_B_LEN                          RBA_REG_FR_UL(9)

/* RBA_REG_FR_PCR8_WAKEUP_SYMBOL_TX_IDLE (RW) */
#define RBA_REG_FR_PCR8_WAKEUP_SYMBOL_TX_IDLE_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR8_WAKEUP_SYMBOL_TX_IDLE_LEN                          RBA_REG_FR_UL(8)

/* RBA_REG_FR_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE (RW) */
#define RBA_REG_FR_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE_POS           RBA_REG_FR_UL(8)
#define RBA_REG_FR_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE_LEN           RBA_REG_FR_UL(4)

/* RBA_REG_FR_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_FATAL (RW) */
#define RBA_REG_FR_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_FATAL_POS             RBA_REG_FR_UL(12)
#define RBA_REG_FR_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_FATAL_LEN             RBA_REG_FR_UL(4)

/* RBA_REG_FR_PCR9_OFFSET_CORRECTION_OUT (RW) */
#define RBA_REG_FR_PCR9_OFFSET_CORRECTION_OUT_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR9_OFFSET_CORRECTION_OUT_LEN                          RBA_REG_FR_UL(14)

/* RBA_REG_FR_PCR9_SYMBOL_WINDOW_EXISTS (RW) */
#define RBA_REG_FR_PCR9_SYMBOL_WINDOW_EXISTS_POS                           RBA_REG_FR_UL(14)
#define RBA_REG_FR_PCR9_SYMBOL_WINDOW_EXISTS_LEN                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PCR9_MINISLOT_EXISTS (RW) */
#define RBA_REG_FR_PCR9_MINISLOT_EXISTS_POS                                RBA_REG_FR_UL(15)
#define RBA_REG_FR_PCR9_MINISLOT_EXISTS_LEN                                RBA_REG_FR_UL(1)

/* RBA_REG_FR_PCR10_MACRO_PER_CYCLE (RW) */
#define RBA_REG_FR_PCR10_MACRO_PER_CYCLE_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR10_MACRO_PER_CYCLE_LEN                               RBA_REG_FR_UL(14)

/* RBA_REG_FR_PCR10_WAKEUP_CHANNEL (RW) */
#define RBA_REG_FR_PCR10_WAKEUP_CHANNEL_POS                                RBA_REG_FR_UL(14)
#define RBA_REG_FR_PCR10_WAKEUP_CHANNEL_LEN                                RBA_REG_FR_UL(1)

/* RBA_REG_FR_PCR10_SINGLE_SLOT_ENABLED (RW) */
#define RBA_REG_FR_PCR10_SINGLE_SLOT_ENABLED_POS                           RBA_REG_FR_UL(15)
#define RBA_REG_FR_PCR10_SINGLE_SLOT_ENABLED_LEN                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_PCR11_OFFSET_CORRECTION_START (RW) */
#define RBA_REG_FR_PCR11_OFFSET_CORRECTION_START_POS                       RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR11_OFFSET_CORRECTION_START_LEN                       RBA_REG_FR_UL(14)

/* RBA_REG_FR_PCR11_KEY_SLOT_USED_FOR_SYNC (RW) */
#define RBA_REG_FR_PCR11_KEY_SLOT_USED_FOR_SYNC_POS                        RBA_REG_FR_UL(14)
#define RBA_REG_FR_PCR11_KEY_SLOT_USED_FOR_SYNC_LEN                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PCR11_KEY_SLOT_USED_FOR_STARTUP (RW) */
#define RBA_REG_FR_PCR11_KEY_SLOT_USED_FOR_STARTUP_POS                     RBA_REG_FR_UL(15)
#define RBA_REG_FR_PCR11_KEY_SLOT_USED_FOR_STARTUP_LEN                     RBA_REG_FR_UL(1)

/* RBA_REG_FR_PCR12_KEY_SLOT_HEADER_CRC (RW) */
#define RBA_REG_FR_PCR12_KEY_SLOT_HEADER_CRC_POS                           RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR12_KEY_SLOT_HEADER_CRC_LEN                           RBA_REG_FR_UL(11)

/* RBA_REG_FR_PCR12_ALLOW_PASSIVE_TO_ACTIVE (RW) */
#define RBA_REG_FR_PCR12_ALLOW_PASSIVE_TO_ACTIVE_POS                       RBA_REG_FR_UL(11)
#define RBA_REG_FR_PCR12_ALLOW_PASSIVE_TO_ACTIVE_LEN                       RBA_REG_FR_UL(5)

/* RBA_REG_FR_PCR13_STATIC_SLOT_AFTER_ACTION_POINT (RW) */
#define RBA_REG_FR_PCR13_STATIC_SLOT_AFTER_ACTION_POINT_POS                RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR13_STATIC_SLOT_AFTER_ACTION_POINT_LEN                RBA_REG_FR_UL(10)

/* RBA_REG_FR_PCR13_FIRST_MINISLOT_ACTION_POINT_OFFSET (RW) */
#define RBA_REG_FR_PCR13_FIRST_MINISLOT_ACTION_POINT_OFFSET_POS            RBA_REG_FR_UL(10)
#define RBA_REG_FR_PCR13_FIRST_MINISLOT_ACTION_POINT_OFFSET_LEN            RBA_REG_FR_UL(6)

/* RBA_REG_FR_PCR14_LISTEN_TIMEOUT (RW) */
#define RBA_REG_FR_PCR14_LISTEN_TIMEOUT_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR14_LISTEN_TIMEOUT_LEN                                RBA_REG_FR_UL(5)

/* RBA_REG_FR_PCR14_RATE_CORRECTION_OUT (RW) */
#define RBA_REG_FR_PCR14_RATE_CORRECTION_OUT_POS                           RBA_REG_FR_UL(5)
#define RBA_REG_FR_PCR14_RATE_CORRECTION_OUT_LEN                           RBA_REG_FR_UL(11)

/* RBA_REG_FR_PCR15_LISTEN_TIMEOUT (RW) */
#define RBA_REG_FR_PCR15_LISTEN_TIMEOUT_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR15_LISTEN_TIMEOUT_LEN                                RBA_REG_FR_UL(16)

/* RBA_REG_FR_PCR16_NOISE_LISTEN_TIMEOUT (RW) */
#define RBA_REG_FR_PCR16_NOISE_LISTEN_TIMEOUT_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR16_NOISE_LISTEN_TIMEOUT_LEN                          RBA_REG_FR_UL(9)

/* RBA_REG_FR_PCR16_MACRO_INITIAL_OFFSET_B (RW) */
#define RBA_REG_FR_PCR16_MACRO_INITIAL_OFFSET_B_POS                        RBA_REG_FR_UL(9)
#define RBA_REG_FR_PCR16_MACRO_INITIAL_OFFSET_B_LEN                        RBA_REG_FR_UL(7)

/* RBA_REG_FR_PCR17_NOISE_LISTEN_TIMEOUT (RW) */
#define RBA_REG_FR_PCR17_NOISE_LISTEN_TIMEOUT_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR17_NOISE_LISTEN_TIMEOUT_LEN                          RBA_REG_FR_UL(16)

/* RBA_REG_FR_PCR18_KEY_SLOT_ID (RW) */
#define RBA_REG_FR_PCR18_KEY_SLOT_ID_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR18_KEY_SLOT_ID_LEN                                   RBA_REG_FR_UL(10)

/* RBA_REG_FR_PCR18_WAKEUP_PATTERN (RW) */
#define RBA_REG_FR_PCR18_WAKEUP_PATTERN_POS                                RBA_REG_FR_UL(10)
#define RBA_REG_FR_PCR18_WAKEUP_PATTERN_LEN                                RBA_REG_FR_UL(6)

/* RBA_REG_FR_PCR19_PAYLOAD_LENGTH_STATIC (RW) */
#define RBA_REG_FR_PCR19_PAYLOAD_LENGTH_STATIC_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR19_PAYLOAD_LENGTH_STATIC_LEN                         RBA_REG_FR_UL(7)

/* RBA_REG_FR_PCR19_DECODING_CORRECTION_A (RW) */
#define RBA_REG_FR_PCR19_DECODING_CORRECTION_A_POS                         RBA_REG_FR_UL(7)
#define RBA_REG_FR_PCR19_DECODING_CORRECTION_A_LEN                         RBA_REG_FR_UL(9)

/* RBA_REG_FR_PCR20_MICRO_INITIAL_OFFSET_A (RW) */
#define RBA_REG_FR_PCR20_MICRO_INITIAL_OFFSET_A_POS                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR20_MICRO_INITIAL_OFFSET_A_LEN                        RBA_REG_FR_UL(8)

/* RBA_REG_FR_PCR20_MICRO_INITIAL_OFFSET_B (RW) */
#define RBA_REG_FR_PCR20_MICRO_INITIAL_OFFSET_B_POS                        RBA_REG_FR_UL(8)
#define RBA_REG_FR_PCR20_MICRO_INITIAL_OFFSET_B_LEN                        RBA_REG_FR_UL(8)

/* RBA_REG_FR_PCR21_LATEST_TX (RW) */
#define RBA_REG_FR_PCR21_LATEST_TX_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR21_LATEST_TX_LEN                                     RBA_REG_FR_UL(13)

/* RBA_REG_FR_PCR21_EXTERN_RATE_CORRECTION (RW) */
#define RBA_REG_FR_PCR21_EXTERN_RATE_CORRECTION_POS                        RBA_REG_FR_UL(13)
#define RBA_REG_FR_PCR21_EXTERN_RATE_CORRECTION_LEN                        RBA_REG_FR_UL(3)

/* RBA_REG_FR_PCR22_MICRO_PER_CYCLE (RW) */
#define RBA_REG_FR_PCR22_MICRO_PER_CYCLE_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR22_MICRO_PER_CYCLE_LEN                               RBA_REG_FR_UL(4)

/* RBA_REG_FR_PCR22_COMP_ACCEPTED_STARTUP_RANGE_A (RW) */
#define RBA_REG_FR_PCR22_COMP_ACCEPTED_STARTUP_RANGE_A_POS                 RBA_REG_FR_UL(4)
#define RBA_REG_FR_PCR22_COMP_ACCEPTED_STARTUP_RANGE_A_LEN                 RBA_REG_FR_UL(11)

/* RBA_REG_FR_PCR23_MICRO_PER_CYCLE (RW) */
#define RBA_REG_FR_PCR23_MICRO_PER_CYCLE_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR23_MICRO_PER_CYCLE_LEN                               RBA_REG_FR_UL(16)

/* RBA_REG_FR_PCR24_MICRO_PER_CYCLE_MIN (RW) */
#define RBA_REG_FR_PCR24_MICRO_PER_CYCLE_MIN_POS                           RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR24_MICRO_PER_CYCLE_MIN_LEN                           RBA_REG_FR_UL(4)

/* RBA_REG_FR_PCR24_MAX_PAYLOAD_LENGTH_DYNAMIC (RW) */
#define RBA_REG_FR_PCR24_MAX_PAYLOAD_LENGTH_DYNAMIC_POS                    RBA_REG_FR_UL(4)
#define RBA_REG_FR_PCR24_MAX_PAYLOAD_LENGTH_DYNAMIC_LEN                    RBA_REG_FR_UL(7)

/* RBA_REG_FR_PCR24_CLUSTER_DRIFT_DAMPING (RW) */
#define RBA_REG_FR_PCR24_CLUSTER_DRIFT_DAMPING_POS                         RBA_REG_FR_UL(11)
#define RBA_REG_FR_PCR24_CLUSTER_DRIFT_DAMPING_LEN                         RBA_REG_FR_UL(5)

/* RBA_REG_FR_PCR25_MICRO_PER_CYCLE_MIN (RW) */
#define RBA_REG_FR_PCR25_MICRO_PER_CYCLE_MIN_POS                           RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR25_MICRO_PER_CYCLE_MIN_LEN                           RBA_REG_FR_UL(16)

/* RBA_REG_FR_PCR26_MICRO_PER_CYCLE_MAX (RW) */
#define RBA_REG_FR_PCR26_MICRO_PER_CYCLE_MAX_POS                           RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR26_MICRO_PER_CYCLE_MAX_LEN                           RBA_REG_FR_UL(4)

/* RBA_REG_FR_PCR26_COMP_ACCEPTED_STARTUP_RANGE_B (RW) */
#define RBA_REG_FR_PCR26_COMP_ACCEPTED_STARTUP_RANGE_B_POS                 RBA_REG_FR_UL(4)
#define RBA_REG_FR_PCR26_COMP_ACCEPTED_STARTUP_RANGE_B_LEN                 RBA_REG_FR_UL(11)

/* RBA_REG_FR_PCR26_ALLOW_HALT_DUE_TO_CLOCK (RW) */
#define RBA_REG_FR_PCR26_ALLOW_HALT_DUE_TO_CLOCK_POS                       RBA_REG_FR_UL(15)
#define RBA_REG_FR_PCR26_ALLOW_HALT_DUE_TO_CLOCK_LEN                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PCR27_MICRO_PER_CYCLE_MAX (RW) */
#define RBA_REG_FR_PCR27_MICRO_PER_CYCLE_MAX_POS                           RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR27_MICRO_PER_CYCLE_MAX_LEN                           RBA_REG_FR_UL(16)

/* RBA_REG_FR_PCR28_MACRO_AFTER_OFFSET_CORRECTION (RW) */
#define RBA_REG_FR_PCR28_MACRO_AFTER_OFFSET_CORRECTION_POS                 RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR28_MACRO_AFTER_OFFSET_CORRECTION_LEN                 RBA_REG_FR_UL(14)

/* RBA_REG_FR_PCR28_DYNAMIC_SLOT_IDLE_PHASE (RW) */
#define RBA_REG_FR_PCR28_DYNAMIC_SLOT_IDLE_PHASE_POS                       RBA_REG_FR_UL(14)
#define RBA_REG_FR_PCR28_DYNAMIC_SLOT_IDLE_PHASE_LEN                       RBA_REG_FR_UL(2)

/* RBA_REG_FR_PCR29_MINISLOTS_MAX (RW) */
#define RBA_REG_FR_PCR29_MINISLOTS_MAX_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR29_MINISLOTS_MAX_LEN                                 RBA_REG_FR_UL(13)

/* RBA_REG_FR_PCR29_EXTERN_OFFSET_CORRECTION (RW) */
#define RBA_REG_FR_PCR29_EXTERN_OFFSET_CORRECTION_POS                      RBA_REG_FR_UL(13)
#define RBA_REG_FR_PCR29_EXTERN_OFFSET_CORRECTION_LEN                      RBA_REG_FR_UL(3)

/* RBA_REG_FR_PCR30_SYNC_NODE_MAX (RW) */
#define RBA_REG_FR_PCR30_SYNC_NODE_MAX_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR_PCR30_SYNC_NODE_MAX_LEN                                 RBA_REG_FR_UL(4)

/* RBA_REG_FR_STPWR_STPW (RW) */
#define RBA_REG_FR_STPWR_STPW_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_STPWR_STPW_LEN                                          RBA_REG_FR_UL(16)

/* RBA_REG_FR_PEOER_CYC_EE (RW) */
#define RBA_REG_FR_PEOER_CYC_EE_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_PEOER_CYC_EE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_PEOER_TIM1_EE (RW) */
#define RBA_REG_FR_PEOER_TIM1_EE_POS                                       RBA_REG_FR_UL(1)
#define RBA_REG_FR_PEOER_TIM1_EE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PEOER_TIM2_EE (RW) */
#define RBA_REG_FR_PEOER_TIM2_EE_POS                                       RBA_REG_FR_UL(2)
#define RBA_REG_FR_PEOER_TIM2_EE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_PEOER_STPW_EN (RW) */
#define RBA_REG_FR_PEOER_STPW_EN_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR_PEOER_STPW_EN_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR_RFSDOR_SDO (RW) */
#define RBA_REG_FR_RFSDOR_SDO_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFSDOR_SDO_LEN                                          RBA_REG_FR_UL(16)

/* RBA_REG_FR_RFSYMBADHR_SMBA (RW) */
#define RBA_REG_FR_RFSYMBADHR_SMBA_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFSYMBADHR_SMBA_LEN                                     RBA_REG_FR_UL(16)

/* RBA_REG_FR_RFSYMBADLR_SMBA (RW) */
#define RBA_REG_FR_RFSYMBADLR_SMBA_POS                                     RBA_REG_FR_UL(4)
#define RBA_REG_FR_RFSYMBADLR_SMBA_LEN                                     RBA_REG_FR_UL(12)

/* RBA_REG_FR_RFPTR_PTD (RW) */
#define RBA_REG_FR_RFPTR_PTD_POS                                           RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFPTR_PTD_LEN                                           RBA_REG_FR_UL(14)

/* RBA_REG_FR_RFFLPCR_FLA_OR_PCA (RW) */
#define RBA_REG_FR_RFFLPCR_FLA_OR_PCA_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFFLPCR_FLA_OR_PCA_LEN                                  RBA_REG_FR_UL(8)

/* RBA_REG_FR_RFFLPCR_FLB_OR_PCB (RW) */
#define RBA_REG_FR_RFFLPCR_FLB_OR_PCB_POS                                  RBA_REG_FR_UL(8)
#define RBA_REG_FR_RFFLPCR_FLB_OR_PCB_LEN                                  RBA_REG_FR_UL(8)

/* RBA_REG_FR_EEIFER_DRCE_IE (RW) */
#define RBA_REG_FR_EEIFER_DRCE_IE_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR_EEIFER_DRCE_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_EEIFER_DRNE_IE (RW) */
#define RBA_REG_FR_EEIFER_DRNE_IE_POS                                      RBA_REG_FR_UL(1)
#define RBA_REG_FR_EEIFER_DRNE_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_EEIFER_LRCE_IE (RW) */
#define RBA_REG_FR_EEIFER_LRCE_IE_POS                                      RBA_REG_FR_UL(2)
#define RBA_REG_FR_EEIFER_LRCE_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_EEIFER_LRNE_IE (RW) */
#define RBA_REG_FR_EEIFER_LRNE_IE_POS                                      RBA_REG_FR_UL(3)
#define RBA_REG_FR_EEIFER_LRNE_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_EEIFER_DRCE_IF (W1C) */
#define RBA_REG_FR_EEIFER_DRCE_IF_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR_EEIFER_DRCE_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_EEIFER_DRNE_IF (W1C) */
#define RBA_REG_FR_EEIFER_DRNE_IF_POS                                      RBA_REG_FR_UL(9)
#define RBA_REG_FR_EEIFER_DRNE_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_EEIFER_LRCE_IF (W1C) */
#define RBA_REG_FR_EEIFER_LRCE_IF_POS                                      RBA_REG_FR_UL(10)
#define RBA_REG_FR_EEIFER_LRCE_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_EEIFER_LRNE_IF (W1C) */
#define RBA_REG_FR_EEIFER_LRNE_IF_POS                                      RBA_REG_FR_UL(11)
#define RBA_REG_FR_EEIFER_LRNE_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_EEIFER_DRCE_OF (W1C) */
#define RBA_REG_FR_EEIFER_DRCE_OF_POS                                      RBA_REG_FR_UL(12)
#define RBA_REG_FR_EEIFER_DRCE_OF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_EEIFER_DRNE_OF (W1C) */
#define RBA_REG_FR_EEIFER_DRNE_OF_POS                                      RBA_REG_FR_UL(13)
#define RBA_REG_FR_EEIFER_DRNE_OF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_EEIFER_LRCE_OF (W1C) */
#define RBA_REG_FR_EEIFER_LRCE_OF_POS                                      RBA_REG_FR_UL(14)
#define RBA_REG_FR_EEIFER_LRCE_OF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_EEIFER_LRNE_OF (W1C) */
#define RBA_REG_FR_EEIFER_LRNE_OF_POS                                      RBA_REG_FR_UL(15)
#define RBA_REG_FR_EEIFER_LRNE_OF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR_EERICR_EIE (RW) */
#define RBA_REG_FR_EERICR_EIE_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_EERICR_EIE_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_EERICR_EIM (RW) */
#define RBA_REG_FR_EERICR_EIM_POS                                          RBA_REG_FR_UL(1)
#define RBA_REG_FR_EERICR_EIM_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_EERICR_ERM (RW) */
#define RBA_REG_FR_EERICR_ERM_POS                                          RBA_REG_FR_UL(4)
#define RBA_REG_FR_EERICR_ERM_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_EERICR_ERS (RW) */
#define RBA_REG_FR_EERICR_ERS_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR_EERICR_ERS_LEN                                          RBA_REG_FR_UL(2)

/* RBA_REG_FR_EERICR_BSY (RO) */
#define RBA_REG_FR_EERICR_BSY_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR_EERICR_BSY_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR_EERAR_ADDR (RO) */
#define RBA_REG_FR_EERAR_ADDR_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_EERAR_ADDR_LEN                                          RBA_REG_FR_UL(12)

/* RBA_REG_FR_EERAR_BANK (RO) */
#define RBA_REG_FR_EERAR_BANK_POS                                          RBA_REG_FR_UL(12)
#define RBA_REG_FR_EERAR_BANK_LEN                                          RBA_REG_FR_UL(3)

/* RBA_REG_FR_EERAR_MID (RO) */
#define RBA_REG_FR_EERAR_MID_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR_EERAR_MID_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_EERDR_DATA (RO) */
#define RBA_REG_FR_EERDR_DATA_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_EERDR_DATA_LEN                                          RBA_REG_FR_UL(16)

/* RBA_REG_FR_EERCR_CODE (RO) */
#define RBA_REG_FR_EERCR_CODE_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_EERCR_CODE_LEN                                          RBA_REG_FR_UL(5)

/* RBA_REG_FR_EEIAR_ADDR (RW) */
#define RBA_REG_FR_EEIAR_ADDR_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_EEIAR_ADDR_LEN                                          RBA_REG_FR_UL(12)

/* RBA_REG_FR_EEIAR_BANK (RW) */
#define RBA_REG_FR_EEIAR_BANK_POS                                          RBA_REG_FR_UL(12)
#define RBA_REG_FR_EEIAR_BANK_LEN                                          RBA_REG_FR_UL(3)

/* RBA_REG_FR_EEIAR_MID (RW) */
#define RBA_REG_FR_EEIAR_MID_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR_EEIAR_MID_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR_EEIDR_DATA (RW) */
#define RBA_REG_FR_EEIDR_DATA_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_EEIDR_DATA_LEN                                          RBA_REG_FR_UL(16)

/* RBA_REG_FR_EEICR_CODE (RW) */
#define RBA_REG_FR_EEICR_CODE_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR_EEICR_CODE_LEN                                          RBA_REG_FR_UL(5)

/* RBA_REG_FR_MBCCSRx_MBIF (W1C) */
#define RBA_REG_FR_MBCCSRx_MBIF_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_MBCCSRx_MBIF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCSRx_LCKS (RO) */
#define RBA_REG_FR_MBCCSRx_LCKS_POS                                        RBA_REG_FR_UL(1)
#define RBA_REG_FR_MBCCSRx_LCKS_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCSRx_EDS (RO) */
#define RBA_REG_FR_MBCCSRx_EDS_POS                                         RBA_REG_FR_UL(2)
#define RBA_REG_FR_MBCCSRx_EDS_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCSRx_DVAL (RO) */
#define RBA_REG_FR_MBCCSRx_DVAL_POS                                        RBA_REG_FR_UL(3)
#define RBA_REG_FR_MBCCSRx_DVAL_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCSRx_DUP (RO) */
#define RBA_REG_FR_MBCCSRx_DUP_POS                                         RBA_REG_FR_UL(4)
#define RBA_REG_FR_MBCCSRx_DUP_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCSRx_MBIE (RW) */
#define RBA_REG_FR_MBCCSRx_MBIE_POS                                        RBA_REG_FR_UL(8)
#define RBA_REG_FR_MBCCSRx_MBIE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCSRx_LCKT (WORZ) */
#define RBA_REG_FR_MBCCSRx_LCKT_POS                                        RBA_REG_FR_UL(9)
#define RBA_REG_FR_MBCCSRx_LCKT_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCSRx_EDT (WO) */
#define RBA_REG_FR_MBCCSRx_EDT_POS                                         RBA_REG_FR_UL(10)
#define RBA_REG_FR_MBCCSRx_EDT_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCSRx_CMT (RW) */
#define RBA_REG_FR_MBCCSRx_CMT_POS                                         RBA_REG_FR_UL(11)
#define RBA_REG_FR_MBCCSRx_CMT_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCSRx_MTD (RW) */
#define RBA_REG_FR_MBCCSRx_MTD_POS                                         RBA_REG_FR_UL(12)
#define RBA_REG_FR_MBCCSRx_MTD_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCFRx_CCFVAL (RW) */
#define RBA_REG_FR_MBCCFRx_CCFVAL_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR_MBCCFRx_CCFVAL_LEN                                      RBA_REG_FR_UL(6)

/* RBA_REG_FR_MBCCFRx_CCFMSK (RW) */
#define RBA_REG_FR_MBCCFRx_CCFMSK_POS                                      RBA_REG_FR_UL(6)
#define RBA_REG_FR_MBCCFRx_CCFMSK_LEN                                      RBA_REG_FR_UL(6)

/* RBA_REG_FR_MBCCFRx_CCFE (RW) */
#define RBA_REG_FR_MBCCFRx_CCFE_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR_MBCCFRx_CCFE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCFRx_CHB (RW) */
#define RBA_REG_FR_MBCCFRx_CHB_POS                                         RBA_REG_FR_UL(13)
#define RBA_REG_FR_MBCCFRx_CHB_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCFRx_CHA (RW) */
#define RBA_REG_FR_MBCCFRx_CHA_POS                                         RBA_REG_FR_UL(14)
#define RBA_REG_FR_MBCCFRx_CHA_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBCCFRx_MTM (RW) */
#define RBA_REG_FR_MBCCFRx_MTM_POS                                         RBA_REG_FR_UL(15)
#define RBA_REG_FR_MBCCFRx_MTM_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR_MBFIDRx_FID (RW) */
#define RBA_REG_FR_MBFIDRx_FID_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR_MBFIDRx_FID_LEN                                         RBA_REG_FR_UL(11)

/* RBA_REG_FR_MBIDXRx_MBIDX (RW) */
#define RBA_REG_FR_MBIDXRx_MBIDX_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR_MBIDXRx_MBIDX_LEN                                       RBA_REG_FR_UL(8)

/* RBA_REG_FR_MBDORx_MBDO (RW) */
#define RBA_REG_FR_MBDORx_MBDO_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR_MBDORx_MBDO_LEN                                         RBA_REG_FR_UL(16)

/* RBA_REG_FR_LEETRx_LEETD (RW) */
#define RBA_REG_FR_LEETRx_LEETD_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR_LEETRx_LEETD_LEN                                        RBA_REG_FR_UL(16)

/* RBA_REG_FR0_MVR_PEVER (RO) */
#define RBA_REG_FR0_MVR_PEVER_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR0_MVR_PEVER_LEN                                          RBA_REG_FR_UL(8)

/* RBA_REG_FR0_MVR_CHIVER (RO) */
#define RBA_REG_FR0_MVR_CHIVER_POS                                         RBA_REG_FR_UL(8)
#define RBA_REG_FR0_MVR_CHIVER_LEN                                         RBA_REG_FR_UL(8)

/* RBA_REG_FR0_MCR_BITRATE (RW) */
#define RBA_REG_FR0_MCR_BITRATE_POS                                        RBA_REG_FR_UL(1)
#define RBA_REG_FR0_MCR_BITRATE_LEN                                        RBA_REG_FR_UL(3)

/* RBA_REG_FR0_MCR_CLKSEL (RW) */
#define RBA_REG_FR0_MCR_CLKSEL_POS                                         RBA_REG_FR_UL(4)
#define RBA_REG_FR0_MCR_CLKSEL_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MCR_FAM (RW) */
#define RBA_REG_FR0_MCR_FAM_POS                                            RBA_REG_FR_UL(6)
#define RBA_REG_FR0_MCR_FAM_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MCR_FUM (RW) */
#define RBA_REG_FR0_MCR_FUM_POS                                            RBA_REG_FR_UL(7)
#define RBA_REG_FR0_MCR_FUM_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MCR_ECCE (RW) */
#define RBA_REG_FR0_MCR_ECCE_POS                                           RBA_REG_FR_UL(9)
#define RBA_REG_FR0_MCR_ECCE_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MCR_SFFE (RW) */
#define RBA_REG_FR0_MCR_SFFE_POS                                           RBA_REG_FR_UL(10)
#define RBA_REG_FR0_MCR_SFFE_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MCR_CHA (RW) */
#define RBA_REG_FR0_MCR_CHA_POS                                            RBA_REG_FR_UL(11)
#define RBA_REG_FR0_MCR_CHA_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MCR_CHB (RW) */
#define RBA_REG_FR0_MCR_CHB_POS                                            RBA_REG_FR_UL(12)
#define RBA_REG_FR0_MCR_CHB_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MCR_SCM (RW) */
#define RBA_REG_FR0_MCR_SCM_POS                                            RBA_REG_FR_UL(13)
#define RBA_REG_FR0_MCR_SCM_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MCR_SBFF (RW) */
#define RBA_REG_FR0_MCR_SBFF_POS                                           RBA_REG_FR_UL(14)
#define RBA_REG_FR0_MCR_SBFF_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MCR_MEN (RW) */
#define RBA_REG_FR0_MCR_MEN_POS                                            RBA_REG_FR_UL(15)
#define RBA_REG_FR0_MCR_MEN_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SYMBADHR_SMBA (RW) */
#define RBA_REG_FR0_SYMBADHR_SMBA_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SYMBADHR_SMBA_LEN                                      RBA_REG_FR_UL(16)

/* RBA_REG_FR0_SYMBADLR_SMBA (RW) */
#define RBA_REG_FR0_SYMBADLR_SMBA_POS                                      RBA_REG_FR_UL(4)
#define RBA_REG_FR0_SYMBADLR_SMBA_LEN                                      RBA_REG_FR_UL(12)

/* RBA_REG_FR0_STBSCR_STBPSEL (RW) */
#define RBA_REG_FR0_STBSCR_STBPSEL_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR0_STBSCR_STBPSEL_LEN                                     RBA_REG_FR_UL(2)

/* RBA_REG_FR0_STBSCR_ENB (RW) */
#define RBA_REG_FR0_STBSCR_ENB_POS                                         RBA_REG_FR_UL(4)
#define RBA_REG_FR0_STBSCR_ENB_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_STBSCR_SEL (RW) */
#define RBA_REG_FR0_STBSCR_SEL_POS                                         RBA_REG_FR_UL(8)
#define RBA_REG_FR0_STBSCR_SEL_LEN                                         RBA_REG_FR_UL(4)

/* RBA_REG_FR0_STBSCR_WMD (WORZ) */
#define RBA_REG_FR0_STBSCR_WMD_POS                                         RBA_REG_FR_UL(15)
#define RBA_REG_FR0_STBSCR_WMD_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBDSR_MBSEG1DS (RW) */
#define RBA_REG_FR0_MBDSR_MBSEG1DS_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR0_MBDSR_MBSEG1DS_LEN                                     RBA_REG_FR_UL(7)

/* RBA_REG_FR0_MBDSR_MBSEG2DS (RW) */
#define RBA_REG_FR0_MBDSR_MBSEG2DS_POS                                     RBA_REG_FR_UL(8)
#define RBA_REG_FR0_MBDSR_MBSEG2DS_LEN                                     RBA_REG_FR_UL(7)

/* RBA_REG_FR0_MBSSUTR_LAST_MB_UTIL (RW) */
#define RBA_REG_FR0_MBSSUTR_LAST_MB_UTIL_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR0_MBSSUTR_LAST_MB_UTIL_LEN                               RBA_REG_FR_UL(7)

/* RBA_REG_FR0_MBSSUTR_LAST_MB_SEG1 (RW) */
#define RBA_REG_FR0_MBSSUTR_LAST_MB_SEG1_POS                               RBA_REG_FR_UL(8)
#define RBA_REG_FR0_MBSSUTR_LAST_MB_SEG1_LEN                               RBA_REG_FR_UL(7)

/* RBA_REG_FR0_PEDRAR_DAD (RO) */
#define RBA_REG_FR0_PEDRAR_DAD_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PEDRAR_DAD_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PEDRAR_ADDR (RW) */
#define RBA_REG_FR0_PEDRAR_ADDR_POS                                        RBA_REG_FR_UL(1)
#define RBA_REG_FR0_PEDRAR_ADDR_LEN                                        RBA_REG_FR_UL(11)

/* RBA_REG_FR0_PEDRAR_INST (RW) */
#define RBA_REG_FR0_PEDRAR_INST_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR0_PEDRAR_INST_LEN                                        RBA_REG_FR_UL(4)

/* RBA_REG_FR0_PEDRDR_DATA (RW) */
#define RBA_REG_FR0_PEDRDR_DATA_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PEDRDR_DATA_LEN                                        RBA_REG_FR_UL(16)

/* RBA_REG_FR0_POCR_POCCMD (RW) */
#define RBA_REG_FR0_POCR_POCCMD_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR0_POCR_POCCMD_LEN                                        RBA_REG_FR_UL(4)

/* RBA_REG_FR0_POCR_BSY_WMC (RW) */
#define RBA_REG_FR0_POCR_BSY_WMC_POS                                       RBA_REG_FR_UL(7)
#define RBA_REG_FR0_POCR_BSY_WMC_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_POCR_ERC_AP (RW) */
#define RBA_REG_FR0_POCR_ERC_AP_POS                                        RBA_REG_FR_UL(8)
#define RBA_REG_FR0_POCR_ERC_AP_LEN                                        RBA_REG_FR_UL(2)

/* RBA_REG_FR0_POCR_EOC_AP (RW) */
#define RBA_REG_FR0_POCR_EOC_AP_POS                                        RBA_REG_FR_UL(10)
#define RBA_REG_FR0_POCR_EOC_AP_LEN                                        RBA_REG_FR_UL(2)

/* RBA_REG_FR0_POCR_WME (WORZ) */
#define RBA_REG_FR0_POCR_WME_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR0_POCR_WME_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_TBIE (RW) */
#define RBA_REG_FR0_GIFER_TBIE_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_GIFER_TBIE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_RBIE (RW) */
#define RBA_REG_FR0_GIFER_RBIE_POS                                         RBA_REG_FR_UL(1)
#define RBA_REG_FR0_GIFER_RBIE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_FAFAIE (RW) */
#define RBA_REG_FR0_GIFER_FAFAIE_POS                                       RBA_REG_FR_UL(2)
#define RBA_REG_FR0_GIFER_FAFAIE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_FAFBIE (RW) */
#define RBA_REG_FR0_GIFER_FAFBIE_POS                                       RBA_REG_FR_UL(3)
#define RBA_REG_FR0_GIFER_FAFBIE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_WUPIE (RW) */
#define RBA_REG_FR0_GIFER_WUPIE_POS                                        RBA_REG_FR_UL(4)
#define RBA_REG_FR0_GIFER_WUPIE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_CHIE (RW) */
#define RBA_REG_FR0_GIFER_CHIE_POS                                         RBA_REG_FR_UL(5)
#define RBA_REG_FR0_GIFER_CHIE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_PRIE (RW) */
#define RBA_REG_FR0_GIFER_PRIE_POS                                         RBA_REG_FR_UL(6)
#define RBA_REG_FR0_GIFER_PRIE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_MIE (RW) */
#define RBA_REG_FR0_GIFER_MIE_POS                                          RBA_REG_FR_UL(7)
#define RBA_REG_FR0_GIFER_MIE_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_TBIF (RO) */
#define RBA_REG_FR0_GIFER_TBIF_POS                                         RBA_REG_FR_UL(8)
#define RBA_REG_FR0_GIFER_TBIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_RBIF (RO) */
#define RBA_REG_FR0_GIFER_RBIF_POS                                         RBA_REG_FR_UL(9)
#define RBA_REG_FR0_GIFER_RBIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_FAFAIF (W1C) */
#define RBA_REG_FR0_GIFER_FAFAIF_POS                                       RBA_REG_FR_UL(10)
#define RBA_REG_FR0_GIFER_FAFAIF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_FAFBIF (W1C) */
#define RBA_REG_FR0_GIFER_FAFBIF_POS                                       RBA_REG_FR_UL(11)
#define RBA_REG_FR0_GIFER_FAFBIF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_WUPIF (W1C) */
#define RBA_REG_FR0_GIFER_WUPIF_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR0_GIFER_WUPIF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_CHIF (RO) */
#define RBA_REG_FR0_GIFER_CHIF_POS                                         RBA_REG_FR_UL(13)
#define RBA_REG_FR0_GIFER_CHIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_PRIF (RO) */
#define RBA_REG_FR0_GIFER_PRIF_POS                                         RBA_REG_FR_UL(14)
#define RBA_REG_FR0_GIFER_PRIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_GIFER_MIF (RO) */
#define RBA_REG_FR0_GIFER_MIF_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR0_GIFER_MIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_CYS_IF (W1C) */
#define RBA_REG_FR0_PIFR0_CYS_IF_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PIFR0_CYS_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_TI1_IF (W1C) */
#define RBA_REG_FR0_PIFR0_TI1_IF_POS                                       RBA_REG_FR_UL(1)
#define RBA_REG_FR0_PIFR0_TI1_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_TI2_IF (W1C) */
#define RBA_REG_FR0_PIFR0_TI2_IF_POS                                       RBA_REG_FR_UL(2)
#define RBA_REG_FR0_PIFR0_TI2_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_TBVA_IF (W1C) */
#define RBA_REG_FR0_PIFR0_TBVA_IF_POS                                      RBA_REG_FR_UL(3)
#define RBA_REG_FR0_PIFR0_TBVA_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_TBVB_IF (W1C) */
#define RBA_REG_FR0_PIFR0_TBVB_IF_POS                                      RBA_REG_FR_UL(4)
#define RBA_REG_FR0_PIFR0_TBVB_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_LTXA_IF (W1C) */
#define RBA_REG_FR0_PIFR0_LTXA_IF_POS                                      RBA_REG_FR_UL(5)
#define RBA_REG_FR0_PIFR0_LTXA_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_LTXB_IF (W1C) */
#define RBA_REG_FR0_PIFR0_LTXB_IF_POS                                      RBA_REG_FR_UL(6)
#define RBA_REG_FR0_PIFR0_LTXB_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_MTX_IF (W1C) */
#define RBA_REG_FR0_PIFR0_MTX_IF_POS                                       RBA_REG_FR_UL(7)
#define RBA_REG_FR0_PIFR0_MTX_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_MXS_IF (W1C) */
#define RBA_REG_FR0_PIFR0_MXS_IF_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR0_PIFR0_MXS_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_CCL_IF (W1C) */
#define RBA_REG_FR0_PIFR0_CCL_IF_POS                                       RBA_REG_FR_UL(9)
#define RBA_REG_FR0_PIFR0_CCL_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_MOC_IF (W1C) */
#define RBA_REG_FR0_PIFR0_MOC_IF_POS                                       RBA_REG_FR_UL(10)
#define RBA_REG_FR0_PIFR0_MOC_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_MRC_IF (W1C) */
#define RBA_REG_FR0_PIFR0_MRC_IF_POS                                       RBA_REG_FR_UL(11)
#define RBA_REG_FR0_PIFR0_MRC_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_CSA_IF (W1C) */
#define RBA_REG_FR0_PIFR0_CSA_IF_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR0_PIFR0_CSA_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_ILCF_IF (W1C) */
#define RBA_REG_FR0_PIFR0_ILCF_IF_POS                                      RBA_REG_FR_UL(13)
#define RBA_REG_FR0_PIFR0_ILCF_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_INTL_IF (W1C) */
#define RBA_REG_FR0_PIFR0_INTL_IF_POS                                      RBA_REG_FR_UL(14)
#define RBA_REG_FR0_PIFR0_INTL_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR0_FATL_IF (W1C) */
#define RBA_REG_FR0_PIFR0_FATL_IF_POS                                      RBA_REG_FR_UL(15)
#define RBA_REG_FR0_PIFR0_FATL_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR1_ODT_IF (W1C) */
#define RBA_REG_FR0_PIFR1_ODT_IF_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR0_PIFR1_ODT_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR1_EVT_IF (W1C) */
#define RBA_REG_FR0_PIFR1_EVT_IF_POS                                       RBA_REG_FR_UL(5)
#define RBA_REG_FR0_PIFR1_EVT_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR1_SSI0_IF (W1C) */
#define RBA_REG_FR0_PIFR1_SSI0_IF_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR0_PIFR1_SSI0_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR1_SSI1_IF (W1C) */
#define RBA_REG_FR0_PIFR1_SSI1_IF_POS                                      RBA_REG_FR_UL(9)
#define RBA_REG_FR0_PIFR1_SSI1_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR1_SSI2_IF (W1C) */
#define RBA_REG_FR0_PIFR1_SSI2_IF_POS                                      RBA_REG_FR_UL(10)
#define RBA_REG_FR0_PIFR1_SSI2_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR1_SSI3_IF (W1C) */
#define RBA_REG_FR0_PIFR1_SSI3_IF_POS                                      RBA_REG_FR_UL(11)
#define RBA_REG_FR0_PIFR1_SSI3_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR1_PSC_IF (W1C) */
#define RBA_REG_FR0_PIFR1_PSC_IF_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR0_PIFR1_PSC_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR1_PECF_IF (W1C) */
#define RBA_REG_FR0_PIFR1_PECF_IF_POS                                      RBA_REG_FR_UL(13)
#define RBA_REG_FR0_PIFR1_PECF_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR1_IPC_IF (W1C) */
#define RBA_REG_FR0_PIFR1_IPC_IF_POS                                       RBA_REG_FR_UL(14)
#define RBA_REG_FR0_PIFR1_IPC_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIFR1_EMC_IF (W1C) */
#define RBA_REG_FR0_PIFR1_EMC_IF_POS                                       RBA_REG_FR_UL(15)
#define RBA_REG_FR0_PIFR1_EMC_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_CYS_IE (RW) */
#define RBA_REG_FR0_PIER0_CYS_IE_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PIER0_CYS_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_TI1_IE (RW) */
#define RBA_REG_FR0_PIER0_TI1_IE_POS                                       RBA_REG_FR_UL(1)
#define RBA_REG_FR0_PIER0_TI1_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_TI2_IE (RW) */
#define RBA_REG_FR0_PIER0_TI2_IE_POS                                       RBA_REG_FR_UL(2)
#define RBA_REG_FR0_PIER0_TI2_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_TBVA_IE (RW) */
#define RBA_REG_FR0_PIER0_TBVA_IE_POS                                      RBA_REG_FR_UL(3)
#define RBA_REG_FR0_PIER0_TBVA_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_TBVB_IE (RW) */
#define RBA_REG_FR0_PIER0_TBVB_IE_POS                                      RBA_REG_FR_UL(4)
#define RBA_REG_FR0_PIER0_TBVB_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_LTXA_IE (RW) */
#define RBA_REG_FR0_PIER0_LTXA_IE_POS                                      RBA_REG_FR_UL(5)
#define RBA_REG_FR0_PIER0_LTXA_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_LTXB_IE (RW) */
#define RBA_REG_FR0_PIER0_LTXB_IE_POS                                      RBA_REG_FR_UL(6)
#define RBA_REG_FR0_PIER0_LTXB_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_MTX_IE (RW) */
#define RBA_REG_FR0_PIER0_MTX_IE_POS                                       RBA_REG_FR_UL(7)
#define RBA_REG_FR0_PIER0_MTX_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_MXS_IE (RW) */
#define RBA_REG_FR0_PIER0_MXS_IE_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR0_PIER0_MXS_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_CCL_IE (RW) */
#define RBA_REG_FR0_PIER0_CCL_IE_POS                                       RBA_REG_FR_UL(9)
#define RBA_REG_FR0_PIER0_CCL_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_MOC_IE (RW) */
#define RBA_REG_FR0_PIER0_MOC_IE_POS                                       RBA_REG_FR_UL(10)
#define RBA_REG_FR0_PIER0_MOC_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_MRC_IE (RW) */
#define RBA_REG_FR0_PIER0_MRC_IE_POS                                       RBA_REG_FR_UL(11)
#define RBA_REG_FR0_PIER0_MRC_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_CSA_IE (RW) */
#define RBA_REG_FR0_PIER0_CSA_IE_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR0_PIER0_CSA_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_ILCF_IE (RW) */
#define RBA_REG_FR0_PIER0_ILCF_IE_POS                                      RBA_REG_FR_UL(13)
#define RBA_REG_FR0_PIER0_ILCF_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_INTL_IE (RW) */
#define RBA_REG_FR0_PIER0_INTL_IE_POS                                      RBA_REG_FR_UL(14)
#define RBA_REG_FR0_PIER0_INTL_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER0_FATL_IE (RW) */
#define RBA_REG_FR0_PIER0_FATL_IE_POS                                      RBA_REG_FR_UL(15)
#define RBA_REG_FR0_PIER0_FATL_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER1_ODT_IE (RW) */
#define RBA_REG_FR0_PIER1_ODT_IE_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR0_PIER1_ODT_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER1_EVT_IE (RW) */
#define RBA_REG_FR0_PIER1_EVT_IE_POS                                       RBA_REG_FR_UL(5)
#define RBA_REG_FR0_PIER1_EVT_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER1_SSI0_IE (RW) */
#define RBA_REG_FR0_PIER1_SSI0_IE_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR0_PIER1_SSI0_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER1_SSI1_IE (RW) */
#define RBA_REG_FR0_PIER1_SSI1_IE_POS                                      RBA_REG_FR_UL(9)
#define RBA_REG_FR0_PIER1_SSI1_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER1_SSI2_IE (RW) */
#define RBA_REG_FR0_PIER1_SSI2_IE_POS                                      RBA_REG_FR_UL(10)
#define RBA_REG_FR0_PIER1_SSI2_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER1_SSI3_IE (RW) */
#define RBA_REG_FR0_PIER1_SSI3_IE_POS                                      RBA_REG_FR_UL(11)
#define RBA_REG_FR0_PIER1_SSI3_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER1_PSC_IE (RW) */
#define RBA_REG_FR0_PIER1_PSC_IE_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR0_PIER1_PSC_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER1_PECF_IE (RW) */
#define RBA_REG_FR0_PIER1_PECF_IE_POS                                      RBA_REG_FR_UL(13)
#define RBA_REG_FR0_PIER1_PECF_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER1_IPC_IE (RW) */
#define RBA_REG_FR0_PIER1_IPC_IE_POS                                       RBA_REG_FR_UL(14)
#define RBA_REG_FR0_PIER1_IPC_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PIER1_EMC_IE (RW) */
#define RBA_REG_FR0_PIER1_EMC_IE_POS                                       RBA_REG_FR_UL(15)
#define RBA_REG_FR0_PIER1_EMC_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_ILSA_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_ILSA_EF_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR0_CHIERFR_ILSA_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_NMF_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_NMF_EF_POS                                     RBA_REG_FR_UL(1)
#define RBA_REG_FR0_CHIERFR_NMF_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_NML_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_NML_EF_POS                                     RBA_REG_FR_UL(2)
#define RBA_REG_FR0_CHIERFR_NML_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_SPL_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_SPL_EF_POS                                     RBA_REG_FR_UL(3)
#define RBA_REG_FR0_CHIERFR_SPL_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_DPL_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_DPL_EF_POS                                     RBA_REG_FR_UL(4)
#define RBA_REG_FR0_CHIERFR_DPL_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_FID_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_FID_EF_POS                                     RBA_REG_FR_UL(5)
#define RBA_REG_FR0_CHIERFR_FID_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_SBCF_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_SBCF_EF_POS                                    RBA_REG_FR_UL(6)
#define RBA_REG_FR0_CHIERFR_SBCF_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_LCK_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_LCK_EF_POS                                     RBA_REG_FR_UL(8)
#define RBA_REG_FR0_CHIERFR_LCK_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_MBU_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_MBU_EF_POS                                     RBA_REG_FR_UL(9)
#define RBA_REG_FR0_CHIERFR_MBU_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_MBS_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_MBS_EF_POS                                     RBA_REG_FR_UL(10)
#define RBA_REG_FR0_CHIERFR_MBS_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_FOVA_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_FOVA_EF_POS                                    RBA_REG_FR_UL(11)
#define RBA_REG_FR0_CHIERFR_FOVA_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_FOVB_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_FOVB_EF_POS                                    RBA_REG_FR_UL(12)
#define RBA_REG_FR0_CHIERFR_FOVB_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_PCMI_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_PCMI_EF_POS                                    RBA_REG_FR_UL(13)
#define RBA_REG_FR0_CHIERFR_PCMI_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_FRLA_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_FRLA_EF_POS                                    RBA_REG_FR_UL(14)
#define RBA_REG_FR0_CHIERFR_FRLA_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CHIERFR_FRLB_EF (W1C) */
#define RBA_REG_FR0_CHIERFR_FRLB_EF_POS                                    RBA_REG_FR_UL(15)
#define RBA_REG_FR0_CHIERFR_FRLB_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBIVEC_RBIVEC (RW) */
#define RBA_REG_FR0_MBIVEC_RBIVEC_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR0_MBIVEC_RBIVEC_LEN                                      RBA_REG_FR_UL(7)

/* RBA_REG_FR0_MBIVEC_TBIVEC (RW) */
#define RBA_REG_FR0_MBIVEC_TBIVEC_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR0_MBIVEC_TBIVEC_LEN                                      RBA_REG_FR_UL(7)

/* RBA_REG_FR0_CASERCR_CHAERSCNT (RO) */
#define RBA_REG_FR0_CASERCR_CHAERSCNT_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR0_CASERCR_CHAERSCNT_LEN                                  RBA_REG_FR_UL(16)

/* RBA_REG_FR0_CBSERCR_CHBERSCNT (RO) */
#define RBA_REG_FR0_CBSERCR_CHBERSCNT_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR0_CBSERCR_CHBERSCNT_LEN                                  RBA_REG_FR_UL(16)

/* RBA_REG_FR0_PSR0_WAKEUPSTATUS (RO) */
#define RBA_REG_FR0_PSR0_WAKEUPSTATUS_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PSR0_WAKEUPSTATUS_LEN                                  RBA_REG_FR_UL(3)

/* RBA_REG_FR0_PSR0_STARTUPSTATE (RO) */
#define RBA_REG_FR0_PSR0_STARTUPSTATE_POS                                  RBA_REG_FR_UL(4)
#define RBA_REG_FR0_PSR0_STARTUPSTATE_LEN                                  RBA_REG_FR_UL(4)

/* RBA_REG_FR0_PSR0_PROTSTATE (RO) */
#define RBA_REG_FR0_PSR0_PROTSTATE_POS                                     RBA_REG_FR_UL(8)
#define RBA_REG_FR0_PSR0_PROTSTATE_LEN                                     RBA_REG_FR_UL(3)

/* RBA_REG_FR0_PSR0_SLOTMODE (RO) */
#define RBA_REG_FR0_PSR0_SLOTMODE_POS                                      RBA_REG_FR_UL(12)
#define RBA_REG_FR0_PSR0_SLOTMODE_LEN                                      RBA_REG_FR_UL(2)

/* RBA_REG_FR0_PSR0_ERRMODE (RO) */
#define RBA_REG_FR0_PSR0_ERRMODE_POS                                       RBA_REG_FR_UL(14)
#define RBA_REG_FR0_PSR0_ERRMODE_LEN                                       RBA_REG_FR_UL(2)

/* RBA_REG_FR0_PSR1_APTAC (RO) */
#define RBA_REG_FR0_PSR1_APTAC_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PSR1_APTAC_LEN                                         RBA_REG_FR_UL(5)

/* RBA_REG_FR0_PSR1_FRZ (RO) */
#define RBA_REG_FR0_PSR1_FRZ_POS                                           RBA_REG_FR_UL(5)
#define RBA_REG_FR0_PSR1_FRZ_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR1_HHR (RO) */
#define RBA_REG_FR0_PSR1_HHR_POS                                           RBA_REG_FR_UL(6)
#define RBA_REG_FR0_PSR1_HHR_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR1_CPN (RO) */
#define RBA_REG_FR0_PSR1_CPN_POS                                           RBA_REG_FR_UL(7)
#define RBA_REG_FR0_PSR1_CPN_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR1_REMCSAT (RO) */
#define RBA_REG_FR0_PSR1_REMCSAT_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR0_PSR1_REMCSAT_LEN                                       RBA_REG_FR_UL(5)

/* RBA_REG_FR0_PSR1_CSP (RO) */
#define RBA_REG_FR0_PSR1_CSP_POS                                           RBA_REG_FR_UL(14)
#define RBA_REG_FR0_PSR1_CSP_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR1_CSAA (W1C) */
#define RBA_REG_FR0_PSR1_CSAA_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR0_PSR1_CSAA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR2_CKCORFCNT (RO) */
#define RBA_REG_FR0_PSR2_CKCORFCNT_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PSR2_CKCORFCNT_LEN                                     RBA_REG_FR_UL(4)

/* RBA_REG_FR0_PSR2_MTA (RO) */
#define RBA_REG_FR0_PSR2_MTA_POS                                           RBA_REG_FR_UL(4)
#define RBA_REG_FR0_PSR2_MTA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR2_SSEA (RO) */
#define RBA_REG_FR0_PSR2_SSEA_POS                                          RBA_REG_FR_UL(5)
#define RBA_REG_FR0_PSR2_SSEA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR2_SBVA (RO) */
#define RBA_REG_FR0_PSR2_SBVA_POS                                          RBA_REG_FR_UL(6)
#define RBA_REG_FR0_PSR2_SBVA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR2_STCA (RO) */
#define RBA_REG_FR0_PSR2_STCA_POS                                          RBA_REG_FR_UL(7)
#define RBA_REG_FR0_PSR2_STCA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR2_NSEA (RO) */
#define RBA_REG_FR0_PSR2_NSEA_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR0_PSR2_NSEA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR2_NBVA (RO) */
#define RBA_REG_FR0_PSR2_NBVA_POS                                          RBA_REG_FR_UL(9)
#define RBA_REG_FR0_PSR2_NBVA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR2_MTB (RO) */
#define RBA_REG_FR0_PSR2_MTB_POS                                           RBA_REG_FR_UL(10)
#define RBA_REG_FR0_PSR2_MTB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR2_SSEB (RO) */
#define RBA_REG_FR0_PSR2_SSEB_POS                                          RBA_REG_FR_UL(11)
#define RBA_REG_FR0_PSR2_SSEB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR2_SBVB (RO) */
#define RBA_REG_FR0_PSR2_SBVB_POS                                          RBA_REG_FR_UL(12)
#define RBA_REG_FR0_PSR2_SBVB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR2_STCB (RO) */
#define RBA_REG_FR0_PSR2_STCB_POS                                          RBA_REG_FR_UL(13)
#define RBA_REG_FR0_PSR2_STCB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR2_NSEB (RO) */
#define RBA_REG_FR0_PSR2_NSEB_POS                                          RBA_REG_FR_UL(14)
#define RBA_REG_FR0_PSR2_NSEB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR2_NBVB (RO) */
#define RBA_REG_FR0_PSR2_NBVB_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR0_PSR2_NBVB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR3_AVFA (W1C) */
#define RBA_REG_FR0_PSR3_AVFA_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PSR3_AVFA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR3_ASEA (W1C) */
#define RBA_REG_FR0_PSR3_ASEA_POS                                          RBA_REG_FR_UL(1)
#define RBA_REG_FR0_PSR3_ASEA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR3_ACEA (W1C) */
#define RBA_REG_FR0_PSR3_ACEA_POS                                          RBA_REG_FR_UL(2)
#define RBA_REG_FR0_PSR3_ACEA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR3_AACA (W1C) */
#define RBA_REG_FR0_PSR3_AACA_POS                                          RBA_REG_FR_UL(3)
#define RBA_REG_FR0_PSR3_AACA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR3_ABVA (W1C) */
#define RBA_REG_FR0_PSR3_ABVA_POS                                          RBA_REG_FR_UL(4)
#define RBA_REG_FR0_PSR3_ABVA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR3_WUA (W1C) */
#define RBA_REG_FR0_PSR3_WUA_POS                                           RBA_REG_FR_UL(5)
#define RBA_REG_FR0_PSR3_WUA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR3_AVFB (W1C) */
#define RBA_REG_FR0_PSR3_AVFB_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR0_PSR3_AVFB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR3_ASEB (W1C) */
#define RBA_REG_FR0_PSR3_ASEB_POS                                          RBA_REG_FR_UL(9)
#define RBA_REG_FR0_PSR3_ASEB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR3_ACEB (W1C) */
#define RBA_REG_FR0_PSR3_ACEB_POS                                          RBA_REG_FR_UL(10)
#define RBA_REG_FR0_PSR3_ACEB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR3_AACB (W1C) */
#define RBA_REG_FR0_PSR3_AACB_POS                                          RBA_REG_FR_UL(11)
#define RBA_REG_FR0_PSR3_AACB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR3_ABVB (W1C) */
#define RBA_REG_FR0_PSR3_ABVB_POS                                          RBA_REG_FR_UL(12)
#define RBA_REG_FR0_PSR3_ABVB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PSR3_WUB (W1C) */
#define RBA_REG_FR0_PSR3_WUB_POS                                           RBA_REG_FR_UL(13)
#define RBA_REG_FR0_PSR3_WUB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MTCTR_MTCT (RO) */
#define RBA_REG_FR0_MTCTR_MTCT_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_MTCTR_MTCT_LEN                                         RBA_REG_FR_UL(14)

/* RBA_REG_FR0_CYCTR_CYCCNT (RO) */
#define RBA_REG_FR0_CYCTR_CYCCNT_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_CYCTR_CYCCNT_LEN                                       RBA_REG_FR_UL(6)

/* RBA_REG_FR0_SLTCTAR_SLOTCNTA (RO) */
#define RBA_REG_FR0_SLTCTAR_SLOTCNTA_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SLTCTAR_SLOTCNTA_LEN                                   RBA_REG_FR_UL(11)

/* RBA_REG_FR0_SLTCTBR_SLOTCNTB (RO) */
#define RBA_REG_FR0_SLTCTBR_SLOTCNTB_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SLTCTBR_SLOTCNTB_LEN                                   RBA_REG_FR_UL(11)

/* RBA_REG_FR0_RTCORVR_RATECORR (RO) */
#define RBA_REG_FR0_RTCORVR_RATECORR_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RTCORVR_RATECORR_LEN                                   RBA_REG_FR_UL(16)

/* RBA_REG_FR0_OFCORVR_OFFSETCORR (RO) */
#define RBA_REG_FR0_OFCORVR_OFFSETCORR_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR0_OFCORVR_OFFSETCORR_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR0_CIFR_TBIF (RO) */
#define RBA_REG_FR0_CIFR_TBIF_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR0_CIFR_TBIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CIFR_RBIF (RO) */
#define RBA_REG_FR0_CIFR_RBIF_POS                                          RBA_REG_FR_UL(1)
#define RBA_REG_FR0_CIFR_RBIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CIFR_FAFAIF (RO) */
#define RBA_REG_FR0_CIFR_FAFAIF_POS                                        RBA_REG_FR_UL(2)
#define RBA_REG_FR0_CIFR_FAFAIF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CIFR_FAFBIF (RO) */
#define RBA_REG_FR0_CIFR_FAFBIF_POS                                        RBA_REG_FR_UL(3)
#define RBA_REG_FR0_CIFR_FAFBIF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CIFR_WUPIF (RO) */
#define RBA_REG_FR0_CIFR_WUPIF_POS                                         RBA_REG_FR_UL(4)
#define RBA_REG_FR0_CIFR_WUPIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CIFR_CHIF (RO) */
#define RBA_REG_FR0_CIFR_CHIF_POS                                          RBA_REG_FR_UL(5)
#define RBA_REG_FR0_CIFR_CHIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CIFR_PRIF (RO) */
#define RBA_REG_FR0_CIFR_PRIF_POS                                          RBA_REG_FR_UL(6)
#define RBA_REG_FR0_CIFR_PRIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_CIFR_MIF (RO) */
#define RBA_REG_FR0_CIFR_MIF_POS                                           RBA_REG_FR_UL(7)
#define RBA_REG_FR0_CIFR_MIF_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SYMATOR_TIMEOUT (RW) */
#define RBA_REG_FR0_SYMATOR_TIMEOUT_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SYMATOR_TIMEOUT_LEN                                    RBA_REG_FR_UL(8)

/* RBA_REG_FR0_SFCNTR_SFODA (RO) */
#define RBA_REG_FR0_SFCNTR_SFODA_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SFCNTR_SFODA_LEN                                       RBA_REG_FR_UL(4)

/* RBA_REG_FR0_SFCNTR_SFODB (RO) */
#define RBA_REG_FR0_SFCNTR_SFODB_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR0_SFCNTR_SFODB_LEN                                       RBA_REG_FR_UL(4)

/* RBA_REG_FR0_SFCNTR_SFEVA (RO) */
#define RBA_REG_FR0_SFCNTR_SFEVA_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR0_SFCNTR_SFEVA_LEN                                       RBA_REG_FR_UL(4)

/* RBA_REG_FR0_SFCNTR_SFEVB (RO) */
#define RBA_REG_FR0_SFCNTR_SFEVB_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR0_SFCNTR_SFEVB_LEN                                       RBA_REG_FR_UL(4)

/* RBA_REG_FR0_SFTOR_SFT_OFFSET (RW) */
#define RBA_REG_FR0_SFTOR_SFT_OFFSET_POS                                   RBA_REG_FR_UL(1)
#define RBA_REG_FR0_SFTOR_SFT_OFFSET_LEN                                   RBA_REG_FR_UL(15)

/* RBA_REG_FR0_SFTCCSR_SIDEN (RW) */
#define RBA_REG_FR0_SFTCCSR_SIDEN_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SFTCCSR_SIDEN_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SFTCCSR_SDVEN (RW) */
#define RBA_REG_FR0_SFTCCSR_SDVEN_POS                                      RBA_REG_FR_UL(1)
#define RBA_REG_FR0_SFTCCSR_SDVEN_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SFTCCSR_OPT (WORZ) */
#define RBA_REG_FR0_SFTCCSR_OPT_POS                                        RBA_REG_FR_UL(2)
#define RBA_REG_FR0_SFTCCSR_OPT_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SFTCCSR_OVAL (RO) */
#define RBA_REG_FR0_SFTCCSR_OVAL_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR0_SFTCCSR_OVAL_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SFTCCSR_EVAL (RO) */
#define RBA_REG_FR0_SFTCCSR_EVAL_POS                                       RBA_REG_FR_UL(5)
#define RBA_REG_FR0_SFTCCSR_EVAL_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SFTCCSR_OLKS (RO) */
#define RBA_REG_FR0_SFTCCSR_OLKS_POS                                       RBA_REG_FR_UL(6)
#define RBA_REG_FR0_SFTCCSR_OLKS_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SFTCCSR_ELKS (RO) */
#define RBA_REG_FR0_SFTCCSR_ELKS_POS                                       RBA_REG_FR_UL(7)
#define RBA_REG_FR0_SFTCCSR_ELKS_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SFTCCSR_CYCNUM (RO) */
#define RBA_REG_FR0_SFTCCSR_CYCNUM_POS                                     RBA_REG_FR_UL(8)
#define RBA_REG_FR0_SFTCCSR_CYCNUM_LEN                                     RBA_REG_FR_UL(6)

/* RBA_REG_FR0_SFTCCSR_OLKT (WORZ) */
#define RBA_REG_FR0_SFTCCSR_OLKT_POS                                       RBA_REG_FR_UL(14)
#define RBA_REG_FR0_SFTCCSR_OLKT_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SFTCCSR_ELKT (WORZ) */
#define RBA_REG_FR0_SFTCCSR_ELKT_POS                                       RBA_REG_FR_UL(15)
#define RBA_REG_FR0_SFTCCSR_ELKT_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SFIDRFR_SYNFRID (RW) */
#define RBA_REG_FR0_SFIDRFR_SYNFRID_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SFIDRFR_SYNFRID_LEN                                    RBA_REG_FR_UL(10)

/* RBA_REG_FR0_SFIDAFVR_FVAL (RW) */
#define RBA_REG_FR0_SFIDAFVR_FVAL_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SFIDAFVR_FVAL_LEN                                      RBA_REG_FR_UL(10)

/* RBA_REG_FR0_SFIDAFMR_FMSK (RW) */
#define RBA_REG_FR0_SFIDAFMR_FMSK_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SFIDAFMR_FMSK_LEN                                      RBA_REG_FR_UL(10)

/* RBA_REG_FR0_NMVRx_NMVP (RO) */
#define RBA_REG_FR0_NMVRx_NMVP_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_NMVRx_NMVP_LEN                                         RBA_REG_FR_UL(16)

/* RBA_REG_FR0_NMVLR_NMVL (RW) */
#define RBA_REG_FR0_NMVLR_NMVL_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_NMVLR_NMVL_LEN                                         RBA_REG_FR_UL(4)

/* RBA_REG_FR0_TICCR_T1ST (RO) */
#define RBA_REG_FR0_TICCR_T1ST_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_TICCR_T1ST_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_TICCR_T1TR (WORZ) */
#define RBA_REG_FR0_TICCR_T1TR_POS                                         RBA_REG_FR_UL(1)
#define RBA_REG_FR0_TICCR_T1TR_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_TICCR_T1SP (WORZ) */
#define RBA_REG_FR0_TICCR_T1SP_POS                                         RBA_REG_FR_UL(2)
#define RBA_REG_FR0_TICCR_T1SP_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_TICCR_T1_REP (RW) */
#define RBA_REG_FR0_TICCR_T1_REP_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR0_TICCR_T1_REP_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_TICCR_T2ST (RO) */
#define RBA_REG_FR0_TICCR_T2ST_POS                                         RBA_REG_FR_UL(8)
#define RBA_REG_FR0_TICCR_T2ST_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_TICCR_T2TR (WORZ) */
#define RBA_REG_FR0_TICCR_T2TR_POS                                         RBA_REG_FR_UL(9)
#define RBA_REG_FR0_TICCR_T2TR_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_TICCR_T2SP (WORZ) */
#define RBA_REG_FR0_TICCR_T2SP_POS                                         RBA_REG_FR_UL(10)
#define RBA_REG_FR0_TICCR_T2SP_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_TICCR_T2_REP (RW) */
#define RBA_REG_FR0_TICCR_T2_REP_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR0_TICCR_T2_REP_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_TICCR_T2_CFG (RW) */
#define RBA_REG_FR0_TICCR_T2_CFG_POS                                       RBA_REG_FR_UL(13)
#define RBA_REG_FR0_TICCR_T2_CFG_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_TI1CYSR_T1_CYC_MSK (RW) */
#define RBA_REG_FR0_TI1CYSR_T1_CYC_MSK_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR0_TI1CYSR_T1_CYC_MSK_LEN                                 RBA_REG_FR_UL(6)

/* RBA_REG_FR0_TI1CYSR_T1_CYC_VAL (RW) */
#define RBA_REG_FR0_TI1CYSR_T1_CYC_VAL_POS                                 RBA_REG_FR_UL(8)
#define RBA_REG_FR0_TI1CYSR_T1_CYC_VAL_LEN                                 RBA_REG_FR_UL(6)

/* RBA_REG_FR0_TI1MTOR_T1_MTOFFSET (RW) */
#define RBA_REG_FR0_TI1MTOR_T1_MTOFFSET_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR0_TI1MTOR_T1_MTOFFSET_LEN                                RBA_REG_FR_UL(14)

/* RBA_REG_FR0_TI2CR0_REL_T2MTCNT (RW) */
#define RBA_REG_FR0_TI2CR0_REL_T2MTCNT_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR0_TI2CR0_REL_T2MTCNT_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR0_TI2CR1_REL_T2MTCNT (RW) */
#define RBA_REG_FR0_TI2CR1_REL_T2MTCNT_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR0_TI2CR1_REL_T2MTCNT_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR0_SSSR_SLOTNUMBER (RW) */
#define RBA_REG_FR0_SSSR_SLOTNUMBER_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SSSR_SLOTNUMBER_LEN                                    RBA_REG_FR_UL(11)

/* RBA_REG_FR0_SSSR_SEL (RW) */
#define RBA_REG_FR0_SSSR_SEL_POS                                           RBA_REG_FR_UL(12)
#define RBA_REG_FR0_SSSR_SEL_LEN                                           RBA_REG_FR_UL(2)

/* RBA_REG_FR0_SSSR_WMD (WORZ) */
#define RBA_REG_FR0_SSSR_WMD_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR0_SSSR_WMD_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSCCR_STATUSMASK (RW) */
#define RBA_REG_FR0_SSCCR_STATUSMASK_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SSCCR_STATUSMASK_LEN                                   RBA_REG_FR_UL(4)

/* RBA_REG_FR0_SSCCR_SUF (RW) */
#define RBA_REG_FR0_SSCCR_SUF_POS                                          RBA_REG_FR_UL(4)
#define RBA_REG_FR0_SSCCR_SUF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSCCR_NUF (RW) */
#define RBA_REG_FR0_SSCCR_NUF_POS                                          RBA_REG_FR_UL(5)
#define RBA_REG_FR0_SSCCR_NUF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSCCR_SYF (RW) */
#define RBA_REG_FR0_SSCCR_SYF_POS                                          RBA_REG_FR_UL(6)
#define RBA_REG_FR0_SSCCR_SYF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSCCR_VFR (RW) */
#define RBA_REG_FR0_SSCCR_VFR_POS                                          RBA_REG_FR_UL(7)
#define RBA_REG_FR0_SSCCR_VFR_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSCCR_MCY (RW) */
#define RBA_REG_FR0_SSCCR_MCY_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR0_SSCCR_MCY_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSCCR_CNTCFG (RW) */
#define RBA_REG_FR0_SSCCR_CNTCFG_POS                                       RBA_REG_FR_UL(9)
#define RBA_REG_FR0_SSCCR_CNTCFG_LEN                                       RBA_REG_FR_UL(2)

/* RBA_REG_FR0_SSCCR_SEL (RW) */
#define RBA_REG_FR0_SSCCR_SEL_POS                                          RBA_REG_FR_UL(12)
#define RBA_REG_FR0_SSCCR_SEL_LEN                                          RBA_REG_FR_UL(2)

/* RBA_REG_FR0_SSCCR_WMD (WORZ) */
#define RBA_REG_FR0_SSCCR_WMD_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR0_SSCCR_WMD_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_TCA (RO) */
#define RBA_REG_FR0_SSRx_TCA_POS                                           RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SSRx_TCA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_BVA (RO) */
#define RBA_REG_FR0_SSRx_BVA_POS                                           RBA_REG_FR_UL(1)
#define RBA_REG_FR0_SSRx_BVA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_CEA (RO) */
#define RBA_REG_FR0_SSRx_CEA_POS                                           RBA_REG_FR_UL(2)
#define RBA_REG_FR0_SSRx_CEA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_SEA (RO) */
#define RBA_REG_FR0_SSRx_SEA_POS                                           RBA_REG_FR_UL(3)
#define RBA_REG_FR0_SSRx_SEA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_SUA (RO) */
#define RBA_REG_FR0_SSRx_SUA_POS                                           RBA_REG_FR_UL(4)
#define RBA_REG_FR0_SSRx_SUA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_NFA (RO) */
#define RBA_REG_FR0_SSRx_NFA_POS                                           RBA_REG_FR_UL(5)
#define RBA_REG_FR0_SSRx_NFA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_SYA (RO) */
#define RBA_REG_FR0_SSRx_SYA_POS                                           RBA_REG_FR_UL(6)
#define RBA_REG_FR0_SSRx_SYA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_VFA (RO) */
#define RBA_REG_FR0_SSRx_VFA_POS                                           RBA_REG_FR_UL(7)
#define RBA_REG_FR0_SSRx_VFA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_TCB (RO) */
#define RBA_REG_FR0_SSRx_TCB_POS                                           RBA_REG_FR_UL(8)
#define RBA_REG_FR0_SSRx_TCB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_BVB (RO) */
#define RBA_REG_FR0_SSRx_BVB_POS                                           RBA_REG_FR_UL(9)
#define RBA_REG_FR0_SSRx_BVB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_CEB (RO) */
#define RBA_REG_FR0_SSRx_CEB_POS                                           RBA_REG_FR_UL(10)
#define RBA_REG_FR0_SSRx_CEB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_SEB (RO) */
#define RBA_REG_FR0_SSRx_SEB_POS                                           RBA_REG_FR_UL(11)
#define RBA_REG_FR0_SSRx_SEB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_SUB (RO) */
#define RBA_REG_FR0_SSRx_SUB_POS                                           RBA_REG_FR_UL(12)
#define RBA_REG_FR0_SSRx_SUB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_NFB (RO) */
#define RBA_REG_FR0_SSRx_NFB_POS                                           RBA_REG_FR_UL(13)
#define RBA_REG_FR0_SSRx_NFB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_SYB (RO) */
#define RBA_REG_FR0_SSRx_SYB_POS                                           RBA_REG_FR_UL(14)
#define RBA_REG_FR0_SSRx_SYB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSRx_VFB (RO) */
#define RBA_REG_FR0_SSRx_VFB_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR0_SSRx_VFB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR0_SSCRx_SLOTSTATUSCNT (RO) */
#define RBA_REG_FR0_SSCRx_SLOTSTATUSCNT_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR0_SSCRx_SLOTSTATUSCNT_LEN                                RBA_REG_FR_UL(16)

/* RBA_REG_FR0_MTSACFR_CYCCNTVAL (RW) */
#define RBA_REG_FR0_MTSACFR_CYCCNTVAL_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR0_MTSACFR_CYCCNTVAL_LEN                                  RBA_REG_FR_UL(6)

/* RBA_REG_FR0_MTSACFR_CYCCNTMSK (RW) */
#define RBA_REG_FR0_MTSACFR_CYCCNTMSK_POS                                  RBA_REG_FR_UL(8)
#define RBA_REG_FR0_MTSACFR_CYCCNTMSK_LEN                                  RBA_REG_FR_UL(6)

/* RBA_REG_FR0_MTSACFR_MTE (RW) */
#define RBA_REG_FR0_MTSACFR_MTE_POS                                        RBA_REG_FR_UL(15)
#define RBA_REG_FR0_MTSACFR_MTE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MTSBCFR_CYCCNTVAL (RW) */
#define RBA_REG_FR0_MTSBCFR_CYCCNTVAL_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR0_MTSBCFR_CYCCNTVAL_LEN                                  RBA_REG_FR_UL(6)

/* RBA_REG_FR0_MTSBCFR_CYCCNTMSK (RW) */
#define RBA_REG_FR0_MTSBCFR_CYCCNTMSK_POS                                  RBA_REG_FR_UL(8)
#define RBA_REG_FR0_MTSBCFR_CYCCNTMSK_LEN                                  RBA_REG_FR_UL(6)

/* RBA_REG_FR0_MTSBCFR_MTE (RW) */
#define RBA_REG_FR0_MTSBCFR_MTE_POS                                        RBA_REG_FR_UL(15)
#define RBA_REG_FR0_MTSBCFR_MTE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RSBIR_RSBIDX (RW) */
#define RBA_REG_FR0_RSBIR_RSBIDX_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RSBIR_RSBIDX_LEN                                       RBA_REG_FR_UL(8)

/* RBA_REG_FR0_RSBIR_SEL (RW) */
#define RBA_REG_FR0_RSBIR_SEL_POS                                          RBA_REG_FR_UL(12)
#define RBA_REG_FR0_RSBIR_SEL_LEN                                          RBA_REG_FR_UL(2)

/* RBA_REG_FR0_RSBIR_WMD (RW) */
#define RBA_REG_FR0_RSBIR_WMD_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR0_RSBIR_WMD_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RFWMSR_SEL (RW) */
#define RBA_REG_FR0_RFWMSR_SEL_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFWMSR_SEL_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RFWMSR_WM (RW) */
#define RBA_REG_FR0_RFWMSR_WM_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR0_RFWMSR_WM_LEN                                          RBA_REG_FR_UL(8)

/* RBA_REG_FR0_RFSIR_SIDX (RW) */
#define RBA_REG_FR0_RFSIR_SIDX_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFSIR_SIDX_LEN                                         RBA_REG_FR_UL(10)

/* RBA_REG_FR0_RFDSR_ENTRY_SIZE (RW) */
#define RBA_REG_FR0_RFDSR_ENTRY_SIZE_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFDSR_ENTRY_SIZE_LEN                                   RBA_REG_FR_UL(7)

/* RBA_REG_FR0_RFDSR_FIFO_DEPTH (RW) */
#define RBA_REG_FR0_RFDSR_FIFO_DEPTH_POS                                   RBA_REG_FR_UL(8)
#define RBA_REG_FR0_RFDSR_FIFO_DEPTH_LEN                                   RBA_REG_FR_UL(8)

/* RBA_REG_FR0_RFARIR_RDIDX (RO) */
#define RBA_REG_FR0_RFARIR_RDIDX_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFARIR_RDIDX_LEN                                       RBA_REG_FR_UL(10)

/* RBA_REG_FR0_RFBRIR_RDIDX (RO) */
#define RBA_REG_FR0_RFBRIR_RDIDX_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFBRIR_RDIDX_LEN                                       RBA_REG_FR_UL(10)

/* RBA_REG_FR0_RFMIDAFVR_MIDAFVAL (RW) */
#define RBA_REG_FR0_RFMIDAFVR_MIDAFVAL_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFMIDAFVR_MIDAFVAL_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR0_RFMIDAFMR_MIDAFMSK (RW) */
#define RBA_REG_FR0_RFMIDAFMR_MIDAFMSK_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFMIDAFMR_MIDAFMSK_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR0_RFFIDRFVR_FIDRFVAL (RW) */
#define RBA_REG_FR0_RFFIDRFVR_FIDRFVAL_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFFIDRFVR_FIDRFVAL_LEN                                 RBA_REG_FR_UL(11)

/* RBA_REG_FR0_RFFIDRFMR_FIDRFMSK (RW) */
#define RBA_REG_FR0_RFFIDRFMR_FIDRFMSK_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFFIDRFMR_FIDRFMSK_LEN                                 RBA_REG_FR_UL(11)

/* RBA_REG_FR0_RFRFCFR_SID (RW) */
#define RBA_REG_FR0_RFRFCFR_SID_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFRFCFR_SID_LEN                                        RBA_REG_FR_UL(11)

/* RBA_REG_FR0_RFRFCFR_SEL (RW) */
#define RBA_REG_FR0_RFRFCFR_SEL_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR0_RFRFCFR_SEL_LEN                                        RBA_REG_FR_UL(2)

/* RBA_REG_FR0_RFRFCFR_IBD (RW) */
#define RBA_REG_FR0_RFRFCFR_IBD_POS                                        RBA_REG_FR_UL(14)
#define RBA_REG_FR0_RFRFCFR_IBD_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RFRFCFR_WMD (WORZ) */
#define RBA_REG_FR0_RFRFCFR_WMD_POS                                        RBA_REG_FR_UL(15)
#define RBA_REG_FR0_RFRFCFR_WMD_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RFRFCTR_F0EN (RW) */
#define RBA_REG_FR0_RFRFCTR_F0EN_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFRFCTR_F0EN_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RFRFCTR_F1EN (RW) */
#define RBA_REG_FR0_RFRFCTR_F1EN_POS                                       RBA_REG_FR_UL(1)
#define RBA_REG_FR0_RFRFCTR_F1EN_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RFRFCTR_F2EN (RW) */
#define RBA_REG_FR0_RFRFCTR_F2EN_POS                                       RBA_REG_FR_UL(2)
#define RBA_REG_FR0_RFRFCTR_F2EN_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RFRFCTR_F3EN (RW) */
#define RBA_REG_FR0_RFRFCTR_F3EN_POS                                       RBA_REG_FR_UL(3)
#define RBA_REG_FR0_RFRFCTR_F3EN_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RFRFCTR_F0MD (RW) */
#define RBA_REG_FR0_RFRFCTR_F0MD_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR0_RFRFCTR_F0MD_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RFRFCTR_F1MD (RW) */
#define RBA_REG_FR0_RFRFCTR_F1MD_POS                                       RBA_REG_FR_UL(9)
#define RBA_REG_FR0_RFRFCTR_F1MD_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RFRFCTR_F2MD (RW) */
#define RBA_REG_FR0_RFRFCTR_F2MD_POS                                       RBA_REG_FR_UL(10)
#define RBA_REG_FR0_RFRFCTR_F2MD_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RFRFCTR_F3MD (RW) */
#define RBA_REG_FR0_RFRFCTR_F3MD_POS                                       RBA_REG_FR_UL(11)
#define RBA_REG_FR0_RFRFCTR_F3MD_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_LDTXSLAR_LDYNTXSLOTA (RO) */
#define RBA_REG_FR0_LDTXSLAR_LDYNTXSLOTA_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR0_LDTXSLAR_LDYNTXSLOTA_LEN                               RBA_REG_FR_UL(11)

/* RBA_REG_FR0_LDTXSLBR_LDYNTXSLOTB (RO) */
#define RBA_REG_FR0_LDTXSLBR_LDYNTXSLOTB_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR0_LDTXSLBR_LDYNTXSLOTB_LEN                               RBA_REG_FR_UL(11)

/* RBA_REG_FR0_PCR0_STATIC_SLOT_LENGTH (RW) */
#define RBA_REG_FR0_PCR0_STATIC_SLOT_LENGTH_POS                            RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR0_STATIC_SLOT_LENGTH_LEN                            RBA_REG_FR_UL(10)

/* RBA_REG_FR0_PCR0_ACTION_POINT_OFFSET (RW) */
#define RBA_REG_FR0_PCR0_ACTION_POINT_OFFSET_POS                           RBA_REG_FR_UL(10)
#define RBA_REG_FR0_PCR0_ACTION_POINT_OFFSET_LEN                           RBA_REG_FR_UL(6)

/* RBA_REG_FR0_PCR1_MACRO_AFTER_FIRST_STATIC_SLOT (RW) */
#define RBA_REG_FR0_PCR1_MACRO_AFTER_FIRST_STATIC_SLOT_POS                 RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR1_MACRO_AFTER_FIRST_STATIC_SLOT_LEN                 RBA_REG_FR_UL(14)

/* RBA_REG_FR0_PCR2_NUMBER_OF_STATIC_SLOTS (RW) */
#define RBA_REG_FR0_PCR2_NUMBER_OF_STATIC_SLOTS_POS                        RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR2_NUMBER_OF_STATIC_SLOTS_LEN                        RBA_REG_FR_UL(10)

/* RBA_REG_FR0_PCR2_MINISLOT_AFTER_ACTION_POINT (RW) */
#define RBA_REG_FR0_PCR2_MINISLOT_AFTER_ACTION_POINT_POS                   RBA_REG_FR_UL(10)
#define RBA_REG_FR0_PCR2_MINISLOT_AFTER_ACTION_POINT_LEN                   RBA_REG_FR_UL(6)

/* RBA_REG_FR0_PCR3_COLDSTART_ATTEMPTS (RW) */
#define RBA_REG_FR0_PCR3_COLDSTART_ATTEMPTS_POS                            RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR3_COLDSTART_ATTEMPTS_LEN                            RBA_REG_FR_UL(5)

/* RBA_REG_FR0_PCR3_MINISLOT_ACTION_POINT_OFFSET (RW) */
#define RBA_REG_FR0_PCR3_MINISLOT_ACTION_POINT_OFFSET_POS                  RBA_REG_FR_UL(5)
#define RBA_REG_FR0_PCR3_MINISLOT_ACTION_POINT_OFFSET_LEN                  RBA_REG_FR_UL(5)

/* RBA_REG_FR0_PCR3_WAKEUP_SYMBOL_RX_LOW (RW) */
#define RBA_REG_FR0_PCR3_WAKEUP_SYMBOL_RX_LOW_POS                          RBA_REG_FR_UL(10)
#define RBA_REG_FR0_PCR3_WAKEUP_SYMBOL_RX_LOW_LEN                          RBA_REG_FR_UL(6)

/* RBA_REG_FR0_PCR4_WAKEUP_SYMBOL_RX_WINDOW (RW) */
#define RBA_REG_FR0_PCR4_WAKEUP_SYMBOL_RX_WINDOW_POS                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR4_WAKEUP_SYMBOL_RX_WINDOW_LEN                       RBA_REG_FR_UL(9)

/* RBA_REG_FR0_PCR4_CAS_RX_LOW_MAX (RW) */
#define RBA_REG_FR0_PCR4_CAS_RX_LOW_MAX_POS                                RBA_REG_FR_UL(9)
#define RBA_REG_FR0_PCR4_CAS_RX_LOW_MAX_LEN                                RBA_REG_FR_UL(7)

/* RBA_REG_FR0_PCR5_WAKEUP_SYMBOL_RX_IDLE (RW) */
#define RBA_REG_FR0_PCR5_WAKEUP_SYMBOL_RX_IDLE_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR5_WAKEUP_SYMBOL_RX_IDLE_LEN                         RBA_REG_FR_UL(6)

/* RBA_REG_FR0_PCR5_WAKEUP_SYMBOL_TX_LOW (RW) */
#define RBA_REG_FR0_PCR5_WAKEUP_SYMBOL_TX_LOW_POS                          RBA_REG_FR_UL(6)
#define RBA_REG_FR0_PCR5_WAKEUP_SYMBOL_TX_LOW_LEN                          RBA_REG_FR_UL(6)

/* RBA_REG_FR0_PCR5_TSS_TRANSMITTER (RW) */
#define RBA_REG_FR0_PCR5_TSS_TRANSMITTER_POS                               RBA_REG_FR_UL(12)
#define RBA_REG_FR0_PCR5_TSS_TRANSMITTER_LEN                               RBA_REG_FR_UL(4)

/* RBA_REG_FR0_PCR6_MACRO_INITIAL_OFFSET_A (RW) */
#define RBA_REG_FR0_PCR6_MACRO_INITIAL_OFFSET_A_POS                        RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR6_MACRO_INITIAL_OFFSET_A_LEN                        RBA_REG_FR_UL(7)

/* RBA_REG_FR0_PCR6_SYMBOL_WINDOW_AFTER_ACTION_POINT (RW) */
#define RBA_REG_FR0_PCR6_SYMBOL_WINDOW_AFTER_ACTION_POINT_POS              RBA_REG_FR_UL(7)
#define RBA_REG_FR0_PCR6_SYMBOL_WINDOW_AFTER_ACTION_POINT_LEN              RBA_REG_FR_UL(8)

/* RBA_REG_FR0_PCR7_MICRO_PER_MACRO_NOM_HALF (RW) */
#define RBA_REG_FR0_PCR7_MICRO_PER_MACRO_NOM_HALF_POS                      RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR7_MICRO_PER_MACRO_NOM_HALF_LEN                      RBA_REG_FR_UL(7)

/* RBA_REG_FR0_PCR7_DECODING_CORRECTION_B (RW) */
#define RBA_REG_FR0_PCR7_DECODING_CORRECTION_B_POS                         RBA_REG_FR_UL(7)
#define RBA_REG_FR0_PCR7_DECODING_CORRECTION_B_LEN                         RBA_REG_FR_UL(9)

/* RBA_REG_FR0_PCR8_WAKEUP_SYMBOL_TX_IDLE (RW) */
#define RBA_REG_FR0_PCR8_WAKEUP_SYMBOL_TX_IDLE_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR8_WAKEUP_SYMBOL_TX_IDLE_LEN                         RBA_REG_FR_UL(8)

/* RBA_REG_FR0_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE (RW) */
#define RBA_REG_FR0_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE_POS          RBA_REG_FR_UL(8)
#define RBA_REG_FR0_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE_LEN          RBA_REG_FR_UL(4)

/* RBA_REG_FR0_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_FATAL (RW) */
#define RBA_REG_FR0_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_FATAL_POS            RBA_REG_FR_UL(12)
#define RBA_REG_FR0_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_FATAL_LEN            RBA_REG_FR_UL(4)

/* RBA_REG_FR0_PCR9_OFFSET_CORRECTION_OUT (RW) */
#define RBA_REG_FR0_PCR9_OFFSET_CORRECTION_OUT_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR9_OFFSET_CORRECTION_OUT_LEN                         RBA_REG_FR_UL(14)

/* RBA_REG_FR0_PCR9_SYMBOL_WINDOW_EXISTS (RW) */
#define RBA_REG_FR0_PCR9_SYMBOL_WINDOW_EXISTS_POS                          RBA_REG_FR_UL(14)
#define RBA_REG_FR0_PCR9_SYMBOL_WINDOW_EXISTS_LEN                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PCR9_MINISLOT_EXISTS (RW) */
#define RBA_REG_FR0_PCR9_MINISLOT_EXISTS_POS                               RBA_REG_FR_UL(15)
#define RBA_REG_FR0_PCR9_MINISLOT_EXISTS_LEN                               RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PCR10_MACRO_PER_CYCLE (RW) */
#define RBA_REG_FR0_PCR10_MACRO_PER_CYCLE_POS                              RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR10_MACRO_PER_CYCLE_LEN                              RBA_REG_FR_UL(14)

/* RBA_REG_FR0_PCR10_WAKEUP_CHANNEL (RW) */
#define RBA_REG_FR0_PCR10_WAKEUP_CHANNEL_POS                               RBA_REG_FR_UL(14)
#define RBA_REG_FR0_PCR10_WAKEUP_CHANNEL_LEN                               RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PCR10_SINGLE_SLOT_ENABLED (RW) */
#define RBA_REG_FR0_PCR10_SINGLE_SLOT_ENABLED_POS                          RBA_REG_FR_UL(15)
#define RBA_REG_FR0_PCR10_SINGLE_SLOT_ENABLED_LEN                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PCR11_OFFSET_CORRECTION_START (RW) */
#define RBA_REG_FR0_PCR11_OFFSET_CORRECTION_START_POS                      RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR11_OFFSET_CORRECTION_START_LEN                      RBA_REG_FR_UL(14)

/* RBA_REG_FR0_PCR11_KEY_SLOT_USED_FOR_SYNC (RW) */
#define RBA_REG_FR0_PCR11_KEY_SLOT_USED_FOR_SYNC_POS                       RBA_REG_FR_UL(14)
#define RBA_REG_FR0_PCR11_KEY_SLOT_USED_FOR_SYNC_LEN                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PCR11_KEY_SLOT_USED_FOR_STARTUP (RW) */
#define RBA_REG_FR0_PCR11_KEY_SLOT_USED_FOR_STARTUP_POS                    RBA_REG_FR_UL(15)
#define RBA_REG_FR0_PCR11_KEY_SLOT_USED_FOR_STARTUP_LEN                    RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PCR12_KEY_SLOT_HEADER_CRC (RW) */
#define RBA_REG_FR0_PCR12_KEY_SLOT_HEADER_CRC_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR12_KEY_SLOT_HEADER_CRC_LEN                          RBA_REG_FR_UL(11)

/* RBA_REG_FR0_PCR12_ALLOW_PASSIVE_TO_ACTIVE (RW) */
#define RBA_REG_FR0_PCR12_ALLOW_PASSIVE_TO_ACTIVE_POS                      RBA_REG_FR_UL(11)
#define RBA_REG_FR0_PCR12_ALLOW_PASSIVE_TO_ACTIVE_LEN                      RBA_REG_FR_UL(5)

/* RBA_REG_FR0_PCR13_STATIC_SLOT_AFTER_ACTION_POINT (RW) */
#define RBA_REG_FR0_PCR13_STATIC_SLOT_AFTER_ACTION_POINT_POS               RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR13_STATIC_SLOT_AFTER_ACTION_POINT_LEN               RBA_REG_FR_UL(10)

/* RBA_REG_FR0_PCR13_FIRST_MINISLOT_ACTION_POINT_OFFSET (RW) */
#define RBA_REG_FR0_PCR13_FIRST_MINISLOT_ACTION_POINT_OFFSET_POS           RBA_REG_FR_UL(10)
#define RBA_REG_FR0_PCR13_FIRST_MINISLOT_ACTION_POINT_OFFSET_LEN           RBA_REG_FR_UL(6)

/* RBA_REG_FR0_PCR14_LISTEN_TIMEOUT (RW) */
#define RBA_REG_FR0_PCR14_LISTEN_TIMEOUT_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR14_LISTEN_TIMEOUT_LEN                               RBA_REG_FR_UL(5)

/* RBA_REG_FR0_PCR14_RATE_CORRECTION_OUT (RW) */
#define RBA_REG_FR0_PCR14_RATE_CORRECTION_OUT_POS                          RBA_REG_FR_UL(5)
#define RBA_REG_FR0_PCR14_RATE_CORRECTION_OUT_LEN                          RBA_REG_FR_UL(11)

/* RBA_REG_FR0_PCR15_LISTEN_TIMEOUT (RW) */
#define RBA_REG_FR0_PCR15_LISTEN_TIMEOUT_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR15_LISTEN_TIMEOUT_LEN                               RBA_REG_FR_UL(16)

/* RBA_REG_FR0_PCR16_NOISE_LISTEN_TIMEOUT (RW) */
#define RBA_REG_FR0_PCR16_NOISE_LISTEN_TIMEOUT_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR16_NOISE_LISTEN_TIMEOUT_LEN                         RBA_REG_FR_UL(9)

/* RBA_REG_FR0_PCR16_MACRO_INITIAL_OFFSET_B (RW) */
#define RBA_REG_FR0_PCR16_MACRO_INITIAL_OFFSET_B_POS                       RBA_REG_FR_UL(9)
#define RBA_REG_FR0_PCR16_MACRO_INITIAL_OFFSET_B_LEN                       RBA_REG_FR_UL(7)

/* RBA_REG_FR0_PCR17_NOISE_LISTEN_TIMEOUT (RW) */
#define RBA_REG_FR0_PCR17_NOISE_LISTEN_TIMEOUT_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR17_NOISE_LISTEN_TIMEOUT_LEN                         RBA_REG_FR_UL(16)

/* RBA_REG_FR0_PCR18_KEY_SLOT_ID (RW) */
#define RBA_REG_FR0_PCR18_KEY_SLOT_ID_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR18_KEY_SLOT_ID_LEN                                  RBA_REG_FR_UL(10)

/* RBA_REG_FR0_PCR18_WAKEUP_PATTERN (RW) */
#define RBA_REG_FR0_PCR18_WAKEUP_PATTERN_POS                               RBA_REG_FR_UL(10)
#define RBA_REG_FR0_PCR18_WAKEUP_PATTERN_LEN                               RBA_REG_FR_UL(6)

/* RBA_REG_FR0_PCR19_PAYLOAD_LENGTH_STATIC (RW) */
#define RBA_REG_FR0_PCR19_PAYLOAD_LENGTH_STATIC_POS                        RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR19_PAYLOAD_LENGTH_STATIC_LEN                        RBA_REG_FR_UL(7)

/* RBA_REG_FR0_PCR19_DECODING_CORRECTION_A (RW) */
#define RBA_REG_FR0_PCR19_DECODING_CORRECTION_A_POS                        RBA_REG_FR_UL(7)
#define RBA_REG_FR0_PCR19_DECODING_CORRECTION_A_LEN                        RBA_REG_FR_UL(9)

/* RBA_REG_FR0_PCR20_MICRO_INITIAL_OFFSET_A (RW) */
#define RBA_REG_FR0_PCR20_MICRO_INITIAL_OFFSET_A_POS                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR20_MICRO_INITIAL_OFFSET_A_LEN                       RBA_REG_FR_UL(8)

/* RBA_REG_FR0_PCR20_MICRO_INITIAL_OFFSET_B (RW) */
#define RBA_REG_FR0_PCR20_MICRO_INITIAL_OFFSET_B_POS                       RBA_REG_FR_UL(8)
#define RBA_REG_FR0_PCR20_MICRO_INITIAL_OFFSET_B_LEN                       RBA_REG_FR_UL(8)

/* RBA_REG_FR0_PCR21_LATEST_TX (RW) */
#define RBA_REG_FR0_PCR21_LATEST_TX_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR21_LATEST_TX_LEN                                    RBA_REG_FR_UL(13)

/* RBA_REG_FR0_PCR21_EXTERN_RATE_CORRECTION (RW) */
#define RBA_REG_FR0_PCR21_EXTERN_RATE_CORRECTION_POS                       RBA_REG_FR_UL(13)
#define RBA_REG_FR0_PCR21_EXTERN_RATE_CORRECTION_LEN                       RBA_REG_FR_UL(3)

/* RBA_REG_FR0_PCR22_MICRO_PER_CYCLE (RW) */
#define RBA_REG_FR0_PCR22_MICRO_PER_CYCLE_POS                              RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR22_MICRO_PER_CYCLE_LEN                              RBA_REG_FR_UL(4)

/* RBA_REG_FR0_PCR22_COMP_ACCEPTED_STARTUP_RANGE_A (RW) */
#define RBA_REG_FR0_PCR22_COMP_ACCEPTED_STARTUP_RANGE_A_POS                RBA_REG_FR_UL(4)
#define RBA_REG_FR0_PCR22_COMP_ACCEPTED_STARTUP_RANGE_A_LEN                RBA_REG_FR_UL(11)

/* RBA_REG_FR0_PCR23_MICRO_PER_CYCLE (RW) */
#define RBA_REG_FR0_PCR23_MICRO_PER_CYCLE_POS                              RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR23_MICRO_PER_CYCLE_LEN                              RBA_REG_FR_UL(16)

/* RBA_REG_FR0_PCR24_MICRO_PER_CYCLE_MIN (RW) */
#define RBA_REG_FR0_PCR24_MICRO_PER_CYCLE_MIN_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR24_MICRO_PER_CYCLE_MIN_LEN                          RBA_REG_FR_UL(4)

/* RBA_REG_FR0_PCR24_MAX_PAYLOAD_LENGTH_DYNAMIC (RW) */
#define RBA_REG_FR0_PCR24_MAX_PAYLOAD_LENGTH_DYNAMIC_POS                   RBA_REG_FR_UL(4)
#define RBA_REG_FR0_PCR24_MAX_PAYLOAD_LENGTH_DYNAMIC_LEN                   RBA_REG_FR_UL(7)

/* RBA_REG_FR0_PCR24_CLUSTER_DRIFT_DAMPING (RW) */
#define RBA_REG_FR0_PCR24_CLUSTER_DRIFT_DAMPING_POS                        RBA_REG_FR_UL(11)
#define RBA_REG_FR0_PCR24_CLUSTER_DRIFT_DAMPING_LEN                        RBA_REG_FR_UL(5)

/* RBA_REG_FR0_PCR25_MICRO_PER_CYCLE_MIN (RW) */
#define RBA_REG_FR0_PCR25_MICRO_PER_CYCLE_MIN_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR25_MICRO_PER_CYCLE_MIN_LEN                          RBA_REG_FR_UL(16)

/* RBA_REG_FR0_PCR26_MICRO_PER_CYCLE_MAX (RW) */
#define RBA_REG_FR0_PCR26_MICRO_PER_CYCLE_MAX_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR26_MICRO_PER_CYCLE_MAX_LEN                          RBA_REG_FR_UL(4)

/* RBA_REG_FR0_PCR26_COMP_ACCEPTED_STARTUP_RANGE_B (RW) */
#define RBA_REG_FR0_PCR26_COMP_ACCEPTED_STARTUP_RANGE_B_POS                RBA_REG_FR_UL(4)
#define RBA_REG_FR0_PCR26_COMP_ACCEPTED_STARTUP_RANGE_B_LEN                RBA_REG_FR_UL(11)

/* RBA_REG_FR0_PCR26_ALLOW_HALT_DUE_TO_CLOCK (RW) */
#define RBA_REG_FR0_PCR26_ALLOW_HALT_DUE_TO_CLOCK_POS                      RBA_REG_FR_UL(15)
#define RBA_REG_FR0_PCR26_ALLOW_HALT_DUE_TO_CLOCK_LEN                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PCR27_MICRO_PER_CYCLE_MAX (RW) */
#define RBA_REG_FR0_PCR27_MICRO_PER_CYCLE_MAX_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR27_MICRO_PER_CYCLE_MAX_LEN                          RBA_REG_FR_UL(16)

/* RBA_REG_FR0_PCR28_MACRO_AFTER_OFFSET_CORRECTION (RW) */
#define RBA_REG_FR0_PCR28_MACRO_AFTER_OFFSET_CORRECTION_POS                RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR28_MACRO_AFTER_OFFSET_CORRECTION_LEN                RBA_REG_FR_UL(14)

/* RBA_REG_FR0_PCR28_DYNAMIC_SLOT_IDLE_PHASE (RW) */
#define RBA_REG_FR0_PCR28_DYNAMIC_SLOT_IDLE_PHASE_POS                      RBA_REG_FR_UL(14)
#define RBA_REG_FR0_PCR28_DYNAMIC_SLOT_IDLE_PHASE_LEN                      RBA_REG_FR_UL(2)

/* RBA_REG_FR0_PCR29_MINISLOTS_MAX (RW) */
#define RBA_REG_FR0_PCR29_MINISLOTS_MAX_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR29_MINISLOTS_MAX_LEN                                RBA_REG_FR_UL(13)

/* RBA_REG_FR0_PCR29_EXTERN_OFFSET_CORRECTION (RW) */
#define RBA_REG_FR0_PCR29_EXTERN_OFFSET_CORRECTION_POS                     RBA_REG_FR_UL(13)
#define RBA_REG_FR0_PCR29_EXTERN_OFFSET_CORRECTION_LEN                     RBA_REG_FR_UL(3)

/* RBA_REG_FR0_PCR30_SYNC_NODE_MAX (RW) */
#define RBA_REG_FR0_PCR30_SYNC_NODE_MAX_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PCR30_SYNC_NODE_MAX_LEN                                RBA_REG_FR_UL(4)

/* RBA_REG_FR0_STPWR_STPW (RW) */
#define RBA_REG_FR0_STPWR_STPW_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_STPWR_STPW_LEN                                         RBA_REG_FR_UL(16)

/* RBA_REG_FR0_PEOER_CYC_EE (RW) */
#define RBA_REG_FR0_PEOER_CYC_EE_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PEOER_CYC_EE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PEOER_TIM1_EE (RW) */
#define RBA_REG_FR0_PEOER_TIM1_EE_POS                                      RBA_REG_FR_UL(1)
#define RBA_REG_FR0_PEOER_TIM1_EE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PEOER_TIM2_EE (RW) */
#define RBA_REG_FR0_PEOER_TIM2_EE_POS                                      RBA_REG_FR_UL(2)
#define RBA_REG_FR0_PEOER_TIM2_EE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_PEOER_STPW_EN (RW) */
#define RBA_REG_FR0_PEOER_STPW_EN_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR0_PEOER_STPW_EN_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR0_RFSDOR_SDO (RW) */
#define RBA_REG_FR0_RFSDOR_SDO_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFSDOR_SDO_LEN                                         RBA_REG_FR_UL(16)

/* RBA_REG_FR0_RFSYMBADHR_SMBA (RW) */
#define RBA_REG_FR0_RFSYMBADHR_SMBA_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFSYMBADHR_SMBA_LEN                                    RBA_REG_FR_UL(16)

/* RBA_REG_FR0_RFSYMBADLR_SMBA (RW) */
#define RBA_REG_FR0_RFSYMBADLR_SMBA_POS                                    RBA_REG_FR_UL(4)
#define RBA_REG_FR0_RFSYMBADLR_SMBA_LEN                                    RBA_REG_FR_UL(12)

/* RBA_REG_FR0_RFPTR_PTD (RW) */
#define RBA_REG_FR0_RFPTR_PTD_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFPTR_PTD_LEN                                          RBA_REG_FR_UL(14)

/* RBA_REG_FR0_RFFLPCR_FLA_OR_PCA (RW) */
#define RBA_REG_FR0_RFFLPCR_FLA_OR_PCA_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFFLPCR_FLA_OR_PCA_LEN                                 RBA_REG_FR_UL(8)

/* RBA_REG_FR0_RFFLPCR_FLB_OR_PCB (RW) */
#define RBA_REG_FR0_RFFLPCR_FLB_OR_PCB_POS                                 RBA_REG_FR_UL(8)
#define RBA_REG_FR0_RFFLPCR_FLB_OR_PCB_LEN                                 RBA_REG_FR_UL(8)

/* RBA_REG_FR0_EEIFER_DRCE_IE (RW) */
#define RBA_REG_FR0_EEIFER_DRCE_IE_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR0_EEIFER_DRCE_IE_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EEIFER_DRNE_IE (RW) */
#define RBA_REG_FR0_EEIFER_DRNE_IE_POS                                     RBA_REG_FR_UL(1)
#define RBA_REG_FR0_EEIFER_DRNE_IE_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EEIFER_LRCE_IE (RW) */
#define RBA_REG_FR0_EEIFER_LRCE_IE_POS                                     RBA_REG_FR_UL(2)
#define RBA_REG_FR0_EEIFER_LRCE_IE_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EEIFER_LRNE_IE (RW) */
#define RBA_REG_FR0_EEIFER_LRNE_IE_POS                                     RBA_REG_FR_UL(3)
#define RBA_REG_FR0_EEIFER_LRNE_IE_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EEIFER_DRCE_IF (W1C) */
#define RBA_REG_FR0_EEIFER_DRCE_IF_POS                                     RBA_REG_FR_UL(8)
#define RBA_REG_FR0_EEIFER_DRCE_IF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EEIFER_DRNE_IF (W1C) */
#define RBA_REG_FR0_EEIFER_DRNE_IF_POS                                     RBA_REG_FR_UL(9)
#define RBA_REG_FR0_EEIFER_DRNE_IF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EEIFER_LRCE_IF (W1C) */
#define RBA_REG_FR0_EEIFER_LRCE_IF_POS                                     RBA_REG_FR_UL(10)
#define RBA_REG_FR0_EEIFER_LRCE_IF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EEIFER_LRNE_IF (W1C) */
#define RBA_REG_FR0_EEIFER_LRNE_IF_POS                                     RBA_REG_FR_UL(11)
#define RBA_REG_FR0_EEIFER_LRNE_IF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EEIFER_DRCE_OF (W1C) */
#define RBA_REG_FR0_EEIFER_DRCE_OF_POS                                     RBA_REG_FR_UL(12)
#define RBA_REG_FR0_EEIFER_DRCE_OF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EEIFER_DRNE_OF (W1C) */
#define RBA_REG_FR0_EEIFER_DRNE_OF_POS                                     RBA_REG_FR_UL(13)
#define RBA_REG_FR0_EEIFER_DRNE_OF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EEIFER_LRCE_OF (W1C) */
#define RBA_REG_FR0_EEIFER_LRCE_OF_POS                                     RBA_REG_FR_UL(14)
#define RBA_REG_FR0_EEIFER_LRCE_OF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EEIFER_LRNE_OF (W1C) */
#define RBA_REG_FR0_EEIFER_LRNE_OF_POS                                     RBA_REG_FR_UL(15)
#define RBA_REG_FR0_EEIFER_LRNE_OF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EERICR_EIE (RW) */
#define RBA_REG_FR0_EERICR_EIE_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_EERICR_EIE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EERICR_EIM (RW) */
#define RBA_REG_FR0_EERICR_EIM_POS                                         RBA_REG_FR_UL(1)
#define RBA_REG_FR0_EERICR_EIM_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EERICR_ERM (RW) */
#define RBA_REG_FR0_EERICR_ERM_POS                                         RBA_REG_FR_UL(4)
#define RBA_REG_FR0_EERICR_ERM_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EERICR_ERS (RW) */
#define RBA_REG_FR0_EERICR_ERS_POS                                         RBA_REG_FR_UL(8)
#define RBA_REG_FR0_EERICR_ERS_LEN                                         RBA_REG_FR_UL(2)

/* RBA_REG_FR0_EERICR_BSY (RO) */
#define RBA_REG_FR0_EERICR_BSY_POS                                         RBA_REG_FR_UL(15)
#define RBA_REG_FR0_EERICR_BSY_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EERAR_ADDR (RO) */
#define RBA_REG_FR0_EERAR_ADDR_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_EERAR_ADDR_LEN                                         RBA_REG_FR_UL(12)

/* RBA_REG_FR0_EERAR_BANK (RO) */
#define RBA_REG_FR0_EERAR_BANK_POS                                         RBA_REG_FR_UL(12)
#define RBA_REG_FR0_EERAR_BANK_LEN                                         RBA_REG_FR_UL(3)

/* RBA_REG_FR0_EERAR_MID (RO) */
#define RBA_REG_FR0_EERAR_MID_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR0_EERAR_MID_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EERDR_DATA (RO) */
#define RBA_REG_FR0_EERDR_DATA_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_EERDR_DATA_LEN                                         RBA_REG_FR_UL(16)

/* RBA_REG_FR0_EERCR_CODE (RO) */
#define RBA_REG_FR0_EERCR_CODE_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_EERCR_CODE_LEN                                         RBA_REG_FR_UL(5)

/* RBA_REG_FR0_EEIAR_ADDR (RW) */
#define RBA_REG_FR0_EEIAR_ADDR_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_EEIAR_ADDR_LEN                                         RBA_REG_FR_UL(12)

/* RBA_REG_FR0_EEIAR_BANK (RW) */
#define RBA_REG_FR0_EEIAR_BANK_POS                                         RBA_REG_FR_UL(12)
#define RBA_REG_FR0_EEIAR_BANK_LEN                                         RBA_REG_FR_UL(3)

/* RBA_REG_FR0_EEIAR_MID (RW) */
#define RBA_REG_FR0_EEIAR_MID_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR0_EEIAR_MID_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR0_EEIDR_DATA (RW) */
#define RBA_REG_FR0_EEIDR_DATA_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_EEIDR_DATA_LEN                                         RBA_REG_FR_UL(16)

/* RBA_REG_FR0_EEICR_CODE (RW) */
#define RBA_REG_FR0_EEICR_CODE_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR0_EEICR_CODE_LEN                                         RBA_REG_FR_UL(5)

/* RBA_REG_FR0_MBCCSRx_MBIF (W1C) */
#define RBA_REG_FR0_MBCCSRx_MBIF_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_MBCCSRx_MBIF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCSRx_LCKS (RO) */
#define RBA_REG_FR0_MBCCSRx_LCKS_POS                                       RBA_REG_FR_UL(1)
#define RBA_REG_FR0_MBCCSRx_LCKS_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCSRx_EDS (RO) */
#define RBA_REG_FR0_MBCCSRx_EDS_POS                                        RBA_REG_FR_UL(2)
#define RBA_REG_FR0_MBCCSRx_EDS_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCSRx_DVAL (RO) */
#define RBA_REG_FR0_MBCCSRx_DVAL_POS                                       RBA_REG_FR_UL(3)
#define RBA_REG_FR0_MBCCSRx_DVAL_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCSRx_DUP (RO) */
#define RBA_REG_FR0_MBCCSRx_DUP_POS                                        RBA_REG_FR_UL(4)
#define RBA_REG_FR0_MBCCSRx_DUP_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCSRx_MBIE (RW) */
#define RBA_REG_FR0_MBCCSRx_MBIE_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR0_MBCCSRx_MBIE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCSRx_LCKT (WORZ) */
#define RBA_REG_FR0_MBCCSRx_LCKT_POS                                       RBA_REG_FR_UL(9)
#define RBA_REG_FR0_MBCCSRx_LCKT_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCSRx_EDT (WO) */
#define RBA_REG_FR0_MBCCSRx_EDT_POS                                        RBA_REG_FR_UL(10)
#define RBA_REG_FR0_MBCCSRx_EDT_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCSRx_CMT (RW) */
#define RBA_REG_FR0_MBCCSRx_CMT_POS                                        RBA_REG_FR_UL(11)
#define RBA_REG_FR0_MBCCSRx_CMT_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCSRx_MTD (RW) */
#define RBA_REG_FR0_MBCCSRx_MTD_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR0_MBCCSRx_MTD_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCFRx_CCFVAL (RW) */
#define RBA_REG_FR0_MBCCFRx_CCFVAL_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR0_MBCCFRx_CCFVAL_LEN                                     RBA_REG_FR_UL(6)

/* RBA_REG_FR0_MBCCFRx_CCFMSK (RW) */
#define RBA_REG_FR0_MBCCFRx_CCFMSK_POS                                     RBA_REG_FR_UL(6)
#define RBA_REG_FR0_MBCCFRx_CCFMSK_LEN                                     RBA_REG_FR_UL(6)

/* RBA_REG_FR0_MBCCFRx_CCFE (RW) */
#define RBA_REG_FR0_MBCCFRx_CCFE_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR0_MBCCFRx_CCFE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCFRx_CHB (RW) */
#define RBA_REG_FR0_MBCCFRx_CHB_POS                                        RBA_REG_FR_UL(13)
#define RBA_REG_FR0_MBCCFRx_CHB_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCFRx_CHA (RW) */
#define RBA_REG_FR0_MBCCFRx_CHA_POS                                        RBA_REG_FR_UL(14)
#define RBA_REG_FR0_MBCCFRx_CHA_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBCCFRx_MTM (RW) */
#define RBA_REG_FR0_MBCCFRx_MTM_POS                                        RBA_REG_FR_UL(15)
#define RBA_REG_FR0_MBCCFRx_MTM_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR0_MBFIDRx_FID (RW) */
#define RBA_REG_FR0_MBFIDRx_FID_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR0_MBFIDRx_FID_LEN                                        RBA_REG_FR_UL(11)

/* RBA_REG_FR0_MBIDXRx_MBIDX (RW) */
#define RBA_REG_FR0_MBIDXRx_MBIDX_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR0_MBIDXRx_MBIDX_LEN                                      RBA_REG_FR_UL(8)

/* RBA_REG_FR0_MBDORx_MBDO (RW) */
#define RBA_REG_FR0_MBDORx_MBDO_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR0_MBDORx_MBDO_LEN                                        RBA_REG_FR_UL(16)

/* RBA_REG_FR0_LEETRx_LEETD (RW) */
#define RBA_REG_FR0_LEETRx_LEETD_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR0_LEETRx_LEETD_LEN                                       RBA_REG_FR_UL(16)

/* RBA_REG_FR1_MVR_PEVER (RO) */
#define RBA_REG_FR1_MVR_PEVER_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR1_MVR_PEVER_LEN                                          RBA_REG_FR_UL(8)

/* RBA_REG_FR1_MVR_CHIVER (RO) */
#define RBA_REG_FR1_MVR_CHIVER_POS                                         RBA_REG_FR_UL(8)
#define RBA_REG_FR1_MVR_CHIVER_LEN                                         RBA_REG_FR_UL(8)

/* RBA_REG_FR1_MCR_BITRATE (RW) */
#define RBA_REG_FR1_MCR_BITRATE_POS                                        RBA_REG_FR_UL(1)
#define RBA_REG_FR1_MCR_BITRATE_LEN                                        RBA_REG_FR_UL(3)

/* RBA_REG_FR1_MCR_CLKSEL (RW) */
#define RBA_REG_FR1_MCR_CLKSEL_POS                                         RBA_REG_FR_UL(4)
#define RBA_REG_FR1_MCR_CLKSEL_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MCR_FAM (RW) */
#define RBA_REG_FR1_MCR_FAM_POS                                            RBA_REG_FR_UL(6)
#define RBA_REG_FR1_MCR_FAM_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MCR_FUM (RW) */
#define RBA_REG_FR1_MCR_FUM_POS                                            RBA_REG_FR_UL(7)
#define RBA_REG_FR1_MCR_FUM_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MCR_ECCE (RW) */
#define RBA_REG_FR1_MCR_ECCE_POS                                           RBA_REG_FR_UL(9)
#define RBA_REG_FR1_MCR_ECCE_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MCR_SFFE (RW) */
#define RBA_REG_FR1_MCR_SFFE_POS                                           RBA_REG_FR_UL(10)
#define RBA_REG_FR1_MCR_SFFE_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MCR_CHA (RW) */
#define RBA_REG_FR1_MCR_CHA_POS                                            RBA_REG_FR_UL(11)
#define RBA_REG_FR1_MCR_CHA_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MCR_CHB (RW) */
#define RBA_REG_FR1_MCR_CHB_POS                                            RBA_REG_FR_UL(12)
#define RBA_REG_FR1_MCR_CHB_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MCR_SCM (RW) */
#define RBA_REG_FR1_MCR_SCM_POS                                            RBA_REG_FR_UL(13)
#define RBA_REG_FR1_MCR_SCM_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MCR_SBFF (RW) */
#define RBA_REG_FR1_MCR_SBFF_POS                                           RBA_REG_FR_UL(14)
#define RBA_REG_FR1_MCR_SBFF_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MCR_MEN (RW) */
#define RBA_REG_FR1_MCR_MEN_POS                                            RBA_REG_FR_UL(15)
#define RBA_REG_FR1_MCR_MEN_LEN                                            RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SYMBADHR_SMBA (RW) */
#define RBA_REG_FR1_SYMBADHR_SMBA_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SYMBADHR_SMBA_LEN                                      RBA_REG_FR_UL(16)

/* RBA_REG_FR1_SYMBADLR_SMBA (RW) */
#define RBA_REG_FR1_SYMBADLR_SMBA_POS                                      RBA_REG_FR_UL(4)
#define RBA_REG_FR1_SYMBADLR_SMBA_LEN                                      RBA_REG_FR_UL(12)

/* RBA_REG_FR1_STBSCR_STBPSEL (RW) */
#define RBA_REG_FR1_STBSCR_STBPSEL_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR1_STBSCR_STBPSEL_LEN                                     RBA_REG_FR_UL(2)

/* RBA_REG_FR1_STBSCR_ENB (RW) */
#define RBA_REG_FR1_STBSCR_ENB_POS                                         RBA_REG_FR_UL(4)
#define RBA_REG_FR1_STBSCR_ENB_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_STBSCR_SEL (RW) */
#define RBA_REG_FR1_STBSCR_SEL_POS                                         RBA_REG_FR_UL(8)
#define RBA_REG_FR1_STBSCR_SEL_LEN                                         RBA_REG_FR_UL(4)

/* RBA_REG_FR1_STBSCR_WMD (WORZ) */
#define RBA_REG_FR1_STBSCR_WMD_POS                                         RBA_REG_FR_UL(15)
#define RBA_REG_FR1_STBSCR_WMD_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBDSR_MBSEG1DS (RW) */
#define RBA_REG_FR1_MBDSR_MBSEG1DS_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR1_MBDSR_MBSEG1DS_LEN                                     RBA_REG_FR_UL(7)

/* RBA_REG_FR1_MBDSR_MBSEG2DS (RW) */
#define RBA_REG_FR1_MBDSR_MBSEG2DS_POS                                     RBA_REG_FR_UL(8)
#define RBA_REG_FR1_MBDSR_MBSEG2DS_LEN                                     RBA_REG_FR_UL(7)

/* RBA_REG_FR1_MBSSUTR_LAST_MB_UTIL (RW) */
#define RBA_REG_FR1_MBSSUTR_LAST_MB_UTIL_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR1_MBSSUTR_LAST_MB_UTIL_LEN                               RBA_REG_FR_UL(7)

/* RBA_REG_FR1_MBSSUTR_LAST_MB_SEG1 (RW) */
#define RBA_REG_FR1_MBSSUTR_LAST_MB_SEG1_POS                               RBA_REG_FR_UL(8)
#define RBA_REG_FR1_MBSSUTR_LAST_MB_SEG1_LEN                               RBA_REG_FR_UL(7)

/* RBA_REG_FR1_PEDRAR_DAD (RO) */
#define RBA_REG_FR1_PEDRAR_DAD_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PEDRAR_DAD_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PEDRAR_ADDR (RW) */
#define RBA_REG_FR1_PEDRAR_ADDR_POS                                        RBA_REG_FR_UL(1)
#define RBA_REG_FR1_PEDRAR_ADDR_LEN                                        RBA_REG_FR_UL(11)

/* RBA_REG_FR1_PEDRAR_INST (RW) */
#define RBA_REG_FR1_PEDRAR_INST_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR1_PEDRAR_INST_LEN                                        RBA_REG_FR_UL(4)

/* RBA_REG_FR1_PEDRDR_DATA (RW) */
#define RBA_REG_FR1_PEDRDR_DATA_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PEDRDR_DATA_LEN                                        RBA_REG_FR_UL(16)

/* RBA_REG_FR1_POCR_POCCMD (RW) */
#define RBA_REG_FR1_POCR_POCCMD_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR1_POCR_POCCMD_LEN                                        RBA_REG_FR_UL(4)

/* RBA_REG_FR1_POCR_BSY_WMC (RW) */
#define RBA_REG_FR1_POCR_BSY_WMC_POS                                       RBA_REG_FR_UL(7)
#define RBA_REG_FR1_POCR_BSY_WMC_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_POCR_ERC_AP (RW) */
#define RBA_REG_FR1_POCR_ERC_AP_POS                                        RBA_REG_FR_UL(8)
#define RBA_REG_FR1_POCR_ERC_AP_LEN                                        RBA_REG_FR_UL(2)

/* RBA_REG_FR1_POCR_EOC_AP (RW) */
#define RBA_REG_FR1_POCR_EOC_AP_POS                                        RBA_REG_FR_UL(10)
#define RBA_REG_FR1_POCR_EOC_AP_LEN                                        RBA_REG_FR_UL(2)

/* RBA_REG_FR1_POCR_WME (WORZ) */
#define RBA_REG_FR1_POCR_WME_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR1_POCR_WME_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_TBIE (RW) */
#define RBA_REG_FR1_GIFER_TBIE_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_GIFER_TBIE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_RBIE (RW) */
#define RBA_REG_FR1_GIFER_RBIE_POS                                         RBA_REG_FR_UL(1)
#define RBA_REG_FR1_GIFER_RBIE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_FAFAIE (RW) */
#define RBA_REG_FR1_GIFER_FAFAIE_POS                                       RBA_REG_FR_UL(2)
#define RBA_REG_FR1_GIFER_FAFAIE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_FAFBIE (RW) */
#define RBA_REG_FR1_GIFER_FAFBIE_POS                                       RBA_REG_FR_UL(3)
#define RBA_REG_FR1_GIFER_FAFBIE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_WUPIE (RW) */
#define RBA_REG_FR1_GIFER_WUPIE_POS                                        RBA_REG_FR_UL(4)
#define RBA_REG_FR1_GIFER_WUPIE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_CHIE (RW) */
#define RBA_REG_FR1_GIFER_CHIE_POS                                         RBA_REG_FR_UL(5)
#define RBA_REG_FR1_GIFER_CHIE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_PRIE (RW) */
#define RBA_REG_FR1_GIFER_PRIE_POS                                         RBA_REG_FR_UL(6)
#define RBA_REG_FR1_GIFER_PRIE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_MIE (RW) */
#define RBA_REG_FR1_GIFER_MIE_POS                                          RBA_REG_FR_UL(7)
#define RBA_REG_FR1_GIFER_MIE_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_TBIF (RO) */
#define RBA_REG_FR1_GIFER_TBIF_POS                                         RBA_REG_FR_UL(8)
#define RBA_REG_FR1_GIFER_TBIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_RBIF (RO) */
#define RBA_REG_FR1_GIFER_RBIF_POS                                         RBA_REG_FR_UL(9)
#define RBA_REG_FR1_GIFER_RBIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_FAFAIF (W1C) */
#define RBA_REG_FR1_GIFER_FAFAIF_POS                                       RBA_REG_FR_UL(10)
#define RBA_REG_FR1_GIFER_FAFAIF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_FAFBIF (W1C) */
#define RBA_REG_FR1_GIFER_FAFBIF_POS                                       RBA_REG_FR_UL(11)
#define RBA_REG_FR1_GIFER_FAFBIF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_WUPIF (W1C) */
#define RBA_REG_FR1_GIFER_WUPIF_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR1_GIFER_WUPIF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_CHIF (RO) */
#define RBA_REG_FR1_GIFER_CHIF_POS                                         RBA_REG_FR_UL(13)
#define RBA_REG_FR1_GIFER_CHIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_PRIF (RO) */
#define RBA_REG_FR1_GIFER_PRIF_POS                                         RBA_REG_FR_UL(14)
#define RBA_REG_FR1_GIFER_PRIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_GIFER_MIF (RO) */
#define RBA_REG_FR1_GIFER_MIF_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR1_GIFER_MIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_CYS_IF (W1C) */
#define RBA_REG_FR1_PIFR0_CYS_IF_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PIFR0_CYS_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_TI1_IF (W1C) */
#define RBA_REG_FR1_PIFR0_TI1_IF_POS                                       RBA_REG_FR_UL(1)
#define RBA_REG_FR1_PIFR0_TI1_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_TI2_IF (W1C) */
#define RBA_REG_FR1_PIFR0_TI2_IF_POS                                       RBA_REG_FR_UL(2)
#define RBA_REG_FR1_PIFR0_TI2_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_TBVA_IF (W1C) */
#define RBA_REG_FR1_PIFR0_TBVA_IF_POS                                      RBA_REG_FR_UL(3)
#define RBA_REG_FR1_PIFR0_TBVA_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_TBVB_IF (W1C) */
#define RBA_REG_FR1_PIFR0_TBVB_IF_POS                                      RBA_REG_FR_UL(4)
#define RBA_REG_FR1_PIFR0_TBVB_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_LTXA_IF (W1C) */
#define RBA_REG_FR1_PIFR0_LTXA_IF_POS                                      RBA_REG_FR_UL(5)
#define RBA_REG_FR1_PIFR0_LTXA_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_LTXB_IF (W1C) */
#define RBA_REG_FR1_PIFR0_LTXB_IF_POS                                      RBA_REG_FR_UL(6)
#define RBA_REG_FR1_PIFR0_LTXB_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_MTX_IF (W1C) */
#define RBA_REG_FR1_PIFR0_MTX_IF_POS                                       RBA_REG_FR_UL(7)
#define RBA_REG_FR1_PIFR0_MTX_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_MXS_IF (W1C) */
#define RBA_REG_FR1_PIFR0_MXS_IF_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR1_PIFR0_MXS_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_CCL_IF (W1C) */
#define RBA_REG_FR1_PIFR0_CCL_IF_POS                                       RBA_REG_FR_UL(9)
#define RBA_REG_FR1_PIFR0_CCL_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_MOC_IF (W1C) */
#define RBA_REG_FR1_PIFR0_MOC_IF_POS                                       RBA_REG_FR_UL(10)
#define RBA_REG_FR1_PIFR0_MOC_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_MRC_IF (W1C) */
#define RBA_REG_FR1_PIFR0_MRC_IF_POS                                       RBA_REG_FR_UL(11)
#define RBA_REG_FR1_PIFR0_MRC_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_CSA_IF (W1C) */
#define RBA_REG_FR1_PIFR0_CSA_IF_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR1_PIFR0_CSA_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_ILCF_IF (W1C) */
#define RBA_REG_FR1_PIFR0_ILCF_IF_POS                                      RBA_REG_FR_UL(13)
#define RBA_REG_FR1_PIFR0_ILCF_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_INTL_IF (W1C) */
#define RBA_REG_FR1_PIFR0_INTL_IF_POS                                      RBA_REG_FR_UL(14)
#define RBA_REG_FR1_PIFR0_INTL_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR0_FATL_IF (W1C) */
#define RBA_REG_FR1_PIFR0_FATL_IF_POS                                      RBA_REG_FR_UL(15)
#define RBA_REG_FR1_PIFR0_FATL_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR1_ODT_IF (W1C) */
#define RBA_REG_FR1_PIFR1_ODT_IF_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR1_PIFR1_ODT_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR1_EVT_IF (W1C) */
#define RBA_REG_FR1_PIFR1_EVT_IF_POS                                       RBA_REG_FR_UL(5)
#define RBA_REG_FR1_PIFR1_EVT_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR1_SSI0_IF (W1C) */
#define RBA_REG_FR1_PIFR1_SSI0_IF_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR1_PIFR1_SSI0_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR1_SSI1_IF (W1C) */
#define RBA_REG_FR1_PIFR1_SSI1_IF_POS                                      RBA_REG_FR_UL(9)
#define RBA_REG_FR1_PIFR1_SSI1_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR1_SSI2_IF (W1C) */
#define RBA_REG_FR1_PIFR1_SSI2_IF_POS                                      RBA_REG_FR_UL(10)
#define RBA_REG_FR1_PIFR1_SSI2_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR1_SSI3_IF (W1C) */
#define RBA_REG_FR1_PIFR1_SSI3_IF_POS                                      RBA_REG_FR_UL(11)
#define RBA_REG_FR1_PIFR1_SSI3_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR1_PSC_IF (W1C) */
#define RBA_REG_FR1_PIFR1_PSC_IF_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR1_PIFR1_PSC_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR1_PECF_IF (W1C) */
#define RBA_REG_FR1_PIFR1_PECF_IF_POS                                      RBA_REG_FR_UL(13)
#define RBA_REG_FR1_PIFR1_PECF_IF_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR1_IPC_IF (W1C) */
#define RBA_REG_FR1_PIFR1_IPC_IF_POS                                       RBA_REG_FR_UL(14)
#define RBA_REG_FR1_PIFR1_IPC_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIFR1_EMC_IF (W1C) */
#define RBA_REG_FR1_PIFR1_EMC_IF_POS                                       RBA_REG_FR_UL(15)
#define RBA_REG_FR1_PIFR1_EMC_IF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_CYS_IE (RW) */
#define RBA_REG_FR1_PIER0_CYS_IE_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PIER0_CYS_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_TI1_IE (RW) */
#define RBA_REG_FR1_PIER0_TI1_IE_POS                                       RBA_REG_FR_UL(1)
#define RBA_REG_FR1_PIER0_TI1_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_TI2_IE (RW) */
#define RBA_REG_FR1_PIER0_TI2_IE_POS                                       RBA_REG_FR_UL(2)
#define RBA_REG_FR1_PIER0_TI2_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_TBVA_IE (RW) */
#define RBA_REG_FR1_PIER0_TBVA_IE_POS                                      RBA_REG_FR_UL(3)
#define RBA_REG_FR1_PIER0_TBVA_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_TBVB_IE (RW) */
#define RBA_REG_FR1_PIER0_TBVB_IE_POS                                      RBA_REG_FR_UL(4)
#define RBA_REG_FR1_PIER0_TBVB_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_LTXA_IE (RW) */
#define RBA_REG_FR1_PIER0_LTXA_IE_POS                                      RBA_REG_FR_UL(5)
#define RBA_REG_FR1_PIER0_LTXA_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_LTXB_IE (RW) */
#define RBA_REG_FR1_PIER0_LTXB_IE_POS                                      RBA_REG_FR_UL(6)
#define RBA_REG_FR1_PIER0_LTXB_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_MTX_IE (RW) */
#define RBA_REG_FR1_PIER0_MTX_IE_POS                                       RBA_REG_FR_UL(7)
#define RBA_REG_FR1_PIER0_MTX_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_MXS_IE (RW) */
#define RBA_REG_FR1_PIER0_MXS_IE_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR1_PIER0_MXS_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_CCL_IE (RW) */
#define RBA_REG_FR1_PIER0_CCL_IE_POS                                       RBA_REG_FR_UL(9)
#define RBA_REG_FR1_PIER0_CCL_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_MOC_IE (RW) */
#define RBA_REG_FR1_PIER0_MOC_IE_POS                                       RBA_REG_FR_UL(10)
#define RBA_REG_FR1_PIER0_MOC_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_MRC_IE (RW) */
#define RBA_REG_FR1_PIER0_MRC_IE_POS                                       RBA_REG_FR_UL(11)
#define RBA_REG_FR1_PIER0_MRC_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_CSA_IE (RW) */
#define RBA_REG_FR1_PIER0_CSA_IE_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR1_PIER0_CSA_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_ILCF_IE (RW) */
#define RBA_REG_FR1_PIER0_ILCF_IE_POS                                      RBA_REG_FR_UL(13)
#define RBA_REG_FR1_PIER0_ILCF_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_INTL_IE (RW) */
#define RBA_REG_FR1_PIER0_INTL_IE_POS                                      RBA_REG_FR_UL(14)
#define RBA_REG_FR1_PIER0_INTL_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER0_FATL_IE (RW) */
#define RBA_REG_FR1_PIER0_FATL_IE_POS                                      RBA_REG_FR_UL(15)
#define RBA_REG_FR1_PIER0_FATL_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER1_ODT_IE (RW) */
#define RBA_REG_FR1_PIER1_ODT_IE_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR1_PIER1_ODT_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER1_EVT_IE (RW) */
#define RBA_REG_FR1_PIER1_EVT_IE_POS                                       RBA_REG_FR_UL(5)
#define RBA_REG_FR1_PIER1_EVT_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER1_SSI0_IE (RW) */
#define RBA_REG_FR1_PIER1_SSI0_IE_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR1_PIER1_SSI0_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER1_SSI1_IE (RW) */
#define RBA_REG_FR1_PIER1_SSI1_IE_POS                                      RBA_REG_FR_UL(9)
#define RBA_REG_FR1_PIER1_SSI1_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER1_SSI2_IE (RW) */
#define RBA_REG_FR1_PIER1_SSI2_IE_POS                                      RBA_REG_FR_UL(10)
#define RBA_REG_FR1_PIER1_SSI2_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER1_SSI3_IE (RW) */
#define RBA_REG_FR1_PIER1_SSI3_IE_POS                                      RBA_REG_FR_UL(11)
#define RBA_REG_FR1_PIER1_SSI3_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER1_PSC_IE (RW) */
#define RBA_REG_FR1_PIER1_PSC_IE_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR1_PIER1_PSC_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER1_PECF_IE (RW) */
#define RBA_REG_FR1_PIER1_PECF_IE_POS                                      RBA_REG_FR_UL(13)
#define RBA_REG_FR1_PIER1_PECF_IE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER1_IPC_IE (RW) */
#define RBA_REG_FR1_PIER1_IPC_IE_POS                                       RBA_REG_FR_UL(14)
#define RBA_REG_FR1_PIER1_IPC_IE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PIER1_EMC_IE (RW) */
#define RBA_REG_FR1_PIER1_EMC_IE_POS                                       RBA_REG_FR_UL(15)
#define RBA_REG_FR1_PIER1_EMC_IE_LEN                                       RBA_REG_FR_UL(1)
/* RBA_REG_FR1_CHIERFR_ILSA_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_ILSA_EF_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR1_CHIERFR_ILSA_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_NMF_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_NMF_EF_POS                                     RBA_REG_FR_UL(1)
#define RBA_REG_FR1_CHIERFR_NMF_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_NML_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_NML_EF_POS                                     RBA_REG_FR_UL(2)
#define RBA_REG_FR1_CHIERFR_NML_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_SPL_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_SPL_EF_POS                                     RBA_REG_FR_UL(3)
#define RBA_REG_FR1_CHIERFR_SPL_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_DPL_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_DPL_EF_POS                                     RBA_REG_FR_UL(4)
#define RBA_REG_FR1_CHIERFR_DPL_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_FID_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_FID_EF_POS                                     RBA_REG_FR_UL(5)
#define RBA_REG_FR1_CHIERFR_FID_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_SBCF_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_SBCF_EF_POS                                    RBA_REG_FR_UL(6)
#define RBA_REG_FR1_CHIERFR_SBCF_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_LCK_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_LCK_EF_POS                                     RBA_REG_FR_UL(8)
#define RBA_REG_FR1_CHIERFR_LCK_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_MBU_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_MBU_EF_POS                                     RBA_REG_FR_UL(9)
#define RBA_REG_FR1_CHIERFR_MBU_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_MBS_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_MBS_EF_POS                                     RBA_REG_FR_UL(10)
#define RBA_REG_FR1_CHIERFR_MBS_EF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_FOVA_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_FOVA_EF_POS                                    RBA_REG_FR_UL(11)
#define RBA_REG_FR1_CHIERFR_FOVA_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_FOVB_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_FOVB_EF_POS                                    RBA_REG_FR_UL(12)
#define RBA_REG_FR1_CHIERFR_FOVB_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_PCMI_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_PCMI_EF_POS                                    RBA_REG_FR_UL(13)
#define RBA_REG_FR1_CHIERFR_PCMI_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_FRLA_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_FRLA_EF_POS                                    RBA_REG_FR_UL(14)
#define RBA_REG_FR1_CHIERFR_FRLA_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CHIERFR_FRLB_EF (W1C) */
#define RBA_REG_FR1_CHIERFR_FRLB_EF_POS                                    RBA_REG_FR_UL(15)
#define RBA_REG_FR1_CHIERFR_FRLB_EF_LEN                                    RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBIVEC_RBIVEC (RW) */
#define RBA_REG_FR1_MBIVEC_RBIVEC_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR1_MBIVEC_RBIVEC_LEN                                      RBA_REG_FR_UL(7)

/* RBA_REG_FR1_MBIVEC_TBIVEC (RW) */
#define RBA_REG_FR1_MBIVEC_TBIVEC_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR1_MBIVEC_TBIVEC_LEN                                      RBA_REG_FR_UL(7)

/* RBA_REG_FR1_CASERCR_CHAERSCNT (RO) */
#define RBA_REG_FR1_CASERCR_CHAERSCNT_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR1_CASERCR_CHAERSCNT_LEN                                  RBA_REG_FR_UL(16)

/* RBA_REG_FR1_CBSERCR_CHBERSCNT (RO) */
#define RBA_REG_FR1_CBSERCR_CHBERSCNT_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR1_CBSERCR_CHBERSCNT_LEN                                  RBA_REG_FR_UL(16)

/* RBA_REG_FR1_PSR0_WAKEUPSTATUS (RO) */
#define RBA_REG_FR1_PSR0_WAKEUPSTATUS_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PSR0_WAKEUPSTATUS_LEN                                  RBA_REG_FR_UL(3)

/* RBA_REG_FR1_PSR0_STARTUPSTATE (RO) */
#define RBA_REG_FR1_PSR0_STARTUPSTATE_POS                                  RBA_REG_FR_UL(4)
#define RBA_REG_FR1_PSR0_STARTUPSTATE_LEN                                  RBA_REG_FR_UL(4)

/* RBA_REG_FR1_PSR0_PROTSTATE (RO) */
#define RBA_REG_FR1_PSR0_PROTSTATE_POS                                     RBA_REG_FR_UL(8)
#define RBA_REG_FR1_PSR0_PROTSTATE_LEN                                     RBA_REG_FR_UL(3)

/* RBA_REG_FR1_PSR0_SLOTMODE (RO) */
#define RBA_REG_FR1_PSR0_SLOTMODE_POS                                      RBA_REG_FR_UL(12)
#define RBA_REG_FR1_PSR0_SLOTMODE_LEN                                      RBA_REG_FR_UL(2)

/* RBA_REG_FR1_PSR0_ERRMODE (RO) */
#define RBA_REG_FR1_PSR0_ERRMODE_POS                                       RBA_REG_FR_UL(14)
#define RBA_REG_FR1_PSR0_ERRMODE_LEN                                       RBA_REG_FR_UL(2)

/* RBA_REG_FR1_PSR1_APTAC (RO) */
#define RBA_REG_FR1_PSR1_APTAC_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PSR1_APTAC_LEN                                         RBA_REG_FR_UL(5)

/* RBA_REG_FR1_PSR1_FRZ (RO) */
#define RBA_REG_FR1_PSR1_FRZ_POS                                           RBA_REG_FR_UL(5)
#define RBA_REG_FR1_PSR1_FRZ_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR1_HHR (RO) */
#define RBA_REG_FR1_PSR1_HHR_POS                                           RBA_REG_FR_UL(6)
#define RBA_REG_FR1_PSR1_HHR_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR1_CPN (RO) */
#define RBA_REG_FR1_PSR1_CPN_POS                                           RBA_REG_FR_UL(7)
#define RBA_REG_FR1_PSR1_CPN_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR1_REMCSAT (RO) */
#define RBA_REG_FR1_PSR1_REMCSAT_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR1_PSR1_REMCSAT_LEN                                       RBA_REG_FR_UL(5)

/* RBA_REG_FR1_PSR1_CSP (RO) */
#define RBA_REG_FR1_PSR1_CSP_POS                                           RBA_REG_FR_UL(14)
#define RBA_REG_FR1_PSR1_CSP_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR1_CSAA (W1C) */
#define RBA_REG_FR1_PSR1_CSAA_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR1_PSR1_CSAA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR2_CKCORFCNT (RO) */
#define RBA_REG_FR1_PSR2_CKCORFCNT_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PSR2_CKCORFCNT_LEN                                     RBA_REG_FR_UL(4)

/* RBA_REG_FR1_PSR2_MTA (RO) */
#define RBA_REG_FR1_PSR2_MTA_POS                                           RBA_REG_FR_UL(4)
#define RBA_REG_FR1_PSR2_MTA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR2_SSEA (RO) */
#define RBA_REG_FR1_PSR2_SSEA_POS                                          RBA_REG_FR_UL(5)
#define RBA_REG_FR1_PSR2_SSEA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR2_SBVA (RO) */
#define RBA_REG_FR1_PSR2_SBVA_POS                                          RBA_REG_FR_UL(6)
#define RBA_REG_FR1_PSR2_SBVA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR2_STCA (RO) */
#define RBA_REG_FR1_PSR2_STCA_POS                                          RBA_REG_FR_UL(7)
#define RBA_REG_FR1_PSR2_STCA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR2_NSEA (RO) */
#define RBA_REG_FR1_PSR2_NSEA_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR1_PSR2_NSEA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR2_NBVA (RO) */
#define RBA_REG_FR1_PSR2_NBVA_POS                                          RBA_REG_FR_UL(9)
#define RBA_REG_FR1_PSR2_NBVA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR2_MTB (RO) */
#define RBA_REG_FR1_PSR2_MTB_POS                                           RBA_REG_FR_UL(10)
#define RBA_REG_FR1_PSR2_MTB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR2_SSEB (RO) */
#define RBA_REG_FR1_PSR2_SSEB_POS                                          RBA_REG_FR_UL(11)
#define RBA_REG_FR1_PSR2_SSEB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR2_SBVB (RO) */
#define RBA_REG_FR1_PSR2_SBVB_POS                                          RBA_REG_FR_UL(12)
#define RBA_REG_FR1_PSR2_SBVB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR2_STCB (RO) */
#define RBA_REG_FR1_PSR2_STCB_POS                                          RBA_REG_FR_UL(13)
#define RBA_REG_FR1_PSR2_STCB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR2_NSEB (RO) */
#define RBA_REG_FR1_PSR2_NSEB_POS                                          RBA_REG_FR_UL(14)
#define RBA_REG_FR1_PSR2_NSEB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR2_NBVB (RO) */
#define RBA_REG_FR1_PSR2_NBVB_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR1_PSR2_NBVB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR3_AVFA (W1C) */
#define RBA_REG_FR1_PSR3_AVFA_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PSR3_AVFA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR3_ASEA (W1C) */
#define RBA_REG_FR1_PSR3_ASEA_POS                                          RBA_REG_FR_UL(1)
#define RBA_REG_FR1_PSR3_ASEA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR3_ACEA (W1C) */
#define RBA_REG_FR1_PSR3_ACEA_POS                                          RBA_REG_FR_UL(2)
#define RBA_REG_FR1_PSR3_ACEA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR3_AACA (W1C) */
#define RBA_REG_FR1_PSR3_AACA_POS                                          RBA_REG_FR_UL(3)
#define RBA_REG_FR1_PSR3_AACA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR3_ABVA (W1C) */
#define RBA_REG_FR1_PSR3_ABVA_POS                                          RBA_REG_FR_UL(4)
#define RBA_REG_FR1_PSR3_ABVA_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR3_WUA (W1C) */
#define RBA_REG_FR1_PSR3_WUA_POS                                           RBA_REG_FR_UL(5)
#define RBA_REG_FR1_PSR3_WUA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR3_AVFB (W1C) */
#define RBA_REG_FR1_PSR3_AVFB_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR1_PSR3_AVFB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR3_ASEB (W1C) */
#define RBA_REG_FR1_PSR3_ASEB_POS                                          RBA_REG_FR_UL(9)
#define RBA_REG_FR1_PSR3_ASEB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR3_ACEB (W1C) */
#define RBA_REG_FR1_PSR3_ACEB_POS                                          RBA_REG_FR_UL(10)
#define RBA_REG_FR1_PSR3_ACEB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR3_AACB (W1C) */
#define RBA_REG_FR1_PSR3_AACB_POS                                          RBA_REG_FR_UL(11)
#define RBA_REG_FR1_PSR3_AACB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR3_ABVB (W1C) */
#define RBA_REG_FR1_PSR3_ABVB_POS                                          RBA_REG_FR_UL(12)
#define RBA_REG_FR1_PSR3_ABVB_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PSR3_WUB (W1C) */
#define RBA_REG_FR1_PSR3_WUB_POS                                           RBA_REG_FR_UL(13)
#define RBA_REG_FR1_PSR3_WUB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MTCTR_MTCT (RO) */
#define RBA_REG_FR1_MTCTR_MTCT_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_MTCTR_MTCT_LEN                                         RBA_REG_FR_UL(14)

/* RBA_REG_FR1_CYCTR_CYCCNT (RO) */
#define RBA_REG_FR1_CYCTR_CYCCNT_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_CYCTR_CYCCNT_LEN                                       RBA_REG_FR_UL(6)

/* RBA_REG_FR1_SLTCTAR_SLOTCNTA (RO) */
#define RBA_REG_FR1_SLTCTAR_SLOTCNTA_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SLTCTAR_SLOTCNTA_LEN                                   RBA_REG_FR_UL(11)

/* RBA_REG_FR1_SLTCTBR_SLOTCNTB (RO) */
#define RBA_REG_FR1_SLTCTBR_SLOTCNTB_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SLTCTBR_SLOTCNTB_LEN                                   RBA_REG_FR_UL(11)

/* RBA_REG_FR1_RTCORVR_RATECORR (RO) */
#define RBA_REG_FR1_RTCORVR_RATECORR_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RTCORVR_RATECORR_LEN                                   RBA_REG_FR_UL(16)

/* RBA_REG_FR1_OFCORVR_OFFSETCORR (RO) */
#define RBA_REG_FR1_OFCORVR_OFFSETCORR_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR1_OFCORVR_OFFSETCORR_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR1_CIFR_TBIF (RO) */
#define RBA_REG_FR1_CIFR_TBIF_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR1_CIFR_TBIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CIFR_RBIF (RO) */
#define RBA_REG_FR1_CIFR_RBIF_POS                                          RBA_REG_FR_UL(1)
#define RBA_REG_FR1_CIFR_RBIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CIFR_FAFAIF (RO) */
#define RBA_REG_FR1_CIFR_FAFAIF_POS                                        RBA_REG_FR_UL(2)
#define RBA_REG_FR1_CIFR_FAFAIF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CIFR_FAFBIF (RO) */
#define RBA_REG_FR1_CIFR_FAFBIF_POS                                        RBA_REG_FR_UL(3)
#define RBA_REG_FR1_CIFR_FAFBIF_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CIFR_WUPIF (RO) */
#define RBA_REG_FR1_CIFR_WUPIF_POS                                         RBA_REG_FR_UL(4)
#define RBA_REG_FR1_CIFR_WUPIF_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CIFR_CHIF (RO) */
#define RBA_REG_FR1_CIFR_CHIF_POS                                          RBA_REG_FR_UL(5)
#define RBA_REG_FR1_CIFR_CHIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CIFR_PRIF (RO) */
#define RBA_REG_FR1_CIFR_PRIF_POS                                          RBA_REG_FR_UL(6)
#define RBA_REG_FR1_CIFR_PRIF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_CIFR_MIF (RO) */
#define RBA_REG_FR1_CIFR_MIF_POS                                           RBA_REG_FR_UL(7)
#define RBA_REG_FR1_CIFR_MIF_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SYMATOR_TIMEOUT (RW) */
#define RBA_REG_FR1_SYMATOR_TIMEOUT_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SYMATOR_TIMEOUT_LEN                                    RBA_REG_FR_UL(8)

/* RBA_REG_FR1_SFCNTR_SFODA (RO) */
#define RBA_REG_FR1_SFCNTR_SFODA_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SFCNTR_SFODA_LEN                                       RBA_REG_FR_UL(4)

/* RBA_REG_FR1_SFCNTR_SFODB (RO) */
#define RBA_REG_FR1_SFCNTR_SFODB_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR1_SFCNTR_SFODB_LEN                                       RBA_REG_FR_UL(4)

/* RBA_REG_FR1_SFCNTR_SFEVA (RO) */
#define RBA_REG_FR1_SFCNTR_SFEVA_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR1_SFCNTR_SFEVA_LEN                                       RBA_REG_FR_UL(4)

/* RBA_REG_FR1_SFCNTR_SFEVB (RO) */
#define RBA_REG_FR1_SFCNTR_SFEVB_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR1_SFCNTR_SFEVB_LEN                                       RBA_REG_FR_UL(4)

/* RBA_REG_FR1_SFTOR_SFT_OFFSET (RW) */
#define RBA_REG_FR1_SFTOR_SFT_OFFSET_POS                                   RBA_REG_FR_UL(1)
#define RBA_REG_FR1_SFTOR_SFT_OFFSET_LEN                                   RBA_REG_FR_UL(15)

/* RBA_REG_FR1_SFTCCSR_SIDEN (RW) */
#define RBA_REG_FR1_SFTCCSR_SIDEN_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SFTCCSR_SIDEN_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SFTCCSR_SDVEN (RW) */
#define RBA_REG_FR1_SFTCCSR_SDVEN_POS                                      RBA_REG_FR_UL(1)
#define RBA_REG_FR1_SFTCCSR_SDVEN_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SFTCCSR_OPT (WORZ) */
#define RBA_REG_FR1_SFTCCSR_OPT_POS                                        RBA_REG_FR_UL(2)
#define RBA_REG_FR1_SFTCCSR_OPT_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SFTCCSR_OVAL (RO) */
#define RBA_REG_FR1_SFTCCSR_OVAL_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR1_SFTCCSR_OVAL_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SFTCCSR_EVAL (RO) */
#define RBA_REG_FR1_SFTCCSR_EVAL_POS                                       RBA_REG_FR_UL(5)
#define RBA_REG_FR1_SFTCCSR_EVAL_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SFTCCSR_OLKS (RO) */
#define RBA_REG_FR1_SFTCCSR_OLKS_POS                                       RBA_REG_FR_UL(6)
#define RBA_REG_FR1_SFTCCSR_OLKS_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SFTCCSR_ELKS (RO) */
#define RBA_REG_FR1_SFTCCSR_ELKS_POS                                       RBA_REG_FR_UL(7)
#define RBA_REG_FR1_SFTCCSR_ELKS_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SFTCCSR_CYCNUM (RO) */
#define RBA_REG_FR1_SFTCCSR_CYCNUM_POS                                     RBA_REG_FR_UL(8)
#define RBA_REG_FR1_SFTCCSR_CYCNUM_LEN                                     RBA_REG_FR_UL(6)

/* RBA_REG_FR1_SFTCCSR_OLKT (WORZ) */
#define RBA_REG_FR1_SFTCCSR_OLKT_POS                                       RBA_REG_FR_UL(14)
#define RBA_REG_FR1_SFTCCSR_OLKT_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SFTCCSR_ELKT (WORZ) */
#define RBA_REG_FR1_SFTCCSR_ELKT_POS                                       RBA_REG_FR_UL(15)
#define RBA_REG_FR1_SFTCCSR_ELKT_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SFIDRFR_SYNFRID (RW) */
#define RBA_REG_FR1_SFIDRFR_SYNFRID_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SFIDRFR_SYNFRID_LEN                                    RBA_REG_FR_UL(10)

/* RBA_REG_FR1_SFIDAFVR_FVAL (RW) */
#define RBA_REG_FR1_SFIDAFVR_FVAL_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SFIDAFVR_FVAL_LEN                                      RBA_REG_FR_UL(10)

/* RBA_REG_FR1_SFIDAFMR_FMSK (RW) */
#define RBA_REG_FR1_SFIDAFMR_FMSK_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SFIDAFMR_FMSK_LEN                                      RBA_REG_FR_UL(10)

/* RBA_REG_FR1_NMVRx_NMVP (RO) */
#define RBA_REG_FR1_NMVRx_NMVP_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_NMVRx_NMVP_LEN                                         RBA_REG_FR_UL(16)

/* RBA_REG_FR1_NMVLR_NMVL (RW) */
#define RBA_REG_FR1_NMVLR_NMVL_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_NMVLR_NMVL_LEN                                         RBA_REG_FR_UL(4)

/* RBA_REG_FR1_TICCR_T1ST (RO) */
#define RBA_REG_FR1_TICCR_T1ST_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_TICCR_T1ST_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_TICCR_T1TR (WORZ) */
#define RBA_REG_FR1_TICCR_T1TR_POS                                         RBA_REG_FR_UL(1)
#define RBA_REG_FR1_TICCR_T1TR_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_TICCR_T1SP (WORZ) */
#define RBA_REG_FR1_TICCR_T1SP_POS                                         RBA_REG_FR_UL(2)
#define RBA_REG_FR1_TICCR_T1SP_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_TICCR_T1_REP (RW) */
#define RBA_REG_FR1_TICCR_T1_REP_POS                                       RBA_REG_FR_UL(4)
#define RBA_REG_FR1_TICCR_T1_REP_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_TICCR_T2ST (RO) */
#define RBA_REG_FR1_TICCR_T2ST_POS                                         RBA_REG_FR_UL(8)
#define RBA_REG_FR1_TICCR_T2ST_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_TICCR_T2TR (WORZ) */
#define RBA_REG_FR1_TICCR_T2TR_POS                                         RBA_REG_FR_UL(9)
#define RBA_REG_FR1_TICCR_T2TR_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_TICCR_T2SP (WORZ) */
#define RBA_REG_FR1_TICCR_T2SP_POS                                         RBA_REG_FR_UL(10)
#define RBA_REG_FR1_TICCR_T2SP_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_TICCR_T2_REP (RW) */
#define RBA_REG_FR1_TICCR_T2_REP_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR1_TICCR_T2_REP_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_TICCR_T2_CFG (RW) */
#define RBA_REG_FR1_TICCR_T2_CFG_POS                                       RBA_REG_FR_UL(13)
#define RBA_REG_FR1_TICCR_T2_CFG_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_TI1CYSR_T1_CYC_MSK (RW) */
#define RBA_REG_FR1_TI1CYSR_T1_CYC_MSK_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR1_TI1CYSR_T1_CYC_MSK_LEN                                 RBA_REG_FR_UL(6)

/* RBA_REG_FR1_TI1CYSR_T1_CYC_VAL (RW) */
#define RBA_REG_FR1_TI1CYSR_T1_CYC_VAL_POS                                 RBA_REG_FR_UL(8)
#define RBA_REG_FR1_TI1CYSR_T1_CYC_VAL_LEN                                 RBA_REG_FR_UL(6)

/* RBA_REG_FR1_TI1MTOR_T1_MTOFFSET (RW) */
#define RBA_REG_FR1_TI1MTOR_T1_MTOFFSET_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR1_TI1MTOR_T1_MTOFFSET_LEN                                RBA_REG_FR_UL(14)

/* RBA_REG_FR1_TI2CR0_REL_T2MTCNT (RW) */
#define RBA_REG_FR1_TI2CR0_REL_T2MTCNT_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR1_TI2CR0_REL_T2MTCNT_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR1_TI2CR1_REL_T2MTCNT (RW) */
#define RBA_REG_FR1_TI2CR1_REL_T2MTCNT_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR1_TI2CR1_REL_T2MTCNT_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR1_SSSR_SLOTNUMBER (RW) */
#define RBA_REG_FR1_SSSR_SLOTNUMBER_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SSSR_SLOTNUMBER_LEN                                    RBA_REG_FR_UL(11)

/* RBA_REG_FR1_SSSR_SEL (RW) */
#define RBA_REG_FR1_SSSR_SEL_POS                                           RBA_REG_FR_UL(12)
#define RBA_REG_FR1_SSSR_SEL_LEN                                           RBA_REG_FR_UL(2)

/* RBA_REG_FR1_SSSR_WMD (WORZ) */
#define RBA_REG_FR1_SSSR_WMD_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR1_SSSR_WMD_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSCCR_STATUSMASK (RW) */
#define RBA_REG_FR1_SSCCR_STATUSMASK_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SSCCR_STATUSMASK_LEN                                   RBA_REG_FR_UL(4)

/* RBA_REG_FR1_SSCCR_SUF (RW) */
#define RBA_REG_FR1_SSCCR_SUF_POS                                          RBA_REG_FR_UL(4)
#define RBA_REG_FR1_SSCCR_SUF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSCCR_NUF (RW) */
#define RBA_REG_FR1_SSCCR_NUF_POS                                          RBA_REG_FR_UL(5)
#define RBA_REG_FR1_SSCCR_NUF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSCCR_SYF (RW) */
#define RBA_REG_FR1_SSCCR_SYF_POS                                          RBA_REG_FR_UL(6)
#define RBA_REG_FR1_SSCCR_SYF_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSCCR_VFR (RW) */
#define RBA_REG_FR1_SSCCR_VFR_POS                                          RBA_REG_FR_UL(7)
#define RBA_REG_FR1_SSCCR_VFR_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSCCR_MCY (RW) */
#define RBA_REG_FR1_SSCCR_MCY_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR1_SSCCR_MCY_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSCCR_CNTCFG (RW) */
#define RBA_REG_FR1_SSCCR_CNTCFG_POS                                       RBA_REG_FR_UL(9)
#define RBA_REG_FR1_SSCCR_CNTCFG_LEN                                       RBA_REG_FR_UL(2)

/* RBA_REG_FR1_SSCCR_SEL (RW) */
#define RBA_REG_FR1_SSCCR_SEL_POS                                          RBA_REG_FR_UL(12)
#define RBA_REG_FR1_SSCCR_SEL_LEN                                          RBA_REG_FR_UL(2)

/* RBA_REG_FR1_SSCCR_WMD (WORZ) */
#define RBA_REG_FR1_SSCCR_WMD_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR1_SSCCR_WMD_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_TCA (RO) */
#define RBA_REG_FR1_SSRx_TCA_POS                                           RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SSRx_TCA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_BVA (RO) */
#define RBA_REG_FR1_SSRx_BVA_POS                                           RBA_REG_FR_UL(1)
#define RBA_REG_FR1_SSRx_BVA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_CEA (RO) */
#define RBA_REG_FR1_SSRx_CEA_POS                                           RBA_REG_FR_UL(2)
#define RBA_REG_FR1_SSRx_CEA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_SEA (RO) */
#define RBA_REG_FR1_SSRx_SEA_POS                                           RBA_REG_FR_UL(3)
#define RBA_REG_FR1_SSRx_SEA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_SUA (RO) */
#define RBA_REG_FR1_SSRx_SUA_POS                                           RBA_REG_FR_UL(4)
#define RBA_REG_FR1_SSRx_SUA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_NFA (RO) */
#define RBA_REG_FR1_SSRx_NFA_POS                                           RBA_REG_FR_UL(5)
#define RBA_REG_FR1_SSRx_NFA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_SYA (RO) */
#define RBA_REG_FR1_SSRx_SYA_POS                                           RBA_REG_FR_UL(6)
#define RBA_REG_FR1_SSRx_SYA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_VFA (RO) */
#define RBA_REG_FR1_SSRx_VFA_POS                                           RBA_REG_FR_UL(7)
#define RBA_REG_FR1_SSRx_VFA_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_TCB (RO) */
#define RBA_REG_FR1_SSRx_TCB_POS                                           RBA_REG_FR_UL(8)
#define RBA_REG_FR1_SSRx_TCB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_BVB (RO) */
#define RBA_REG_FR1_SSRx_BVB_POS                                           RBA_REG_FR_UL(9)
#define RBA_REG_FR1_SSRx_BVB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_CEB (RO) */
#define RBA_REG_FR1_SSRx_CEB_POS                                           RBA_REG_FR_UL(10)
#define RBA_REG_FR1_SSRx_CEB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_SEB (RO) */
#define RBA_REG_FR1_SSRx_SEB_POS                                           RBA_REG_FR_UL(11)
#define RBA_REG_FR1_SSRx_SEB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_SUB (RO) */
#define RBA_REG_FR1_SSRx_SUB_POS                                           RBA_REG_FR_UL(12)
#define RBA_REG_FR1_SSRx_SUB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_NFB (RO) */
#define RBA_REG_FR1_SSRx_NFB_POS                                           RBA_REG_FR_UL(13)
#define RBA_REG_FR1_SSRx_NFB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_SYB (RO) */
#define RBA_REG_FR1_SSRx_SYB_POS                                           RBA_REG_FR_UL(14)
#define RBA_REG_FR1_SSRx_SYB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSRx_VFB (RO) */
#define RBA_REG_FR1_SSRx_VFB_POS                                           RBA_REG_FR_UL(15)
#define RBA_REG_FR1_SSRx_VFB_LEN                                           RBA_REG_FR_UL(1)

/* RBA_REG_FR1_SSCRx_SLOTSTATUSCNT (RO) */
#define RBA_REG_FR1_SSCRx_SLOTSTATUSCNT_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR1_SSCRx_SLOTSTATUSCNT_LEN                                RBA_REG_FR_UL(16)

/* RBA_REG_FR1_MTSACFR_CYCCNTVAL (RW) */
#define RBA_REG_FR1_MTSACFR_CYCCNTVAL_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR1_MTSACFR_CYCCNTVAL_LEN                                  RBA_REG_FR_UL(6)

/* RBA_REG_FR1_MTSACFR_CYCCNTMSK (RW) */
#define RBA_REG_FR1_MTSACFR_CYCCNTMSK_POS                                  RBA_REG_FR_UL(8)
#define RBA_REG_FR1_MTSACFR_CYCCNTMSK_LEN                                  RBA_REG_FR_UL(6)

/* RBA_REG_FR1_MTSACFR_MTE (RW) */
#define RBA_REG_FR1_MTSACFR_MTE_POS                                        RBA_REG_FR_UL(15)
#define RBA_REG_FR1_MTSACFR_MTE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MTSBCFR_CYCCNTVAL (RW) */
#define RBA_REG_FR1_MTSBCFR_CYCCNTVAL_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR1_MTSBCFR_CYCCNTVAL_LEN                                  RBA_REG_FR_UL(6)

/* RBA_REG_FR1_MTSBCFR_CYCCNTMSK (RW) */
#define RBA_REG_FR1_MTSBCFR_CYCCNTMSK_POS                                  RBA_REG_FR_UL(8)
#define RBA_REG_FR1_MTSBCFR_CYCCNTMSK_LEN                                  RBA_REG_FR_UL(6)

/* RBA_REG_FR1_MTSBCFR_MTE (RW) */
#define RBA_REG_FR1_MTSBCFR_MTE_POS                                        RBA_REG_FR_UL(15)
#define RBA_REG_FR1_MTSBCFR_MTE_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RSBIR_RSBIDX (RW) */
#define RBA_REG_FR1_RSBIR_RSBIDX_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RSBIR_RSBIDX_LEN                                       RBA_REG_FR_UL(8)

/* RBA_REG_FR1_RSBIR_SEL (RW) */
#define RBA_REG_FR1_RSBIR_SEL_POS                                          RBA_REG_FR_UL(12)
#define RBA_REG_FR1_RSBIR_SEL_LEN                                          RBA_REG_FR_UL(2)

/* RBA_REG_FR1_RSBIR_WMD (RW) */
#define RBA_REG_FR1_RSBIR_WMD_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR1_RSBIR_WMD_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RFWMSR_SEL (RW) */
#define RBA_REG_FR1_RFWMSR_SEL_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFWMSR_SEL_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RFWMSR_WM (RW) */
#define RBA_REG_FR1_RFWMSR_WM_POS                                          RBA_REG_FR_UL(8)
#define RBA_REG_FR1_RFWMSR_WM_LEN                                          RBA_REG_FR_UL(8)

/* RBA_REG_FR1_RFSIR_SIDX (RW) */
#define RBA_REG_FR1_RFSIR_SIDX_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFSIR_SIDX_LEN                                         RBA_REG_FR_UL(10)

/* RBA_REG_FR1_RFDSR_ENTRY_SIZE (RW) */
#define RBA_REG_FR1_RFDSR_ENTRY_SIZE_POS                                   RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFDSR_ENTRY_SIZE_LEN                                   RBA_REG_FR_UL(7)

/* RBA_REG_FR1_RFDSR_FIFO_DEPTH (RW) */
#define RBA_REG_FR1_RFDSR_FIFO_DEPTH_POS                                   RBA_REG_FR_UL(8)
#define RBA_REG_FR1_RFDSR_FIFO_DEPTH_LEN                                   RBA_REG_FR_UL(8)

/* RBA_REG_FR1_RFARIR_RDIDX (RO) */
#define RBA_REG_FR1_RFARIR_RDIDX_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFARIR_RDIDX_LEN                                       RBA_REG_FR_UL(10)

/* RBA_REG_FR1_RFBRIR_RDIDX (RO) */
#define RBA_REG_FR1_RFBRIR_RDIDX_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFBRIR_RDIDX_LEN                                       RBA_REG_FR_UL(10)

/* RBA_REG_FR1_RFMIDAFVR_MIDAFVAL (RW) */
#define RBA_REG_FR1_RFMIDAFVR_MIDAFVAL_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFMIDAFVR_MIDAFVAL_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR1_RFMIDAFMR_MIDAFMSK (RW) */
#define RBA_REG_FR1_RFMIDAFMR_MIDAFMSK_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFMIDAFMR_MIDAFMSK_LEN                                 RBA_REG_FR_UL(16)

/* RBA_REG_FR1_RFFIDRFVR_FIDRFVAL (RW) */
#define RBA_REG_FR1_RFFIDRFVR_FIDRFVAL_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFFIDRFVR_FIDRFVAL_LEN                                 RBA_REG_FR_UL(11)

/* RBA_REG_FR1_RFFIDRFMR_FIDRFMSK (RW) */
#define RBA_REG_FR1_RFFIDRFMR_FIDRFMSK_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFFIDRFMR_FIDRFMSK_LEN                                 RBA_REG_FR_UL(11)

/* RBA_REG_FR1_RFRFCFR_SID (RW) */
#define RBA_REG_FR1_RFRFCFR_SID_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFRFCFR_SID_LEN                                        RBA_REG_FR_UL(11)

/* RBA_REG_FR1_RFRFCFR_SEL (RW) */
#define RBA_REG_FR1_RFRFCFR_SEL_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR1_RFRFCFR_SEL_LEN                                        RBA_REG_FR_UL(2)

/* RBA_REG_FR1_RFRFCFR_IBD (RW) */
#define RBA_REG_FR1_RFRFCFR_IBD_POS                                        RBA_REG_FR_UL(14)
#define RBA_REG_FR1_RFRFCFR_IBD_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RFRFCFR_WMD (WORZ) */
#define RBA_REG_FR1_RFRFCFR_WMD_POS                                        RBA_REG_FR_UL(15)
#define RBA_REG_FR1_RFRFCFR_WMD_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RFRFCTR_F0EN (RW) */
#define RBA_REG_FR1_RFRFCTR_F0EN_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFRFCTR_F0EN_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RFRFCTR_F1EN (RW) */
#define RBA_REG_FR1_RFRFCTR_F1EN_POS                                       RBA_REG_FR_UL(1)
#define RBA_REG_FR1_RFRFCTR_F1EN_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RFRFCTR_F2EN (RW) */
#define RBA_REG_FR1_RFRFCTR_F2EN_POS                                       RBA_REG_FR_UL(2)
#define RBA_REG_FR1_RFRFCTR_F2EN_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RFRFCTR_F3EN (RW) */
#define RBA_REG_FR1_RFRFCTR_F3EN_POS                                       RBA_REG_FR_UL(3)
#define RBA_REG_FR1_RFRFCTR_F3EN_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RFRFCTR_F0MD (RW) */
#define RBA_REG_FR1_RFRFCTR_F0MD_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR1_RFRFCTR_F0MD_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RFRFCTR_F1MD (RW) */
#define RBA_REG_FR1_RFRFCTR_F1MD_POS                                       RBA_REG_FR_UL(9)
#define RBA_REG_FR1_RFRFCTR_F1MD_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RFRFCTR_F2MD (RW) */
#define RBA_REG_FR1_RFRFCTR_F2MD_POS                                       RBA_REG_FR_UL(10)
#define RBA_REG_FR1_RFRFCTR_F2MD_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RFRFCTR_F3MD (RW) */
#define RBA_REG_FR1_RFRFCTR_F3MD_POS                                       RBA_REG_FR_UL(11)
#define RBA_REG_FR1_RFRFCTR_F3MD_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_LDTXSLAR_LDYNTXSLOTA (RO) */
#define RBA_REG_FR1_LDTXSLAR_LDYNTXSLOTA_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR1_LDTXSLAR_LDYNTXSLOTA_LEN                               RBA_REG_FR_UL(11)

/* RBA_REG_FR1_LDTXSLBR_LDYNTXSLOTB (RO) */
#define RBA_REG_FR1_LDTXSLBR_LDYNTXSLOTB_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR1_LDTXSLBR_LDYNTXSLOTB_LEN                               RBA_REG_FR_UL(11)

/* RBA_REG_FR1_PCR0_STATIC_SLOT_LENGTH (RW) */
#define RBA_REG_FR1_PCR0_STATIC_SLOT_LENGTH_POS                            RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR0_STATIC_SLOT_LENGTH_LEN                            RBA_REG_FR_UL(10)

/* RBA_REG_FR1_PCR0_ACTION_POINT_OFFSET (RW) */
#define RBA_REG_FR1_PCR0_ACTION_POINT_OFFSET_POS                           RBA_REG_FR_UL(10)
#define RBA_REG_FR1_PCR0_ACTION_POINT_OFFSET_LEN                           RBA_REG_FR_UL(6)

/* RBA_REG_FR1_PCR1_MACRO_AFTER_FIRST_STATIC_SLOT (RW) */
#define RBA_REG_FR1_PCR1_MACRO_AFTER_FIRST_STATIC_SLOT_POS                 RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR1_MACRO_AFTER_FIRST_STATIC_SLOT_LEN                 RBA_REG_FR_UL(14)

/* RBA_REG_FR1_PCR2_NUMBER_OF_STATIC_SLOTS (RW) */
#define RBA_REG_FR1_PCR2_NUMBER_OF_STATIC_SLOTS_POS                        RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR2_NUMBER_OF_STATIC_SLOTS_LEN                        RBA_REG_FR_UL(10)

/* RBA_REG_FR1_PCR2_MINISLOT_AFTER_ACTION_POINT (RW) */
#define RBA_REG_FR1_PCR2_MINISLOT_AFTER_ACTION_POINT_POS                   RBA_REG_FR_UL(10)
#define RBA_REG_FR1_PCR2_MINISLOT_AFTER_ACTION_POINT_LEN                   RBA_REG_FR_UL(6)

/* RBA_REG_FR1_PCR3_COLDSTART_ATTEMPTS (RW) */
#define RBA_REG_FR1_PCR3_COLDSTART_ATTEMPTS_POS                            RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR3_COLDSTART_ATTEMPTS_LEN                            RBA_REG_FR_UL(5)

/* RBA_REG_FR1_PCR3_MINISLOT_ACTION_POINT_OFFSET (RW) */
#define RBA_REG_FR1_PCR3_MINISLOT_ACTION_POINT_OFFSET_POS                  RBA_REG_FR_UL(5)
#define RBA_REG_FR1_PCR3_MINISLOT_ACTION_POINT_OFFSET_LEN                  RBA_REG_FR_UL(5)

/* RBA_REG_FR1_PCR3_WAKEUP_SYMBOL_RX_LOW (RW) */
#define RBA_REG_FR1_PCR3_WAKEUP_SYMBOL_RX_LOW_POS                          RBA_REG_FR_UL(10)
#define RBA_REG_FR1_PCR3_WAKEUP_SYMBOL_RX_LOW_LEN                          RBA_REG_FR_UL(6)

/* RBA_REG_FR1_PCR4_WAKEUP_SYMBOL_RX_WINDOW (RW) */
#define RBA_REG_FR1_PCR4_WAKEUP_SYMBOL_RX_WINDOW_POS                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR4_WAKEUP_SYMBOL_RX_WINDOW_LEN                       RBA_REG_FR_UL(9)

/* RBA_REG_FR1_PCR4_CAS_RX_LOW_MAX (RW) */
#define RBA_REG_FR1_PCR4_CAS_RX_LOW_MAX_POS                                RBA_REG_FR_UL(9)
#define RBA_REG_FR1_PCR4_CAS_RX_LOW_MAX_LEN                                RBA_REG_FR_UL(7)

/* RBA_REG_FR1_PCR5_WAKEUP_SYMBOL_RX_IDLE (RW) */
#define RBA_REG_FR1_PCR5_WAKEUP_SYMBOL_RX_IDLE_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR5_WAKEUP_SYMBOL_RX_IDLE_LEN                         RBA_REG_FR_UL(6)

/* RBA_REG_FR1_PCR5_WAKEUP_SYMBOL_TX_LOW (RW) */
#define RBA_REG_FR1_PCR5_WAKEUP_SYMBOL_TX_LOW_POS                          RBA_REG_FR_UL(6)
#define RBA_REG_FR1_PCR5_WAKEUP_SYMBOL_TX_LOW_LEN                          RBA_REG_FR_UL(6)

/* RBA_REG_FR1_PCR5_TSS_TRANSMITTER (RW) */
#define RBA_REG_FR1_PCR5_TSS_TRANSMITTER_POS                               RBA_REG_FR_UL(12)
#define RBA_REG_FR1_PCR5_TSS_TRANSMITTER_LEN                               RBA_REG_FR_UL(4)

/* RBA_REG_FR1_PCR6_MACRO_INITIAL_OFFSET_A (RW) */
#define RBA_REG_FR1_PCR6_MACRO_INITIAL_OFFSET_A_POS                        RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR6_MACRO_INITIAL_OFFSET_A_LEN                        RBA_REG_FR_UL(7)

/* RBA_REG_FR1_PCR6_SYMBOL_WINDOW_AFTER_ACTION_POINT (RW) */
#define RBA_REG_FR1_PCR6_SYMBOL_WINDOW_AFTER_ACTION_POINT_POS              RBA_REG_FR_UL(7)
#define RBA_REG_FR1_PCR6_SYMBOL_WINDOW_AFTER_ACTION_POINT_LEN              RBA_REG_FR_UL(8)

/* RBA_REG_FR1_PCR7_MICRO_PER_MACRO_NOM_HALF (RW) */
#define RBA_REG_FR1_PCR7_MICRO_PER_MACRO_NOM_HALF_POS                      RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR7_MICRO_PER_MACRO_NOM_HALF_LEN                      RBA_REG_FR_UL(7)

/* RBA_REG_FR1_PCR7_DECODING_CORRECTION_B (RW) */
#define RBA_REG_FR1_PCR7_DECODING_CORRECTION_B_POS                         RBA_REG_FR_UL(7)
#define RBA_REG_FR1_PCR7_DECODING_CORRECTION_B_LEN                         RBA_REG_FR_UL(9)

/* RBA_REG_FR1_PCR8_WAKEUP_SYMBOL_TX_IDLE (RW) */
#define RBA_REG_FR1_PCR8_WAKEUP_SYMBOL_TX_IDLE_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR8_WAKEUP_SYMBOL_TX_IDLE_LEN                         RBA_REG_FR_UL(8)

/* RBA_REG_FR1_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE (RW) */
#define RBA_REG_FR1_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE_POS          RBA_REG_FR_UL(8)
#define RBA_REG_FR1_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_PASSIVE_LEN          RBA_REG_FR_UL(4)

/* RBA_REG_FR1_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_FATAL (RW) */
#define RBA_REG_FR1_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_FATAL_POS            RBA_REG_FR_UL(12)
#define RBA_REG_FR1_PCR8_MAX_WITHOUT_CLOCK_CORRECTION_FATAL_LEN            RBA_REG_FR_UL(4)

/* RBA_REG_FR1_PCR9_OFFSET_CORRECTION_OUT (RW) */
#define RBA_REG_FR1_PCR9_OFFSET_CORRECTION_OUT_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR9_OFFSET_CORRECTION_OUT_LEN                         RBA_REG_FR_UL(14)

/* RBA_REG_FR1_PCR9_SYMBOL_WINDOW_EXISTS (RW) */
#define RBA_REG_FR1_PCR9_SYMBOL_WINDOW_EXISTS_POS                          RBA_REG_FR_UL(14)
#define RBA_REG_FR1_PCR9_SYMBOL_WINDOW_EXISTS_LEN                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PCR9_MINISLOT_EXISTS (RW) */
#define RBA_REG_FR1_PCR9_MINISLOT_EXISTS_POS                               RBA_REG_FR_UL(15)
#define RBA_REG_FR1_PCR9_MINISLOT_EXISTS_LEN                               RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PCR10_MACRO_PER_CYCLE (RW) */
#define RBA_REG_FR1_PCR10_MACRO_PER_CYCLE_POS                              RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR10_MACRO_PER_CYCLE_LEN                              RBA_REG_FR_UL(14)

/* RBA_REG_FR1_PCR10_WAKEUP_CHANNEL (RW) */
#define RBA_REG_FR1_PCR10_WAKEUP_CHANNEL_POS                               RBA_REG_FR_UL(14)
#define RBA_REG_FR1_PCR10_WAKEUP_CHANNEL_LEN                               RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PCR10_SINGLE_SLOT_ENABLED (RW) */
#define RBA_REG_FR1_PCR10_SINGLE_SLOT_ENABLED_POS                          RBA_REG_FR_UL(15)
#define RBA_REG_FR1_PCR10_SINGLE_SLOT_ENABLED_LEN                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PCR11_OFFSET_CORRECTION_START (RW) */
#define RBA_REG_FR1_PCR11_OFFSET_CORRECTION_START_POS                      RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR11_OFFSET_CORRECTION_START_LEN                      RBA_REG_FR_UL(14)

/* RBA_REG_FR1_PCR11_KEY_SLOT_USED_FOR_SYNC (RW) */
#define RBA_REG_FR1_PCR11_KEY_SLOT_USED_FOR_SYNC_POS                       RBA_REG_FR_UL(14)
#define RBA_REG_FR1_PCR11_KEY_SLOT_USED_FOR_SYNC_LEN                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PCR11_KEY_SLOT_USED_FOR_STARTUP (RW) */
#define RBA_REG_FR1_PCR11_KEY_SLOT_USED_FOR_STARTUP_POS                    RBA_REG_FR_UL(15)
#define RBA_REG_FR1_PCR11_KEY_SLOT_USED_FOR_STARTUP_LEN                    RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PCR12_KEY_SLOT_HEADER_CRC (RW) */
#define RBA_REG_FR1_PCR12_KEY_SLOT_HEADER_CRC_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR12_KEY_SLOT_HEADER_CRC_LEN                          RBA_REG_FR_UL(11)

/* RBA_REG_FR1_PCR12_ALLOW_PASSIVE_TO_ACTIVE (RW) */
#define RBA_REG_FR1_PCR12_ALLOW_PASSIVE_TO_ACTIVE_POS                      RBA_REG_FR_UL(11)
#define RBA_REG_FR1_PCR12_ALLOW_PASSIVE_TO_ACTIVE_LEN                      RBA_REG_FR_UL(5)

/* RBA_REG_FR1_PCR13_STATIC_SLOT_AFTER_ACTION_POINT (RW) */
#define RBA_REG_FR1_PCR13_STATIC_SLOT_AFTER_ACTION_POINT_POS               RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR13_STATIC_SLOT_AFTER_ACTION_POINT_LEN               RBA_REG_FR_UL(10)

/* RBA_REG_FR1_PCR13_FIRST_MINISLOT_ACTION_POINT_OFFSET (RW) */
#define RBA_REG_FR1_PCR13_FIRST_MINISLOT_ACTION_POINT_OFFSET_POS           RBA_REG_FR_UL(10)
#define RBA_REG_FR1_PCR13_FIRST_MINISLOT_ACTION_POINT_OFFSET_LEN           RBA_REG_FR_UL(6)

/* RBA_REG_FR1_PCR14_LISTEN_TIMEOUT (RW) */
#define RBA_REG_FR1_PCR14_LISTEN_TIMEOUT_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR14_LISTEN_TIMEOUT_LEN                               RBA_REG_FR_UL(5)

/* RBA_REG_FR1_PCR14_RATE_CORRECTION_OUT (RW) */
#define RBA_REG_FR1_PCR14_RATE_CORRECTION_OUT_POS                          RBA_REG_FR_UL(5)
#define RBA_REG_FR1_PCR14_RATE_CORRECTION_OUT_LEN                          RBA_REG_FR_UL(11)

/* RBA_REG_FR1_PCR15_LISTEN_TIMEOUT (RW) */
#define RBA_REG_FR1_PCR15_LISTEN_TIMEOUT_POS                               RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR15_LISTEN_TIMEOUT_LEN                               RBA_REG_FR_UL(16)

/* RBA_REG_FR1_PCR16_NOISE_LISTEN_TIMEOUT (RW) */
#define RBA_REG_FR1_PCR16_NOISE_LISTEN_TIMEOUT_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR16_NOISE_LISTEN_TIMEOUT_LEN                         RBA_REG_FR_UL(9)

/* RBA_REG_FR1_PCR16_MACRO_INITIAL_OFFSET_B (RW) */
#define RBA_REG_FR1_PCR16_MACRO_INITIAL_OFFSET_B_POS                       RBA_REG_FR_UL(9)
#define RBA_REG_FR1_PCR16_MACRO_INITIAL_OFFSET_B_LEN                       RBA_REG_FR_UL(7)

/* RBA_REG_FR1_PCR17_NOISE_LISTEN_TIMEOUT (RW) */
#define RBA_REG_FR1_PCR17_NOISE_LISTEN_TIMEOUT_POS                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR17_NOISE_LISTEN_TIMEOUT_LEN                         RBA_REG_FR_UL(16)

/* RBA_REG_FR1_PCR18_KEY_SLOT_ID (RW) */
#define RBA_REG_FR1_PCR18_KEY_SLOT_ID_POS                                  RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR18_KEY_SLOT_ID_LEN                                  RBA_REG_FR_UL(10)

/* RBA_REG_FR1_PCR18_WAKEUP_PATTERN (RW) */
#define RBA_REG_FR1_PCR18_WAKEUP_PATTERN_POS                               RBA_REG_FR_UL(10)
#define RBA_REG_FR1_PCR18_WAKEUP_PATTERN_LEN                               RBA_REG_FR_UL(6)

/* RBA_REG_FR1_PCR19_PAYLOAD_LENGTH_STATIC (RW) */
#define RBA_REG_FR1_PCR19_PAYLOAD_LENGTH_STATIC_POS                        RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR19_PAYLOAD_LENGTH_STATIC_LEN                        RBA_REG_FR_UL(7)

/* RBA_REG_FR1_PCR19_DECODING_CORRECTION_A (RW) */
#define RBA_REG_FR1_PCR19_DECODING_CORRECTION_A_POS                        RBA_REG_FR_UL(7)
#define RBA_REG_FR1_PCR19_DECODING_CORRECTION_A_LEN                        RBA_REG_FR_UL(9)

/* RBA_REG_FR1_PCR20_MICRO_INITIAL_OFFSET_A (RW) */
#define RBA_REG_FR1_PCR20_MICRO_INITIAL_OFFSET_A_POS                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR20_MICRO_INITIAL_OFFSET_A_LEN                       RBA_REG_FR_UL(8)

/* RBA_REG_FR1_PCR20_MICRO_INITIAL_OFFSET_B (RW) */
#define RBA_REG_FR1_PCR20_MICRO_INITIAL_OFFSET_B_POS                       RBA_REG_FR_UL(8)
#define RBA_REG_FR1_PCR20_MICRO_INITIAL_OFFSET_B_LEN                       RBA_REG_FR_UL(8)

/* RBA_REG_FR1_PCR21_LATEST_TX (RW) */
#define RBA_REG_FR1_PCR21_LATEST_TX_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR21_LATEST_TX_LEN                                    RBA_REG_FR_UL(13)

/* RBA_REG_FR1_PCR21_EXTERN_RATE_CORRECTION (RW) */
#define RBA_REG_FR1_PCR21_EXTERN_RATE_CORRECTION_POS                       RBA_REG_FR_UL(13)
#define RBA_REG_FR1_PCR21_EXTERN_RATE_CORRECTION_LEN                       RBA_REG_FR_UL(3)

/* RBA_REG_FR1_PCR22_MICRO_PER_CYCLE (RW) */
#define RBA_REG_FR1_PCR22_MICRO_PER_CYCLE_POS                              RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR22_MICRO_PER_CYCLE_LEN                              RBA_REG_FR_UL(4)

/* RBA_REG_FR1_PCR22_COMP_ACCEPTED_STARTUP_RANGE_A (RW) */
#define RBA_REG_FR1_PCR22_COMP_ACCEPTED_STARTUP_RANGE_A_POS                RBA_REG_FR_UL(4)
#define RBA_REG_FR1_PCR22_COMP_ACCEPTED_STARTUP_RANGE_A_LEN                RBA_REG_FR_UL(11)

/* RBA_REG_FR1_PCR23_MICRO_PER_CYCLE (RW) */
#define RBA_REG_FR1_PCR23_MICRO_PER_CYCLE_POS                              RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR23_MICRO_PER_CYCLE_LEN                              RBA_REG_FR_UL(16)

/* RBA_REG_FR1_PCR24_MICRO_PER_CYCLE_MIN (RW) */
#define RBA_REG_FR1_PCR24_MICRO_PER_CYCLE_MIN_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR24_MICRO_PER_CYCLE_MIN_LEN                          RBA_REG_FR_UL(4)

/* RBA_REG_FR1_PCR24_MAX_PAYLOAD_LENGTH_DYNAMIC (RW) */
#define RBA_REG_FR1_PCR24_MAX_PAYLOAD_LENGTH_DYNAMIC_POS                   RBA_REG_FR_UL(4)
#define RBA_REG_FR1_PCR24_MAX_PAYLOAD_LENGTH_DYNAMIC_LEN                   RBA_REG_FR_UL(7)

/* RBA_REG_FR1_PCR24_CLUSTER_DRIFT_DAMPING (RW) */
#define RBA_REG_FR1_PCR24_CLUSTER_DRIFT_DAMPING_POS                        RBA_REG_FR_UL(11)
#define RBA_REG_FR1_PCR24_CLUSTER_DRIFT_DAMPING_LEN                        RBA_REG_FR_UL(5)

/* RBA_REG_FR1_PCR25_MICRO_PER_CYCLE_MIN (RW) */
#define RBA_REG_FR1_PCR25_MICRO_PER_CYCLE_MIN_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR25_MICRO_PER_CYCLE_MIN_LEN                          RBA_REG_FR_UL(16)

/* RBA_REG_FR1_PCR26_MICRO_PER_CYCLE_MAX (RW) */
#define RBA_REG_FR1_PCR26_MICRO_PER_CYCLE_MAX_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR26_MICRO_PER_CYCLE_MAX_LEN                          RBA_REG_FR_UL(4)

/* RBA_REG_FR1_PCR26_COMP_ACCEPTED_STARTUP_RANGE_B (RW) */
#define RBA_REG_FR1_PCR26_COMP_ACCEPTED_STARTUP_RANGE_B_POS                RBA_REG_FR_UL(4)
#define RBA_REG_FR1_PCR26_COMP_ACCEPTED_STARTUP_RANGE_B_LEN                RBA_REG_FR_UL(11)

/* RBA_REG_FR1_PCR26_ALLOW_HALT_DUE_TO_CLOCK (RW) */
#define RBA_REG_FR1_PCR26_ALLOW_HALT_DUE_TO_CLOCK_POS                      RBA_REG_FR_UL(15)
#define RBA_REG_FR1_PCR26_ALLOW_HALT_DUE_TO_CLOCK_LEN                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PCR27_MICRO_PER_CYCLE_MAX (RW) */
#define RBA_REG_FR1_PCR27_MICRO_PER_CYCLE_MAX_POS                          RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR27_MICRO_PER_CYCLE_MAX_LEN                          RBA_REG_FR_UL(16)

/* RBA_REG_FR1_PCR28_MACRO_AFTER_OFFSET_CORRECTION (RW) */
#define RBA_REG_FR1_PCR28_MACRO_AFTER_OFFSET_CORRECTION_POS                RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR28_MACRO_AFTER_OFFSET_CORRECTION_LEN                RBA_REG_FR_UL(14)

/* RBA_REG_FR1_PCR28_DYNAMIC_SLOT_IDLE_PHASE (RW) */
#define RBA_REG_FR1_PCR28_DYNAMIC_SLOT_IDLE_PHASE_POS                      RBA_REG_FR_UL(14)
#define RBA_REG_FR1_PCR28_DYNAMIC_SLOT_IDLE_PHASE_LEN                      RBA_REG_FR_UL(2)

/* RBA_REG_FR1_PCR29_MINISLOTS_MAX (RW) */
#define RBA_REG_FR1_PCR29_MINISLOTS_MAX_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR29_MINISLOTS_MAX_LEN                                RBA_REG_FR_UL(13)

/* RBA_REG_FR1_PCR29_EXTERN_OFFSET_CORRECTION (RW) */
#define RBA_REG_FR1_PCR29_EXTERN_OFFSET_CORRECTION_POS                     RBA_REG_FR_UL(13)
#define RBA_REG_FR1_PCR29_EXTERN_OFFSET_CORRECTION_LEN                     RBA_REG_FR_UL(3)

/* RBA_REG_FR1_PCR30_SYNC_NODE_MAX (RW) */
#define RBA_REG_FR1_PCR30_SYNC_NODE_MAX_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PCR30_SYNC_NODE_MAX_LEN                                RBA_REG_FR_UL(4)

/* RBA_REG_FR1_STPWR_STPW (RW) */
#define RBA_REG_FR1_STPWR_STPW_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_STPWR_STPW_LEN                                         RBA_REG_FR_UL(16)

/* RBA_REG_FR1_PEOER_CYC_EE (RW) */
#define RBA_REG_FR1_PEOER_CYC_EE_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PEOER_CYC_EE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PEOER_TIM1_EE (RW) */
#define RBA_REG_FR1_PEOER_TIM1_EE_POS                                      RBA_REG_FR_UL(1)
#define RBA_REG_FR1_PEOER_TIM1_EE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PEOER_TIM2_EE (RW) */
#define RBA_REG_FR1_PEOER_TIM2_EE_POS                                      RBA_REG_FR_UL(2)
#define RBA_REG_FR1_PEOER_TIM2_EE_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_PEOER_STPW_EN (RW) */
#define RBA_REG_FR1_PEOER_STPW_EN_POS                                      RBA_REG_FR_UL(8)
#define RBA_REG_FR1_PEOER_STPW_EN_LEN                                      RBA_REG_FR_UL(1)

/* RBA_REG_FR1_RFSDOR_SDO (RW) */
#define RBA_REG_FR1_RFSDOR_SDO_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFSDOR_SDO_LEN                                         RBA_REG_FR_UL(16)

/* RBA_REG_FR1_RFSYMBADHR_SMBA (RW) */
#define RBA_REG_FR1_RFSYMBADHR_SMBA_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFSYMBADHR_SMBA_LEN                                    RBA_REG_FR_UL(16)

/* RBA_REG_FR1_RFSYMBADLR_SMBA (RW) */
#define RBA_REG_FR1_RFSYMBADLR_SMBA_POS                                    RBA_REG_FR_UL(4)
#define RBA_REG_FR1_RFSYMBADLR_SMBA_LEN                                    RBA_REG_FR_UL(12)

/* RBA_REG_FR1_RFPTR_PTD (RW) */
#define RBA_REG_FR1_RFPTR_PTD_POS                                          RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFPTR_PTD_LEN                                          RBA_REG_FR_UL(14)

/* RBA_REG_FR1_RFFLPCR_FLA_OR_PCA (RW) */
#define RBA_REG_FR1_RFFLPCR_FLA_OR_PCA_POS                                 RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFFLPCR_FLA_OR_PCA_LEN                                 RBA_REG_FR_UL(8)

/* RBA_REG_FR1_RFFLPCR_FLB_OR_PCB (RW) */
#define RBA_REG_FR1_RFFLPCR_FLB_OR_PCB_POS                                 RBA_REG_FR_UL(8)
#define RBA_REG_FR1_RFFLPCR_FLB_OR_PCB_LEN                                 RBA_REG_FR_UL(8)

/* RBA_REG_FR1_EEIFER_DRCE_IE (RW) */
#define RBA_REG_FR1_EEIFER_DRCE_IE_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR1_EEIFER_DRCE_IE_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EEIFER_DRNE_IE (RW) */
#define RBA_REG_FR1_EEIFER_DRNE_IE_POS                                     RBA_REG_FR_UL(1)
#define RBA_REG_FR1_EEIFER_DRNE_IE_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EEIFER_LRCE_IE (RW) */
#define RBA_REG_FR1_EEIFER_LRCE_IE_POS                                     RBA_REG_FR_UL(2)
#define RBA_REG_FR1_EEIFER_LRCE_IE_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EEIFER_LRNE_IE (RW) */
#define RBA_REG_FR1_EEIFER_LRNE_IE_POS                                     RBA_REG_FR_UL(3)
#define RBA_REG_FR1_EEIFER_LRNE_IE_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EEIFER_DRCE_IF (W1C) */
#define RBA_REG_FR1_EEIFER_DRCE_IF_POS                                     RBA_REG_FR_UL(8)
#define RBA_REG_FR1_EEIFER_DRCE_IF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EEIFER_DRNE_IF (W1C) */
#define RBA_REG_FR1_EEIFER_DRNE_IF_POS                                     RBA_REG_FR_UL(9)
#define RBA_REG_FR1_EEIFER_DRNE_IF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EEIFER_LRCE_IF (W1C) */
#define RBA_REG_FR1_EEIFER_LRCE_IF_POS                                     RBA_REG_FR_UL(10)
#define RBA_REG_FR1_EEIFER_LRCE_IF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EEIFER_LRNE_IF (W1C) */
#define RBA_REG_FR1_EEIFER_LRNE_IF_POS                                     RBA_REG_FR_UL(11)
#define RBA_REG_FR1_EEIFER_LRNE_IF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EEIFER_DRCE_OF (W1C) */
#define RBA_REG_FR1_EEIFER_DRCE_OF_POS                                     RBA_REG_FR_UL(12)
#define RBA_REG_FR1_EEIFER_DRCE_OF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EEIFER_DRNE_OF (W1C) */
#define RBA_REG_FR1_EEIFER_DRNE_OF_POS                                     RBA_REG_FR_UL(13)
#define RBA_REG_FR1_EEIFER_DRNE_OF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EEIFER_LRCE_OF (W1C) */
#define RBA_REG_FR1_EEIFER_LRCE_OF_POS                                     RBA_REG_FR_UL(14)
#define RBA_REG_FR1_EEIFER_LRCE_OF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EEIFER_LRNE_OF (W1C) */
#define RBA_REG_FR1_EEIFER_LRNE_OF_POS                                     RBA_REG_FR_UL(15)
#define RBA_REG_FR1_EEIFER_LRNE_OF_LEN                                     RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EERICR_EIE (RW) */
#define RBA_REG_FR1_EERICR_EIE_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_EERICR_EIE_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EERICR_EIM (RW) */
#define RBA_REG_FR1_EERICR_EIM_POS                                         RBA_REG_FR_UL(1)
#define RBA_REG_FR1_EERICR_EIM_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EERICR_ERM (RW) */
#define RBA_REG_FR1_EERICR_ERM_POS                                         RBA_REG_FR_UL(4)
#define RBA_REG_FR1_EERICR_ERM_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EERICR_ERS (RW) */
#define RBA_REG_FR1_EERICR_ERS_POS                                         RBA_REG_FR_UL(8)
#define RBA_REG_FR1_EERICR_ERS_LEN                                         RBA_REG_FR_UL(2)

/* RBA_REG_FR1_EERICR_BSY (RO) */
#define RBA_REG_FR1_EERICR_BSY_POS                                         RBA_REG_FR_UL(15)
#define RBA_REG_FR1_EERICR_BSY_LEN                                         RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EERAR_ADDR (RO) */
#define RBA_REG_FR1_EERAR_ADDR_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_EERAR_ADDR_LEN                                         RBA_REG_FR_UL(12)

/* RBA_REG_FR1_EERAR_BANK (RO) */
#define RBA_REG_FR1_EERAR_BANK_POS                                         RBA_REG_FR_UL(12)
#define RBA_REG_FR1_EERAR_BANK_LEN                                         RBA_REG_FR_UL(3)

/* RBA_REG_FR1_EERAR_MID (RO) */
#define RBA_REG_FR1_EERAR_MID_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR1_EERAR_MID_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EERDR_DATA (RO) */
#define RBA_REG_FR1_EERDR_DATA_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_EERDR_DATA_LEN                                         RBA_REG_FR_UL(16)

/* RBA_REG_FR1_EERCR_CODE (RO) */
#define RBA_REG_FR1_EERCR_CODE_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_EERCR_CODE_LEN                                         RBA_REG_FR_UL(5)

/* RBA_REG_FR1_EEIAR_ADDR (RW) */
#define RBA_REG_FR1_EEIAR_ADDR_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_EEIAR_ADDR_LEN                                         RBA_REG_FR_UL(12)

/* RBA_REG_FR1_EEIAR_BANK (RW) */
#define RBA_REG_FR1_EEIAR_BANK_POS                                         RBA_REG_FR_UL(12)
#define RBA_REG_FR1_EEIAR_BANK_LEN                                         RBA_REG_FR_UL(3)

/* RBA_REG_FR1_EEIAR_MID (RW) */
#define RBA_REG_FR1_EEIAR_MID_POS                                          RBA_REG_FR_UL(15)
#define RBA_REG_FR1_EEIAR_MID_LEN                                          RBA_REG_FR_UL(1)

/* RBA_REG_FR1_EEIDR_DATA (RW) */
#define RBA_REG_FR1_EEIDR_DATA_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_EEIDR_DATA_LEN                                         RBA_REG_FR_UL(16)

/* RBA_REG_FR1_EEICR_CODE (RW) */
#define RBA_REG_FR1_EEICR_CODE_POS                                         RBA_REG_FR_UL(0)
#define RBA_REG_FR1_EEICR_CODE_LEN                                         RBA_REG_FR_UL(5)

/* RBA_REG_FR1_MBCCSRx_MBIF (W1C) */
#define RBA_REG_FR1_MBCCSRx_MBIF_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_MBCCSRx_MBIF_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCSRx_LCKS (RO) */
#define RBA_REG_FR1_MBCCSRx_LCKS_POS                                       RBA_REG_FR_UL(1)
#define RBA_REG_FR1_MBCCSRx_LCKS_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCSRx_EDS (RO) */
#define RBA_REG_FR1_MBCCSRx_EDS_POS                                        RBA_REG_FR_UL(2)
#define RBA_REG_FR1_MBCCSRx_EDS_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCSRx_DVAL (RO) */
#define RBA_REG_FR1_MBCCSRx_DVAL_POS                                       RBA_REG_FR_UL(3)
#define RBA_REG_FR1_MBCCSRx_DVAL_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCSRx_DUP (RO) */
#define RBA_REG_FR1_MBCCSRx_DUP_POS                                        RBA_REG_FR_UL(4)
#define RBA_REG_FR1_MBCCSRx_DUP_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCSRx_MBIE (RW) */
#define RBA_REG_FR1_MBCCSRx_MBIE_POS                                       RBA_REG_FR_UL(8)
#define RBA_REG_FR1_MBCCSRx_MBIE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCSRx_LCKT (WORZ) */
#define RBA_REG_FR1_MBCCSRx_LCKT_POS                                       RBA_REG_FR_UL(9)
#define RBA_REG_FR1_MBCCSRx_LCKT_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCSRx_EDT (WO) */
#define RBA_REG_FR1_MBCCSRx_EDT_POS                                        RBA_REG_FR_UL(10)
#define RBA_REG_FR1_MBCCSRx_EDT_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCSRx_CMT (RW) */
#define RBA_REG_FR1_MBCCSRx_CMT_POS                                        RBA_REG_FR_UL(11)
#define RBA_REG_FR1_MBCCSRx_CMT_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCSRx_MTD (RW) */
#define RBA_REG_FR1_MBCCSRx_MTD_POS                                        RBA_REG_FR_UL(12)
#define RBA_REG_FR1_MBCCSRx_MTD_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCFRx_CCFVAL (RW) */
#define RBA_REG_FR1_MBCCFRx_CCFVAL_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR1_MBCCFRx_CCFVAL_LEN                                     RBA_REG_FR_UL(6)

/* RBA_REG_FR1_MBCCFRx_CCFMSK (RW) */
#define RBA_REG_FR1_MBCCFRx_CCFMSK_POS                                     RBA_REG_FR_UL(6)
#define RBA_REG_FR1_MBCCFRx_CCFMSK_LEN                                     RBA_REG_FR_UL(6)

/* RBA_REG_FR1_MBCCFRx_CCFE (RW) */
#define RBA_REG_FR1_MBCCFRx_CCFE_POS                                       RBA_REG_FR_UL(12)
#define RBA_REG_FR1_MBCCFRx_CCFE_LEN                                       RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCFRx_CHB (RW) */
#define RBA_REG_FR1_MBCCFRx_CHB_POS                                        RBA_REG_FR_UL(13)
#define RBA_REG_FR1_MBCCFRx_CHB_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCFRx_CHA (RW) */
#define RBA_REG_FR1_MBCCFRx_CHA_POS                                        RBA_REG_FR_UL(14)
#define RBA_REG_FR1_MBCCFRx_CHA_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBCCFRx_MTM (RW) */
#define RBA_REG_FR1_MBCCFRx_MTM_POS                                        RBA_REG_FR_UL(15)
#define RBA_REG_FR1_MBCCFRx_MTM_LEN                                        RBA_REG_FR_UL(1)

/* RBA_REG_FR1_MBFIDRx_FID (RW) */
#define RBA_REG_FR1_MBFIDRx_FID_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR1_MBFIDRx_FID_LEN                                        RBA_REG_FR_UL(11)

/* RBA_REG_FR1_MBIDXRx_MBIDX (RW) */
#define RBA_REG_FR1_MBIDXRx_MBIDX_POS                                      RBA_REG_FR_UL(0)
#define RBA_REG_FR1_MBIDXRx_MBIDX_LEN                                      RBA_REG_FR_UL(8)

/* RBA_REG_FR1_MBDORx_MBDO (RW) */
#define RBA_REG_FR1_MBDORx_MBDO_POS                                        RBA_REG_FR_UL(0)
#define RBA_REG_FR1_MBDORx_MBDO_LEN                                        RBA_REG_FR_UL(16)

/* RBA_REG_FR1_LEETRx_LEETD (RW) */
#define RBA_REG_FR1_LEETRx_LEETD_POS                                       RBA_REG_FR_UL(0)
#define RBA_REG_FR1_LEETRx_LEETD_LEN                                       RBA_REG_FR_UL(16)

/* Compatibility */

/* RBA_REG_FR_CASERCR_STATUS_ERR_CNT (RO) */
#define RBA_REG_FR_CASERCR_STATUS_ERR_CNT_POS                              RBA_REG_FR_UL(0)
#define RBA_REG_FR_CASERCR_STATUS_ERR_CNT_LEN                              RBA_REG_FR_UL(16)

/* RBA_REG_FR_CBSERCR_STATUS_ERR_CNT (RO) */
#define RBA_REG_FR_CBSERCR_STATUS_ERR_CNT_POS                              RBA_REG_FR_UL(0)
#define RBA_REG_FR_CBSERCR_STATUS_ERR_CNT_LEN                              RBA_REG_FR_UL(16)

/* RBA_REG_FR_TI2CR0_ABS_T2_CYC_VAL_WITH_T2_CYC_MSK_OR_T2_MTCNT (RW) */
#define RBA_REG_FR_TI2CR0_ABS_T2_CYC_VAL_WITH_T2_CYC_MSK_OR_T2_MTCNT_POS   RBA_REG_FR_UL(0)
#define RBA_REG_FR_TI2CR0_ABS_T2_CYC_VAL_WITH_T2_CYC_MSK_OR_T2_MTCNT_LEN   RBA_REG_FR_UL(16)

/* RBA_REG_FR_TI2CR1_REL_T2_MOFFSET_OR_T2_MTCNT (RW) */
#define RBA_REG_FR_TI2CR1_REL_T2_MOFFSET_OR_T2_MTCNT_POS                   RBA_REG_FR_UL(0)
#define RBA_REG_FR_TI2CR1_REL_T2_MOFFSET_OR_T2_MTCNT_LEN                   RBA_REG_FR_UL(16)

/* RBA_REG_FR_LDTXSLAR_LASTDYNTXSLOTA (RO) */
#define RBA_REG_FR_LDTXSLAR_LASTDYNTXSLOTA_POS                             RBA_REG_FR_UL(0)
#define RBA_REG_FR_LDTXSLAR_LASTDYNTXSLOTA_LEN                             RBA_REG_FR_UL(11)

/* RBA_REG_FR_LDTXSLBR_LASTDYNTXSLOTB (RO) */
#define RBA_REG_FR_LDTXSLBR_LASTDYNTXSLOTB_POS                             RBA_REG_FR_UL(0)
#define RBA_REG_FR_LDTXSLBR_LASTDYNTXSLOTB_LEN                             RBA_REG_FR_UL(11)

/* RBA_REG_FR_RFFLPCR_FLA_PCA (RW) */
#define RBA_REG_FR_RFFLPCR_FLA_PCA_POS                                     RBA_REG_FR_UL(0)
#define RBA_REG_FR_RFFLPCR_FLA_PCA_LEN                                     RBA_REG_FR_UL(8)

/* RBA_REG_FR_RFFLPCR_FLB_PCB (RW) */
#define RBA_REG_FR_RFFLPCR_FLB_PCB_POS                                     RBA_REG_FR_UL(8)
#define RBA_REG_FR_RFFLPCR_FLB_PCB_LEN                                     RBA_REG_FR_UL(8)

/* RBA_REG_FR0_CASERCR_STATUS_ERR_CNT (RO) */
#define RBA_REG_FR0_CASERCR_STATUS_ERR_CNT_POS                             RBA_REG_FR_UL(0)
#define RBA_REG_FR0_CASERCR_STATUS_ERR_CNT_LEN                             RBA_REG_FR_UL(16)

/* RBA_REG_FR0_CBSERCR_STATUS_ERR_CNT (RO) */
#define RBA_REG_FR0_CBSERCR_STATUS_ERR_CNT_POS                             RBA_REG_FR_UL(0)
#define RBA_REG_FR0_CBSERCR_STATUS_ERR_CNT_LEN                             RBA_REG_FR_UL(16)

/* RBA_REG_FR0_PSR2_CLKCORRFAILCNT (RO) */
#define RBA_REG_FR0_PSR2_CLKCORRFAILCNT_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR0_PSR2_CLKCORRFAILCNT_LEN                                RBA_REG_FR_UL(4)

/* RBA_REG_FR0_TI2CR0_ABS_T2_CYC_VAL_WITH_T2_CYC_MSK_OR_T2_MTCNT (RW) */
#define RBA_REG_FR0_TI2CR0_ABS_T2_CYC_VAL_WITH_T2_CYC_MSK_OR_T2_MTCNT_POS  RBA_REG_FR_UL(0)
#define RBA_REG_FR0_TI2CR0_ABS_T2_CYC_VAL_WITH_T2_CYC_MSK_OR_T2_MTCNT_LEN  RBA_REG_FR_UL(16)

/* RBA_REG_FR0_TI2CR1_REL_T2_MOFFSET_OR_T2_MTCNT (RW) */
#define RBA_REG_FR0_TI2CR1_REL_T2_MOFFSET_OR_T2_MTCNT_POS                  RBA_REG_FR_UL(0)
#define RBA_REG_FR0_TI2CR1_REL_T2_MOFFSET_OR_T2_MTCNT_LEN                  RBA_REG_FR_UL(16)

/* RBA_REG_FR0_LDTXSLAR_LASTDYNTXSLOTA (RO) */
#define RBA_REG_FR0_LDTXSLAR_LASTDYNTXSLOTA_POS                            RBA_REG_FR_UL(0)
#define RBA_REG_FR0_LDTXSLAR_LASTDYNTXSLOTA_LEN                            RBA_REG_FR_UL(11)

/* RBA_REG_FR0_LDTXSLBR_LASTDYNTXSLOTB (RO) */
#define RBA_REG_FR0_LDTXSLBR_LASTDYNTXSLOTB_POS                            RBA_REG_FR_UL(0)
#define RBA_REG_FR0_LDTXSLBR_LASTDYNTXSLOTB_LEN                            RBA_REG_FR_UL(11)

/* RBA_REG_FR0_RFFLPCR_FLA_PCA (RW) */
#define RBA_REG_FR0_RFFLPCR_FLA_PCA_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR0_RFFLPCR_FLA_PCA_LEN                                    RBA_REG_FR_UL(8)

/* RBA_REG_FR0_RFFLPCR_FLB_PCB (RW) */
#define RBA_REG_FR0_RFFLPCR_FLB_PCB_POS                                    RBA_REG_FR_UL(8)
#define RBA_REG_FR0_RFFLPCR_FLB_PCB_LEN                                    RBA_REG_FR_UL(8)

/* RBA_REG_FR1_CASERCR_STATUS_ERR_CNT (RO) */
#define RBA_REG_FR1_CASERCR_STATUS_ERR_CNT_POS                             RBA_REG_FR_UL(0)
#define RBA_REG_FR1_CASERCR_STATUS_ERR_CNT_LEN                             RBA_REG_FR_UL(16)

/* RBA_REG_FR1_CBSERCR_STATUS_ERR_CNT (RO) */
#define RBA_REG_FR1_CBSERCR_STATUS_ERR_CNT_POS                             RBA_REG_FR_UL(0)
#define RBA_REG_FR1_CBSERCR_STATUS_ERR_CNT_LEN                             RBA_REG_FR_UL(16)

/* RBA_REG_FR1_PSR2_CLKCORRFAILCNT (RO) */
#define RBA_REG_FR1_PSR2_CLKCORRFAILCNT_POS                                RBA_REG_FR_UL(0)
#define RBA_REG_FR1_PSR2_CLKCORRFAILCNT_LEN                                RBA_REG_FR_UL(4)

/* RBA_REG_FR1_TI2CR0_ABS_T2_CYC_VAL_WITH_T2_CYC_MSK_OR_T2_MTCNT (RW) */
#define RBA_REG_FR1_TI2CR0_ABS_T2_CYC_VAL_WITH_T2_CYC_MSK_OR_T2_MTCNT_POS  RBA_REG_FR_UL(0)
#define RBA_REG_FR1_TI2CR0_ABS_T2_CYC_VAL_WITH_T2_CYC_MSK_OR_T2_MTCNT_LEN  RBA_REG_FR_UL(16)

/* RBA_REG_FR1_TI2CR1_REL_T2_MOFFSET_OR_T2_MTCNT (RW) */
#define RBA_REG_FR1_TI2CR1_REL_T2_MOFFSET_OR_T2_MTCNT_POS                  RBA_REG_FR_UL(0)
#define RBA_REG_FR1_TI2CR1_REL_T2_MOFFSET_OR_T2_MTCNT_LEN                  RBA_REG_FR_UL(16)

/* RBA_REG_FR1_LDTXSLAR_LASTDYNTXSLOTA (RO) */
#define RBA_REG_FR1_LDTXSLAR_LASTDYNTXSLOTA_POS                            RBA_REG_FR_UL(0)
#define RBA_REG_FR1_LDTXSLAR_LASTDYNTXSLOTA_LEN                            RBA_REG_FR_UL(11)

/* RBA_REG_FR1_LDTXSLBR_LASTDYNTXSLOTB (RO) */
#define RBA_REG_FR1_LDTXSLBR_LASTDYNTXSLOTB_POS                            RBA_REG_FR_UL(0)
#define RBA_REG_FR1_LDTXSLBR_LASTDYNTXSLOTB_LEN                            RBA_REG_FR_UL(11)

/* RBA_REG_FR1_RFFLPCR_FLA_PCA (RW) */
#define RBA_REG_FR1_RFFLPCR_FLA_PCA_POS                                    RBA_REG_FR_UL(0)
#define RBA_REG_FR1_RFFLPCR_FLA_PCA_LEN                                    RBA_REG_FR_UL(8)

/* RBA_REG_FR1_RFFLPCR_FLB_PCB (RW) */
#define RBA_REG_FR1_RFFLPCR_FLB_PCB_POS                                    RBA_REG_FR_UL(8)
#define RBA_REG_FR1_RFFLPCR_FLB_PCB_LEN                                    RBA_REG_FR_UL(8)

/* End of compatibility */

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
