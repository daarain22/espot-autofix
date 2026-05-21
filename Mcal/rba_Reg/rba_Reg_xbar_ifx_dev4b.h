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

 #ifndef RBA_XBAR_IFX_DEV4B_H
 #define RBA_XBAR_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_XBAR_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module XBAR on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 EXTCOND;                                         //[0xF8700000] : External Control Register D
    volatile uint32 ARBCOND;                                         //[0xF8700004] : Arbiter Control Register D
    volatile uint32 PRIOHD;                                          //[0xF8700008] : Arbiter Priority Register D
    volatile uint32 PRIOLD;                                          //[0xF870000C] : Arbiter Priority Register D
    volatile uint32 ERRADDRD;                                        //[0xF8700010] : Error/Debug Address Capture Register D
    volatile uint32 ERRD;                                            //[0xF8700014] : Error/Debug Capture Register D
    volatile uint32 DBCOND;                                          //[0xF8700018] : Debug Control Register D
    volatile uint32 DBADDD;                                          //[0xF870001C] : Debug Address Register D
    volatile uint32 DBMADDD;                                         //[0xF8700020] : Debug Mask Address Register D
    volatile uint32 RESERVED0[8];                                    //[0xF8700024...0xF8700043] : reserved space
    volatile uint32 ARBCON0;                                         //[0xF8700044] : Arbiter Control Register 0
    volatile uint32 PRIOH0;                                          //[0xF8700048] : Arbiter Priority Register 0
    volatile uint32 PRIOL0;                                          //[0xF870004C] : Arbiter Priority Register 0
    volatile uint32 ERRADDR0;                                        //[0xF8700050] : Error/Debug Address Capture Register 0
    volatile uint32 ERR0;                                            //[0xF8700054] : Error/Debug Capture Register 0
    volatile uint32 DBCON0;                                          //[0xF8700058] : Debug Control Register 0
    volatile uint32 DBADD0;                                          //[0xF870005C] : Debug Address Register 0
    volatile uint32 DBMADD0;                                         //[0xF8700060] : Debug Mask Address Register 0
    volatile uint32 RESERVED1[8];                                    //[0xF8700064...0xF8700083] : reserved space
    volatile uint32 ARBCON1;                                         //[0xF8700084] : Arbiter Control Register 1
    volatile uint32 PRIOH1;                                          //[0xF8700088] : Arbiter Priority Register 1
    volatile uint32 PRIOL1;                                          //[0xF870008C] : Arbiter Priority Register 1
    volatile uint32 ERRADDR1;                                        //[0xF8700090] : Error/Debug Address Capture Register 1
    volatile uint32 ERR1;                                            //[0xF8700094] : Error/Debug Capture Register 1
    volatile uint32 DBCON1;                                          //[0xF8700098] : Debug Control Register 1
    volatile uint32 DBADD1;                                          //[0xF870009C] : Debug Address Register 1
    volatile uint32 DBMADD1;                                         //[0xF87000A0] : Debug Mask Address Register 1
    volatile uint32 RESERVED2[8];                                    //[0xF87000A4...0xF87000C3] : reserved space
    volatile uint32 ARBCON2;                                         //[0xF87000C4] : Arbiter Control Register 2
    volatile uint32 PRIOH2;                                          //[0xF87000C8] : Arbiter Priority Register 2
    volatile uint32 PRIOL2;                                          //[0xF87000CC] : Arbiter Priority Register 2
    volatile uint32 ERRADDR2;                                        //[0xF87000D0] : Error/Debug Address Capture Register 2
    volatile uint32 ERR2;                                            //[0xF87000D4] : Error/Debug Capture Register 2
    volatile uint32 DBCON2;                                          //[0xF87000D8] : Debug Control Register 2
    volatile uint32 DBADD2;                                          //[0xF87000DC] : Debug Address Register 2
    volatile uint32 DBMADD2;                                         //[0xF87000E0] : Debug Mask Address Register 2
    volatile uint32 RESERVED3[24];                                   //[0xF87000E4...0xF8700143] : reserved space
    volatile uint32 ARBCON4;                                         //[0xF8700144] : Arbiter Control Register 4
    volatile uint32 PRIOH4;                                          //[0xF8700148] : Arbiter Priority Register 4
    volatile uint32 PRIOL4;                                          //[0xF870014C] : Arbiter Priority Register 4
    volatile uint32 ERRADDR4;                                        //[0xF8700150] : Error/Debug Address Capture Register 4
    volatile uint32 ERR4;                                            //[0xF8700154] : Error/Debug Capture Register 4
    volatile uint32 DBCON4;                                          //[0xF8700158] : Debug Control Register 4
    volatile uint32 DBADD4;                                          //[0xF870015C] : Debug Address Register 4
    volatile uint32 DBMADD4;                                         //[0xF8700160] : Debug Mask Address Register 4
    volatile uint32 RESERVED4[8];                                    //[0xF8700164...0xF8700183] : reserved space
    volatile uint32 ARBCON5;                                         //[0xF8700184] : Arbiter Control Register 5
    volatile uint32 PRIOH5;                                          //[0xF8700188] : Arbiter Priority Register 5
    volatile uint32 PRIOL5;                                          //[0xF870018C] : Arbiter Priority Register 5
    volatile uint32 ERRADDR5;                                        //[0xF8700190] : Error/Debug Address Capture Register 5
    volatile uint32 ERR5;                                            //[0xF8700194] : Error/Debug Capture Register 5
    volatile uint32 DBCON5;                                          //[0xF8700198] : Debug Control Register 5
    volatile uint32 DBADD5;                                          //[0xF870019C] : Debug Address Register 5
    volatile uint32 DBMADD5;                                         //[0xF87001A0] : Debug Mask Address Register 5
    volatile uint32 RESERVED5[8];                                    //[0xF87001A4...0xF87001C3] : reserved space
    volatile uint32 ARBCON6;                                         //[0xF87001C4] : Arbiter Control Register 6
    volatile uint32 PRIOH6;                                          //[0xF87001C8] : Arbiter Priority Register 6
    volatile uint32 PRIOL6;                                          //[0xF87001CC] : Arbiter Priority Register 6
    volatile uint32 ERRADDR6;                                        //[0xF87001D0] : Error/Debug Address Capture Register 6
    volatile uint32 ERR6;                                            //[0xF87001D4] : Error/Debug Capture Register 6
    volatile uint32 DBCON6;                                          //[0xF87001D8] : Debug Control Register 6
    volatile uint32 DBADD6;                                          //[0xF87001DC] : Debug Address Register 6
    volatile uint32 DBMADD6;                                         //[0xF87001E0] : Debug Mask Address Register 6
    volatile uint32 RESERVED6[8];                                    //[0xF87001E4...0xF8700203] : reserved space
    volatile uint32 ARBCON7;                                         //[0xF8700204] : Arbiter Control Register 7
    volatile uint32 PRIOH7;                                          //[0xF8700208] : Arbiter Priority Register 7
    volatile uint32 PRIOL7;                                          //[0xF870020C] : Arbiter Priority Register 7
    volatile uint32 ERRADDR7;                                        //[0xF8700210] : Error/Debug Address Capture Register 7
    volatile uint32 ERR7;                                            //[0xF8700214] : Error/Debug Capture Register 7
    volatile uint32 DBCON7;                                          //[0xF8700218] : Debug Control Register 7
    volatile uint32 DBADD7;                                          //[0xF870021C] : Debug Address Register 7
    volatile uint32 DBMADD7;                                         //[0xF8700220] : Debug Mask Address Register 7
    volatile uint32 RESERVED7[8];                                    //[0xF8700224...0xF8700243] : reserved space
    volatile uint32 ARBCON8;                                         //[0xF8700244] : Arbiter Control Register 8
    volatile uint32 PRIOH8;                                          //[0xF8700248] : Arbiter Priority Register 8
    volatile uint32 PRIOL8;                                          //[0xF870024C] : Arbiter Priority Register 8
    volatile uint32 ERRADDR8;                                        //[0xF8700250] : Error/Debug Address Capture Register 8
    volatile uint32 ERR8;                                            //[0xF8700254] : Error/Debug Capture Register 8
    volatile uint32 DBCON8;                                          //[0xF8700258] : Debug Control Register 8
    volatile uint32 DBADD8;                                          //[0xF870025C] : Debug Address Register 8
    volatile uint32 DBMADD8;                                         //[0xF8700260] : Debug Mask Address Register 8
    volatile uint32 RESERVED8[8];                                    //[0xF8700264...0xF8700283] : reserved space
    volatile uint32 ARBCON9;                                         //[0xF8700284] : Arbiter Control Register 9
    volatile uint32 PRIOH9;                                          //[0xF8700288] : Arbiter Priority Register 9
    volatile uint32 PRIOL9;                                          //[0xF870028C] : Arbiter Priority Register 9
    volatile uint32 ERRADDR9;                                        //[0xF8700290] : Error/Debug Address Capture Register 9
    volatile uint32 ERR9;                                            //[0xF8700294] : Error/Debug Capture Register 9
    volatile uint32 DBCON9;                                          //[0xF8700298] : Debug Control Register 9
    volatile uint32 DBADD9;                                          //[0xF870029C] : Debug Address Register 9
    volatile uint32 DBMADD9;                                         //[0xF87002A0] : Debug Mask Address Register 9
    volatile uint32 RESERVED9[8];                                    //[0xF87002A4...0xF87002C3] : reserved space
    volatile uint32 ARBCON10;                                        //[0xF87002C4] : Arbiter Control Register 10
    volatile uint32 PRIOH10;                                         //[0xF87002C8] : Arbiter Priority Register 10
    volatile uint32 PRIOL10;                                         //[0xF87002CC] : Arbiter Priority Register 10
    volatile uint32 ERRADDR10;                                       //[0xF87002D0] : Error/Debug Address Capture Register 10
    volatile uint32 ERR10;                                           //[0xF87002D4] : Error/Debug Capture Register 10
    volatile uint32 DBCON10;                                         //[0xF87002D8] : Debug Control Register 10
    volatile uint32 DBADD10;                                         //[0xF87002DC] : Debug Address Register 10
    volatile uint32 DBMADD10;                                        //[0xF87002E0] : Debug Mask Address Register 10
    volatile uint32 RESERVED10[73];                                  //[0xF87002E4...0xF8700407] : reserved space
    volatile uint32 ID;                                              //[0xF8700408] : Module Identification Register
    volatile uint32 DBSAT;                                           //[0xF870040C] : Debug Trigger Event Status Register
    volatile uint32 INTSAT;                                          //[0xF8700410] : Arbiter Interrupt Status Register
    volatile uint32 IDINTSAT;                                        //[0xF8700414] : Transaction ID Interrupt Status Register
    volatile uint32 IDINTEN;                                         //[0xF8700418] : Transaction ID Interrupt Enable Register
    volatile uint32 RESERVED11[55];                                  //[0xF870041C...0xF87004F7] : reserved space
    volatile uint32 ACCEN1;                                          //[0xF87004F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF87004FC] : Access Enable Register 0
} rba_Reg_XBAR_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_XBAR_tst XBAR            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_XBAR_EXTCOND_WFWD (RW) */
#define RBA_REG_XBAR_EXTCOND_WFWD_POS                                      RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_EXTCOND_WFWD_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_EXTCOND_FREQDISF (RW) */
#define RBA_REG_XBAR_EXTCOND_FREQDISF_POS                                  RBA_REG_XBAR_UL(6)
#define RBA_REG_XBAR_EXTCOND_FREQDISF_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_EXTCOND_NODELTR (RW) */
#define RBA_REG_XBAR_EXTCOND_NODELTR_POS                                   RBA_REG_XBAR_UL(9)
#define RBA_REG_XBAR_EXTCOND_NODELTR_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_EXTCOND_NORMW (RW) */
#define RBA_REG_XBAR_EXTCOND_NORMW_POS                                     RBA_REG_XBAR_UL(10)
#define RBA_REG_XBAR_EXTCOND_NORMW_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_EXTCOND_MAX_WS (RW) */
#define RBA_REG_XBAR_EXTCOND_MAX_WS_POS                                    RBA_REG_XBAR_UL(13)
#define RBA_REG_XBAR_EXTCOND_MAX_WS_LEN                                    RBA_REG_XBAR_UL(7)

/* RBA_REG_XBAR_ARBCOND_PRERREN (RW) */
#define RBA_REG_XBAR_ARBCOND_PRERREN_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ARBCOND_PRERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCOND_SCERREN (RW) */
#define RBA_REG_XBAR_ARBCOND_SCERREN_POS                                   RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ARBCOND_SCERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCOND_SETPRINT (RWH) */
#define RBA_REG_XBAR_ARBCOND_SETPRINT_POS                                  RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ARBCOND_SETPRINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCOND_SETSCINT (RWH) */
#define RBA_REG_XBAR_ARBCOND_SETSCINT_POS                                  RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_ARBCOND_SETSCINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCOND_INTACK (RWH) */
#define RBA_REG_XBAR_ARBCOND_INTACK_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ARBCOND_INTACK_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCOND_SPC (RW) */
#define RBA_REG_XBAR_ARBCOND_SPC_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_ARBCOND_SPC_LEN                                       RBA_REG_XBAR_UL(12)

/* RBA_REG_XBAR_PRIOHD_MASTER8 (RW) */
#define RBA_REG_XBAR_PRIOHD_MASTER8_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOHD_MASTER8_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOHD_MASTER9 (RW) */
#define RBA_REG_XBAR_PRIOHD_MASTER9_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_PRIOHD_MASTER9_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOHD_MASTER10 (RW) */
#define RBA_REG_XBAR_PRIOHD_MASTER10_POS                                   RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_PRIOHD_MASTER10_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOHD_MASTER11 (RW) */
#define RBA_REG_XBAR_PRIOHD_MASTER11_POS                                   RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_PRIOHD_MASTER11_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOHD_MASTER12 (RW) */
#define RBA_REG_XBAR_PRIOHD_MASTER12_POS                                   RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOHD_MASTER12_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOHD_MASTER13 (RW) */
#define RBA_REG_XBAR_PRIOHD_MASTER13_POS                                   RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOHD_MASTER13_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOLD_MASTER0 (RW) */
#define RBA_REG_XBAR_PRIOLD_MASTER0_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOLD_MASTER0_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOLD_MASTER4 (RW) */
#define RBA_REG_XBAR_PRIOLD_MASTER4_POS                                    RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOLD_MASTER4_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOLD_MASTER5 (RW) */
#define RBA_REG_XBAR_PRIOLD_MASTER5_POS                                    RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOLD_MASTER5_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOLD_MASTER6 (RW) */
#define RBA_REG_XBAR_PRIOLD_MASTER6_POS                                    RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_PRIOLD_MASTER6_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_ERRADDRD_ADDR (RH) */
#define RBA_REG_XBAR_ERRADDRD_ADDR_POS                                     RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERRADDRD_ADDR_LEN                                     RBA_REG_XBAR_UL(32)

/* RBA_REG_XBAR_ERRD_RD (RH) */
#define RBA_REG_XBAR_ERRD_RD_POS                                           RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERRD_RD_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERRD_WR (RH) */
#define RBA_REG_XBAR_ERRD_WR_POS                                           RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ERRD_WR_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERRD_SVM (RH) */
#define RBA_REG_XBAR_ERRD_SVM_POS                                          RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ERRD_SVM_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERRD_OPC (RH) */
#define RBA_REG_XBAR_ERRD_OPC_POS                                          RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ERRD_OPC_LEN                                          RBA_REG_XBAR_UL(4)

/* RBA_REG_XBAR_ERRD_TR_ID (RH) */
#define RBA_REG_XBAR_ERRD_TR_ID_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ERRD_TR_ID_LEN                                        RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERRD_ADDR_ECC (RH) */
#define RBA_REG_XBAR_ERRD_ADDR_ECC_POS                                     RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ERRD_ADDR_ECC_LEN                                     RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERRD_MCI_SBS (RH) */
#define RBA_REG_XBAR_ERRD_MCI_SBS_POS                                      RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_ERRD_MCI_SBS_LEN                                      RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_DBCOND_DBEN (R) */
#define RBA_REG_XBAR_DBCOND_DBEN_POS                                       RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBCOND_DBEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCOND_DBSAT (RH) */
#define RBA_REG_XBAR_DBCOND_DBSAT_POS                                      RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_DBCOND_DBSAT_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCOND_REARM (W) */
#define RBA_REG_XBAR_DBCOND_REARM_POS                                      RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBCOND_REARM_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCOND_SETDBEVT (W) */
#define RBA_REG_XBAR_DBCOND_SETDBEVT_POS                                   RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_DBCOND_SETDBEVT_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCOND_RDEN (RW) */
#define RBA_REG_XBAR_DBCOND_RDEN_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_DBCOND_RDEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCOND_WREN (RW) */
#define RBA_REG_XBAR_DBCOND_WREN_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_DBCOND_WREN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCOND_SVMEN (RW) */
#define RBA_REG_XBAR_DBCOND_SVMEN_POS                                      RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_DBCOND_SVMEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCOND_ADDEN (RW) */
#define RBA_REG_XBAR_DBCOND_ADDEN_POS                                      RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_DBCOND_ADDEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCOND_ERREN (RW) */
#define RBA_REG_XBAR_DBCOND_ERREN_POS                                      RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_DBCOND_ERREN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCOND_MASEN (RW) */
#define RBA_REG_XBAR_DBCOND_MASEN_POS                                      RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_DBCOND_MASEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCOND_MASTER (RW) */
#define RBA_REG_XBAR_DBCOND_MASTER_POS                                     RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_DBCOND_MASTER_LEN                                     RBA_REG_XBAR_UL(6)

/* RBA_REG_XBAR_DBADDD_ADDRESS (RW) */
#define RBA_REG_XBAR_DBADDD_ADDRESS_POS                                    RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBADDD_ADDRESS_LEN                                    RBA_REG_XBAR_UL(30)

/* RBA_REG_XBAR_DBMADDD_ADDRESS (RW) */
#define RBA_REG_XBAR_DBMADDD_ADDRESS_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBMADDD_ADDRESS_LEN                                   RBA_REG_XBAR_UL(32)

/* RBA_REG_XBAR_ARBCON0_PRERREN (RW) */
#define RBA_REG_XBAR_ARBCON0_PRERREN_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ARBCON0_PRERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON0_SCERREN (RW) */
#define RBA_REG_XBAR_ARBCON0_SCERREN_POS                                   RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ARBCON0_SCERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON0_SETPRINT (RWH) */
#define RBA_REG_XBAR_ARBCON0_SETPRINT_POS                                  RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ARBCON0_SETPRINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON0_SETSCINT (RWH) */
#define RBA_REG_XBAR_ARBCON0_SETSCINT_POS                                  RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_ARBCON0_SETSCINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON0_INTACK (RWH) */
#define RBA_REG_XBAR_ARBCON0_INTACK_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ARBCON0_INTACK_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON0_SPC (RW) */
#define RBA_REG_XBAR_ARBCON0_SPC_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_ARBCON0_SPC_LEN                                       RBA_REG_XBAR_UL(12)

/* RBA_REG_XBAR_PRIOH0_MASTER8 (RW) */
#define RBA_REG_XBAR_PRIOH0_MASTER8_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOH0_MASTER8_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH0_MASTER9 (RW) */
#define RBA_REG_XBAR_PRIOH0_MASTER9_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_PRIOH0_MASTER9_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH0_MASTER10 (RW) */
#define RBA_REG_XBAR_PRIOH0_MASTER10_POS                                   RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_PRIOH0_MASTER10_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH0_MASTER11 (RW) */
#define RBA_REG_XBAR_PRIOH0_MASTER11_POS                                   RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_PRIOH0_MASTER11_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH0_MASTER12 (RW) */
#define RBA_REG_XBAR_PRIOH0_MASTER12_POS                                   RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOH0_MASTER12_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH0_MASTER13 (RW) */
#define RBA_REG_XBAR_PRIOH0_MASTER13_POS                                   RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOH0_MASTER13_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL0_MASTER0 (RW) */
#define RBA_REG_XBAR_PRIOL0_MASTER0_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOL0_MASTER0_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL0_MASTER4 (RW) */
#define RBA_REG_XBAR_PRIOL0_MASTER4_POS                                    RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOL0_MASTER4_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL0_MASTER5 (RW) */
#define RBA_REG_XBAR_PRIOL0_MASTER5_POS                                    RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOL0_MASTER5_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL0_MASTER6 (RW) */
#define RBA_REG_XBAR_PRIOL0_MASTER6_POS                                    RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_PRIOL0_MASTER6_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_ERRADDR0_ADDR (RH) */
#define RBA_REG_XBAR_ERRADDR0_ADDR_POS                                     RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERRADDR0_ADDR_LEN                                     RBA_REG_XBAR_UL(32)

/* RBA_REG_XBAR_ERR0_RD (RH) */
#define RBA_REG_XBAR_ERR0_RD_POS                                           RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERR0_RD_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR0_WR (RH) */
#define RBA_REG_XBAR_ERR0_WR_POS                                           RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ERR0_WR_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR0_SVM (RH) */
#define RBA_REG_XBAR_ERR0_SVM_POS                                          RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ERR0_SVM_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR0_OPC (RH) */
#define RBA_REG_XBAR_ERR0_OPC_POS                                          RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ERR0_OPC_LEN                                          RBA_REG_XBAR_UL(4)

/* RBA_REG_XBAR_ERR0_TR_ID (RH) */
#define RBA_REG_XBAR_ERR0_TR_ID_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ERR0_TR_ID_LEN                                        RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR0_ADDR_ECC (RH) */
#define RBA_REG_XBAR_ERR0_ADDR_ECC_POS                                     RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ERR0_ADDR_ECC_LEN                                     RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR0_MCI_SBS (RH) */
#define RBA_REG_XBAR_ERR0_MCI_SBS_POS                                      RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_ERR0_MCI_SBS_LEN                                      RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_DBCON0_DBEN (R) */
#define RBA_REG_XBAR_DBCON0_DBEN_POS                                       RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBCON0_DBEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON0_DBSAT (RH) */
#define RBA_REG_XBAR_DBCON0_DBSAT_POS                                      RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_DBCON0_DBSAT_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON0_REARM (W) */
#define RBA_REG_XBAR_DBCON0_REARM_POS                                      RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBCON0_REARM_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON0_SETDBEVT (W) */
#define RBA_REG_XBAR_DBCON0_SETDBEVT_POS                                   RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_DBCON0_SETDBEVT_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON0_RDEN (RW) */
#define RBA_REG_XBAR_DBCON0_RDEN_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_DBCON0_RDEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON0_WREN (RW) */
#define RBA_REG_XBAR_DBCON0_WREN_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_DBCON0_WREN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON0_SVMEN (RW) */
#define RBA_REG_XBAR_DBCON0_SVMEN_POS                                      RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_DBCON0_SVMEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON0_ADDEN (RW) */
#define RBA_REG_XBAR_DBCON0_ADDEN_POS                                      RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_DBCON0_ADDEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON0_ERREN (RW) */
#define RBA_REG_XBAR_DBCON0_ERREN_POS                                      RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_DBCON0_ERREN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON0_MASEN (RW) */
#define RBA_REG_XBAR_DBCON0_MASEN_POS                                      RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_DBCON0_MASEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON0_MASTER (RW) */
#define RBA_REG_XBAR_DBCON0_MASTER_POS                                     RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_DBCON0_MASTER_LEN                                     RBA_REG_XBAR_UL(6)

/* RBA_REG_XBAR_DBADD0_ADDRESS (RW) */
#define RBA_REG_XBAR_DBADD0_ADDRESS_POS                                    RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBADD0_ADDRESS_LEN                                    RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBADD0_ONE (R) */
#define RBA_REG_XBAR_DBADD0_ONE_POS                                        RBA_REG_XBAR_UL(28)
#define RBA_REG_XBAR_DBADD0_ONE_LEN                                        RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_DBMADD0_ADDRESS (RW) */
#define RBA_REG_XBAR_DBMADD0_ADDRESS_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBMADD0_ADDRESS_LEN                                   RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBMADD0_ONE (R) */
#define RBA_REG_XBAR_DBMADD0_ONE_POS                                       RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_DBMADD0_ONE_LEN                                       RBA_REG_XBAR_UL(2)

/* RBA_REG_XBAR_ARBCON1_PRERREN (RW) */
#define RBA_REG_XBAR_ARBCON1_PRERREN_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ARBCON1_PRERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON1_SCERREN (RW) */
#define RBA_REG_XBAR_ARBCON1_SCERREN_POS                                   RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ARBCON1_SCERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON1_SETPRINT (RWH) */
#define RBA_REG_XBAR_ARBCON1_SETPRINT_POS                                  RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ARBCON1_SETPRINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON1_SETSCINT (RWH) */
#define RBA_REG_XBAR_ARBCON1_SETSCINT_POS                                  RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_ARBCON1_SETSCINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON1_INTACK (RWH) */
#define RBA_REG_XBAR_ARBCON1_INTACK_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ARBCON1_INTACK_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON1_SPC (RW) */
#define RBA_REG_XBAR_ARBCON1_SPC_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_ARBCON1_SPC_LEN                                       RBA_REG_XBAR_UL(12)

/* RBA_REG_XBAR_PRIOH1_MASTER8 (RW) */
#define RBA_REG_XBAR_PRIOH1_MASTER8_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOH1_MASTER8_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH1_MASTER9 (RW) */
#define RBA_REG_XBAR_PRIOH1_MASTER9_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_PRIOH1_MASTER9_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH1_MASTER10 (RW) */
#define RBA_REG_XBAR_PRIOH1_MASTER10_POS                                   RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_PRIOH1_MASTER10_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH1_MASTER11 (RW) */
#define RBA_REG_XBAR_PRIOH1_MASTER11_POS                                   RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_PRIOH1_MASTER11_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH1_MASTER12 (RW) */
#define RBA_REG_XBAR_PRIOH1_MASTER12_POS                                   RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOH1_MASTER12_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH1_MASTER13 (RW) */
#define RBA_REG_XBAR_PRIOH1_MASTER13_POS                                   RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOH1_MASTER13_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL1_MASTER0 (RW) */
#define RBA_REG_XBAR_PRIOL1_MASTER0_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOL1_MASTER0_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL1_MASTER4 (RW) */
#define RBA_REG_XBAR_PRIOL1_MASTER4_POS                                    RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOL1_MASTER4_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL1_MASTER5 (RW) */
#define RBA_REG_XBAR_PRIOL1_MASTER5_POS                                    RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOL1_MASTER5_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL1_MASTER6 (RW) */
#define RBA_REG_XBAR_PRIOL1_MASTER6_POS                                    RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_PRIOL1_MASTER6_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_ERRADDR1_ADDR (RH) */
#define RBA_REG_XBAR_ERRADDR1_ADDR_POS                                     RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERRADDR1_ADDR_LEN                                     RBA_REG_XBAR_UL(32)

/* RBA_REG_XBAR_ERR1_RD (RH) */
#define RBA_REG_XBAR_ERR1_RD_POS                                           RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERR1_RD_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR1_WR (RH) */
#define RBA_REG_XBAR_ERR1_WR_POS                                           RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ERR1_WR_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR1_SVM (RH) */
#define RBA_REG_XBAR_ERR1_SVM_POS                                          RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ERR1_SVM_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR1_OPC (RH) */
#define RBA_REG_XBAR_ERR1_OPC_POS                                          RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ERR1_OPC_LEN                                          RBA_REG_XBAR_UL(4)

/* RBA_REG_XBAR_ERR1_TR_ID (RH) */
#define RBA_REG_XBAR_ERR1_TR_ID_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ERR1_TR_ID_LEN                                        RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR1_ADDR_ECC (RH) */
#define RBA_REG_XBAR_ERR1_ADDR_ECC_POS                                     RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ERR1_ADDR_ECC_LEN                                     RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR1_MCI_SBS (RH) */
#define RBA_REG_XBAR_ERR1_MCI_SBS_POS                                      RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_ERR1_MCI_SBS_LEN                                      RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_DBCON1_DBEN (R) */
#define RBA_REG_XBAR_DBCON1_DBEN_POS                                       RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBCON1_DBEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON1_DBSAT (RH) */
#define RBA_REG_XBAR_DBCON1_DBSAT_POS                                      RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_DBCON1_DBSAT_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON1_REARM (W) */
#define RBA_REG_XBAR_DBCON1_REARM_POS                                      RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBCON1_REARM_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON1_SETDBEVT (W) */
#define RBA_REG_XBAR_DBCON1_SETDBEVT_POS                                   RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_DBCON1_SETDBEVT_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON1_RDEN (RW) */
#define RBA_REG_XBAR_DBCON1_RDEN_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_DBCON1_RDEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON1_WREN (RW) */
#define RBA_REG_XBAR_DBCON1_WREN_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_DBCON1_WREN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON1_SVMEN (RW) */
#define RBA_REG_XBAR_DBCON1_SVMEN_POS                                      RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_DBCON1_SVMEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON1_ADDEN (RW) */
#define RBA_REG_XBAR_DBCON1_ADDEN_POS                                      RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_DBCON1_ADDEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON1_ERREN (RW) */
#define RBA_REG_XBAR_DBCON1_ERREN_POS                                      RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_DBCON1_ERREN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON1_MASEN (RW) */
#define RBA_REG_XBAR_DBCON1_MASEN_POS                                      RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_DBCON1_MASEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON1_MASTER (RW) */
#define RBA_REG_XBAR_DBCON1_MASTER_POS                                     RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_DBCON1_MASTER_LEN                                     RBA_REG_XBAR_UL(6)

/* RBA_REG_XBAR_DBADD1_ADDRESS (RW) */
#define RBA_REG_XBAR_DBADD1_ADDRESS_POS                                    RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBADD1_ADDRESS_LEN                                    RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBADD1_ONE (R) */
#define RBA_REG_XBAR_DBADD1_ONE_POS                                        RBA_REG_XBAR_UL(29)
#define RBA_REG_XBAR_DBADD1_ONE_LEN                                        RBA_REG_XBAR_UL(2)

/* RBA_REG_XBAR_DBMADD1_ADDRESS (RW) */
#define RBA_REG_XBAR_DBMADD1_ADDRESS_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBMADD1_ADDRESS_LEN                                   RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBMADD1_ONE (R) */
#define RBA_REG_XBAR_DBMADD1_ONE_POS                                       RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_DBMADD1_ONE_LEN                                       RBA_REG_XBAR_UL(2)

/* RBA_REG_XBAR_ARBCON2_PRERREN (RW) */
#define RBA_REG_XBAR_ARBCON2_PRERREN_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ARBCON2_PRERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON2_SCERREN (RW) */
#define RBA_REG_XBAR_ARBCON2_SCERREN_POS                                   RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ARBCON2_SCERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON2_SETPRINT (RWH) */
#define RBA_REG_XBAR_ARBCON2_SETPRINT_POS                                  RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ARBCON2_SETPRINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON2_SETSCINT (RWH) */
#define RBA_REG_XBAR_ARBCON2_SETSCINT_POS                                  RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_ARBCON2_SETSCINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON2_INTACK (RWH) */
#define RBA_REG_XBAR_ARBCON2_INTACK_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ARBCON2_INTACK_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON2_SPC (RW) */
#define RBA_REG_XBAR_ARBCON2_SPC_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_ARBCON2_SPC_LEN                                       RBA_REG_XBAR_UL(12)

/* RBA_REG_XBAR_PRIOH2_MASTER8 (RW) */
#define RBA_REG_XBAR_PRIOH2_MASTER8_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOH2_MASTER8_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH2_MASTER9 (RW) */
#define RBA_REG_XBAR_PRIOH2_MASTER9_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_PRIOH2_MASTER9_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH2_MASTER10 (RW) */
#define RBA_REG_XBAR_PRIOH2_MASTER10_POS                                   RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_PRIOH2_MASTER10_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH2_MASTER11 (RW) */
#define RBA_REG_XBAR_PRIOH2_MASTER11_POS                                   RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_PRIOH2_MASTER11_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH2_MASTER12 (RW) */
#define RBA_REG_XBAR_PRIOH2_MASTER12_POS                                   RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOH2_MASTER12_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH2_MASTER13 (RW) */
#define RBA_REG_XBAR_PRIOH2_MASTER13_POS                                   RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOH2_MASTER13_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL2_MASTER0 (RW) */
#define RBA_REG_XBAR_PRIOL2_MASTER0_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOL2_MASTER0_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL2_MASTER4 (RW) */
#define RBA_REG_XBAR_PRIOL2_MASTER4_POS                                    RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOL2_MASTER4_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL2_MASTER5 (RW) */
#define RBA_REG_XBAR_PRIOL2_MASTER5_POS                                    RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOL2_MASTER5_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL2_MASTER6 (RW) */
#define RBA_REG_XBAR_PRIOL2_MASTER6_POS                                    RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_PRIOL2_MASTER6_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_ERRADDR2_ADDR (RH) */
#define RBA_REG_XBAR_ERRADDR2_ADDR_POS                                     RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERRADDR2_ADDR_LEN                                     RBA_REG_XBAR_UL(32)

/* RBA_REG_XBAR_ERR2_RD (RH) */
#define RBA_REG_XBAR_ERR2_RD_POS                                           RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERR2_RD_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR2_WR (RH) */
#define RBA_REG_XBAR_ERR2_WR_POS                                           RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ERR2_WR_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR2_SVM (RH) */
#define RBA_REG_XBAR_ERR2_SVM_POS                                          RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ERR2_SVM_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR2_OPC (RH) */
#define RBA_REG_XBAR_ERR2_OPC_POS                                          RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ERR2_OPC_LEN                                          RBA_REG_XBAR_UL(4)

/* RBA_REG_XBAR_ERR2_TR_ID (RH) */
#define RBA_REG_XBAR_ERR2_TR_ID_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ERR2_TR_ID_LEN                                        RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR2_ADDR_ECC (RH) */
#define RBA_REG_XBAR_ERR2_ADDR_ECC_POS                                     RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ERR2_ADDR_ECC_LEN                                     RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR2_MCI_SBS (RH) */
#define RBA_REG_XBAR_ERR2_MCI_SBS_POS                                      RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_ERR2_MCI_SBS_LEN                                      RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_DBCON2_DBEN (R) */
#define RBA_REG_XBAR_DBCON2_DBEN_POS                                       RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBCON2_DBEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON2_DBSAT (RH) */
#define RBA_REG_XBAR_DBCON2_DBSAT_POS                                      RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_DBCON2_DBSAT_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON2_REARM (W) */
#define RBA_REG_XBAR_DBCON2_REARM_POS                                      RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBCON2_REARM_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON2_SETDBEVT (W) */
#define RBA_REG_XBAR_DBCON2_SETDBEVT_POS                                   RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_DBCON2_SETDBEVT_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON2_RDEN (RW) */
#define RBA_REG_XBAR_DBCON2_RDEN_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_DBCON2_RDEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON2_WREN (RW) */
#define RBA_REG_XBAR_DBCON2_WREN_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_DBCON2_WREN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON2_SVMEN (RW) */
#define RBA_REG_XBAR_DBCON2_SVMEN_POS                                      RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_DBCON2_SVMEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON2_ADDEN (RW) */
#define RBA_REG_XBAR_DBCON2_ADDEN_POS                                      RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_DBCON2_ADDEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON2_ERREN (RW) */
#define RBA_REG_XBAR_DBCON2_ERREN_POS                                      RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_DBCON2_ERREN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON2_MASEN (RW) */
#define RBA_REG_XBAR_DBCON2_MASEN_POS                                      RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_DBCON2_MASEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON2_MASTER (RW) */
#define RBA_REG_XBAR_DBCON2_MASTER_POS                                     RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_DBCON2_MASTER_LEN                                     RBA_REG_XBAR_UL(6)

/* RBA_REG_XBAR_DBADD2_ADDRESS (RW) */
#define RBA_REG_XBAR_DBADD2_ADDRESS_POS                                    RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBADD2_ADDRESS_LEN                                    RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBADD2_ONE (R) */
#define RBA_REG_XBAR_DBADD2_ONE_POS                                        RBA_REG_XBAR_UL(28)
#define RBA_REG_XBAR_DBADD2_ONE_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBMADD2_ADDRESS (RW) */
#define RBA_REG_XBAR_DBMADD2_ADDRESS_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBMADD2_ADDRESS_LEN                                   RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBMADD2_ONE (R) */
#define RBA_REG_XBAR_DBMADD2_ONE_POS                                       RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_DBMADD2_ONE_LEN                                       RBA_REG_XBAR_UL(2)

/* RBA_REG_XBAR_ARBCON4_PRERREN (RW) */
#define RBA_REG_XBAR_ARBCON4_PRERREN_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ARBCON4_PRERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON4_SCERREN (RW) */
#define RBA_REG_XBAR_ARBCON4_SCERREN_POS                                   RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ARBCON4_SCERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON4_SETPRINT (RWH) */
#define RBA_REG_XBAR_ARBCON4_SETPRINT_POS                                  RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ARBCON4_SETPRINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON4_SETSCINT (RWH) */
#define RBA_REG_XBAR_ARBCON4_SETSCINT_POS                                  RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_ARBCON4_SETSCINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON4_INTACK (RWH) */
#define RBA_REG_XBAR_ARBCON4_INTACK_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ARBCON4_INTACK_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON4_SPC (RW) */
#define RBA_REG_XBAR_ARBCON4_SPC_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_ARBCON4_SPC_LEN                                       RBA_REG_XBAR_UL(12)

/* RBA_REG_XBAR_PRIOH4_MASTER8 (RW) */
#define RBA_REG_XBAR_PRIOH4_MASTER8_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOH4_MASTER8_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH4_MASTER9 (RW) */
#define RBA_REG_XBAR_PRIOH4_MASTER9_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_PRIOH4_MASTER9_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH4_MASTER10 (RW) */
#define RBA_REG_XBAR_PRIOH4_MASTER10_POS                                   RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_PRIOH4_MASTER10_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH4_MASTER11 (RW) */
#define RBA_REG_XBAR_PRIOH4_MASTER11_POS                                   RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_PRIOH4_MASTER11_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH4_MASTER12 (RW) */
#define RBA_REG_XBAR_PRIOH4_MASTER12_POS                                   RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOH4_MASTER12_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH4_MASTER13 (RW) */
#define RBA_REG_XBAR_PRIOH4_MASTER13_POS                                   RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOH4_MASTER13_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL4_MASTER0 (RW) */
#define RBA_REG_XBAR_PRIOL4_MASTER0_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOL4_MASTER0_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL4_MASTER4 (RW) */
#define RBA_REG_XBAR_PRIOL4_MASTER4_POS                                    RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOL4_MASTER4_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL4_MASTER5 (RW) */
#define RBA_REG_XBAR_PRIOL4_MASTER5_POS                                    RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOL4_MASTER5_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL4_MASTER6 (RW) */
#define RBA_REG_XBAR_PRIOL4_MASTER6_POS                                    RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_PRIOL4_MASTER6_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_ERRADDR4_ADDR (RH) */
#define RBA_REG_XBAR_ERRADDR4_ADDR_POS                                     RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERRADDR4_ADDR_LEN                                     RBA_REG_XBAR_UL(32)

/* RBA_REG_XBAR_ERR4_RD (RH) */
#define RBA_REG_XBAR_ERR4_RD_POS                                           RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERR4_RD_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR4_WR (RH) */
#define RBA_REG_XBAR_ERR4_WR_POS                                           RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ERR4_WR_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR4_SVM (RH) */
#define RBA_REG_XBAR_ERR4_SVM_POS                                          RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ERR4_SVM_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR4_OPC (RH) */
#define RBA_REG_XBAR_ERR4_OPC_POS                                          RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ERR4_OPC_LEN                                          RBA_REG_XBAR_UL(4)

/* RBA_REG_XBAR_ERR4_TR_ID (RH) */
#define RBA_REG_XBAR_ERR4_TR_ID_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ERR4_TR_ID_LEN                                        RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR4_ADDR_ECC (RH) */
#define RBA_REG_XBAR_ERR4_ADDR_ECC_POS                                     RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ERR4_ADDR_ECC_LEN                                     RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR4_MCI_SBS (RH) */
#define RBA_REG_XBAR_ERR4_MCI_SBS_POS                                      RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_ERR4_MCI_SBS_LEN                                      RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_DBCON4_DBEN (R) */
#define RBA_REG_XBAR_DBCON4_DBEN_POS                                       RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBCON4_DBEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON4_DBSAT (RH) */
#define RBA_REG_XBAR_DBCON4_DBSAT_POS                                      RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_DBCON4_DBSAT_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON4_REARM (W) */
#define RBA_REG_XBAR_DBCON4_REARM_POS                                      RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBCON4_REARM_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON4_SETDBEVT (W) */
#define RBA_REG_XBAR_DBCON4_SETDBEVT_POS                                   RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_DBCON4_SETDBEVT_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON4_RDEN (RW) */
#define RBA_REG_XBAR_DBCON4_RDEN_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_DBCON4_RDEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON4_WREN (RW) */
#define RBA_REG_XBAR_DBCON4_WREN_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_DBCON4_WREN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON4_SVMEN (RW) */
#define RBA_REG_XBAR_DBCON4_SVMEN_POS                                      RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_DBCON4_SVMEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON4_ADDEN (RW) */
#define RBA_REG_XBAR_DBCON4_ADDEN_POS                                      RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_DBCON4_ADDEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON4_ERREN (RW) */
#define RBA_REG_XBAR_DBCON4_ERREN_POS                                      RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_DBCON4_ERREN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON4_MASEN (RW) */
#define RBA_REG_XBAR_DBCON4_MASEN_POS                                      RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_DBCON4_MASEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON4_MASTER (RW) */
#define RBA_REG_XBAR_DBCON4_MASTER_POS                                     RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_DBCON4_MASTER_LEN                                     RBA_REG_XBAR_UL(6)

/* RBA_REG_XBAR_DBADD4_ADDRESS (RW) */
#define RBA_REG_XBAR_DBADD4_ADDRESS_POS                                    RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBADD4_ADDRESS_LEN                                    RBA_REG_XBAR_UL(29)

/* RBA_REG_XBAR_DBADD4_ONE (R) */
#define RBA_REG_XBAR_DBADD4_ONE_POS                                        RBA_REG_XBAR_UL(31)
#define RBA_REG_XBAR_DBADD4_ONE_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBMADD4_ADDRESS (RW) */
#define RBA_REG_XBAR_DBMADD4_ADDRESS_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBMADD4_ADDRESS_LEN                                   RBA_REG_XBAR_UL(29)

/* RBA_REG_XBAR_DBMADD4_ONE (R) */
#define RBA_REG_XBAR_DBMADD4_ONE_POS                                       RBA_REG_XBAR_UL(31)
#define RBA_REG_XBAR_DBMADD4_ONE_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON5_PRERREN (RW) */
#define RBA_REG_XBAR_ARBCON5_PRERREN_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ARBCON5_PRERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON5_SCERREN (RW) */
#define RBA_REG_XBAR_ARBCON5_SCERREN_POS                                   RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ARBCON5_SCERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON5_SETPRINT (RWH) */
#define RBA_REG_XBAR_ARBCON5_SETPRINT_POS                                  RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ARBCON5_SETPRINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON5_SETSCINT (RWH) */
#define RBA_REG_XBAR_ARBCON5_SETSCINT_POS                                  RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_ARBCON5_SETSCINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON5_INTACK (RWH) */
#define RBA_REG_XBAR_ARBCON5_INTACK_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ARBCON5_INTACK_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON5_SPC (RW) */
#define RBA_REG_XBAR_ARBCON5_SPC_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_ARBCON5_SPC_LEN                                       RBA_REG_XBAR_UL(12)

/* RBA_REG_XBAR_PRIOH5_MASTER8 (RW) */
#define RBA_REG_XBAR_PRIOH5_MASTER8_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOH5_MASTER8_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH5_MASTER9 (RW) */
#define RBA_REG_XBAR_PRIOH5_MASTER9_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_PRIOH5_MASTER9_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH5_MASTER10 (RW) */
#define RBA_REG_XBAR_PRIOH5_MASTER10_POS                                   RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_PRIOH5_MASTER10_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH5_MASTER11 (RW) */
#define RBA_REG_XBAR_PRIOH5_MASTER11_POS                                   RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_PRIOH5_MASTER11_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH5_MASTER12 (RW) */
#define RBA_REG_XBAR_PRIOH5_MASTER12_POS                                   RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOH5_MASTER12_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH5_MASTER13 (RW) */
#define RBA_REG_XBAR_PRIOH5_MASTER13_POS                                   RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOH5_MASTER13_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL5_MASTER0 (RW) */
#define RBA_REG_XBAR_PRIOL5_MASTER0_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOL5_MASTER0_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL5_MASTER4 (RW) */
#define RBA_REG_XBAR_PRIOL5_MASTER4_POS                                    RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOL5_MASTER4_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL5_MASTER5 (RW) */
#define RBA_REG_XBAR_PRIOL5_MASTER5_POS                                    RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOL5_MASTER5_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL5_MASTER6 (RW) */
#define RBA_REG_XBAR_PRIOL5_MASTER6_POS                                    RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_PRIOL5_MASTER6_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_ERRADDR5_ADDR (RH) */
#define RBA_REG_XBAR_ERRADDR5_ADDR_POS                                     RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERRADDR5_ADDR_LEN                                     RBA_REG_XBAR_UL(32)

/* RBA_REG_XBAR_ERR5_RD (RH) */
#define RBA_REG_XBAR_ERR5_RD_POS                                           RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERR5_RD_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR5_WR (RH) */
#define RBA_REG_XBAR_ERR5_WR_POS                                           RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ERR5_WR_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR5_SVM (RH) */
#define RBA_REG_XBAR_ERR5_SVM_POS                                          RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ERR5_SVM_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR5_OPC (RH) */
#define RBA_REG_XBAR_ERR5_OPC_POS                                          RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ERR5_OPC_LEN                                          RBA_REG_XBAR_UL(4)

/* RBA_REG_XBAR_ERR5_TR_ID (RH) */
#define RBA_REG_XBAR_ERR5_TR_ID_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ERR5_TR_ID_LEN                                        RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR5_ADDR_ECC (RH) */
#define RBA_REG_XBAR_ERR5_ADDR_ECC_POS                                     RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ERR5_ADDR_ECC_LEN                                     RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR5_MCI_SBS (RH) */
#define RBA_REG_XBAR_ERR5_MCI_SBS_POS                                      RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_ERR5_MCI_SBS_LEN                                      RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_DBCON5_DBEN (R) */
#define RBA_REG_XBAR_DBCON5_DBEN_POS                                       RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBCON5_DBEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON5_DBSAT (RH) */
#define RBA_REG_XBAR_DBCON5_DBSAT_POS                                      RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_DBCON5_DBSAT_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON5_REARM (W) */
#define RBA_REG_XBAR_DBCON5_REARM_POS                                      RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBCON5_REARM_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON5_SETDBEVT (W) */
#define RBA_REG_XBAR_DBCON5_SETDBEVT_POS                                   RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_DBCON5_SETDBEVT_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON5_RDEN (RW) */
#define RBA_REG_XBAR_DBCON5_RDEN_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_DBCON5_RDEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON5_WREN (RW) */
#define RBA_REG_XBAR_DBCON5_WREN_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_DBCON5_WREN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON5_SVMEN (RW) */
#define RBA_REG_XBAR_DBCON5_SVMEN_POS                                      RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_DBCON5_SVMEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON5_ADDEN (RW) */
#define RBA_REG_XBAR_DBCON5_ADDEN_POS                                      RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_DBCON5_ADDEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON5_ERREN (RW) */
#define RBA_REG_XBAR_DBCON5_ERREN_POS                                      RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_DBCON5_ERREN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON5_MASEN (RW) */
#define RBA_REG_XBAR_DBCON5_MASEN_POS                                      RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_DBCON5_MASEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON5_MASTER (RW) */
#define RBA_REG_XBAR_DBCON5_MASTER_POS                                     RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_DBCON5_MASTER_LEN                                     RBA_REG_XBAR_UL(6)

/* RBA_REG_XBAR_DBADD5_ADDRESS (RW) */
#define RBA_REG_XBAR_DBADD5_ADDRESS_POS                                    RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBADD5_ADDRESS_LEN                                    RBA_REG_XBAR_UL(29)

/* RBA_REG_XBAR_DBADD5_ONE (R) */
#define RBA_REG_XBAR_DBADD5_ONE_POS                                        RBA_REG_XBAR_UL(31)
#define RBA_REG_XBAR_DBADD5_ONE_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBMADD5_ADDRESS (RW) */
#define RBA_REG_XBAR_DBMADD5_ADDRESS_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBMADD5_ADDRESS_LEN                                   RBA_REG_XBAR_UL(29)

/* RBA_REG_XBAR_DBMADD5_ONE (R) */
#define RBA_REG_XBAR_DBMADD5_ONE_POS                                       RBA_REG_XBAR_UL(31)
#define RBA_REG_XBAR_DBMADD5_ONE_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON6_PRERREN (RW) */
#define RBA_REG_XBAR_ARBCON6_PRERREN_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ARBCON6_PRERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON6_SCERREN (RW) */
#define RBA_REG_XBAR_ARBCON6_SCERREN_POS                                   RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ARBCON6_SCERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON6_SETPRINT (RWH) */
#define RBA_REG_XBAR_ARBCON6_SETPRINT_POS                                  RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ARBCON6_SETPRINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON6_SETSCINT (RWH) */
#define RBA_REG_XBAR_ARBCON6_SETSCINT_POS                                  RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_ARBCON6_SETSCINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON6_INTACK (RWH) */
#define RBA_REG_XBAR_ARBCON6_INTACK_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ARBCON6_INTACK_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON6_SPC (RW) */
#define RBA_REG_XBAR_ARBCON6_SPC_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_ARBCON6_SPC_LEN                                       RBA_REG_XBAR_UL(12)

/* RBA_REG_XBAR_PRIOH6_MASTER8 (RW) */
#define RBA_REG_XBAR_PRIOH6_MASTER8_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOH6_MASTER8_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH6_MASTER9 (RW) */
#define RBA_REG_XBAR_PRIOH6_MASTER9_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_PRIOH6_MASTER9_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH6_MASTER10 (RW) */
#define RBA_REG_XBAR_PRIOH6_MASTER10_POS                                   RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_PRIOH6_MASTER10_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH6_MASTER11 (RW) */
#define RBA_REG_XBAR_PRIOH6_MASTER11_POS                                   RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_PRIOH6_MASTER11_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH6_MASTER12 (RW) */
#define RBA_REG_XBAR_PRIOH6_MASTER12_POS                                   RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOH6_MASTER12_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH6_MASTER13 (RW) */
#define RBA_REG_XBAR_PRIOH6_MASTER13_POS                                   RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOH6_MASTER13_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL6_MASTER0 (RW) */
#define RBA_REG_XBAR_PRIOL6_MASTER0_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOL6_MASTER0_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL6_MASTER4 (RW) */
#define RBA_REG_XBAR_PRIOL6_MASTER4_POS                                    RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOL6_MASTER4_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL6_MASTER5 (RW) */
#define RBA_REG_XBAR_PRIOL6_MASTER5_POS                                    RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOL6_MASTER5_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL6_MASTER6 (RW) */
#define RBA_REG_XBAR_PRIOL6_MASTER6_POS                                    RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_PRIOL6_MASTER6_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_ERRADDR6_ADDR (RH) */
#define RBA_REG_XBAR_ERRADDR6_ADDR_POS                                     RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERRADDR6_ADDR_LEN                                     RBA_REG_XBAR_UL(32)

/* RBA_REG_XBAR_ERR6_RD (RH) */
#define RBA_REG_XBAR_ERR6_RD_POS                                           RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERR6_RD_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR6_WR (RH) */
#define RBA_REG_XBAR_ERR6_WR_POS                                           RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ERR6_WR_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR6_SVM (RH) */
#define RBA_REG_XBAR_ERR6_SVM_POS                                          RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ERR6_SVM_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR6_OPC (RH) */
#define RBA_REG_XBAR_ERR6_OPC_POS                                          RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ERR6_OPC_LEN                                          RBA_REG_XBAR_UL(4)

/* RBA_REG_XBAR_ERR6_TR_ID (RH) */
#define RBA_REG_XBAR_ERR6_TR_ID_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ERR6_TR_ID_LEN                                        RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR6_ADDR_ECC (RH) */
#define RBA_REG_XBAR_ERR6_ADDR_ECC_POS                                     RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ERR6_ADDR_ECC_LEN                                     RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR6_MCI_SBS (RH) */
#define RBA_REG_XBAR_ERR6_MCI_SBS_POS                                      RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_ERR6_MCI_SBS_LEN                                      RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_DBCON6_DBEN (R) */
#define RBA_REG_XBAR_DBCON6_DBEN_POS                                       RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBCON6_DBEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON6_DBSAT (RH) */
#define RBA_REG_XBAR_DBCON6_DBSAT_POS                                      RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_DBCON6_DBSAT_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON6_REARM (W) */
#define RBA_REG_XBAR_DBCON6_REARM_POS                                      RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBCON6_REARM_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON6_SETDBEVT (W) */
#define RBA_REG_XBAR_DBCON6_SETDBEVT_POS                                   RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_DBCON6_SETDBEVT_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON6_RDEN (RW) */
#define RBA_REG_XBAR_DBCON6_RDEN_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_DBCON6_RDEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON6_WREN (RW) */
#define RBA_REG_XBAR_DBCON6_WREN_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_DBCON6_WREN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON6_SVMEN (RW) */
#define RBA_REG_XBAR_DBCON6_SVMEN_POS                                      RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_DBCON6_SVMEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON6_ADDEN (RW) */
#define RBA_REG_XBAR_DBCON6_ADDEN_POS                                      RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_DBCON6_ADDEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON6_ERREN (RW) */
#define RBA_REG_XBAR_DBCON6_ERREN_POS                                      RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_DBCON6_ERREN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON6_MASEN (RW) */
#define RBA_REG_XBAR_DBCON6_MASEN_POS                                      RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_DBCON6_MASEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON6_MASTER (RW) */
#define RBA_REG_XBAR_DBCON6_MASTER_POS                                     RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_DBCON6_MASTER_LEN                                     RBA_REG_XBAR_UL(6)

/* RBA_REG_XBAR_DBADD6_ADDRESS0 (RW) */
#define RBA_REG_XBAR_DBADD6_ADDRESS0_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBADD6_ADDRESS0_LEN                                   RBA_REG_XBAR_UL(25)

/* RBA_REG_XBAR_DBADD6_ONE0 (R) */
#define RBA_REG_XBAR_DBADD6_ONE0_POS                                       RBA_REG_XBAR_UL(27)
#define RBA_REG_XBAR_DBADD6_ONE0_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBADD6_ADDRESS1 (RW) */
#define RBA_REG_XBAR_DBADD6_ADDRESS1_POS                                   RBA_REG_XBAR_UL(28)
#define RBA_REG_XBAR_DBADD6_ADDRESS1_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_DBADD6_ONE1 (R) */
#define RBA_REG_XBAR_DBADD6_ONE1_POS                                       RBA_REG_XBAR_UL(31)
#define RBA_REG_XBAR_DBADD6_ONE1_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBMADD6_ADDRESS (RW) */
#define RBA_REG_XBAR_DBMADD6_ADDRESS_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBMADD6_ADDRESS_LEN                                   RBA_REG_XBAR_UL(25)

/* RBA_REG_XBAR_DBMADD6_ONE (R) */
#define RBA_REG_XBAR_DBMADD6_ONE_POS                                       RBA_REG_XBAR_UL(27)
#define RBA_REG_XBAR_DBMADD6_ONE_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON7_PRERREN (RW) */
#define RBA_REG_XBAR_ARBCON7_PRERREN_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ARBCON7_PRERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON7_SCERREN (RW) */
#define RBA_REG_XBAR_ARBCON7_SCERREN_POS                                   RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ARBCON7_SCERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON7_SETPRINT (RWH) */
#define RBA_REG_XBAR_ARBCON7_SETPRINT_POS                                  RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ARBCON7_SETPRINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON7_SETSCINT (RWH) */
#define RBA_REG_XBAR_ARBCON7_SETSCINT_POS                                  RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_ARBCON7_SETSCINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON7_INTACK (RWH) */
#define RBA_REG_XBAR_ARBCON7_INTACK_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ARBCON7_INTACK_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON7_SPC (RW) */
#define RBA_REG_XBAR_ARBCON7_SPC_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_ARBCON7_SPC_LEN                                       RBA_REG_XBAR_UL(12)

/* RBA_REG_XBAR_PRIOH7_MASTER8 (RW) */
#define RBA_REG_XBAR_PRIOH7_MASTER8_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOH7_MASTER8_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH7_MASTER9 (RW) */
#define RBA_REG_XBAR_PRIOH7_MASTER9_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_PRIOH7_MASTER9_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH7_MASTER10 (RW) */
#define RBA_REG_XBAR_PRIOH7_MASTER10_POS                                   RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_PRIOH7_MASTER10_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH7_MASTER11 (RW) */
#define RBA_REG_XBAR_PRIOH7_MASTER11_POS                                   RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_PRIOH7_MASTER11_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH7_MASTER12 (RW) */
#define RBA_REG_XBAR_PRIOH7_MASTER12_POS                                   RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOH7_MASTER12_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH7_MASTER13 (RW) */
#define RBA_REG_XBAR_PRIOH7_MASTER13_POS                                   RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOH7_MASTER13_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL7_MASTER0 (RW) */
#define RBA_REG_XBAR_PRIOL7_MASTER0_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOL7_MASTER0_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL7_MASTER4 (RW) */
#define RBA_REG_XBAR_PRIOL7_MASTER4_POS                                    RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOL7_MASTER4_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL7_MASTER5 (RW) */
#define RBA_REG_XBAR_PRIOL7_MASTER5_POS                                    RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOL7_MASTER5_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL7_MASTER6 (RW) */
#define RBA_REG_XBAR_PRIOL7_MASTER6_POS                                    RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_PRIOL7_MASTER6_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_ERRADDR7_ADDR (RH) */
#define RBA_REG_XBAR_ERRADDR7_ADDR_POS                                     RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERRADDR7_ADDR_LEN                                     RBA_REG_XBAR_UL(32)

/* RBA_REG_XBAR_ERR7_RD (RH) */
#define RBA_REG_XBAR_ERR7_RD_POS                                           RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERR7_RD_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR7_WR (RH) */
#define RBA_REG_XBAR_ERR7_WR_POS                                           RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ERR7_WR_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR7_SVM (RH) */
#define RBA_REG_XBAR_ERR7_SVM_POS                                          RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ERR7_SVM_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR7_OPC (RH) */
#define RBA_REG_XBAR_ERR7_OPC_POS                                          RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ERR7_OPC_LEN                                          RBA_REG_XBAR_UL(4)

/* RBA_REG_XBAR_ERR7_TR_ID (RH) */
#define RBA_REG_XBAR_ERR7_TR_ID_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ERR7_TR_ID_LEN                                        RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR7_ADDR_ECC (RH) */
#define RBA_REG_XBAR_ERR7_ADDR_ECC_POS                                     RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ERR7_ADDR_ECC_LEN                                     RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR7_MCI_SBS (RH) */
#define RBA_REG_XBAR_ERR7_MCI_SBS_POS                                      RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_ERR7_MCI_SBS_LEN                                      RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_DBCON7_DBEN (R) */
#define RBA_REG_XBAR_DBCON7_DBEN_POS                                       RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBCON7_DBEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON7_DBSAT (RH) */
#define RBA_REG_XBAR_DBCON7_DBSAT_POS                                      RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_DBCON7_DBSAT_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON7_REARM (W) */
#define RBA_REG_XBAR_DBCON7_REARM_POS                                      RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBCON7_REARM_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON7_SETDBEVT (W) */
#define RBA_REG_XBAR_DBCON7_SETDBEVT_POS                                   RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_DBCON7_SETDBEVT_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON7_RDEN (RW) */
#define RBA_REG_XBAR_DBCON7_RDEN_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_DBCON7_RDEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON7_WREN (RW) */
#define RBA_REG_XBAR_DBCON7_WREN_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_DBCON7_WREN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON7_SVMEN (RW) */
#define RBA_REG_XBAR_DBCON7_SVMEN_POS                                      RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_DBCON7_SVMEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON7_ADDEN (RW) */
#define RBA_REG_XBAR_DBCON7_ADDEN_POS                                      RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_DBCON7_ADDEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON7_ERREN (RW) */
#define RBA_REG_XBAR_DBCON7_ERREN_POS                                      RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_DBCON7_ERREN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON7_MASEN (RW) */
#define RBA_REG_XBAR_DBCON7_MASEN_POS                                      RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_DBCON7_MASEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON7_MASTER (RW) */
#define RBA_REG_XBAR_DBCON7_MASTER_POS                                     RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_DBCON7_MASTER_LEN                                     RBA_REG_XBAR_UL(6)

/* RBA_REG_XBAR_DBADD7_ADDRESS0 (RW) */
#define RBA_REG_XBAR_DBADD7_ADDRESS0_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBADD7_ADDRESS0_LEN                                   RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBADD7_ADDRESS1 (RW) */
#define RBA_REG_XBAR_DBADD7_ADDRESS1_POS                                   RBA_REG_XBAR_UL(29)
#define RBA_REG_XBAR_DBADD7_ADDRESS1_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBADD7_ONE (R) */
#define RBA_REG_XBAR_DBADD7_ONE_POS                                        RBA_REG_XBAR_UL(31)
#define RBA_REG_XBAR_DBADD7_ONE_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBMADD7_ADDRESS (RW) */
#define RBA_REG_XBAR_DBMADD7_ADDRESS_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBMADD7_ADDRESS_LEN                                   RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBMADD7_ONE (R) */
#define RBA_REG_XBAR_DBMADD7_ONE_POS                                       RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_DBMADD7_ONE_LEN                                       RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ARBCON8_PRERREN (RW) */
#define RBA_REG_XBAR_ARBCON8_PRERREN_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ARBCON8_PRERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON8_SCERREN (RW) */
#define RBA_REG_XBAR_ARBCON8_SCERREN_POS                                   RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ARBCON8_SCERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON8_SETPRINT (RWH) */
#define RBA_REG_XBAR_ARBCON8_SETPRINT_POS                                  RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ARBCON8_SETPRINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON8_SETSCINT (RWH) */
#define RBA_REG_XBAR_ARBCON8_SETSCINT_POS                                  RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_ARBCON8_SETSCINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON8_INTACK (RWH) */
#define RBA_REG_XBAR_ARBCON8_INTACK_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ARBCON8_INTACK_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON8_SPC (RW) */
#define RBA_REG_XBAR_ARBCON8_SPC_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_ARBCON8_SPC_LEN                                       RBA_REG_XBAR_UL(12)

/* RBA_REG_XBAR_PRIOH8_MASTER8 (RW) */
#define RBA_REG_XBAR_PRIOH8_MASTER8_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOH8_MASTER8_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH8_MASTER9 (RW) */
#define RBA_REG_XBAR_PRIOH8_MASTER9_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_PRIOH8_MASTER9_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH8_MASTER10 (RW) */
#define RBA_REG_XBAR_PRIOH8_MASTER10_POS                                   RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_PRIOH8_MASTER10_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH8_MASTER11 (RW) */
#define RBA_REG_XBAR_PRIOH8_MASTER11_POS                                   RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_PRIOH8_MASTER11_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH8_MASTER12 (RW) */
#define RBA_REG_XBAR_PRIOH8_MASTER12_POS                                   RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOH8_MASTER12_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH8_MASTER13 (RW) */
#define RBA_REG_XBAR_PRIOH8_MASTER13_POS                                   RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOH8_MASTER13_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL8_MASTER0 (RW) */
#define RBA_REG_XBAR_PRIOL8_MASTER0_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOL8_MASTER0_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL8_MASTER4 (RW) */
#define RBA_REG_XBAR_PRIOL8_MASTER4_POS                                    RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOL8_MASTER4_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL8_MASTER5 (RW) */
#define RBA_REG_XBAR_PRIOL8_MASTER5_POS                                    RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOL8_MASTER5_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL8_MASTER6 (RW) */
#define RBA_REG_XBAR_PRIOL8_MASTER6_POS                                    RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_PRIOL8_MASTER6_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_ERRADDR8_ADDR (RH) */
#define RBA_REG_XBAR_ERRADDR8_ADDR_POS                                     RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERRADDR8_ADDR_LEN                                     RBA_REG_XBAR_UL(32)

/* RBA_REG_XBAR_ERR8_RD (RH) */
#define RBA_REG_XBAR_ERR8_RD_POS                                           RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERR8_RD_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR8_WR (RH) */
#define RBA_REG_XBAR_ERR8_WR_POS                                           RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ERR8_WR_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR8_SVM (RH) */
#define RBA_REG_XBAR_ERR8_SVM_POS                                          RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ERR8_SVM_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR8_OPC (RH) */
#define RBA_REG_XBAR_ERR8_OPC_POS                                          RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ERR8_OPC_LEN                                          RBA_REG_XBAR_UL(4)

/* RBA_REG_XBAR_ERR8_TR_ID (RH) */
#define RBA_REG_XBAR_ERR8_TR_ID_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ERR8_TR_ID_LEN                                        RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR8_ADDR_ECC (RH) */
#define RBA_REG_XBAR_ERR8_ADDR_ECC_POS                                     RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ERR8_ADDR_ECC_LEN                                     RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR8_MCI_SBS (RH) */
#define RBA_REG_XBAR_ERR8_MCI_SBS_POS                                      RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_ERR8_MCI_SBS_LEN                                      RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_DBCON8_DBEN (R) */
#define RBA_REG_XBAR_DBCON8_DBEN_POS                                       RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBCON8_DBEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON8_DBSAT (RH) */
#define RBA_REG_XBAR_DBCON8_DBSAT_POS                                      RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_DBCON8_DBSAT_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON8_REARM (W) */
#define RBA_REG_XBAR_DBCON8_REARM_POS                                      RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBCON8_REARM_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON8_SETDBEVT (W) */
#define RBA_REG_XBAR_DBCON8_SETDBEVT_POS                                   RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_DBCON8_SETDBEVT_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON8_RDEN (RW) */
#define RBA_REG_XBAR_DBCON8_RDEN_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_DBCON8_RDEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON8_WREN (RW) */
#define RBA_REG_XBAR_DBCON8_WREN_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_DBCON8_WREN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON8_SVMEN (RW) */
#define RBA_REG_XBAR_DBCON8_SVMEN_POS                                      RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_DBCON8_SVMEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON8_ADDEN (RW) */
#define RBA_REG_XBAR_DBCON8_ADDEN_POS                                      RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_DBCON8_ADDEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON8_ERREN (RW) */
#define RBA_REG_XBAR_DBCON8_ERREN_POS                                      RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_DBCON8_ERREN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON8_MASEN (RW) */
#define RBA_REG_XBAR_DBCON8_MASEN_POS                                      RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_DBCON8_MASEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON8_MASTER (RW) */
#define RBA_REG_XBAR_DBCON8_MASTER_POS                                     RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_DBCON8_MASTER_LEN                                     RBA_REG_XBAR_UL(6)

/* RBA_REG_XBAR_DBADD8_ADDRESS0 (RW) */
#define RBA_REG_XBAR_DBADD8_ADDRESS0_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBADD8_ADDRESS0_LEN                                   RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBADD8_ONE0 (R) */
#define RBA_REG_XBAR_DBADD8_ONE0_POS                                       RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_DBADD8_ONE0_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBADD8_ADDRESS1 (RW) */
#define RBA_REG_XBAR_DBADD8_ADDRESS1_POS                                   RBA_REG_XBAR_UL(29)
#define RBA_REG_XBAR_DBADD8_ADDRESS1_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBADD8_ONE1 (R) */
#define RBA_REG_XBAR_DBADD8_ONE1_POS                                       RBA_REG_XBAR_UL(31)
#define RBA_REG_XBAR_DBADD8_ONE1_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBMADD8_ADDRESS (RW) */
#define RBA_REG_XBAR_DBMADD8_ADDRESS_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBMADD8_ADDRESS_LEN                                   RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBMADD8_ONE (R) */
#define RBA_REG_XBAR_DBMADD8_ONE_POS                                       RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_DBMADD8_ONE_LEN                                       RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ARBCON9_PRERREN (RW) */
#define RBA_REG_XBAR_ARBCON9_PRERREN_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ARBCON9_PRERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON9_SCERREN (RW) */
#define RBA_REG_XBAR_ARBCON9_SCERREN_POS                                   RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ARBCON9_SCERREN_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON9_SETPRINT (RWH) */
#define RBA_REG_XBAR_ARBCON9_SETPRINT_POS                                  RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ARBCON9_SETPRINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON9_SETSCINT (RWH) */
#define RBA_REG_XBAR_ARBCON9_SETSCINT_POS                                  RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_ARBCON9_SETSCINT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON9_INTACK (RWH) */
#define RBA_REG_XBAR_ARBCON9_INTACK_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ARBCON9_INTACK_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON9_SPC (RW) */
#define RBA_REG_XBAR_ARBCON9_SPC_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_ARBCON9_SPC_LEN                                       RBA_REG_XBAR_UL(12)

/* RBA_REG_XBAR_PRIOH9_MASTER8 (RW) */
#define RBA_REG_XBAR_PRIOH9_MASTER8_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOH9_MASTER8_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH9_MASTER9 (RW) */
#define RBA_REG_XBAR_PRIOH9_MASTER9_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_PRIOH9_MASTER9_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH9_MASTER10 (RW) */
#define RBA_REG_XBAR_PRIOH9_MASTER10_POS                                   RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_PRIOH9_MASTER10_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH9_MASTER11 (RW) */
#define RBA_REG_XBAR_PRIOH9_MASTER11_POS                                   RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_PRIOH9_MASTER11_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH9_MASTER12 (RW) */
#define RBA_REG_XBAR_PRIOH9_MASTER12_POS                                   RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOH9_MASTER12_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH9_MASTER13 (RW) */
#define RBA_REG_XBAR_PRIOH9_MASTER13_POS                                   RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOH9_MASTER13_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL9_MASTER0 (RW) */
#define RBA_REG_XBAR_PRIOL9_MASTER0_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOL9_MASTER0_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL9_MASTER4 (RW) */
#define RBA_REG_XBAR_PRIOL9_MASTER4_POS                                    RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOL9_MASTER4_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL9_MASTER5 (RW) */
#define RBA_REG_XBAR_PRIOL9_MASTER5_POS                                    RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOL9_MASTER5_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL9_MASTER6 (RW) */
#define RBA_REG_XBAR_PRIOL9_MASTER6_POS                                    RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_PRIOL9_MASTER6_LEN                                    RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_ERRADDR9_ADDR (RH) */
#define RBA_REG_XBAR_ERRADDR9_ADDR_POS                                     RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERRADDR9_ADDR_LEN                                     RBA_REG_XBAR_UL(32)

/* RBA_REG_XBAR_ERR9_RD (RH) */
#define RBA_REG_XBAR_ERR9_RD_POS                                           RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERR9_RD_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR9_WR (RH) */
#define RBA_REG_XBAR_ERR9_WR_POS                                           RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ERR9_WR_LEN                                           RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR9_SVM (RH) */
#define RBA_REG_XBAR_ERR9_SVM_POS                                          RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ERR9_SVM_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR9_OPC (RH) */
#define RBA_REG_XBAR_ERR9_OPC_POS                                          RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ERR9_OPC_LEN                                          RBA_REG_XBAR_UL(4)

/* RBA_REG_XBAR_ERR9_TR_ID (RH) */
#define RBA_REG_XBAR_ERR9_TR_ID_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ERR9_TR_ID_LEN                                        RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR9_ADDR_ECC (RH) */
#define RBA_REG_XBAR_ERR9_ADDR_ECC_POS                                     RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ERR9_ADDR_ECC_LEN                                     RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR9_MCI_SBS (RH) */
#define RBA_REG_XBAR_ERR9_MCI_SBS_POS                                      RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_ERR9_MCI_SBS_LEN                                      RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_DBCON9_DBEN (R) */
#define RBA_REG_XBAR_DBCON9_DBEN_POS                                       RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBCON9_DBEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON9_DBSAT (RH) */
#define RBA_REG_XBAR_DBCON9_DBSAT_POS                                      RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_DBCON9_DBSAT_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON9_REARM (W) */
#define RBA_REG_XBAR_DBCON9_REARM_POS                                      RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBCON9_REARM_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON9_SETDBEVT (W) */
#define RBA_REG_XBAR_DBCON9_SETDBEVT_POS                                   RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_DBCON9_SETDBEVT_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON9_RDEN (RW) */
#define RBA_REG_XBAR_DBCON9_RDEN_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_DBCON9_RDEN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON9_WREN (RW) */
#define RBA_REG_XBAR_DBCON9_WREN_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_DBCON9_WREN_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON9_SVMEN (RW) */
#define RBA_REG_XBAR_DBCON9_SVMEN_POS                                      RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_DBCON9_SVMEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON9_ADDEN (RW) */
#define RBA_REG_XBAR_DBCON9_ADDEN_POS                                      RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_DBCON9_ADDEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON9_ERREN (RW) */
#define RBA_REG_XBAR_DBCON9_ERREN_POS                                      RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_DBCON9_ERREN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON9_MASEN (RW) */
#define RBA_REG_XBAR_DBCON9_MASEN_POS                                      RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_DBCON9_MASEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON9_MASTER (RW) */
#define RBA_REG_XBAR_DBCON9_MASTER_POS                                     RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_DBCON9_MASTER_LEN                                     RBA_REG_XBAR_UL(6)

/* RBA_REG_XBAR_DBADD9_ADDRESS (RW) */
#define RBA_REG_XBAR_DBADD9_ADDRESS_POS                                    RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBADD9_ADDRESS_LEN                                    RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBADD9_ONE (R) */
#define RBA_REG_XBAR_DBADD9_ONE_POS                                        RBA_REG_XBAR_UL(22)
#define RBA_REG_XBAR_DBADD9_ONE_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBMADD9_ADDRESS (RW) */
#define RBA_REG_XBAR_DBMADD9_ADDRESS_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBMADD9_ADDRESS_LEN                                   RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBMADD9_ONE (R) */
#define RBA_REG_XBAR_DBMADD9_ONE_POS                                       RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_DBMADD9_ONE_LEN                                       RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ARBCON10_PRERREN (RW) */
#define RBA_REG_XBAR_ARBCON10_PRERREN_POS                                  RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ARBCON10_PRERREN_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON10_SCERREN (RW) */
#define RBA_REG_XBAR_ARBCON10_SCERREN_POS                                  RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ARBCON10_SCERREN_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON10_SETPRINT (RWH) */
#define RBA_REG_XBAR_ARBCON10_SETPRINT_POS                                 RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ARBCON10_SETPRINT_LEN                                 RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON10_SETSCINT (RWH) */
#define RBA_REG_XBAR_ARBCON10_SETSCINT_POS                                 RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_ARBCON10_SETSCINT_LEN                                 RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON10_INTACK (RWH) */
#define RBA_REG_XBAR_ARBCON10_INTACK_POS                                   RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ARBCON10_INTACK_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ARBCON10_SPC (RW) */
#define RBA_REG_XBAR_ARBCON10_SPC_POS                                      RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_ARBCON10_SPC_LEN                                      RBA_REG_XBAR_UL(12)

/* RBA_REG_XBAR_PRIOH10_MASTER8 (RW) */
#define RBA_REG_XBAR_PRIOH10_MASTER8_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOH10_MASTER8_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH10_MASTER9 (RW) */
#define RBA_REG_XBAR_PRIOH10_MASTER9_POS                                   RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_PRIOH10_MASTER9_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH10_MASTER10 (RW) */
#define RBA_REG_XBAR_PRIOH10_MASTER10_POS                                  RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_PRIOH10_MASTER10_LEN                                  RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH10_MASTER11 (RW) */
#define RBA_REG_XBAR_PRIOH10_MASTER11_POS                                  RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_PRIOH10_MASTER11_LEN                                  RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH10_MASTER12 (RW) */
#define RBA_REG_XBAR_PRIOH10_MASTER12_POS                                  RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOH10_MASTER12_LEN                                  RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOH10_MASTER13 (RW) */
#define RBA_REG_XBAR_PRIOH10_MASTER13_POS                                  RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOH10_MASTER13_LEN                                  RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL10_MASTER0 (RW) */
#define RBA_REG_XBAR_PRIOL10_MASTER0_POS                                   RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_PRIOL10_MASTER0_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL10_MASTER4 (RW) */
#define RBA_REG_XBAR_PRIOL10_MASTER4_POS                                   RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_PRIOL10_MASTER4_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL10_MASTER5 (RW) */
#define RBA_REG_XBAR_PRIOL10_MASTER5_POS                                   RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_PRIOL10_MASTER5_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_PRIOL10_MASTER6 (RW) */
#define RBA_REG_XBAR_PRIOL10_MASTER6_POS                                   RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_PRIOL10_MASTER6_LEN                                   RBA_REG_XBAR_UL(3)

/* RBA_REG_XBAR_ERRADDR10_ADDR (RH) */
#define RBA_REG_XBAR_ERRADDR10_ADDR_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERRADDR10_ADDR_LEN                                    RBA_REG_XBAR_UL(32)

/* RBA_REG_XBAR_ERR10_RD (RH) */
#define RBA_REG_XBAR_ERR10_RD_POS                                          RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ERR10_RD_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR10_WR (RH) */
#define RBA_REG_XBAR_ERR10_WR_POS                                          RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ERR10_WR_LEN                                          RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR10_SVM (RH) */
#define RBA_REG_XBAR_ERR10_SVM_POS                                         RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ERR10_SVM_LEN                                         RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ERR10_OPC (RH) */
#define RBA_REG_XBAR_ERR10_OPC_POS                                         RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ERR10_OPC_LEN                                         RBA_REG_XBAR_UL(4)

/* RBA_REG_XBAR_ERR10_TR_ID (RH) */
#define RBA_REG_XBAR_ERR10_TR_ID_POS                                       RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ERR10_TR_ID_LEN                                       RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR10_ADDR_ECC (RH) */
#define RBA_REG_XBAR_ERR10_ADDR_ECC_POS                                    RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ERR10_ADDR_ECC_LEN                                    RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ERR10_MCI_SBS (RH) */
#define RBA_REG_XBAR_ERR10_MCI_SBS_POS                                     RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_ERR10_MCI_SBS_LEN                                     RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_DBCON10_DBEN (R) */
#define RBA_REG_XBAR_DBCON10_DBEN_POS                                      RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBCON10_DBEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON10_DBSAT (RH) */
#define RBA_REG_XBAR_DBCON10_DBSAT_POS                                     RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_DBCON10_DBSAT_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON10_REARM (W) */
#define RBA_REG_XBAR_DBCON10_REARM_POS                                     RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBCON10_REARM_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON10_SETDBEVT (W) */
#define RBA_REG_XBAR_DBCON10_SETDBEVT_POS                                  RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_DBCON10_SETDBEVT_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON10_RDEN (RW) */
#define RBA_REG_XBAR_DBCON10_RDEN_POS                                      RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_DBCON10_RDEN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON10_WREN (RW) */
#define RBA_REG_XBAR_DBCON10_WREN_POS                                      RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_DBCON10_WREN_LEN                                      RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON10_SVMEN (RW) */
#define RBA_REG_XBAR_DBCON10_SVMEN_POS                                     RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_DBCON10_SVMEN_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON10_ADDEN (RW) */
#define RBA_REG_XBAR_DBCON10_ADDEN_POS                                     RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_DBCON10_ADDEN_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON10_ERREN (RW) */
#define RBA_REG_XBAR_DBCON10_ERREN_POS                                     RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_DBCON10_ERREN_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON10_MASEN (RW) */
#define RBA_REG_XBAR_DBCON10_MASEN_POS                                     RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_DBCON10_MASEN_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBCON10_MASTER (RW) */
#define RBA_REG_XBAR_DBCON10_MASTER_POS                                    RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_DBCON10_MASTER_LEN                                    RBA_REG_XBAR_UL(6)

/* RBA_REG_XBAR_DBADD10_ADDRESS (RW) */
#define RBA_REG_XBAR_DBADD10_ADDRESS_POS                                   RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBADD10_ADDRESS_LEN                                   RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBADD10_ONE (R) */
#define RBA_REG_XBAR_DBADD10_ONE_POS                                       RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_DBADD10_ONE_LEN                                       RBA_REG_XBAR_UL(2)

/* RBA_REG_XBAR_DBMADD10_ADDRESS (RW) */
#define RBA_REG_XBAR_DBMADD10_ADDRESS_POS                                  RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBMADD10_ADDRESS_LEN                                  RBA_REG_XBAR_UL(19)

/* RBA_REG_XBAR_DBMADD10_ONE (R) */
#define RBA_REG_XBAR_DBMADD10_ONE_POS                                      RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_DBMADD10_ONE_LEN                                      RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ID_MOD_REV (R) */
#define RBA_REG_XBAR_ID_MOD_REV_POS                                        RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ID_MOD_REV_LEN                                        RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ID_MOD_TYPE (R) */
#define RBA_REG_XBAR_ID_MOD_TYPE_POS                                       RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ID_MOD_TYPE_LEN                                       RBA_REG_XBAR_UL(8)

/* RBA_REG_XBAR_ID_MOD_NUMBER (R) */
#define RBA_REG_XBAR_ID_MOD_NUMBER_POS                                     RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ID_MOD_NUMBER_LEN                                     RBA_REG_XBAR_UL(16)

/* RBA_REG_XBAR_DBSAT_SCI0 (RWH) */
#define RBA_REG_XBAR_DBSAT_SCI0_POS                                        RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_DBSAT_SCI0_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBSAT_SCI1 (RWH) */
#define RBA_REG_XBAR_DBSAT_SCI1_POS                                        RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_DBSAT_SCI1_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBSAT_SCI2 (RWH) */
#define RBA_REG_XBAR_DBSAT_SCI2_POS                                        RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_DBSAT_SCI2_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBSAT_SCI4 (RWH) */
#define RBA_REG_XBAR_DBSAT_SCI4_POS                                        RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_DBSAT_SCI4_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBSAT_SCI5 (RWH) */
#define RBA_REG_XBAR_DBSAT_SCI5_POS                                        RBA_REG_XBAR_UL(5)
#define RBA_REG_XBAR_DBSAT_SCI5_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBSAT_SCI6 (RWH) */
#define RBA_REG_XBAR_DBSAT_SCI6_POS                                        RBA_REG_XBAR_UL(6)
#define RBA_REG_XBAR_DBSAT_SCI6_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBSAT_SCI7 (RWH) */
#define RBA_REG_XBAR_DBSAT_SCI7_POS                                        RBA_REG_XBAR_UL(7)
#define RBA_REG_XBAR_DBSAT_SCI7_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBSAT_SCI8 (RWH) */
#define RBA_REG_XBAR_DBSAT_SCI8_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_DBSAT_SCI8_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBSAT_SCI9 (RWH) */
#define RBA_REG_XBAR_DBSAT_SCI9_POS                                        RBA_REG_XBAR_UL(9)
#define RBA_REG_XBAR_DBSAT_SCI9_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBSAT_SCI10 (RWH) */
#define RBA_REG_XBAR_DBSAT_SCI10_POS                                       RBA_REG_XBAR_UL(10)
#define RBA_REG_XBAR_DBSAT_SCI10_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_DBSAT_SCID (RWH) */
#define RBA_REG_XBAR_DBSAT_SCID_POS                                        RBA_REG_XBAR_UL(15)
#define RBA_REG_XBAR_DBSAT_SCID_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_SCSCI0 (RWH) */
#define RBA_REG_XBAR_INTSAT_SCSCI0_POS                                     RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_INTSAT_SCSCI0_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_SCSCI1 (RWH) */
#define RBA_REG_XBAR_INTSAT_SCSCI1_POS                                     RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_INTSAT_SCSCI1_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_SCSCI2 (RWH) */
#define RBA_REG_XBAR_INTSAT_SCSCI2_POS                                     RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_INTSAT_SCSCI2_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_SCSCI4 (RWH) */
#define RBA_REG_XBAR_INTSAT_SCSCI4_POS                                     RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_INTSAT_SCSCI4_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_SCSCI5 (RWH) */
#define RBA_REG_XBAR_INTSAT_SCSCI5_POS                                     RBA_REG_XBAR_UL(5)
#define RBA_REG_XBAR_INTSAT_SCSCI5_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_SCSCI6 (RWH) */
#define RBA_REG_XBAR_INTSAT_SCSCI6_POS                                     RBA_REG_XBAR_UL(6)
#define RBA_REG_XBAR_INTSAT_SCSCI6_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_SCSCI7 (RWH) */
#define RBA_REG_XBAR_INTSAT_SCSCI7_POS                                     RBA_REG_XBAR_UL(7)
#define RBA_REG_XBAR_INTSAT_SCSCI7_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_SCSCI8 (RWH) */
#define RBA_REG_XBAR_INTSAT_SCSCI8_POS                                     RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_INTSAT_SCSCI8_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_SCSCI9 (RWH) */
#define RBA_REG_XBAR_INTSAT_SCSCI9_POS                                     RBA_REG_XBAR_UL(9)
#define RBA_REG_XBAR_INTSAT_SCSCI9_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_SCSCI10 (RWH) */
#define RBA_REG_XBAR_INTSAT_SCSCI10_POS                                    RBA_REG_XBAR_UL(10)
#define RBA_REG_XBAR_INTSAT_SCSCI10_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_SCSCID (RWH) */
#define RBA_REG_XBAR_INTSAT_SCSCID_POS                                     RBA_REG_XBAR_UL(15)
#define RBA_REG_XBAR_INTSAT_SCSCID_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_PRSCI0 (RWH) */
#define RBA_REG_XBAR_INTSAT_PRSCI0_POS                                     RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_INTSAT_PRSCI0_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_PRSCI1 (RWH) */
#define RBA_REG_XBAR_INTSAT_PRSCI1_POS                                     RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_INTSAT_PRSCI1_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_PRSCI2 (RWH) */
#define RBA_REG_XBAR_INTSAT_PRSCI2_POS                                     RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_INTSAT_PRSCI2_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_PRSCI4 (RWH) */
#define RBA_REG_XBAR_INTSAT_PRSCI4_POS                                     RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_INTSAT_PRSCI4_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_PRSCI5 (RWH) */
#define RBA_REG_XBAR_INTSAT_PRSCI5_POS                                     RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_INTSAT_PRSCI5_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_PRSCI6 (RWH) */
#define RBA_REG_XBAR_INTSAT_PRSCI6_POS                                     RBA_REG_XBAR_UL(22)
#define RBA_REG_XBAR_INTSAT_PRSCI6_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_PRSCI7 (RWH) */
#define RBA_REG_XBAR_INTSAT_PRSCI7_POS                                     RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_INTSAT_PRSCI7_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_PRSCI8 (RWH) */
#define RBA_REG_XBAR_INTSAT_PRSCI8_POS                                     RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_INTSAT_PRSCI8_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_PRSCI9 (RWH) */
#define RBA_REG_XBAR_INTSAT_PRSCI9_POS                                     RBA_REG_XBAR_UL(25)
#define RBA_REG_XBAR_INTSAT_PRSCI9_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_PRSCI10 (RWH) */
#define RBA_REG_XBAR_INTSAT_PRSCI10_POS                                    RBA_REG_XBAR_UL(26)
#define RBA_REG_XBAR_INTSAT_PRSCI10_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_INTSAT_PRSCID (RWH) */
#define RBA_REG_XBAR_INTSAT_PRSCID_POS                                     RBA_REG_XBAR_UL(31)
#define RBA_REG_XBAR_INTSAT_PRSCID_LEN                                     RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDCSCI0 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDCSCI0_POS                                  RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_IDINTSAT_IDCSCI0_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDCSCI1 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDCSCI1_POS                                  RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_IDINTSAT_IDCSCI1_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDCSCI2 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDCSCI2_POS                                  RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_IDINTSAT_IDCSCI2_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDSCI4 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDSCI4_POS                                   RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_IDINTSAT_IDSCI4_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDSCI5 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDSCI5_POS                                   RBA_REG_XBAR_UL(5)
#define RBA_REG_XBAR_IDINTSAT_IDSCI5_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDSCI6 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDSCI6_POS                                   RBA_REG_XBAR_UL(6)
#define RBA_REG_XBAR_IDINTSAT_IDSCI6_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDSCI7 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDSCI7_POS                                   RBA_REG_XBAR_UL(7)
#define RBA_REG_XBAR_IDINTSAT_IDSCI7_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDSCI8 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDSCI8_POS                                   RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_IDINTSAT_IDSCI8_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDSCI9 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDSCI9_POS                                   RBA_REG_XBAR_UL(9)
#define RBA_REG_XBAR_IDINTSAT_IDSCI9_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDSCI10 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDSCI10_POS                                  RBA_REG_XBAR_UL(10)
#define RBA_REG_XBAR_IDINTSAT_IDSCI10_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDSCID (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDSCID_POS                                   RBA_REG_XBAR_UL(15)
#define RBA_REG_XBAR_IDINTSAT_IDSCID_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDMCI0 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDMCI0_POS                                   RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_IDINTSAT_IDMCI0_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDMCI4 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDMCI4_POS                                   RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_IDINTSAT_IDMCI4_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDMCI5 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDMCI5_POS                                   RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_IDINTSAT_IDMCI5_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDMCI6 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDMCI6_POS                                   RBA_REG_XBAR_UL(22)
#define RBA_REG_XBAR_IDINTSAT_IDMCI6_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDMCI8 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDMCI8_POS                                   RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_IDINTSAT_IDMCI8_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDMCI9 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDMCI9_POS                                   RBA_REG_XBAR_UL(25)
#define RBA_REG_XBAR_IDINTSAT_IDMCI9_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDMCI10 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDMCI10_POS                                  RBA_REG_XBAR_UL(26)
#define RBA_REG_XBAR_IDINTSAT_IDMCI10_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDMCI11 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDMCI11_POS                                  RBA_REG_XBAR_UL(27)
#define RBA_REG_XBAR_IDINTSAT_IDMCI11_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDMCI12 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDMCI12_POS                                  RBA_REG_XBAR_UL(28)
#define RBA_REG_XBAR_IDINTSAT_IDMCI12_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTSAT_IDMCI13 (RWH) */
#define RBA_REG_XBAR_IDINTSAT_IDMCI13_POS                                  RBA_REG_XBAR_UL(29)
#define RBA_REG_XBAR_IDINTSAT_IDMCI13_LEN                                  RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENSCI0 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENSCI0_POS                                    RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_IDINTEN_ENSCI0_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENSCI1 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENSCI1_POS                                    RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_IDINTEN_ENSCI1_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENSCI2 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENSCI2_POS                                    RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_IDINTEN_ENSCI2_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENSCI4 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENSCI4_POS                                    RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_IDINTEN_ENSCI4_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENSCI5 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENSCI5_POS                                    RBA_REG_XBAR_UL(5)
#define RBA_REG_XBAR_IDINTEN_ENSCI5_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENSCI6 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENSCI6_POS                                    RBA_REG_XBAR_UL(6)
#define RBA_REG_XBAR_IDINTEN_ENSCI6_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENSCI7 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENSCI7_POS                                    RBA_REG_XBAR_UL(7)
#define RBA_REG_XBAR_IDINTEN_ENSCI7_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENSCI8 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENSCI8_POS                                    RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_IDINTEN_ENSCI8_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENSCI9 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENSCI9_POS                                    RBA_REG_XBAR_UL(9)
#define RBA_REG_XBAR_IDINTEN_ENSCI9_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENSCI10 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENSCI10_POS                                   RBA_REG_XBAR_UL(10)
#define RBA_REG_XBAR_IDINTEN_ENSCI10_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENSCID (RW) */
#define RBA_REG_XBAR_IDINTEN_ENSCID_POS                                    RBA_REG_XBAR_UL(15)
#define RBA_REG_XBAR_IDINTEN_ENSCID_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENMCI0 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENMCI0_POS                                    RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_IDINTEN_ENMCI0_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENMCI4 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENMCI4_POS                                    RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_IDINTEN_ENMCI4_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENMCI5 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENMCI5_POS                                    RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_IDINTEN_ENMCI5_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENMCI6 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENMCI6_POS                                    RBA_REG_XBAR_UL(22)
#define RBA_REG_XBAR_IDINTEN_ENMCI6_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENMCI8 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENMCI8_POS                                    RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_IDINTEN_ENMCI8_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENMCI9 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENMCI9_POS                                    RBA_REG_XBAR_UL(25)
#define RBA_REG_XBAR_IDINTEN_ENMCI9_LEN                                    RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENMCI10 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENMCI10_POS                                   RBA_REG_XBAR_UL(26)
#define RBA_REG_XBAR_IDINTEN_ENMCI10_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENMCI11 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENMCI11_POS                                   RBA_REG_XBAR_UL(27)
#define RBA_REG_XBAR_IDINTEN_ENMCI11_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENMCI12 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENMCI12_POS                                   RBA_REG_XBAR_UL(28)
#define RBA_REG_XBAR_IDINTEN_ENMCI12_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_IDINTEN_ENMCI13 (RW) */
#define RBA_REG_XBAR_IDINTEN_ENMCI13_POS                                   RBA_REG_XBAR_UL(29)
#define RBA_REG_XBAR_IDINTEN_ENMCI13_LEN                                   RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN0 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN0_POS                                        RBA_REG_XBAR_UL(0)
#define RBA_REG_XBAR_ACCEN0_EN0_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN1 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN1_POS                                        RBA_REG_XBAR_UL(1)
#define RBA_REG_XBAR_ACCEN0_EN1_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN2 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN2_POS                                        RBA_REG_XBAR_UL(2)
#define RBA_REG_XBAR_ACCEN0_EN2_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN3 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN3_POS                                        RBA_REG_XBAR_UL(3)
#define RBA_REG_XBAR_ACCEN0_EN3_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN4 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN4_POS                                        RBA_REG_XBAR_UL(4)
#define RBA_REG_XBAR_ACCEN0_EN4_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN5 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN5_POS                                        RBA_REG_XBAR_UL(5)
#define RBA_REG_XBAR_ACCEN0_EN5_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN6 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN6_POS                                        RBA_REG_XBAR_UL(6)
#define RBA_REG_XBAR_ACCEN0_EN6_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN7 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN7_POS                                        RBA_REG_XBAR_UL(7)
#define RBA_REG_XBAR_ACCEN0_EN7_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN8 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN8_POS                                        RBA_REG_XBAR_UL(8)
#define RBA_REG_XBAR_ACCEN0_EN8_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN9 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN9_POS                                        RBA_REG_XBAR_UL(9)
#define RBA_REG_XBAR_ACCEN0_EN9_LEN                                        RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN10 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN10_POS                                       RBA_REG_XBAR_UL(10)
#define RBA_REG_XBAR_ACCEN0_EN10_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN11 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN11_POS                                       RBA_REG_XBAR_UL(11)
#define RBA_REG_XBAR_ACCEN0_EN11_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN12 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN12_POS                                       RBA_REG_XBAR_UL(12)
#define RBA_REG_XBAR_ACCEN0_EN12_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN13 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN13_POS                                       RBA_REG_XBAR_UL(13)
#define RBA_REG_XBAR_ACCEN0_EN13_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN14 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN14_POS                                       RBA_REG_XBAR_UL(14)
#define RBA_REG_XBAR_ACCEN0_EN14_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN15 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN15_POS                                       RBA_REG_XBAR_UL(15)
#define RBA_REG_XBAR_ACCEN0_EN15_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN16 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN16_POS                                       RBA_REG_XBAR_UL(16)
#define RBA_REG_XBAR_ACCEN0_EN16_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN17 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN17_POS                                       RBA_REG_XBAR_UL(17)
#define RBA_REG_XBAR_ACCEN0_EN17_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN18 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN18_POS                                       RBA_REG_XBAR_UL(18)
#define RBA_REG_XBAR_ACCEN0_EN18_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN19 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN19_POS                                       RBA_REG_XBAR_UL(19)
#define RBA_REG_XBAR_ACCEN0_EN19_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN20 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN20_POS                                       RBA_REG_XBAR_UL(20)
#define RBA_REG_XBAR_ACCEN0_EN20_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN21 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN21_POS                                       RBA_REG_XBAR_UL(21)
#define RBA_REG_XBAR_ACCEN0_EN21_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN22 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN22_POS                                       RBA_REG_XBAR_UL(22)
#define RBA_REG_XBAR_ACCEN0_EN22_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN23 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN23_POS                                       RBA_REG_XBAR_UL(23)
#define RBA_REG_XBAR_ACCEN0_EN23_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN24 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN24_POS                                       RBA_REG_XBAR_UL(24)
#define RBA_REG_XBAR_ACCEN0_EN24_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN25 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN25_POS                                       RBA_REG_XBAR_UL(25)
#define RBA_REG_XBAR_ACCEN0_EN25_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN26 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN26_POS                                       RBA_REG_XBAR_UL(26)
#define RBA_REG_XBAR_ACCEN0_EN26_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN27 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN27_POS                                       RBA_REG_XBAR_UL(27)
#define RBA_REG_XBAR_ACCEN0_EN27_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN28 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN28_POS                                       RBA_REG_XBAR_UL(28)
#define RBA_REG_XBAR_ACCEN0_EN28_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN29 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN29_POS                                       RBA_REG_XBAR_UL(29)
#define RBA_REG_XBAR_ACCEN0_EN29_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN30 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN30_POS                                       RBA_REG_XBAR_UL(30)
#define RBA_REG_XBAR_ACCEN0_EN30_LEN                                       RBA_REG_XBAR_UL(1)

/* RBA_REG_XBAR_ACCEN0_EN31 (RW) */
#define RBA_REG_XBAR_ACCEN0_EN31_POS                                       RBA_REG_XBAR_UL(31)
#define RBA_REG_XBAR_ACCEN0_EN31_LEN                                       RBA_REG_XBAR_UL(1)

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
