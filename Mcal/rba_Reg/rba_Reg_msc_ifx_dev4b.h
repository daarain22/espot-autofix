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

 #ifndef RBA_MSC_IFX_DEV4B_H
 #define RBA_MSC_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_MSC_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MSC on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             //[0xF0002800] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0002804...0xF0002807] : reserved space
    volatile uint32 ID;                                              //[0xF0002808] : Module Identification Register
    volatile uint32 FDR;                                             //[0xF000280C] : Fractional Divider Register
    volatile uint32 USR;                                             //[0xF0002810] : Upstream Status Register
    volatile uint32 DSC;                                             //[0xF0002814] : Downstream Control Register
    volatile uint32 DSS;                                             //[0xF0002818] : Downstream Status Register
    volatile uint32 DD;                                              //[0xF000281C] : Downstream Data Register
    volatile uint32 DC;                                              //[0xF0002820] : Downstream Command Register
    volatile uint32 DSDSL;                                           //[0xF0002824] : Downstream Select Data Source Low Register
    volatile uint32 DSDSH;                                           //[0xF0002828] : Downstream Select Data Source High Register
    volatile uint32 ESR;                                             //[0xF000282C] : Emergency Stop Register
    volatile uint32 UD[4];                                           //[0xF0002830...0xF000283C] : Upstream Data Register 0
    volatile uint32 ICR;                                             //[0xF0002840] : Interrupt Control Register
    volatile uint32 ISR;                                             //[0xF0002844] : Interrupt Status Register
    volatile uint32 ISC;                                             //[0xF0002848] : Interrupt Set Clear Register
    volatile uint32 OCR;                                             //[0xF000284C] : Output Control Register
    volatile uint32 RESERVED1[2];                                    //[0xF0002850...0xF0002857] : reserved space
    volatile uint32 DSCE;                                            //[0xF0002858] : Downstream Control Enhanced Register 1
    volatile uint32 USCE;                                            //[0xF000285C] : Upstream Control Enhanced Register 1
    volatile uint32 DSDSLE;                                          //[0xF0002860] : Downstream Select Data Source Low Extension Register
    volatile uint32 DSDSHE;                                          //[0xF0002864] : Downstream Select Data Source High Register
    volatile uint32 ESRE;                                            //[0xF0002868] : Emergency Stop Extension Register
    volatile uint32 DDE;                                             //[0xF000286C] : Downstream Data Extension Register
    volatile uint32 DDM;                                             //[0xF0002870] : Downstream Data Mirror Register
    volatile uint32 DSTE;                                            //[0xF0002874] : Downstream Timing Extension Register
    volatile uint32 RESERVED2[2];                                    //[0xF0002878...0xF000287F] : reserved space
    volatile uint32 ABC;                                             //[0xF0002880] : Asynchronous Block Configuration Register
    volatile uint32 RESERVED3[25];                                   //[0xF0002884...0xF00028E7] : reserved space
    volatile uint32 OCS;                                             //[0xF00028E8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF00028EC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF00028F0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF00028F4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF00028F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00028FC] : Access Enable Register 0
} rba_Reg_MSC_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_MSC_tst MSC0             RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_MSC_tst MSC1             RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_MSC_tst MSC2             RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_MSC_tst MSC[3]           RBA_REG_ATTR_MEM_ZBSS_SECTION;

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

/* RBA_REG_MSC_CLC_DISR (RW) */
#define RBA_REG_MSC_CLC_DISR_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_CLC_DISR_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_CLC_DISS (RH) */
#define RBA_REG_MSC_CLC_DISS_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_CLC_DISS_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_CLC_EDIS (RW) */
#define RBA_REG_MSC_CLC_EDIS_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_CLC_EDIS_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ID_MODREV (R) */
#define RBA_REG_MSC_ID_MODREV_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ID_MODREV_LEN                                          RBA_REG_MSC_UL(8)

/* RBA_REG_MSC_ID_MODTYPE (R) */
#define RBA_REG_MSC_ID_MODTYPE_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_ID_MODTYPE_LEN                                         RBA_REG_MSC_UL(8)

/* RBA_REG_MSC_ID_MODNUM (R) */
#define RBA_REG_MSC_ID_MODNUMBER_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_ID_MODNUMBER_LEN                                       RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_FDR_STEP (RW) */
#define RBA_REG_MSC_FDR_STEP_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_FDR_STEP_LEN                                           RBA_REG_MSC_UL(10)

/* RBA_REG_MSC_FDR_DM (RW) */
#define RBA_REG_MSC_FDR_DM_POS                                             RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_FDR_DM_LEN                                             RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_FDR_RESULT (RH) */
#define RBA_REG_MSC_FDR_RESULT_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_FDR_RESULT_LEN                                         RBA_REG_MSC_UL(10)

/* RBA_REG_MSC_FDR_ENHW (RW) */
#define RBA_REG_MSC_FDR_ENHW_POS                                           RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_FDR_ENHW_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_FDR_DISCLK (RWH) */
#define RBA_REG_MSC_FDR_DISCLK_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC_FDR_DISCLK_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USR_UFT (RW) */
#define RBA_REG_MSC_USR_UFT_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_USR_UFT_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USR_URR (RW) */
#define RBA_REG_MSC_USR_URR_POS                                            RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_USR_URR_LEN                                            RBA_REG_MSC_UL(3)

/* RBA_REG_MSC_USR_PCTR (RW) */
#define RBA_REG_MSC_USR_PCTR_POS                                           RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_USR_PCTR_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USR_SRDC (RW) */
#define RBA_REG_MSC_USR_SRDC_POS                                           RBA_REG_MSC_UL(5)
#define RBA_REG_MSC_USR_SRDC_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USR_UC (RH) */
#define RBA_REG_MSC_USR_UC_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_USR_UC_LEN                                             RBA_REG_MSC_UL(5)

/* RBA_REG_MSC_DSC_TM (RW) */
#define RBA_REG_MSC_DSC_TM_POS                                             RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DSC_TM_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSC_CP (RH) */
#define RBA_REG_MSC_DSC_CP_POS                                             RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_DSC_CP_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSC_DP (RH) */
#define RBA_REG_MSC_DSC_DP_POS                                             RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_DSC_DP_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSC_NDBL (RW) */
#define RBA_REG_MSC_DSC_NDBL_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_DSC_NDBL_LEN                                           RBA_REG_MSC_UL(5)

/* RBA_REG_MSC_DSC_NDBH (RW) */
#define RBA_REG_MSC_DSC_NDBH_POS                                           RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_DSC_NDBH_LEN                                           RBA_REG_MSC_UL(5)

/* RBA_REG_MSC_DSC_ENSELL (RW) */
#define RBA_REG_MSC_DSC_ENSELL_POS                                         RBA_REG_MSC_UL(13)
#define RBA_REG_MSC_DSC_ENSELL_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSC_ENSELH (RW) */
#define RBA_REG_MSC_DSC_ENSELH_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_DSC_ENSELH_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSC_DSDIS (RH) */
#define RBA_REG_MSC_DSC_DSDIS_POS                                          RBA_REG_MSC_UL(15)
#define RBA_REG_MSC_DSC_DSDIS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSC_NBC (RW) */
#define RBA_REG_MSC_DSC_NBC_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DSC_NBC_LEN                                            RBA_REG_MSC_UL(6)

/* RBA_REG_MSC_DSC_PPD (RW) */
#define RBA_REG_MSC_DSC_PPD_POS                                            RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_DSC_PPD_LEN                                            RBA_REG_MSC_UL(5)

/* RBA_REG_MSC_DSS_PFC (RH) */
#define RBA_REG_MSC_DSS_PFC_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DSS_PFC_LEN                                            RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_DSS_NPTF (RW) */
#define RBA_REG_MSC_DSS_NPTF_POS                                           RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_DSS_NPTF_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_DSS_DC (RH) */
#define RBA_REG_MSC_DSS_DC_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DSS_DC_LEN                                             RBA_REG_MSC_UL(8)

/* RBA_REG_MSC_DSS_DFA (RH) */
#define RBA_REG_MSC_DSS_DFA_POS                                            RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_DSS_DFA_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSS_CFA (RH) */
#define RBA_REG_MSC_DSS_CFA_POS                                            RBA_REG_MSC_UL(25)
#define RBA_REG_MSC_DSS_CFA_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DD_DDL (RW) */
#define RBA_REG_MSC_DD_DDL_POS                                             RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DD_DDL_LEN                                             RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_DD_DDH (RW) */
#define RBA_REG_MSC_DD_DDH_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DD_DDH_LEN                                             RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_DC_DCL (RW) */
#define RBA_REG_MSC_DC_DCL_POS                                             RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DC_DCL_LEN                                             RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_DC_DCH (RW) */
#define RBA_REG_MSC_DC_DCH_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DC_DCH_LEN                                             RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_DSDSL_SL0 (RW) */
#define RBA_REG_MSC_DSDSL_SL0_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DSDSL_SL0_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL1 (RW) */
#define RBA_REG_MSC_DSDSL_SL1_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_DSDSL_SL1_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL2 (RW) */
#define RBA_REG_MSC_DSDSL_SL2_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_DSDSL_SL2_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL3 (RW) */
#define RBA_REG_MSC_DSDSL_SL3_POS                                          RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_DSDSL_SL3_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL4 (RW) */
#define RBA_REG_MSC_DSDSL_SL4_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_DSDSL_SL4_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL5 (RW) */
#define RBA_REG_MSC_DSDSL_SL5_POS                                          RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_DSDSL_SL5_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL6 (RW) */
#define RBA_REG_MSC_DSDSL_SL6_POS                                          RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_DSDSL_SL6_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL7 (RW) */
#define RBA_REG_MSC_DSDSL_SL7_POS                                          RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_DSDSL_SL7_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL8 (RW) */
#define RBA_REG_MSC_DSDSL_SL8_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DSDSL_SL8_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL9 (RW) */
#define RBA_REG_MSC_DSDSL_SL9_POS                                          RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_DSDSL_SL9_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL10 (RW) */
#define RBA_REG_MSC_DSDSL_SL10_POS                                         RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_DSDSL_SL10_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL11 (RW) */
#define RBA_REG_MSC_DSDSL_SL11_POS                                         RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_DSDSL_SL11_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL12 (RW) */
#define RBA_REG_MSC_DSDSL_SL12_POS                                         RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_DSDSL_SL12_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL13 (RW) */
#define RBA_REG_MSC_DSDSL_SL13_POS                                         RBA_REG_MSC_UL(26)
#define RBA_REG_MSC_DSDSL_SL13_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL14 (RW) */
#define RBA_REG_MSC_DSDSL_SL14_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_DSDSL_SL14_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSL_SL15 (RW) */
#define RBA_REG_MSC_DSDSL_SL15_POS                                         RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_DSDSL_SL15_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH0 (RW) */
#define RBA_REG_MSC_DSDSH_SH0_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DSDSH_SH0_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH1 (RW) */
#define RBA_REG_MSC_DSDSH_SH1_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_DSDSH_SH1_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH2 (RW) */
#define RBA_REG_MSC_DSDSH_SH2_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_DSDSH_SH2_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH3 (RW) */
#define RBA_REG_MSC_DSDSH_SH3_POS                                          RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_DSDSH_SH3_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH4 (RW) */
#define RBA_REG_MSC_DSDSH_SH4_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_DSDSH_SH4_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH5 (RW) */
#define RBA_REG_MSC_DSDSH_SH5_POS                                          RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_DSDSH_SH5_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH6 (RW) */
#define RBA_REG_MSC_DSDSH_SH6_POS                                          RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_DSDSH_SH6_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH7 (RW) */
#define RBA_REG_MSC_DSDSH_SH7_POS                                          RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_DSDSH_SH7_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH8 (RW) */
#define RBA_REG_MSC_DSDSH_SH8_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DSDSH_SH8_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH9 (RW) */
#define RBA_REG_MSC_DSDSH_SH9_POS                                          RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_DSDSH_SH9_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH10 (RW) */
#define RBA_REG_MSC_DSDSH_SH10_POS                                         RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_DSDSH_SH10_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH11 (RW) */
#define RBA_REG_MSC_DSDSH_SH11_POS                                         RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_DSDSH_SH11_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH12 (RW) */
#define RBA_REG_MSC_DSDSH_SH12_POS                                         RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_DSDSH_SH12_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH13 (RW) */
#define RBA_REG_MSC_DSDSH_SH13_POS                                         RBA_REG_MSC_UL(26)
#define RBA_REG_MSC_DSDSH_SH13_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH14 (RW) */
#define RBA_REG_MSC_DSDSH_SH14_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_DSDSH_SH14_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSH_SH15 (RW) */
#define RBA_REG_MSC_DSDSH_SH15_POS                                         RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_DSDSH_SH15_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ESR_ENL0 (RW) */
#define RBA_REG_MSC_ESR_ENL0_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ESR_ENL0_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL1 (RW) */
#define RBA_REG_MSC_ESR_ENL1_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_ESR_ENL1_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL2 (RW) */
#define RBA_REG_MSC_ESR_ENL2_POS                                           RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_ESR_ENL2_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL3 (RW) */
#define RBA_REG_MSC_ESR_ENL3_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_ESR_ENL3_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL4 (RW) */
#define RBA_REG_MSC_ESR_ENL4_POS                                           RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_ESR_ENL4_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL5 (RW) */
#define RBA_REG_MSC_ESR_ENL5_POS                                           RBA_REG_MSC_UL(5)
#define RBA_REG_MSC_ESR_ENL5_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL6 (RW) */
#define RBA_REG_MSC_ESR_ENL6_POS                                           RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_ESR_ENL6_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL7 (RW) */
#define RBA_REG_MSC_ESR_ENL7_POS                                           RBA_REG_MSC_UL(7)
#define RBA_REG_MSC_ESR_ENL7_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL8 (RW) */
#define RBA_REG_MSC_ESR_ENL8_POS                                           RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_ESR_ENL8_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL9 (RW) */
#define RBA_REG_MSC_ESR_ENL9_POS                                           RBA_REG_MSC_UL(9)
#define RBA_REG_MSC_ESR_ENL9_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL10 (RW) */
#define RBA_REG_MSC_ESR_ENL10_POS                                          RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_ESR_ENL10_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL11 (RW) */
#define RBA_REG_MSC_ESR_ENL11_POS                                          RBA_REG_MSC_UL(11)
#define RBA_REG_MSC_ESR_ENL11_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL12 (RW) */
#define RBA_REG_MSC_ESR_ENL12_POS                                          RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_ESR_ENL12_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL13 (RW) */
#define RBA_REG_MSC_ESR_ENL13_POS                                          RBA_REG_MSC_UL(13)
#define RBA_REG_MSC_ESR_ENL13_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL14 (RW) */
#define RBA_REG_MSC_ESR_ENL14_POS                                          RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_ESR_ENL14_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENL15 (RW) */
#define RBA_REG_MSC_ESR_ENL15_POS                                          RBA_REG_MSC_UL(15)
#define RBA_REG_MSC_ESR_ENL15_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH0 (RW) */
#define RBA_REG_MSC_ESR_ENH0_POS                                           RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_ESR_ENH0_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH1 (RW) */
#define RBA_REG_MSC_ESR_ENH1_POS                                           RBA_REG_MSC_UL(17)
#define RBA_REG_MSC_ESR_ENH1_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH2 (RW) */
#define RBA_REG_MSC_ESR_ENH2_POS                                           RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_ESR_ENH2_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH3 (RW) */
#define RBA_REG_MSC_ESR_ENH3_POS                                           RBA_REG_MSC_UL(19)
#define RBA_REG_MSC_ESR_ENH3_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH4 (RW) */
#define RBA_REG_MSC_ESR_ENH4_POS                                           RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_ESR_ENH4_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH5 (RW) */
#define RBA_REG_MSC_ESR_ENH5_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC_ESR_ENH5_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH6 (RW) */
#define RBA_REG_MSC_ESR_ENH6_POS                                           RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_ESR_ENH6_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH7 (RW) */
#define RBA_REG_MSC_ESR_ENH7_POS                                           RBA_REG_MSC_UL(23)
#define RBA_REG_MSC_ESR_ENH7_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH8 (RW) */
#define RBA_REG_MSC_ESR_ENH8_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_ESR_ENH8_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH9 (RW) */
#define RBA_REG_MSC_ESR_ENH9_POS                                           RBA_REG_MSC_UL(25)
#define RBA_REG_MSC_ESR_ENH9_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH10 (RW) */
#define RBA_REG_MSC_ESR_ENH10_POS                                          RBA_REG_MSC_UL(26)
#define RBA_REG_MSC_ESR_ENH10_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH11 (RW) */
#define RBA_REG_MSC_ESR_ENH11_POS                                          RBA_REG_MSC_UL(27)
#define RBA_REG_MSC_ESR_ENH11_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH12 (RW) */
#define RBA_REG_MSC_ESR_ENH12_POS                                          RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_ESR_ENH12_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH13 (RW) */
#define RBA_REG_MSC_ESR_ENH13_POS                                          RBA_REG_MSC_UL(29)
#define RBA_REG_MSC_ESR_ENH13_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH14 (RW) */
#define RBA_REG_MSC_ESR_ENH14_POS                                          RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_ESR_ENH14_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESR_ENH15 (RW) */
#define RBA_REG_MSC_ESR_ENH15_POS                                          RBA_REG_MSC_UL(31)
#define RBA_REG_MSC_ESR_ENH15_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_UDx_DATA (RH) */
#define RBA_REG_MSC_UDx_DATA_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_UDx_DATA_LEN                                           RBA_REG_MSC_UL(8)

/* RBA_REG_MSC_UDx_V (RH) */
#define RBA_REG_MSC_UDx_V_POS                                              RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_UDx_V_LEN                                              RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_UDx_P (RH) */
#define RBA_REG_MSC_UDx_P_POS                                              RBA_REG_MSC_UL(17)
#define RBA_REG_MSC_UDx_P_LEN                                              RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_UDx_C (W) */
#define RBA_REG_MSC_UDx_C_POS                                              RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_UDx_C_LEN                                              RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_UDx_LABF (RH) */
#define RBA_REG_MSC_UDx_LABF_POS                                           RBA_REG_MSC_UL(19)
#define RBA_REG_MSC_UDx_LABF_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_UDx_IPF (RH) */
#define RBA_REG_MSC_UDx_IPF_POS                                            RBA_REG_MSC_UL(21)
#define RBA_REG_MSC_UDx_IPF_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_UDx_PERR (RH) */
#define RBA_REG_MSC_UDx_PERR_POS                                           RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_UDx_PERR_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ICR_EDIP (RW) */
#define RBA_REG_MSC_ICR_EDIP_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ICR_EDIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ICR_EDIE (RW) */
#define RBA_REG_MSC_ICR_EDIE_POS                                           RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_ICR_EDIE_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ICR_ECIP (RW) */
#define RBA_REG_MSC_ICR_ECIP_POS                                           RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_ICR_ECIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ICR_ECIE (RW) */
#define RBA_REG_MSC_ICR_ECIE_POS                                           RBA_REG_MSC_UL(7)
#define RBA_REG_MSC_ICR_ECIE_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ICR_TFIP (RW) */
#define RBA_REG_MSC_ICR_TFIP_POS                                           RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_ICR_TFIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ICR_TFIE (RW) */
#define RBA_REG_MSC_ICR_TFIE_POS                                           RBA_REG_MSC_UL(11)
#define RBA_REG_MSC_ICR_TFIE_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ICR_RDIP (RW) */
#define RBA_REG_MSC_ICR_RDIP_POS                                           RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_ICR_RDIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ICR_RDIE (RW) */
#define RBA_REG_MSC_ICR_RDIE_POS                                           RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_ICR_RDIE_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ISR_DEDI (RH) */
#define RBA_REG_MSC_ISR_DEDI_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ISR_DEDI_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISR_DECI (RH) */
#define RBA_REG_MSC_ISR_DECI_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_ISR_DECI_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISR_DTFI (RH) */
#define RBA_REG_MSC_ISR_DTFI_POS                                           RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_ISR_DTFI_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISR_URDI (RH) */
#define RBA_REG_MSC_ISR_URDI_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_ISR_URDI_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CDEDI (W) */
#define RBA_REG_MSC_ISC_CDEDI_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ISC_CDEDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CDECI (W) */
#define RBA_REG_MSC_ISC_CDECI_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_ISC_CDECI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CDTFI (W) */
#define RBA_REG_MSC_ISC_CDTFI_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_ISC_CDTFI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CURDI (W) */
#define RBA_REG_MSC_ISC_CURDI_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_ISC_CURDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CDP (W) */
#define RBA_REG_MSC_ISC_CDP_POS                                            RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_ISC_CDP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CCP (W) */
#define RBA_REG_MSC_ISC_CCP_POS                                            RBA_REG_MSC_UL(5)
#define RBA_REG_MSC_ISC_CCP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_CDDIS (W) */
#define RBA_REG_MSC_ISC_CDDIS_POS                                          RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_ISC_CDDIS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SDEDI (W) */
#define RBA_REG_MSC_ISC_SDEDI_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_ISC_SDEDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SDECI (W) */
#define RBA_REG_MSC_ISC_SDECI_POS                                          RBA_REG_MSC_UL(17)
#define RBA_REG_MSC_ISC_SDECI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SDTFI (W) */
#define RBA_REG_MSC_ISC_SDTFI_POS                                          RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_ISC_SDTFI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SURDI (W) */
#define RBA_REG_MSC_ISC_SURDI_POS                                          RBA_REG_MSC_UL(19)
#define RBA_REG_MSC_ISC_SURDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SDP (W) */
#define RBA_REG_MSC_ISC_SDP_POS                                            RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_ISC_SDP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SCP (W) */
#define RBA_REG_MSC_ISC_SCP_POS                                            RBA_REG_MSC_UL(21)
#define RBA_REG_MSC_ISC_SCP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ISC_SDDIS (W) */
#define RBA_REG_MSC_ISC_SDDIS_POS                                          RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_ISC_SDDIS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCR_CLP (RW) */
#define RBA_REG_MSC_OCR_CLP_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_OCR_CLP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCR_SLP (RW) */
#define RBA_REG_MSC_OCR_SLP_POS                                            RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_OCR_SLP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCR_CSLP (RW) */
#define RBA_REG_MSC_OCR_CSLP_POS                                           RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_OCR_CSLP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCR_ILP (RW) */
#define RBA_REG_MSC_OCR_ILP_POS                                            RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_OCR_ILP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCR_CLKCTRL (RW) */
#define RBA_REG_MSC_OCR_CLKCTRL_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_OCR_CLKCTRL_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCR_CSL (RW) */
#define RBA_REG_MSC_OCR_CSL_POS                                            RBA_REG_MSC_UL(9)
#define RBA_REG_MSC_OCR_CSL_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_OCR_CSH (RW) */
#define RBA_REG_MSC_OCR_CSH_POS                                            RBA_REG_MSC_UL(11)
#define RBA_REG_MSC_OCR_CSH_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_OCR_CSC (RW) */
#define RBA_REG_MSC_OCR_CSC_POS                                            RBA_REG_MSC_UL(13)
#define RBA_REG_MSC_OCR_CSC_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_OCR_SDISEL (RW) */
#define RBA_REG_MSC_OCR_SDISEL_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_OCR_SDISEL_LEN                                         RBA_REG_MSC_UL(3)

/* RBA_REG_MSC_DSCE_NDBHE (RW) */
#define RBA_REG_MSC_DSCE_NDBHE_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DSCE_NDBHE_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSCE_NDBLE (RW) */
#define RBA_REG_MSC_DSCE_NDBLE_POS                                         RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_DSCE_NDBLE_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSCE_EXEN (RW) */
#define RBA_REG_MSC_DSCE_EXEN_POS                                          RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_DSCE_EXEN_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSCE_CCF (RH) */
#define RBA_REG_MSC_DSCE_CCF_POS                                           RBA_REG_MSC_UL(15)
#define RBA_REG_MSC_DSCE_CCF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSCE_INJENP0 (RW) */
#define RBA_REG_MSC_DSCE_INJENP0_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DSCE_INJENP0_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSCE_INJPOSP0 (RW) */
#define RBA_REG_MSC_DSCE_INJPOSP0_POS                                      RBA_REG_MSC_UL(17)
#define RBA_REG_MSC_DSCE_INJPOSP0_LEN                                      RBA_REG_MSC_UL(6)

/* RBA_REG_MSC_DSCE_INJENP1 (RW) */
#define RBA_REG_MSC_DSCE_INJENP1_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_DSCE_INJENP1_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DSCE_INJPOSP1 (RW) */
#define RBA_REG_MSC_DSCE_INJPOSP1_POS                                      RBA_REG_MSC_UL(25)
#define RBA_REG_MSC_DSCE_INJPOSP1_LEN                                      RBA_REG_MSC_UL(6)

/* RBA_REG_MSC_DSCE_CDCM (RW) */
#define RBA_REG_MSC_DSCE_CDCM_POS                                          RBA_REG_MSC_UL(31)
#define RBA_REG_MSC_DSCE_CDCM_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USCE_USTOPRE (RW) */
#define RBA_REG_MSC_USCE_USTOPRE_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_USCE_USTOPRE_LEN                                       RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_USCE_USTOVAL (RW) */
#define RBA_REG_MSC_USCE_USTOVAL_POS                                       RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_USCE_USTOVAL_LEN                                       RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_USCE_USTOEN (RW) */
#define RBA_REG_MSC_USCE_USTOEN_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_USCE_USTOEN_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USCE_USTF (RH) */
#define RBA_REG_MSC_USCE_USTF_POS                                          RBA_REG_MSC_UL(9)
#define RBA_REG_MSC_USCE_USTF_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USCE_USTC (W) */
#define RBA_REG_MSC_USCE_USTC_POS                                          RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_USCE_USTC_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USCE_USTS (W) */
#define RBA_REG_MSC_USCE_USTS_POS                                          RBA_REG_MSC_UL(11)
#define RBA_REG_MSC_USCE_USTS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USCE_UTASR (RW) */
#define RBA_REG_MSC_USCE_UTASR_POS                                         RBA_REG_MSC_UL(13)
#define RBA_REG_MSC_USCE_UTASR_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_USCE_USTOIP (RW) */
#define RBA_REG_MSC_USCE_USTOIP_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_USCE_USTOIP_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL16 (RW) */
#define RBA_REG_MSC_DSDSLE_SL16_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DSDSLE_SL16_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL17 (RW) */
#define RBA_REG_MSC_DSDSLE_SL17_POS                                        RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_DSDSLE_SL17_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL18 (RW) */
#define RBA_REG_MSC_DSDSLE_SL18_POS                                        RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_DSDSLE_SL18_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL19 (RW) */
#define RBA_REG_MSC_DSDSLE_SL19_POS                                        RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_DSDSLE_SL19_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL20 (RW) */
#define RBA_REG_MSC_DSDSLE_SL20_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_DSDSLE_SL20_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL21 (RW) */
#define RBA_REG_MSC_DSDSLE_SL21_POS                                        RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_DSDSLE_SL21_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL22 (RW) */
#define RBA_REG_MSC_DSDSLE_SL22_POS                                        RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_DSDSLE_SL22_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL23 (RW) */
#define RBA_REG_MSC_DSDSLE_SL23_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_DSDSLE_SL23_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL24 (RW) */
#define RBA_REG_MSC_DSDSLE_SL24_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DSDSLE_SL24_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL25 (RW) */
#define RBA_REG_MSC_DSDSLE_SL25_POS                                        RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_DSDSLE_SL25_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL26 (RW) */
#define RBA_REG_MSC_DSDSLE_SL26_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_DSDSLE_SL26_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL27 (RW) */
#define RBA_REG_MSC_DSDSLE_SL27_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_DSDSLE_SL27_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL28 (RW) */
#define RBA_REG_MSC_DSDSLE_SL28_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_DSDSLE_SL28_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL29 (RW) */
#define RBA_REG_MSC_DSDSLE_SL29_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC_DSDSLE_SL29_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL30 (RW) */
#define RBA_REG_MSC_DSDSLE_SL30_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_DSDSLE_SL30_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSLE_SL31 (RW) */
#define RBA_REG_MSC_DSDSLE_SL31_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_DSDSLE_SL31_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH16 (RW) */
#define RBA_REG_MSC_DSDSHE_SH16_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DSDSHE_SH16_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH17 (RW) */
#define RBA_REG_MSC_DSDSHE_SH17_POS                                        RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_DSDSHE_SH17_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH18 (RW) */
#define RBA_REG_MSC_DSDSHE_SH18_POS                                        RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_DSDSHE_SH18_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH19 (RW) */
#define RBA_REG_MSC_DSDSHE_SH19_POS                                        RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_DSDSHE_SH19_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH20 (RW) */
#define RBA_REG_MSC_DSDSHE_SH20_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_DSDSHE_SH20_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH21 (RW) */
#define RBA_REG_MSC_DSDSHE_SH21_POS                                        RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_DSDSHE_SH21_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH22 (RW) */
#define RBA_REG_MSC_DSDSHE_SH22_POS                                        RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_DSDSHE_SH22_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH23 (RW) */
#define RBA_REG_MSC_DSDSHE_SH23_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_DSDSHE_SH23_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH24 (RW) */
#define RBA_REG_MSC_DSDSHE_SH24_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DSDSHE_SH24_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH25 (RW) */
#define RBA_REG_MSC_DSDSHE_SH25_POS                                        RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_DSDSHE_SH25_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH26 (RW) */
#define RBA_REG_MSC_DSDSHE_SH26_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_DSDSHE_SH26_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH27 (RW) */
#define RBA_REG_MSC_DSDSHE_SH27_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_DSDSHE_SH27_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH28 (RW) */
#define RBA_REG_MSC_DSDSHE_SH28_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_DSDSHE_SH28_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH29 (RW) */
#define RBA_REG_MSC_DSDSHE_SH29_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC_DSDSHE_SH29_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH30 (RW) */
#define RBA_REG_MSC_DSDSHE_SH30_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_DSDSHE_SH30_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSDSHE_SH31 (RW) */
#define RBA_REG_MSC_DSDSHE_SH31_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_DSDSHE_SH31_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ESRE_ENL16 (RW) */
#define RBA_REG_MSC_ESRE_ENL16_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ESRE_ENL16_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL17 (RW) */
#define RBA_REG_MSC_ESRE_ENL17_POS                                         RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_ESRE_ENL17_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL18 (RW) */
#define RBA_REG_MSC_ESRE_ENL18_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_ESRE_ENL18_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL19 (RW) */
#define RBA_REG_MSC_ESRE_ENL19_POS                                         RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_ESRE_ENL19_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL20 (RW) */
#define RBA_REG_MSC_ESRE_ENL20_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_ESRE_ENL20_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL21 (RW) */
#define RBA_REG_MSC_ESRE_ENL21_POS                                         RBA_REG_MSC_UL(5)
#define RBA_REG_MSC_ESRE_ENL21_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL22 (RW) */
#define RBA_REG_MSC_ESRE_ENL22_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_ESRE_ENL22_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL23 (RW) */
#define RBA_REG_MSC_ESRE_ENL23_POS                                         RBA_REG_MSC_UL(7)
#define RBA_REG_MSC_ESRE_ENL23_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL24 (RW) */
#define RBA_REG_MSC_ESRE_ENL24_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_ESRE_ENL24_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL25 (RW) */
#define RBA_REG_MSC_ESRE_ENL25_POS                                         RBA_REG_MSC_UL(9)
#define RBA_REG_MSC_ESRE_ENL25_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL26 (RW) */
#define RBA_REG_MSC_ESRE_ENL26_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_ESRE_ENL26_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL27 (RW) */
#define RBA_REG_MSC_ESRE_ENL27_POS                                         RBA_REG_MSC_UL(11)
#define RBA_REG_MSC_ESRE_ENL27_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL28 (RW) */
#define RBA_REG_MSC_ESRE_ENL28_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_ESRE_ENL28_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL29 (RW) */
#define RBA_REG_MSC_ESRE_ENL29_POS                                         RBA_REG_MSC_UL(13)
#define RBA_REG_MSC_ESRE_ENL29_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL30 (RW) */
#define RBA_REG_MSC_ESRE_ENL30_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_ESRE_ENL30_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENL31 (RW) */
#define RBA_REG_MSC_ESRE_ENL31_POS                                         RBA_REG_MSC_UL(15)
#define RBA_REG_MSC_ESRE_ENL31_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH16 (RW) */
#define RBA_REG_MSC_ESRE_ENH16_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_ESRE_ENH16_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH17 (RW) */
#define RBA_REG_MSC_ESRE_ENH17_POS                                         RBA_REG_MSC_UL(17)
#define RBA_REG_MSC_ESRE_ENH17_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH18 (RW) */
#define RBA_REG_MSC_ESRE_ENH18_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_ESRE_ENH18_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH19 (RW) */
#define RBA_REG_MSC_ESRE_ENH19_POS                                         RBA_REG_MSC_UL(19)
#define RBA_REG_MSC_ESRE_ENH19_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH20 (RW) */
#define RBA_REG_MSC_ESRE_ENH20_POS                                         RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_ESRE_ENH20_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH21 (RW) */
#define RBA_REG_MSC_ESRE_ENH21_POS                                         RBA_REG_MSC_UL(21)
#define RBA_REG_MSC_ESRE_ENH21_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH22 (RW) */
#define RBA_REG_MSC_ESRE_ENH22_POS                                         RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_ESRE_ENH22_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH23 (RW) */
#define RBA_REG_MSC_ESRE_ENH23_POS                                         RBA_REG_MSC_UL(23)
#define RBA_REG_MSC_ESRE_ENH23_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH24 (RW) */
#define RBA_REG_MSC_ESRE_ENH24_POS                                         RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_ESRE_ENH24_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH25 (RW) */
#define RBA_REG_MSC_ESRE_ENH25_POS                                         RBA_REG_MSC_UL(25)
#define RBA_REG_MSC_ESRE_ENH25_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH26 (RW) */
#define RBA_REG_MSC_ESRE_ENH26_POS                                         RBA_REG_MSC_UL(26)
#define RBA_REG_MSC_ESRE_ENH26_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH27 (RW) */
#define RBA_REG_MSC_ESRE_ENH27_POS                                         RBA_REG_MSC_UL(27)
#define RBA_REG_MSC_ESRE_ENH27_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH28 (RW) */
#define RBA_REG_MSC_ESRE_ENH28_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_ESRE_ENH28_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH29 (RW) */
#define RBA_REG_MSC_ESRE_ENH29_POS                                         RBA_REG_MSC_UL(29)
#define RBA_REG_MSC_ESRE_ENH29_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH30 (RW) */
#define RBA_REG_MSC_ESRE_ENH30_POS                                         RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_ESRE_ENH30_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ESRE_ENH31 (RW) */
#define RBA_REG_MSC_ESRE_ENH31_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC_ESRE_ENH31_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_DDE_DDLE (RW) */
#define RBA_REG_MSC_DDE_DDLE_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DDE_DDLE_LEN                                           RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_DDE_DDHE (RW) */
#define RBA_REG_MSC_DDE_DDHE_POS                                           RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DDE_DDHE_LEN                                           RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_DDM_DDLM (W) */
#define RBA_REG_MSC_DDM_DDLM_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DDM_DDLM_LEN                                           RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_DDM_DDHM (W) */
#define RBA_REG_MSC_DDM_DDHM_POS                                           RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_DDM_DDHM_LEN                                           RBA_REG_MSC_UL(16)

/* RBA_REG_MSC_DSTE_PPDE (RW) */
#define RBA_REG_MSC_DSTE_PPDE_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_DSTE_PPDE_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_DSTE_PPCE (RW) */
#define RBA_REG_MSC_DSTE_PPCE_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_DSTE_PPCE_LEN                                          RBA_REG_MSC_UL(6)

/* RBA_REG_MSC_DSTE_NDD (RW) */
#define RBA_REG_MSC_DSTE_NDD_POS                                           RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_DSTE_NDD_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_ABC_LOW (RW) */
#define RBA_REG_MSC_ABC_LOW_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ABC_LOW_LEN                                            RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_ABC_HIGH (RW) */
#define RBA_REG_MSC_ABC_HIGH_POS                                           RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_ABC_HIGH_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_ABC_OIP (RW) */
#define RBA_REG_MSC_ABC_OIP_POS                                            RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_ABC_OIP_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ABC_OASR (RW) */
#define RBA_REG_MSC_ABC_OASR_POS                                           RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_ABC_OASR_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ABC_OVF (R) */
#define RBA_REG_MSC_ABC_OVF_POS                                            RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_ABC_OVF_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ABC_OFM (W) */
#define RBA_REG_MSC_ABC_OFM_POS                                            RBA_REG_MSC_UL(13)
#define RBA_REG_MSC_ABC_OFM_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ABC_OIE (RW) */
#define RBA_REG_MSC_ABC_OIE_POS                                            RBA_REG_MSC_UL(15)
#define RBA_REG_MSC_ABC_OIE_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ABC_NDA (RW) */
#define RBA_REG_MSC_ABC_NDA_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_ABC_NDA_LEN                                            RBA_REG_MSC_UL(3)

/* RBA_REG_MSC_ABC_UIP (RW) */
#define RBA_REG_MSC_ABC_UIP_POS                                            RBA_REG_MSC_UL(19)
#define RBA_REG_MSC_ABC_UIP_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ABC_UASR (RW) */
#define RBA_REG_MSC_ABC_UASR_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC_ABC_UASR_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ABC_UNF (R) */
#define RBA_REG_MSC_ABC_UNF_POS                                            RBA_REG_MSC_UL(23)
#define RBA_REG_MSC_ABC_UNF_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ABC_UFM (W) */
#define RBA_REG_MSC_ABC_UFM_POS                                            RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_ABC_UFM_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC_ABC_UIE (RW) */
#define RBA_REG_MSC_ABC_UIE_POS                                            RBA_REG_MSC_UL(26)
#define RBA_REG_MSC_ABC_UIE_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ABC_CLKSEL (RW) */
#define RBA_REG_MSC_ABC_CLKSEL_POS                                         RBA_REG_MSC_UL(27)
#define RBA_REG_MSC_ABC_CLKSEL_LEN                                         RBA_REG_MSC_UL(3)

/* RBA_REG_MSC_ABC_ABB (RW) */
#define RBA_REG_MSC_ABC_ABB_POS                                            RBA_REG_MSC_UL(31)
#define RBA_REG_MSC_ABC_ABB_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCS_SUS (RW) */
#define RBA_REG_MSC_OCS_SUS_POS                                            RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_OCS_SUS_LEN                                            RBA_REG_MSC_UL(4)

/* RBA_REG_MSC_OCS_SUS_P (W) */
#define RBA_REG_MSC_OCS_SUS_P_POS                                          RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_OCS_SUS_P_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_OCS_SUSSTA (RH) */
#define RBA_REG_MSC_OCS_SUSSTA_POS                                         RBA_REG_MSC_UL(29)
#define RBA_REG_MSC_OCS_SUSSTA_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_KRSTCLR_CLR (W) */
#define RBA_REG_MSC_KRSTCLR_CLR_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_KRSTCLR_CLR_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_KRST1_RST (RWH) */
#define RBA_REG_MSC_KRST1_RST_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_KRST1_RST_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_KRST0_RST (RWH) */
#define RBA_REG_MSC_KRST0_RST_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_KRST0_RST_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_KRST0_RSTSTAT (RH) */
#define RBA_REG_MSC_KRST0_RSTSTAT_POS                                      RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_KRST0_RSTSTAT_LEN                                      RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN0 (RW) */
#define RBA_REG_MSC_ACCEN0_EN0_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC_ACCEN0_EN0_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN1 (RW) */
#define RBA_REG_MSC_ACCEN0_EN1_POS                                         RBA_REG_MSC_UL(1)
#define RBA_REG_MSC_ACCEN0_EN1_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN2 (RW) */
#define RBA_REG_MSC_ACCEN0_EN2_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC_ACCEN0_EN2_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN3 (RW) */
#define RBA_REG_MSC_ACCEN0_EN3_POS                                         RBA_REG_MSC_UL(3)
#define RBA_REG_MSC_ACCEN0_EN3_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN4 (RW) */
#define RBA_REG_MSC_ACCEN0_EN4_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC_ACCEN0_EN4_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN5 (RW) */
#define RBA_REG_MSC_ACCEN0_EN5_POS                                         RBA_REG_MSC_UL(5)
#define RBA_REG_MSC_ACCEN0_EN5_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN6 (RW) */
#define RBA_REG_MSC_ACCEN0_EN6_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC_ACCEN0_EN6_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN7 (RW) */
#define RBA_REG_MSC_ACCEN0_EN7_POS                                         RBA_REG_MSC_UL(7)
#define RBA_REG_MSC_ACCEN0_EN7_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN8 (RW) */
#define RBA_REG_MSC_ACCEN0_EN8_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC_ACCEN0_EN8_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN9 (RW) */
#define RBA_REG_MSC_ACCEN0_EN9_POS                                         RBA_REG_MSC_UL(9)
#define RBA_REG_MSC_ACCEN0_EN9_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN10 (RW) */
#define RBA_REG_MSC_ACCEN0_EN10_POS                                        RBA_REG_MSC_UL(10)
#define RBA_REG_MSC_ACCEN0_EN10_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN11 (RW) */
#define RBA_REG_MSC_ACCEN0_EN11_POS                                        RBA_REG_MSC_UL(11)
#define RBA_REG_MSC_ACCEN0_EN11_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN12 (RW) */
#define RBA_REG_MSC_ACCEN0_EN12_POS                                        RBA_REG_MSC_UL(12)
#define RBA_REG_MSC_ACCEN0_EN12_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN13 (RW) */
#define RBA_REG_MSC_ACCEN0_EN13_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC_ACCEN0_EN13_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN14 (RW) */
#define RBA_REG_MSC_ACCEN0_EN14_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC_ACCEN0_EN14_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN15 (RW) */
#define RBA_REG_MSC_ACCEN0_EN15_POS                                        RBA_REG_MSC_UL(15)
#define RBA_REG_MSC_ACCEN0_EN15_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN16 (RW) */
#define RBA_REG_MSC_ACCEN0_EN16_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC_ACCEN0_EN16_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN17 (RW) */
#define RBA_REG_MSC_ACCEN0_EN17_POS                                        RBA_REG_MSC_UL(17)
#define RBA_REG_MSC_ACCEN0_EN17_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN18 (RW) */
#define RBA_REG_MSC_ACCEN0_EN18_POS                                        RBA_REG_MSC_UL(18)
#define RBA_REG_MSC_ACCEN0_EN18_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN19 (RW) */
#define RBA_REG_MSC_ACCEN0_EN19_POS                                        RBA_REG_MSC_UL(19)
#define RBA_REG_MSC_ACCEN0_EN19_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN20 (RW) */
#define RBA_REG_MSC_ACCEN0_EN20_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC_ACCEN0_EN20_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN21 (RW) */
#define RBA_REG_MSC_ACCEN0_EN21_POS                                        RBA_REG_MSC_UL(21)
#define RBA_REG_MSC_ACCEN0_EN21_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN22 (RW) */
#define RBA_REG_MSC_ACCEN0_EN22_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC_ACCEN0_EN22_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN23 (RW) */
#define RBA_REG_MSC_ACCEN0_EN23_POS                                        RBA_REG_MSC_UL(23)
#define RBA_REG_MSC_ACCEN0_EN23_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN24 (RW) */
#define RBA_REG_MSC_ACCEN0_EN24_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC_ACCEN0_EN24_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN25 (RW) */
#define RBA_REG_MSC_ACCEN0_EN25_POS                                        RBA_REG_MSC_UL(25)
#define RBA_REG_MSC_ACCEN0_EN25_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN26 (RW) */
#define RBA_REG_MSC_ACCEN0_EN26_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC_ACCEN0_EN26_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN27 (RW) */
#define RBA_REG_MSC_ACCEN0_EN27_POS                                        RBA_REG_MSC_UL(27)
#define RBA_REG_MSC_ACCEN0_EN27_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN28 (RW) */
#define RBA_REG_MSC_ACCEN0_EN28_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC_ACCEN0_EN28_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN29 (RW) */
#define RBA_REG_MSC_ACCEN0_EN29_POS                                        RBA_REG_MSC_UL(29)
#define RBA_REG_MSC_ACCEN0_EN29_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN30 (RW) */
#define RBA_REG_MSC_ACCEN0_EN30_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC_ACCEN0_EN30_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC_ACCEN0_EN31 (RW) */
#define RBA_REG_MSC_ACCEN0_EN31_POS                                        RBA_REG_MSC_UL(31)
#define RBA_REG_MSC_ACCEN0_EN31_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_CLC_DISR (RW) */
#define RBA_REG_MSC0_CLC_DISR_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_CLC_DISR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_CLC_DISS (RH) */
#define RBA_REG_MSC0_CLC_DISS_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_CLC_DISS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_CLC_EDIS (RW) */
#define RBA_REG_MSC0_CLC_EDIS_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_CLC_EDIS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ID_MODREV (R) */
#define RBA_REG_MSC0_ID_MODREV_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ID_MODREV_LEN                                         RBA_REG_MSC_UL(8)

/* RBA_REG_MSC0_ID_MODTYPE (R) */
#define RBA_REG_MSC0_ID_MODTYPE_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_ID_MODTYPE_LEN                                        RBA_REG_MSC_UL(8)

/* RBA_REG_MSC0_ID_MODNUM (R) */
#define RBA_REG_MSC0_ID_MODNUM_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_ID_MODNUM_LEN                                         RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_FDR_STEP (RW) */
#define RBA_REG_MSC0_FDR_STEP_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_FDR_STEP_LEN                                          RBA_REG_MSC_UL(10)

/* RBA_REG_MSC0_FDR_DM (RW) */
#define RBA_REG_MSC0_FDR_DM_POS                                            RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_FDR_DM_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_FDR_RESULT (RH) */
#define RBA_REG_MSC0_FDR_RESULT_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_FDR_RESULT_LEN                                        RBA_REG_MSC_UL(10)

/* RBA_REG_MSC0_FDR_ENHW (RW) */
#define RBA_REG_MSC0_FDR_ENHW_POS                                          RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_FDR_ENHW_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_FDR_DISCLK (RWH) */
#define RBA_REG_MSC0_FDR_DISCLK_POS                                        RBA_REG_MSC_UL(31)
#define RBA_REG_MSC0_FDR_DISCLK_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USR_UFT (RW) */
#define RBA_REG_MSC0_USR_UFT_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_USR_UFT_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USR_URR (RW) */
#define RBA_REG_MSC0_USR_URR_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_USR_URR_LEN                                           RBA_REG_MSC_UL(3)

/* RBA_REG_MSC0_USR_PCTR (RW) */
#define RBA_REG_MSC0_USR_PCTR_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_USR_PCTR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USR_SRDC (RW) */
#define RBA_REG_MSC0_USR_SRDC_POS                                          RBA_REG_MSC_UL(5)
#define RBA_REG_MSC0_USR_SRDC_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USR_UC (RH) */
#define RBA_REG_MSC0_USR_UC_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_USR_UC_LEN                                            RBA_REG_MSC_UL(5)

/* RBA_REG_MSC0_DSC_TM (RW) */
#define RBA_REG_MSC0_DSC_TM_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DSC_TM_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSC_CP (RH) */
#define RBA_REG_MSC0_DSC_CP_POS                                            RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_DSC_CP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSC_DP (RH) */
#define RBA_REG_MSC0_DSC_DP_POS                                            RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_DSC_DP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSC_NDBL (RW) */
#define RBA_REG_MSC0_DSC_NDBL_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_DSC_NDBL_LEN                                          RBA_REG_MSC_UL(5)

/* RBA_REG_MSC0_DSC_NDBH (RW) */
#define RBA_REG_MSC0_DSC_NDBH_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_DSC_NDBH_LEN                                          RBA_REG_MSC_UL(5)

/* RBA_REG_MSC0_DSC_ENSELL (RW) */
#define RBA_REG_MSC0_DSC_ENSELL_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC0_DSC_ENSELL_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSC_ENSELH (RW) */
#define RBA_REG_MSC0_DSC_ENSELH_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_DSC_ENSELH_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSC_DSDIS (RH) */
#define RBA_REG_MSC0_DSC_DSDIS_POS                                         RBA_REG_MSC_UL(15)
#define RBA_REG_MSC0_DSC_DSDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSC_NBC (RW) */
#define RBA_REG_MSC0_DSC_NBC_POS                                           RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DSC_NBC_LEN                                           RBA_REG_MSC_UL(6)

/* RBA_REG_MSC0_DSC_PPD (RW) */
#define RBA_REG_MSC0_DSC_PPD_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_DSC_PPD_LEN                                           RBA_REG_MSC_UL(5)

/* RBA_REG_MSC0_DSS_PFC (RH) */
#define RBA_REG_MSC0_DSS_PFC_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DSS_PFC_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_DSS_NPTF (RW) */
#define RBA_REG_MSC0_DSS_NPTF_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_DSS_NPTF_LEN                                          RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_DSS_DC (RH) */
#define RBA_REG_MSC0_DSS_DC_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DSS_DC_LEN                                            RBA_REG_MSC_UL(8)

/* RBA_REG_MSC0_DSS_DFA (RH) */
#define RBA_REG_MSC0_DSS_DFA_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_DSS_DFA_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSS_CFA (RH) */
#define RBA_REG_MSC0_DSS_CFA_POS                                           RBA_REG_MSC_UL(25)
#define RBA_REG_MSC0_DSS_CFA_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DD_DDL (RW) */
#define RBA_REG_MSC0_DD_DDL_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DD_DDL_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_DD_DDH (RW) */
#define RBA_REG_MSC0_DD_DDH_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DD_DDH_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_DC_DCL (RW) */
#define RBA_REG_MSC0_DC_DCL_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DC_DCL_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_DC_DCH (RW) */
#define RBA_REG_MSC0_DC_DCH_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DC_DCH_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_DSDSL_SL0 (RW) */
#define RBA_REG_MSC0_DSDSL_SL0_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DSDSL_SL0_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL1 (RW) */
#define RBA_REG_MSC0_DSDSL_SL1_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_DSDSL_SL1_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL2 (RW) */
#define RBA_REG_MSC0_DSDSL_SL2_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_DSDSL_SL2_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL3 (RW) */
#define RBA_REG_MSC0_DSDSL_SL3_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_DSDSL_SL3_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL4 (RW) */
#define RBA_REG_MSC0_DSDSL_SL4_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_DSDSL_SL4_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL5 (RW) */
#define RBA_REG_MSC0_DSDSL_SL5_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_DSDSL_SL5_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL6 (RW) */
#define RBA_REG_MSC0_DSDSL_SL6_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_DSDSL_SL6_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL7 (RW) */
#define RBA_REG_MSC0_DSDSL_SL7_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_DSDSL_SL7_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL8 (RW) */
#define RBA_REG_MSC0_DSDSL_SL8_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DSDSL_SL8_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL9 (RW) */
#define RBA_REG_MSC0_DSDSL_SL9_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_DSDSL_SL9_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL10 (RW) */
#define RBA_REG_MSC0_DSDSL_SL10_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_DSDSL_SL10_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL11 (RW) */
#define RBA_REG_MSC0_DSDSL_SL11_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_DSDSL_SL11_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL12 (RW) */
#define RBA_REG_MSC0_DSDSL_SL12_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_DSDSL_SL12_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL13 (RW) */
#define RBA_REG_MSC0_DSDSL_SL13_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC0_DSDSL_SL13_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL14 (RW) */
#define RBA_REG_MSC0_DSDSL_SL14_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_DSDSL_SL14_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSL_SL15 (RW) */
#define RBA_REG_MSC0_DSDSL_SL15_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_DSDSL_SL15_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH0 (RW) */
#define RBA_REG_MSC0_DSDSH_SH0_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DSDSH_SH0_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH1 (RW) */
#define RBA_REG_MSC0_DSDSH_SH1_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_DSDSH_SH1_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH2 (RW) */
#define RBA_REG_MSC0_DSDSH_SH2_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_DSDSH_SH2_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH3 (RW) */
#define RBA_REG_MSC0_DSDSH_SH3_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_DSDSH_SH3_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH4 (RW) */
#define RBA_REG_MSC0_DSDSH_SH4_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_DSDSH_SH4_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH5 (RW) */
#define RBA_REG_MSC0_DSDSH_SH5_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_DSDSH_SH5_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH6 (RW) */
#define RBA_REG_MSC0_DSDSH_SH6_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_DSDSH_SH6_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH7 (RW) */
#define RBA_REG_MSC0_DSDSH_SH7_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_DSDSH_SH7_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH8 (RW) */
#define RBA_REG_MSC0_DSDSH_SH8_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DSDSH_SH8_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH9 (RW) */
#define RBA_REG_MSC0_DSDSH_SH9_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_DSDSH_SH9_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH10 (RW) */
#define RBA_REG_MSC0_DSDSH_SH10_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_DSDSH_SH10_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH11 (RW) */
#define RBA_REG_MSC0_DSDSH_SH11_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_DSDSH_SH11_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH12 (RW) */
#define RBA_REG_MSC0_DSDSH_SH12_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_DSDSH_SH12_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH13 (RW) */
#define RBA_REG_MSC0_DSDSH_SH13_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC0_DSDSH_SH13_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH14 (RW) */
#define RBA_REG_MSC0_DSDSH_SH14_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_DSDSH_SH14_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSH_SH15 (RW) */
#define RBA_REG_MSC0_DSDSH_SH15_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_DSDSH_SH15_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ESR_ENL0 (RW) */
#define RBA_REG_MSC0_ESR_ENL0_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ESR_ENL0_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL1 (RW) */
#define RBA_REG_MSC0_ESR_ENL1_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_ESR_ENL1_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL2 (RW) */
#define RBA_REG_MSC0_ESR_ENL2_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_ESR_ENL2_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL3 (RW) */
#define RBA_REG_MSC0_ESR_ENL3_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_ESR_ENL3_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL4 (RW) */
#define RBA_REG_MSC0_ESR_ENL4_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_ESR_ENL4_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL5 (RW) */
#define RBA_REG_MSC0_ESR_ENL5_POS                                          RBA_REG_MSC_UL(5)
#define RBA_REG_MSC0_ESR_ENL5_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL6 (RW) */
#define RBA_REG_MSC0_ESR_ENL6_POS                                          RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_ESR_ENL6_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL7 (RW) */
#define RBA_REG_MSC0_ESR_ENL7_POS                                          RBA_REG_MSC_UL(7)
#define RBA_REG_MSC0_ESR_ENL7_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL8 (RW) */
#define RBA_REG_MSC0_ESR_ENL8_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_ESR_ENL8_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL9 (RW) */
#define RBA_REG_MSC0_ESR_ENL9_POS                                          RBA_REG_MSC_UL(9)
#define RBA_REG_MSC0_ESR_ENL9_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL10 (RW) */
#define RBA_REG_MSC0_ESR_ENL10_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_ESR_ENL10_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL11 (RW) */
#define RBA_REG_MSC0_ESR_ENL11_POS                                         RBA_REG_MSC_UL(11)
#define RBA_REG_MSC0_ESR_ENL11_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL12 (RW) */
#define RBA_REG_MSC0_ESR_ENL12_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_ESR_ENL12_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL13 (RW) */
#define RBA_REG_MSC0_ESR_ENL13_POS                                         RBA_REG_MSC_UL(13)
#define RBA_REG_MSC0_ESR_ENL13_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL14 (RW) */
#define RBA_REG_MSC0_ESR_ENL14_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_ESR_ENL14_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENL15 (RW) */
#define RBA_REG_MSC0_ESR_ENL15_POS                                         RBA_REG_MSC_UL(15)
#define RBA_REG_MSC0_ESR_ENL15_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH0 (RW) */
#define RBA_REG_MSC0_ESR_ENH0_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_ESR_ENH0_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH1 (RW) */
#define RBA_REG_MSC0_ESR_ENH1_POS                                          RBA_REG_MSC_UL(17)
#define RBA_REG_MSC0_ESR_ENH1_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH2 (RW) */
#define RBA_REG_MSC0_ESR_ENH2_POS                                          RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_ESR_ENH2_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH3 (RW) */
#define RBA_REG_MSC0_ESR_ENH3_POS                                          RBA_REG_MSC_UL(19)
#define RBA_REG_MSC0_ESR_ENH3_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH4 (RW) */
#define RBA_REG_MSC0_ESR_ENH4_POS                                          RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_ESR_ENH4_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH5 (RW) */
#define RBA_REG_MSC0_ESR_ENH5_POS                                          RBA_REG_MSC_UL(21)
#define RBA_REG_MSC0_ESR_ENH5_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH6 (RW) */
#define RBA_REG_MSC0_ESR_ENH6_POS                                          RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_ESR_ENH6_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH7 (RW) */
#define RBA_REG_MSC0_ESR_ENH7_POS                                          RBA_REG_MSC_UL(23)
#define RBA_REG_MSC0_ESR_ENH7_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH8 (RW) */
#define RBA_REG_MSC0_ESR_ENH8_POS                                          RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_ESR_ENH8_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH9 (RW) */
#define RBA_REG_MSC0_ESR_ENH9_POS                                          RBA_REG_MSC_UL(25)
#define RBA_REG_MSC0_ESR_ENH9_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH10 (RW) */
#define RBA_REG_MSC0_ESR_ENH10_POS                                         RBA_REG_MSC_UL(26)
#define RBA_REG_MSC0_ESR_ENH10_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH11 (RW) */
#define RBA_REG_MSC0_ESR_ENH11_POS                                         RBA_REG_MSC_UL(27)
#define RBA_REG_MSC0_ESR_ENH11_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH12 (RW) */
#define RBA_REG_MSC0_ESR_ENH12_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_ESR_ENH12_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH13 (RW) */
#define RBA_REG_MSC0_ESR_ENH13_POS                                         RBA_REG_MSC_UL(29)
#define RBA_REG_MSC0_ESR_ENH13_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH14 (RW) */
#define RBA_REG_MSC0_ESR_ENH14_POS                                         RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_ESR_ENH14_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESR_ENH15 (RW) */
#define RBA_REG_MSC0_ESR_ENH15_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC0_ESR_ENH15_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_UDx_DATA (RH) */
#define RBA_REG_MSC0_UDx_DATA_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_UDx_DATA_LEN                                          RBA_REG_MSC_UL(8)

/* RBA_REG_MSC0_UDx_V (RH) */
#define RBA_REG_MSC0_UDx_V_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_UDx_V_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_UDx_P (RH) */
#define RBA_REG_MSC0_UDx_P_POS                                             RBA_REG_MSC_UL(17)
#define RBA_REG_MSC0_UDx_P_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_UDx_C (W) */
#define RBA_REG_MSC0_UDx_C_POS                                             RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_UDx_C_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_UDx_LABF (RH) */
#define RBA_REG_MSC0_UDx_LABF_POS                                          RBA_REG_MSC_UL(19)
#define RBA_REG_MSC0_UDx_LABF_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_UDx_IPF (RH) */
#define RBA_REG_MSC0_UDx_IPF_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC0_UDx_IPF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_UDx_PERR (RH) */
#define RBA_REG_MSC0_UDx_PERR_POS                                          RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_UDx_PERR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ICR_EDIP (RW) */
#define RBA_REG_MSC0_ICR_EDIP_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ICR_EDIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ICR_EDIE (RW) */
#define RBA_REG_MSC0_ICR_EDIE_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_ICR_EDIE_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ICR_ECIP (RW) */
#define RBA_REG_MSC0_ICR_ECIP_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_ICR_ECIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ICR_ECIE (RW) */
#define RBA_REG_MSC0_ICR_ECIE_POS                                          RBA_REG_MSC_UL(7)
#define RBA_REG_MSC0_ICR_ECIE_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ICR_TFIP (RW) */
#define RBA_REG_MSC0_ICR_TFIP_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_ICR_TFIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ICR_TFIE (RW) */
#define RBA_REG_MSC0_ICR_TFIE_POS                                          RBA_REG_MSC_UL(11)
#define RBA_REG_MSC0_ICR_TFIE_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ICR_RDIP (RW) */
#define RBA_REG_MSC0_ICR_RDIP_POS                                          RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_ICR_RDIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ICR_RDIE (RW) */
#define RBA_REG_MSC0_ICR_RDIE_POS                                          RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_ICR_RDIE_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ISR_DEDI (RH) */
#define RBA_REG_MSC0_ISR_DEDI_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ISR_DEDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISR_DECI (RH) */
#define RBA_REG_MSC0_ISR_DECI_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_ISR_DECI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISR_DTFI (RH) */
#define RBA_REG_MSC0_ISR_DTFI_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_ISR_DTFI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISR_URDI (RH) */
#define RBA_REG_MSC0_ISR_URDI_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_ISR_URDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CDEDI (W) */
#define RBA_REG_MSC0_ISC_CDEDI_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ISC_CDEDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CDECI (W) */
#define RBA_REG_MSC0_ISC_CDECI_POS                                         RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_ISC_CDECI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CDTFI (W) */
#define RBA_REG_MSC0_ISC_CDTFI_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_ISC_CDTFI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CURDI (W) */
#define RBA_REG_MSC0_ISC_CURDI_POS                                         RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_ISC_CURDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CDP (W) */
#define RBA_REG_MSC0_ISC_CDP_POS                                           RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_ISC_CDP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CCP (W) */
#define RBA_REG_MSC0_ISC_CCP_POS                                           RBA_REG_MSC_UL(5)
#define RBA_REG_MSC0_ISC_CCP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_CDDIS (W) */
#define RBA_REG_MSC0_ISC_CDDIS_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_ISC_CDDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SDEDI (W) */
#define RBA_REG_MSC0_ISC_SDEDI_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_ISC_SDEDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SDECI (W) */
#define RBA_REG_MSC0_ISC_SDECI_POS                                         RBA_REG_MSC_UL(17)
#define RBA_REG_MSC0_ISC_SDECI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SDTFI (W) */
#define RBA_REG_MSC0_ISC_SDTFI_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_ISC_SDTFI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SURDI (W) */
#define RBA_REG_MSC0_ISC_SURDI_POS                                         RBA_REG_MSC_UL(19)
#define RBA_REG_MSC0_ISC_SURDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SDP (W) */
#define RBA_REG_MSC0_ISC_SDP_POS                                           RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_ISC_SDP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SCP (W) */
#define RBA_REG_MSC0_ISC_SCP_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC0_ISC_SCP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ISC_SDDIS (W) */
#define RBA_REG_MSC0_ISC_SDDIS_POS                                         RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_ISC_SDDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCR_CLP (RW) */
#define RBA_REG_MSC0_OCR_CLP_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_OCR_CLP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCR_SLP (RW) */
#define RBA_REG_MSC0_OCR_SLP_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_OCR_SLP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCR_CSLP (RW) */
#define RBA_REG_MSC0_OCR_CSLP_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_OCR_CSLP_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCR_ILP (RW) */
#define RBA_REG_MSC0_OCR_ILP_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_OCR_ILP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCR_CLKCTRL (RW) */
#define RBA_REG_MSC0_OCR_CLKCTRL_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_OCR_CLKCTRL_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCR_CSL (RW) */
#define RBA_REG_MSC0_OCR_CSL_POS                                           RBA_REG_MSC_UL(9)
#define RBA_REG_MSC0_OCR_CSL_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_OCR_CSH (RW) */
#define RBA_REG_MSC0_OCR_CSH_POS                                           RBA_REG_MSC_UL(11)
#define RBA_REG_MSC0_OCR_CSH_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_OCR_CSC (RW) */
#define RBA_REG_MSC0_OCR_CSC_POS                                           RBA_REG_MSC_UL(13)
#define RBA_REG_MSC0_OCR_CSC_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_OCR_SDISEL (RW) */
#define RBA_REG_MSC0_OCR_SDISEL_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_OCR_SDISEL_LEN                                        RBA_REG_MSC_UL(3)

/* RBA_REG_MSC0_DSCE_NDBHE (RW) */
#define RBA_REG_MSC0_DSCE_NDBHE_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DSCE_NDBHE_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSCE_NDBLE (RW) */
#define RBA_REG_MSC0_DSCE_NDBLE_POS                                        RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_DSCE_NDBLE_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSCE_EXEN (RW) */
#define RBA_REG_MSC0_DSCE_EXEN_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_DSCE_EXEN_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSCE_CCF (RH) */
#define RBA_REG_MSC0_DSCE_CCF_POS                                          RBA_REG_MSC_UL(15)
#define RBA_REG_MSC0_DSCE_CCF_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSCE_INJENP0 (RW) */
#define RBA_REG_MSC0_DSCE_INJENP0_POS                                      RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DSCE_INJENP0_LEN                                      RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSCE_INJPOSP0 (RW) */
#define RBA_REG_MSC0_DSCE_INJPOSP0_POS                                     RBA_REG_MSC_UL(17)
#define RBA_REG_MSC0_DSCE_INJPOSP0_LEN                                     RBA_REG_MSC_UL(6)

/* RBA_REG_MSC0_DSCE_INJENP1 (RW) */
#define RBA_REG_MSC0_DSCE_INJENP1_POS                                      RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_DSCE_INJENP1_LEN                                      RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DSCE_INJPOSP1 (RW) */
#define RBA_REG_MSC0_DSCE_INJPOSP1_POS                                     RBA_REG_MSC_UL(25)
#define RBA_REG_MSC0_DSCE_INJPOSP1_LEN                                     RBA_REG_MSC_UL(6)

/* RBA_REG_MSC0_DSCE_CDCM (RW) */
#define RBA_REG_MSC0_DSCE_CDCM_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC0_DSCE_CDCM_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USCE_USTOPRE (RW) */
#define RBA_REG_MSC0_USCE_USTOPRE_POS                                      RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_USCE_USTOPRE_LEN                                      RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_USCE_USTOVAL (RW) */
#define RBA_REG_MSC0_USCE_USTOVAL_POS                                      RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_USCE_USTOVAL_LEN                                      RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_USCE_USTOEN (RW) */
#define RBA_REG_MSC0_USCE_USTOEN_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_USCE_USTOEN_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USCE_USTF (RH) */
#define RBA_REG_MSC0_USCE_USTF_POS                                         RBA_REG_MSC_UL(9)
#define RBA_REG_MSC0_USCE_USTF_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USCE_USTC (W) */
#define RBA_REG_MSC0_USCE_USTC_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_USCE_USTC_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USCE_USTS (W) */
#define RBA_REG_MSC0_USCE_USTS_POS                                         RBA_REG_MSC_UL(11)
#define RBA_REG_MSC0_USCE_USTS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USCE_UTASR (RW) */
#define RBA_REG_MSC0_USCE_UTASR_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC0_USCE_UTASR_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_USCE_USTOIP (RW) */
#define RBA_REG_MSC0_USCE_USTOIP_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_USCE_USTOIP_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL16 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL16_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DSDSLE_SL16_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL17 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL17_POS                                       RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_DSDSLE_SL17_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL18 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL18_POS                                       RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_DSDSLE_SL18_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL19 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL19_POS                                       RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_DSDSLE_SL19_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL20 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL20_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_DSDSLE_SL20_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL21 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL21_POS                                       RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_DSDSLE_SL21_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL22 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL22_POS                                       RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_DSDSLE_SL22_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL23 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL23_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_DSDSLE_SL23_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL24 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL24_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DSDSLE_SL24_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL25 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL25_POS                                       RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_DSDSLE_SL25_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL26 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL26_POS                                       RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_DSDSLE_SL26_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL27 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL27_POS                                       RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_DSDSLE_SL27_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL28 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL28_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_DSDSLE_SL28_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL29 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL29_POS                                       RBA_REG_MSC_UL(26)
#define RBA_REG_MSC0_DSDSLE_SL29_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL30 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL30_POS                                       RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_DSDSLE_SL30_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSLE_SL31 (RW) */
#define RBA_REG_MSC0_DSDSLE_SL31_POS                                       RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_DSDSLE_SL31_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH16 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH16_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DSDSHE_SH16_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH17 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH17_POS                                       RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_DSDSHE_SH17_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH18 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH18_POS                                       RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_DSDSHE_SH18_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH19 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH19_POS                                       RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_DSDSHE_SH19_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH20 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH20_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_DSDSHE_SH20_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH21 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH21_POS                                       RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_DSDSHE_SH21_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH22 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH22_POS                                       RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_DSDSHE_SH22_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH23 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH23_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_DSDSHE_SH23_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH24 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH24_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DSDSHE_SH24_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH25 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH25_POS                                       RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_DSDSHE_SH25_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH26 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH26_POS                                       RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_DSDSHE_SH26_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH27 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH27_POS                                       RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_DSDSHE_SH27_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH28 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH28_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_DSDSHE_SH28_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH29 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH29_POS                                       RBA_REG_MSC_UL(26)
#define RBA_REG_MSC0_DSDSHE_SH29_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH30 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH30_POS                                       RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_DSDSHE_SH30_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSDSHE_SH31 (RW) */
#define RBA_REG_MSC0_DSDSHE_SH31_POS                                       RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_DSDSHE_SH31_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ESRE_ENL16 (RW) */
#define RBA_REG_MSC0_ESRE_ENL16_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ESRE_ENL16_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL17 (RW) */
#define RBA_REG_MSC0_ESRE_ENL17_POS                                        RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_ESRE_ENL17_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL18 (RW) */
#define RBA_REG_MSC0_ESRE_ENL18_POS                                        RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_ESRE_ENL18_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL19 (RW) */
#define RBA_REG_MSC0_ESRE_ENL19_POS                                        RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_ESRE_ENL19_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL20 (RW) */
#define RBA_REG_MSC0_ESRE_ENL20_POS                                        RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_ESRE_ENL20_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL21 (RW) */
#define RBA_REG_MSC0_ESRE_ENL21_POS                                        RBA_REG_MSC_UL(5)
#define RBA_REG_MSC0_ESRE_ENL21_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL22 (RW) */
#define RBA_REG_MSC0_ESRE_ENL22_POS                                        RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_ESRE_ENL22_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL23 (RW) */
#define RBA_REG_MSC0_ESRE_ENL23_POS                                        RBA_REG_MSC_UL(7)
#define RBA_REG_MSC0_ESRE_ENL23_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL24 (RW) */
#define RBA_REG_MSC0_ESRE_ENL24_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_ESRE_ENL24_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL25 (RW) */
#define RBA_REG_MSC0_ESRE_ENL25_POS                                        RBA_REG_MSC_UL(9)
#define RBA_REG_MSC0_ESRE_ENL25_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL26 (RW) */
#define RBA_REG_MSC0_ESRE_ENL26_POS                                        RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_ESRE_ENL26_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL27 (RW) */
#define RBA_REG_MSC0_ESRE_ENL27_POS                                        RBA_REG_MSC_UL(11)
#define RBA_REG_MSC0_ESRE_ENL27_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL28 (RW) */
#define RBA_REG_MSC0_ESRE_ENL28_POS                                        RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_ESRE_ENL28_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL29 (RW) */
#define RBA_REG_MSC0_ESRE_ENL29_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC0_ESRE_ENL29_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL30 (RW) */
#define RBA_REG_MSC0_ESRE_ENL30_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_ESRE_ENL30_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENL31 (RW) */
#define RBA_REG_MSC0_ESRE_ENL31_POS                                        RBA_REG_MSC_UL(15)
#define RBA_REG_MSC0_ESRE_ENL31_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH16 (RW) */
#define RBA_REG_MSC0_ESRE_ENH16_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_ESRE_ENH16_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH17 (RW) */
#define RBA_REG_MSC0_ESRE_ENH17_POS                                        RBA_REG_MSC_UL(17)
#define RBA_REG_MSC0_ESRE_ENH17_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH18 (RW) */
#define RBA_REG_MSC0_ESRE_ENH18_POS                                        RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_ESRE_ENH18_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH19 (RW) */
#define RBA_REG_MSC0_ESRE_ENH19_POS                                        RBA_REG_MSC_UL(19)
#define RBA_REG_MSC0_ESRE_ENH19_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH20 (RW) */
#define RBA_REG_MSC0_ESRE_ENH20_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_ESRE_ENH20_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH21 (RW) */
#define RBA_REG_MSC0_ESRE_ENH21_POS                                        RBA_REG_MSC_UL(21)
#define RBA_REG_MSC0_ESRE_ENH21_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH22 (RW) */
#define RBA_REG_MSC0_ESRE_ENH22_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_ESRE_ENH22_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH23 (RW) */
#define RBA_REG_MSC0_ESRE_ENH23_POS                                        RBA_REG_MSC_UL(23)
#define RBA_REG_MSC0_ESRE_ENH23_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH24 (RW) */
#define RBA_REG_MSC0_ESRE_ENH24_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_ESRE_ENH24_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH25 (RW) */
#define RBA_REG_MSC0_ESRE_ENH25_POS                                        RBA_REG_MSC_UL(25)
#define RBA_REG_MSC0_ESRE_ENH25_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH26 (RW) */
#define RBA_REG_MSC0_ESRE_ENH26_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC0_ESRE_ENH26_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH27 (RW) */
#define RBA_REG_MSC0_ESRE_ENH27_POS                                        RBA_REG_MSC_UL(27)
#define RBA_REG_MSC0_ESRE_ENH27_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH28 (RW) */
#define RBA_REG_MSC0_ESRE_ENH28_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_ESRE_ENH28_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH29 (RW) */
#define RBA_REG_MSC0_ESRE_ENH29_POS                                        RBA_REG_MSC_UL(29)
#define RBA_REG_MSC0_ESRE_ENH29_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH30 (RW) */
#define RBA_REG_MSC0_ESRE_ENH30_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_ESRE_ENH30_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ESRE_ENH31 (RW) */
#define RBA_REG_MSC0_ESRE_ENH31_POS                                        RBA_REG_MSC_UL(31)
#define RBA_REG_MSC0_ESRE_ENH31_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_DDE_DDLE (RW) */
#define RBA_REG_MSC0_DDE_DDLE_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DDE_DDLE_LEN                                          RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_DDE_DDHE (RW) */
#define RBA_REG_MSC0_DDE_DDHE_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DDE_DDHE_LEN                                          RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_DDM_DDLM (W) */
#define RBA_REG_MSC0_DDM_DDLM_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DDM_DDLM_LEN                                          RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_DDM_DDHM (W) */
#define RBA_REG_MSC0_DDM_DDHM_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_DDM_DDHM_LEN                                          RBA_REG_MSC_UL(16)

/* RBA_REG_MSC0_DSTE_PPDE (RW) */
#define RBA_REG_MSC0_DSTE_PPDE_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_DSTE_PPDE_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_DSTE_PPCE (RW) */
#define RBA_REG_MSC0_DSTE_PPCE_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_DSTE_PPCE_LEN                                         RBA_REG_MSC_UL(6)

/* RBA_REG_MSC0_DSTE_NDD (RW) */
#define RBA_REG_MSC0_DSTE_NDD_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_DSTE_NDD_LEN                                          RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_ABC_LOW (RW) */
#define RBA_REG_MSC0_ABC_LOW_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ABC_LOW_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_ABC_HIGH (RW) */
#define RBA_REG_MSC0_ABC_HIGH_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_ABC_HIGH_LEN                                          RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_ABC_OIP (RW) */
#define RBA_REG_MSC0_ABC_OIP_POS                                           RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_ABC_OIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ABC_OASR (RW) */
#define RBA_REG_MSC0_ABC_OASR_POS                                          RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_ABC_OASR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ABC_OVF (R) */
#define RBA_REG_MSC0_ABC_OVF_POS                                           RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_ABC_OVF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ABC_OFM (W) */
#define RBA_REG_MSC0_ABC_OFM_POS                                           RBA_REG_MSC_UL(13)
#define RBA_REG_MSC0_ABC_OFM_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ABC_OIE (RW) */
#define RBA_REG_MSC0_ABC_OIE_POS                                           RBA_REG_MSC_UL(15)
#define RBA_REG_MSC0_ABC_OIE_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ABC_NDA (RW) */
#define RBA_REG_MSC0_ABC_NDA_POS                                           RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_ABC_NDA_LEN                                           RBA_REG_MSC_UL(3)

/* RBA_REG_MSC0_ABC_UIP (RW) */
#define RBA_REG_MSC0_ABC_UIP_POS                                           RBA_REG_MSC_UL(19)
#define RBA_REG_MSC0_ABC_UIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ABC_UASR (RW) */
#define RBA_REG_MSC0_ABC_UASR_POS                                          RBA_REG_MSC_UL(21)
#define RBA_REG_MSC0_ABC_UASR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ABC_UNF (R) */
#define RBA_REG_MSC0_ABC_UNF_POS                                           RBA_REG_MSC_UL(23)
#define RBA_REG_MSC0_ABC_UNF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ABC_UFM (W) */
#define RBA_REG_MSC0_ABC_UFM_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_ABC_UFM_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC0_ABC_UIE (RW) */
#define RBA_REG_MSC0_ABC_UIE_POS                                           RBA_REG_MSC_UL(26)
#define RBA_REG_MSC0_ABC_UIE_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ABC_CLKSEL (RW) */
#define RBA_REG_MSC0_ABC_CLKSEL_POS                                        RBA_REG_MSC_UL(27)
#define RBA_REG_MSC0_ABC_CLKSEL_LEN                                        RBA_REG_MSC_UL(3)

/* RBA_REG_MSC0_ABC_ABB (RW) */
#define RBA_REG_MSC0_ABC_ABB_POS                                           RBA_REG_MSC_UL(31)
#define RBA_REG_MSC0_ABC_ABB_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCS_SUS (RW) */
#define RBA_REG_MSC0_OCS_SUS_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_OCS_SUS_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC0_OCS_SUS_P (W) */
#define RBA_REG_MSC0_OCS_SUS_P_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_OCS_SUS_P_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_OCS_SUSSTA (RH) */
#define RBA_REG_MSC0_OCS_SUSSTA_POS                                        RBA_REG_MSC_UL(29)
#define RBA_REG_MSC0_OCS_SUSSTA_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_KRSTCLR_CLR (W) */
#define RBA_REG_MSC0_KRSTCLR_CLR_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_KRSTCLR_CLR_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_KRST1_RST (RWH) */
#define RBA_REG_MSC0_KRST1_RST_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_KRST1_RST_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_KRST0_RST (RWH) */
#define RBA_REG_MSC0_KRST0_RST_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_KRST0_RST_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_KRST0_RSTSTAT (RH) */
#define RBA_REG_MSC0_KRST0_RSTSTAT_POS                                     RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_KRST0_RSTSTAT_LEN                                     RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN0 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN0_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC0_ACCEN0_EN0_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN1 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN1_POS                                        RBA_REG_MSC_UL(1)
#define RBA_REG_MSC0_ACCEN0_EN1_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN2 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN2_POS                                        RBA_REG_MSC_UL(2)
#define RBA_REG_MSC0_ACCEN0_EN2_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN3 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN3_POS                                        RBA_REG_MSC_UL(3)
#define RBA_REG_MSC0_ACCEN0_EN3_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN4 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN4_POS                                        RBA_REG_MSC_UL(4)
#define RBA_REG_MSC0_ACCEN0_EN4_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN5 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN5_POS                                        RBA_REG_MSC_UL(5)
#define RBA_REG_MSC0_ACCEN0_EN5_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN6 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN6_POS                                        RBA_REG_MSC_UL(6)
#define RBA_REG_MSC0_ACCEN0_EN6_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN7 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN7_POS                                        RBA_REG_MSC_UL(7)
#define RBA_REG_MSC0_ACCEN0_EN7_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN8 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN8_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC0_ACCEN0_EN8_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN9 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN9_POS                                        RBA_REG_MSC_UL(9)
#define RBA_REG_MSC0_ACCEN0_EN9_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN10 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN10_POS                                       RBA_REG_MSC_UL(10)
#define RBA_REG_MSC0_ACCEN0_EN10_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN11 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN11_POS                                       RBA_REG_MSC_UL(11)
#define RBA_REG_MSC0_ACCEN0_EN11_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN12 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN12_POS                                       RBA_REG_MSC_UL(12)
#define RBA_REG_MSC0_ACCEN0_EN12_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN13 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN13_POS                                       RBA_REG_MSC_UL(13)
#define RBA_REG_MSC0_ACCEN0_EN13_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN14 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN14_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC0_ACCEN0_EN14_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN15 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN15_POS                                       RBA_REG_MSC_UL(15)
#define RBA_REG_MSC0_ACCEN0_EN15_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN16 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN16_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC0_ACCEN0_EN16_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN17 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN17_POS                                       RBA_REG_MSC_UL(17)
#define RBA_REG_MSC0_ACCEN0_EN17_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN18 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN18_POS                                       RBA_REG_MSC_UL(18)
#define RBA_REG_MSC0_ACCEN0_EN18_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN19 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN19_POS                                       RBA_REG_MSC_UL(19)
#define RBA_REG_MSC0_ACCEN0_EN19_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN20 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN20_POS                                       RBA_REG_MSC_UL(20)
#define RBA_REG_MSC0_ACCEN0_EN20_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN21 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN21_POS                                       RBA_REG_MSC_UL(21)
#define RBA_REG_MSC0_ACCEN0_EN21_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN22 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN22_POS                                       RBA_REG_MSC_UL(22)
#define RBA_REG_MSC0_ACCEN0_EN22_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN23 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN23_POS                                       RBA_REG_MSC_UL(23)
#define RBA_REG_MSC0_ACCEN0_EN23_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN24 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN24_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC0_ACCEN0_EN24_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN25 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN25_POS                                       RBA_REG_MSC_UL(25)
#define RBA_REG_MSC0_ACCEN0_EN25_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN26 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN26_POS                                       RBA_REG_MSC_UL(26)
#define RBA_REG_MSC0_ACCEN0_EN26_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN27 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN27_POS                                       RBA_REG_MSC_UL(27)
#define RBA_REG_MSC0_ACCEN0_EN27_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN28 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN28_POS                                       RBA_REG_MSC_UL(28)
#define RBA_REG_MSC0_ACCEN0_EN28_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN29 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN29_POS                                       RBA_REG_MSC_UL(29)
#define RBA_REG_MSC0_ACCEN0_EN29_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN30 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN30_POS                                       RBA_REG_MSC_UL(30)
#define RBA_REG_MSC0_ACCEN0_EN30_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC0_ACCEN0_EN31 (RW) */
#define RBA_REG_MSC0_ACCEN0_EN31_POS                                       RBA_REG_MSC_UL(31)
#define RBA_REG_MSC0_ACCEN0_EN31_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_CLC_DISR (RW) */
#define RBA_REG_MSC1_CLC_DISR_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_CLC_DISR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_CLC_DISS (RH) */
#define RBA_REG_MSC1_CLC_DISS_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_CLC_DISS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_CLC_EDIS (RW) */
#define RBA_REG_MSC1_CLC_EDIS_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_CLC_EDIS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ID_MODREV (R) */
#define RBA_REG_MSC1_ID_MODREV_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ID_MODREV_LEN                                         RBA_REG_MSC_UL(8)

/* RBA_REG_MSC1_ID_MODTYPE (R) */
#define RBA_REG_MSC1_ID_MODTYPE_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_ID_MODTYPE_LEN                                        RBA_REG_MSC_UL(8)

/* RBA_REG_MSC1_ID_MODNUM (R) */
#define RBA_REG_MSC1_ID_MODNUM_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_ID_MODNUM_LEN                                         RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_FDR_STEP (RW) */
#define RBA_REG_MSC1_FDR_STEP_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_FDR_STEP_LEN                                          RBA_REG_MSC_UL(10)

/* RBA_REG_MSC1_FDR_DM (RW) */
#define RBA_REG_MSC1_FDR_DM_POS                                            RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_FDR_DM_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_FDR_RESULT (RH) */
#define RBA_REG_MSC1_FDR_RESULT_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_FDR_RESULT_LEN                                        RBA_REG_MSC_UL(10)

/* RBA_REG_MSC1_FDR_ENHW (RW) */
#define RBA_REG_MSC1_FDR_ENHW_POS                                          RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_FDR_ENHW_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_FDR_DISCLK (RWH) */
#define RBA_REG_MSC1_FDR_DISCLK_POS                                        RBA_REG_MSC_UL(31)
#define RBA_REG_MSC1_FDR_DISCLK_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USR_UFT (RW) */
#define RBA_REG_MSC1_USR_UFT_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_USR_UFT_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USR_URR (RW) */
#define RBA_REG_MSC1_USR_URR_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_USR_URR_LEN                                           RBA_REG_MSC_UL(3)

/* RBA_REG_MSC1_USR_PCTR (RW) */
#define RBA_REG_MSC1_USR_PCTR_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_USR_PCTR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USR_SRDC (RW) */
#define RBA_REG_MSC1_USR_SRDC_POS                                          RBA_REG_MSC_UL(5)
#define RBA_REG_MSC1_USR_SRDC_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USR_UC (RH) */
#define RBA_REG_MSC1_USR_UC_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_USR_UC_LEN                                            RBA_REG_MSC_UL(5)

/* RBA_REG_MSC1_DSC_TM (RW) */
#define RBA_REG_MSC1_DSC_TM_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DSC_TM_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSC_CP (RH) */
#define RBA_REG_MSC1_DSC_CP_POS                                            RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_DSC_CP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSC_DP (RH) */
#define RBA_REG_MSC1_DSC_DP_POS                                            RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_DSC_DP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSC_NDBL (RW) */
#define RBA_REG_MSC1_DSC_NDBL_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_DSC_NDBL_LEN                                          RBA_REG_MSC_UL(5)

/* RBA_REG_MSC1_DSC_NDBH (RW) */
#define RBA_REG_MSC1_DSC_NDBH_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_DSC_NDBH_LEN                                          RBA_REG_MSC_UL(5)

/* RBA_REG_MSC1_DSC_ENSELL (RW) */
#define RBA_REG_MSC1_DSC_ENSELL_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC1_DSC_ENSELL_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSC_ENSELH (RW) */
#define RBA_REG_MSC1_DSC_ENSELH_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_DSC_ENSELH_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSC_DSDIS (RH) */
#define RBA_REG_MSC1_DSC_DSDIS_POS                                         RBA_REG_MSC_UL(15)
#define RBA_REG_MSC1_DSC_DSDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSC_NBC (RW) */
#define RBA_REG_MSC1_DSC_NBC_POS                                           RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DSC_NBC_LEN                                           RBA_REG_MSC_UL(6)

/* RBA_REG_MSC1_DSC_PPD (RW) */
#define RBA_REG_MSC1_DSC_PPD_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_DSC_PPD_LEN                                           RBA_REG_MSC_UL(5)

/* RBA_REG_MSC1_DSS_PFC (RH) */
#define RBA_REG_MSC1_DSS_PFC_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DSS_PFC_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_DSS_NPTF (RW) */
#define RBA_REG_MSC1_DSS_NPTF_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_DSS_NPTF_LEN                                          RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_DSS_DC (RH) */
#define RBA_REG_MSC1_DSS_DC_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DSS_DC_LEN                                            RBA_REG_MSC_UL(8)

/* RBA_REG_MSC1_DSS_DFA (RH) */
#define RBA_REG_MSC1_DSS_DFA_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_DSS_DFA_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSS_CFA (RH) */
#define RBA_REG_MSC1_DSS_CFA_POS                                           RBA_REG_MSC_UL(25)
#define RBA_REG_MSC1_DSS_CFA_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DD_DDL (RW) */
#define RBA_REG_MSC1_DD_DDL_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DD_DDL_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_DD_DDH (RW) */
#define RBA_REG_MSC1_DD_DDH_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DD_DDH_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_DC_DCL (RW) */
#define RBA_REG_MSC1_DC_DCL_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DC_DCL_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_DC_DCH (RW) */
#define RBA_REG_MSC1_DC_DCH_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DC_DCH_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_DSDSL_SL0 (RW) */
#define RBA_REG_MSC1_DSDSL_SL0_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DSDSL_SL0_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL1 (RW) */
#define RBA_REG_MSC1_DSDSL_SL1_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_DSDSL_SL1_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL2 (RW) */
#define RBA_REG_MSC1_DSDSL_SL2_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_DSDSL_SL2_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL3 (RW) */
#define RBA_REG_MSC1_DSDSL_SL3_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_DSDSL_SL3_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL4 (RW) */
#define RBA_REG_MSC1_DSDSL_SL4_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_DSDSL_SL4_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL5 (RW) */
#define RBA_REG_MSC1_DSDSL_SL5_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_DSDSL_SL5_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL6 (RW) */
#define RBA_REG_MSC1_DSDSL_SL6_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_DSDSL_SL6_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL7 (RW) */
#define RBA_REG_MSC1_DSDSL_SL7_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_DSDSL_SL7_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL8 (RW) */
#define RBA_REG_MSC1_DSDSL_SL8_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DSDSL_SL8_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL9 (RW) */
#define RBA_REG_MSC1_DSDSL_SL9_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_DSDSL_SL9_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL10 (RW) */
#define RBA_REG_MSC1_DSDSL_SL10_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_DSDSL_SL10_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL11 (RW) */
#define RBA_REG_MSC1_DSDSL_SL11_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_DSDSL_SL11_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL12 (RW) */
#define RBA_REG_MSC1_DSDSL_SL12_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_DSDSL_SL12_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL13 (RW) */
#define RBA_REG_MSC1_DSDSL_SL13_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC1_DSDSL_SL13_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL14 (RW) */
#define RBA_REG_MSC1_DSDSL_SL14_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_DSDSL_SL14_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSL_SL15 (RW) */
#define RBA_REG_MSC1_DSDSL_SL15_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_DSDSL_SL15_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH0 (RW) */
#define RBA_REG_MSC1_DSDSH_SH0_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DSDSH_SH0_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH1 (RW) */
#define RBA_REG_MSC1_DSDSH_SH1_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_DSDSH_SH1_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH2 (RW) */
#define RBA_REG_MSC1_DSDSH_SH2_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_DSDSH_SH2_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH3 (RW) */
#define RBA_REG_MSC1_DSDSH_SH3_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_DSDSH_SH3_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH4 (RW) */
#define RBA_REG_MSC1_DSDSH_SH4_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_DSDSH_SH4_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH5 (RW) */
#define RBA_REG_MSC1_DSDSH_SH5_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_DSDSH_SH5_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH6 (RW) */
#define RBA_REG_MSC1_DSDSH_SH6_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_DSDSH_SH6_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH7 (RW) */
#define RBA_REG_MSC1_DSDSH_SH7_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_DSDSH_SH7_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH8 (RW) */
#define RBA_REG_MSC1_DSDSH_SH8_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DSDSH_SH8_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH9 (RW) */
#define RBA_REG_MSC1_DSDSH_SH9_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_DSDSH_SH9_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH10 (RW) */
#define RBA_REG_MSC1_DSDSH_SH10_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_DSDSH_SH10_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH11 (RW) */
#define RBA_REG_MSC1_DSDSH_SH11_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_DSDSH_SH11_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH12 (RW) */
#define RBA_REG_MSC1_DSDSH_SH12_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_DSDSH_SH12_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH13 (RW) */
#define RBA_REG_MSC1_DSDSH_SH13_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC1_DSDSH_SH13_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH14 (RW) */
#define RBA_REG_MSC1_DSDSH_SH14_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_DSDSH_SH14_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSH_SH15 (RW) */
#define RBA_REG_MSC1_DSDSH_SH15_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_DSDSH_SH15_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ESR_ENL0 (RW) */
#define RBA_REG_MSC1_ESR_ENL0_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ESR_ENL0_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL1 (RW) */
#define RBA_REG_MSC1_ESR_ENL1_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_ESR_ENL1_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL2 (RW) */
#define RBA_REG_MSC1_ESR_ENL2_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_ESR_ENL2_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL3 (RW) */
#define RBA_REG_MSC1_ESR_ENL3_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_ESR_ENL3_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL4 (RW) */
#define RBA_REG_MSC1_ESR_ENL4_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_ESR_ENL4_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL5 (RW) */
#define RBA_REG_MSC1_ESR_ENL5_POS                                          RBA_REG_MSC_UL(5)
#define RBA_REG_MSC1_ESR_ENL5_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL6 (RW) */
#define RBA_REG_MSC1_ESR_ENL6_POS                                          RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_ESR_ENL6_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL7 (RW) */
#define RBA_REG_MSC1_ESR_ENL7_POS                                          RBA_REG_MSC_UL(7)
#define RBA_REG_MSC1_ESR_ENL7_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL8 (RW) */
#define RBA_REG_MSC1_ESR_ENL8_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_ESR_ENL8_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL9 (RW) */
#define RBA_REG_MSC1_ESR_ENL9_POS                                          RBA_REG_MSC_UL(9)
#define RBA_REG_MSC1_ESR_ENL9_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL10 (RW) */
#define RBA_REG_MSC1_ESR_ENL10_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_ESR_ENL10_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL11 (RW) */
#define RBA_REG_MSC1_ESR_ENL11_POS                                         RBA_REG_MSC_UL(11)
#define RBA_REG_MSC1_ESR_ENL11_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL12 (RW) */
#define RBA_REG_MSC1_ESR_ENL12_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_ESR_ENL12_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL13 (RW) */
#define RBA_REG_MSC1_ESR_ENL13_POS                                         RBA_REG_MSC_UL(13)
#define RBA_REG_MSC1_ESR_ENL13_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL14 (RW) */
#define RBA_REG_MSC1_ESR_ENL14_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_ESR_ENL14_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENL15 (RW) */
#define RBA_REG_MSC1_ESR_ENL15_POS                                         RBA_REG_MSC_UL(15)
#define RBA_REG_MSC1_ESR_ENL15_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH0 (RW) */
#define RBA_REG_MSC1_ESR_ENH0_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_ESR_ENH0_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH1 (RW) */
#define RBA_REG_MSC1_ESR_ENH1_POS                                          RBA_REG_MSC_UL(17)
#define RBA_REG_MSC1_ESR_ENH1_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH2 (RW) */
#define RBA_REG_MSC1_ESR_ENH2_POS                                          RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_ESR_ENH2_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH3 (RW) */
#define RBA_REG_MSC1_ESR_ENH3_POS                                          RBA_REG_MSC_UL(19)
#define RBA_REG_MSC1_ESR_ENH3_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH4 (RW) */
#define RBA_REG_MSC1_ESR_ENH4_POS                                          RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_ESR_ENH4_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH5 (RW) */
#define RBA_REG_MSC1_ESR_ENH5_POS                                          RBA_REG_MSC_UL(21)
#define RBA_REG_MSC1_ESR_ENH5_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH6 (RW) */
#define RBA_REG_MSC1_ESR_ENH6_POS                                          RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_ESR_ENH6_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH7 (RW) */
#define RBA_REG_MSC1_ESR_ENH7_POS                                          RBA_REG_MSC_UL(23)
#define RBA_REG_MSC1_ESR_ENH7_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH8 (RW) */
#define RBA_REG_MSC1_ESR_ENH8_POS                                          RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_ESR_ENH8_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH9 (RW) */
#define RBA_REG_MSC1_ESR_ENH9_POS                                          RBA_REG_MSC_UL(25)
#define RBA_REG_MSC1_ESR_ENH9_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH10 (RW) */
#define RBA_REG_MSC1_ESR_ENH10_POS                                         RBA_REG_MSC_UL(26)
#define RBA_REG_MSC1_ESR_ENH10_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH11 (RW) */
#define RBA_REG_MSC1_ESR_ENH11_POS                                         RBA_REG_MSC_UL(27)
#define RBA_REG_MSC1_ESR_ENH11_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH12 (RW) */
#define RBA_REG_MSC1_ESR_ENH12_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_ESR_ENH12_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH13 (RW) */
#define RBA_REG_MSC1_ESR_ENH13_POS                                         RBA_REG_MSC_UL(29)
#define RBA_REG_MSC1_ESR_ENH13_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH14 (RW) */
#define RBA_REG_MSC1_ESR_ENH14_POS                                         RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_ESR_ENH14_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESR_ENH15 (RW) */
#define RBA_REG_MSC1_ESR_ENH15_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC1_ESR_ENH15_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_UDx_DATA (RH) */
#define RBA_REG_MSC1_UDx_DATA_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_UDx_DATA_LEN                                          RBA_REG_MSC_UL(8)

/* RBA_REG_MSC1_UDx_V (RH) */
#define RBA_REG_MSC1_UDx_V_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_UDx_V_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_UDx_P (RH) */
#define RBA_REG_MSC1_UDx_P_POS                                             RBA_REG_MSC_UL(17)
#define RBA_REG_MSC1_UDx_P_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_UDx_C (W) */
#define RBA_REG_MSC1_UDx_C_POS                                             RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_UDx_C_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_UDx_LABF (RH) */
#define RBA_REG_MSC1_UDx_LABF_POS                                          RBA_REG_MSC_UL(19)
#define RBA_REG_MSC1_UDx_LABF_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_UDx_IPF (RH) */
#define RBA_REG_MSC1_UDx_IPF_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC1_UDx_IPF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_UDx_PERR (RH) */
#define RBA_REG_MSC1_UDx_PERR_POS                                          RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_UDx_PERR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ICR_EDIP (RW) */
#define RBA_REG_MSC1_ICR_EDIP_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ICR_EDIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ICR_EDIE (RW) */
#define RBA_REG_MSC1_ICR_EDIE_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_ICR_EDIE_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ICR_ECIP (RW) */
#define RBA_REG_MSC1_ICR_ECIP_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_ICR_ECIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ICR_ECIE (RW) */
#define RBA_REG_MSC1_ICR_ECIE_POS                                          RBA_REG_MSC_UL(7)
#define RBA_REG_MSC1_ICR_ECIE_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ICR_TFIP (RW) */
#define RBA_REG_MSC1_ICR_TFIP_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_ICR_TFIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ICR_TFIE (RW) */
#define RBA_REG_MSC1_ICR_TFIE_POS                                          RBA_REG_MSC_UL(11)
#define RBA_REG_MSC1_ICR_TFIE_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ICR_RDIP (RW) */
#define RBA_REG_MSC1_ICR_RDIP_POS                                          RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_ICR_RDIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ICR_RDIE (RW) */
#define RBA_REG_MSC1_ICR_RDIE_POS                                          RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_ICR_RDIE_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ISR_DEDI (RH) */
#define RBA_REG_MSC1_ISR_DEDI_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ISR_DEDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISR_DECI (RH) */
#define RBA_REG_MSC1_ISR_DECI_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_ISR_DECI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISR_DTFI (RH) */
#define RBA_REG_MSC1_ISR_DTFI_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_ISR_DTFI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISR_URDI (RH) */
#define RBA_REG_MSC1_ISR_URDI_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_ISR_URDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CDEDI (W) */
#define RBA_REG_MSC1_ISC_CDEDI_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ISC_CDEDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CDECI (W) */
#define RBA_REG_MSC1_ISC_CDECI_POS                                         RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_ISC_CDECI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CDTFI (W) */
#define RBA_REG_MSC1_ISC_CDTFI_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_ISC_CDTFI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CURDI (W) */
#define RBA_REG_MSC1_ISC_CURDI_POS                                         RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_ISC_CURDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CDP (W) */
#define RBA_REG_MSC1_ISC_CDP_POS                                           RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_ISC_CDP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CCP (W) */
#define RBA_REG_MSC1_ISC_CCP_POS                                           RBA_REG_MSC_UL(5)
#define RBA_REG_MSC1_ISC_CCP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_CDDIS (W) */
#define RBA_REG_MSC1_ISC_CDDIS_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_ISC_CDDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SDEDI (W) */
#define RBA_REG_MSC1_ISC_SDEDI_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_ISC_SDEDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SDECI (W) */
#define RBA_REG_MSC1_ISC_SDECI_POS                                         RBA_REG_MSC_UL(17)
#define RBA_REG_MSC1_ISC_SDECI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SDTFI (W) */
#define RBA_REG_MSC1_ISC_SDTFI_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_ISC_SDTFI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SURDI (W) */
#define RBA_REG_MSC1_ISC_SURDI_POS                                         RBA_REG_MSC_UL(19)
#define RBA_REG_MSC1_ISC_SURDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SDP (W) */
#define RBA_REG_MSC1_ISC_SDP_POS                                           RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_ISC_SDP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SCP (W) */
#define RBA_REG_MSC1_ISC_SCP_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC1_ISC_SCP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ISC_SDDIS (W) */
#define RBA_REG_MSC1_ISC_SDDIS_POS                                         RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_ISC_SDDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCR_CLP (RW) */
#define RBA_REG_MSC1_OCR_CLP_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_OCR_CLP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCR_SLP (RW) */
#define RBA_REG_MSC1_OCR_SLP_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_OCR_SLP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCR_CSLP (RW) */
#define RBA_REG_MSC1_OCR_CSLP_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_OCR_CSLP_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCR_ILP (RW) */
#define RBA_REG_MSC1_OCR_ILP_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_OCR_ILP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCR_CLKCTRL (RW) */
#define RBA_REG_MSC1_OCR_CLKCTRL_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_OCR_CLKCTRL_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCR_CSL (RW) */
#define RBA_REG_MSC1_OCR_CSL_POS                                           RBA_REG_MSC_UL(9)
#define RBA_REG_MSC1_OCR_CSL_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_OCR_CSH (RW) */
#define RBA_REG_MSC1_OCR_CSH_POS                                           RBA_REG_MSC_UL(11)
#define RBA_REG_MSC1_OCR_CSH_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_OCR_CSC (RW) */
#define RBA_REG_MSC1_OCR_CSC_POS                                           RBA_REG_MSC_UL(13)
#define RBA_REG_MSC1_OCR_CSC_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_OCR_SDISEL (RW) */
#define RBA_REG_MSC1_OCR_SDISEL_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_OCR_SDISEL_LEN                                        RBA_REG_MSC_UL(3)

/* RBA_REG_MSC1_DSCE_NDBHE (RW) */
#define RBA_REG_MSC1_DSCE_NDBHE_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DSCE_NDBHE_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSCE_NDBLE (RW) */
#define RBA_REG_MSC1_DSCE_NDBLE_POS                                        RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_DSCE_NDBLE_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSCE_EXEN (RW) */
#define RBA_REG_MSC1_DSCE_EXEN_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_DSCE_EXEN_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSCE_CCF (RH) */
#define RBA_REG_MSC1_DSCE_CCF_POS                                          RBA_REG_MSC_UL(15)
#define RBA_REG_MSC1_DSCE_CCF_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSCE_INJENP0 (RW) */
#define RBA_REG_MSC1_DSCE_INJENP0_POS                                      RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DSCE_INJENP0_LEN                                      RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSCE_INJPOSP0 (RW) */
#define RBA_REG_MSC1_DSCE_INJPOSP0_POS                                     RBA_REG_MSC_UL(17)
#define RBA_REG_MSC1_DSCE_INJPOSP0_LEN                                     RBA_REG_MSC_UL(6)

/* RBA_REG_MSC1_DSCE_INJENP1 (RW) */
#define RBA_REG_MSC1_DSCE_INJENP1_POS                                      RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_DSCE_INJENP1_LEN                                      RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DSCE_INJPOSP1 (RW) */
#define RBA_REG_MSC1_DSCE_INJPOSP1_POS                                     RBA_REG_MSC_UL(25)
#define RBA_REG_MSC1_DSCE_INJPOSP1_LEN                                     RBA_REG_MSC_UL(6)

/* RBA_REG_MSC1_DSCE_CDCM (RW) */
#define RBA_REG_MSC1_DSCE_CDCM_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC1_DSCE_CDCM_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USCE_USTOPRE (RW) */
#define RBA_REG_MSC1_USCE_USTOPRE_POS                                      RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_USCE_USTOPRE_LEN                                      RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_USCE_USTOVAL (RW) */
#define RBA_REG_MSC1_USCE_USTOVAL_POS                                      RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_USCE_USTOVAL_LEN                                      RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_USCE_USTOEN (RW) */
#define RBA_REG_MSC1_USCE_USTOEN_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_USCE_USTOEN_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USCE_USTF (RH) */
#define RBA_REG_MSC1_USCE_USTF_POS                                         RBA_REG_MSC_UL(9)
#define RBA_REG_MSC1_USCE_USTF_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USCE_USTC (W) */
#define RBA_REG_MSC1_USCE_USTC_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_USCE_USTC_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USCE_USTS (W) */
#define RBA_REG_MSC1_USCE_USTS_POS                                         RBA_REG_MSC_UL(11)
#define RBA_REG_MSC1_USCE_USTS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USCE_UTASR (RW) */
#define RBA_REG_MSC1_USCE_UTASR_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC1_USCE_UTASR_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_USCE_USTOIP (RW) */
#define RBA_REG_MSC1_USCE_USTOIP_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_USCE_USTOIP_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL16 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL16_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DSDSLE_SL16_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL17 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL17_POS                                       RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_DSDSLE_SL17_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL18 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL18_POS                                       RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_DSDSLE_SL18_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL19 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL19_POS                                       RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_DSDSLE_SL19_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL20 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL20_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_DSDSLE_SL20_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL21 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL21_POS                                       RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_DSDSLE_SL21_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL22 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL22_POS                                       RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_DSDSLE_SL22_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL23 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL23_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_DSDSLE_SL23_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL24 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL24_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DSDSLE_SL24_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL25 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL25_POS                                       RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_DSDSLE_SL25_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL26 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL26_POS                                       RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_DSDSLE_SL26_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL27 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL27_POS                                       RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_DSDSLE_SL27_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL28 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL28_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_DSDSLE_SL28_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL29 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL29_POS                                       RBA_REG_MSC_UL(26)
#define RBA_REG_MSC1_DSDSLE_SL29_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL30 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL30_POS                                       RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_DSDSLE_SL30_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSLE_SL31 (RW) */
#define RBA_REG_MSC1_DSDSLE_SL31_POS                                       RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_DSDSLE_SL31_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH16 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH16_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DSDSHE_SH16_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH17 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH17_POS                                       RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_DSDSHE_SH17_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH18 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH18_POS                                       RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_DSDSHE_SH18_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH19 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH19_POS                                       RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_DSDSHE_SH19_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH20 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH20_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_DSDSHE_SH20_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH21 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH21_POS                                       RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_DSDSHE_SH21_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH22 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH22_POS                                       RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_DSDSHE_SH22_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH23 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH23_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_DSDSHE_SH23_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH24 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH24_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DSDSHE_SH24_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH25 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH25_POS                                       RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_DSDSHE_SH25_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH26 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH26_POS                                       RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_DSDSHE_SH26_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH27 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH27_POS                                       RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_DSDSHE_SH27_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH28 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH28_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_DSDSHE_SH28_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH29 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH29_POS                                       RBA_REG_MSC_UL(26)
#define RBA_REG_MSC1_DSDSHE_SH29_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH30 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH30_POS                                       RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_DSDSHE_SH30_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSDSHE_SH31 (RW) */
#define RBA_REG_MSC1_DSDSHE_SH31_POS                                       RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_DSDSHE_SH31_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ESRE_ENL16 (RW) */
#define RBA_REG_MSC1_ESRE_ENL16_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ESRE_ENL16_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL17 (RW) */
#define RBA_REG_MSC1_ESRE_ENL17_POS                                        RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_ESRE_ENL17_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL18 (RW) */
#define RBA_REG_MSC1_ESRE_ENL18_POS                                        RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_ESRE_ENL18_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL19 (RW) */
#define RBA_REG_MSC1_ESRE_ENL19_POS                                        RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_ESRE_ENL19_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL20 (RW) */
#define RBA_REG_MSC1_ESRE_ENL20_POS                                        RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_ESRE_ENL20_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL21 (RW) */
#define RBA_REG_MSC1_ESRE_ENL21_POS                                        RBA_REG_MSC_UL(5)
#define RBA_REG_MSC1_ESRE_ENL21_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL22 (RW) */
#define RBA_REG_MSC1_ESRE_ENL22_POS                                        RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_ESRE_ENL22_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL23 (RW) */
#define RBA_REG_MSC1_ESRE_ENL23_POS                                        RBA_REG_MSC_UL(7)
#define RBA_REG_MSC1_ESRE_ENL23_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL24 (RW) */
#define RBA_REG_MSC1_ESRE_ENL24_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_ESRE_ENL24_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL25 (RW) */
#define RBA_REG_MSC1_ESRE_ENL25_POS                                        RBA_REG_MSC_UL(9)
#define RBA_REG_MSC1_ESRE_ENL25_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL26 (RW) */
#define RBA_REG_MSC1_ESRE_ENL26_POS                                        RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_ESRE_ENL26_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL27 (RW) */
#define RBA_REG_MSC1_ESRE_ENL27_POS                                        RBA_REG_MSC_UL(11)
#define RBA_REG_MSC1_ESRE_ENL27_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL28 (RW) */
#define RBA_REG_MSC1_ESRE_ENL28_POS                                        RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_ESRE_ENL28_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL29 (RW) */
#define RBA_REG_MSC1_ESRE_ENL29_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC1_ESRE_ENL29_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL30 (RW) */
#define RBA_REG_MSC1_ESRE_ENL30_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_ESRE_ENL30_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENL31 (RW) */
#define RBA_REG_MSC1_ESRE_ENL31_POS                                        RBA_REG_MSC_UL(15)
#define RBA_REG_MSC1_ESRE_ENL31_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH16 (RW) */
#define RBA_REG_MSC1_ESRE_ENH16_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_ESRE_ENH16_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH17 (RW) */
#define RBA_REG_MSC1_ESRE_ENH17_POS                                        RBA_REG_MSC_UL(17)
#define RBA_REG_MSC1_ESRE_ENH17_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH18 (RW) */
#define RBA_REG_MSC1_ESRE_ENH18_POS                                        RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_ESRE_ENH18_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH19 (RW) */
#define RBA_REG_MSC1_ESRE_ENH19_POS                                        RBA_REG_MSC_UL(19)
#define RBA_REG_MSC1_ESRE_ENH19_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH20 (RW) */
#define RBA_REG_MSC1_ESRE_ENH20_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_ESRE_ENH20_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH21 (RW) */
#define RBA_REG_MSC1_ESRE_ENH21_POS                                        RBA_REG_MSC_UL(21)
#define RBA_REG_MSC1_ESRE_ENH21_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH22 (RW) */
#define RBA_REG_MSC1_ESRE_ENH22_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_ESRE_ENH22_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH23 (RW) */
#define RBA_REG_MSC1_ESRE_ENH23_POS                                        RBA_REG_MSC_UL(23)
#define RBA_REG_MSC1_ESRE_ENH23_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH24 (RW) */
#define RBA_REG_MSC1_ESRE_ENH24_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_ESRE_ENH24_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH25 (RW) */
#define RBA_REG_MSC1_ESRE_ENH25_POS                                        RBA_REG_MSC_UL(25)
#define RBA_REG_MSC1_ESRE_ENH25_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH26 (RW) */
#define RBA_REG_MSC1_ESRE_ENH26_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC1_ESRE_ENH26_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH27 (RW) */
#define RBA_REG_MSC1_ESRE_ENH27_POS                                        RBA_REG_MSC_UL(27)
#define RBA_REG_MSC1_ESRE_ENH27_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH28 (RW) */
#define RBA_REG_MSC1_ESRE_ENH28_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_ESRE_ENH28_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH29 (RW) */
#define RBA_REG_MSC1_ESRE_ENH29_POS                                        RBA_REG_MSC_UL(29)
#define RBA_REG_MSC1_ESRE_ENH29_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH30 (RW) */
#define RBA_REG_MSC1_ESRE_ENH30_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_ESRE_ENH30_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ESRE_ENH31 (RW) */
#define RBA_REG_MSC1_ESRE_ENH31_POS                                        RBA_REG_MSC_UL(31)
#define RBA_REG_MSC1_ESRE_ENH31_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_DDE_DDLE (RW) */
#define RBA_REG_MSC1_DDE_DDLE_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DDE_DDLE_LEN                                          RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_DDE_DDHE (RW) */
#define RBA_REG_MSC1_DDE_DDHE_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DDE_DDHE_LEN                                          RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_DDM_DDLM (W) */
#define RBA_REG_MSC1_DDM_DDLM_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DDM_DDLM_LEN                                          RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_DDM_DDHM (W) */
#define RBA_REG_MSC1_DDM_DDHM_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_DDM_DDHM_LEN                                          RBA_REG_MSC_UL(16)

/* RBA_REG_MSC1_DSTE_PPDE (RW) */
#define RBA_REG_MSC1_DSTE_PPDE_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_DSTE_PPDE_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_DSTE_PPCE (RW) */
#define RBA_REG_MSC1_DSTE_PPCE_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_DSTE_PPCE_LEN                                         RBA_REG_MSC_UL(6)

/* RBA_REG_MSC1_DSTE_NDD (RW) */
#define RBA_REG_MSC1_DSTE_NDD_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_DSTE_NDD_LEN                                          RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_ABC_LOW (RW) */
#define RBA_REG_MSC1_ABC_LOW_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ABC_LOW_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_ABC_HIGH (RW) */
#define RBA_REG_MSC1_ABC_HIGH_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_ABC_HIGH_LEN                                          RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_ABC_OIP (RW) */
#define RBA_REG_MSC1_ABC_OIP_POS                                           RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_ABC_OIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ABC_OASR (RW) */
#define RBA_REG_MSC1_ABC_OASR_POS                                          RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_ABC_OASR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ABC_OVF (R) */
#define RBA_REG_MSC1_ABC_OVF_POS                                           RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_ABC_OVF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ABC_OFM (W) */
#define RBA_REG_MSC1_ABC_OFM_POS                                           RBA_REG_MSC_UL(13)
#define RBA_REG_MSC1_ABC_OFM_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ABC_OIE (RW) */
#define RBA_REG_MSC1_ABC_OIE_POS                                           RBA_REG_MSC_UL(15)
#define RBA_REG_MSC1_ABC_OIE_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ABC_NDA (RW) */
#define RBA_REG_MSC1_ABC_NDA_POS                                           RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_ABC_NDA_LEN                                           RBA_REG_MSC_UL(3)

/* RBA_REG_MSC1_ABC_UIP (RW) */
#define RBA_REG_MSC1_ABC_UIP_POS                                           RBA_REG_MSC_UL(19)
#define RBA_REG_MSC1_ABC_UIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ABC_UASR (RW) */
#define RBA_REG_MSC1_ABC_UASR_POS                                          RBA_REG_MSC_UL(21)
#define RBA_REG_MSC1_ABC_UASR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ABC_UNF (R) */
#define RBA_REG_MSC1_ABC_UNF_POS                                           RBA_REG_MSC_UL(23)
#define RBA_REG_MSC1_ABC_UNF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ABC_UFM (W) */
#define RBA_REG_MSC1_ABC_UFM_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_ABC_UFM_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC1_ABC_UIE (RW) */
#define RBA_REG_MSC1_ABC_UIE_POS                                           RBA_REG_MSC_UL(26)
#define RBA_REG_MSC1_ABC_UIE_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ABC_CLKSEL (RW) */
#define RBA_REG_MSC1_ABC_CLKSEL_POS                                        RBA_REG_MSC_UL(27)
#define RBA_REG_MSC1_ABC_CLKSEL_LEN                                        RBA_REG_MSC_UL(3)

/* RBA_REG_MSC1_ABC_ABB (RW) */
#define RBA_REG_MSC1_ABC_ABB_POS                                           RBA_REG_MSC_UL(31)
#define RBA_REG_MSC1_ABC_ABB_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCS_SUS (RW) */
#define RBA_REG_MSC1_OCS_SUS_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_OCS_SUS_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC1_OCS_SUS_P (W) */
#define RBA_REG_MSC1_OCS_SUS_P_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_OCS_SUS_P_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_OCS_SUSSTA (RH) */
#define RBA_REG_MSC1_OCS_SUSSTA_POS                                        RBA_REG_MSC_UL(29)
#define RBA_REG_MSC1_OCS_SUSSTA_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_KRSTCLR_CLR (W) */
#define RBA_REG_MSC1_KRSTCLR_CLR_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_KRSTCLR_CLR_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_KRST1_RST (RWH) */
#define RBA_REG_MSC1_KRST1_RST_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_KRST1_RST_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_KRST0_RST (RWH) */
#define RBA_REG_MSC1_KRST0_RST_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_KRST0_RST_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_KRST0_RSTSTAT (RH) */
#define RBA_REG_MSC1_KRST0_RSTSTAT_POS                                     RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_KRST0_RSTSTAT_LEN                                     RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN0 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN0_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC1_ACCEN0_EN0_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN1 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN1_POS                                        RBA_REG_MSC_UL(1)
#define RBA_REG_MSC1_ACCEN0_EN1_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN2 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN2_POS                                        RBA_REG_MSC_UL(2)
#define RBA_REG_MSC1_ACCEN0_EN2_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN3 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN3_POS                                        RBA_REG_MSC_UL(3)
#define RBA_REG_MSC1_ACCEN0_EN3_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN4 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN4_POS                                        RBA_REG_MSC_UL(4)
#define RBA_REG_MSC1_ACCEN0_EN4_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN5 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN5_POS                                        RBA_REG_MSC_UL(5)
#define RBA_REG_MSC1_ACCEN0_EN5_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN6 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN6_POS                                        RBA_REG_MSC_UL(6)
#define RBA_REG_MSC1_ACCEN0_EN6_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN7 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN7_POS                                        RBA_REG_MSC_UL(7)
#define RBA_REG_MSC1_ACCEN0_EN7_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN8 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN8_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC1_ACCEN0_EN8_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN9 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN9_POS                                        RBA_REG_MSC_UL(9)
#define RBA_REG_MSC1_ACCEN0_EN9_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN10 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN10_POS                                       RBA_REG_MSC_UL(10)
#define RBA_REG_MSC1_ACCEN0_EN10_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN11 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN11_POS                                       RBA_REG_MSC_UL(11)
#define RBA_REG_MSC1_ACCEN0_EN11_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN12 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN12_POS                                       RBA_REG_MSC_UL(12)
#define RBA_REG_MSC1_ACCEN0_EN12_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN13 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN13_POS                                       RBA_REG_MSC_UL(13)
#define RBA_REG_MSC1_ACCEN0_EN13_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN14 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN14_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC1_ACCEN0_EN14_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN15 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN15_POS                                       RBA_REG_MSC_UL(15)
#define RBA_REG_MSC1_ACCEN0_EN15_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN16 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN16_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC1_ACCEN0_EN16_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN17 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN17_POS                                       RBA_REG_MSC_UL(17)
#define RBA_REG_MSC1_ACCEN0_EN17_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN18 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN18_POS                                       RBA_REG_MSC_UL(18)
#define RBA_REG_MSC1_ACCEN0_EN18_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN19 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN19_POS                                       RBA_REG_MSC_UL(19)
#define RBA_REG_MSC1_ACCEN0_EN19_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN20 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN20_POS                                       RBA_REG_MSC_UL(20)
#define RBA_REG_MSC1_ACCEN0_EN20_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN21 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN21_POS                                       RBA_REG_MSC_UL(21)
#define RBA_REG_MSC1_ACCEN0_EN21_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN22 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN22_POS                                       RBA_REG_MSC_UL(22)
#define RBA_REG_MSC1_ACCEN0_EN22_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN23 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN23_POS                                       RBA_REG_MSC_UL(23)
#define RBA_REG_MSC1_ACCEN0_EN23_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN24 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN24_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC1_ACCEN0_EN24_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN25 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN25_POS                                       RBA_REG_MSC_UL(25)
#define RBA_REG_MSC1_ACCEN0_EN25_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN26 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN26_POS                                       RBA_REG_MSC_UL(26)
#define RBA_REG_MSC1_ACCEN0_EN26_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN27 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN27_POS                                       RBA_REG_MSC_UL(27)
#define RBA_REG_MSC1_ACCEN0_EN27_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN28 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN28_POS                                       RBA_REG_MSC_UL(28)
#define RBA_REG_MSC1_ACCEN0_EN28_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN29 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN29_POS                                       RBA_REG_MSC_UL(29)
#define RBA_REG_MSC1_ACCEN0_EN29_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN30 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN30_POS                                       RBA_REG_MSC_UL(30)
#define RBA_REG_MSC1_ACCEN0_EN30_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC1_ACCEN0_EN31 (RW) */
#define RBA_REG_MSC1_ACCEN0_EN31_POS                                       RBA_REG_MSC_UL(31)
#define RBA_REG_MSC1_ACCEN0_EN31_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_CLC_DISR (RW) */
#define RBA_REG_MSC2_CLC_DISR_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_CLC_DISR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_CLC_DISS (RH) */
#define RBA_REG_MSC2_CLC_DISS_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC2_CLC_DISS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_CLC_EDIS (RW) */
#define RBA_REG_MSC2_CLC_EDIS_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC2_CLC_EDIS_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ID_MODREV (R) */
#define RBA_REG_MSC2_ID_MODREV_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_ID_MODREV_LEN                                         RBA_REG_MSC_UL(8)

/* RBA_REG_MSC2_ID_MODTYPE (R) */
#define RBA_REG_MSC2_ID_MODTYPE_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_ID_MODTYPE_LEN                                        RBA_REG_MSC_UL(8)

/* RBA_REG_MSC2_ID_MODNUM (R) */
#define RBA_REG_MSC2_ID_MODNUM_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_ID_MODNUM_LEN                                         RBA_REG_MSC_UL(16)

/* RBA_REG_MSC2_FDR_STEP (RW) */
#define RBA_REG_MSC2_FDR_STEP_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_FDR_STEP_LEN                                          RBA_REG_MSC_UL(10)

/* RBA_REG_MSC2_FDR_DM (RW) */
#define RBA_REG_MSC2_FDR_DM_POS                                            RBA_REG_MSC_UL(14)
#define RBA_REG_MSC2_FDR_DM_LEN                                            RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_FDR_RESULT (RH) */
#define RBA_REG_MSC2_FDR_RESULT_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_FDR_RESULT_LEN                                        RBA_REG_MSC_UL(10)

/* RBA_REG_MSC2_FDR_ENHW (RW) */
#define RBA_REG_MSC2_FDR_ENHW_POS                                          RBA_REG_MSC_UL(30)
#define RBA_REG_MSC2_FDR_ENHW_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_FDR_DISCLK (RWH) */
#define RBA_REG_MSC2_FDR_DISCLK_POS                                        RBA_REG_MSC_UL(31)
#define RBA_REG_MSC2_FDR_DISCLK_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_USR_UFT (RW) */
#define RBA_REG_MSC2_USR_UFT_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_USR_UFT_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_USR_URR (RW) */
#define RBA_REG_MSC2_USR_URR_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC2_USR_URR_LEN                                           RBA_REG_MSC_UL(3)

/* RBA_REG_MSC2_USR_PCTR (RW) */
#define RBA_REG_MSC2_USR_PCTR_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC2_USR_PCTR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_USR_SRDC (RW) */
#define RBA_REG_MSC2_USR_SRDC_POS                                          RBA_REG_MSC_UL(5)
#define RBA_REG_MSC2_USR_SRDC_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_USR_UC (RH) */
#define RBA_REG_MSC2_USR_UC_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_USR_UC_LEN                                            RBA_REG_MSC_UL(5)

/* RBA_REG_MSC2_DSC_TM (RW) */
#define RBA_REG_MSC2_DSC_TM_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_DSC_TM_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSC_CP (RH) */
#define RBA_REG_MSC2_DSC_CP_POS                                            RBA_REG_MSC_UL(1)
#define RBA_REG_MSC2_DSC_CP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSC_DP (RH) */
#define RBA_REG_MSC2_DSC_DP_POS                                            RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_DSC_DP_LEN                                            RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSC_NDBL (RW) */
#define RBA_REG_MSC2_DSC_NDBL_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC2_DSC_NDBL_LEN                                          RBA_REG_MSC_UL(5)

/* RBA_REG_MSC2_DSC_NDBH (RW) */
#define RBA_REG_MSC2_DSC_NDBH_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_DSC_NDBH_LEN                                          RBA_REG_MSC_UL(5)

/* RBA_REG_MSC2_DSC_ENSELL (RW) */
#define RBA_REG_MSC2_DSC_ENSELL_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC2_DSC_ENSELL_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSC_ENSELH (RW) */
#define RBA_REG_MSC2_DSC_ENSELH_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC2_DSC_ENSELH_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSC_DSDIS (RH) */
#define RBA_REG_MSC2_DSC_DSDIS_POS                                         RBA_REG_MSC_UL(15)
#define RBA_REG_MSC2_DSC_DSDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSC_NBC (RW) */
#define RBA_REG_MSC2_DSC_NBC_POS                                           RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_DSC_NBC_LEN                                           RBA_REG_MSC_UL(6)

/* RBA_REG_MSC2_DSC_PPD (RW) */
#define RBA_REG_MSC2_DSC_PPD_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC2_DSC_PPD_LEN                                           RBA_REG_MSC_UL(5)

/* RBA_REG_MSC2_DSS_PFC (RH) */
#define RBA_REG_MSC2_DSS_PFC_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_DSS_PFC_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC2_DSS_NPTF (RW) */
#define RBA_REG_MSC2_DSS_NPTF_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_DSS_NPTF_LEN                                          RBA_REG_MSC_UL(4)

/* RBA_REG_MSC2_DSS_DC (RH) */
#define RBA_REG_MSC2_DSS_DC_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_DSS_DC_LEN                                            RBA_REG_MSC_UL(8)

/* RBA_REG_MSC2_DSS_DFA (RH) */
#define RBA_REG_MSC2_DSS_DFA_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC2_DSS_DFA_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSS_CFA (RH) */
#define RBA_REG_MSC2_DSS_CFA_POS                                           RBA_REG_MSC_UL(25)
#define RBA_REG_MSC2_DSS_CFA_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DD_DDL (RW) */
#define RBA_REG_MSC2_DD_DDL_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_DD_DDL_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC2_DD_DDH (RW) */
#define RBA_REG_MSC2_DD_DDH_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_DD_DDH_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC2_DC_DCL (RW) */
#define RBA_REG_MSC2_DC_DCL_POS                                            RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_DC_DCL_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC2_DC_DCH (RW) */
#define RBA_REG_MSC2_DC_DCH_POS                                            RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_DC_DCH_LEN                                            RBA_REG_MSC_UL(16)

/* RBA_REG_MSC2_DSDSL_SL0 (RW) */
#define RBA_REG_MSC2_DSDSL_SL0_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_DSDSL_SL0_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL1 (RW) */
#define RBA_REG_MSC2_DSDSL_SL1_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_DSDSL_SL1_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL2 (RW) */
#define RBA_REG_MSC2_DSDSL_SL2_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC2_DSDSL_SL2_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL3 (RW) */
#define RBA_REG_MSC2_DSDSL_SL3_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC2_DSDSL_SL3_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL4 (RW) */
#define RBA_REG_MSC2_DSDSL_SL4_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_DSDSL_SL4_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL5 (RW) */
#define RBA_REG_MSC2_DSDSL_SL5_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC2_DSDSL_SL5_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL6 (RW) */
#define RBA_REG_MSC2_DSDSL_SL6_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC2_DSDSL_SL6_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL7 (RW) */
#define RBA_REG_MSC2_DSDSL_SL7_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC2_DSDSL_SL7_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL8 (RW) */
#define RBA_REG_MSC2_DSDSL_SL8_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_DSDSL_SL8_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL9 (RW) */
#define RBA_REG_MSC2_DSDSL_SL9_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC2_DSDSL_SL9_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL10 (RW) */
#define RBA_REG_MSC2_DSDSL_SL10_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC2_DSDSL_SL10_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL11 (RW) */
#define RBA_REG_MSC2_DSDSL_SL11_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC2_DSDSL_SL11_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL12 (RW) */
#define RBA_REG_MSC2_DSDSL_SL12_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC2_DSDSL_SL12_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL13 (RW) */
#define RBA_REG_MSC2_DSDSL_SL13_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC2_DSDSL_SL13_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL14 (RW) */
#define RBA_REG_MSC2_DSDSL_SL14_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC2_DSDSL_SL14_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSL_SL15 (RW) */
#define RBA_REG_MSC2_DSDSL_SL15_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC2_DSDSL_SL15_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH0 (RW) */
#define RBA_REG_MSC2_DSDSH_SH0_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_DSDSH_SH0_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH1 (RW) */
#define RBA_REG_MSC2_DSDSH_SH1_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_DSDSH_SH1_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH2 (RW) */
#define RBA_REG_MSC2_DSDSH_SH2_POS                                         RBA_REG_MSC_UL(4)
#define RBA_REG_MSC2_DSDSH_SH2_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH3 (RW) */
#define RBA_REG_MSC2_DSDSH_SH3_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC2_DSDSH_SH3_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH4 (RW) */
#define RBA_REG_MSC2_DSDSH_SH4_POS                                         RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_DSDSH_SH4_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH5 (RW) */
#define RBA_REG_MSC2_DSDSH_SH5_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC2_DSDSH_SH5_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH6 (RW) */
#define RBA_REG_MSC2_DSDSH_SH6_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC2_DSDSH_SH6_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH7 (RW) */
#define RBA_REG_MSC2_DSDSH_SH7_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC2_DSDSH_SH7_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH8 (RW) */
#define RBA_REG_MSC2_DSDSH_SH8_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_DSDSH_SH8_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH9 (RW) */
#define RBA_REG_MSC2_DSDSH_SH9_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC2_DSDSH_SH9_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH10 (RW) */
#define RBA_REG_MSC2_DSDSH_SH10_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC2_DSDSH_SH10_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH11 (RW) */
#define RBA_REG_MSC2_DSDSH_SH11_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC2_DSDSH_SH11_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH12 (RW) */
#define RBA_REG_MSC2_DSDSH_SH12_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC2_DSDSH_SH12_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH13 (RW) */
#define RBA_REG_MSC2_DSDSH_SH13_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC2_DSDSH_SH13_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH14 (RW) */
#define RBA_REG_MSC2_DSDSH_SH14_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC2_DSDSH_SH14_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSH_SH15 (RW) */
#define RBA_REG_MSC2_DSDSH_SH15_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC2_DSDSH_SH15_LEN                                        RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_ESR_ENL0 (RW) */
#define RBA_REG_MSC2_ESR_ENL0_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_ESR_ENL0_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL1 (RW) */
#define RBA_REG_MSC2_ESR_ENL1_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC2_ESR_ENL1_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL2 (RW) */
#define RBA_REG_MSC2_ESR_ENL2_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_ESR_ENL2_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL3 (RW) */
#define RBA_REG_MSC2_ESR_ENL3_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC2_ESR_ENL3_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL4 (RW) */
#define RBA_REG_MSC2_ESR_ENL4_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC2_ESR_ENL4_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL5 (RW) */
#define RBA_REG_MSC2_ESR_ENL5_POS                                          RBA_REG_MSC_UL(5)
#define RBA_REG_MSC2_ESR_ENL5_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL6 (RW) */
#define RBA_REG_MSC2_ESR_ENL6_POS                                          RBA_REG_MSC_UL(6)
#define RBA_REG_MSC2_ESR_ENL6_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL7 (RW) */
#define RBA_REG_MSC2_ESR_ENL7_POS                                          RBA_REG_MSC_UL(7)
#define RBA_REG_MSC2_ESR_ENL7_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL8 (RW) */
#define RBA_REG_MSC2_ESR_ENL8_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_ESR_ENL8_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL9 (RW) */
#define RBA_REG_MSC2_ESR_ENL9_POS                                          RBA_REG_MSC_UL(9)
#define RBA_REG_MSC2_ESR_ENL9_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL10 (RW) */
#define RBA_REG_MSC2_ESR_ENL10_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC2_ESR_ENL10_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL11 (RW) */
#define RBA_REG_MSC2_ESR_ENL11_POS                                         RBA_REG_MSC_UL(11)
#define RBA_REG_MSC2_ESR_ENL11_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL12 (RW) */
#define RBA_REG_MSC2_ESR_ENL12_POS                                         RBA_REG_MSC_UL(12)
#define RBA_REG_MSC2_ESR_ENL12_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL13 (RW) */
#define RBA_REG_MSC2_ESR_ENL13_POS                                         RBA_REG_MSC_UL(13)
#define RBA_REG_MSC2_ESR_ENL13_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL14 (RW) */
#define RBA_REG_MSC2_ESR_ENL14_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC2_ESR_ENL14_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENL15 (RW) */
#define RBA_REG_MSC2_ESR_ENL15_POS                                         RBA_REG_MSC_UL(15)
#define RBA_REG_MSC2_ESR_ENL15_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH0 (RW) */
#define RBA_REG_MSC2_ESR_ENH0_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_ESR_ENH0_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH1 (RW) */
#define RBA_REG_MSC2_ESR_ENH1_POS                                          RBA_REG_MSC_UL(17)
#define RBA_REG_MSC2_ESR_ENH1_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH2 (RW) */
#define RBA_REG_MSC2_ESR_ENH2_POS                                          RBA_REG_MSC_UL(18)
#define RBA_REG_MSC2_ESR_ENH2_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH3 (RW) */
#define RBA_REG_MSC2_ESR_ENH3_POS                                          RBA_REG_MSC_UL(19)
#define RBA_REG_MSC2_ESR_ENH3_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH4 (RW) */
#define RBA_REG_MSC2_ESR_ENH4_POS                                          RBA_REG_MSC_UL(20)
#define RBA_REG_MSC2_ESR_ENH4_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH5 (RW) */
#define RBA_REG_MSC2_ESR_ENH5_POS                                          RBA_REG_MSC_UL(21)
#define RBA_REG_MSC2_ESR_ENH5_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH6 (RW) */
#define RBA_REG_MSC2_ESR_ENH6_POS                                          RBA_REG_MSC_UL(22)
#define RBA_REG_MSC2_ESR_ENH6_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH7 (RW) */
#define RBA_REG_MSC2_ESR_ENH7_POS                                          RBA_REG_MSC_UL(23)
#define RBA_REG_MSC2_ESR_ENH7_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH8 (RW) */
#define RBA_REG_MSC2_ESR_ENH8_POS                                          RBA_REG_MSC_UL(24)
#define RBA_REG_MSC2_ESR_ENH8_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH9 (RW) */
#define RBA_REG_MSC2_ESR_ENH9_POS                                          RBA_REG_MSC_UL(25)
#define RBA_REG_MSC2_ESR_ENH9_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH10 (RW) */
#define RBA_REG_MSC2_ESR_ENH10_POS                                         RBA_REG_MSC_UL(26)
#define RBA_REG_MSC2_ESR_ENH10_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH11 (RW) */
#define RBA_REG_MSC2_ESR_ENH11_POS                                         RBA_REG_MSC_UL(27)
#define RBA_REG_MSC2_ESR_ENH11_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH12 (RW) */
#define RBA_REG_MSC2_ESR_ENH12_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC2_ESR_ENH12_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH13 (RW) */
#define RBA_REG_MSC2_ESR_ENH13_POS                                         RBA_REG_MSC_UL(29)
#define RBA_REG_MSC2_ESR_ENH13_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH14 (RW) */
#define RBA_REG_MSC2_ESR_ENH14_POS                                         RBA_REG_MSC_UL(30)
#define RBA_REG_MSC2_ESR_ENH14_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESR_ENH15 (RW) */
#define RBA_REG_MSC2_ESR_ENH15_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC2_ESR_ENH15_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_UDx_DATA (RH) */
#define RBA_REG_MSC2_UDx_DATA_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_UDx_DATA_LEN                                          RBA_REG_MSC_UL(8)

/* RBA_REG_MSC2_UDx_V (RH) */
#define RBA_REG_MSC2_UDx_V_POS                                             RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_UDx_V_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_UDx_P (RH) */
#define RBA_REG_MSC2_UDx_P_POS                                             RBA_REG_MSC_UL(17)
#define RBA_REG_MSC2_UDx_P_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_UDx_C (W) */
#define RBA_REG_MSC2_UDx_C_POS                                             RBA_REG_MSC_UL(18)
#define RBA_REG_MSC2_UDx_C_LEN                                             RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_UDx_LABF (RH) */
#define RBA_REG_MSC2_UDx_LABF_POS                                          RBA_REG_MSC_UL(19)
#define RBA_REG_MSC2_UDx_LABF_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_UDx_IPF (RH) */
#define RBA_REG_MSC2_UDx_IPF_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC2_UDx_IPF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_UDx_PERR (RH) */
#define RBA_REG_MSC2_UDx_PERR_POS                                          RBA_REG_MSC_UL(22)
#define RBA_REG_MSC2_UDx_PERR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ICR_EDIP (RW) */
#define RBA_REG_MSC2_ICR_EDIP_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_ICR_EDIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_ICR_EDIE (RW) */
#define RBA_REG_MSC2_ICR_EDIE_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_ICR_EDIE_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_ICR_ECIP (RW) */
#define RBA_REG_MSC2_ICR_ECIP_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC2_ICR_ECIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_ICR_ECIE (RW) */
#define RBA_REG_MSC2_ICR_ECIE_POS                                          RBA_REG_MSC_UL(7)
#define RBA_REG_MSC2_ICR_ECIE_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ICR_TFIP (RW) */
#define RBA_REG_MSC2_ICR_TFIP_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_ICR_TFIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_ICR_TFIE (RW) */
#define RBA_REG_MSC2_ICR_TFIE_POS                                          RBA_REG_MSC_UL(11)
#define RBA_REG_MSC2_ICR_TFIE_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ICR_RDIP (RW) */
#define RBA_REG_MSC2_ICR_RDIP_POS                                          RBA_REG_MSC_UL(12)
#define RBA_REG_MSC2_ICR_RDIP_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_ICR_RDIE (RW) */
#define RBA_REG_MSC2_ICR_RDIE_POS                                          RBA_REG_MSC_UL(14)
#define RBA_REG_MSC2_ICR_RDIE_LEN                                          RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_ISR_DEDI (RH) */
#define RBA_REG_MSC2_ISR_DEDI_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_ISR_DEDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISR_DECI (RH) */
#define RBA_REG_MSC2_ISR_DECI_POS                                          RBA_REG_MSC_UL(1)
#define RBA_REG_MSC2_ISR_DECI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISR_DTFI (RH) */
#define RBA_REG_MSC2_ISR_DTFI_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_ISR_DTFI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISR_URDI (RH) */
#define RBA_REG_MSC2_ISR_URDI_POS                                          RBA_REG_MSC_UL(3)
#define RBA_REG_MSC2_ISR_URDI_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_CDEDI (W) */
#define RBA_REG_MSC2_ISC_CDEDI_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_ISC_CDEDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_CDECI (W) */
#define RBA_REG_MSC2_ISC_CDECI_POS                                         RBA_REG_MSC_UL(1)
#define RBA_REG_MSC2_ISC_CDECI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_CDTFI (W) */
#define RBA_REG_MSC2_ISC_CDTFI_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_ISC_CDTFI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_CURDI (W) */
#define RBA_REG_MSC2_ISC_CURDI_POS                                         RBA_REG_MSC_UL(3)
#define RBA_REG_MSC2_ISC_CURDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_CDP (W) */
#define RBA_REG_MSC2_ISC_CDP_POS                                           RBA_REG_MSC_UL(4)
#define RBA_REG_MSC2_ISC_CDP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_CCP (W) */
#define RBA_REG_MSC2_ISC_CCP_POS                                           RBA_REG_MSC_UL(5)
#define RBA_REG_MSC2_ISC_CCP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_CDDIS (W) */
#define RBA_REG_MSC2_ISC_CDDIS_POS                                         RBA_REG_MSC_UL(6)
#define RBA_REG_MSC2_ISC_CDDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_SDEDI (W) */
#define RBA_REG_MSC2_ISC_SDEDI_POS                                         RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_ISC_SDEDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_SDECI (W) */
#define RBA_REG_MSC2_ISC_SDECI_POS                                         RBA_REG_MSC_UL(17)
#define RBA_REG_MSC2_ISC_SDECI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_SDTFI (W) */
#define RBA_REG_MSC2_ISC_SDTFI_POS                                         RBA_REG_MSC_UL(18)
#define RBA_REG_MSC2_ISC_SDTFI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_SURDI (W) */
#define RBA_REG_MSC2_ISC_SURDI_POS                                         RBA_REG_MSC_UL(19)
#define RBA_REG_MSC2_ISC_SURDI_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_SDP (W) */
#define RBA_REG_MSC2_ISC_SDP_POS                                           RBA_REG_MSC_UL(20)
#define RBA_REG_MSC2_ISC_SDP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_SCP (W) */
#define RBA_REG_MSC2_ISC_SCP_POS                                           RBA_REG_MSC_UL(21)
#define RBA_REG_MSC2_ISC_SCP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ISC_SDDIS (W) */
#define RBA_REG_MSC2_ISC_SDDIS_POS                                         RBA_REG_MSC_UL(22)
#define RBA_REG_MSC2_ISC_SDDIS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_OCR_CLP (RW) */
#define RBA_REG_MSC2_OCR_CLP_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_OCR_CLP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_OCR_SLP (RW) */
#define RBA_REG_MSC2_OCR_SLP_POS                                           RBA_REG_MSC_UL(1)
#define RBA_REG_MSC2_OCR_SLP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_OCR_CSLP (RW) */
#define RBA_REG_MSC2_OCR_CSLP_POS                                          RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_OCR_CSLP_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_OCR_ILP (RW) */
#define RBA_REG_MSC2_OCR_ILP_POS                                           RBA_REG_MSC_UL(3)
#define RBA_REG_MSC2_OCR_ILP_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_OCR_CLKCTRL (RW) */
#define RBA_REG_MSC2_OCR_CLKCTRL_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_OCR_CLKCTRL_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_OCR_CSL (RW) */
#define RBA_REG_MSC2_OCR_CSL_POS                                           RBA_REG_MSC_UL(9)
#define RBA_REG_MSC2_OCR_CSL_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_OCR_CSH (RW) */
#define RBA_REG_MSC2_OCR_CSH_POS                                           RBA_REG_MSC_UL(11)
#define RBA_REG_MSC2_OCR_CSH_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_OCR_CSC (RW) */
#define RBA_REG_MSC2_OCR_CSC_POS                                           RBA_REG_MSC_UL(13)
#define RBA_REG_MSC2_OCR_CSC_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_OCR_SDISEL (RW) */
#define RBA_REG_MSC2_OCR_SDISEL_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_OCR_SDISEL_LEN                                        RBA_REG_MSC_UL(3)

/* RBA_REG_MSC2_DSCE_NDBHE (RW) */
#define RBA_REG_MSC2_DSCE_NDBHE_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_DSCE_NDBHE_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSCE_NDBLE (RW) */
#define RBA_REG_MSC2_DSCE_NDBLE_POS                                        RBA_REG_MSC_UL(1)
#define RBA_REG_MSC2_DSCE_NDBLE_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSCE_EXEN (RW) */
#define RBA_REG_MSC2_DSCE_EXEN_POS                                         RBA_REG_MSC_UL(14)
#define RBA_REG_MSC2_DSCE_EXEN_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSCE_CCF (RH) */
#define RBA_REG_MSC2_DSCE_CCF_POS                                          RBA_REG_MSC_UL(15)
#define RBA_REG_MSC2_DSCE_CCF_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSCE_INJENP0 (RW) */
#define RBA_REG_MSC2_DSCE_INJENP0_POS                                      RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_DSCE_INJENP0_LEN                                      RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSCE_INJPOSP0 (RW) */
#define RBA_REG_MSC2_DSCE_INJPOSP0_POS                                     RBA_REG_MSC_UL(17)
#define RBA_REG_MSC2_DSCE_INJPOSP0_LEN                                     RBA_REG_MSC_UL(6)

/* RBA_REG_MSC2_DSCE_INJENP1 (RW) */
#define RBA_REG_MSC2_DSCE_INJENP1_POS                                      RBA_REG_MSC_UL(24)
#define RBA_REG_MSC2_DSCE_INJENP1_LEN                                      RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DSCE_INJPOSP1 (RW) */
#define RBA_REG_MSC2_DSCE_INJPOSP1_POS                                     RBA_REG_MSC_UL(25)
#define RBA_REG_MSC2_DSCE_INJPOSP1_LEN                                     RBA_REG_MSC_UL(6)

/* RBA_REG_MSC2_DSCE_CDCM (RW) */
#define RBA_REG_MSC2_DSCE_CDCM_POS                                         RBA_REG_MSC_UL(31)
#define RBA_REG_MSC2_DSCE_CDCM_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_USCE_USTOPRE (RW) */
#define RBA_REG_MSC2_USCE_USTOPRE_POS                                      RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_USCE_USTOPRE_LEN                                      RBA_REG_MSC_UL(4)

/* RBA_REG_MSC2_USCE_USTOVAL (RW) */
#define RBA_REG_MSC2_USCE_USTOVAL_POS                                      RBA_REG_MSC_UL(4)
#define RBA_REG_MSC2_USCE_USTOVAL_LEN                                      RBA_REG_MSC_UL(4)

/* RBA_REG_MSC2_USCE_USTOEN (RW) */
#define RBA_REG_MSC2_USCE_USTOEN_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_USCE_USTOEN_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_USCE_USTF (RH) */
#define RBA_REG_MSC2_USCE_USTF_POS                                         RBA_REG_MSC_UL(9)
#define RBA_REG_MSC2_USCE_USTF_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_USCE_USTC (W) */
#define RBA_REG_MSC2_USCE_USTC_POS                                         RBA_REG_MSC_UL(10)
#define RBA_REG_MSC2_USCE_USTC_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_USCE_USTS (W) */
#define RBA_REG_MSC2_USCE_USTS_POS                                         RBA_REG_MSC_UL(11)
#define RBA_REG_MSC2_USCE_USTS_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_USCE_UTASR (RW) */
#define RBA_REG_MSC2_USCE_UTASR_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC2_USCE_UTASR_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_USCE_USTOIP (RW) */
#define RBA_REG_MSC2_USCE_USTOIP_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC2_USCE_USTOIP_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL16 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL16_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_DSDSLE_SL16_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL17 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL17_POS                                       RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_DSDSLE_SL17_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL18 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL18_POS                                       RBA_REG_MSC_UL(4)
#define RBA_REG_MSC2_DSDSLE_SL18_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL19 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL19_POS                                       RBA_REG_MSC_UL(6)
#define RBA_REG_MSC2_DSDSLE_SL19_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL20 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL20_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_DSDSLE_SL20_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL21 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL21_POS                                       RBA_REG_MSC_UL(10)
#define RBA_REG_MSC2_DSDSLE_SL21_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL22 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL22_POS                                       RBA_REG_MSC_UL(12)
#define RBA_REG_MSC2_DSDSLE_SL22_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL23 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL23_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC2_DSDSLE_SL23_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL24 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL24_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_DSDSLE_SL24_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL25 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL25_POS                                       RBA_REG_MSC_UL(18)
#define RBA_REG_MSC2_DSDSLE_SL25_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL26 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL26_POS                                       RBA_REG_MSC_UL(20)
#define RBA_REG_MSC2_DSDSLE_SL26_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL27 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL27_POS                                       RBA_REG_MSC_UL(22)
#define RBA_REG_MSC2_DSDSLE_SL27_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL28 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL28_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC2_DSDSLE_SL28_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL29 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL29_POS                                       RBA_REG_MSC_UL(26)
#define RBA_REG_MSC2_DSDSLE_SL29_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL30 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL30_POS                                       RBA_REG_MSC_UL(28)
#define RBA_REG_MSC2_DSDSLE_SL30_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSLE_SL31 (RW) */
#define RBA_REG_MSC2_DSDSLE_SL31_POS                                       RBA_REG_MSC_UL(30)
#define RBA_REG_MSC2_DSDSLE_SL31_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH16 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH16_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_DSDSHE_SH16_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH17 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH17_POS                                       RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_DSDSHE_SH17_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH18 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH18_POS                                       RBA_REG_MSC_UL(4)
#define RBA_REG_MSC2_DSDSHE_SH18_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH19 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH19_POS                                       RBA_REG_MSC_UL(6)
#define RBA_REG_MSC2_DSDSHE_SH19_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH20 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH20_POS                                       RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_DSDSHE_SH20_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH21 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH21_POS                                       RBA_REG_MSC_UL(10)
#define RBA_REG_MSC2_DSDSHE_SH21_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH22 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH22_POS                                       RBA_REG_MSC_UL(12)
#define RBA_REG_MSC2_DSDSHE_SH22_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH23 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH23_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC2_DSDSHE_SH23_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH24 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH24_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_DSDSHE_SH24_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH25 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH25_POS                                       RBA_REG_MSC_UL(18)
#define RBA_REG_MSC2_DSDSHE_SH25_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH26 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH26_POS                                       RBA_REG_MSC_UL(20)
#define RBA_REG_MSC2_DSDSHE_SH26_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH27 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH27_POS                                       RBA_REG_MSC_UL(22)
#define RBA_REG_MSC2_DSDSHE_SH27_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH28 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH28_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC2_DSDSHE_SH28_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH29 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH29_POS                                       RBA_REG_MSC_UL(26)
#define RBA_REG_MSC2_DSDSHE_SH29_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH30 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH30_POS                                       RBA_REG_MSC_UL(28)
#define RBA_REG_MSC2_DSDSHE_SH30_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSDSHE_SH31 (RW) */
#define RBA_REG_MSC2_DSDSHE_SH31_POS                                       RBA_REG_MSC_UL(30)
#define RBA_REG_MSC2_DSDSHE_SH31_LEN                                       RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_ESRE_ENL16 (RW) */
#define RBA_REG_MSC2_ESRE_ENL16_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_ESRE_ENL16_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL17 (RW) */
#define RBA_REG_MSC2_ESRE_ENL17_POS                                        RBA_REG_MSC_UL(1)
#define RBA_REG_MSC2_ESRE_ENL17_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL18 (RW) */
#define RBA_REG_MSC2_ESRE_ENL18_POS                                        RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_ESRE_ENL18_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL19 (RW) */
#define RBA_REG_MSC2_ESRE_ENL19_POS                                        RBA_REG_MSC_UL(3)
#define RBA_REG_MSC2_ESRE_ENL19_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL20 (RW) */
#define RBA_REG_MSC2_ESRE_ENL20_POS                                        RBA_REG_MSC_UL(4)
#define RBA_REG_MSC2_ESRE_ENL20_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL21 (RW) */
#define RBA_REG_MSC2_ESRE_ENL21_POS                                        RBA_REG_MSC_UL(5)
#define RBA_REG_MSC2_ESRE_ENL21_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL22 (RW) */
#define RBA_REG_MSC2_ESRE_ENL22_POS                                        RBA_REG_MSC_UL(6)
#define RBA_REG_MSC2_ESRE_ENL22_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL23 (RW) */
#define RBA_REG_MSC2_ESRE_ENL23_POS                                        RBA_REG_MSC_UL(7)
#define RBA_REG_MSC2_ESRE_ENL23_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL24 (RW) */
#define RBA_REG_MSC2_ESRE_ENL24_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_ESRE_ENL24_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL25 (RW) */
#define RBA_REG_MSC2_ESRE_ENL25_POS                                        RBA_REG_MSC_UL(9)
#define RBA_REG_MSC2_ESRE_ENL25_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL26 (RW) */
#define RBA_REG_MSC2_ESRE_ENL26_POS                                        RBA_REG_MSC_UL(10)
#define RBA_REG_MSC2_ESRE_ENL26_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL27 (RW) */
#define RBA_REG_MSC2_ESRE_ENL27_POS                                        RBA_REG_MSC_UL(11)
#define RBA_REG_MSC2_ESRE_ENL27_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL28 (RW) */
#define RBA_REG_MSC2_ESRE_ENL28_POS                                        RBA_REG_MSC_UL(12)
#define RBA_REG_MSC2_ESRE_ENL28_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL29 (RW) */
#define RBA_REG_MSC2_ESRE_ENL29_POS                                        RBA_REG_MSC_UL(13)
#define RBA_REG_MSC2_ESRE_ENL29_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL30 (RW) */
#define RBA_REG_MSC2_ESRE_ENL30_POS                                        RBA_REG_MSC_UL(14)
#define RBA_REG_MSC2_ESRE_ENL30_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENL31 (RW) */
#define RBA_REG_MSC2_ESRE_ENL31_POS                                        RBA_REG_MSC_UL(15)
#define RBA_REG_MSC2_ESRE_ENL31_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH16 (RW) */
#define RBA_REG_MSC2_ESRE_ENH16_POS                                        RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_ESRE_ENH16_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH17 (RW) */
#define RBA_REG_MSC2_ESRE_ENH17_POS                                        RBA_REG_MSC_UL(17)
#define RBA_REG_MSC2_ESRE_ENH17_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH18 (RW) */
#define RBA_REG_MSC2_ESRE_ENH18_POS                                        RBA_REG_MSC_UL(18)
#define RBA_REG_MSC2_ESRE_ENH18_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH19 (RW) */
#define RBA_REG_MSC2_ESRE_ENH19_POS                                        RBA_REG_MSC_UL(19)
#define RBA_REG_MSC2_ESRE_ENH19_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH20 (RW) */
#define RBA_REG_MSC2_ESRE_ENH20_POS                                        RBA_REG_MSC_UL(20)
#define RBA_REG_MSC2_ESRE_ENH20_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH21 (RW) */
#define RBA_REG_MSC2_ESRE_ENH21_POS                                        RBA_REG_MSC_UL(21)
#define RBA_REG_MSC2_ESRE_ENH21_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH22 (RW) */
#define RBA_REG_MSC2_ESRE_ENH22_POS                                        RBA_REG_MSC_UL(22)
#define RBA_REG_MSC2_ESRE_ENH22_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH23 (RW) */
#define RBA_REG_MSC2_ESRE_ENH23_POS                                        RBA_REG_MSC_UL(23)
#define RBA_REG_MSC2_ESRE_ENH23_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH24 (RW) */
#define RBA_REG_MSC2_ESRE_ENH24_POS                                        RBA_REG_MSC_UL(24)
#define RBA_REG_MSC2_ESRE_ENH24_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH25 (RW) */
#define RBA_REG_MSC2_ESRE_ENH25_POS                                        RBA_REG_MSC_UL(25)
#define RBA_REG_MSC2_ESRE_ENH25_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH26 (RW) */
#define RBA_REG_MSC2_ESRE_ENH26_POS                                        RBA_REG_MSC_UL(26)
#define RBA_REG_MSC2_ESRE_ENH26_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH27 (RW) */
#define RBA_REG_MSC2_ESRE_ENH27_POS                                        RBA_REG_MSC_UL(27)
#define RBA_REG_MSC2_ESRE_ENH27_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH28 (RW) */
#define RBA_REG_MSC2_ESRE_ENH28_POS                                        RBA_REG_MSC_UL(28)
#define RBA_REG_MSC2_ESRE_ENH28_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH29 (RW) */
#define RBA_REG_MSC2_ESRE_ENH29_POS                                        RBA_REG_MSC_UL(29)
#define RBA_REG_MSC2_ESRE_ENH29_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH30 (RW) */
#define RBA_REG_MSC2_ESRE_ENH30_POS                                        RBA_REG_MSC_UL(30)
#define RBA_REG_MSC2_ESRE_ENH30_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ESRE_ENH31 (RW) */
#define RBA_REG_MSC2_ESRE_ENH31_POS                                        RBA_REG_MSC_UL(31)
#define RBA_REG_MSC2_ESRE_ENH31_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_DDE_DDLE (RW) */
#define RBA_REG_MSC2_DDE_DDLE_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_DDE_DDLE_LEN                                          RBA_REG_MSC_UL(16)

/* RBA_REG_MSC2_DDE_DDHE (RW) */
#define RBA_REG_MSC2_DDE_DDHE_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_DDE_DDHE_LEN                                          RBA_REG_MSC_UL(16)

/* RBA_REG_MSC2_DDM_DDLM (W) */
#define RBA_REG_MSC2_DDM_DDLM_POS                                          RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_DDM_DDLM_LEN                                          RBA_REG_MSC_UL(16)

/* RBA_REG_MSC2_DDM_DDHM (W) */
#define RBA_REG_MSC2_DDM_DDHM_POS                                          RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_DDM_DDHM_LEN                                          RBA_REG_MSC_UL(16)

/* RBA_REG_MSC2_DSTE_PPDE (RW) */
#define RBA_REG_MSC2_DSTE_PPDE_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_DSTE_PPDE_LEN                                         RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_DSTE_PPCE (RW) */
#define RBA_REG_MSC2_DSTE_PPCE_POS                                         RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_DSTE_PPCE_LEN                                         RBA_REG_MSC_UL(6)

/* RBA_REG_MSC2_DSTE_NDD (RW) */
#define RBA_REG_MSC2_DSTE_NDD_POS                                          RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_DSTE_NDD_LEN                                          RBA_REG_MSC_UL(4)

/* RBA_REG_MSC2_ABC_LOW (RW) */
#define RBA_REG_MSC2_ABC_LOW_POS                                           RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_ABC_LOW_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC2_ABC_HIGH (RW) */
#define RBA_REG_MSC2_ABC_HIGH_POS                                          RBA_REG_MSC_UL(4)
#define RBA_REG_MSC2_ABC_HIGH_LEN                                          RBA_REG_MSC_UL(4)

/* RBA_REG_MSC2_ABC_OIP (RW) */
#define RBA_REG_MSC2_ABC_OIP_POS                                           RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_ABC_OIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_ABC_OASR (RW) */
#define RBA_REG_MSC2_ABC_OASR_POS                                          RBA_REG_MSC_UL(10)
#define RBA_REG_MSC2_ABC_OASR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ABC_OVF (R) */
#define RBA_REG_MSC2_ABC_OVF_POS                                           RBA_REG_MSC_UL(12)
#define RBA_REG_MSC2_ABC_OVF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ABC_OFM (W) */
#define RBA_REG_MSC2_ABC_OFM_POS                                           RBA_REG_MSC_UL(13)
#define RBA_REG_MSC2_ABC_OFM_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_ABC_OIE (RW) */
#define RBA_REG_MSC2_ABC_OIE_POS                                           RBA_REG_MSC_UL(15)
#define RBA_REG_MSC2_ABC_OIE_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ABC_NDA (RW) */
#define RBA_REG_MSC2_ABC_NDA_POS                                           RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_ABC_NDA_LEN                                           RBA_REG_MSC_UL(3)

/* RBA_REG_MSC2_ABC_UIP (RW) */
#define RBA_REG_MSC2_ABC_UIP_POS                                           RBA_REG_MSC_UL(19)
#define RBA_REG_MSC2_ABC_UIP_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_ABC_UASR (RW) */
#define RBA_REG_MSC2_ABC_UASR_POS                                          RBA_REG_MSC_UL(21)
#define RBA_REG_MSC2_ABC_UASR_LEN                                          RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ABC_UNF (R) */
#define RBA_REG_MSC2_ABC_UNF_POS                                           RBA_REG_MSC_UL(23)
#define RBA_REG_MSC2_ABC_UNF_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ABC_UFM (W) */
#define RBA_REG_MSC2_ABC_UFM_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC2_ABC_UFM_LEN                                           RBA_REG_MSC_UL(2)

/* RBA_REG_MSC2_ABC_UIE (RW) */
#define RBA_REG_MSC2_ABC_UIE_POS                                           RBA_REG_MSC_UL(26)
#define RBA_REG_MSC2_ABC_UIE_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ABC_CLKSEL (RW) */
#define RBA_REG_MSC2_ABC_CLKSEL_POS                                        RBA_REG_MSC_UL(27)
#define RBA_REG_MSC2_ABC_CLKSEL_LEN                                        RBA_REG_MSC_UL(3)

/* RBA_REG_MSC2_ABC_ABB (RW) */
#define RBA_REG_MSC2_ABC_ABB_POS                                           RBA_REG_MSC_UL(31)
#define RBA_REG_MSC2_ABC_ABB_LEN                                           RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_OCS_SUS (RW) */
#define RBA_REG_MSC2_OCS_SUS_POS                                           RBA_REG_MSC_UL(24)
#define RBA_REG_MSC2_OCS_SUS_LEN                                           RBA_REG_MSC_UL(4)

/* RBA_REG_MSC2_OCS_SUS_P (W) */
#define RBA_REG_MSC2_OCS_SUS_P_POS                                         RBA_REG_MSC_UL(28)
#define RBA_REG_MSC2_OCS_SUS_P_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_OCS_SUSSTA (RH) */
#define RBA_REG_MSC2_OCS_SUSSTA_POS                                        RBA_REG_MSC_UL(29)
#define RBA_REG_MSC2_OCS_SUSSTA_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_KRSTCLR_CLR (W) */
#define RBA_REG_MSC2_KRSTCLR_CLR_POS                                       RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_KRSTCLR_CLR_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_KRST1_RST (RWH) */
#define RBA_REG_MSC2_KRST1_RST_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_KRST1_RST_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_KRST0_RST (RWH) */
#define RBA_REG_MSC2_KRST0_RST_POS                                         RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_KRST0_RST_LEN                                         RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_KRST0_RSTSTAT (RH) */
#define RBA_REG_MSC2_KRST0_RSTSTAT_POS                                     RBA_REG_MSC_UL(1)
#define RBA_REG_MSC2_KRST0_RSTSTAT_LEN                                     RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN0 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN0_POS                                        RBA_REG_MSC_UL(0)
#define RBA_REG_MSC2_ACCEN0_EN0_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN1 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN1_POS                                        RBA_REG_MSC_UL(1)
#define RBA_REG_MSC2_ACCEN0_EN1_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN2 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN2_POS                                        RBA_REG_MSC_UL(2)
#define RBA_REG_MSC2_ACCEN0_EN2_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN3 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN3_POS                                        RBA_REG_MSC_UL(3)
#define RBA_REG_MSC2_ACCEN0_EN3_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN4 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN4_POS                                        RBA_REG_MSC_UL(4)
#define RBA_REG_MSC2_ACCEN0_EN4_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN5 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN5_POS                                        RBA_REG_MSC_UL(5)
#define RBA_REG_MSC2_ACCEN0_EN5_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN6 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN6_POS                                        RBA_REG_MSC_UL(6)
#define RBA_REG_MSC2_ACCEN0_EN6_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN7 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN7_POS                                        RBA_REG_MSC_UL(7)
#define RBA_REG_MSC2_ACCEN0_EN7_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN8 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN8_POS                                        RBA_REG_MSC_UL(8)
#define RBA_REG_MSC2_ACCEN0_EN8_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN9 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN9_POS                                        RBA_REG_MSC_UL(9)
#define RBA_REG_MSC2_ACCEN0_EN9_LEN                                        RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN10 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN10_POS                                       RBA_REG_MSC_UL(10)
#define RBA_REG_MSC2_ACCEN0_EN10_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN11 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN11_POS                                       RBA_REG_MSC_UL(11)
#define RBA_REG_MSC2_ACCEN0_EN11_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN12 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN12_POS                                       RBA_REG_MSC_UL(12)
#define RBA_REG_MSC2_ACCEN0_EN12_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN13 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN13_POS                                       RBA_REG_MSC_UL(13)
#define RBA_REG_MSC2_ACCEN0_EN13_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN14 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN14_POS                                       RBA_REG_MSC_UL(14)
#define RBA_REG_MSC2_ACCEN0_EN14_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN15 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN15_POS                                       RBA_REG_MSC_UL(15)
#define RBA_REG_MSC2_ACCEN0_EN15_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN16 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN16_POS                                       RBA_REG_MSC_UL(16)
#define RBA_REG_MSC2_ACCEN0_EN16_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN17 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN17_POS                                       RBA_REG_MSC_UL(17)
#define RBA_REG_MSC2_ACCEN0_EN17_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN18 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN18_POS                                       RBA_REG_MSC_UL(18)
#define RBA_REG_MSC2_ACCEN0_EN18_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN19 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN19_POS                                       RBA_REG_MSC_UL(19)
#define RBA_REG_MSC2_ACCEN0_EN19_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN20 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN20_POS                                       RBA_REG_MSC_UL(20)
#define RBA_REG_MSC2_ACCEN0_EN20_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN21 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN21_POS                                       RBA_REG_MSC_UL(21)
#define RBA_REG_MSC2_ACCEN0_EN21_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN22 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN22_POS                                       RBA_REG_MSC_UL(22)
#define RBA_REG_MSC2_ACCEN0_EN22_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN23 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN23_POS                                       RBA_REG_MSC_UL(23)
#define RBA_REG_MSC2_ACCEN0_EN23_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN24 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN24_POS                                       RBA_REG_MSC_UL(24)
#define RBA_REG_MSC2_ACCEN0_EN24_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN25 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN25_POS                                       RBA_REG_MSC_UL(25)
#define RBA_REG_MSC2_ACCEN0_EN25_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN26 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN26_POS                                       RBA_REG_MSC_UL(26)
#define RBA_REG_MSC2_ACCEN0_EN26_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN27 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN27_POS                                       RBA_REG_MSC_UL(27)
#define RBA_REG_MSC2_ACCEN0_EN27_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN28 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN28_POS                                       RBA_REG_MSC_UL(28)
#define RBA_REG_MSC2_ACCEN0_EN28_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN29 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN29_POS                                       RBA_REG_MSC_UL(29)
#define RBA_REG_MSC2_ACCEN0_EN29_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN30 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN30_POS                                       RBA_REG_MSC_UL(30)
#define RBA_REG_MSC2_ACCEN0_EN30_LEN                                       RBA_REG_MSC_UL(1)

/* RBA_REG_MSC2_ACCEN0_EN31 (RW) */
#define RBA_REG_MSC2_ACCEN0_EN31_POS                                       RBA_REG_MSC_UL(31)
#define RBA_REG_MSC2_ACCEN0_EN31_LEN                                       RBA_REG_MSC_UL(1)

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
