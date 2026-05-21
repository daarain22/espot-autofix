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

 #ifndef RBA_FLASH_IFX_DEV4B_H
 #define RBA_FLASH_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_FLASH_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module FLASH on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 COMM[3];                                         //[0xF8001000...0xF8001008] : FSI Communication Register 0
    volatile uint32 RESERVED1[1023];                                 //[0xF800100C...0xF8002007] : reserved space
    volatile uint32 ID;                                              //[0xF8002008] : Flash Module Identification Register
    volatile uint32 RESERVED2[1];                                    //[0xF800200C...0xF800200F] : reserved space
    volatile uint32 FSR;                                             //[0xF8002010] : Flash Status Register
    volatile uint32 FCON;                                            //[0xF8002014] : Flash Configuration Register
    volatile uint32 RESERVED3[1];                                    //[0xF8002018...0xF800201B] : reserved space
    volatile uint32 FPRO;                                            //[0xF800201C] : Flash Protection Control and Status Register
    volatile uint32 PROCONP0;                                        // [0xF8002020] : PFlash Protection Configuration PF0
    volatile uint32 PROCONP1;                                        // [0xF8002024] : PFlash Protection Configuration PF1
    volatile uint32 PROCONP2;                                        // [0xF8002028] : PFlash Protection Configuration PF2
    volatile uint32 PROCONP3;                                        // [0xF800202C] : PFlash Protection Configuration PF3
    volatile uint32 PROCOND;                                         //[0xF8002030] : DFlash Protection Configuration
    volatile uint32 PROCONHSMCOTP;                                   //[0xF8002034] : HSM Code Flash OTP Protection Configuration
    volatile uint32 PROCONOTP0;                                      // [0xF8002038] : OTP Protection Configuration PF0
    volatile uint32 PROCONOTP1;                                      // [0xF800203C] : OTP Protection Configuration PF1
    volatile uint32 PROCONOTP2;                                      // [0xF8002040] : OTP Protection Configuration PF2
    volatile uint32 PROCONOTP3;                                      // [0xF8002044] : OTP Protection Configuration PF3
    volatile uint32 PROCONWOP0;                                      // [0xF8002048] : Write-Once Protection Configuration PF0
    volatile uint32 PROCONWOP1;                                      // [0xF800204C] : Write-Once Protection Configuration PF1
    volatile uint32 PROCONWOP2;                                      // [0xF8002050] : Write-Once Protection Configuration PF2
    volatile uint32 PROCONWOP3;                                      // [0xF8002054] : Write-Once Protection Configuration PF3
    volatile uint32 PROCONDBG;                                       //[0xF8002058] : Debug Interface Protection Configuration
    volatile uint32 PROCONHSM;                                       //[0xF800205C] : HSM Interface Configuration
    volatile uint32 RDBCFG00;                                        // [0xF8002060] : Read Buffer Port 0 Cfg 0
    volatile uint32 RDBCFG01;                                        // [0xF8002064] : Read Buffer Port 0 Cfg 1
    volatile uint32 RDBCFG02;                                        // [0xF8002068] : Read Buffer Port 0 Cfg 2
    volatile uint32 RDBCFG10;                                        //[0xF800206C] : Read Buffer Port 1 Cfg 0
    volatile uint32 RDBCFG11;                                        //[0xF8002070] : Read Buffer Port 1 Cfg 1
    volatile uint32 RDBCFG12;                                        //[0xF8002074] : Read Buffer Port 1 Cfg 2
    volatile uint32 RDBCFG20;                                        //[0xF8002078] : Read Buffer Port 2 Cfg 0
    volatile uint32 RDBCFG21;                                        //[0xF800207C] : Read Buffer Port 2 Cfg 1
    volatile uint32 RDBCFG22;                                        //[0xF8002080] : Read Buffer Port 2 Cfg 2
    volatile uint32 RDBCFG30;                                        //[0xF8002084] : Read Buffer Port 3 Cfg 0
    volatile uint32 RDBCFG31;                                        //[0xF8002088] : Read Buffer Port 3 Cfg 1
    volatile uint32 RDBCFG32;                                        //[0xF800208C] : Read Buffer Port 3 Cfg 2
    volatile uint32 ECCW;                                            //[0xF8002090] : ECC Write Register
    volatile uint32 ECCRP0;                                          // [0xF8002094] : ECC Read Register PF0
    volatile uint32 ECCRP1;                                          // [0xF8002098] : ECC Read Register PF1
    volatile uint32 ECCRP2;                                          // [0xF800209C] : ECC Read Register PF0
    volatile uint32 ECCRP3;                                          // [0xF80020A0] : ECC Read Register PF1
    volatile uint32 ECCRD;                                           //[0xF80020A4] : ECC Read Register DF
    volatile uint32 MARP;                                            //[0xF80020A8] : Margin Control Register PFlash
    volatile uint32 MARD;                                            //[0xF80020AC] : Margin Control Register DFlash
    volatile uint32 RESERVED4[1];                                    //[0xF80020B0...0xF80020B3] : reserved space
    volatile uint32 CBABCFG0;                                        //[0xF80020B4] : CBAB Configuration Port 0
    volatile uint32 CBABSTAT0;                                       //[0xF80020B8] : CBAB Status Port 0
    volatile uint32 CBABTOP0;                                        //[0xF80020BC] : CBAB FIFO TOP Entry Port 0
    volatile uint32 CBABCFG1;                                        //[0xF80020C0] : CBAB Configuration Port 1
    volatile uint32 CBABSTAT1;                                       //[0xF80020C4] : CBAB Status Port 1
    volatile uint32 CBABTOP1;                                        //[0xF80020C8] : CBAB FIFO TOP Entry Port 1
    volatile uint32 CBABCFG2;                                        //[0xF80020CC] : CBAB Configuration Port 2
    volatile uint32 CBABSTAT2;                                       //[0xF80020D0] : CBAB Status Port 2
    volatile uint32 CBABTOP2;                                        //[0xF80020D4] : CBAB FIFO TOP Entry Port 2
    volatile uint32 CBABCFG3;                                        //[0xF80020D8] : CBAB Configuration Port 3
    volatile uint32 CBABSTAT3;                                       //[0xF80020DC] : CBAB Status Port 3
    volatile uint32 CBABTOP3;                                        //[0xF80020E0] : CBAB FIFO TOP Entry Port 3
    volatile uint32 UBABCFG0;                                        //[0xF80020E4] : UBAB Configuration Port 0
    volatile uint32 UBABSTAT0;                                       //[0xF80020E8] : UBAB Status Port 0
    volatile uint32 UBABTOP0;                                        //[0xF80020EC] : UBAB FIFO TOP Entry Port 0
    volatile uint32 UBABCFG1;                                        //[0xF80020F0] : UBAB Configuration Port 1
    volatile uint32 UBABSTAT1;                                       //[0xF80020F4] : UBAB Status Port 1
    volatile uint32 UBABTOP1;                                        //[0xF80020F8] : UBAB FIFO TOP Entry Port 1
    volatile uint32 UBABCFG2;                                        //[0xF80020FC] : UBAB Configuration Port 2
    volatile uint32 UBABSTAT2;                                       //[0xF8002100] : UBAB Status Port 2
    volatile uint32 UBABTOP2;                                        //[0xF8002104] : UBAB FIFO TOP Entry Port 2
    volatile uint32 UBABCFG3;                                        //[0xF8002108] : UBAB Configuration Port 3
    volatile uint32 UBABSTAT3;                                       //[0xF800210C] : UBAB Status Port 3
    volatile uint32 UBABTOP3;                                        //[0xF8002110] : UBAB FIFO TOP Entry Port 3
    volatile uint32 RESERVED5[11];                                   //[0xF8002114...0xF800213F] : reserved space
    volatile uint32 RRCT;                                            //[0xF8002140] : Requested Read Control Register
    volatile uint32 RRD0;                                            // [0xF8002144] : Requested Read Data Register 0
    volatile uint32 RRD1;                                            // [0xF8002148] : Requested Read Data Register 1
    volatile uint32 RRAD;                                            //[0xF800214C] : Requested Read Address Register
    volatile uint32 RESERVED6[44];                                   //[0xF8002150...0xF80021FF] : reserved space
    volatile uint32 HSMFSR;                                          //[0xF8002200] : Flash Status Register
    volatile uint32 HSMFCON;                                         //[0xF8002204] : HSM Flash Configuration Register
    volatile uint32 HSMMARD;                                         //[0xF8002208] : Margin Control Register HSM DFlash
    volatile uint32 HSMRRCT;                                         //[0xF800220C] : Requested Read Control Register HSM
    volatile uint32 HSMRRD0;                                         // [0xF8002210] : HSM Requested Read Data Register 0
    volatile uint32 HSMRRD1;                                         // [0xF8002214] : HSM Requested Read Data Register 1
    volatile uint32 HSMRRAD;                                         //[0xF8002218] : HSM Requested Read Address Register
    volatile uint32 RESERVED7[119];                                  //[0xF800221C...0xF80023F7] : reserved space
    volatile uint32 ACCEN1;                                          //[0xF80023F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF80023FC] : Access Enable Register 0
} rba_Reg_FLASH_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_FLASH_tst FLASH0         RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_FLASH_COMMx_STATUS (RH) */
#define RBA_REG_FLASH_COMMx_STATUS_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_COMMx_STATUS_LEN                                     RBA_REG_FLASH_UL(8)

/* RBA_REG_FLASH_COMMx_DATA (RWH) */
#define RBA_REG_FLASH_COMMx_DATA_POS                                       RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_COMMx_DATA_LEN                                       RBA_REG_FLASH_UL(8)

/* RBA_REG_FLASH_ID_MOD_REV (R) */
#define RBA_REG_FLASH_ID_MODREV_POS                                        RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_ID_MODREV_LEN                                        RBA_REG_FLASH_UL(8)

/* RBA_REG_FLASH_ID_MOD_TYPE (R) */
#define RBA_REG_FLASH_ID_MODTYPE_POS                                       RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_ID_MODTYPE_LEN                                       RBA_REG_FLASH_UL(8)

/* RBA_REG_FLASH_ID_MOD_NUMBER (R) */
#define RBA_REG_FLASH_ID_MODNUMBER_POS                                     RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_ID_MODNUMBER_LEN                                     RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH_FSR_FABUSY (RH) */
#define RBA_REG_FLASH_FSR_FABUSY_POS                                       RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_FSR_FABUSY_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_D0BUSY (RH) */
#define RBA_REG_FLASH_FSR_D0BUSY_POS                                       RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_FSR_D0BUSY_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_D1BUSY (RH) */
#define RBA_REG_FLASH_FSR_D1BUSY_POS                                       RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_FSR_D1BUSY_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_P0BUSY (RH) */
#define RBA_REG_FLASH_FSR_P0BUSY_POS                                       RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_FSR_P0BUSY_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_P1BUSY (RH) */
#define RBA_REG_FLASH_FSR_P1BUSY_POS                                       RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_FSR_P1BUSY_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_P2BUSY (RH) */
#define RBA_REG_FLASH_FSR_P2BUSY_POS                                       RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_FSR_P2BUSY_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_P3BUSY (RH) */
#define RBA_REG_FLASH_FSR_P3BUSY_POS                                       RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_FSR_P3BUSY_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_PROG (RWH) */
#define RBA_REG_FLASH_FSR_PROG_POS                                         RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_FSR_PROG_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_ERASE (RWH) */
#define RBA_REG_FLASH_FSR_ERASE_POS                                        RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_FSR_ERASE_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_PFPAGE (RH) */
#define RBA_REG_FLASH_FSR_PFPAGE_POS                                       RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_FSR_PFPAGE_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_DFPAGE (RH) */
#define RBA_REG_FLASH_FSR_DFPAGE_POS                                       RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_FSR_DFPAGE_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_OPER (RWH) */
#define RBA_REG_FLASH_FSR_OPER_POS                                         RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_FSR_OPER_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_SQER (RWH) */
#define RBA_REG_FLASH_FSR_SQER_POS                                         RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_FSR_SQER_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_PROER (RWH) */
#define RBA_REG_FLASH_FSR_PROER_POS                                        RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_FSR_PROER_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_PFSBER (RWH) */
#define RBA_REG_FLASH_FSR_PFSBER_POS                                       RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_FSR_PFSBER_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_PFDBER (RWH) */
#define RBA_REG_FLASH_FSR_PFDBER_POS                                       RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_FSR_PFDBER_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_PFMBER (RWH) */
#define RBA_REG_FLASH_FSR_PFMBER_POS                                       RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_FSR_PFMBER_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_RES17 (RWH) */
#define RBA_REG_FLASH_FSR_RES17_POS                                        RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_FSR_RES17_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_DFSBER (RWH) */
#define RBA_REG_FLASH_FSR_DFSBER_POS                                       RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_FSR_DFSBER_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_DFDBER (RWH) */
#define RBA_REG_FLASH_FSR_DFDBER_POS                                       RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_FSR_DFDBER_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_DFTBER (RWH) */
#define RBA_REG_FLASH_FSR_DFTBER_POS                                       RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_FSR_DFTBER_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_DFMBER (RWH) */
#define RBA_REG_FLASH_FSR_DFMBER_POS                                       RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_FSR_DFMBER_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_SRIADDERR (RWH) */
#define RBA_REG_FLASH_FSR_SRIADDERR_POS                                    RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_FSR_SRIADDERR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_RES (RWH) */
#define RBA_REG_FLASH_FSR_RES_POS                                          RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_FSR_RES_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_PVER (RWH) */
#define RBA_REG_FLASH_FSR_PVER_POS                                         RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_FSR_PVER_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_EVER (RWH) */
#define RBA_REG_FLASH_FSR_EVER_POS                                         RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_FSR_EVER_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_SPND (RWH) */
#define RBA_REG_FLASH_FSR_SPND_POS                                         RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_FSR_SPND_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_SLM (RH) */
#define RBA_REG_FLASH_FSR_SLM_POS                                          RBA_REG_FLASH_UL(28)
#define RBA_REG_FLASH_FSR_SLM_LEN                                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FSR_ORIER (RH) */
#define RBA_REG_FLASH_FSR_ORIER_POS                                        RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_FSR_ORIER_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FCON_WSPFLASH (RW) */
#define RBA_REG_FLASH_FCON_WSPFLASH_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_FCON_WSPFLASH_LEN                                    RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH_FCON_WSECPF (RW) */
#define RBA_REG_FLASH_FCON_WSECPF_POS                                      RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_FCON_WSECPF_LEN                                      RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_FCON_WSDFLASH (RW) */
#define RBA_REG_FLASH_FCON_WSDFLASH_POS                                    RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_FCON_WSDFLASH_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_FCON_WSECDF (RW) */
#define RBA_REG_FLASH_FCON_WSECDF_POS                                      RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_FCON_WSECDF_LEN                                      RBA_REG_FLASH_UL(3)

/* RBA_REG_FLASH_FCON_IDLE (RW) */
#define RBA_REG_FLASH_FCON_IDLE_POS                                        RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_FCON_IDLE_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FCON_ESLDIS (RW) */
#define RBA_REG_FLASH_FCON_ESLDIS_POS                                      RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_FCON_ESLDIS_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FCON_SLEEP (RW) */
#define RBA_REG_FLASH_FCON_SLEEP_POS                                       RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_FCON_SLEEP_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FCON_NSAFECC (RW) */
#define RBA_REG_FLASH_FCON_NSAFECC_POS                                     RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_FCON_NSAFECC_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FCON_STALL (RW) */
#define RBA_REG_FLASH_FCON_STALL_POS                                       RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_FCON_STALL_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FCON_RES21 (RH) */
#define RBA_REG_FLASH_FCON_RES21_POS                                       RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_FCON_RES21_LEN                                       RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_FCON_RES23 (RH) */
#define RBA_REG_FLASH_FCON_RES23_POS                                       RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_FCON_RES23_LEN                                       RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_FCON_VOPERM (RW) */
#define RBA_REG_FLASH_FCON_VOPERM_POS                                      RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_FCON_VOPERM_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FCON_SQERM (RW) */
#define RBA_REG_FLASH_FCON_SQERM_POS                                       RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_FCON_SQERM_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FCON_PROERM (RW) */
#define RBA_REG_FLASH_FCON_PROERM_POS                                      RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_FCON_PROERM_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FCON_PR5V (RW) */
#define RBA_REG_FLASH_FCON_PR5V_POS                                        RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_FCON_PR5V_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FCON_EOBM (RW) */
#define RBA_REG_FLASH_FCON_EOBM_POS                                        RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_FCON_EOBM_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_PROINP (RH) */
#define RBA_REG_FLASH_FPRO_PROINP_POS                                      RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_FPRO_PROINP_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_PRODISP (RH) */
#define RBA_REG_FLASH_FPRO_PRODISP_POS                                     RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_FPRO_PRODISP_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_PROIND (RH) */
#define RBA_REG_FLASH_FPRO_PROIND_POS                                      RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_FPRO_PROIND_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_PRODISD (RH) */
#define RBA_REG_FLASH_FPRO_PRODISD_POS                                     RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_FPRO_PRODISD_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_PROINHSMCOTP (RH) */
#define RBA_REG_FLASH_FPRO_PROINHSMCOTP_POS                                RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_FPRO_PROINHSMCOTP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_RES5 (RH) */
#define RBA_REG_FLASH_FPRO_RES5_POS                                        RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_FPRO_RES5_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_PROINOTP (RH) */
#define RBA_REG_FLASH_FPRO_PROINOTP_POS                                    RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_FPRO_PROINOTP_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_RES7 (RH) */
#define RBA_REG_FLASH_FPRO_RES7_POS                                        RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_FPRO_RES7_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_PROINDBG (RH) */
#define RBA_REG_FLASH_FPRO_PROINDBG_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_FPRO_PROINDBG_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_PRODISDBG (RH) */
#define RBA_REG_FLASH_FPRO_PRODISDBG_POS                                   RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_FPRO_PRODISDBG_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_PROINHSM (RH) */
#define RBA_REG_FLASH_FPRO_PROINHSM_POS                                    RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_FPRO_PROINHSM_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_DCFP (RWH) */
#define RBA_REG_FLASH_FPRO_DCFP_POS                                        RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_FPRO_DCFP_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_DDFP (RWH) */
#define RBA_REG_FLASH_FPRO_DDFP_POS                                        RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_FPRO_DDFP_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_DDFPX (RWH) */
#define RBA_REG_FLASH_FPRO_DDFPX_POS                                       RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_FPRO_DDFPX_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_DDFD (RWH) */
#define RBA_REG_FLASH_FPRO_DDFD_POS                                        RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_FPRO_DDFD_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_FPRO_ENPE (RW) */
#define RBA_REG_FLASH_FPRO_ENPE_POS                                        RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_FPRO_ENPE_LEN                                        RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONP0_S0L (RH) */
#define RBA_REG_FLASH_PROCONP0_S0L_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONP0_S0L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S1L (RH) */
#define RBA_REG_FLASH_PROCONP0_S1L_POS                                     RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONP0_S1L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S2L (RH) */
#define RBA_REG_FLASH_PROCONP0_S2L_POS                                     RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONP0_S2L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S3L (RH) */
#define RBA_REG_FLASH_PROCONP0_S3L_POS                                     RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONP0_S3L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S4L (RH) */
#define RBA_REG_FLASH_PROCONP0_S4L_POS                                     RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONP0_S4L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S5L (RH) */
#define RBA_REG_FLASH_PROCONP0_S5L_POS                                     RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONP0_S5L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S6L (RH) */
#define RBA_REG_FLASH_PROCONP0_S6L_POS                                     RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONP0_S6L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S7L (RH) */
#define RBA_REG_FLASH_PROCONP0_S7L_POS                                     RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONP0_S7L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S8L (RH) */
#define RBA_REG_FLASH_PROCONP0_S8L_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCONP0_S8L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S9L (RH) */
#define RBA_REG_FLASH_PROCONP0_S9L_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONP0_S9L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S10L (RH) */
#define RBA_REG_FLASH_PROCONP0_S10L_POS                                    RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_PROCONP0_S10L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S11L (RH) */
#define RBA_REG_FLASH_PROCONP0_S11L_POS                                    RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONP0_S11L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S12L (RH) */
#define RBA_REG_FLASH_PROCONP0_S12L_POS                                    RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCONP0_S12L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S13L (RH) */
#define RBA_REG_FLASH_PROCONP0_S13L_POS                                    RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONP0_S13L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S14L (RH) */
#define RBA_REG_FLASH_PROCONP0_S14L_POS                                    RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONP0_S14L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S15L (RH) */
#define RBA_REG_FLASH_PROCONP0_S15L_POS                                    RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCONP0_S15L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S16L (RH) */
#define RBA_REG_FLASH_PROCONP0_S16L_POS                                    RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONP0_S16L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S17L (RH) */
#define RBA_REG_FLASH_PROCONP0_S17L_POS                                    RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONP0_S17L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S18L (RH) */
#define RBA_REG_FLASH_PROCONP0_S18L_POS                                    RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_PROCONP0_S18L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S19L (RH) */
#define RBA_REG_FLASH_PROCONP0_S19L_POS                                    RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_PROCONP0_S19L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S20L (RH) */
#define RBA_REG_FLASH_PROCONP0_S20L_POS                                    RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_PROCONP0_S20L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S21L (RH) */
#define RBA_REG_FLASH_PROCONP0_S21L_POS                                    RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_PROCONP0_S21L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S22L (RH) */
#define RBA_REG_FLASH_PROCONP0_S22L_POS                                    RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_PROCONP0_S22L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S23L (RH) */
#define RBA_REG_FLASH_PROCONP0_S23L_POS                                    RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_PROCONP0_S23L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S24L (RH) */
#define RBA_REG_FLASH_PROCONP0_S24L_POS                                    RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_PROCONP0_S24L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S25L (RH) */
#define RBA_REG_FLASH_PROCONP0_S25L_POS                                    RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_PROCONP0_S25L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_S26L (RH) */
#define RBA_REG_FLASH_PROCONP0_S26L_POS                                    RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_PROCONP0_S26L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP0_RES (RH) */
#define RBA_REG_FLASH_PROCONP0_RES_POS                                     RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_PROCONP0_RES_LEN                                     RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH_PROCONP0_RPRO (RH) */
#define RBA_REG_FLASH_PROCONP0_RPRO_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCONP0_RPRO_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S0L (RH) */
#define RBA_REG_FLASH_PROCONP1_S0L_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONP1_S0L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S1L (RH) */
#define RBA_REG_FLASH_PROCONP1_S1L_POS                                     RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONP1_S1L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S2L (RH) */
#define RBA_REG_FLASH_PROCONP1_S2L_POS                                     RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONP1_S2L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S3L (RH) */
#define RBA_REG_FLASH_PROCONP1_S3L_POS                                     RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONP1_S3L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S4L (RH) */
#define RBA_REG_FLASH_PROCONP1_S4L_POS                                     RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONP1_S4L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S5L (RH) */
#define RBA_REG_FLASH_PROCONP1_S5L_POS                                     RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONP1_S5L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S6L (RH) */
#define RBA_REG_FLASH_PROCONP1_S6L_POS                                     RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONP1_S6L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S7L (RH) */
#define RBA_REG_FLASH_PROCONP1_S7L_POS                                     RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONP1_S7L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S8L (RH) */
#define RBA_REG_FLASH_PROCONP1_S8L_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCONP1_S8L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S9L (RH) */
#define RBA_REG_FLASH_PROCONP1_S9L_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONP1_S9L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S10L (RH) */
#define RBA_REG_FLASH_PROCONP1_S10L_POS                                    RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_PROCONP1_S10L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S11L (RH) */
#define RBA_REG_FLASH_PROCONP1_S11L_POS                                    RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONP1_S11L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S12L (RH) */
#define RBA_REG_FLASH_PROCONP1_S12L_POS                                    RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCONP1_S12L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S13L (RH) */
#define RBA_REG_FLASH_PROCONP1_S13L_POS                                    RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONP1_S13L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S14L (RH) */
#define RBA_REG_FLASH_PROCONP1_S14L_POS                                    RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONP1_S14L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S15L (RH) */
#define RBA_REG_FLASH_PROCONP1_S15L_POS                                    RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCONP1_S15L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S16L (RH) */
#define RBA_REG_FLASH_PROCONP1_S16L_POS                                    RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONP1_S16L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S17L (RH) */
#define RBA_REG_FLASH_PROCONP1_S17L_POS                                    RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONP1_S17L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S18L (RH) */
#define RBA_REG_FLASH_PROCONP1_S18L_POS                                    RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_PROCONP1_S18L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S19L (RH) */
#define RBA_REG_FLASH_PROCONP1_S19L_POS                                    RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_PROCONP1_S19L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S20L (RH) */
#define RBA_REG_FLASH_PROCONP1_S20L_POS                                    RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_PROCONP1_S20L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S21L (RH) */
#define RBA_REG_FLASH_PROCONP1_S21L_POS                                    RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_PROCONP1_S21L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S22L (RH) */
#define RBA_REG_FLASH_PROCONP1_S22L_POS                                    RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_PROCONP1_S22L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S23L (RH) */
#define RBA_REG_FLASH_PROCONP1_S23L_POS                                    RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_PROCONP1_S23L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S24L (RH) */
#define RBA_REG_FLASH_PROCONP1_S24L_POS                                    RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_PROCONP1_S24L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S25L (RH) */
#define RBA_REG_FLASH_PROCONP1_S25L_POS                                    RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_PROCONP1_S25L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_S26L (RH) */
#define RBA_REG_FLASH_PROCONP1_S26L_POS                                    RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_PROCONP1_S26L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP1_RES (RH) */
#define RBA_REG_FLASH_PROCONP1_RES_POS                                     RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_PROCONP1_RES_LEN                                     RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH_PROCONP1_RPRO (RH) */
#define RBA_REG_FLASH_PROCONP1_RPRO_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCONP1_RPRO_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S0L (RH) */
#define RBA_REG_FLASH_PROCONP2_S0L_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONP2_S0L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S1L (RH) */
#define RBA_REG_FLASH_PROCONP2_S1L_POS                                     RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONP2_S1L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S2L (RH) */
#define RBA_REG_FLASH_PROCONP2_S2L_POS                                     RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONP2_S2L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S3L (RH) */
#define RBA_REG_FLASH_PROCONP2_S3L_POS                                     RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONP2_S3L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S4L (RH) */
#define RBA_REG_FLASH_PROCONP2_S4L_POS                                     RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONP2_S4L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S5L (RH) */
#define RBA_REG_FLASH_PROCONP2_S5L_POS                                     RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONP2_S5L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S6L (RH) */
#define RBA_REG_FLASH_PROCONP2_S6L_POS                                     RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONP2_S6L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S7L (RH) */
#define RBA_REG_FLASH_PROCONP2_S7L_POS                                     RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONP2_S7L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S8L (RH) */
#define RBA_REG_FLASH_PROCONP2_S8L_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCONP2_S8L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S9L (RH) */
#define RBA_REG_FLASH_PROCONP2_S9L_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONP2_S9L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S10L (RH) */
#define RBA_REG_FLASH_PROCONP2_S10L_POS                                    RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_PROCONP2_S10L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S11L (RH) */
#define RBA_REG_FLASH_PROCONP2_S11L_POS                                    RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONP2_S11L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S12L (RH) */
#define RBA_REG_FLASH_PROCONP2_S12L_POS                                    RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCONP2_S12L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S13L (RH) */
#define RBA_REG_FLASH_PROCONP2_S13L_POS                                    RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONP2_S13L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S14L (RH) */
#define RBA_REG_FLASH_PROCONP2_S14L_POS                                    RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONP2_S14L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S15L (RH) */
#define RBA_REG_FLASH_PROCONP2_S15L_POS                                    RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCONP2_S15L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S16L (RH) */
#define RBA_REG_FLASH_PROCONP2_S16L_POS                                    RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONP2_S16L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S17L (RH) */
#define RBA_REG_FLASH_PROCONP2_S17L_POS                                    RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONP2_S17L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S18L (RH) */
#define RBA_REG_FLASH_PROCONP2_S18L_POS                                    RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_PROCONP2_S18L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S19L (RH) */
#define RBA_REG_FLASH_PROCONP2_S19L_POS                                    RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_PROCONP2_S19L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S20L (RH) */
#define RBA_REG_FLASH_PROCONP2_S20L_POS                                    RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_PROCONP2_S20L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S21L (RH) */
#define RBA_REG_FLASH_PROCONP2_S21L_POS                                    RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_PROCONP2_S21L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S22L (RH) */
#define RBA_REG_FLASH_PROCONP2_S22L_POS                                    RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_PROCONP2_S22L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S23L (RH) */
#define RBA_REG_FLASH_PROCONP2_S23L_POS                                    RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_PROCONP2_S23L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S24L (RH) */
#define RBA_REG_FLASH_PROCONP2_S24L_POS                                    RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_PROCONP2_S24L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S25L (RH) */
#define RBA_REG_FLASH_PROCONP2_S25L_POS                                    RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_PROCONP2_S25L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_S26L (RH) */
#define RBA_REG_FLASH_PROCONP2_S26L_POS                                    RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_PROCONP2_S26L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP2_RES (RH) */
#define RBA_REG_FLASH_PROCONP2_RES_POS                                     RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_PROCONP2_RES_LEN                                     RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH_PROCONP2_RPRO (RH) */
#define RBA_REG_FLASH_PROCONP2_RPRO_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCONP2_RPRO_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S0L (RH) */
#define RBA_REG_FLASH_PROCONP3_S0L_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONP3_S0L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S1L (RH) */
#define RBA_REG_FLASH_PROCONP3_S1L_POS                                     RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONP3_S1L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S2L (RH) */
#define RBA_REG_FLASH_PROCONP3_S2L_POS                                     RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONP3_S2L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S3L (RH) */
#define RBA_REG_FLASH_PROCONP3_S3L_POS                                     RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONP3_S3L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S4L (RH) */
#define RBA_REG_FLASH_PROCONP3_S4L_POS                                     RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONP3_S4L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S5L (RH) */
#define RBA_REG_FLASH_PROCONP3_S5L_POS                                     RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONP3_S5L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S6L (RH) */
#define RBA_REG_FLASH_PROCONP3_S6L_POS                                     RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONP3_S6L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S7L (RH) */
#define RBA_REG_FLASH_PROCONP3_S7L_POS                                     RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONP3_S7L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S8L (RH) */
#define RBA_REG_FLASH_PROCONP3_S8L_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCONP3_S8L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S9L (RH) */
#define RBA_REG_FLASH_PROCONP3_S9L_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONP3_S9L_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S10L (RH) */
#define RBA_REG_FLASH_PROCONP3_S10L_POS                                    RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_PROCONP3_S10L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S11L (RH) */
#define RBA_REG_FLASH_PROCONP3_S11L_POS                                    RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONP3_S11L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S12L (RH) */
#define RBA_REG_FLASH_PROCONP3_S12L_POS                                    RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCONP3_S12L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S13L (RH) */
#define RBA_REG_FLASH_PROCONP3_S13L_POS                                    RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONP3_S13L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S14L (RH) */
#define RBA_REG_FLASH_PROCONP3_S14L_POS                                    RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONP3_S14L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S15L (RH) */
#define RBA_REG_FLASH_PROCONP3_S15L_POS                                    RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCONP3_S15L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S16L (RH) */
#define RBA_REG_FLASH_PROCONP3_S16L_POS                                    RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONP3_S16L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S17L (RH) */
#define RBA_REG_FLASH_PROCONP3_S17L_POS                                    RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONP3_S17L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S18L (RH) */
#define RBA_REG_FLASH_PROCONP3_S18L_POS                                    RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_PROCONP3_S18L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S19L (RH) */
#define RBA_REG_FLASH_PROCONP3_S19L_POS                                    RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_PROCONP3_S19L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S20L (RH) */
#define RBA_REG_FLASH_PROCONP3_S20L_POS                                    RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_PROCONP3_S20L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S21L (RH) */
#define RBA_REG_FLASH_PROCONP3_S21L_POS                                    RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_PROCONP3_S21L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S22L (RH) */
#define RBA_REG_FLASH_PROCONP3_S22L_POS                                    RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_PROCONP3_S22L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S23L (RH) */
#define RBA_REG_FLASH_PROCONP3_S23L_POS                                    RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_PROCONP3_S23L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S24L (RH) */
#define RBA_REG_FLASH_PROCONP3_S24L_POS                                    RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_PROCONP3_S24L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S25L (RH) */
#define RBA_REG_FLASH_PROCONP3_S25L_POS                                    RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_PROCONP3_S25L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_S26L (RH) */
#define RBA_REG_FLASH_PROCONP3_S26L_POS                                    RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_PROCONP3_S26L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONP3_RES (RH) */
#define RBA_REG_FLASH_PROCONP3_RES_POS                                     RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_PROCONP3_RES_LEN                                     RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH_PROCONP3_RPRO (RH) */
#define RBA_REG_FLASH_PROCONP3_RPRO_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCONP3_RPRO_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCOND_L (RH) */
#define RBA_REG_FLASH_PROCOND_L_POS                                        RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCOND_L_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCOND_NSAFECC (RH) */
#define RBA_REG_FLASH_PROCOND_NSAFECC_POS                                  RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCOND_NSAFECC_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCOND_RAMIN (RH) */
#define RBA_REG_FLASH_PROCOND_RAMIN_POS                                    RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCOND_RAMIN_LEN                                    RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCOND_RAMINSEL (RH) */
#define RBA_REG_FLASH_PROCOND_RAMINSEL_POS                                 RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCOND_RAMINSEL_LEN                                 RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH_PROCOND_OSCCFG (RH) */
#define RBA_REG_FLASH_PROCOND_OSCCFG_POS                                   RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCOND_OSCCFG_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCOND_MODE (RH) */
#define RBA_REG_FLASH_PROCOND_MODE_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCOND_MODE_LEN                                     RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCOND_APREN (RH) */
#define RBA_REG_FLASH_PROCOND_APREN_POS                                    RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCOND_APREN_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCOND_CAP0EN (RH) */
#define RBA_REG_FLASH_PROCOND_CAP0EN_POS                                   RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCOND_CAP0EN_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCOND_CAP1EN (RH) */
#define RBA_REG_FLASH_PROCOND_CAP1EN_POS                                   RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCOND_CAP1EN_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCOND_CAP2EN (RH) */
#define RBA_REG_FLASH_PROCOND_CAP2EN_POS                                   RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCOND_CAP2EN_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCOND_CAP3EN (RH) */
#define RBA_REG_FLASH_PROCOND_CAP3EN_POS                                   RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCOND_CAP3EN_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCOND_ESR0CNT (RH) */
#define RBA_REG_FLASH_PROCOND_ESR0CNT_POS                                  RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCOND_ESR0CNT_LEN                                  RBA_REG_FLASH_UL(12)

/* RBA_REG_FLASH_PROCOND_RES29 (RH) */
#define RBA_REG_FLASH_PROCOND_RES29_POS                                    RBA_REG_FLASH_UL(28)
#define RBA_REG_FLASH_PROCOND_RES29_LEN                                    RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCOND_RES30 (RH) */
#define RBA_REG_FLASH_PROCOND_RES30_POS                                    RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_PROCOND_RES30_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCOND_RPRO (RH) */
#define RBA_REG_FLASH_PROCOND_RPRO_POS                                     RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCOND_RPRO_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSMCOTP_HSMBOOTEN (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_HSMBOOTEN_POS                          RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONHSMCOTP_HSMBOOTEN_LEN                          RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSMCOTP_SSWWAIT (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_SSWWAIT_POS                            RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONHSMCOTP_SSWWAIT_LEN                            RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSMCOTP_HSMDX (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_HSMDX_POS                              RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONHSMCOTP_HSMDX_LEN                              RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSMCOTP_HSM6X (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_HSM6X_POS                              RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONHSMCOTP_HSM6X_LEN                              RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSMCOTP_HSM16X (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_HSM16X_POS                             RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONHSMCOTP_HSM16X_LEN                             RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSMCOTP_HSM17X (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_HSM17X_POS                             RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONHSMCOTP_HSM17X_LEN                             RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSMCOTP_S6ROM (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_S6ROM_POS                              RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONHSMCOTP_S6ROM_LEN                              RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSMCOTP_HSMENPINS (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_HSMENPINS_POS                          RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONHSMCOTP_HSMENPINS_LEN                          RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONHSMCOTP_HSMENRES (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_HSMENRES_POS                           RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONHSMCOTP_HSMENRES_LEN                           RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONHSMCOTP_DESTDBG (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_DESTDBG_POS                            RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONHSMCOTP_DESTDBG_LEN                            RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONHSMCOTP_BLKFLAN (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_BLKFLAN_POS                            RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONHSMCOTP_BLKFLAN_LEN                            RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSMCOTP_RES (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_RES_POS                                RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONHSMCOTP_RES_LEN                                RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONHSMCOTP_S16ROM (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_S16ROM_POS                             RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONHSMCOTP_S16ROM_LEN                             RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSMCOTP_S17ROM (RH) */
#define RBA_REG_FLASH_PROCONHSMCOTP_S17ROM_POS                             RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONHSMCOTP_S17ROM_LEN                             RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S0ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S0ROM_POS                                 RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONOTP0_S0ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S1ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S1ROM_POS                                 RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONOTP0_S1ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S2ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S2ROM_POS                                 RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONOTP0_S2ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S3ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S3ROM_POS                                 RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONOTP0_S3ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S4ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S4ROM_POS                                 RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONOTP0_S4ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S5ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S5ROM_POS                                 RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONOTP0_S5ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S6ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S6ROM_POS                                 RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONOTP0_S6ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S7ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S7ROM_POS                                 RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONOTP0_S7ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S8ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S8ROM_POS                                 RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCONOTP0_S8ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S9ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S9ROM_POS                                 RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONOTP0_S9ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S10ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S10ROM_POS                                RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_PROCONOTP0_S10ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S11ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S11ROM_POS                                RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONOTP0_S11ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S12ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S12ROM_POS                                RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCONOTP0_S12ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S13ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S13ROM_POS                                RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONOTP0_S13ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S14ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S14ROM_POS                                RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONOTP0_S14ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S15ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S15ROM_POS                                RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCONOTP0_S15ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S16ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S16ROM_POS                                RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONOTP0_S16ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S17ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S17ROM_POS                                RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONOTP0_S17ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S18ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S18ROM_POS                                RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_PROCONOTP0_S18ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S19ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S19ROM_POS                                RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_PROCONOTP0_S19ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S20ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S20ROM_POS                                RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_PROCONOTP0_S20ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S21ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S21ROM_POS                                RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_PROCONOTP0_S21ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S22ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S22ROM_POS                                RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_PROCONOTP0_S22ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S23ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S23ROM_POS                                RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_PROCONOTP0_S23ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S24ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S24ROM_POS                                RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_PROCONOTP0_S24ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S25ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S25ROM_POS                                RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_PROCONOTP0_S25ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_S26ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP0_S26ROM_POS                                RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_PROCONOTP0_S26ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP0_RES (RH) */
#define RBA_REG_FLASH_PROCONOTP0_RES_POS                                   RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_PROCONOTP0_RES_LEN                                   RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONOTP0_BML (RH) */
#define RBA_REG_FLASH_PROCONOTP0_BML_POS                                   RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH_PROCONOTP0_BML_LEN                                   RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONOTP0_TP (RH) */
#define RBA_REG_FLASH_PROCONOTP0_TP_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCONOTP0_TP_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S0ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S0ROM_POS                                 RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONOTP1_S0ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S1ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S1ROM_POS                                 RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONOTP1_S1ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S2ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S2ROM_POS                                 RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONOTP1_S2ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S3ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S3ROM_POS                                 RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONOTP1_S3ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S4ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S4ROM_POS                                 RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONOTP1_S4ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S5ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S5ROM_POS                                 RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONOTP1_S5ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S6ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S6ROM_POS                                 RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONOTP1_S6ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S7ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S7ROM_POS                                 RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONOTP1_S7ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S8ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S8ROM_POS                                 RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCONOTP1_S8ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S9ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S9ROM_POS                                 RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONOTP1_S9ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S10ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S10ROM_POS                                RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_PROCONOTP1_S10ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S11ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S11ROM_POS                                RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONOTP1_S11ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S12ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S12ROM_POS                                RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCONOTP1_S12ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S13ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S13ROM_POS                                RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONOTP1_S13ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S14ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S14ROM_POS                                RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONOTP1_S14ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S15ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S15ROM_POS                                RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCONOTP1_S15ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S16ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S16ROM_POS                                RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONOTP1_S16ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S17ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S17ROM_POS                                RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONOTP1_S17ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S18ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S18ROM_POS                                RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_PROCONOTP1_S18ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S19ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S19ROM_POS                                RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_PROCONOTP1_S19ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S20ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S20ROM_POS                                RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_PROCONOTP1_S20ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S21ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S21ROM_POS                                RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_PROCONOTP1_S21ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S22ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S22ROM_POS                                RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_PROCONOTP1_S22ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S23ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S23ROM_POS                                RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_PROCONOTP1_S23ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S24ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S24ROM_POS                                RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_PROCONOTP1_S24ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S25ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S25ROM_POS                                RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_PROCONOTP1_S25ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_S26ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP1_S26ROM_POS                                RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_PROCONOTP1_S26ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP1_RES (RH) */
#define RBA_REG_FLASH_PROCONOTP1_RES_POS                                   RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_PROCONOTP1_RES_LEN                                   RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONOTP1_BML (RH) */
#define RBA_REG_FLASH_PROCONOTP1_BML_POS                                   RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH_PROCONOTP1_BML_LEN                                   RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONOTP1_TP (RH) */
#define RBA_REG_FLASH_PROCONOTP1_TP_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCONOTP1_TP_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S0ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S0ROM_POS                                 RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONOTP2_S0ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S1ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S1ROM_POS                                 RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONOTP2_S1ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S2ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S2ROM_POS                                 RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONOTP2_S2ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S3ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S3ROM_POS                                 RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONOTP2_S3ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S4ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S4ROM_POS                                 RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONOTP2_S4ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S5ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S5ROM_POS                                 RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONOTP2_S5ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S6ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S6ROM_POS                                 RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONOTP2_S6ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S7ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S7ROM_POS                                 RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONOTP2_S7ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S8ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S8ROM_POS                                 RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCONOTP2_S8ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S9ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S9ROM_POS                                 RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONOTP2_S9ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S10ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S10ROM_POS                                RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_PROCONOTP2_S10ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S11ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S11ROM_POS                                RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONOTP2_S11ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S12ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S12ROM_POS                                RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCONOTP2_S12ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S13ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S13ROM_POS                                RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONOTP2_S13ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S14ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S14ROM_POS                                RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONOTP2_S14ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S15ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S15ROM_POS                                RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCONOTP2_S15ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S16ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S16ROM_POS                                RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONOTP2_S16ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S17ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S17ROM_POS                                RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONOTP2_S17ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S18ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S18ROM_POS                                RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_PROCONOTP2_S18ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S19ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S19ROM_POS                                RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_PROCONOTP2_S19ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S20ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S20ROM_POS                                RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_PROCONOTP2_S20ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S21ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S21ROM_POS                                RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_PROCONOTP2_S21ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S22ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S22ROM_POS                                RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_PROCONOTP2_S22ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S23ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S23ROM_POS                                RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_PROCONOTP2_S23ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S24ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S24ROM_POS                                RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_PROCONOTP2_S24ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S25ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S25ROM_POS                                RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_PROCONOTP2_S25ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_S26ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP2_S26ROM_POS                                RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_PROCONOTP2_S26ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP2_RES (RH) */
#define RBA_REG_FLASH_PROCONOTP2_RES_POS                                   RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_PROCONOTP2_RES_LEN                                   RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONOTP2_BML (RH) */
#define RBA_REG_FLASH_PROCONOTP2_BML_POS                                   RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH_PROCONOTP2_BML_LEN                                   RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONOTP2_TP (RH) */
#define RBA_REG_FLASH_PROCONOTP2_TP_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCONOTP2_TP_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S0ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S0ROM_POS                                 RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONOTP3_S0ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S1ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S1ROM_POS                                 RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONOTP3_S1ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S2ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S2ROM_POS                                 RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONOTP3_S2ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S3ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S3ROM_POS                                 RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONOTP3_S3ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S4ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S4ROM_POS                                 RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONOTP3_S4ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S5ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S5ROM_POS                                 RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONOTP3_S5ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S6ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S6ROM_POS                                 RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONOTP3_S6ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S7ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S7ROM_POS                                 RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONOTP3_S7ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S8ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S8ROM_POS                                 RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCONOTP3_S8ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S9ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S9ROM_POS                                 RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONOTP3_S9ROM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S10ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S10ROM_POS                                RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_PROCONOTP3_S10ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S11ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S11ROM_POS                                RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONOTP3_S11ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S12ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S12ROM_POS                                RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCONOTP3_S12ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S13ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S13ROM_POS                                RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONOTP3_S13ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S14ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S14ROM_POS                                RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONOTP3_S14ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S15ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S15ROM_POS                                RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCONOTP3_S15ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S16ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S16ROM_POS                                RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONOTP3_S16ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S17ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S17ROM_POS                                RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONOTP3_S17ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S18ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S18ROM_POS                                RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_PROCONOTP3_S18ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S19ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S19ROM_POS                                RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_PROCONOTP3_S19ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S20ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S20ROM_POS                                RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_PROCONOTP3_S20ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S21ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S21ROM_POS                                RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_PROCONOTP3_S21ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S22ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S22ROM_POS                                RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_PROCONOTP3_S22ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S23ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S23ROM_POS                                RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_PROCONOTP3_S23ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S24ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S24ROM_POS                                RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_PROCONOTP3_S24ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S25ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S25ROM_POS                                RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_PROCONOTP3_S25ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_S26ROM (RH) */
#define RBA_REG_FLASH_PROCONOTP3_S26ROM_POS                                RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_PROCONOTP3_S26ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONOTP3_RES (RH) */
#define RBA_REG_FLASH_PROCONOTP3_RES_POS                                   RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_PROCONOTP3_RES_LEN                                   RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONOTP3_BML (RH) */
#define RBA_REG_FLASH_PROCONOTP3_BML_POS                                   RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH_PROCONOTP3_BML_LEN                                   RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONOTP3_TP (RH) */
#define RBA_REG_FLASH_PROCONOTP3_TP_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCONOTP3_TP_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S0WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S0WOP_POS                                 RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONWOP0_S0WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S1WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S1WOP_POS                                 RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONWOP0_S1WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S2WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S2WOP_POS                                 RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONWOP0_S2WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S3WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S3WOP_POS                                 RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONWOP0_S3WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S4WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S4WOP_POS                                 RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONWOP0_S4WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S5WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S5WOP_POS                                 RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONWOP0_S5WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S6WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S6WOP_POS                                 RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONWOP0_S6WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S7WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S7WOP_POS                                 RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONWOP0_S7WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S8WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S8WOP_POS                                 RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCONWOP0_S8WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S9WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S9WOP_POS                                 RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONWOP0_S9WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S10WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S10WOP_POS                                RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_PROCONWOP0_S10WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S11WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S11WOP_POS                                RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONWOP0_S11WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S12WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S12WOP_POS                                RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCONWOP0_S12WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S13WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S13WOP_POS                                RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONWOP0_S13WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S14WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S14WOP_POS                                RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONWOP0_S14WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S15WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S15WOP_POS                                RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCONWOP0_S15WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S16WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S16WOP_POS                                RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONWOP0_S16WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S17WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S17WOP_POS                                RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONWOP0_S17WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S18WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S18WOP_POS                                RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_PROCONWOP0_S18WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S19WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S19WOP_POS                                RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_PROCONWOP0_S19WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S20WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S20WOP_POS                                RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_PROCONWOP0_S20WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S21WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S21WOP_POS                                RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_PROCONWOP0_S21WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S22WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S22WOP_POS                                RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_PROCONWOP0_S22WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S23WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S23WOP_POS                                RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_PROCONWOP0_S23WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S24WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S24WOP_POS                                RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_PROCONWOP0_S24WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S25WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S25WOP_POS                                RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_PROCONWOP0_S25WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_S26WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP0_S26WOP_POS                                RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_PROCONWOP0_S26WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP0_RES (RH) */
#define RBA_REG_FLASH_PROCONWOP0_RES_POS                                   RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_PROCONWOP0_RES_LEN                                   RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH_PROCONWOP0_DATM (RH) */
#define RBA_REG_FLASH_PROCONWOP0_DATM_POS                                  RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCONWOP0_DATM_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S0WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S0WOP_POS                                 RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONWOP1_S0WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S1WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S1WOP_POS                                 RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONWOP1_S1WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S2WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S2WOP_POS                                 RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONWOP1_S2WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S3WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S3WOP_POS                                 RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONWOP1_S3WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S4WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S4WOP_POS                                 RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONWOP1_S4WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S5WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S5WOP_POS                                 RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONWOP1_S5WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S6WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S6WOP_POS                                 RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONWOP1_S6WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S7WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S7WOP_POS                                 RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONWOP1_S7WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S8WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S8WOP_POS                                 RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCONWOP1_S8WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S9WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S9WOP_POS                                 RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONWOP1_S9WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S10WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S10WOP_POS                                RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_PROCONWOP1_S10WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S11WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S11WOP_POS                                RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONWOP1_S11WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S12WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S12WOP_POS                                RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCONWOP1_S12WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S13WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S13WOP_POS                                RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONWOP1_S13WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S14WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S14WOP_POS                                RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONWOP1_S14WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S15WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S15WOP_POS                                RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCONWOP1_S15WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S16WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S16WOP_POS                                RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONWOP1_S16WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S17WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S17WOP_POS                                RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONWOP1_S17WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S18WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S18WOP_POS                                RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_PROCONWOP1_S18WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S19WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S19WOP_POS                                RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_PROCONWOP1_S19WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S20WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S20WOP_POS                                RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_PROCONWOP1_S20WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S21WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S21WOP_POS                                RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_PROCONWOP1_S21WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S22WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S22WOP_POS                                RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_PROCONWOP1_S22WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S23WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S23WOP_POS                                RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_PROCONWOP1_S23WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S24WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S24WOP_POS                                RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_PROCONWOP1_S24WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S25WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S25WOP_POS                                RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_PROCONWOP1_S25WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_S26WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP1_S26WOP_POS                                RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_PROCONWOP1_S26WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP1_RES (RH) */
#define RBA_REG_FLASH_PROCONWOP1_RES_POS                                   RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_PROCONWOP1_RES_LEN                                   RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH_PROCONWOP1_DATM (RH) */
#define RBA_REG_FLASH_PROCONWOP1_DATM_POS                                  RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCONWOP1_DATM_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S0WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S0WOP_POS                                 RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONWOP2_S0WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S1WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S1WOP_POS                                 RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONWOP2_S1WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S2WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S2WOP_POS                                 RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONWOP2_S2WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S3WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S3WOP_POS                                 RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONWOP2_S3WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S4WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S4WOP_POS                                 RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONWOP2_S4WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S5WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S5WOP_POS                                 RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONWOP2_S5WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S6WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S6WOP_POS                                 RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONWOP2_S6WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S7WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S7WOP_POS                                 RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONWOP2_S7WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S8WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S8WOP_POS                                 RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCONWOP2_S8WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S9WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S9WOP_POS                                 RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONWOP2_S9WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S10WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S10WOP_POS                                RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_PROCONWOP2_S10WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S11WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S11WOP_POS                                RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONWOP2_S11WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S12WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S12WOP_POS                                RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCONWOP2_S12WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S13WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S13WOP_POS                                RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONWOP2_S13WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S14WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S14WOP_POS                                RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONWOP2_S14WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S15WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S15WOP_POS                                RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCONWOP2_S15WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S16WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S16WOP_POS                                RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONWOP2_S16WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S17WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S17WOP_POS                                RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONWOP2_S17WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S18WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S18WOP_POS                                RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_PROCONWOP2_S18WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S19WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S19WOP_POS                                RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_PROCONWOP2_S19WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S20WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S20WOP_POS                                RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_PROCONWOP2_S20WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S21WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S21WOP_POS                                RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_PROCONWOP2_S21WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S22WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S22WOP_POS                                RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_PROCONWOP2_S22WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S23WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S23WOP_POS                                RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_PROCONWOP2_S23WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S24WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S24WOP_POS                                RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_PROCONWOP2_S24WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S25WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S25WOP_POS                                RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_PROCONWOP2_S25WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_S26WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP2_S26WOP_POS                                RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_PROCONWOP2_S26WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP2_RES (RH) */
#define RBA_REG_FLASH_PROCONWOP2_RES_POS                                   RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_PROCONWOP2_RES_LEN                                   RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH_PROCONWOP2_DATM (RH) */
#define RBA_REG_FLASH_PROCONWOP2_DATM_POS                                  RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCONWOP2_DATM_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S0WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S0WOP_POS                                 RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONWOP3_S0WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S1WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S1WOP_POS                                 RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONWOP3_S1WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S2WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S2WOP_POS                                 RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONWOP3_S2WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S3WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S3WOP_POS                                 RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONWOP3_S3WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S4WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S4WOP_POS                                 RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONWOP3_S4WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S5WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S5WOP_POS                                 RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_PROCONWOP3_S5WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S6WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S6WOP_POS                                 RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_PROCONWOP3_S6WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S7WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S7WOP_POS                                 RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_PROCONWOP3_S7WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S8WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S8WOP_POS                                 RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_PROCONWOP3_S8WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S9WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S9WOP_POS                                 RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_PROCONWOP3_S9WOP_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S10WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S10WOP_POS                                RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_PROCONWOP3_S10WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S11WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S11WOP_POS                                RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_PROCONWOP3_S11WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S12WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S12WOP_POS                                RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_PROCONWOP3_S12WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S13WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S13WOP_POS                                RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_PROCONWOP3_S13WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S14WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S14WOP_POS                                RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_PROCONWOP3_S14WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S15WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S15WOP_POS                                RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_PROCONWOP3_S15WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S16WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S16WOP_POS                                RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_PROCONWOP3_S16WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S17WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S17WOP_POS                                RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_PROCONWOP3_S17WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S18WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S18WOP_POS                                RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_PROCONWOP3_S18WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S19WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S19WOP_POS                                RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_PROCONWOP3_S19WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S20WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S20WOP_POS                                RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_PROCONWOP3_S20WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S21WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S21WOP_POS                                RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_PROCONWOP3_S21WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S22WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S22WOP_POS                                RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_PROCONWOP3_S22WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S23WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S23WOP_POS                                RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_PROCONWOP3_S23WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S24WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S24WOP_POS                                RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_PROCONWOP3_S24WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S25WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S25WOP_POS                                RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_PROCONWOP3_S25WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_S26WOP (RH) */
#define RBA_REG_FLASH_PROCONWOP3_S26WOP_POS                                RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_PROCONWOP3_S26WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONWOP3_RES (RH) */
#define RBA_REG_FLASH_PROCONWOP3_RES_POS                                   RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_PROCONWOP3_RES_LEN                                   RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH_PROCONWOP3_DATM (RH) */
#define RBA_REG_FLASH_PROCONWOP3_DATM_POS                                  RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_PROCONWOP3_DATM_LEN                                  RBA_REG_FLASH_UL(1)
/* RBA_REG_FLASH_PROCONDBG_OCDSDIS (RH) */
#define RBA_REG_FLASH_PROCONDBG_OCDSDIS_POS                                RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONDBG_OCDSDIS_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONDBG_DBGIFLCK (RH) */
#define RBA_REG_FLASH_PROCONDBG_DBGIFLCK_POS                               RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONDBG_DBGIFLCK_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONDBG_EDM (RH) */
#define RBA_REG_FLASH_PROCONDBG_EDM_POS                                    RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONDBG_EDM_LEN                                    RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_PROCONDBG_RES (RH) */
#define RBA_REG_FLASH_PROCONDBG_RES_POS                                    RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONDBG_RES_LEN                                    RBA_REG_FLASH_UL(12)

/* RBA_REG_FLASH_PROCONHSM_HSMDBGDIS (RH) */
#define RBA_REG_FLASH_PROCONHSM_HSMDBGDIS_POS                              RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_PROCONHSM_HSMDBGDIS_LEN                              RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSM_DBGIFLCK (RH) */
#define RBA_REG_FLASH_PROCONHSM_DBGIFLCK_POS                               RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_PROCONHSM_DBGIFLCK_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSM_TSTIFLCK (RH) */
#define RBA_REG_FLASH_PROCONHSM_TSTIFLCK_POS                               RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_PROCONHSM_TSTIFLCK_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSM_HSMTSTDIS (RH) */
#define RBA_REG_FLASH_PROCONHSM_HSMTSTDIS_POS                              RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_PROCONHSM_HSMTSTDIS_LEN                              RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_PROCONHSM_RES15 (RH) */
#define RBA_REG_FLASH_PROCONHSM_RES15_POS                                  RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_PROCONHSM_RES15_LEN                                  RBA_REG_FLASH_UL(12)

/* RBA_REG_FLASH_RDBCFG00_TAG (RW) */
#define RBA_REG_FLASH_RDBCFG00_TAG_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RDBCFG00_TAG_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_RDBCFG01_TAG (RW) */
#define RBA_REG_FLASH_RDBCFG01_TAG_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RDBCFG01_TAG_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_RDBCFG02_TAG (RW) */
#define RBA_REG_FLASH_RDBCFG02_TAG_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RDBCFG02_TAG_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_RDBCFG10_TAG (RW) */
#define RBA_REG_FLASH_RDBCFG10_TAG_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RDBCFG10_TAG_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_RDBCFG11_TAG (RW) */
#define RBA_REG_FLASH_RDBCFG11_TAG_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RDBCFG11_TAG_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_RDBCFG12_TAG (RW) */
#define RBA_REG_FLASH_RDBCFG12_TAG_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RDBCFG12_TAG_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_RDBCFG20_TAG (RW) */
#define RBA_REG_FLASH_RDBCFG20_TAG_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RDBCFG20_TAG_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_RDBCFG21_TAG (RW) */
#define RBA_REG_FLASH_RDBCFG21_TAG_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RDBCFG21_TAG_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_RDBCFG22_TAG (RW) */
#define RBA_REG_FLASH_RDBCFG22_TAG_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RDBCFG22_TAG_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_RDBCFG30_TAG (RW) */
#define RBA_REG_FLASH_RDBCFG30_TAG_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RDBCFG30_TAG_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_RDBCFG31_TAG (RW) */
#define RBA_REG_FLASH_RDBCFG31_TAG_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RDBCFG31_TAG_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_RDBCFG32_TAG (RW) */
#define RBA_REG_FLASH_RDBCFG32_TAG_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RDBCFG32_TAG_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_ECCW_WCODE (RW) */
#define RBA_REG_FLASH_ECCW_WCODE_POS                                       RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_ECCW_WCODE_LEN                                       RBA_REG_FLASH_UL(22)

/* RBA_REG_FLASH_ECCW_DECENCDIS (RW) */
#define RBA_REG_FLASH_ECCW_DECENCDIS_POS                                   RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_ECCW_DECENCDIS_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ECCW_PECENCDIS (RW) */
#define RBA_REG_FLASH_ECCW_PECENCDIS_POS                                   RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_ECCW_PECENCDIS_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ECCRP0_RCODE (RH) */
#define RBA_REG_FLASH_ECCRP0_RCODE_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_ECCRP0_RCODE_LEN                                     RBA_REG_FLASH_UL(22)

/* RBA_REG_FLASH_ECCRP0_RES (RH) */
#define RBA_REG_FLASH_ECCRP0_RES_POS                                       RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_ECCRP0_RES_LEN                                       RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_ECCRP0_EDCERRINJ (RW) */
#define RBA_REG_FLASH_ECCRP0_EDCERRINJ_POS                                 RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_ECCRP0_EDCERRINJ_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ECCRP0_ECCORDIS (RW) */
#define RBA_REG_FLASH_ECCRP0_ECCORDIS_POS                                  RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_ECCRP0_ECCORDIS_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ECCRP1_RCODE (RH) */
#define RBA_REG_FLASH_ECCRP1_RCODE_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_ECCRP1_RCODE_LEN                                     RBA_REG_FLASH_UL(22)

/* RBA_REG_FLASH_ECCRP1_RES (RH) */
#define RBA_REG_FLASH_ECCRP1_RES_POS                                       RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_ECCRP1_RES_LEN                                       RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_ECCRP1_EDCERRINJ (RW) */
#define RBA_REG_FLASH_ECCRP1_EDCERRINJ_POS                                 RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_ECCRP1_EDCERRINJ_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ECCRP1_ECCORDIS (RW) */
#define RBA_REG_FLASH_ECCRP1_ECCORDIS_POS                                  RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_ECCRP1_ECCORDIS_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ECCRP2_RCODE (RH) */
#define RBA_REG_FLASH_ECCRP2_RCODE_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_ECCRP2_RCODE_LEN                                     RBA_REG_FLASH_UL(22)

/* RBA_REG_FLASH_ECCRP2_RES (RH) */
#define RBA_REG_FLASH_ECCRP2_RES_POS                                       RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_ECCRP2_RES_LEN                                       RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_ECCRP2_EDCERRINJ (RW) */
#define RBA_REG_FLASH_ECCRP2_EDCERRINJ_POS                                 RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_ECCRP2_EDCERRINJ_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ECCRP2_ECCORDIS (RW) */
#define RBA_REG_FLASH_ECCRP2_ECCORDIS_POS                                  RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_ECCRP2_ECCORDIS_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ECCRP3_RCODE (RH) */
#define RBA_REG_FLASH_ECCRP3_RCODE_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_ECCRP3_RCODE_LEN                                     RBA_REG_FLASH_UL(22)

/* RBA_REG_FLASH_ECCRP3_RES (RH) */
#define RBA_REG_FLASH_ECCRP3_RES_POS                                       RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_ECCRP3_RES_LEN                                       RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_ECCRP3_EDCERRINJ (RW) */
#define RBA_REG_FLASH_ECCRP3_EDCERRINJ_POS                                 RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_ECCRP3_EDCERRINJ_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ECCRP3_ECCORDIS (RW) */
#define RBA_REG_FLASH_ECCRP3_ECCORDIS_POS                                  RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_ECCRP3_ECCORDIS_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ECCRD_RCODE (RH) */
#define RBA_REG_FLASH_ECCRD_RCODE_POS                                      RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_ECCRD_RCODE_LEN                                      RBA_REG_FLASH_UL(22)

/* RBA_REG_FLASH_ECCRD_RES (RH) */
#define RBA_REG_FLASH_ECCRD_RES_POS                                        RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_ECCRD_RES_LEN                                        RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_ECCRD_EDCERRINJ (RW) */
#define RBA_REG_FLASH_ECCRD_EDCERRINJ_POS                                  RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_ECCRD_EDCERRINJ_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ECCRD_ECCORDIS (RW) */
#define RBA_REG_FLASH_ECCRD_ECCORDIS_POS                                   RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_ECCRD_ECCORDIS_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MARP_SELP0 (RW) */
#define RBA_REG_FLASH_MARP_SELP0_POS                                       RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_MARP_SELP0_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MARP_SELP1 (RW) */
#define RBA_REG_FLASH_MARP_SELP1_POS                                       RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_MARP_SELP1_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MARP_SELP2 (RW) */
#define RBA_REG_FLASH_MARP_SELP2_POS                                       RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_MARP_SELP2_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MARP_SELP3 (RW) */
#define RBA_REG_FLASH_MARP_SELP3_POS                                       RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_MARP_SELP3_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MARP_TRAPDIS (RW) */
#define RBA_REG_FLASH_MARP_TRAPDIS_POS                                     RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_MARP_TRAPDIS_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MARD_HMARGIN (RW) */
#define RBA_REG_FLASH_MARD_HMARGIN_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_MARD_HMARGIN_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MARD_SELD0 (RW) */
#define RBA_REG_FLASH_MARD_SELD0_POS                                       RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_MARD_SELD0_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MARD_SPND (RWH) */
#define RBA_REG_FLASH_MARD_SPND_POS                                        RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_MARD_SPND_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MARD_SPNDERR (RWH) */
#define RBA_REG_FLASH_MARD_SPNDERR_POS                                     RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_MARD_SPNDERR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_MARD_TRAPDIS (RW) */
#define RBA_REG_FLASH_MARD_TRAPDIS_POS                                     RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_MARD_TRAPDIS_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABCFG0_SEL (RW) */
#define RBA_REG_FLASH_CBABCFG0_SEL_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_CBABCFG0_SEL_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_CBABCFG0_CLR (W) */
#define RBA_REG_FLASH_CBABCFG0_CLR_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_CBABCFG0_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABCFG0_DIS (RW) */
#define RBA_REG_FLASH_CBABCFG0_DIS_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_CBABCFG0_DIS_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT0_VLD0 (RH) */
#define RBA_REG_FLASH_CBABSTAT0_VLD0_POS                                   RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_CBABSTAT0_VLD0_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT0_VLD1 (RH) */
#define RBA_REG_FLASH_CBABSTAT0_VLD1_POS                                   RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_CBABSTAT0_VLD1_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT0_VLD2 (RH) */
#define RBA_REG_FLASH_CBABSTAT0_VLD2_POS                                   RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_CBABSTAT0_VLD2_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT0_VLD3 (RH) */
#define RBA_REG_FLASH_CBABSTAT0_VLD3_POS                                   RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_CBABSTAT0_VLD3_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT0_VLD4 (RH) */
#define RBA_REG_FLASH_CBABSTAT0_VLD4_POS                                   RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_CBABSTAT0_VLD4_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT0_VLD5 (RH) */
#define RBA_REG_FLASH_CBABSTAT0_VLD5_POS                                   RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_CBABSTAT0_VLD5_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT0_VLD6 (RH) */
#define RBA_REG_FLASH_CBABSTAT0_VLD6_POS                                   RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_CBABSTAT0_VLD6_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT0_VLD7 (RH) */
#define RBA_REG_FLASH_CBABSTAT0_VLD7_POS                                   RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_CBABSTAT0_VLD7_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT0_VLD8 (RH) */
#define RBA_REG_FLASH_CBABSTAT0_VLD8_POS                                   RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_CBABSTAT0_VLD8_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT0_VLD9 (RH) */
#define RBA_REG_FLASH_CBABSTAT0_VLD9_POS                                   RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_CBABSTAT0_VLD9_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABTOP0_ADDR (RH) */
#define RBA_REG_FLASH_CBABTOP0_ADDR_POS                                    RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_CBABTOP0_ADDR_LEN                                    RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH_CBABTOP0_ERR (RH) */
#define RBA_REG_FLASH_CBABTOP0_ERR_POS                                     RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_CBABTOP0_ERR_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_CBABTOP0_VLD (RH) */
#define RBA_REG_FLASH_CBABTOP0_VLD_POS                                     RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_CBABTOP0_VLD_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABTOP0_CLR (W) */
#define RBA_REG_FLASH_CBABTOP0_CLR_POS                                     RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_CBABTOP0_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABCFG1_SEL (RW) */
#define RBA_REG_FLASH_CBABCFG1_SEL_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_CBABCFG1_SEL_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_CBABCFG1_CLR (W) */
#define RBA_REG_FLASH_CBABCFG1_CLR_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_CBABCFG1_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABCFG1_DIS (RW) */
#define RBA_REG_FLASH_CBABCFG1_DIS_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_CBABCFG1_DIS_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT1_VLD0 (RH) */
#define RBA_REG_FLASH_CBABSTAT1_VLD0_POS                                   RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_CBABSTAT1_VLD0_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT1_VLD1 (RH) */
#define RBA_REG_FLASH_CBABSTAT1_VLD1_POS                                   RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_CBABSTAT1_VLD1_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT1_VLD2 (RH) */
#define RBA_REG_FLASH_CBABSTAT1_VLD2_POS                                   RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_CBABSTAT1_VLD2_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT1_VLD3 (RH) */
#define RBA_REG_FLASH_CBABSTAT1_VLD3_POS                                   RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_CBABSTAT1_VLD3_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT1_VLD4 (RH) */
#define RBA_REG_FLASH_CBABSTAT1_VLD4_POS                                   RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_CBABSTAT1_VLD4_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT1_VLD5 (RH) */
#define RBA_REG_FLASH_CBABSTAT1_VLD5_POS                                   RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_CBABSTAT1_VLD5_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT1_VLD6 (RH) */
#define RBA_REG_FLASH_CBABSTAT1_VLD6_POS                                   RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_CBABSTAT1_VLD6_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT1_VLD7 (RH) */
#define RBA_REG_FLASH_CBABSTAT1_VLD7_POS                                   RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_CBABSTAT1_VLD7_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT1_VLD8 (RH) */
#define RBA_REG_FLASH_CBABSTAT1_VLD8_POS                                   RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_CBABSTAT1_VLD8_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT1_VLD9 (RH) */
#define RBA_REG_FLASH_CBABSTAT1_VLD9_POS                                   RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_CBABSTAT1_VLD9_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABTOP1_ADDR (RH) */
#define RBA_REG_FLASH_CBABTOP1_ADDR_POS                                    RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_CBABTOP1_ADDR_LEN                                    RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH_CBABTOP1_ERR (RH) */
#define RBA_REG_FLASH_CBABTOP1_ERR_POS                                     RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_CBABTOP1_ERR_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_CBABTOP1_VLD (RH) */
#define RBA_REG_FLASH_CBABTOP1_VLD_POS                                     RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_CBABTOP1_VLD_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABTOP1_CLR (W) */
#define RBA_REG_FLASH_CBABTOP1_CLR_POS                                     RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_CBABTOP1_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABCFG2_SEL (RW) */
#define RBA_REG_FLASH_CBABCFG2_SEL_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_CBABCFG2_SEL_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_CBABCFG2_CLR (W) */
#define RBA_REG_FLASH_CBABCFG2_CLR_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_CBABCFG2_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABCFG2_DIS (RW) */
#define RBA_REG_FLASH_CBABCFG2_DIS_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_CBABCFG2_DIS_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT2_VLD0 (RH) */
#define RBA_REG_FLASH_CBABSTAT2_VLD0_POS                                   RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_CBABSTAT2_VLD0_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT2_VLD1 (RH) */
#define RBA_REG_FLASH_CBABSTAT2_VLD1_POS                                   RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_CBABSTAT2_VLD1_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT2_VLD2 (RH) */
#define RBA_REG_FLASH_CBABSTAT2_VLD2_POS                                   RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_CBABSTAT2_VLD2_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT2_VLD3 (RH) */
#define RBA_REG_FLASH_CBABSTAT2_VLD3_POS                                   RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_CBABSTAT2_VLD3_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT2_VLD4 (RH) */
#define RBA_REG_FLASH_CBABSTAT2_VLD4_POS                                   RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_CBABSTAT2_VLD4_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT2_VLD5 (RH) */
#define RBA_REG_FLASH_CBABSTAT2_VLD5_POS                                   RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_CBABSTAT2_VLD5_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT2_VLD6 (RH) */
#define RBA_REG_FLASH_CBABSTAT2_VLD6_POS                                   RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_CBABSTAT2_VLD6_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT2_VLD7 (RH) */
#define RBA_REG_FLASH_CBABSTAT2_VLD7_POS                                   RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_CBABSTAT2_VLD7_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT2_VLD8 (RH) */
#define RBA_REG_FLASH_CBABSTAT2_VLD8_POS                                   RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_CBABSTAT2_VLD8_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT2_VLD9 (RH) */
#define RBA_REG_FLASH_CBABSTAT2_VLD9_POS                                   RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_CBABSTAT2_VLD9_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABTOP2_ADDR (RH) */
#define RBA_REG_FLASH_CBABTOP2_ADDR_POS                                    RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_CBABTOP2_ADDR_LEN                                    RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH_CBABTOP2_ERR (RH) */
#define RBA_REG_FLASH_CBABTOP2_ERR_POS                                     RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_CBABTOP2_ERR_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_CBABTOP2_VLD (RH) */
#define RBA_REG_FLASH_CBABTOP2_VLD_POS                                     RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_CBABTOP2_VLD_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABTOP2_CLR (W) */
#define RBA_REG_FLASH_CBABTOP2_CLR_POS                                     RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_CBABTOP2_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABCFG3_SEL (RW) */
#define RBA_REG_FLASH_CBABCFG3_SEL_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_CBABCFG3_SEL_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_CBABCFG3_CLR (W) */
#define RBA_REG_FLASH_CBABCFG3_CLR_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_CBABCFG3_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABCFG3_DIS (RW) */
#define RBA_REG_FLASH_CBABCFG3_DIS_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_CBABCFG3_DIS_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT3_VLD0 (RH) */
#define RBA_REG_FLASH_CBABSTAT3_VLD0_POS                                   RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_CBABSTAT3_VLD0_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT3_VLD1 (RH) */
#define RBA_REG_FLASH_CBABSTAT3_VLD1_POS                                   RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_CBABSTAT3_VLD1_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT3_VLD2 (RH) */
#define RBA_REG_FLASH_CBABSTAT3_VLD2_POS                                   RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_CBABSTAT3_VLD2_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT3_VLD3 (RH) */
#define RBA_REG_FLASH_CBABSTAT3_VLD3_POS                                   RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_CBABSTAT3_VLD3_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT3_VLD4 (RH) */
#define RBA_REG_FLASH_CBABSTAT3_VLD4_POS                                   RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_CBABSTAT3_VLD4_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT3_VLD5 (RH) */
#define RBA_REG_FLASH_CBABSTAT3_VLD5_POS                                   RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_CBABSTAT3_VLD5_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT3_VLD6 (RH) */
#define RBA_REG_FLASH_CBABSTAT3_VLD6_POS                                   RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_CBABSTAT3_VLD6_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT3_VLD7 (RH) */
#define RBA_REG_FLASH_CBABSTAT3_VLD7_POS                                   RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_CBABSTAT3_VLD7_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT3_VLD8 (RH) */
#define RBA_REG_FLASH_CBABSTAT3_VLD8_POS                                   RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_CBABSTAT3_VLD8_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABSTAT3_VLD9 (RH) */
#define RBA_REG_FLASH_CBABSTAT3_VLD9_POS                                   RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_CBABSTAT3_VLD9_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABTOP3_ADDR (RH) */
#define RBA_REG_FLASH_CBABTOP3_ADDR_POS                                    RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_CBABTOP3_ADDR_LEN                                    RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH_CBABTOP3_ERR (RH) */
#define RBA_REG_FLASH_CBABTOP3_ERR_POS                                     RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_CBABTOP3_ERR_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_CBABTOP3_VLD (RH) */
#define RBA_REG_FLASH_CBABTOP3_VLD_POS                                     RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_CBABTOP3_VLD_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_CBABTOP3_CLR (W) */
#define RBA_REG_FLASH_CBABTOP3_CLR_POS                                     RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_CBABTOP3_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABCFG0_SEL (RW) */
#define RBA_REG_FLASH_UBABCFG0_SEL_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_UBABCFG0_SEL_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_UBABCFG0_CLR (W) */
#define RBA_REG_FLASH_UBABCFG0_CLR_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_UBABCFG0_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABCFG0_DIS (RW) */
#define RBA_REG_FLASH_UBABCFG0_DIS_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_UBABCFG0_DIS_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABSTAT0_VLD0 (RH) */
#define RBA_REG_FLASH_UBABSTAT0_VLD0_POS                                   RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_UBABSTAT0_VLD0_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABTOP0_ADDR (RH) */
#define RBA_REG_FLASH_UBABTOP0_ADDR_POS                                    RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_UBABTOP0_ADDR_LEN                                    RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH_UBABTOP0_ERR (RH) */
#define RBA_REG_FLASH_UBABTOP0_ERR_POS                                     RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_UBABTOP0_ERR_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_UBABTOP0_VLD (RH) */
#define RBA_REG_FLASH_UBABTOP0_VLD_POS                                     RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_UBABTOP0_VLD_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABTOP0_CLR (W) */
#define RBA_REG_FLASH_UBABTOP0_CLR_POS                                     RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_UBABTOP0_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABCFG1_SEL (RW) */
#define RBA_REG_FLASH_UBABCFG1_SEL_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_UBABCFG1_SEL_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_UBABCFG1_CLR (W) */
#define RBA_REG_FLASH_UBABCFG1_CLR_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_UBABCFG1_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABCFG1_DIS (RW) */
#define RBA_REG_FLASH_UBABCFG1_DIS_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_UBABCFG1_DIS_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABSTAT1_VLD0 (RH) */
#define RBA_REG_FLASH_UBABSTAT1_VLD0_POS                                   RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_UBABSTAT1_VLD0_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABTOP1_ADDR (RH) */
#define RBA_REG_FLASH_UBABTOP1_ADDR_POS                                    RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_UBABTOP1_ADDR_LEN                                    RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH_UBABTOP1_ERR (RH) */
#define RBA_REG_FLASH_UBABTOP1_ERR_POS                                     RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_UBABTOP1_ERR_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_UBABTOP1_VLD (RH) */
#define RBA_REG_FLASH_UBABTOP1_VLD_POS                                     RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_UBABTOP1_VLD_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABTOP1_CLR (W) */
#define RBA_REG_FLASH_UBABTOP1_CLR_POS                                     RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_UBABTOP1_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABCFG2_SEL (RW) */
#define RBA_REG_FLASH_UBABCFG2_SEL_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_UBABCFG2_SEL_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_UBABCFG2_CLR (W) */
#define RBA_REG_FLASH_UBABCFG2_CLR_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_UBABCFG2_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABCFG2_DIS (RW) */
#define RBA_REG_FLASH_UBABCFG2_DIS_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_UBABCFG2_DIS_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABSTAT2_VLD0 (RH) */
#define RBA_REG_FLASH_UBABSTAT2_VLD0_POS                                   RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_UBABSTAT2_VLD0_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABTOP2_ADDR (RH) */
#define RBA_REG_FLASH_UBABTOP2_ADDR_POS                                    RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_UBABTOP2_ADDR_LEN                                    RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH_UBABTOP2_ERR (RH) */
#define RBA_REG_FLASH_UBABTOP2_ERR_POS                                     RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_UBABTOP2_ERR_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_UBABTOP2_VLD (RH) */
#define RBA_REG_FLASH_UBABTOP2_VLD_POS                                     RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_UBABTOP2_VLD_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABTOP2_CLR (W) */
#define RBA_REG_FLASH_UBABTOP2_CLR_POS                                     RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_UBABTOP2_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABCFG3_SEL (RW) */
#define RBA_REG_FLASH_UBABCFG3_SEL_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_UBABCFG3_SEL_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_UBABCFG3_CLR (W) */
#define RBA_REG_FLASH_UBABCFG3_CLR_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_UBABCFG3_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABCFG3_DIS (RW) */
#define RBA_REG_FLASH_UBABCFG3_DIS_POS                                     RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_UBABCFG3_DIS_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABSTAT3_VLD0 (RH) */
#define RBA_REG_FLASH_UBABSTAT3_VLD0_POS                                   RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_UBABSTAT3_VLD0_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABTOP3_ADDR (RH) */
#define RBA_REG_FLASH_UBABTOP3_ADDR_POS                                    RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_UBABTOP3_ADDR_LEN                                    RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH_UBABTOP3_ERR (RH) */
#define RBA_REG_FLASH_UBABTOP3_ERR_POS                                     RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_UBABTOP3_ERR_LEN                                     RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH_UBABTOP3_VLD (RH) */
#define RBA_REG_FLASH_UBABTOP3_VLD_POS                                     RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_UBABTOP3_VLD_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_UBABTOP3_CLR (W) */
#define RBA_REG_FLASH_UBABTOP3_CLR_POS                                     RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_UBABTOP3_CLR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_RRCT_STRT (RWH) */
#define RBA_REG_FLASH_RRCT_STRT_POS                                        RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RRCT_STRT_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_RRCT_STP (W) */
#define RBA_REG_FLASH_RRCT_STP_POS                                         RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_RRCT_STP_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_RRCT_BUSY (RH) */
#define RBA_REG_FLASH_RRCT_BUSY_POS                                        RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_RRCT_BUSY_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_RRCT_DONE (RH) */
#define RBA_REG_FLASH_RRCT_DONE_POS                                        RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_RRCT_DONE_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_RRCT_ERR (RH) */
#define RBA_REG_FLASH_RRCT_ERR_POS                                         RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_RRCT_ERR_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_RRCT_EOBM (RW) */
#define RBA_REG_FLASH_RRCT_EOBM_POS                                        RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_RRCT_EOBM_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_RRCT_CNT (RWH) */
#define RBA_REG_FLASH_RRCT_CNT_POS                                         RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_RRCT_CNT_LEN                                         RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH_RRDx_DATA (RH) */
#define RBA_REG_FLASH_RRDx_DATA_POS                                        RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_RRDx_DATA_LEN                                        RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH_RRAD_ADD (RWH) */
#define RBA_REG_FLASH_RRAD_ADD_POS                                         RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_RRAD_ADD_LEN                                         RBA_REG_FLASH_UL(29)

/* RBA_REG_FLASH_HSMFSR_D1BUSY (RH) */
#define RBA_REG_FLASH_HSMFSR_D1BUSY_POS                                    RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_HSMFSR_D1BUSY_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMFSR_PROG (RWH) */
#define RBA_REG_FLASH_HSMFSR_PROG_POS                                      RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_HSMFSR_PROG_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMFSR_ERASE (RWH) */
#define RBA_REG_FLASH_HSMFSR_ERASE_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_HSMFSR_ERASE_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMFSR_DFPAGE (RH) */
#define RBA_REG_FLASH_HSMFSR_DFPAGE_POS                                    RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_HSMFSR_DFPAGE_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMFSR_OPER (RWH) */
#define RBA_REG_FLASH_HSMFSR_OPER_POS                                      RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_HSMFSR_OPER_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMFSR_SQER (RWH) */
#define RBA_REG_FLASH_HSMFSR_SQER_POS                                      RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_HSMFSR_SQER_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMFSR_PVER (RWH) */
#define RBA_REG_FLASH_HSMFSR_PVER_POS                                      RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_HSMFSR_PVER_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMFSR_EVER (RWH) */
#define RBA_REG_FLASH_HSMFSR_EVER_POS                                      RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_HSMFSR_EVER_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMFSR_SPND (RWH) */
#define RBA_REG_FLASH_HSMFSR_SPND_POS                                      RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_HSMFSR_SPND_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMFCON_LCKHSMUCB (RWH) */
#define RBA_REG_FLASH_HSMFCON_LCKHSMUCB_POS                                RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_HSMFCON_LCKHSMUCB_LEN                                RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH_HSMFCON_VOPERM (RW) */
#define RBA_REG_FLASH_HSMFCON_VOPERM_POS                                   RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_HSMFCON_VOPERM_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMFCON_SQERM (RW) */
#define RBA_REG_FLASH_HSMFCON_SQERM_POS                                    RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_HSMFCON_SQERM_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMFCON_EOBM (RW) */
#define RBA_REG_FLASH_HSMFCON_EOBM_POS                                     RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_HSMFCON_EOBM_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMMARD_SELD1 (RW) */
#define RBA_REG_FLASH_HSMMARD_SELD1_POS                                    RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_HSMMARD_SELD1_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMMARD_SPND (RWH) */
#define RBA_REG_FLASH_HSMMARD_SPND_POS                                     RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_HSMMARD_SPND_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMMARD_SPNDERR (RWH) */
#define RBA_REG_FLASH_HSMMARD_SPNDERR_POS                                  RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_HSMMARD_SPNDERR_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMRRCT_STRT (RWH) */
#define RBA_REG_FLASH_HSMRRCT_STRT_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_HSMRRCT_STRT_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMRRCT_STP (W) */
#define RBA_REG_FLASH_HSMRRCT_STP_POS                                      RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_HSMRRCT_STP_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMRRCT_BUSY (RH) */
#define RBA_REG_FLASH_HSMRRCT_BUSY_POS                                     RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_HSMRRCT_BUSY_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMRRCT_DONE (RH) */
#define RBA_REG_FLASH_HSMRRCT_DONE_POS                                     RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_HSMRRCT_DONE_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMRRCT_ERR (RH) */
#define RBA_REG_FLASH_HSMRRCT_ERR_POS                                      RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_HSMRRCT_ERR_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMRRCT_EOBM (RW) */
#define RBA_REG_FLASH_HSMRRCT_EOBM_POS                                     RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_HSMRRCT_EOBM_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_HSMRRCT_CNT (RWH) */
#define RBA_REG_FLASH_HSMRRCT_CNT_POS                                      RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_HSMRRCT_CNT_LEN                                      RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH_HSMRRD0_DATA (RH) */
#define RBA_REG_FLASH_HSMRRD0_DATA_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_HSMRRD0_DATA_LEN                                     RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH_HSMRRD1_DATA (RH) */
#define RBA_REG_FLASH_HSMRRD1_DATA_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_HSMRRD1_DATA_LEN                                     RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH_HSMRRAD_ADD (RWH) */
#define RBA_REG_FLASH_HSMRRAD_ADD_POS                                      RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_HSMRRAD_ADD_LEN                                      RBA_REG_FLASH_UL(29)

/* RBA_REG_FLASH_ACCEN1_RES (R) */
#define RBA_REG_FLASH_ACCEN1_RES_POS                                       RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_ACCEN1_RES_LEN                                       RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH_ACCEN0_EN0 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN0_POS                                       RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH_ACCEN0_EN0_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN1 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN1_POS                                       RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH_ACCEN0_EN1_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN2 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN2_POS                                       RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH_ACCEN0_EN2_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN3 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN3_POS                                       RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH_ACCEN0_EN3_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN4 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN4_POS                                       RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH_ACCEN0_EN4_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN5 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN5_POS                                       RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH_ACCEN0_EN5_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN6 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN6_POS                                       RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH_ACCEN0_EN6_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN7 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN7_POS                                       RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH_ACCEN0_EN7_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN8 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN8_POS                                       RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH_ACCEN0_EN8_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN9 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN9_POS                                       RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH_ACCEN0_EN9_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN10 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN10_POS                                      RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH_ACCEN0_EN10_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN11 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN11_POS                                      RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH_ACCEN0_EN11_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN12 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN12_POS                                      RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH_ACCEN0_EN12_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN13 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN13_POS                                      RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH_ACCEN0_EN13_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN14 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN14_POS                                      RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH_ACCEN0_EN14_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN15 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN15_POS                                      RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH_ACCEN0_EN15_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN16 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN16_POS                                      RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH_ACCEN0_EN16_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN17 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN17_POS                                      RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH_ACCEN0_EN17_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN18 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN18_POS                                      RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH_ACCEN0_EN18_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN19 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN19_POS                                      RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH_ACCEN0_EN19_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN20 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN20_POS                                      RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH_ACCEN0_EN20_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN21 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN21_POS                                      RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH_ACCEN0_EN21_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN22 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN22_POS                                      RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH_ACCEN0_EN22_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN23 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN23_POS                                      RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH_ACCEN0_EN23_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN24 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN24_POS                                      RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH_ACCEN0_EN24_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN25 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN25_POS                                      RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH_ACCEN0_EN25_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN26 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN26_POS                                      RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH_ACCEN0_EN26_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN27 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN27_POS                                      RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH_ACCEN0_EN27_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN28 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN28_POS                                      RBA_REG_FLASH_UL(28)
#define RBA_REG_FLASH_ACCEN0_EN28_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN29 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN29_POS                                      RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH_ACCEN0_EN29_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN30 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN30_POS                                      RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH_ACCEN0_EN30_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH_ACCEN0_EN31 (RW) */
#define RBA_REG_FLASH_ACCEN0_EN31_POS                                      RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH_ACCEN0_EN31_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_COMMx_STATUS (RH) */
#define RBA_REG_FLASH0_COMMx_STATUS_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_COMMx_STATUS_LEN                                    RBA_REG_FLASH_UL(8)

/* RBA_REG_FLASH0_COMMx_DATA (RWH) */
#define RBA_REG_FLASH0_COMMx_DATA_POS                                      RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_COMMx_DATA_LEN                                      RBA_REG_FLASH_UL(8)

/* RBA_REG_FLASH0_ID_MOD_REV (R) */
#define RBA_REG_FLASH0_ID_MODREV_POS                                       RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_ID_MODREV_LEN                                       RBA_REG_FLASH_UL(8)

/* RBA_REG_FLASH0_ID_MOD_TYPE (R) */
#define RBA_REG_FLASH0_ID_MODTYPE_POS                                      RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_ID_MODTYPE_LEN                                      RBA_REG_FLASH_UL(8)

/* RBA_REG_FLASH0_ID_MOD_NUMBER (R) */
#define RBA_REG_FLASH0_ID_MODNUMBER_POS                                    RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_ID_MODNUMBER_LEN                                    RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH0_FSR_FABUSY (RH) */
#define RBA_REG_FLASH0_FSR_FABUSY_POS                                      RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_FSR_FABUSY_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_D0BUSY (RH) */
#define RBA_REG_FLASH0_FSR_D0BUSY_POS                                      RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_FSR_D0BUSY_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_D1BUSY (RH) */
#define RBA_REG_FLASH0_FSR_D1BUSY_POS                                      RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_FSR_D1BUSY_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_P0BUSY (RH) */
#define RBA_REG_FLASH0_FSR_P0BUSY_POS                                      RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_FSR_P0BUSY_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_P1BUSY (RH) */
#define RBA_REG_FLASH0_FSR_P1BUSY_POS                                      RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_FSR_P1BUSY_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_P2BUSY (RH) */
#define RBA_REG_FLASH0_FSR_P2BUSY_POS                                      RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_FSR_P2BUSY_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_P3BUSY (RH) */
#define RBA_REG_FLASH0_FSR_P3BUSY_POS                                      RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_FSR_P3BUSY_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_PROG (RWH) */
#define RBA_REG_FLASH0_FSR_PROG_POS                                        RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_FSR_PROG_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_ERASE (RWH) */
#define RBA_REG_FLASH0_FSR_ERASE_POS                                       RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_FSR_ERASE_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_PFPAGE (RH) */
#define RBA_REG_FLASH0_FSR_PFPAGE_POS                                      RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_FSR_PFPAGE_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_DFPAGE (RH) */
#define RBA_REG_FLASH0_FSR_DFPAGE_POS                                      RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_FSR_DFPAGE_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_OPER (RWH) */
#define RBA_REG_FLASH0_FSR_OPER_POS                                        RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_FSR_OPER_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_SQER (RWH) */
#define RBA_REG_FLASH0_FSR_SQER_POS                                        RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_FSR_SQER_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_PROER (RWH) */
#define RBA_REG_FLASH0_FSR_PROER_POS                                       RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_FSR_PROER_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_PFSBER (RWH) */
#define RBA_REG_FLASH0_FSR_PFSBER_POS                                      RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_FSR_PFSBER_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_PFDBER (RWH) */
#define RBA_REG_FLASH0_FSR_PFDBER_POS                                      RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_FSR_PFDBER_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_PFMBER (RWH) */
#define RBA_REG_FLASH0_FSR_PFMBER_POS                                      RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_FSR_PFMBER_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_RES17 (RWH) */
#define RBA_REG_FLASH0_FSR_RES17_POS                                       RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_FSR_RES17_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_DFSBER (RWH) */
#define RBA_REG_FLASH0_FSR_DFSBER_POS                                      RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_FSR_DFSBER_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_DFDBER (RWH) */
#define RBA_REG_FLASH0_FSR_DFDBER_POS                                      RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_FSR_DFDBER_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_DFTBER (RWH) */
#define RBA_REG_FLASH0_FSR_DFTBER_POS                                      RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_FSR_DFTBER_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_DFMBER (RWH) */
#define RBA_REG_FLASH0_FSR_DFMBER_POS                                      RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_FSR_DFMBER_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_SRIADDERR (RWH) */
#define RBA_REG_FLASH0_FSR_SRIADDERR_POS                                   RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_FSR_SRIADDERR_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_RES (RWH) */
#define RBA_REG_FLASH0_FSR_RES_POS                                         RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_FSR_RES_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_PVER (RWH) */
#define RBA_REG_FLASH0_FSR_PVER_POS                                        RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_FSR_PVER_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_EVER (RWH) */
#define RBA_REG_FLASH0_FSR_EVER_POS                                        RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_FSR_EVER_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_SPND (RWH) */
#define RBA_REG_FLASH0_FSR_SPND_POS                                        RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_FSR_SPND_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_SLM (RH) */
#define RBA_REG_FLASH0_FSR_SLM_POS                                         RBA_REG_FLASH_UL(28)
#define RBA_REG_FLASH0_FSR_SLM_LEN                                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FSR_ORIER (RH) */
#define RBA_REG_FLASH0_FSR_ORIER_POS                                       RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_FSR_ORIER_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FCON_WSPFLASH (RW) */
#define RBA_REG_FLASH0_FCON_WSPFLASH_POS                                   RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_FCON_WSPFLASH_LEN                                   RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH0_FCON_WSECPF (RW) */
#define RBA_REG_FLASH0_FCON_WSECPF_POS                                     RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_FCON_WSECPF_LEN                                     RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_FCON_WSDFLASH (RW) */
#define RBA_REG_FLASH0_FCON_WSDFLASH_POS                                   RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_FCON_WSDFLASH_LEN                                   RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_FCON_WSECDF (RW) */
#define RBA_REG_FLASH0_FCON_WSECDF_POS                                     RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_FCON_WSECDF_LEN                                     RBA_REG_FLASH_UL(3)

/* RBA_REG_FLASH0_FCON_IDLE (RW) */
#define RBA_REG_FLASH0_FCON_IDLE_POS                                       RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_FCON_IDLE_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FCON_ESLDIS (RW) */
#define RBA_REG_FLASH0_FCON_ESLDIS_POS                                     RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_FCON_ESLDIS_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FCON_SLEEP (RW) */
#define RBA_REG_FLASH0_FCON_SLEEP_POS                                      RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_FCON_SLEEP_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FCON_NSAFECC (RW) */
#define RBA_REG_FLASH0_FCON_NSAFECC_POS                                    RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_FCON_NSAFECC_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FCON_STALL (RW) */
#define RBA_REG_FLASH0_FCON_STALL_POS                                      RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_FCON_STALL_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FCON_RES21 (RH) */
#define RBA_REG_FLASH0_FCON_RES21_POS                                      RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_FCON_RES21_LEN                                      RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_FCON_RES23 (RH) */
#define RBA_REG_FLASH0_FCON_RES23_POS                                      RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_FCON_RES23_LEN                                      RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_FCON_VOPERM (RW) */
#define RBA_REG_FLASH0_FCON_VOPERM_POS                                     RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_FCON_VOPERM_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FCON_SQERM (RW) */
#define RBA_REG_FLASH0_FCON_SQERM_POS                                      RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_FCON_SQERM_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FCON_PROERM (RW) */
#define RBA_REG_FLASH0_FCON_PROERM_POS                                     RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_FCON_PROERM_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FCON_PR5V (RW) */
#define RBA_REG_FLASH0_FCON_PR5V_POS                                       RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_FCON_PR5V_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FCON_EOBM (RW) */
#define RBA_REG_FLASH0_FCON_EOBM_POS                                       RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_FCON_EOBM_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_PROINP (RH) */
#define RBA_REG_FLASH0_FPRO_PROINP_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_FPRO_PROINP_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_PRODISP (RH) */
#define RBA_REG_FLASH0_FPRO_PRODISP_POS                                    RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_FPRO_PRODISP_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_PROIND (RH) */
#define RBA_REG_FLASH0_FPRO_PROIND_POS                                     RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_FPRO_PROIND_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_PRODISD (RH) */
#define RBA_REG_FLASH0_FPRO_PRODISD_POS                                    RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_FPRO_PRODISD_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_PROINHSMCOTP (RH) */
#define RBA_REG_FLASH0_FPRO_PROINHSMCOTP_POS                               RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_FPRO_PROINHSMCOTP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_RES5 (RH) */
#define RBA_REG_FLASH0_FPRO_RES5_POS                                       RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_FPRO_RES5_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_PROINOTP (RH) */
#define RBA_REG_FLASH0_FPRO_PROINOTP_POS                                   RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_FPRO_PROINOTP_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_RES7 (RH) */
#define RBA_REG_FLASH0_FPRO_RES7_POS                                       RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_FPRO_RES7_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_PROINDBG (RH) */
#define RBA_REG_FLASH0_FPRO_PROINDBG_POS                                   RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_FPRO_PROINDBG_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_PRODISDBG (RH) */
#define RBA_REG_FLASH0_FPRO_PRODISDBG_POS                                  RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_FPRO_PRODISDBG_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_PROINHSM (RH) */
#define RBA_REG_FLASH0_FPRO_PROINHSM_POS                                   RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_FPRO_PROINHSM_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_DCFP (RWH) */
#define RBA_REG_FLASH0_FPRO_DCFP_POS                                       RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_FPRO_DCFP_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_DDFP (RWH) */
#define RBA_REG_FLASH0_FPRO_DDFP_POS                                       RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_FPRO_DDFP_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_DDFPX (RWH) */
#define RBA_REG_FLASH0_FPRO_DDFPX_POS                                      RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_FPRO_DDFPX_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_DDFD (RWH) */
#define RBA_REG_FLASH0_FPRO_DDFD_POS                                       RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_FPRO_DDFD_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_FPRO_ENPE (RW) */
#define RBA_REG_FLASH0_FPRO_ENPE_POS                                       RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_FPRO_ENPE_LEN                                       RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONP0_S0L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S0L_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONP0_S0L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S1L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S1L_POS                                    RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONP0_S1L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S2L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S2L_POS                                    RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONP0_S2L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S3L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S3L_POS                                    RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONP0_S3L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S4L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S4L_POS                                    RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONP0_S4L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S5L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S5L_POS                                    RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONP0_S5L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S6L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S6L_POS                                    RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONP0_S6L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S7L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S7L_POS                                    RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONP0_S7L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S8L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S8L_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCONP0_S8L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S9L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S9L_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONP0_S9L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S10L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S10L_POS                                   RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_PROCONP0_S10L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S11L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S11L_POS                                   RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONP0_S11L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S12L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S12L_POS                                   RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCONP0_S12L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S13L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S13L_POS                                   RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONP0_S13L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S14L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S14L_POS                                   RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONP0_S14L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S15L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S15L_POS                                   RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCONP0_S15L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S16L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S16L_POS                                   RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONP0_S16L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S17L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S17L_POS                                   RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONP0_S17L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S18L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S18L_POS                                   RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_PROCONP0_S18L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S19L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S19L_POS                                   RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_PROCONP0_S19L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S20L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S20L_POS                                   RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_PROCONP0_S20L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S21L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S21L_POS                                   RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_PROCONP0_S21L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S22L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S22L_POS                                   RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_PROCONP0_S22L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S23L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S23L_POS                                   RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_PROCONP0_S23L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S24L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S24L_POS                                   RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_PROCONP0_S24L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S25L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S25L_POS                                   RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_PROCONP0_S25L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_S26L (RH) */
#define RBA_REG_FLASH0_PROCONP0_S26L_POS                                   RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_PROCONP0_S26L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP0_RES (RH) */
#define RBA_REG_FLASH0_PROCONP0_RES_POS                                    RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_PROCONP0_RES_LEN                                    RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH0_PROCONP0_RPRO (RH) */
#define RBA_REG_FLASH0_PROCONP0_RPRO_POS                                   RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCONP0_RPRO_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S0L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S0L_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONP1_S0L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S1L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S1L_POS                                    RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONP1_S1L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S2L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S2L_POS                                    RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONP1_S2L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S3L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S3L_POS                                    RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONP1_S3L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S4L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S4L_POS                                    RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONP1_S4L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S5L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S5L_POS                                    RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONP1_S5L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S6L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S6L_POS                                    RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONP1_S6L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S7L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S7L_POS                                    RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONP1_S7L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S8L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S8L_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCONP1_S8L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S9L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S9L_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONP1_S9L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S10L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S10L_POS                                   RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_PROCONP1_S10L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S11L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S11L_POS                                   RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONP1_S11L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S12L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S12L_POS                                   RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCONP1_S12L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S13L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S13L_POS                                   RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONP1_S13L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S14L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S14L_POS                                   RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONP1_S14L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S15L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S15L_POS                                   RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCONP1_S15L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S16L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S16L_POS                                   RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONP1_S16L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S17L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S17L_POS                                   RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONP1_S17L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S18L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S18L_POS                                   RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_PROCONP1_S18L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S19L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S19L_POS                                   RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_PROCONP1_S19L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S20L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S20L_POS                                   RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_PROCONP1_S20L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S21L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S21L_POS                                   RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_PROCONP1_S21L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S22L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S22L_POS                                   RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_PROCONP1_S22L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S23L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S23L_POS                                   RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_PROCONP1_S23L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S24L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S24L_POS                                   RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_PROCONP1_S24L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S25L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S25L_POS                                   RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_PROCONP1_S25L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_S26L (RH) */
#define RBA_REG_FLASH0_PROCONP1_S26L_POS                                   RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_PROCONP1_S26L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP1_RES (RH) */
#define RBA_REG_FLASH0_PROCONP1_RES_POS                                    RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_PROCONP1_RES_LEN                                    RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH0_PROCONP1_RPRO (RH) */
#define RBA_REG_FLASH0_PROCONP1_RPRO_POS                                   RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCONP1_RPRO_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S0L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S0L_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONP2_S0L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S1L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S1L_POS                                    RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONP2_S1L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S2L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S2L_POS                                    RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONP2_S2L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S3L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S3L_POS                                    RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONP2_S3L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S4L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S4L_POS                                    RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONP2_S4L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S5L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S5L_POS                                    RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONP2_S5L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S6L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S6L_POS                                    RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONP2_S6L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S7L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S7L_POS                                    RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONP2_S7L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S8L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S8L_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCONP2_S8L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S9L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S9L_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONP2_S9L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S10L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S10L_POS                                   RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_PROCONP2_S10L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S11L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S11L_POS                                   RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONP2_S11L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S12L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S12L_POS                                   RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCONP2_S12L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S13L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S13L_POS                                   RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONP2_S13L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S14L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S14L_POS                                   RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONP2_S14L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S15L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S15L_POS                                   RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCONP2_S15L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S16L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S16L_POS                                   RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONP2_S16L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S17L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S17L_POS                                   RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONP2_S17L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S18L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S18L_POS                                   RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_PROCONP2_S18L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S19L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S19L_POS                                   RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_PROCONP2_S19L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S20L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S20L_POS                                   RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_PROCONP2_S20L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S21L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S21L_POS                                   RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_PROCONP2_S21L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S22L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S22L_POS                                   RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_PROCONP2_S22L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S23L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S23L_POS                                   RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_PROCONP2_S23L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S24L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S24L_POS                                   RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_PROCONP2_S24L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S25L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S25L_POS                                   RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_PROCONP2_S25L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_S26L (RH) */
#define RBA_REG_FLASH0_PROCONP2_S26L_POS                                   RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_PROCONP2_S26L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP2_RES (RH) */
#define RBA_REG_FLASH0_PROCONP2_RES_POS                                    RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_PROCONP2_RES_LEN                                    RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH0_PROCONP2_RPRO (RH) */
#define RBA_REG_FLASH0_PROCONP2_RPRO_POS                                   RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCONP2_RPRO_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S0L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S0L_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONP3_S0L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S1L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S1L_POS                                    RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONP3_S1L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S2L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S2L_POS                                    RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONP3_S2L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S3L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S3L_POS                                    RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONP3_S3L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S4L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S4L_POS                                    RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONP3_S4L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S5L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S5L_POS                                    RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONP3_S5L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S6L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S6L_POS                                    RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONP3_S6L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S7L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S7L_POS                                    RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONP3_S7L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S8L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S8L_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCONP3_S8L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S9L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S9L_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONP3_S9L_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S10L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S10L_POS                                   RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_PROCONP3_S10L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S11L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S11L_POS                                   RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONP3_S11L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S12L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S12L_POS                                   RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCONP3_S12L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S13L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S13L_POS                                   RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONP3_S13L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S14L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S14L_POS                                   RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONP3_S14L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S15L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S15L_POS                                   RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCONP3_S15L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S16L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S16L_POS                                   RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONP3_S16L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S17L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S17L_POS                                   RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONP3_S17L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S18L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S18L_POS                                   RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_PROCONP3_S18L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S19L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S19L_POS                                   RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_PROCONP3_S19L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S20L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S20L_POS                                   RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_PROCONP3_S20L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S21L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S21L_POS                                   RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_PROCONP3_S21L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S22L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S22L_POS                                   RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_PROCONP3_S22L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S23L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S23L_POS                                   RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_PROCONP3_S23L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S24L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S24L_POS                                   RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_PROCONP3_S24L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S25L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S25L_POS                                   RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_PROCONP3_S25L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_S26L (RH) */
#define RBA_REG_FLASH0_PROCONP3_S26L_POS                                   RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_PROCONP3_S26L_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONP3_RES (RH) */
#define RBA_REG_FLASH0_PROCONP3_RES_POS                                    RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_PROCONP3_RES_LEN                                    RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH0_PROCONP3_RPRO (RH) */
#define RBA_REG_FLASH0_PROCONP3_RPRO_POS                                   RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCONP3_RPRO_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCOND_L (RH) */
#define RBA_REG_FLASH0_PROCOND_L_POS                                       RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCOND_L_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCOND_NSAFECC (RH) */
#define RBA_REG_FLASH0_PROCOND_NSAFECC_POS                                 RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCOND_NSAFECC_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCOND_RAMIN (RH) */
#define RBA_REG_FLASH0_PROCOND_RAMIN_POS                                   RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCOND_RAMIN_LEN                                   RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCOND_RAMINSEL (RH) */
#define RBA_REG_FLASH0_PROCOND_RAMINSEL_POS                                RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCOND_RAMINSEL_LEN                                RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH0_PROCOND_OSCCFG (RH) */
#define RBA_REG_FLASH0_PROCOND_OSCCFG_POS                                  RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCOND_OSCCFG_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCOND_MODE (RH) */
#define RBA_REG_FLASH0_PROCOND_MODE_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCOND_MODE_LEN                                    RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCOND_APREN (RH) */
#define RBA_REG_FLASH0_PROCOND_APREN_POS                                   RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCOND_APREN_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCOND_CAP0EN (RH) */
#define RBA_REG_FLASH0_PROCOND_CAP0EN_POS                                  RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCOND_CAP0EN_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCOND_CAP1EN (RH) */
#define RBA_REG_FLASH0_PROCOND_CAP1EN_POS                                  RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCOND_CAP1EN_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCOND_CAP2EN (RH) */
#define RBA_REG_FLASH0_PROCOND_CAP2EN_POS                                  RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCOND_CAP2EN_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCOND_CAP3EN (RH) */
#define RBA_REG_FLASH0_PROCOND_CAP3EN_POS                                  RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCOND_CAP3EN_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCOND_ESR0CNT (RH) */
#define RBA_REG_FLASH0_PROCOND_ESR0CNT_POS                                 RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCOND_ESR0CNT_LEN                                 RBA_REG_FLASH_UL(12)

/* RBA_REG_FLASH0_PROCOND_RES29 (RH) */
#define RBA_REG_FLASH0_PROCOND_RES29_POS                                   RBA_REG_FLASH_UL(28)
#define RBA_REG_FLASH0_PROCOND_RES29_LEN                                   RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCOND_RES30 (RH) */
#define RBA_REG_FLASH0_PROCOND_RES30_POS                                   RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_PROCOND_RES30_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCOND_RPRO (RH) */
#define RBA_REG_FLASH0_PROCOND_RPRO_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCOND_RPRO_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSMCOTP_HSMBOOTEN (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSMBOOTEN_POS                         RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSMBOOTEN_LEN                         RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSMCOTP_SSWWAIT (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_SSWWAIT_POS                           RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONHSMCOTP_SSWWAIT_LEN                           RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSMCOTP_HSMDX (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSMDX_POS                             RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSMDX_LEN                             RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSMCOTP_HSM6X (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSM6X_POS                             RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSM6X_LEN                             RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSMCOTP_HSM16X (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSM16X_POS                            RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSM16X_LEN                            RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSMCOTP_HSM17X (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSM17X_POS                            RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSM17X_LEN                            RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSMCOTP_S6ROM (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_S6ROM_POS                             RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONHSMCOTP_S6ROM_LEN                             RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSMCOTP_HSMENPINS (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSMENPINS_POS                         RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSMENPINS_LEN                         RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONHSMCOTP_HSMENRES (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSMENRES_POS                          RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONHSMCOTP_HSMENRES_LEN                          RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONHSMCOTP_DESTDBG (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_DESTDBG_POS                           RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONHSMCOTP_DESTDBG_LEN                           RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONHSMCOTP_BLKFLAN (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_BLKFLAN_POS                           RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONHSMCOTP_BLKFLAN_LEN                           RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSMCOTP_RES (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_RES_POS                               RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONHSMCOTP_RES_LEN                               RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONHSMCOTP_S16ROM (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_S16ROM_POS                            RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONHSMCOTP_S16ROM_LEN                            RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSMCOTP_S17ROM (RH) */
#define RBA_REG_FLASH0_PROCONHSMCOTP_S17ROM_POS                            RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONHSMCOTP_S17ROM_LEN                            RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S0ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S0ROM_POS                                RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONOTP0_S0ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S1ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S1ROM_POS                                RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONOTP0_S1ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S2ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S2ROM_POS                                RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONOTP0_S2ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S3ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S3ROM_POS                                RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONOTP0_S3ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S4ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S4ROM_POS                                RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONOTP0_S4ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S5ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S5ROM_POS                                RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONOTP0_S5ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S6ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S6ROM_POS                                RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONOTP0_S6ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S7ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S7ROM_POS                                RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONOTP0_S7ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S8ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S8ROM_POS                                RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCONOTP0_S8ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S9ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S9ROM_POS                                RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONOTP0_S9ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S10ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S10ROM_POS                               RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_PROCONOTP0_S10ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S11ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S11ROM_POS                               RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONOTP0_S11ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S12ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S12ROM_POS                               RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCONOTP0_S12ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S13ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S13ROM_POS                               RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONOTP0_S13ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S14ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S14ROM_POS                               RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONOTP0_S14ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S15ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S15ROM_POS                               RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCONOTP0_S15ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S16ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S16ROM_POS                               RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONOTP0_S16ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S17ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S17ROM_POS                               RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONOTP0_S17ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S18ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S18ROM_POS                               RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_PROCONOTP0_S18ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S19ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S19ROM_POS                               RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_PROCONOTP0_S19ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S20ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S20ROM_POS                               RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_PROCONOTP0_S20ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S21ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S21ROM_POS                               RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_PROCONOTP0_S21ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S22ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S22ROM_POS                               RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_PROCONOTP0_S22ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S23ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S23ROM_POS                               RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_PROCONOTP0_S23ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S24ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S24ROM_POS                               RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_PROCONOTP0_S24ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S25ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S25ROM_POS                               RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_PROCONOTP0_S25ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_S26ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_S26ROM_POS                               RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_PROCONOTP0_S26ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP0_RES (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_RES_POS                                  RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_PROCONOTP0_RES_LEN                                  RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONOTP0_BML (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_BML_POS                                  RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH0_PROCONOTP0_BML_LEN                                  RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONOTP0_TP (RH) */
#define RBA_REG_FLASH0_PROCONOTP0_TP_POS                                   RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCONOTP0_TP_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S0ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S0ROM_POS                                RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONOTP1_S0ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S1ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S1ROM_POS                                RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONOTP1_S1ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S2ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S2ROM_POS                                RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONOTP1_S2ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S3ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S3ROM_POS                                RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONOTP1_S3ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S4ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S4ROM_POS                                RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONOTP1_S4ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S5ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S5ROM_POS                                RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONOTP1_S5ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S6ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S6ROM_POS                                RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONOTP1_S6ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S7ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S7ROM_POS                                RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONOTP1_S7ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S8ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S8ROM_POS                                RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCONOTP1_S8ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S9ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S9ROM_POS                                RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONOTP1_S9ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S10ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S10ROM_POS                               RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_PROCONOTP1_S10ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S11ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S11ROM_POS                               RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONOTP1_S11ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S12ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S12ROM_POS                               RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCONOTP1_S12ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S13ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S13ROM_POS                               RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONOTP1_S13ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S14ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S14ROM_POS                               RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONOTP1_S14ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S15ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S15ROM_POS                               RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCONOTP1_S15ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S16ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S16ROM_POS                               RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONOTP1_S16ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S17ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S17ROM_POS                               RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONOTP1_S17ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S18ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S18ROM_POS                               RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_PROCONOTP1_S18ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S19ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S19ROM_POS                               RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_PROCONOTP1_S19ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S20ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S20ROM_POS                               RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_PROCONOTP1_S20ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S21ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S21ROM_POS                               RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_PROCONOTP1_S21ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S22ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S22ROM_POS                               RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_PROCONOTP1_S22ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S23ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S23ROM_POS                               RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_PROCONOTP1_S23ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S24ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S24ROM_POS                               RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_PROCONOTP1_S24ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S25ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S25ROM_POS                               RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_PROCONOTP1_S25ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_S26ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_S26ROM_POS                               RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_PROCONOTP1_S26ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP1_RES (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_RES_POS                                  RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_PROCONOTP1_RES_LEN                                  RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONOTP1_BML (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_BML_POS                                  RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH0_PROCONOTP1_BML_LEN                                  RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONOTP1_TP (RH) */
#define RBA_REG_FLASH0_PROCONOTP1_TP_POS                                   RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCONOTP1_TP_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S0ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S0ROM_POS                                RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONOTP2_S0ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S1ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S1ROM_POS                                RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONOTP2_S1ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S2ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S2ROM_POS                                RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONOTP2_S2ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S3ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S3ROM_POS                                RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONOTP2_S3ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S4ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S4ROM_POS                                RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONOTP2_S4ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S5ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S5ROM_POS                                RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONOTP2_S5ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S6ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S6ROM_POS                                RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONOTP2_S6ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S7ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S7ROM_POS                                RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONOTP2_S7ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S8ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S8ROM_POS                                RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCONOTP2_S8ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S9ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S9ROM_POS                                RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONOTP2_S9ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S10ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S10ROM_POS                               RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_PROCONOTP2_S10ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S11ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S11ROM_POS                               RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONOTP2_S11ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S12ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S12ROM_POS                               RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCONOTP2_S12ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S13ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S13ROM_POS                               RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONOTP2_S13ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S14ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S14ROM_POS                               RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONOTP2_S14ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S15ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S15ROM_POS                               RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCONOTP2_S15ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S16ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S16ROM_POS                               RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONOTP2_S16ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S17ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S17ROM_POS                               RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONOTP2_S17ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S18ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S18ROM_POS                               RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_PROCONOTP2_S18ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S19ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S19ROM_POS                               RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_PROCONOTP2_S19ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S20ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S20ROM_POS                               RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_PROCONOTP2_S20ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S21ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S21ROM_POS                               RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_PROCONOTP2_S21ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S22ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S22ROM_POS                               RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_PROCONOTP2_S22ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S23ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S23ROM_POS                               RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_PROCONOTP2_S23ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S24ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S24ROM_POS                               RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_PROCONOTP2_S24ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S25ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S25ROM_POS                               RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_PROCONOTP2_S25ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_S26ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_S26ROM_POS                               RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_PROCONOTP2_S26ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP2_RES (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_RES_POS                                  RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_PROCONOTP2_RES_LEN                                  RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONOTP2_BML (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_BML_POS                                  RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH0_PROCONOTP2_BML_LEN                                  RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONOTP2_TP (RH) */
#define RBA_REG_FLASH0_PROCONOTP2_TP_POS                                   RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCONOTP2_TP_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S0ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S0ROM_POS                                RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONOTP3_S0ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S1ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S1ROM_POS                                RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONOTP3_S1ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S2ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S2ROM_POS                                RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONOTP3_S2ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S3ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S3ROM_POS                                RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONOTP3_S3ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S4ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S4ROM_POS                                RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONOTP3_S4ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S5ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S5ROM_POS                                RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONOTP3_S5ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S6ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S6ROM_POS                                RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONOTP3_S6ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S7ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S7ROM_POS                                RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONOTP3_S7ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S8ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S8ROM_POS                                RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCONOTP3_S8ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S9ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S9ROM_POS                                RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONOTP3_S9ROM_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S10ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S10ROM_POS                               RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_PROCONOTP3_S10ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S11ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S11ROM_POS                               RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONOTP3_S11ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S12ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S12ROM_POS                               RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCONOTP3_S12ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S13ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S13ROM_POS                               RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONOTP3_S13ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S14ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S14ROM_POS                               RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONOTP3_S14ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S15ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S15ROM_POS                               RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCONOTP3_S15ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S16ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S16ROM_POS                               RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONOTP3_S16ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S17ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S17ROM_POS                               RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONOTP3_S17ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S18ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S18ROM_POS                               RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_PROCONOTP3_S18ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S19ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S19ROM_POS                               RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_PROCONOTP3_S19ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S20ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S20ROM_POS                               RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_PROCONOTP3_S20ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S21ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S21ROM_POS                               RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_PROCONOTP3_S21ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S22ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S22ROM_POS                               RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_PROCONOTP3_S22ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S23ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S23ROM_POS                               RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_PROCONOTP3_S23ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S24ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S24ROM_POS                               RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_PROCONOTP3_S24ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S25ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S25ROM_POS                               RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_PROCONOTP3_S25ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_S26ROM (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_S26ROM_POS                               RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_PROCONOTP3_S26ROM_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONOTP3_RES (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_RES_POS                                  RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_PROCONOTP3_RES_LEN                                  RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONOTP3_BML (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_BML_POS                                  RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH0_PROCONOTP3_BML_LEN                                  RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONOTP3_TP (RH) */
#define RBA_REG_FLASH0_PROCONOTP3_TP_POS                                   RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCONOTP3_TP_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S0WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S0WOP_POS                                RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONWOP0_S0WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S1WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S1WOP_POS                                RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONWOP0_S1WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S2WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S2WOP_POS                                RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONWOP0_S2WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S3WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S3WOP_POS                                RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONWOP0_S3WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S4WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S4WOP_POS                                RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONWOP0_S4WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S5WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S5WOP_POS                                RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONWOP0_S5WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S6WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S6WOP_POS                                RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONWOP0_S6WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S7WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S7WOP_POS                                RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONWOP0_S7WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S8WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S8WOP_POS                                RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCONWOP0_S8WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S9WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S9WOP_POS                                RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONWOP0_S9WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S10WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S10WOP_POS                               RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_PROCONWOP0_S10WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S11WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S11WOP_POS                               RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONWOP0_S11WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S12WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S12WOP_POS                               RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCONWOP0_S12WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S13WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S13WOP_POS                               RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONWOP0_S13WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S14WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S14WOP_POS                               RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONWOP0_S14WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S15WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S15WOP_POS                               RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCONWOP0_S15WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S16WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S16WOP_POS                               RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONWOP0_S16WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S17WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S17WOP_POS                               RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONWOP0_S17WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S18WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S18WOP_POS                               RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_PROCONWOP0_S18WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S19WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S19WOP_POS                               RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_PROCONWOP0_S19WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S20WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S20WOP_POS                               RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_PROCONWOP0_S20WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S21WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S21WOP_POS                               RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_PROCONWOP0_S21WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S22WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S22WOP_POS                               RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_PROCONWOP0_S22WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S23WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S23WOP_POS                               RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_PROCONWOP0_S23WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S24WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S24WOP_POS                               RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_PROCONWOP0_S24WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S25WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S25WOP_POS                               RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_PROCONWOP0_S25WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_S26WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_S26WOP_POS                               RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_PROCONWOP0_S26WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP0_RES (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_RES_POS                                  RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_PROCONWOP0_RES_LEN                                  RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH0_PROCONWOP0_DATM (RH) */
#define RBA_REG_FLASH0_PROCONWOP0_DATM_POS                                 RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCONWOP0_DATM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S0WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S0WOP_POS                                RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONWOP1_S0WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S1WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S1WOP_POS                                RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONWOP1_S1WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S2WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S2WOP_POS                                RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONWOP1_S2WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S3WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S3WOP_POS                                RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONWOP1_S3WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S4WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S4WOP_POS                                RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONWOP1_S4WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S5WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S5WOP_POS                                RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONWOP1_S5WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S6WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S6WOP_POS                                RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONWOP1_S6WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S7WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S7WOP_POS                                RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONWOP1_S7WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S8WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S8WOP_POS                                RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCONWOP1_S8WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S9WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S9WOP_POS                                RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONWOP1_S9WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S10WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S10WOP_POS                               RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_PROCONWOP1_S10WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S11WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S11WOP_POS                               RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONWOP1_S11WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S12WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S12WOP_POS                               RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCONWOP1_S12WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S13WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S13WOP_POS                               RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONWOP1_S13WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S14WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S14WOP_POS                               RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONWOP1_S14WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S15WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S15WOP_POS                               RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCONWOP1_S15WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S16WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S16WOP_POS                               RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONWOP1_S16WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S17WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S17WOP_POS                               RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONWOP1_S17WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S18WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S18WOP_POS                               RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_PROCONWOP1_S18WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S19WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S19WOP_POS                               RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_PROCONWOP1_S19WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S20WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S20WOP_POS                               RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_PROCONWOP1_S20WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S21WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S21WOP_POS                               RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_PROCONWOP1_S21WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S22WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S22WOP_POS                               RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_PROCONWOP1_S22WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S23WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S23WOP_POS                               RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_PROCONWOP1_S23WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S24WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S24WOP_POS                               RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_PROCONWOP1_S24WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S25WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S25WOP_POS                               RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_PROCONWOP1_S25WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_S26WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_S26WOP_POS                               RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_PROCONWOP1_S26WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP1_RES (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_RES_POS                                  RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_PROCONWOP1_RES_LEN                                  RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH0_PROCONWOP1_DATM (RH) */
#define RBA_REG_FLASH0_PROCONWOP1_DATM_POS                                 RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCONWOP1_DATM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S0WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S0WOP_POS                                RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONWOP2_S0WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S1WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S1WOP_POS                                RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONWOP2_S1WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S2WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S2WOP_POS                                RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONWOP2_S2WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S3WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S3WOP_POS                                RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONWOP2_S3WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S4WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S4WOP_POS                                RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONWOP2_S4WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S5WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S5WOP_POS                                RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONWOP2_S5WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S6WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S6WOP_POS                                RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONWOP2_S6WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S7WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S7WOP_POS                                RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONWOP2_S7WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S8WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S8WOP_POS                                RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCONWOP2_S8WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S9WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S9WOP_POS                                RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONWOP2_S9WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S10WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S10WOP_POS                               RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_PROCONWOP2_S10WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S11WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S11WOP_POS                               RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONWOP2_S11WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S12WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S12WOP_POS                               RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCONWOP2_S12WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S13WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S13WOP_POS                               RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONWOP2_S13WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S14WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S14WOP_POS                               RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONWOP2_S14WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S15WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S15WOP_POS                               RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCONWOP2_S15WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S16WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S16WOP_POS                               RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONWOP2_S16WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S17WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S17WOP_POS                               RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONWOP2_S17WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S18WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S18WOP_POS                               RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_PROCONWOP2_S18WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S19WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S19WOP_POS                               RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_PROCONWOP2_S19WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S20WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S20WOP_POS                               RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_PROCONWOP2_S20WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S21WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S21WOP_POS                               RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_PROCONWOP2_S21WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S22WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S22WOP_POS                               RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_PROCONWOP2_S22WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S23WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S23WOP_POS                               RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_PROCONWOP2_S23WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S24WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S24WOP_POS                               RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_PROCONWOP2_S24WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S25WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S25WOP_POS                               RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_PROCONWOP2_S25WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_S26WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_S26WOP_POS                               RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_PROCONWOP2_S26WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP2_RES (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_RES_POS                                  RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_PROCONWOP2_RES_LEN                                  RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH0_PROCONWOP2_DATM (RH) */
#define RBA_REG_FLASH0_PROCONWOP2_DATM_POS                                 RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCONWOP2_DATM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S0WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S0WOP_POS                                RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONWOP3_S0WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S1WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S1WOP_POS                                RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONWOP3_S1WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S2WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S2WOP_POS                                RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONWOP3_S2WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S3WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S3WOP_POS                                RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONWOP3_S3WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S4WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S4WOP_POS                                RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONWOP3_S4WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S5WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S5WOP_POS                                RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_PROCONWOP3_S5WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S6WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S6WOP_POS                                RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_PROCONWOP3_S6WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S7WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S7WOP_POS                                RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_PROCONWOP3_S7WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S8WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S8WOP_POS                                RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_PROCONWOP3_S8WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S9WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S9WOP_POS                                RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_PROCONWOP3_S9WOP_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S10WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S10WOP_POS                               RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_PROCONWOP3_S10WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S11WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S11WOP_POS                               RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_PROCONWOP3_S11WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S12WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S12WOP_POS                               RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_PROCONWOP3_S12WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S13WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S13WOP_POS                               RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_PROCONWOP3_S13WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S14WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S14WOP_POS                               RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_PROCONWOP3_S14WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S15WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S15WOP_POS                               RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_PROCONWOP3_S15WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S16WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S16WOP_POS                               RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_PROCONWOP3_S16WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S17WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S17WOP_POS                               RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_PROCONWOP3_S17WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S18WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S18WOP_POS                               RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_PROCONWOP3_S18WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S19WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S19WOP_POS                               RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_PROCONWOP3_S19WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S20WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S20WOP_POS                               RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_PROCONWOP3_S20WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S21WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S21WOP_POS                               RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_PROCONWOP3_S21WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S22WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S22WOP_POS                               RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_PROCONWOP3_S22WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S23WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S23WOP_POS                               RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_PROCONWOP3_S23WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S24WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S24WOP_POS                               RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_PROCONWOP3_S24WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S25WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S25WOP_POS                               RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_PROCONWOP3_S25WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_S26WOP (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_S26WOP_POS                               RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_PROCONWOP3_S26WOP_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONWOP3_RES (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_RES_POS                                  RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_PROCONWOP3_RES_LEN                                  RBA_REG_FLASH_UL(4)

/* RBA_REG_FLASH0_PROCONWOP3_DATM (RH) */
#define RBA_REG_FLASH0_PROCONWOP3_DATM_POS                                 RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_PROCONWOP3_DATM_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONDBG_OCDSDIS (RH) */
#define RBA_REG_FLASH0_PROCONDBG_OCDSDIS_POS                               RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONDBG_OCDSDIS_LEN                               RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONDBG_DBGIFLCK (RH) */
#define RBA_REG_FLASH0_PROCONDBG_DBGIFLCK_POS                              RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONDBG_DBGIFLCK_LEN                              RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONDBG_EDM (RH) */
#define RBA_REG_FLASH0_PROCONDBG_EDM_POS                                   RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONDBG_EDM_LEN                                   RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_PROCONDBG_RES (RH) */
#define RBA_REG_FLASH0_PROCONDBG_RES_POS                                   RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONDBG_RES_LEN                                   RBA_REG_FLASH_UL(12)

/* RBA_REG_FLASH0_PROCONHSM_HSMDBGDIS (RH) */
#define RBA_REG_FLASH0_PROCONHSM_HSMDBGDIS_POS                             RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_PROCONHSM_HSMDBGDIS_LEN                             RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSM_DBGIFLCK (RH) */
#define RBA_REG_FLASH0_PROCONHSM_DBGIFLCK_POS                              RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_PROCONHSM_DBGIFLCK_LEN                              RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSM_TSTIFLCK (RH) */
#define RBA_REG_FLASH0_PROCONHSM_TSTIFLCK_POS                              RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_PROCONHSM_TSTIFLCK_LEN                              RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSM_HSMTSTDIS (RH) */
#define RBA_REG_FLASH0_PROCONHSM_HSMTSTDIS_POS                             RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_PROCONHSM_HSMTSTDIS_LEN                             RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_PROCONHSM_RES15 (RH) */
#define RBA_REG_FLASH0_PROCONHSM_RES15_POS                                 RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_PROCONHSM_RES15_LEN                                 RBA_REG_FLASH_UL(12)

/* RBA_REG_FLASH0_RDBCFG00_TAG (RW) */
#define RBA_REG_FLASH0_RDBCFG00_TAG_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RDBCFG00_TAG_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_RDBCFG01_TAG (RW) */
#define RBA_REG_FLASH0_RDBCFG01_TAG_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RDBCFG01_TAG_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_RDBCFG02_TAG (RW) */
#define RBA_REG_FLASH0_RDBCFG02_TAG_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RDBCFG02_TAG_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_RDBCFG10_TAG (RW) */
#define RBA_REG_FLASH0_RDBCFG10_TAG_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RDBCFG10_TAG_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_RDBCFG11_TAG (RW) */
#define RBA_REG_FLASH0_RDBCFG11_TAG_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RDBCFG11_TAG_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_RDBCFG12_TAG (RW) */
#define RBA_REG_FLASH0_RDBCFG12_TAG_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RDBCFG12_TAG_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_RDBCFG20_TAG (RW) */
#define RBA_REG_FLASH0_RDBCFG20_TAG_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RDBCFG20_TAG_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_RDBCFG21_TAG (RW) */
#define RBA_REG_FLASH0_RDBCFG21_TAG_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RDBCFG21_TAG_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_RDBCFG22_TAG (RW) */
#define RBA_REG_FLASH0_RDBCFG22_TAG_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RDBCFG22_TAG_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_RDBCFG30_TAG (RW) */
#define RBA_REG_FLASH0_RDBCFG30_TAG_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RDBCFG30_TAG_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_RDBCFG31_TAG (RW) */
#define RBA_REG_FLASH0_RDBCFG31_TAG_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RDBCFG31_TAG_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_RDBCFG32_TAG (RW) */
#define RBA_REG_FLASH0_RDBCFG32_TAG_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RDBCFG32_TAG_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_ECCW_WCODE (RW) */
#define RBA_REG_FLASH0_ECCW_WCODE_POS                                      RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_ECCW_WCODE_LEN                                      RBA_REG_FLASH_UL(22)

/* RBA_REG_FLASH0_ECCW_DECENCDIS (RW) */
#define RBA_REG_FLASH0_ECCW_DECENCDIS_POS                                  RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_ECCW_DECENCDIS_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ECCW_PECENCDIS (RW) */
#define RBA_REG_FLASH0_ECCW_PECENCDIS_POS                                  RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_ECCW_PECENCDIS_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ECCRP0_RCODE (RH) */
#define RBA_REG_FLASH0_ECCRP0_RCODE_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_ECCRP0_RCODE_LEN                                    RBA_REG_FLASH_UL(22)

/* RBA_REG_FLASH0_ECCRP0_RES (RH) */
#define RBA_REG_FLASH0_ECCRP0_RES_POS                                      RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_ECCRP0_RES_LEN                                      RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_ECCRP0_EDCERRINJ (RW) */
#define RBA_REG_FLASH0_ECCRP0_EDCERRINJ_POS                                RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_ECCRP0_EDCERRINJ_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ECCRP0_ECCORDIS (RW) */
#define RBA_REG_FLASH0_ECCRP0_ECCORDIS_POS                                 RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_ECCRP0_ECCORDIS_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ECCRP1_RCODE (RH) */
#define RBA_REG_FLASH0_ECCRP1_RCODE_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_ECCRP1_RCODE_LEN                                    RBA_REG_FLASH_UL(22)

/* RBA_REG_FLASH0_ECCRP1_RES (RH) */
#define RBA_REG_FLASH0_ECCRP1_RES_POS                                      RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_ECCRP1_RES_LEN                                      RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_ECCRP1_EDCERRINJ (RW) */
#define RBA_REG_FLASH0_ECCRP1_EDCERRINJ_POS                                RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_ECCRP1_EDCERRINJ_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ECCRP1_ECCORDIS (RW) */
#define RBA_REG_FLASH0_ECCRP1_ECCORDIS_POS                                 RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_ECCRP1_ECCORDIS_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ECCRP2_RCODE (RH) */
#define RBA_REG_FLASH0_ECCRP2_RCODE_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_ECCRP2_RCODE_LEN                                    RBA_REG_FLASH_UL(22)

/* RBA_REG_FLASH0_ECCRP2_RES (RH) */
#define RBA_REG_FLASH0_ECCRP2_RES_POS                                      RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_ECCRP2_RES_LEN                                      RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_ECCRP2_EDCERRINJ (RW) */
#define RBA_REG_FLASH0_ECCRP2_EDCERRINJ_POS                                RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_ECCRP2_EDCERRINJ_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ECCRP2_ECCORDIS (RW) */
#define RBA_REG_FLASH0_ECCRP2_ECCORDIS_POS                                 RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_ECCRP2_ECCORDIS_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ECCRP3_RCODE (RH) */
#define RBA_REG_FLASH0_ECCRP3_RCODE_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_ECCRP3_RCODE_LEN                                    RBA_REG_FLASH_UL(22)

/* RBA_REG_FLASH0_ECCRP3_RES (RH) */
#define RBA_REG_FLASH0_ECCRP3_RES_POS                                      RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_ECCRP3_RES_LEN                                      RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_ECCRP3_EDCERRINJ (RW) */
#define RBA_REG_FLASH0_ECCRP3_EDCERRINJ_POS                                RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_ECCRP3_EDCERRINJ_LEN                                RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ECCRP3_ECCORDIS (RW) */
#define RBA_REG_FLASH0_ECCRP3_ECCORDIS_POS                                 RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_ECCRP3_ECCORDIS_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ECCRD_RCODE (RH) */
#define RBA_REG_FLASH0_ECCRD_RCODE_POS                                     RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_ECCRD_RCODE_LEN                                     RBA_REG_FLASH_UL(22)

/* RBA_REG_FLASH0_ECCRD_RES (RH) */
#define RBA_REG_FLASH0_ECCRD_RES_POS                                       RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_ECCRD_RES_LEN                                       RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_ECCRD_EDCERRINJ (RW) */
#define RBA_REG_FLASH0_ECCRD_EDCERRINJ_POS                                 RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_ECCRD_EDCERRINJ_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ECCRD_ECCORDIS (RW) */
#define RBA_REG_FLASH0_ECCRD_ECCORDIS_POS                                  RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_ECCRD_ECCORDIS_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_MARP_SELP0 (RW) */
#define RBA_REG_FLASH0_MARP_SELP0_POS                                      RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_MARP_SELP0_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_MARP_SELP1 (RW) */
#define RBA_REG_FLASH0_MARP_SELP1_POS                                      RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_MARP_SELP1_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_MARP_SELP2 (RW) */
#define RBA_REG_FLASH0_MARP_SELP2_POS                                      RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_MARP_SELP2_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_MARP_SELP3 (RW) */
#define RBA_REG_FLASH0_MARP_SELP3_POS                                      RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_MARP_SELP3_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_MARP_TRAPDIS (RW) */
#define RBA_REG_FLASH0_MARP_TRAPDIS_POS                                    RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_MARP_TRAPDIS_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_MARD_HMARGIN (RW) */
#define RBA_REG_FLASH0_MARD_HMARGIN_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_MARD_HMARGIN_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_MARD_SELD0 (RW) */
#define RBA_REG_FLASH0_MARD_SELD0_POS                                      RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_MARD_SELD0_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_MARD_SPND (RWH) */
#define RBA_REG_FLASH0_MARD_SPND_POS                                       RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_MARD_SPND_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_MARD_SPNDERR (RWH) */
#define RBA_REG_FLASH0_MARD_SPNDERR_POS                                    RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_MARD_SPNDERR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_MARD_TRAPDIS (RW) */
#define RBA_REG_FLASH0_MARD_TRAPDIS_POS                                    RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_MARD_TRAPDIS_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABCFG0_SEL (RW) */
#define RBA_REG_FLASH0_CBABCFG0_SEL_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_CBABCFG0_SEL_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_CBABCFG0_CLR (W) */
#define RBA_REG_FLASH0_CBABCFG0_CLR_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_CBABCFG0_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABCFG0_DIS (RW) */
#define RBA_REG_FLASH0_CBABCFG0_DIS_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_CBABCFG0_DIS_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT0_VLD0 (RH) */
#define RBA_REG_FLASH0_CBABSTAT0_VLD0_POS                                  RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_CBABSTAT0_VLD0_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT0_VLD1 (RH) */
#define RBA_REG_FLASH0_CBABSTAT0_VLD1_POS                                  RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_CBABSTAT0_VLD1_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT0_VLD2 (RH) */
#define RBA_REG_FLASH0_CBABSTAT0_VLD2_POS                                  RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_CBABSTAT0_VLD2_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT0_VLD3 (RH) */
#define RBA_REG_FLASH0_CBABSTAT0_VLD3_POS                                  RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_CBABSTAT0_VLD3_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT0_VLD4 (RH) */
#define RBA_REG_FLASH0_CBABSTAT0_VLD4_POS                                  RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_CBABSTAT0_VLD4_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT0_VLD5 (RH) */
#define RBA_REG_FLASH0_CBABSTAT0_VLD5_POS                                  RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_CBABSTAT0_VLD5_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT0_VLD6 (RH) */
#define RBA_REG_FLASH0_CBABSTAT0_VLD6_POS                                  RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_CBABSTAT0_VLD6_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT0_VLD7 (RH) */
#define RBA_REG_FLASH0_CBABSTAT0_VLD7_POS                                  RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_CBABSTAT0_VLD7_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT0_VLD8 (RH) */
#define RBA_REG_FLASH0_CBABSTAT0_VLD8_POS                                  RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_CBABSTAT0_VLD8_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT0_VLD9 (RH) */
#define RBA_REG_FLASH0_CBABSTAT0_VLD9_POS                                  RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_CBABSTAT0_VLD9_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABTOP0_ADDR (RH) */
#define RBA_REG_FLASH0_CBABTOP0_ADDR_POS                                   RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_CBABTOP0_ADDR_LEN                                   RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH0_CBABTOP0_ERR (RH) */
#define RBA_REG_FLASH0_CBABTOP0_ERR_POS                                    RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_CBABTOP0_ERR_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_CBABTOP0_VLD (RH) */
#define RBA_REG_FLASH0_CBABTOP0_VLD_POS                                    RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_CBABTOP0_VLD_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABTOP0_CLR (W) */
#define RBA_REG_FLASH0_CBABTOP0_CLR_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_CBABTOP0_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABCFG1_SEL (RW) */
#define RBA_REG_FLASH0_CBABCFG1_SEL_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_CBABCFG1_SEL_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_CBABCFG1_CLR (W) */
#define RBA_REG_FLASH0_CBABCFG1_CLR_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_CBABCFG1_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABCFG1_DIS (RW) */
#define RBA_REG_FLASH0_CBABCFG1_DIS_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_CBABCFG1_DIS_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT1_VLD0 (RH) */
#define RBA_REG_FLASH0_CBABSTAT1_VLD0_POS                                  RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_CBABSTAT1_VLD0_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT1_VLD1 (RH) */
#define RBA_REG_FLASH0_CBABSTAT1_VLD1_POS                                  RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_CBABSTAT1_VLD1_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT1_VLD2 (RH) */
#define RBA_REG_FLASH0_CBABSTAT1_VLD2_POS                                  RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_CBABSTAT1_VLD2_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT1_VLD3 (RH) */
#define RBA_REG_FLASH0_CBABSTAT1_VLD3_POS                                  RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_CBABSTAT1_VLD3_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT1_VLD4 (RH) */
#define RBA_REG_FLASH0_CBABSTAT1_VLD4_POS                                  RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_CBABSTAT1_VLD4_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT1_VLD5 (RH) */
#define RBA_REG_FLASH0_CBABSTAT1_VLD5_POS                                  RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_CBABSTAT1_VLD5_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT1_VLD6 (RH) */
#define RBA_REG_FLASH0_CBABSTAT1_VLD6_POS                                  RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_CBABSTAT1_VLD6_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT1_VLD7 (RH) */
#define RBA_REG_FLASH0_CBABSTAT1_VLD7_POS                                  RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_CBABSTAT1_VLD7_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT1_VLD8 (RH) */
#define RBA_REG_FLASH0_CBABSTAT1_VLD8_POS                                  RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_CBABSTAT1_VLD8_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT1_VLD9 (RH) */
#define RBA_REG_FLASH0_CBABSTAT1_VLD9_POS                                  RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_CBABSTAT1_VLD9_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABTOP1_ADDR (RH) */
#define RBA_REG_FLASH0_CBABTOP1_ADDR_POS                                   RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_CBABTOP1_ADDR_LEN                                   RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH0_CBABTOP1_ERR (RH) */
#define RBA_REG_FLASH0_CBABTOP1_ERR_POS                                    RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_CBABTOP1_ERR_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_CBABTOP1_VLD (RH) */
#define RBA_REG_FLASH0_CBABTOP1_VLD_POS                                    RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_CBABTOP1_VLD_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABTOP1_CLR (W) */
#define RBA_REG_FLASH0_CBABTOP1_CLR_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_CBABTOP1_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABCFG2_SEL (RW) */
#define RBA_REG_FLASH0_CBABCFG2_SEL_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_CBABCFG2_SEL_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_CBABCFG2_CLR (W) */
#define RBA_REG_FLASH0_CBABCFG2_CLR_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_CBABCFG2_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABCFG2_DIS (RW) */
#define RBA_REG_FLASH0_CBABCFG2_DIS_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_CBABCFG2_DIS_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT2_VLD0 (RH) */
#define RBA_REG_FLASH0_CBABSTAT2_VLD0_POS                                  RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_CBABSTAT2_VLD0_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT2_VLD1 (RH) */
#define RBA_REG_FLASH0_CBABSTAT2_VLD1_POS                                  RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_CBABSTAT2_VLD1_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT2_VLD2 (RH) */
#define RBA_REG_FLASH0_CBABSTAT2_VLD2_POS                                  RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_CBABSTAT2_VLD2_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT2_VLD3 (RH) */
#define RBA_REG_FLASH0_CBABSTAT2_VLD3_POS                                  RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_CBABSTAT2_VLD3_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT2_VLD4 (RH) */
#define RBA_REG_FLASH0_CBABSTAT2_VLD4_POS                                  RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_CBABSTAT2_VLD4_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT2_VLD5 (RH) */
#define RBA_REG_FLASH0_CBABSTAT2_VLD5_POS                                  RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_CBABSTAT2_VLD5_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT2_VLD6 (RH) */
#define RBA_REG_FLASH0_CBABSTAT2_VLD6_POS                                  RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_CBABSTAT2_VLD6_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT2_VLD7 (RH) */
#define RBA_REG_FLASH0_CBABSTAT2_VLD7_POS                                  RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_CBABSTAT2_VLD7_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT2_VLD8 (RH) */
#define RBA_REG_FLASH0_CBABSTAT2_VLD8_POS                                  RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_CBABSTAT2_VLD8_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT2_VLD9 (RH) */
#define RBA_REG_FLASH0_CBABSTAT2_VLD9_POS                                  RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_CBABSTAT2_VLD9_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABTOP2_ADDR (RH) */
#define RBA_REG_FLASH0_CBABTOP2_ADDR_POS                                   RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_CBABTOP2_ADDR_LEN                                   RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH0_CBABTOP2_ERR (RH) */
#define RBA_REG_FLASH0_CBABTOP2_ERR_POS                                    RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_CBABTOP2_ERR_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_CBABTOP2_VLD (RH) */
#define RBA_REG_FLASH0_CBABTOP2_VLD_POS                                    RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_CBABTOP2_VLD_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABTOP2_CLR (W) */
#define RBA_REG_FLASH0_CBABTOP2_CLR_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_CBABTOP2_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABCFG3_SEL (RW) */
#define RBA_REG_FLASH0_CBABCFG3_SEL_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_CBABCFG3_SEL_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_CBABCFG3_CLR (W) */
#define RBA_REG_FLASH0_CBABCFG3_CLR_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_CBABCFG3_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABCFG3_DIS (RW) */
#define RBA_REG_FLASH0_CBABCFG3_DIS_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_CBABCFG3_DIS_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT3_VLD0 (RH) */
#define RBA_REG_FLASH0_CBABSTAT3_VLD0_POS                                  RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_CBABSTAT3_VLD0_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT3_VLD1 (RH) */
#define RBA_REG_FLASH0_CBABSTAT3_VLD1_POS                                  RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_CBABSTAT3_VLD1_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT3_VLD2 (RH) */
#define RBA_REG_FLASH0_CBABSTAT3_VLD2_POS                                  RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_CBABSTAT3_VLD2_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT3_VLD3 (RH) */
#define RBA_REG_FLASH0_CBABSTAT3_VLD3_POS                                  RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_CBABSTAT3_VLD3_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT3_VLD4 (RH) */
#define RBA_REG_FLASH0_CBABSTAT3_VLD4_POS                                  RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_CBABSTAT3_VLD4_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT3_VLD5 (RH) */
#define RBA_REG_FLASH0_CBABSTAT3_VLD5_POS                                  RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_CBABSTAT3_VLD5_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT3_VLD6 (RH) */
#define RBA_REG_FLASH0_CBABSTAT3_VLD6_POS                                  RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_CBABSTAT3_VLD6_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT3_VLD7 (RH) */
#define RBA_REG_FLASH0_CBABSTAT3_VLD7_POS                                  RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_CBABSTAT3_VLD7_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT3_VLD8 (RH) */
#define RBA_REG_FLASH0_CBABSTAT3_VLD8_POS                                  RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_CBABSTAT3_VLD8_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABSTAT3_VLD9 (RH) */
#define RBA_REG_FLASH0_CBABSTAT3_VLD9_POS                                  RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_CBABSTAT3_VLD9_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABTOP3_ADDR (RH) */
#define RBA_REG_FLASH0_CBABTOP3_ADDR_POS                                   RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_CBABTOP3_ADDR_LEN                                   RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH0_CBABTOP3_ERR (RH) */
#define RBA_REG_FLASH0_CBABTOP3_ERR_POS                                    RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_CBABTOP3_ERR_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_CBABTOP3_VLD (RH) */
#define RBA_REG_FLASH0_CBABTOP3_VLD_POS                                    RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_CBABTOP3_VLD_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_CBABTOP3_CLR (W) */
#define RBA_REG_FLASH0_CBABTOP3_CLR_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_CBABTOP3_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABCFG0_SEL (RW) */
#define RBA_REG_FLASH0_UBABCFG0_SEL_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_UBABCFG0_SEL_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_UBABCFG0_CLR (W) */
#define RBA_REG_FLASH0_UBABCFG0_CLR_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_UBABCFG0_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABCFG0_DIS (RW) */
#define RBA_REG_FLASH0_UBABCFG0_DIS_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_UBABCFG0_DIS_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABSTAT0_VLD0 (RH) */
#define RBA_REG_FLASH0_UBABSTAT0_VLD0_POS                                  RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_UBABSTAT0_VLD0_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABTOP0_ADDR (RH) */
#define RBA_REG_FLASH0_UBABTOP0_ADDR_POS                                   RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_UBABTOP0_ADDR_LEN                                   RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH0_UBABTOP0_ERR (RH) */
#define RBA_REG_FLASH0_UBABTOP0_ERR_POS                                    RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_UBABTOP0_ERR_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_UBABTOP0_VLD (RH) */
#define RBA_REG_FLASH0_UBABTOP0_VLD_POS                                    RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_UBABTOP0_VLD_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABTOP0_CLR (W) */
#define RBA_REG_FLASH0_UBABTOP0_CLR_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_UBABTOP0_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABCFG1_SEL (RW) */
#define RBA_REG_FLASH0_UBABCFG1_SEL_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_UBABCFG1_SEL_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_UBABCFG1_CLR (W) */
#define RBA_REG_FLASH0_UBABCFG1_CLR_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_UBABCFG1_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABCFG1_DIS (RW) */
#define RBA_REG_FLASH0_UBABCFG1_DIS_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_UBABCFG1_DIS_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABSTAT1_VLD0 (RH) */
#define RBA_REG_FLASH0_UBABSTAT1_VLD0_POS                                  RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_UBABSTAT1_VLD0_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABTOP1_ADDR (RH) */
#define RBA_REG_FLASH0_UBABTOP1_ADDR_POS                                   RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_UBABTOP1_ADDR_LEN                                   RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH0_UBABTOP1_ERR (RH) */
#define RBA_REG_FLASH0_UBABTOP1_ERR_POS                                    RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_UBABTOP1_ERR_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_UBABTOP1_VLD (RH) */
#define RBA_REG_FLASH0_UBABTOP1_VLD_POS                                    RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_UBABTOP1_VLD_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABTOP1_CLR (W) */
#define RBA_REG_FLASH0_UBABTOP1_CLR_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_UBABTOP1_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABCFG2_SEL (RW) */
#define RBA_REG_FLASH0_UBABCFG2_SEL_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_UBABCFG2_SEL_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_UBABCFG2_CLR (W) */
#define RBA_REG_FLASH0_UBABCFG2_CLR_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_UBABCFG2_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABCFG2_DIS (RW) */
#define RBA_REG_FLASH0_UBABCFG2_DIS_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_UBABCFG2_DIS_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABSTAT2_VLD0 (RH) */
#define RBA_REG_FLASH0_UBABSTAT2_VLD0_POS                                  RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_UBABSTAT2_VLD0_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABTOP2_ADDR (RH) */
#define RBA_REG_FLASH0_UBABTOP2_ADDR_POS                                   RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_UBABTOP2_ADDR_LEN                                   RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH0_UBABTOP2_ERR (RH) */
#define RBA_REG_FLASH0_UBABTOP2_ERR_POS                                    RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_UBABTOP2_ERR_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_UBABTOP2_VLD (RH) */
#define RBA_REG_FLASH0_UBABTOP2_VLD_POS                                    RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_UBABTOP2_VLD_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABTOP2_CLR (W) */
#define RBA_REG_FLASH0_UBABTOP2_CLR_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_UBABTOP2_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABCFG3_SEL (RW) */
#define RBA_REG_FLASH0_UBABCFG3_SEL_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_UBABCFG3_SEL_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_UBABCFG3_CLR (W) */
#define RBA_REG_FLASH0_UBABCFG3_CLR_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_UBABCFG3_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABCFG3_DIS (RW) */
#define RBA_REG_FLASH0_UBABCFG3_DIS_POS                                    RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_UBABCFG3_DIS_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABSTAT3_VLD0 (RH) */
#define RBA_REG_FLASH0_UBABSTAT3_VLD0_POS                                  RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_UBABSTAT3_VLD0_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABTOP3_ADDR (RH) */
#define RBA_REG_FLASH0_UBABTOP3_ADDR_POS                                   RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_UBABTOP3_ADDR_LEN                                   RBA_REG_FLASH_UL(19)

/* RBA_REG_FLASH0_UBABTOP3_ERR (RH) */
#define RBA_REG_FLASH0_UBABTOP3_ERR_POS                                    RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_UBABTOP3_ERR_LEN                                    RBA_REG_FLASH_UL(6)

/* RBA_REG_FLASH0_UBABTOP3_VLD (RH) */
#define RBA_REG_FLASH0_UBABTOP3_VLD_POS                                    RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_UBABTOP3_VLD_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_UBABTOP3_CLR (W) */
#define RBA_REG_FLASH0_UBABTOP3_CLR_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_UBABTOP3_CLR_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_RRCT_STRT (RWH) */
#define RBA_REG_FLASH0_RRCT_STRT_POS                                       RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RRCT_STRT_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_RRCT_STP (W) */
#define RBA_REG_FLASH0_RRCT_STP_POS                                        RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_RRCT_STP_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_RRCT_BUSY (RH) */
#define RBA_REG_FLASH0_RRCT_BUSY_POS                                       RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_RRCT_BUSY_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_RRCT_DONE (RH) */
#define RBA_REG_FLASH0_RRCT_DONE_POS                                       RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_RRCT_DONE_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_RRCT_ERR (RH) */
#define RBA_REG_FLASH0_RRCT_ERR_POS                                        RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_RRCT_ERR_LEN                                        RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_RRCT_EOBM (RW) */
#define RBA_REG_FLASH0_RRCT_EOBM_POS                                       RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_RRCT_EOBM_LEN                                       RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_RRCT_CNT (RWH) */
#define RBA_REG_FLASH0_RRCT_CNT_POS                                        RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_RRCT_CNT_LEN                                        RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH0_RRDx_DATA (RH) */
#define RBA_REG_FLASH0_RRDx_DATA_POS                                       RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_RRDx_DATA_LEN                                       RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH0_RRAD_ADD (RWH) */
#define RBA_REG_FLASH0_RRAD_ADD_POS                                        RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_RRAD_ADD_LEN                                        RBA_REG_FLASH_UL(29)

/* RBA_REG_FLASH0_HSMFSR_D1BUSY (RH) */
#define RBA_REG_FLASH0_HSMFSR_D1BUSY_POS                                   RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_HSMFSR_D1BUSY_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMFSR_PROG (RWH) */
#define RBA_REG_FLASH0_HSMFSR_PROG_POS                                     RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_HSMFSR_PROG_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMFSR_ERASE (RWH) */
#define RBA_REG_FLASH0_HSMFSR_ERASE_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_HSMFSR_ERASE_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMFSR_DFPAGE (RH) */
#define RBA_REG_FLASH0_HSMFSR_DFPAGE_POS                                   RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_HSMFSR_DFPAGE_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMFSR_OPER (RWH) */
#define RBA_REG_FLASH0_HSMFSR_OPER_POS                                     RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_HSMFSR_OPER_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMFSR_SQER (RWH) */
#define RBA_REG_FLASH0_HSMFSR_SQER_POS                                     RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_HSMFSR_SQER_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMFSR_PVER (RWH) */
#define RBA_REG_FLASH0_HSMFSR_PVER_POS                                     RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_HSMFSR_PVER_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMFSR_EVER (RWH) */
#define RBA_REG_FLASH0_HSMFSR_EVER_POS                                     RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_HSMFSR_EVER_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMFSR_SPND (RWH) */
#define RBA_REG_FLASH0_HSMFSR_SPND_POS                                     RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_HSMFSR_SPND_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMFCON_LCKHSMUCB (RWH) */
#define RBA_REG_FLASH0_HSMFCON_LCKHSMUCB_POS                               RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_HSMFCON_LCKHSMUCB_LEN                               RBA_REG_FLASH_UL(2)

/* RBA_REG_FLASH0_HSMFCON_VOPERM (RW) */
#define RBA_REG_FLASH0_HSMFCON_VOPERM_POS                                  RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_HSMFCON_VOPERM_LEN                                  RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMFCON_SQERM (RW) */
#define RBA_REG_FLASH0_HSMFCON_SQERM_POS                                   RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_HSMFCON_SQERM_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMFCON_EOBM (RW) */
#define RBA_REG_FLASH0_HSMFCON_EOBM_POS                                    RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_HSMFCON_EOBM_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMMARD_SELD1 (RW) */
#define RBA_REG_FLASH0_HSMMARD_SELD1_POS                                   RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_HSMMARD_SELD1_LEN                                   RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMMARD_SPND (RWH) */
#define RBA_REG_FLASH0_HSMMARD_SPND_POS                                    RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_HSMMARD_SPND_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMMARD_SPNDERR (RWH) */
#define RBA_REG_FLASH0_HSMMARD_SPNDERR_POS                                 RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_HSMMARD_SPNDERR_LEN                                 RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMRRCT_STRT (RWH) */
#define RBA_REG_FLASH0_HSMRRCT_STRT_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_HSMRRCT_STRT_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMRRCT_STP (W) */
#define RBA_REG_FLASH0_HSMRRCT_STP_POS                                     RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_HSMRRCT_STP_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMRRCT_BUSY (RH) */
#define RBA_REG_FLASH0_HSMRRCT_BUSY_POS                                    RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_HSMRRCT_BUSY_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMRRCT_DONE (RH) */
#define RBA_REG_FLASH0_HSMRRCT_DONE_POS                                    RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_HSMRRCT_DONE_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMRRCT_ERR (RH) */
#define RBA_REG_FLASH0_HSMRRCT_ERR_POS                                     RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_HSMRRCT_ERR_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMRRCT_EOBM (RW) */
#define RBA_REG_FLASH0_HSMRRCT_EOBM_POS                                    RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_HSMRRCT_EOBM_LEN                                    RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_HSMRRCT_CNT (RWH) */
#define RBA_REG_FLASH0_HSMRRCT_CNT_POS                                     RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_HSMRRCT_CNT_LEN                                     RBA_REG_FLASH_UL(16)

/* RBA_REG_FLASH0_HSMRRD0_DATA (RH) */
#define RBA_REG_FLASH0_HSMRRD0_DATA_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_HSMRRD0_DATA_LEN                                    RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH0_HSMRRD1_DATA (RH) */
#define RBA_REG_FLASH0_HSMRRD1_DATA_POS                                    RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_HSMRRD1_DATA_LEN                                    RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH0_HSMRRAD_ADD (RWH) */
#define RBA_REG_FLASH0_HSMRRAD_ADD_POS                                     RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_HSMRRAD_ADD_LEN                                     RBA_REG_FLASH_UL(29)

/* RBA_REG_FLASH0_ACCEN1_RES (R) */
#define RBA_REG_FLASH0_ACCEN1_RES_POS                                      RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_ACCEN1_RES_LEN                                      RBA_REG_FLASH_UL(32)

/* RBA_REG_FLASH0_ACCEN0_EN0 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN0_POS                                      RBA_REG_FLASH_UL(0)
#define RBA_REG_FLASH0_ACCEN0_EN0_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN1 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN1_POS                                      RBA_REG_FLASH_UL(1)
#define RBA_REG_FLASH0_ACCEN0_EN1_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN2 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN2_POS                                      RBA_REG_FLASH_UL(2)
#define RBA_REG_FLASH0_ACCEN0_EN2_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN3 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN3_POS                                      RBA_REG_FLASH_UL(3)
#define RBA_REG_FLASH0_ACCEN0_EN3_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN4 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN4_POS                                      RBA_REG_FLASH_UL(4)
#define RBA_REG_FLASH0_ACCEN0_EN4_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN5 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN5_POS                                      RBA_REG_FLASH_UL(5)
#define RBA_REG_FLASH0_ACCEN0_EN5_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN6 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN6_POS                                      RBA_REG_FLASH_UL(6)
#define RBA_REG_FLASH0_ACCEN0_EN6_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN7 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN7_POS                                      RBA_REG_FLASH_UL(7)
#define RBA_REG_FLASH0_ACCEN0_EN7_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN8 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN8_POS                                      RBA_REG_FLASH_UL(8)
#define RBA_REG_FLASH0_ACCEN0_EN8_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN9 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN9_POS                                      RBA_REG_FLASH_UL(9)
#define RBA_REG_FLASH0_ACCEN0_EN9_LEN                                      RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN10 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN10_POS                                     RBA_REG_FLASH_UL(10)
#define RBA_REG_FLASH0_ACCEN0_EN10_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN11 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN11_POS                                     RBA_REG_FLASH_UL(11)
#define RBA_REG_FLASH0_ACCEN0_EN11_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN12 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN12_POS                                     RBA_REG_FLASH_UL(12)
#define RBA_REG_FLASH0_ACCEN0_EN12_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN13 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN13_POS                                     RBA_REG_FLASH_UL(13)
#define RBA_REG_FLASH0_ACCEN0_EN13_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN14 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN14_POS                                     RBA_REG_FLASH_UL(14)
#define RBA_REG_FLASH0_ACCEN0_EN14_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN15 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN15_POS                                     RBA_REG_FLASH_UL(15)
#define RBA_REG_FLASH0_ACCEN0_EN15_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN16 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN16_POS                                     RBA_REG_FLASH_UL(16)
#define RBA_REG_FLASH0_ACCEN0_EN16_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN17 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN17_POS                                     RBA_REG_FLASH_UL(17)
#define RBA_REG_FLASH0_ACCEN0_EN17_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN18 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN18_POS                                     RBA_REG_FLASH_UL(18)
#define RBA_REG_FLASH0_ACCEN0_EN18_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN19 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN19_POS                                     RBA_REG_FLASH_UL(19)
#define RBA_REG_FLASH0_ACCEN0_EN19_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN20 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN20_POS                                     RBA_REG_FLASH_UL(20)
#define RBA_REG_FLASH0_ACCEN0_EN20_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN21 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN21_POS                                     RBA_REG_FLASH_UL(21)
#define RBA_REG_FLASH0_ACCEN0_EN21_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN22 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN22_POS                                     RBA_REG_FLASH_UL(22)
#define RBA_REG_FLASH0_ACCEN0_EN22_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN23 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN23_POS                                     RBA_REG_FLASH_UL(23)
#define RBA_REG_FLASH0_ACCEN0_EN23_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN24 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN24_POS                                     RBA_REG_FLASH_UL(24)
#define RBA_REG_FLASH0_ACCEN0_EN24_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN25 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN25_POS                                     RBA_REG_FLASH_UL(25)
#define RBA_REG_FLASH0_ACCEN0_EN25_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN26 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN26_POS                                     RBA_REG_FLASH_UL(26)
#define RBA_REG_FLASH0_ACCEN0_EN26_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN27 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN27_POS                                     RBA_REG_FLASH_UL(27)
#define RBA_REG_FLASH0_ACCEN0_EN27_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN28 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN28_POS                                     RBA_REG_FLASH_UL(28)
#define RBA_REG_FLASH0_ACCEN0_EN28_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN29 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN29_POS                                     RBA_REG_FLASH_UL(29)
#define RBA_REG_FLASH0_ACCEN0_EN29_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN30 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN30_POS                                     RBA_REG_FLASH_UL(30)
#define RBA_REG_FLASH0_ACCEN0_EN30_LEN                                     RBA_REG_FLASH_UL(1)

/* RBA_REG_FLASH0_ACCEN0_EN31 (RW) */
#define RBA_REG_FLASH0_ACCEN0_EN31_POS                                     RBA_REG_FLASH_UL(31)
#define RBA_REG_FLASH0_ACCEN0_EN31_LEN                                     RBA_REG_FLASH_UL(1)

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
