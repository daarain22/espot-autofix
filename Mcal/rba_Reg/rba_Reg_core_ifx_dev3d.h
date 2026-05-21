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

 #ifndef RBA_CORE_IFX_DEV3D_H
 #define RBA_CORE_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_CORE_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module CORE on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* This defines can only be used with _mtcr() _mfcr(). They are NOT usable with __mtcr __mfcr */
#define RBA_REG_CORE_DBGSR_MXCR_OFFSET        0xFD00
#define RBA_REG_CORE_EXEVT_MXCR_OFFSET        0xFD08
#define RBA_REG_CORE_CREVT_MXCR_OFFSET        0xFD0C
#define RBA_REG_CORE_SWEVT_MXCR_OFFSET        0xFD10
#define RBA_REG_CORE_TR0EVT_MXCR_OFFSET        0xF000
#define RBA_REG_CORE_TR1EVT_MXCR_OFFSET        0xF008
#define RBA_REG_CORE_TR2EVT_MXCR_OFFSET        0xF010
#define RBA_REG_CORE_TR3EVT_MXCR_OFFSET        0xF018
#define RBA_REG_CORE_TR4EVT_MXCR_OFFSET        0xF020
#define RBA_REG_CORE_TR5EVT_MXCR_OFFSET        0xF028
#define RBA_REG_CORE_TR6EVT_MXCR_OFFSET        0xF030
#define RBA_REG_CORE_TR7EVT_MXCR_OFFSET        0xF038
#define RBA_REG_CORE_TR0ADR_MXCR_OFFSET        0xF004
#define RBA_REG_CORE_TR1ADR_MXCR_OFFSET        0xF00C
#define RBA_REG_CORE_TR2ADR_MXCR_OFFSET        0xF014
#define RBA_REG_CORE_TR3ADR_MXCR_OFFSET        0xF01C
#define RBA_REG_CORE_TR4ADR_MXCR_OFFSET        0xF024
#define RBA_REG_CORE_TR5ADR_MXCR_OFFSET        0xF02C
#define RBA_REG_CORE_TR6ADR_MXCR_OFFSET        0xF034
#define RBA_REG_CORE_TR7ADR_MXCR_OFFSET        0xF03C
#define RBA_REG_CORE_TRIG_ACC_MXCR_OFFSET    0xFD30
#define RBA_REG_CORE_DMS_MXCR_OFFSET        0xFD40
#define RBA_REG_CORE_DCX_MXCR_OFFSET        0xFD44
#define RBA_REG_CORE_DBGTCR_MXCR_OFFSET        0xFD48
#define RBA_REG_CORE_CCTRL_MXCR_OFFSET        0xFC00
#define RBA_REG_CORE_CCNT_MXCR_OFFSET        0xFC04
#define RBA_REG_CORE_ICNT_MXCR_OFFSET        0xFC08
#define RBA_REG_CORE_M1CNT_MXCR_OFFSET        0xFC0C
#define RBA_REG_CORE_M2CNT_MXCR_OFFSET        0xFC10
#define RBA_REG_CORE_M3CNT_MXCR_OFFSET        0xFC14

#if 0
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 TR0EVT;                                          //[0xF881F000] : Trigger Event 0
    volatile uint32 TR0ADR;                                          //[0xF881F004] : Trigger Address 0
    volatile uint32 TR1EVT;                                          //[0xF881F008] : Trigger Event 1
    volatile uint32 TR1ADR;                                          //[0xF881F00C] : Trigger Address 1
    volatile uint32 TR2EVT;                                          //[0xF881F010] : Trigger Event 2
    volatile uint32 TR2ADR;                                          //[0xF881F014] : Trigger Address 2
    volatile uint32 TR3EVT;                                          //[0xF881F018] : Trigger Event 3
    volatile uint32 TR3ADR;                                          //[0xF881F01C] : Trigger Address 3
    volatile uint32 TR4EVT;                                          //[0xF881F020] : Trigger Event 4
    volatile uint32 TR4ADR;                                          //[0xF881F024] : Trigger Address 4
    volatile uint32 TR5EVT;                                          //[0xF881F028] : Trigger Event 5
    volatile uint32 TR5ADR;                                          //[0xF881F02C] : Trigger Address 5
    volatile uint32 TR6EVT;                                          //[0xF881F030] : Trigger Event 6
    volatile uint32 TR6ADR;                                          //[0xF881F034] : Trigger Address 6
    volatile uint32 TR7EVT;                                          //[0xF881F038] : Trigger Event 7
    volatile uint32 TR7ADR;                                          //[0xF881F03C] : Trigger Address 7
    volatile uint32 RESERVED0[752];                                  //[0xF881F040...0xF881FBFF] : reserved space
    volatile uint32 CCTRL;                                           //[0xF881FC00] : Counter Control
    volatile uint32 CCNT;                                            //[0xF881FC04] : CPU Clock Cycle Count
    volatile uint32 ICNT;                                            //[0xF881FC08] : Instruction Count
    volatile uint32 M1CNT;                                           //[0xF881FC0C] : Multi-Count Register 1
    volatile uint32 M2CNT;                                           //[0xF881FC10] : Multi-Count Register 2
    volatile uint32 M3CNT;                                           //[0xF881FC14] : Multi-Count Register 3
    volatile uint32 RESERVED1[58];                                   //[0xF881FC18...0xF881FCFF] : reserved space
    volatile uint32 DBGSR;                                           //[0xF881FD00] : Debug Status Register
    volatile uint32 RESERVED2[1];                                    //[0xF881FD04...0xF881FD07] : reserved space
    volatile uint32 EXEVT;                                           //[0xF881FD08] : External Event Register
    volatile uint32 CREVT;                                           //[0xF881FD0C] : Core Register Access Event
    volatile uint32 SWEVT;                                           //[0xF881FD10] : Software Debug Event
    volatile uint32 RESERVED3[7];                                    //[0xF881FD14...0xF881FD2F] : reserved space
    volatile uint32 TRIG_ACC;                                        //[0xF881FD30] : CPU0 Trigger Address x
    volatile uint32 RESERVED4[3];                                    //[0xF881FD34...0xF881FD3F] : reserved space
    volatile uint32 DMS;                                             //[0xF881FD40] : CPU0 Debug Monitor Start Address
    volatile uint32 DCX;                                             //[0xF881FD44] : CPU0 Debug Context Save Area Pointer
    volatile uint32 DBGTCR;                                          //[0xF881FD48] : Debug Trap Control Register
} rba_Reg_CORE_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_CORE_tst CORE0           RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CORE_tst CORE1           RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_CORE_tst CORE2           RBA_REG_ATTR_MEM_BSS_SECTION;

#endif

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

/* RBA_REG_CORE_TR0EVT_EVTA (RW) */
#define RBA_REG_CORE_TR0EVT_EVTA_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR0EVT_EVTA_LEN                                       RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_TR0EVT_BBM (RW) */
#define RBA_REG_CORE_TR0EVT_BBM_POS                                        RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_TR0EVT_BBM_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR0EVT_BOD (RW) */
#define RBA_REG_CORE_TR0EVT_BOD_POS                                        RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_TR0EVT_BOD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR0EVT_SUSP (RW) */
#define RBA_REG_CORE_TR0EVT_SUSP_POS                                       RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_TR0EVT_SUSP_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR0EVT_CNT (RW) */
#define RBA_REG_CORE_TR0EVT_CNT_POS                                        RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_TR0EVT_CNT_LEN                                        RBA_REG_CORE_UL(2)

/* RBA_REG_CORE_TR0EVT_TYP (RW) */
#define RBA_REG_CORE_TR0EVT_TYP_POS                                        RBA_REG_CORE_UL(12)
#define RBA_REG_CORE_TR0EVT_TYP_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR0EVT_RNG (RW) */
#define RBA_REG_CORE_TR0EVT_RNG_POS                                        RBA_REG_CORE_UL(13)
#define RBA_REG_CORE_TR0EVT_RNG_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR0EVT_ASI_EN (RW) */
#define RBA_REG_CORE_TR0EVT_ASI_EN_POS                                     RBA_REG_CORE_UL(15)
#define RBA_REG_CORE_TR0EVT_ASI_EN_LEN                                     RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR0EVT_ASI (RW) */
#define RBA_REG_CORE_TR0EVT_ASI_POS                                        RBA_REG_CORE_UL(16)
#define RBA_REG_CORE_TR0EVT_ASI_LEN                                        RBA_REG_CORE_UL(5)

/* RBA_REG_CORE_TR0EVT_AST (RW) */
#define RBA_REG_CORE_TR0EVT_AST_POS                                        RBA_REG_CORE_UL(27)
#define RBA_REG_CORE_TR0EVT_AST_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR0EVT_ALD (RW) */
#define RBA_REG_CORE_TR0EVT_ALD_POS                                        RBA_REG_CORE_UL(28)
#define RBA_REG_CORE_TR0EVT_ALD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR0ADR_ADDR (RW) */
#define RBA_REG_CORE_TR0ADR_ADDR_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR0ADR_ADDR_LEN                                       RBA_REG_CORE_UL(32)

/* RBA_REG_CORE_TR1EVT_EVTA (RW) */
#define RBA_REG_CORE_TR1EVT_EVTA_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR1EVT_EVTA_LEN                                       RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_TR1EVT_BBM (RW) */
#define RBA_REG_CORE_TR1EVT_BBM_POS                                        RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_TR1EVT_BBM_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR1EVT_BOD (RW) */
#define RBA_REG_CORE_TR1EVT_BOD_POS                                        RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_TR1EVT_BOD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR1EVT_SUSP (RW) */
#define RBA_REG_CORE_TR1EVT_SUSP_POS                                       RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_TR1EVT_SUSP_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR1EVT_CNT (RW) */
#define RBA_REG_CORE_TR1EVT_CNT_POS                                        RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_TR1EVT_CNT_LEN                                        RBA_REG_CORE_UL(2)

/* RBA_REG_CORE_TR1EVT_TYP (RW) */
#define RBA_REG_CORE_TR1EVT_TYP_POS                                        RBA_REG_CORE_UL(12)
#define RBA_REG_CORE_TR1EVT_TYP_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR1EVT_RNG (RW) */
#define RBA_REG_CORE_TR1EVT_RNG_POS                                        RBA_REG_CORE_UL(13)
#define RBA_REG_CORE_TR1EVT_RNG_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR1EVT_ASI_EN (RW) */
#define RBA_REG_CORE_TR1EVT_ASI_EN_POS                                     RBA_REG_CORE_UL(15)
#define RBA_REG_CORE_TR1EVT_ASI_EN_LEN                                     RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR1EVT_ASI (RW) */
#define RBA_REG_CORE_TR1EVT_ASI_POS                                        RBA_REG_CORE_UL(16)
#define RBA_REG_CORE_TR1EVT_ASI_LEN                                        RBA_REG_CORE_UL(5)

/* RBA_REG_CORE_TR1EVT_AST (RW) */
#define RBA_REG_CORE_TR1EVT_AST_POS                                        RBA_REG_CORE_UL(27)
#define RBA_REG_CORE_TR1EVT_AST_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR1EVT_ALD (RW) */
#define RBA_REG_CORE_TR1EVT_ALD_POS                                        RBA_REG_CORE_UL(28)
#define RBA_REG_CORE_TR1EVT_ALD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR1ADR_ADDR (RW) */
#define RBA_REG_CORE_TR1ADR_ADDR_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR1ADR_ADDR_LEN                                       RBA_REG_CORE_UL(32)

/* RBA_REG_CORE_TR2EVT_EVTA (RW) */
#define RBA_REG_CORE_TR2EVT_EVTA_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR2EVT_EVTA_LEN                                       RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_TR2EVT_BBM (RW) */
#define RBA_REG_CORE_TR2EVT_BBM_POS                                        RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_TR2EVT_BBM_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR2EVT_BOD (RW) */
#define RBA_REG_CORE_TR2EVT_BOD_POS                                        RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_TR2EVT_BOD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR2EVT_SUSP (RW) */
#define RBA_REG_CORE_TR2EVT_SUSP_POS                                       RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_TR2EVT_SUSP_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR2EVT_CNT (RW) */
#define RBA_REG_CORE_TR2EVT_CNT_POS                                        RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_TR2EVT_CNT_LEN                                        RBA_REG_CORE_UL(2)

/* RBA_REG_CORE_TR2EVT_TYP (RW) */
#define RBA_REG_CORE_TR2EVT_TYP_POS                                        RBA_REG_CORE_UL(12)
#define RBA_REG_CORE_TR2EVT_TYP_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR2EVT_RNG (RW) */
#define RBA_REG_CORE_TR2EVT_RNG_POS                                        RBA_REG_CORE_UL(13)
#define RBA_REG_CORE_TR2EVT_RNG_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR2EVT_ASI_EN (RW) */
#define RBA_REG_CORE_TR2EVT_ASI_EN_POS                                     RBA_REG_CORE_UL(15)
#define RBA_REG_CORE_TR2EVT_ASI_EN_LEN                                     RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR2EVT_ASI (RW) */
#define RBA_REG_CORE_TR2EVT_ASI_POS                                        RBA_REG_CORE_UL(16)
#define RBA_REG_CORE_TR2EVT_ASI_LEN                                        RBA_REG_CORE_UL(5)

/* RBA_REG_CORE_TR2EVT_AST (RW) */
#define RBA_REG_CORE_TR2EVT_AST_POS                                        RBA_REG_CORE_UL(27)
#define RBA_REG_CORE_TR2EVT_AST_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR2EVT_ALD (RW) */
#define RBA_REG_CORE_TR2EVT_ALD_POS                                        RBA_REG_CORE_UL(28)
#define RBA_REG_CORE_TR2EVT_ALD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR2ADR_ADDR (RW) */
#define RBA_REG_CORE_TR2ADR_ADDR_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR2ADR_ADDR_LEN                                       RBA_REG_CORE_UL(32)

/* RBA_REG_CORE_TR3EVT_EVTA (RW) */
#define RBA_REG_CORE_TR3EVT_EVTA_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR3EVT_EVTA_LEN                                       RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_TR3EVT_BBM (RW) */
#define RBA_REG_CORE_TR3EVT_BBM_POS                                        RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_TR3EVT_BBM_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR3EVT_BOD (RW) */
#define RBA_REG_CORE_TR3EVT_BOD_POS                                        RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_TR3EVT_BOD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR3EVT_SUSP (RW) */
#define RBA_REG_CORE_TR3EVT_SUSP_POS                                       RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_TR3EVT_SUSP_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR3EVT_CNT (RW) */
#define RBA_REG_CORE_TR3EVT_CNT_POS                                        RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_TR3EVT_CNT_LEN                                        RBA_REG_CORE_UL(2)

/* RBA_REG_CORE_TR3EVT_TYP (RW) */
#define RBA_REG_CORE_TR3EVT_TYP_POS                                        RBA_REG_CORE_UL(12)
#define RBA_REG_CORE_TR3EVT_TYP_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR3EVT_RNG (RW) */
#define RBA_REG_CORE_TR3EVT_RNG_POS                                        RBA_REG_CORE_UL(13)
#define RBA_REG_CORE_TR3EVT_RNG_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR3EVT_ASI_EN (RW) */
#define RBA_REG_CORE_TR3EVT_ASI_EN_POS                                     RBA_REG_CORE_UL(15)
#define RBA_REG_CORE_TR3EVT_ASI_EN_LEN                                     RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR3EVT_ASI (RW) */
#define RBA_REG_CORE_TR3EVT_ASI_POS                                        RBA_REG_CORE_UL(16)
#define RBA_REG_CORE_TR3EVT_ASI_LEN                                        RBA_REG_CORE_UL(5)

/* RBA_REG_CORE_TR3EVT_AST (RW) */
#define RBA_REG_CORE_TR3EVT_AST_POS                                        RBA_REG_CORE_UL(27)
#define RBA_REG_CORE_TR3EVT_AST_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR3EVT_ALD (RW) */
#define RBA_REG_CORE_TR3EVT_ALD_POS                                        RBA_REG_CORE_UL(28)
#define RBA_REG_CORE_TR3EVT_ALD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR3ADR_ADDR (RW) */
#define RBA_REG_CORE_TR3ADR_ADDR_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR3ADR_ADDR_LEN                                       RBA_REG_CORE_UL(32)

/* RBA_REG_CORE_TR4EVT_EVTA (RW) */
#define RBA_REG_CORE_TR4EVT_EVTA_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR4EVT_EVTA_LEN                                       RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_TR4EVT_BBM (RW) */
#define RBA_REG_CORE_TR4EVT_BBM_POS                                        RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_TR4EVT_BBM_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR4EVT_BOD (RW) */
#define RBA_REG_CORE_TR4EVT_BOD_POS                                        RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_TR4EVT_BOD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR4EVT_SUSP (RW) */
#define RBA_REG_CORE_TR4EVT_SUSP_POS                                       RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_TR4EVT_SUSP_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR4EVT_CNT (RW) */
#define RBA_REG_CORE_TR4EVT_CNT_POS                                        RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_TR4EVT_CNT_LEN                                        RBA_REG_CORE_UL(2)

/* RBA_REG_CORE_TR4EVT_TYP (RW) */
#define RBA_REG_CORE_TR4EVT_TYP_POS                                        RBA_REG_CORE_UL(12)
#define RBA_REG_CORE_TR4EVT_TYP_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR4EVT_RNG (RW) */
#define RBA_REG_CORE_TR4EVT_RNG_POS                                        RBA_REG_CORE_UL(13)
#define RBA_REG_CORE_TR4EVT_RNG_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR4EVT_ASI_EN (RW) */
#define RBA_REG_CORE_TR4EVT_ASI_EN_POS                                     RBA_REG_CORE_UL(15)
#define RBA_REG_CORE_TR4EVT_ASI_EN_LEN                                     RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR4EVT_ASI (RW) */
#define RBA_REG_CORE_TR4EVT_ASI_POS                                        RBA_REG_CORE_UL(16)
#define RBA_REG_CORE_TR4EVT_ASI_LEN                                        RBA_REG_CORE_UL(5)

/* RBA_REG_CORE_TR4EVT_AST (RW) */
#define RBA_REG_CORE_TR4EVT_AST_POS                                        RBA_REG_CORE_UL(27)
#define RBA_REG_CORE_TR4EVT_AST_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR4EVT_ALD (RW) */
#define RBA_REG_CORE_TR4EVT_ALD_POS                                        RBA_REG_CORE_UL(28)
#define RBA_REG_CORE_TR4EVT_ALD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR4ADR_ADDR (RW) */
#define RBA_REG_CORE_TR4ADR_ADDR_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR4ADR_ADDR_LEN                                       RBA_REG_CORE_UL(32)

/* RBA_REG_CORE_TR5EVT_EVTA (RW) */
#define RBA_REG_CORE_TR5EVT_EVTA_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR5EVT_EVTA_LEN                                       RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_TR5EVT_BBM (RW) */
#define RBA_REG_CORE_TR5EVT_BBM_POS                                        RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_TR5EVT_BBM_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR5EVT_BOD (RW) */
#define RBA_REG_CORE_TR5EVT_BOD_POS                                        RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_TR5EVT_BOD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR5EVT_SUSP (RW) */
#define RBA_REG_CORE_TR5EVT_SUSP_POS                                       RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_TR5EVT_SUSP_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR5EVT_CNT (RW) */
#define RBA_REG_CORE_TR5EVT_CNT_POS                                        RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_TR5EVT_CNT_LEN                                        RBA_REG_CORE_UL(2)

/* RBA_REG_CORE_TR5EVT_TYP (RW) */
#define RBA_REG_CORE_TR5EVT_TYP_POS                                        RBA_REG_CORE_UL(12)
#define RBA_REG_CORE_TR5EVT_TYP_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR5EVT_RNG (RW) */
#define RBA_REG_CORE_TR5EVT_RNG_POS                                        RBA_REG_CORE_UL(13)
#define RBA_REG_CORE_TR5EVT_RNG_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR5EVT_ASI_EN (RW) */
#define RBA_REG_CORE_TR5EVT_ASI_EN_POS                                     RBA_REG_CORE_UL(15)
#define RBA_REG_CORE_TR5EVT_ASI_EN_LEN                                     RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR5EVT_ASI (RW) */
#define RBA_REG_CORE_TR5EVT_ASI_POS                                        RBA_REG_CORE_UL(16)
#define RBA_REG_CORE_TR5EVT_ASI_LEN                                        RBA_REG_CORE_UL(5)

/* RBA_REG_CORE_TR5EVT_AST (RW) */
#define RBA_REG_CORE_TR5EVT_AST_POS                                        RBA_REG_CORE_UL(27)
#define RBA_REG_CORE_TR5EVT_AST_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR5EVT_ALD (RW) */
#define RBA_REG_CORE_TR5EVT_ALD_POS                                        RBA_REG_CORE_UL(28)
#define RBA_REG_CORE_TR5EVT_ALD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR5ADR_ADDR (RW) */
#define RBA_REG_CORE_TR5ADR_ADDR_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR5ADR_ADDR_LEN                                       RBA_REG_CORE_UL(32)

/* RBA_REG_CORE_TR6EVT_EVTA (RW) */
#define RBA_REG_CORE_TR6EVT_EVTA_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR6EVT_EVTA_LEN                                       RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_TR6EVT_BBM (RW) */
#define RBA_REG_CORE_TR6EVT_BBM_POS                                        RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_TR6EVT_BBM_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR6EVT_BOD (RW) */
#define RBA_REG_CORE_TR6EVT_BOD_POS                                        RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_TR6EVT_BOD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR6EVT_SUSP (RW) */
#define RBA_REG_CORE_TR6EVT_SUSP_POS                                       RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_TR6EVT_SUSP_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR6EVT_CNT (RW) */
#define RBA_REG_CORE_TR6EVT_CNT_POS                                        RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_TR6EVT_CNT_LEN                                        RBA_REG_CORE_UL(2)

/* RBA_REG_CORE_TR6EVT_TYP (RW) */
#define RBA_REG_CORE_TR6EVT_TYP_POS                                        RBA_REG_CORE_UL(12)
#define RBA_REG_CORE_TR6EVT_TYP_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR6EVT_RNG (RW) */
#define RBA_REG_CORE_TR6EVT_RNG_POS                                        RBA_REG_CORE_UL(13)
#define RBA_REG_CORE_TR6EVT_RNG_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR6EVT_ASI_EN (RW) */
#define RBA_REG_CORE_TR6EVT_ASI_EN_POS                                     RBA_REG_CORE_UL(15)
#define RBA_REG_CORE_TR6EVT_ASI_EN_LEN                                     RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR6EVT_ASI (RW) */
#define RBA_REG_CORE_TR6EVT_ASI_POS                                        RBA_REG_CORE_UL(16)
#define RBA_REG_CORE_TR6EVT_ASI_LEN                                        RBA_REG_CORE_UL(5)

/* RBA_REG_CORE_TR6EVT_AST (RW) */
#define RBA_REG_CORE_TR6EVT_AST_POS                                        RBA_REG_CORE_UL(27)
#define RBA_REG_CORE_TR6EVT_AST_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR6EVT_ALD (RW) */
#define RBA_REG_CORE_TR6EVT_ALD_POS                                        RBA_REG_CORE_UL(28)
#define RBA_REG_CORE_TR6EVT_ALD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR6ADR_ADDR (RW) */
#define RBA_REG_CORE_TR6ADR_ADDR_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR6ADR_ADDR_LEN                                       RBA_REG_CORE_UL(32)

/* RBA_REG_CORE_TR7EVT_EVTA (RW) */
#define RBA_REG_CORE_TR7EVT_EVTA_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR7EVT_EVTA_LEN                                       RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_TR7EVT_BBM (RW) */
#define RBA_REG_CORE_TR7EVT_BBM_POS                                        RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_TR7EVT_BBM_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR7EVT_BOD (RW) */
#define RBA_REG_CORE_TR7EVT_BOD_POS                                        RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_TR7EVT_BOD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR7EVT_SUSP (RW) */
#define RBA_REG_CORE_TR7EVT_SUSP_POS                                       RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_TR7EVT_SUSP_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR7EVT_CNT (RW) */
#define RBA_REG_CORE_TR7EVT_CNT_POS                                        RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_TR7EVT_CNT_LEN                                        RBA_REG_CORE_UL(2)

/* RBA_REG_CORE_TR7EVT_TYP (RW) */
#define RBA_REG_CORE_TR7EVT_TYP_POS                                        RBA_REG_CORE_UL(12)
#define RBA_REG_CORE_TR7EVT_TYP_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR7EVT_RNG (RW) */
#define RBA_REG_CORE_TR7EVT_RNG_POS                                        RBA_REG_CORE_UL(13)
#define RBA_REG_CORE_TR7EVT_RNG_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR7EVT_ASI_EN (RW) */
#define RBA_REG_CORE_TR7EVT_ASI_EN_POS                                     RBA_REG_CORE_UL(15)
#define RBA_REG_CORE_TR7EVT_ASI_EN_LEN                                     RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR7EVT_ASI (RW) */
#define RBA_REG_CORE_TR7EVT_ASI_POS                                        RBA_REG_CORE_UL(16)
#define RBA_REG_CORE_TR7EVT_ASI_LEN                                        RBA_REG_CORE_UL(5)

/* RBA_REG_CORE_TR7EVT_AST (RW) */
#define RBA_REG_CORE_TR7EVT_AST_POS                                        RBA_REG_CORE_UL(27)
#define RBA_REG_CORE_TR7EVT_AST_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR7EVT_ALD (RW) */
#define RBA_REG_CORE_TR7EVT_ALD_POS                                        RBA_REG_CORE_UL(28)
#define RBA_REG_CORE_TR7EVT_ALD_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TR7ADR_ADDR (RW) */
#define RBA_REG_CORE_TR7ADR_ADDR_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TR7ADR_ADDR_LEN                                       RBA_REG_CORE_UL(32)

/* RBA_REG_CORE_CCTRL_CM (RW) */
#define RBA_REG_CORE_CCTRL_CM_POS                                          RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_CCTRL_CM_LEN                                          RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_CCTRL_CE (RW) */
#define RBA_REG_CORE_CCTRL_CE_POS                                          RBA_REG_CORE_UL(1)
#define RBA_REG_CORE_CCTRL_CE_LEN                                          RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_CCTRL_M1 (RW) */
#define RBA_REG_CORE_CCTRL_M1_POS                                          RBA_REG_CORE_UL(2)
#define RBA_REG_CORE_CCTRL_M1_LEN                                          RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_CCTRL_M2 (RW) */
#define RBA_REG_CORE_CCTRL_M2_POS                                          RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_CCTRL_M2_LEN                                          RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_CCTRL_M3 (RW) */
#define RBA_REG_CORE_CCTRL_M3_POS                                          RBA_REG_CORE_UL(8)
#define RBA_REG_CORE_CCTRL_M3_LEN                                          RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_CCNT_COUNTVALUE (RW) */
#define RBA_REG_CORE_CCNT_COUNTVALUE_POS                                   RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_CCNT_COUNTVALUE_LEN                                   RBA_REG_CORE_UL(31)

/* RBA_REG_CORE_CCNT_SOVF (RW) */
#define RBA_REG_CORE_CCNT_SOVF_POS                                         RBA_REG_CORE_UL(31)
#define RBA_REG_CORE_CCNT_SOVF_LEN                                         RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_ICNT_COUNTVALUE (RW) */
#define RBA_REG_CORE_ICNT_COUNTVALUE_POS                                   RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_ICNT_COUNTVALUE_LEN                                   RBA_REG_CORE_UL(31)

/* RBA_REG_CORE_ICNT_SOVF (RW) */
#define RBA_REG_CORE_ICNT_SOVF_POS                                         RBA_REG_CORE_UL(31)
#define RBA_REG_CORE_ICNT_SOVF_LEN                                         RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_M1CNT_COUNTVALUE (RW) */
#define RBA_REG_CORE_M1CNT_COUNTVALUE_POS                                  RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_M1CNT_COUNTVALUE_LEN                                  RBA_REG_CORE_UL(31)

/* RBA_REG_CORE_M1CNT_SOVF (RW) */
#define RBA_REG_CORE_M1CNT_SOVF_POS                                        RBA_REG_CORE_UL(31)
#define RBA_REG_CORE_M1CNT_SOVF_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_M2CNT_COUNTVALUE (RW) */
#define RBA_REG_CORE_M2CNT_COUNTVALUE_POS                                  RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_M2CNT_COUNTVALUE_LEN                                  RBA_REG_CORE_UL(31)

/* RBA_REG_CORE_M2CNT_SOVF (RW) */
#define RBA_REG_CORE_M2CNT_SOVF_POS                                        RBA_REG_CORE_UL(31)
#define RBA_REG_CORE_M2CNT_SOVF_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_M3CNT_COUNTVALUE (RW) */
#define RBA_REG_CORE_M3CNT_COUNTVALUE_POS                                  RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_M3CNT_COUNTVALUE_LEN                                  RBA_REG_CORE_UL(31)

/* RBA_REG_CORE_M3CNT_SOVF (RW) */
#define RBA_REG_CORE_M3CNT_SOVF_POS                                        RBA_REG_CORE_UL(31)
#define RBA_REG_CORE_M3CNT_SOVF_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_DBGSR_DE (RH) */
#define RBA_REG_CORE_DBGSR_DE_POS                                          RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_DBGSR_DE_LEN                                          RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_DBGSR_HALT (RWH) */
#define RBA_REG_CORE_DBGSR_HALT_POS                                        RBA_REG_CORE_UL(1)
#define RBA_REG_CORE_DBGSR_HALT_LEN                                        RBA_REG_CORE_UL(2)

/* RBA_REG_CORE_DBGSR_SIH (RH) */
#define RBA_REG_CORE_DBGSR_SIH_POS                                         RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_DBGSR_SIH_LEN                                         RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_DBGSR_SUSP (RWH) */
#define RBA_REG_CORE_DBGSR_SUSP_POS                                        RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_DBGSR_SUSP_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_DBGSR_PREVSUSP (RH) */
#define RBA_REG_CORE_DBGSR_PREVSUSP_POS                                    RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_DBGSR_PREVSUSP_LEN                                    RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_DBGSR_PEVT (RWH) */
#define RBA_REG_CORE_DBGSR_PEVT_POS                                        RBA_REG_CORE_UL(7)
#define RBA_REG_CORE_DBGSR_PEVT_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_DBGSR_EVTSRC (RH) */
#define RBA_REG_CORE_DBGSR_EVTSRC_POS                                      RBA_REG_CORE_UL(8)
#define RBA_REG_CORE_DBGSR_EVTSRC_LEN                                      RBA_REG_CORE_UL(5)

/* RBA_REG_CORE_EXEVT_EVTA (RW) */
#define RBA_REG_CORE_EXEVT_EVTA_POS                                        RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_EXEVT_EVTA_LEN                                        RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_EXEVT_BBM (RW) */
#define RBA_REG_CORE_EXEVT_BBM_POS                                         RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_EXEVT_BBM_LEN                                         RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_EXEVT_BOD (RW) */
#define RBA_REG_CORE_EXEVT_BOD_POS                                         RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_EXEVT_BOD_LEN                                         RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_EXEVT_SUSP (RW) */
#define RBA_REG_CORE_EXEVT_SUSP_POS                                        RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_EXEVT_SUSP_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_EXEVT_CNT (RW) */
#define RBA_REG_CORE_EXEVT_CNT_POS                                         RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_EXEVT_CNT_LEN                                         RBA_REG_CORE_UL(2)

/* RBA_REG_CORE_CREVT_EVTA (RW) */
#define RBA_REG_CORE_CREVT_EVTA_POS                                        RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_CREVT_EVTA_LEN                                        RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_CREVT_BBM (RW) */
#define RBA_REG_CORE_CREVT_BBM_POS                                         RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_CREVT_BBM_LEN                                         RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_CREVT_BOD (RW) */
#define RBA_REG_CORE_CREVT_BOD_POS                                         RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_CREVT_BOD_LEN                                         RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_CREVT_SUSP (RW) */
#define RBA_REG_CORE_CREVT_SUSP_POS                                        RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_CREVT_SUSP_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_CREVT_CNT (RW) */
#define RBA_REG_CORE_CREVT_CNT_POS                                         RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_CREVT_CNT_LEN                                         RBA_REG_CORE_UL(2)

/* RBA_REG_CORE_SWEVT_EVTA (RW) */
#define RBA_REG_CORE_SWEVT_EVTA_POS                                        RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_SWEVT_EVTA_LEN                                        RBA_REG_CORE_UL(3)

/* RBA_REG_CORE_SWEVT_BBM (RW) */
#define RBA_REG_CORE_SWEVT_BBM_POS                                         RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_SWEVT_BBM_LEN                                         RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_SWEVT_BOD (RW) */
#define RBA_REG_CORE_SWEVT_BOD_POS                                         RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_SWEVT_BOD_LEN                                         RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_SWEVT_SUSP (RW) */
#define RBA_REG_CORE_SWEVT_SUSP_POS                                        RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_SWEVT_SUSP_LEN                                        RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_SWEVT_CNT (RW) */
#define RBA_REG_CORE_SWEVT_CNT_POS                                         RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_SWEVT_CNT_LEN                                         RBA_REG_CORE_UL(2)

/* RBA_REG_CORE_TRIG_ACC_T0 (RH) */
#define RBA_REG_CORE_TRIG_ACC_T0_POS                                       RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_TRIG_ACC_T0_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TRIG_ACC_T1 (RH) */
#define RBA_REG_CORE_TRIG_ACC_T1_POS                                       RBA_REG_CORE_UL(1)
#define RBA_REG_CORE_TRIG_ACC_T1_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TRIG_ACC_T2 (RH) */
#define RBA_REG_CORE_TRIG_ACC_T2_POS                                       RBA_REG_CORE_UL(2)
#define RBA_REG_CORE_TRIG_ACC_T2_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TRIG_ACC_T3 (RH) */
#define RBA_REG_CORE_TRIG_ACC_T3_POS                                       RBA_REG_CORE_UL(3)
#define RBA_REG_CORE_TRIG_ACC_T3_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TRIG_ACC_T4 (RH) */
#define RBA_REG_CORE_TRIG_ACC_T4_POS                                       RBA_REG_CORE_UL(4)
#define RBA_REG_CORE_TRIG_ACC_T4_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TRIG_ACC_T5 (RH) */
#define RBA_REG_CORE_TRIG_ACC_T5_POS                                       RBA_REG_CORE_UL(5)
#define RBA_REG_CORE_TRIG_ACC_T5_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TRIG_ACC_T6 (RH) */
#define RBA_REG_CORE_TRIG_ACC_T6_POS                                       RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_TRIG_ACC_T6_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_TRIG_ACC_T7 (RH) */
#define RBA_REG_CORE_TRIG_ACC_T7_POS                                       RBA_REG_CORE_UL(7)
#define RBA_REG_CORE_TRIG_ACC_T7_LEN                                       RBA_REG_CORE_UL(1)

/* RBA_REG_CORE_DMS_DMSVALUE (RW) */
#define RBA_REG_CORE_DMS_DMSVALUE_POS                                      RBA_REG_CORE_UL(1)
#define RBA_REG_CORE_DMS_DMSVALUE_LEN                                      RBA_REG_CORE_UL(31)

/* RBA_REG_CORE_DCX_DCXVALUE (RW) */
#define RBA_REG_CORE_DCX_DCXVALUE_POS                                      RBA_REG_CORE_UL(6)
#define RBA_REG_CORE_DCX_DCXVALUE_LEN                                      RBA_REG_CORE_UL(26)

/* RBA_REG_CORE_DBGTCR_DTA (RWH) */
#define RBA_REG_CORE_DBGTCR_DTA_POS                                        RBA_REG_CORE_UL(0)
#define RBA_REG_CORE_DBGTCR_DTA_LEN                                        RBA_REG_CORE_UL(1)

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
