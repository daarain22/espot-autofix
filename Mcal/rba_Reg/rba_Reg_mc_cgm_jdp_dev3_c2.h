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

 #ifndef RBA_MC_CGM_JDP_DEV3_C2_H
 #define RBA_MC_CGM_JDP_DEV3_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_MC_CGM_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MC_CGM on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 AC5_CDC0;                                        //[0xFFFB0680] : Auxiliary Clock 5 Cascaded Divider 0 Configuration Register
    volatile uint32 AC5_CDC1;                                        //[0xFFFB0684] : Auxiliary Clock 5 Cascaded Divider 1 Configuration Register
    volatile uint32 AC5_CDC2;                                        //[0xFFFB0688] : Auxiliary Clock 5 Cascaded Divider 2 Configuration Register
    volatile uint32 RESERVED0[1];                                    //[0xFFFB068C...0xFFFB068F] : reserved space
    volatile uint32 AC5_CDC10;                                       //[0xFFFB0690] : Auxiliary Clock 5 Cascaded Divider 10 Configuration            Register
    volatile uint32 AC5_CDC11;                                       //[0xFFFB0694] : Auxiliary Clock 5 Cascaded Divider 11 Configuration            Register
    volatile uint32 AC5_CDC12;                                       //[0xFFFB0698] : Auxiliary Clock 5 Cascaded Divider 12 Configuration            Register
    volatile uint32 AC5_CDC13;                                       //[0xFFFB069C] : Auxiliary Clock 5 Cascaded Divider 13 Configuration            Register
    volatile uint32 AC5_CDC20;                                       //[0xFFFB06A0] : Auxiliary Clock 5 Cascaded Divider 20 Configuration            Register
    volatile uint32 AC5_CDC21;                                       //[0xFFFB06A4] : Auxiliary Clock 5 Cascaded Divider 21 Configuration            Register
    volatile uint32 AC5_CDC22;                                       //[0xFFFB06A8] : Auxiliary Clock 5 Cascaded Divider 22 Configuration            Register
    volatile uint32 AC5_CDC23;                                       //[0xFFFB06AC] : Auxiliary Clock 5 Cascaded Divider 23 Configuration            Register
    volatile uint32 RESERVED1[20];                                   //[0xFFFB06B0...0xFFFB06FF] : reserved space
    volatile uint8 PCS_SDUR;                                         //[0xFFFB0700] : PCS Switch Duration Register
    volatile uint8 RESERVED2[3];                                     //[0xFFFB0701...0xFFFB0703] : reserved space
    volatile uint32 PCS_DIVC1;                                       //[0xFFFB0704] : PCS Divider Change Register 1
    volatile uint32 PCS_DIVE1;                                       //[0xFFFB0708] : PCS Divider End Register 1
    volatile uint32 PCS_DIVS1;                                       //[0xFFFB070C] : PCS Divider Start Register 1
    volatile uint32 PCS_DIVC2;                                       //[0xFFFB0710] : PCS Divider Change Register 2
    volatile uint32 PCS_DIVE2;                                       //[0xFFFB0714] : PCS Divider End Register 2
    volatile uint32 PCS_DIVS2;                                       //[0xFFFB0718] : PCS Divider Start Register 2
    volatile uint32 RESERVED3[3];                                    //[0xFFFB071C...0xFFFB0727] : reserved space
    volatile uint32 PCS_DIVC4;                                       //[0xFFFB0728] : PCS Divider Change Register 4
    volatile uint32 PCS_DIVE4;                                       //[0xFFFB072C] : PCS Divider End Register 4
    volatile uint32 PCS_DIVS4;                                       //[0xFFFB0730] : PCS Divider Start Register 4
    volatile uint32 RESERVED4[39];                                   //[0xFFFB0734...0xFFFB07CF] : reserved space
    volatile uint32 SC_DIV_RC;                                       //[0xFFFB07D0] : System Clock Divider Ratio Change Register
    volatile uint32 DIV_UPD_TYPE;                                    //[0xFFFB07D4] : Divider Update Type Register
    volatile uint32 DIV_UPD_TRIG;                                    //[0xFFFB07D8] : Divider Update Trigger Register
    volatile uint32 DIV_UPD_STAT;                                    //[0xFFFB07DC] : Divider Update Status Register
    volatile uint32 RESERVED5[1];                                    //[0xFFFB07E0...0xFFFB07E3] : reserved space
    volatile uint32 SC_SS;                                           //[0xFFFB07E4] : System Clock Select Status Register
    volatile uint32 SC_DC[3];                                        //[0xFFFB07E8...0xFFFB07F0] : System Clock Divider 0 Configuration Register
    volatile uint32 RESERVED6[3];                                    //[0xFFFB07F4...0xFFFB07FF] : reserved space
    volatile uint32 AC0_SC;                                          //[0xFFFB0800] : Auxiliary Clock 0 Select Control Register
    volatile uint32 AC0_SS;                                          //[0xFFFB0804] : Auxiliary Clock 0 Select Status Register
    volatile uint32 AC0_DC[5];                                       //[0xFFFB0808...0xFFFB0818] : Auxiliary Clock 0 Divider 0 Configuration Register
    volatile uint32 RESERVED7[1];                                    //[0xFFFB081C...0xFFFB081F] : reserved space
    volatile uint32 AC1_SC;                                          //[0xFFFB0820] : Auxiliary Clock 1 Select Control Register
    volatile uint32 AC1_SS;                                          //[0xFFFB0824] : Auxiliary Clock 1 Select Status Register
    volatile uint32 AC1_DC0;                                         //[0xFFFB0828] : Auxiliary Clock 1 Divider 0 Configuration Register
    volatile uint32 RESERVED8[7];                                    //[0xFFFB082C...0xFFFB0847] : reserved space
    volatile uint32 AC2_DC[2];                                       //[0xFFFB0848...0xFFFB084C] : Auxiliary Clock 2 Divider 0 Configuration Register
    volatile uint32 RESERVED9[4];                                    //[0xFFFB0850...0xFFFB085F] : reserved space
    volatile uint32 AC3_SC;                                          //[0xFFFB0860] : Auxiliary Clock 3 Select Control Register
    volatile uint32 AC3_SS;                                          //[0xFFFB0864] : Auxiliary Clock 3 Select Status Register
    volatile uint32 RESERVED10[6];                                   //[0xFFFB0868...0xFFFB087F] : reserved space
    volatile uint32 AC4_SC;                                          //[0xFFFB0880] : Auxiliary Clock 4 Select Control Register
    volatile uint32 AC4_SS;                                          //[0xFFFB0884] : Auxiliary Clock 4 Select Status Register
    volatile uint32 RESERVED11[8];                                   //[0xFFFB0888...0xFFFB08A7] : reserved space
    volatile uint32 AC5_DC[3];                                       //[0xFFFB08A8...0xFFFB08B0] : Auxiliary Clock 5 Divider 0 Configuration Register
    volatile uint32 RESERVED12[3];                                   //[0xFFFB08B4...0xFFFB08BF] : reserved space
    volatile uint32 AC6_SC;                                          //[0xFFFB08C0] : Auxiliary Clock 6 Select Control Register
    volatile uint32 AC6_SS;                                          //[0xFFFB08C4] : Auxiliary Clock 6 Select Status Register
    volatile uint32 AC6_DC0;                                         //[0xFFFB08C8] : Auxiliary Clock 6 Divider 0 Configuration Register
    volatile uint32 RESERVED13[5];                                   //[0xFFFB08CC...0xFFFB08DF] : reserved space
    volatile uint32 AC7_SC;                                          //[0xFFFB08E0] : Auxiliary Clock 7 Select Control Register
    volatile uint32 AC7_SS;                                          //[0xFFFB08E4] : Auxiliary Clock 7 Select Status Register
    volatile uint32 AC7_DC0;                                         //[0xFFFB08E8] : Auxiliary Clock 7 Divider 0 Configuration Register
    volatile uint32 RESERVED14[5];                                   //[0xFFFB08EC...0xFFFB08FF] : reserved space
    volatile uint32 AC8_SC;                                          //[0xFFFB0900] : Auxiliary Clock 8 Select Control Register
    volatile uint32 AC8_SS;                                          //[0xFFFB0904] : Auxiliary Clock 8 Select Status Register
    volatile uint32 AC8_DC0;                                         //[0xFFFB0908] : Auxiliary Clock 8 Divider 0 Configuration Register
    volatile uint32 RESERVED15[5];                                   //[0xFFFB090C...0xFFFB091F] : reserved space
    volatile uint32 AC9_SC;                                          //[0xFFFB0920] : Auxiliary Clock 9 Select Control Register
    volatile uint32 AC9_SS;                                          //[0xFFFB0924] : Auxiliary Clock 9 Select Status Register
    volatile uint32 AC9_DC0;                                         //[0xFFFB0928] : Auxiliary Clock 9 Divider 0 Configuration Register
    volatile uint32 RESERVED16[5];                                   //[0xFFFB092C...0xFFFB093F] : reserved space
    volatile uint32 AC10_SC;                                         //[0xFFFB0940] : Auxiliary Clock 10 Select Control Register
    volatile uint32 AC10_SS;                                         //[0xFFFB0944] : Auxiliary Clock 10 Select Status Register
    volatile uint32 AC10_DC0;                                        //[0xFFFB0948] : Auxiliary Clock 10 Divider 0 Configuration Register
} rba_Reg_MC_CGM_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_MC_CGM_tst MC_CGM        RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_MC_CGM_AC5_CDC0_DIV (RW) */
#define RBA_REG_MC_CGM_AC5_CDC0_DIV_POS                                    RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC5_CDC0_DIV_LEN                                    RBA_REG_MC_CGM_UL(10)

/* RBA_REG_MC_CGM_AC5_CDC0_DE (RW) */
#define RBA_REG_MC_CGM_AC5_CDC0_DE_POS                                     RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC5_CDC0_DE_LEN                                     RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC5_CDC1_DIV (RW) */
#define RBA_REG_MC_CGM_AC5_CDC1_DIV_POS                                    RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC5_CDC1_DIV_LEN                                    RBA_REG_MC_CGM_UL(10)

/* RBA_REG_MC_CGM_AC5_CDC1_DE (RW) */
#define RBA_REG_MC_CGM_AC5_CDC1_DE_POS                                     RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC5_CDC1_DE_LEN                                     RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC5_CDC2_DIV (RW) */
#define RBA_REG_MC_CGM_AC5_CDC2_DIV_POS                                    RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC5_CDC2_DIV_LEN                                    RBA_REG_MC_CGM_UL(10)

/* RBA_REG_MC_CGM_AC5_CDC2_DE (RW) */
#define RBA_REG_MC_CGM_AC5_CDC2_DE_POS                                     RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC5_CDC2_DE_LEN                                     RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC5_CDC3_DIV (RW) */
#define RBA_REG_MC_CGM_AC5_CDC3_DIV_POS                                    RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC5_CDC3_DIV_LEN                                    RBA_REG_MC_CGM_UL(10)

/* RBA_REG_MC_CGM_AC5_CDC3_DE (RW) */
#define RBA_REG_MC_CGM_AC5_CDC3_DE_POS                                     RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC5_CDC3_DE_LEN                                     RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_PCS_SDUR_SDUR (RW) */
#define RBA_REG_MC_CGM_PCS_SDUR_SDUR_POS                                   RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_PCS_SDUR_SDUR_LEN                                   RBA_REG_MC_CGM_UL(8)

/* RBA_REG_MC_CGM_PCS_DIVC1_RATE (RW) */
#define RBA_REG_MC_CGM_PCS_DIVC1_RATE_POS                                  RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_PCS_DIVC1_RATE_LEN                                  RBA_REG_MC_CGM_UL(8)

/* RBA_REG_MC_CGM_PCS_DIVC1_INIT (RW) */
#define RBA_REG_MC_CGM_PCS_DIVC1_INIT_POS                                  RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_PCS_DIVC1_INIT_LEN                                  RBA_REG_MC_CGM_UL(16)

/* RBA_REG_MC_CGM_PCS_DIVE1_DIVE (RW) */
#define RBA_REG_MC_CGM_PCS_DIVE1_DIVE_POS                                  RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_PCS_DIVE1_DIVE_LEN                                  RBA_REG_MC_CGM_UL(20)

/* RBA_REG_MC_CGM_PCS_DIVS1_DIVS (RW) */
#define RBA_REG_MC_CGM_PCS_DIVS1_DIVS_POS                                  RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_PCS_DIVS1_DIVS_LEN                                  RBA_REG_MC_CGM_UL(20)

/* RBA_REG_MC_CGM_PCS_DIVC2_RATE (RW) */
#define RBA_REG_MC_CGM_PCS_DIVC2_RATE_POS                                  RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_PCS_DIVC2_RATE_LEN                                  RBA_REG_MC_CGM_UL(8)

/* RBA_REG_MC_CGM_PCS_DIVC2_INIT (RW) */
#define RBA_REG_MC_CGM_PCS_DIVC2_INIT_POS                                  RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_PCS_DIVC2_INIT_LEN                                  RBA_REG_MC_CGM_UL(16)

/* RBA_REG_MC_CGM_PCS_DIVE2_DIVE (RW) */
#define RBA_REG_MC_CGM_PCS_DIVE2_DIVE_POS                                  RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_PCS_DIVE2_DIVE_LEN                                  RBA_REG_MC_CGM_UL(20)

/* RBA_REG_MC_CGM_PCS_DIVS2_DIVS (RW) */
#define RBA_REG_MC_CGM_PCS_DIVS2_DIVS_POS                                  RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_PCS_DIVS2_DIVS_LEN                                  RBA_REG_MC_CGM_UL(20)

/* RBA_REG_MC_CGM_PCS_DIVC4_RATE (RW) */
#define RBA_REG_MC_CGM_PCS_DIVC4_RATE_POS                                  RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_PCS_DIVC4_RATE_LEN                                  RBA_REG_MC_CGM_UL(8)

/* RBA_REG_MC_CGM_PCS_DIVC4_INIT (RW) */
#define RBA_REG_MC_CGM_PCS_DIVC4_INIT_POS                                  RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_PCS_DIVC4_INIT_LEN                                  RBA_REG_MC_CGM_UL(16)

/* RBA_REG_MC_CGM_PCS_DIVE4_DIVE (RW) */
#define RBA_REG_MC_CGM_PCS_DIVE4_DIVE_POS                                  RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_PCS_DIVE4_DIVE_LEN                                  RBA_REG_MC_CGM_UL(20)

/* RBA_REG_MC_CGM_PCS_DIVS4_DIVS (RW) */
#define RBA_REG_MC_CGM_PCS_DIVS4_DIVS_POS                                  RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_PCS_DIVS4_DIVS_LEN                                  RBA_REG_MC_CGM_UL(20)

/* RBA_REG_MC_CGM_SC_DIV_RC_SYS_DIV_RATIO_CHNG (RW) */
#define RBA_REG_MC_CGM_SC_DIV_RC_SYS_DIV_RATIO_CHNG_POS                    RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_SC_DIV_RC_SYS_DIV_RATIO_CHNG_LEN                    RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_DIV_UPD_TYPE_SYS_UPD_TYPE (RW) */
#define RBA_REG_MC_CGM_DIV_UPD_TYPE_SYS_UPD_TYPE_POS                       RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_DIV_UPD_TYPE_SYS_UPD_TYPE_LEN                       RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_DIV_UPD_TRIG_DIV_UPD_TRIGGER (WORZ) */
#define RBA_REG_MC_CGM_DIV_UPD_TRIG_DIV_UPD_TRIGGER_POS                    RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_DIV_UPD_TRIG_DIV_UPD_TRIGGER_LEN                    RBA_REG_MC_CGM_UL(32)

/* RBA_REG_MC_CGM_DIV_UPD_STAT_SYS_UPD_STAT (RW) */
#define RBA_REG_MC_CGM_DIV_UPD_STAT_SYS_UPD_STAT_POS                       RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_DIV_UPD_STAT_SYS_UPD_STAT_LEN                       RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_SC_SS_SWIP (RO) */
#define RBA_REG_MC_CGM_SC_SS_SWIP_POS                                      RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_SC_SS_SWIP_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_SC_SS_SWTRG (RO) */
#define RBA_REG_MC_CGM_SC_SS_SWTRG_POS                                     RBA_REG_MC_CGM_UL(17)
#define RBA_REG_MC_CGM_SC_SS_SWTRG_LEN                                     RBA_REG_MC_CGM_UL(3)

/* RBA_REG_MC_CGM_SC_SS_SELSTAT (RO) */
#define RBA_REG_MC_CGM_SC_SS_SELSTAT_POS                                   RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_SC_SS_SELSTAT_LEN                                   RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_SC_DCx_DIV (RW) */
#define RBA_REG_MC_CGM_SC_DCx_DIV_POS                                      RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_SC_DCx_DIV_LEN                                      RBA_REG_MC_CGM_UL(6)

/* RBA_REG_MC_CGM_SC_DCx_DE (RO) */
#define RBA_REG_MC_CGM_SC_DCx_DE_POS                                       RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_SC_DCx_DE_LEN                                       RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC0_SC_SELCTL (RW) */
#define RBA_REG_MC_CGM_AC0_SC_SELCTL_POS                                   RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC0_SC_SELCTL_LEN                                   RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC0_SS_SELSTAT (RO) */
#define RBA_REG_MC_CGM_AC0_SS_SELSTAT_POS                                  RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC0_SS_SELSTAT_LEN                                  RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC0_DC0_DIV (RW) */
#define RBA_REG_MC_CGM_AC0_DC0_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC0_DC0_DIV_LEN                                     RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC0_DC0_DE (RW) */
#define RBA_REG_MC_CGM_AC0_DC0_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC0_DC0_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC0_DC1_DIV (RW) */
#define RBA_REG_MC_CGM_AC0_DC1_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC0_DC1_DIV_LEN                                     RBA_REG_MC_CGM_UL(7)

/* RBA_REG_MC_CGM_AC0_DC1_DE (RW) */
#define RBA_REG_MC_CGM_AC0_DC1_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC0_DC1_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC0_DC2_DIV (RW) */
#define RBA_REG_MC_CGM_AC0_DC2_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC0_DC2_DIV_LEN                                     RBA_REG_MC_CGM_UL(7)

/* RBA_REG_MC_CGM_AC0_DC2_DE (RW) */
#define RBA_REG_MC_CGM_AC0_DC2_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC0_DC2_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC0_DC3_DIV_FMT (RW) */
#define RBA_REG_MC_CGM_AC0_DC3_DIV_FMT_POS                                 RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_AC0_DC3_DIV_FMT_LEN                                 RBA_REG_MC_CGM_UL(2)

/* RBA_REG_MC_CGM_AC0_DC3_DIV (RW) */
#define RBA_REG_MC_CGM_AC0_DC3_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC0_DC3_DIV_LEN                                     RBA_REG_MC_CGM_UL(9)

/* RBA_REG_MC_CGM_AC0_DC3_DE (RW) */
#define RBA_REG_MC_CGM_AC0_DC3_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC0_DC3_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC0_DC4_DIV (RW) */
#define RBA_REG_MC_CGM_AC0_DC4_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC0_DC4_DIV_LEN                                     RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC0_DC4_DE (RW) */
#define RBA_REG_MC_CGM_AC0_DC4_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC0_DC4_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC1_SC_SELCTL (RW) */
#define RBA_REG_MC_CGM_AC1_SC_SELCTL_POS                                   RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC1_SC_SELCTL_LEN                                   RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC1_SS_SELSTAT (RO) */
#define RBA_REG_MC_CGM_AC1_SS_SELSTAT_POS                                  RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC1_SS_SELSTAT_LEN                                  RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC1_DC0_DIV (RW) */
#define RBA_REG_MC_CGM_AC1_DC0_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC1_DC0_DIV_LEN                                     RBA_REG_MC_CGM_UL(7)

/* RBA_REG_MC_CGM_AC1_DC0_DE (RW) */
#define RBA_REG_MC_CGM_AC1_DC0_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC1_DC0_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC2_DCx_DIV (RW) */
#define RBA_REG_MC_CGM_AC2_DCx_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC2_DCx_DIV_LEN                                     RBA_REG_MC_CGM_UL(6)

/* RBA_REG_MC_CGM_AC2_DCx_DE (RW) */
#define RBA_REG_MC_CGM_AC2_DCx_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC2_DCx_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC3_SC_SELCTL (RW) */
#define RBA_REG_MC_CGM_AC3_SC_SELCTL_POS                                   RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC3_SC_SELCTL_LEN                                   RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC3_SS_SELSTAT (RO) */
#define RBA_REG_MC_CGM_AC3_SS_SELSTAT_POS                                  RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC3_SS_SELSTAT_LEN                                  RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC4_SC_SELCTL (RW) */
#define RBA_REG_MC_CGM_AC4_SC_SELCTL_POS                                   RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC4_SC_SELCTL_LEN                                   RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC4_SS_SELSTAT (RO) */
#define RBA_REG_MC_CGM_AC4_SS_SELSTAT_POS                                  RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC4_SS_SELSTAT_LEN                                  RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC5_DC0_DIV_FMT (RW) */
#define RBA_REG_MC_CGM_AC5_DC0_DIV_FMT_POS                                 RBA_REG_MC_CGM_UL(0)
#define RBA_REG_MC_CGM_AC5_DC0_DIV_FMT_LEN                                 RBA_REG_MC_CGM_UL(2)

/* RBA_REG_MC_CGM_AC5_DC0_DIV (RW) */
#define RBA_REG_MC_CGM_AC5_DC0_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC5_DC0_DIV_LEN                                     RBA_REG_MC_CGM_UL(13)

/* RBA_REG_MC_CGM_AC5_DC0_DE (RW) */
#define RBA_REG_MC_CGM_AC5_DC0_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC5_DC0_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC5_DC1_DIV (RW) */
#define RBA_REG_MC_CGM_AC5_DC1_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC5_DC1_DIV_LEN                                     RBA_REG_MC_CGM_UL(8)

/* RBA_REG_MC_CGM_AC5_DC1_DE (RW) */
#define RBA_REG_MC_CGM_AC5_DC1_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC5_DC1_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC5_DC2_DIV (RW) */
#define RBA_REG_MC_CGM_AC5_DC2_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC5_DC2_DIV_LEN                                     RBA_REG_MC_CGM_UL(10)

/* RBA_REG_MC_CGM_AC5_DC2_DE (RW) */
#define RBA_REG_MC_CGM_AC5_DC2_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC5_DC2_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC6_SC_SELCTL (RW) */
#define RBA_REG_MC_CGM_AC6_SC_SELCTL_POS                                   RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC6_SC_SELCTL_LEN                                   RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC6_SS_SELSTAT (RO) */
#define RBA_REG_MC_CGM_AC6_SS_SELSTAT_POS                                  RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC6_SS_SELSTAT_LEN                                  RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC6_DC0_DIV (RW) */
#define RBA_REG_MC_CGM_AC6_DC0_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC6_DC0_DIV_LEN                                     RBA_REG_MC_CGM_UL(9)

/* RBA_REG_MC_CGM_AC6_DC0_DE (RW) */
#define RBA_REG_MC_CGM_AC6_DC0_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC6_DC0_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC7_SC_SELCTL (RW) */
#define RBA_REG_MC_CGM_AC7_SC_SELCTL_POS                                   RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC7_SC_SELCTL_LEN                                   RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC7_SS_SELSTAT (RO) */
#define RBA_REG_MC_CGM_AC7_SS_SELSTAT_POS                                  RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC7_SS_SELSTAT_LEN                                  RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC7_DC0_DIV (RW) */
#define RBA_REG_MC_CGM_AC7_DC0_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC7_DC0_DIV_LEN                                     RBA_REG_MC_CGM_UL(9)

/* RBA_REG_MC_CGM_AC7_DC0_DE (RW) */
#define RBA_REG_MC_CGM_AC7_DC0_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC7_DC0_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC8_SC_SELCTL (RW) */
#define RBA_REG_MC_CGM_AC8_SC_SELCTL_POS                                   RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC8_SC_SELCTL_LEN                                   RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC8_SS_SELSTAT (RO) */
#define RBA_REG_MC_CGM_AC8_SS_SELSTAT_POS                                  RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC8_SS_SELSTAT_LEN                                  RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC8_DC0_DIV (RW) */
#define RBA_REG_MC_CGM_AC8_DC0_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC8_DC0_DIV_LEN                                     RBA_REG_MC_CGM_UL(6)

/* RBA_REG_MC_CGM_AC8_DC0_DE (RW) */
#define RBA_REG_MC_CGM_AC8_DC0_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC8_DC0_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC9_SC_SELCTL (RW) */
#define RBA_REG_MC_CGM_AC9_SC_SELCTL_POS                                   RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC9_SC_SELCTL_LEN                                   RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC9_SS_SELSTAT (RO) */
#define RBA_REG_MC_CGM_AC9_SS_SELSTAT_POS                                  RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC9_SS_SELSTAT_LEN                                  RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC9_DC0_DIV (RW) */
#define RBA_REG_MC_CGM_AC9_DC0_DIV_POS                                     RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC9_DC0_DIV_LEN                                     RBA_REG_MC_CGM_UL(6)

/* RBA_REG_MC_CGM_AC9_DC0_DE (RW) */
#define RBA_REG_MC_CGM_AC9_DC0_DE_POS                                      RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC9_DC0_DE_LEN                                      RBA_REG_MC_CGM_UL(1)

/* RBA_REG_MC_CGM_AC10_SC_SELCTL (RW) */
#define RBA_REG_MC_CGM_AC10_SC_SELCTL_POS                                  RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC10_SC_SELCTL_LEN                                  RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC10_SS_SELSTAT (RO) */
#define RBA_REG_MC_CGM_AC10_SS_SELSTAT_POS                                 RBA_REG_MC_CGM_UL(24)
#define RBA_REG_MC_CGM_AC10_SS_SELSTAT_LEN                                 RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC10_DC0_DIV (RW) */
#define RBA_REG_MC_CGM_AC10_DC0_DIV_POS                                    RBA_REG_MC_CGM_UL(16)
#define RBA_REG_MC_CGM_AC10_DC0_DIV_LEN                                    RBA_REG_MC_CGM_UL(4)

/* RBA_REG_MC_CGM_AC10_DC0_DE (RW) */
#define RBA_REG_MC_CGM_AC10_DC0_DE_POS                                     RBA_REG_MC_CGM_UL(31)
#define RBA_REG_MC_CGM_AC10_DC0_DE_LEN                                     RBA_REG_MC_CGM_UL(1)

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
