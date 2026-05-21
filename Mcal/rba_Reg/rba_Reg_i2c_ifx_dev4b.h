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

 #ifndef RBA_I2C_IFX_DEV4B_H
 #define RBA_I2C_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_I2C_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module I2C on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC1;                                            //[0xF00E0000] : Clock Control 1 Register
    volatile uint32 RESERVED0[1];                                    //[0xF00E0004...0xF00E0007] : reserved space
    volatile uint32 ID;                                              //[0xF00E0008] : Module Identification Register
    volatile uint32 RESERVED1[1];                                    //[0xF00E000C...0xF00E000F] : reserved space
    volatile uint32 RUNCTRL;                                         //[0xF00E0010] : RUN Control Register
    volatile uint32 ENDDCTRL;                                        //[0xF00E0014] : End Data Control Register
    volatile uint32 FDIVCFG;                                         //[0xF00E0018] : Fractional Divider Configuration Register
    volatile uint32 FDIVHIGHCFG;                                     //[0xF00E001C] : Fractional Divider High-speed Mode Configuration Register
    volatile uint32 ADDRCFG;                                         //[0xF00E0020] : Address Configuration Register
    volatile uint32 BUSSTAT;                                         //[0xF00E0024] : Bus Status Register
    volatile uint32 FIFOCFG;                                         //[0xF00E0028] : FIFO Configuration Register
    volatile uint32 MRPSCTRL;                                        //[0xF00E002C] : Maximum Received Packet Size Control Register
    volatile uint32 RPSSTAT;                                         //[0xF00E0030] : Received Packet Size Status Register
    volatile uint32 TPSCTRL;                                         //[0xF00E0034] : Transmit Packet Size Control Register
    volatile uint32 FFSSTAT;                                         //[0xF00E0038] : Filled FIFO Stages Status Register
    volatile uint32 RESERVED2[1];                                    //[0xF00E003C...0xF00E003F] : reserved space
    volatile uint32 TIMCFG;                                          //[0xF00E0040] : Timing Configuration Register
    volatile uint32 RESERVED3[7];                                    //[0xF00E0044...0xF00E005F] : reserved space
    volatile uint32 ERRIRQSM;                                        //[0xF00E0060] : Error Interrupt Request Source Mask Register
    volatile uint32 ERRIRQSS;                                        //[0xF00E0064] : Error Interrupt Request Source Status Register
    volatile uint32 ERRIRQSC;                                        //[0xF00E0068] : Error Interrupt Request Source Clear Register
    volatile uint32 RESERVED4[1];                                    //[0xF00E006C...0xF00E006F] : reserved space
    volatile uint32 PIRQSM;                                          //[0xF00E0070] : Protocol Interrupt Request Source Mask Register
    volatile uint32 PIRQSS;                                          //[0xF00E0074] : Protocol Interrupt Request Source Status Register
    volatile uint32 PIRQSC;                                          //[0xF00E0078] : Protocol Interrupt Request Source Clear Register
    volatile uint32 RESERVED5[1];                                    //[0xF00E007C...0xF00E007F] : reserved space
    volatile uint32 RIS;                                             //[0xF00E0080] : Raw Interrupt Status Register
    volatile uint32 IMSC;                                            //[0xF00E0084] : Interrupt Mask Control Register
    volatile uint32 MIS;                                             //[0xF00E0088] : Masked Interrupt Status Register
    volatile uint32 ICR;                                             //[0xF00E008C] : Interrupt Clear Register
    volatile uint32 ISR;                                             //[0xF00E0090] : Interrupt Set Register
    volatile uint32 RESERVED6[8155];                                 //[0xF00E0094...0xF00E7FFF] : reserved space
    volatile uint32 TXD;                                             //[0xF00E8000] : Transmission Data Register
    volatile uint32 RESERVED7[4095];                                 //[0xF00E8004...0xF00EBFFF] : reserved space
    volatile uint32 RXD;                                             //[0xF00EC000] : Reception Data Register
    volatile uint32 RESERVED8[4095];                                 //[0xF00EC004...0xF00EFFFF] : reserved space
    volatile uint32 CLC;                                             //[0xF00F0000] : Clock Control Register
    volatile uint32 MODID;                                           //[0xF00F0004] : Module Identification Register
    volatile uint32 GPCTL;                                           //[0xF00F0008] : General Purpose Control Register
    volatile uint32 ACCEN0;                                          //[0xF00F000C] : Access Enable Register 0
    volatile uint32 ACCEN1;                                          //[0xF00F0010] : Access Enable Register 1
    volatile uint32 KRST0;                                           //[0xF00F0014] : Kernel Reset Register 0
    volatile uint32 KRST1;                                           //[0xF00F0018] : Kernel Reset Register 1
    volatile uint32 KRSTCLR;                                         //[0xF00F001C] : Kernel Reset Status Clear Register
} rba_Reg_I2C_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_I2C_tst I2C0             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_I2C_tst I2C1             RBA_REG_ATTR_MEM_BSS_SECTION;
extern rba_Reg_I2C_tst I2C[2]           RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_I2C_CLC1_DISR (RW) */
#define RBA_REG_I2C_CLC1_DISR_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_CLC1_DISR_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_CLC1_DISS (RH) */
#define RBA_REG_I2C_CLC1_DISS_POS                                          RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_CLC1_DISS_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_CLC1_SPEN (RW) */
#define RBA_REG_I2C_CLC1_SPEN_POS                                          RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_CLC1_SPEN_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_CLC1_EDIS (RW) */
#define RBA_REG_I2C_CLC1_EDIS_POS                                          RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_CLC1_EDIS_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_CLC1_SBWE (W) */
#define RBA_REG_I2C_CLC1_SBWE_POS                                          RBA_REG_I2C_UL(4)
#define RBA_REG_I2C_CLC1_SBWE_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_CLC1_FSOE (RW) */
#define RBA_REG_I2C_CLC1_FSOE_POS                                          RBA_REG_I2C_UL(5)
#define RBA_REG_I2C_CLC1_FSOE_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_CLC1_RMC (RWH) */
#define RBA_REG_I2C_CLC1_RMC_POS                                           RBA_REG_I2C_UL(8)
#define RBA_REG_I2C_CLC1_RMC_LEN                                           RBA_REG_I2C_UL(8)

/* RBA_REG_I2C_ID_MOD_REV (R) */
#define RBA_REG_I2C_ID_MODREV_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_ID_MODREV_LEN                                          RBA_REG_I2C_UL(8)

/* RBA_REG_I2C_ID_MOD_NUMBER (R) */
#define RBA_REG_I2C_ID_MODNUMBER_POS                                       RBA_REG_I2C_UL(8)
#define RBA_REG_I2C_ID_MODNUMBER_LEN                                       RBA_REG_I2C_UL(8)

/* RBA_REG_I2C_RUNCTRL_RUN (RW) */
#define RBA_REG_I2C_RUNCTRL_RUN_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_RUNCTRL_RUN_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ENDDCTRL_SETRSC (W) */
#define RBA_REG_I2C_ENDDCTRL_SETRSC_POS                                    RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_ENDDCTRL_SETRSC_LEN                                    RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ENDDCTRL_SETEND (W) */
#define RBA_REG_I2C_ENDDCTRL_SETEND_POS                                    RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_ENDDCTRL_SETEND_LEN                                    RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_FDIVCFG_DEC (RW) */
#define RBA_REG_I2C_FDIVCFG_DEC_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_FDIVCFG_DEC_LEN                                        RBA_REG_I2C_UL(11)

/* RBA_REG_I2C_FDIVCFG_INC (RW) */
#define RBA_REG_I2C_FDIVCFG_INC_POS                                        RBA_REG_I2C_UL(16)
#define RBA_REG_I2C_FDIVCFG_INC_LEN                                        RBA_REG_I2C_UL(8)

/* RBA_REG_I2C_FDIVHIGHCFG_DEC (RW) */
#define RBA_REG_I2C_FDIVHIGHCFG_DEC_POS                                    RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_FDIVHIGHCFG_DEC_LEN                                    RBA_REG_I2C_UL(11)

/* RBA_REG_I2C_FDIVHIGHCFG_INC (RW) */
#define RBA_REG_I2C_FDIVHIGHCFG_INC_POS                                    RBA_REG_I2C_UL(16)
#define RBA_REG_I2C_FDIVHIGHCFG_INC_LEN                                    RBA_REG_I2C_UL(8)

/* RBA_REG_I2C_ADDRCFG_ADR (RW) */
#define RBA_REG_I2C_ADDRCFG_ADR_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_ADDRCFG_ADR_LEN                                        RBA_REG_I2C_UL(10)

/* RBA_REG_I2C_ADDRCFG_TBAM (RW) */
#define RBA_REG_I2C_ADDRCFG_TBAM_POS                                       RBA_REG_I2C_UL(16)
#define RBA_REG_I2C_ADDRCFG_TBAM_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ADDRCFG_GCE (RW) */
#define RBA_REG_I2C_ADDRCFG_GCE_POS                                        RBA_REG_I2C_UL(17)
#define RBA_REG_I2C_ADDRCFG_GCE_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ADDRCFG_MCE (RW) */
#define RBA_REG_I2C_ADDRCFG_MCE_POS                                        RBA_REG_I2C_UL(18)
#define RBA_REG_I2C_ADDRCFG_MCE_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ADDRCFG_MNS (RW) */
#define RBA_REG_I2C_ADDRCFG_MNS_POS                                        RBA_REG_I2C_UL(19)
#define RBA_REG_I2C_ADDRCFG_MNS_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ADDRCFG_SONA (RW) */
#define RBA_REG_I2C_ADDRCFG_SONA_POS                                       RBA_REG_I2C_UL(20)
#define RBA_REG_I2C_ADDRCFG_SONA_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ADDRCFG_SOPE (RW) */
#define RBA_REG_I2C_ADDRCFG_SOPE_POS                                       RBA_REG_I2C_UL(21)
#define RBA_REG_I2C_ADDRCFG_SOPE_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_BUSSTAT_BS (RH) */
#define RBA_REG_I2C_BUSSTAT_BS_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_BUSSTAT_BS_LEN                                         RBA_REG_I2C_UL(2)

/* RBA_REG_I2C_BUSSTAT_RNW (RH) */
#define RBA_REG_I2C_BUSSTAT_RNW_POS                                        RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_BUSSTAT_RNW_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_FIFOCFG_RXBS (RW) */
#define RBA_REG_I2C_FIFOCFG_RXBS_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_FIFOCFG_RXBS_LEN                                       RBA_REG_I2C_UL(2)

/* RBA_REG_I2C_FIFOCFG_TXBS (RW) */
#define RBA_REG_I2C_FIFOCFG_TXBS_POS                                       RBA_REG_I2C_UL(4)
#define RBA_REG_I2C_FIFOCFG_TXBS_LEN                                       RBA_REG_I2C_UL(2)

/* RBA_REG_I2C_FIFOCFG_RXFA (RW) */
#define RBA_REG_I2C_FIFOCFG_RXFA_POS                                       RBA_REG_I2C_UL(8)
#define RBA_REG_I2C_FIFOCFG_RXFA_LEN                                       RBA_REG_I2C_UL(2)

/* RBA_REG_I2C_FIFOCFG_TXFA (RW) */
#define RBA_REG_I2C_FIFOCFG_TXFA_POS                                       RBA_REG_I2C_UL(12)
#define RBA_REG_I2C_FIFOCFG_TXFA_LEN                                       RBA_REG_I2C_UL(2)

/* RBA_REG_I2C_FIFOCFG_RXFC (RW) */
#define RBA_REG_I2C_FIFOCFG_RXFC_POS                                       RBA_REG_I2C_UL(16)
#define RBA_REG_I2C_FIFOCFG_RXFC_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_FIFOCFG_TXFC (RW) */
#define RBA_REG_I2C_FIFOCFG_TXFC_POS                                       RBA_REG_I2C_UL(17)
#define RBA_REG_I2C_FIFOCFG_TXFC_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_MRPSCTRL_MRPS (RWH) */
#define RBA_REG_I2C_MRPSCTRL_MRPS_POS                                      RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_MRPSCTRL_MRPS_LEN                                      RBA_REG_I2C_UL(14)

/* RBA_REG_I2C_RPSSTAT_RPS (RH) */
#define RBA_REG_I2C_RPSSTAT_RPS_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_RPSSTAT_RPS_LEN                                        RBA_REG_I2C_UL(14)

/* RBA_REG_I2C_TPSCTRL_TPS (RWH) */
#define RBA_REG_I2C_TPSCTRL_TPS_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_TPSCTRL_TPS_LEN                                        RBA_REG_I2C_UL(14)

/* RBA_REG_I2C_FFSSTAT_FFS (RH) */
#define RBA_REG_I2C_FFSSTAT_FFS_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_FFSSTAT_FFS_LEN                                        RBA_REG_I2C_UL(6)

/* RBA_REG_I2C_TIMCFG_SDA_DEL_HD_DAT (RW) */
#define RBA_REG_I2C_TIMCFG_SDA_DEL_HD_DAT_POS                              RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_TIMCFG_SDA_DEL_HD_DAT_LEN                              RBA_REG_I2C_UL(6)

/* RBA_REG_I2C_TIMCFG_HS_SDA_DEL_HD_DAT (RW) */
#define RBA_REG_I2C_TIMCFG_HS_SDA_DEL_HD_DAT_POS                           RBA_REG_I2C_UL(6)
#define RBA_REG_I2C_TIMCFG_HS_SDA_DEL_HD_DAT_LEN                           RBA_REG_I2C_UL(3)

/* RBA_REG_I2C_TIMCFG_SCL_DEL_HD_STA (RW) */
#define RBA_REG_I2C_TIMCFG_SCL_DEL_HD_STA_POS                              RBA_REG_I2C_UL(9)
#define RBA_REG_I2C_TIMCFG_SCL_DEL_HD_STA_LEN                              RBA_REG_I2C_UL(3)

/* RBA_REG_I2C_TIMCFG_EN_SCL_LOW_LEN (RW) */
#define RBA_REG_I2C_TIMCFG_EN_SCL_LOW_LEN_POS                              RBA_REG_I2C_UL(14)
#define RBA_REG_I2C_TIMCFG_EN_SCL_LOW_LEN_LEN                              RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_TIMCFG_FS_SCL_LOW (RW) */
#define RBA_REG_I2C_TIMCFG_FS_SCL_LOW_POS                                  RBA_REG_I2C_UL(15)
#define RBA_REG_I2C_TIMCFG_FS_SCL_LOW_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_TIMCFG_HS_SDA_DEL (RW) */
#define RBA_REG_I2C_TIMCFG_HS_SDA_DEL_POS                                  RBA_REG_I2C_UL(16)
#define RBA_REG_I2C_TIMCFG_HS_SDA_DEL_LEN                                  RBA_REG_I2C_UL(3)

/* RBA_REG_I2C_TIMCFG_SCL_LOW_LEN (RW) */
#define RBA_REG_I2C_TIMCFG_SCL_LOW_LEN_POS                                 RBA_REG_I2C_UL(24)
#define RBA_REG_I2C_TIMCFG_SCL_LOW_LEN_LEN                                 RBA_REG_I2C_UL(8)

/* RBA_REG_I2C_ERRIRQSM_RXF_UFL (RW) */
#define RBA_REG_I2C_ERRIRQSM_RXF_UFL_POS                                   RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_ERRIRQSM_RXF_UFL_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ERRIRQSM_RXF_OFL (RW) */
#define RBA_REG_I2C_ERRIRQSM_RXF_OFL_POS                                   RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_ERRIRQSM_RXF_OFL_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ERRIRQSM_TXF_UFL (RW) */
#define RBA_REG_I2C_ERRIRQSM_TXF_UFL_POS                                   RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_ERRIRQSM_TXF_UFL_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ERRIRQSM_TXF_OFL (RW) */
#define RBA_REG_I2C_ERRIRQSM_TXF_OFL_POS                                   RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_ERRIRQSM_TXF_OFL_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ERRIRQSS_RXF_UFL (RH) */
#define RBA_REG_I2C_ERRIRQSS_RXF_UFL_POS                                   RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_ERRIRQSS_RXF_UFL_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ERRIRQSS_RXF_OFL (RH) */
#define RBA_REG_I2C_ERRIRQSS_RXF_OFL_POS                                   RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_ERRIRQSS_RXF_OFL_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ERRIRQSS_TXF_UFL (RH) */
#define RBA_REG_I2C_ERRIRQSS_TXF_UFL_POS                                   RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_ERRIRQSS_TXF_UFL_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ERRIRQSS_TXF_OFL (RH) */
#define RBA_REG_I2C_ERRIRQSS_TXF_OFL_POS                                   RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_ERRIRQSS_TXF_OFL_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ERRIRQSC_RXF_UFL (W) */
#define RBA_REG_I2C_ERRIRQSC_RXF_UFL_POS                                   RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_ERRIRQSC_RXF_UFL_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ERRIRQSC_RXF_OFL (W) */
#define RBA_REG_I2C_ERRIRQSC_RXF_OFL_POS                                   RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_ERRIRQSC_RXF_OFL_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ERRIRQSC_TXF_UFL (W) */
#define RBA_REG_I2C_ERRIRQSC_TXF_UFL_POS                                   RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_ERRIRQSC_TXF_UFL_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ERRIRQSC_TXF_OFL (W) */
#define RBA_REG_I2C_ERRIRQSC_TXF_OFL_POS                                   RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_ERRIRQSC_TXF_OFL_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSM_AM (RW) */
#define RBA_REG_I2C_PIRQSM_AM_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_PIRQSM_AM_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSM_GC (RW) */
#define RBA_REG_I2C_PIRQSM_GC_POS                                          RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_PIRQSM_GC_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSM_MC (RW) */
#define RBA_REG_I2C_PIRQSM_MC_POS                                          RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_PIRQSM_MC_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSM_AL (RW) */
#define RBA_REG_I2C_PIRQSM_AL_POS                                          RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_PIRQSM_AL_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSM_NACK (RW) */
#define RBA_REG_I2C_PIRQSM_NACK_POS                                        RBA_REG_I2C_UL(4)
#define RBA_REG_I2C_PIRQSM_NACK_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSM_TX_END (RW) */
#define RBA_REG_I2C_PIRQSM_TX_END_POS                                      RBA_REG_I2C_UL(5)
#define RBA_REG_I2C_PIRQSM_TX_END_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSM_RX (RW) */
#define RBA_REG_I2C_PIRQSM_RX_POS                                          RBA_REG_I2C_UL(6)
#define RBA_REG_I2C_PIRQSM_RX_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSS_AM (RH) */
#define RBA_REG_I2C_PIRQSS_AM_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_PIRQSS_AM_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSS_GC (RH) */
#define RBA_REG_I2C_PIRQSS_GC_POS                                          RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_PIRQSS_GC_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSS_MC (RH) */
#define RBA_REG_I2C_PIRQSS_MC_POS                                          RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_PIRQSS_MC_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSS_AL (RH) */
#define RBA_REG_I2C_PIRQSS_AL_POS                                          RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_PIRQSS_AL_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSS_NACK (RH) */
#define RBA_REG_I2C_PIRQSS_NACK_POS                                        RBA_REG_I2C_UL(4)
#define RBA_REG_I2C_PIRQSS_NACK_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSS_TX_END (RH) */
#define RBA_REG_I2C_PIRQSS_TX_END_POS                                      RBA_REG_I2C_UL(5)
#define RBA_REG_I2C_PIRQSS_TX_END_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSS_RX (RH) */
#define RBA_REG_I2C_PIRQSS_RX_POS                                          RBA_REG_I2C_UL(6)
#define RBA_REG_I2C_PIRQSS_RX_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSC_AM (W) */
#define RBA_REG_I2C_PIRQSC_AM_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_PIRQSC_AM_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSC_GC (W) */
#define RBA_REG_I2C_PIRQSC_GC_POS                                          RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_PIRQSC_GC_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSC_MC (W) */
#define RBA_REG_I2C_PIRQSC_MC_POS                                          RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_PIRQSC_MC_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSC_AL (W) */
#define RBA_REG_I2C_PIRQSC_AL_POS                                          RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_PIRQSC_AL_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSC_NACK (W) */
#define RBA_REG_I2C_PIRQSC_NACK_POS                                        RBA_REG_I2C_UL(4)
#define RBA_REG_I2C_PIRQSC_NACK_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSC_TX_END (W) */
#define RBA_REG_I2C_PIRQSC_TX_END_POS                                      RBA_REG_I2C_UL(5)
#define RBA_REG_I2C_PIRQSC_TX_END_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_PIRQSC_RX (W) */
#define RBA_REG_I2C_PIRQSC_RX_POS                                          RBA_REG_I2C_UL(6)
#define RBA_REG_I2C_PIRQSC_RX_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_RIS_LSREQ_INT (RH) */
#define RBA_REG_I2C_RIS_LSREQ_INT_POS                                      RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_RIS_LSREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_RIS_SREQ_INT (RH) */
#define RBA_REG_I2C_RIS_SREQ_INT_POS                                       RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_RIS_SREQ_INT_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_RIS_LBREQ_INT (RH) */
#define RBA_REG_I2C_RIS_LBREQ_INT_POS                                      RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_RIS_LBREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_RIS_BREQ_INT (RH) */
#define RBA_REG_I2C_RIS_BREQ_INT_POS                                       RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_RIS_BREQ_INT_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_RIS_I2C_ERR_INT (RH) */
#define RBA_REG_I2C_RIS_I2C_ERR_INT_POS                                    RBA_REG_I2C_UL(4)
#define RBA_REG_I2C_RIS_I2C_ERR_INT_LEN                                    RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_RIS_I2C_P_INT (RH) */
#define RBA_REG_I2C_RIS_I2C_P_INT_POS                                      RBA_REG_I2C_UL(5)
#define RBA_REG_I2C_RIS_I2C_P_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IMSC_LSREQ_INT (RW) */
#define RBA_REG_I2C_IMSC_LSREQ_INT_POS                                     RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_IMSC_LSREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IMSC_SREQ_INT (RW) */
#define RBA_REG_I2C_IMSC_SREQ_INT_POS                                      RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_IMSC_SREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IMSC_LBREQ_INT (RW) */
#define RBA_REG_I2C_IMSC_LBREQ_INT_POS                                     RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_IMSC_LBREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IMSC_BREQ_INT (RW) */
#define RBA_REG_I2C_IMSC_BREQ_INT_POS                                      RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_IMSC_BREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IMSC_I2C_ERR_INT (RW) */
#define RBA_REG_I2C_IMSC_I2C_ERR_INT_POS                                   RBA_REG_I2C_UL(4)
#define RBA_REG_I2C_IMSC_I2C_ERR_INT_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_IMSC_I2C_P_INT (RW) */
#define RBA_REG_I2C_IMSC_I2C_P_INT_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C_IMSC_I2C_P_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_MIS_LSREQ_INT (RH) */
#define RBA_REG_I2C_MIS_LSREQ_INT_POS                                      RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_MIS_LSREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_MIS_SREQ_INT (RH) */
#define RBA_REG_I2C_MIS_SREQ_INT_POS                                       RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_MIS_SREQ_INT_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_MIS_LBREQ_INT (RH) */
#define RBA_REG_I2C_MIS_LBREQ_INT_POS                                      RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_MIS_LBREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_MIS_BREQ_INT (RH) */
#define RBA_REG_I2C_MIS_BREQ_INT_POS                                       RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_MIS_BREQ_INT_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_MIS_I2C_ERR_INT (RH) */
#define RBA_REG_I2C_MIS_I2C_ERR_INT_POS                                    RBA_REG_I2C_UL(4)
#define RBA_REG_I2C_MIS_I2C_ERR_INT_LEN                                    RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_MIS_I2C_P_INT (RH) */
#define RBA_REG_I2C_MIS_I2C_P_INT_POS                                      RBA_REG_I2C_UL(5)
#define RBA_REG_I2C_MIS_I2C_P_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ICR_LSREQ_INT (W) */
#define RBA_REG_I2C_ICR_LSREQ_INT_POS                                      RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_ICR_LSREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ICR_SREQ_INT (W) */
#define RBA_REG_I2C_ICR_SREQ_INT_POS                                       RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_ICR_SREQ_INT_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ICR_LBREQ_INT (W) */
#define RBA_REG_I2C_ICR_LBREQ_INT_POS                                      RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_ICR_LBREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ICR_BREQ_INT (W) */
#define RBA_REG_I2C_ICR_BREQ_INT_POS                                       RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_ICR_BREQ_INT_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ISR_LSREQ_INT (W) */
#define RBA_REG_I2C_ISR_LSREQ_INT_POS                                      RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_ISR_LSREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ISR_SREQ_INT (W) */
#define RBA_REG_I2C_ISR_SREQ_INT_POS                                       RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_ISR_SREQ_INT_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ISR_LBREQ_INT (W) */
#define RBA_REG_I2C_ISR_LBREQ_INT_POS                                      RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_ISR_LBREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ISR_BREQ_INT (W) */
#define RBA_REG_I2C_ISR_BREQ_INT_POS                                       RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_ISR_BREQ_INT_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ISR_I2C_ERR_INT (W) */
#define RBA_REG_I2C_ISR_I2C_ERR_INT_POS                                    RBA_REG_I2C_UL(4)
#define RBA_REG_I2C_ISR_I2C_ERR_INT_LEN                                    RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ISR_I2C_P_INT (W) */
#define RBA_REG_I2C_ISR_I2C_P_INT_POS                                      RBA_REG_I2C_UL(5)
#define RBA_REG_I2C_ISR_I2C_P_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_TXD_TXD (RW) */
#define RBA_REG_I2C_TXD_TXD_POS                                            RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_TXD_TXD_LEN                                            RBA_REG_I2C_UL(32)

/* RBA_REG_I2C_RXD_RXD (RH) */
#define RBA_REG_I2C_RXD_RXD_POS                                            RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_RXD_RXD_LEN                                            RBA_REG_I2C_UL(32)

/* RBA_REG_I2C_CLC_DISR (RW) */
#define RBA_REG_I2C_CLC_DISR_POS                                           RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_CLC_DISR_LEN                                           RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_CLC_DISS (RH) */
#define RBA_REG_I2C_CLC_DISS_POS                                           RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_CLC_DISS_LEN                                           RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_MODID_MOD_REV (R) */
#define RBA_REG_I2C_MODID_MODREV_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_MODID_MODREV_LEN                                       RBA_REG_I2C_UL(8)

/* RBA_REG_I2C_MODID_MOD_TYPE (R) */
#define RBA_REG_I2C_MODID_MODTYPE_POS                                      RBA_REG_I2C_UL(8)
#define RBA_REG_I2C_MODID_MODTYPE_LEN                                      RBA_REG_I2C_UL(8)

/* RBA_REG_I2C_MODID_MOD_NUMBER (R) */
#define RBA_REG_I2C_MODID_MODNUMBER_POS                                    RBA_REG_I2C_UL(16)
#define RBA_REG_I2C_MODID_MODNUMBER_LEN                                    RBA_REG_I2C_UL(16)

/* RBA_REG_I2C_GPCTL_PISEL (RW) */
#define RBA_REG_I2C_GPCTL_PISEL_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_GPCTL_PISEL_LEN                                        RBA_REG_I2C_UL(3)

/* RBA_REG_I2C_ACCEN0_EN0 (RW) */
#define RBA_REG_I2C_ACCEN0_EN0_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_ACCEN0_EN0_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN1 (RW) */
#define RBA_REG_I2C_ACCEN0_EN1_POS                                         RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_ACCEN0_EN1_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN2 (RW) */
#define RBA_REG_I2C_ACCEN0_EN2_POS                                         RBA_REG_I2C_UL(2)
#define RBA_REG_I2C_ACCEN0_EN2_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN3 (RW) */
#define RBA_REG_I2C_ACCEN0_EN3_POS                                         RBA_REG_I2C_UL(3)
#define RBA_REG_I2C_ACCEN0_EN3_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN4 (RW) */
#define RBA_REG_I2C_ACCEN0_EN4_POS                                         RBA_REG_I2C_UL(4)
#define RBA_REG_I2C_ACCEN0_EN4_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN5 (RW) */
#define RBA_REG_I2C_ACCEN0_EN5_POS                                         RBA_REG_I2C_UL(5)
#define RBA_REG_I2C_ACCEN0_EN5_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN6 (RW) */
#define RBA_REG_I2C_ACCEN0_EN6_POS                                         RBA_REG_I2C_UL(6)
#define RBA_REG_I2C_ACCEN0_EN6_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN7 (RW) */
#define RBA_REG_I2C_ACCEN0_EN7_POS                                         RBA_REG_I2C_UL(7)
#define RBA_REG_I2C_ACCEN0_EN7_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN8 (RW) */
#define RBA_REG_I2C_ACCEN0_EN8_POS                                         RBA_REG_I2C_UL(8)
#define RBA_REG_I2C_ACCEN0_EN8_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN9 (RW) */
#define RBA_REG_I2C_ACCEN0_EN9_POS                                         RBA_REG_I2C_UL(9)
#define RBA_REG_I2C_ACCEN0_EN9_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN10 (RW) */
#define RBA_REG_I2C_ACCEN0_EN10_POS                                        RBA_REG_I2C_UL(10)
#define RBA_REG_I2C_ACCEN0_EN10_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN11 (RW) */
#define RBA_REG_I2C_ACCEN0_EN11_POS                                        RBA_REG_I2C_UL(11)
#define RBA_REG_I2C_ACCEN0_EN11_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN12 (RW) */
#define RBA_REG_I2C_ACCEN0_EN12_POS                                        RBA_REG_I2C_UL(12)
#define RBA_REG_I2C_ACCEN0_EN12_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN13 (RW) */
#define RBA_REG_I2C_ACCEN0_EN13_POS                                        RBA_REG_I2C_UL(13)
#define RBA_REG_I2C_ACCEN0_EN13_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN14 (RW) */
#define RBA_REG_I2C_ACCEN0_EN14_POS                                        RBA_REG_I2C_UL(14)
#define RBA_REG_I2C_ACCEN0_EN14_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN15 (RW) */
#define RBA_REG_I2C_ACCEN0_EN15_POS                                        RBA_REG_I2C_UL(15)
#define RBA_REG_I2C_ACCEN0_EN15_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN16 (RW) */
#define RBA_REG_I2C_ACCEN0_EN16_POS                                        RBA_REG_I2C_UL(16)
#define RBA_REG_I2C_ACCEN0_EN16_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN17 (RW) */
#define RBA_REG_I2C_ACCEN0_EN17_POS                                        RBA_REG_I2C_UL(17)
#define RBA_REG_I2C_ACCEN0_EN17_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN18 (RW) */
#define RBA_REG_I2C_ACCEN0_EN18_POS                                        RBA_REG_I2C_UL(18)
#define RBA_REG_I2C_ACCEN0_EN18_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN19 (RW) */
#define RBA_REG_I2C_ACCEN0_EN19_POS                                        RBA_REG_I2C_UL(19)
#define RBA_REG_I2C_ACCEN0_EN19_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN20 (RW) */
#define RBA_REG_I2C_ACCEN0_EN20_POS                                        RBA_REG_I2C_UL(20)
#define RBA_REG_I2C_ACCEN0_EN20_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN21 (RW) */
#define RBA_REG_I2C_ACCEN0_EN21_POS                                        RBA_REG_I2C_UL(21)
#define RBA_REG_I2C_ACCEN0_EN21_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN22 (RW) */
#define RBA_REG_I2C_ACCEN0_EN22_POS                                        RBA_REG_I2C_UL(22)
#define RBA_REG_I2C_ACCEN0_EN22_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN23 (RW) */
#define RBA_REG_I2C_ACCEN0_EN23_POS                                        RBA_REG_I2C_UL(23)
#define RBA_REG_I2C_ACCEN0_EN23_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN24 (RW) */
#define RBA_REG_I2C_ACCEN0_EN24_POS                                        RBA_REG_I2C_UL(24)
#define RBA_REG_I2C_ACCEN0_EN24_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN25 (RW) */
#define RBA_REG_I2C_ACCEN0_EN25_POS                                        RBA_REG_I2C_UL(25)
#define RBA_REG_I2C_ACCEN0_EN25_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN26 (RW) */
#define RBA_REG_I2C_ACCEN0_EN26_POS                                        RBA_REG_I2C_UL(26)
#define RBA_REG_I2C_ACCEN0_EN26_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN27 (RW) */
#define RBA_REG_I2C_ACCEN0_EN27_POS                                        RBA_REG_I2C_UL(27)
#define RBA_REG_I2C_ACCEN0_EN27_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN28 (RW) */
#define RBA_REG_I2C_ACCEN0_EN28_POS                                        RBA_REG_I2C_UL(28)
#define RBA_REG_I2C_ACCEN0_EN28_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN29 (RW) */
#define RBA_REG_I2C_ACCEN0_EN29_POS                                        RBA_REG_I2C_UL(29)
#define RBA_REG_I2C_ACCEN0_EN29_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN30 (RW) */
#define RBA_REG_I2C_ACCEN0_EN30_POS                                        RBA_REG_I2C_UL(30)
#define RBA_REG_I2C_ACCEN0_EN30_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN0_EN31 (RW) */
#define RBA_REG_I2C_ACCEN0_EN31_POS                                        RBA_REG_I2C_UL(31)
#define RBA_REG_I2C_ACCEN0_EN31_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_ACCEN1_RES (R) */
#define RBA_REG_I2C_ACCEN1_RES_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_ACCEN1_RES_LEN                                         RBA_REG_I2C_UL(32)

/* RBA_REG_I2C_KRST0_RST (RWH) */
#define RBA_REG_I2C_KRST0_RST_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_KRST0_RST_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_KRST0_RSTSTAT (RH) */
#define RBA_REG_I2C_KRST0_RSTSTAT_POS                                      RBA_REG_I2C_UL(1)
#define RBA_REG_I2C_KRST0_RSTSTAT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_KRST1_RST (RWH) */
#define RBA_REG_I2C_KRST1_RST_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_KRST1_RST_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C_KRSTCLR_CLR (W) */
#define RBA_REG_I2C_KRSTCLR_CLR_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C_KRSTCLR_CLR_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_CLC1_DISR (RW) */
#define RBA_REG_I2C0_CLC1_DISR_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_CLC1_DISR_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_CLC1_DISS (RH) */
#define RBA_REG_I2C0_CLC1_DISS_POS                                         RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_CLC1_DISS_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_CLC1_SPEN (RW) */
#define RBA_REG_I2C0_CLC1_SPEN_POS                                         RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_CLC1_SPEN_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_CLC1_EDIS (RW) */
#define RBA_REG_I2C0_CLC1_EDIS_POS                                         RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_CLC1_EDIS_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_CLC1_SBWE (W) */
#define RBA_REG_I2C0_CLC1_SBWE_POS                                         RBA_REG_I2C_UL(4)
#define RBA_REG_I2C0_CLC1_SBWE_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_CLC1_FSOE (RW) */
#define RBA_REG_I2C0_CLC1_FSOE_POS                                         RBA_REG_I2C_UL(5)
#define RBA_REG_I2C0_CLC1_FSOE_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_CLC1_RMC (RWH) */
#define RBA_REG_I2C0_CLC1_RMC_POS                                          RBA_REG_I2C_UL(8)
#define RBA_REG_I2C0_CLC1_RMC_LEN                                          RBA_REG_I2C_UL(8)

/* RBA_REG_I2C0_ID_MOD_REV (R) */
#define RBA_REG_I2C0_ID_MODREV_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_ID_MODREV_LEN                                         RBA_REG_I2C_UL(8)

/* RBA_REG_I2C0_ID_MOD_NUMBER (R) */
#define RBA_REG_I2C0_ID_MODNUMBER_POS                                      RBA_REG_I2C_UL(8)
#define RBA_REG_I2C0_ID_MODNUMBER_LEN                                      RBA_REG_I2C_UL(8)

/* RBA_REG_I2C0_RUNCTRL_RUN (RW) */
#define RBA_REG_I2C0_RUNCTRL_RUN_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_RUNCTRL_RUN_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ENDDCTRL_SETRSC (W) */
#define RBA_REG_I2C0_ENDDCTRL_SETRSC_POS                                   RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_ENDDCTRL_SETRSC_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ENDDCTRL_SETEND (W) */
#define RBA_REG_I2C0_ENDDCTRL_SETEND_POS                                   RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_ENDDCTRL_SETEND_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_FDIVCFG_DEC (RW) */
#define RBA_REG_I2C0_FDIVCFG_DEC_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_FDIVCFG_DEC_LEN                                       RBA_REG_I2C_UL(11)

/* RBA_REG_I2C0_FDIVCFG_INC (RW) */
#define RBA_REG_I2C0_FDIVCFG_INC_POS                                       RBA_REG_I2C_UL(16)
#define RBA_REG_I2C0_FDIVCFG_INC_LEN                                       RBA_REG_I2C_UL(8)

/* RBA_REG_I2C0_FDIVHIGHCFG_DEC (RW) */
#define RBA_REG_I2C0_FDIVHIGHCFG_DEC_POS                                   RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_FDIVHIGHCFG_DEC_LEN                                   RBA_REG_I2C_UL(11)

/* RBA_REG_I2C0_FDIVHIGHCFG_INC (RW) */
#define RBA_REG_I2C0_FDIVHIGHCFG_INC_POS                                   RBA_REG_I2C_UL(16)
#define RBA_REG_I2C0_FDIVHIGHCFG_INC_LEN                                   RBA_REG_I2C_UL(8)

/* RBA_REG_I2C0_ADDRCFG_ADR (RW) */
#define RBA_REG_I2C0_ADDRCFG_ADR_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_ADDRCFG_ADR_LEN                                       RBA_REG_I2C_UL(10)

/* RBA_REG_I2C0_ADDRCFG_TBAM (RW) */
#define RBA_REG_I2C0_ADDRCFG_TBAM_POS                                      RBA_REG_I2C_UL(16)
#define RBA_REG_I2C0_ADDRCFG_TBAM_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ADDRCFG_GCE (RW) */
#define RBA_REG_I2C0_ADDRCFG_GCE_POS                                       RBA_REG_I2C_UL(17)
#define RBA_REG_I2C0_ADDRCFG_GCE_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ADDRCFG_MCE (RW) */
#define RBA_REG_I2C0_ADDRCFG_MCE_POS                                       RBA_REG_I2C_UL(18)
#define RBA_REG_I2C0_ADDRCFG_MCE_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ADDRCFG_MNS (RW) */
#define RBA_REG_I2C0_ADDRCFG_MNS_POS                                       RBA_REG_I2C_UL(19)
#define RBA_REG_I2C0_ADDRCFG_MNS_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ADDRCFG_SONA (RW) */
#define RBA_REG_I2C0_ADDRCFG_SONA_POS                                      RBA_REG_I2C_UL(20)
#define RBA_REG_I2C0_ADDRCFG_SONA_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ADDRCFG_SOPE (RW) */
#define RBA_REG_I2C0_ADDRCFG_SOPE_POS                                      RBA_REG_I2C_UL(21)
#define RBA_REG_I2C0_ADDRCFG_SOPE_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_BUSSTAT_BS (RH) */
#define RBA_REG_I2C0_BUSSTAT_BS_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_BUSSTAT_BS_LEN                                        RBA_REG_I2C_UL(2)

/* RBA_REG_I2C0_BUSSTAT_RNW (RH) */
#define RBA_REG_I2C0_BUSSTAT_RNW_POS                                       RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_BUSSTAT_RNW_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_FIFOCFG_RXBS (RW) */
#define RBA_REG_I2C0_FIFOCFG_RXBS_POS                                      RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_FIFOCFG_RXBS_LEN                                      RBA_REG_I2C_UL(2)

/* RBA_REG_I2C0_FIFOCFG_TXBS (RW) */
#define RBA_REG_I2C0_FIFOCFG_TXBS_POS                                      RBA_REG_I2C_UL(4)
#define RBA_REG_I2C0_FIFOCFG_TXBS_LEN                                      RBA_REG_I2C_UL(2)

/* RBA_REG_I2C0_FIFOCFG_RXFA (RW) */
#define RBA_REG_I2C0_FIFOCFG_RXFA_POS                                      RBA_REG_I2C_UL(8)
#define RBA_REG_I2C0_FIFOCFG_RXFA_LEN                                      RBA_REG_I2C_UL(2)

/* RBA_REG_I2C0_FIFOCFG_TXFA (RW) */
#define RBA_REG_I2C0_FIFOCFG_TXFA_POS                                      RBA_REG_I2C_UL(12)
#define RBA_REG_I2C0_FIFOCFG_TXFA_LEN                                      RBA_REG_I2C_UL(2)

/* RBA_REG_I2C0_FIFOCFG_RXFC (RW) */
#define RBA_REG_I2C0_FIFOCFG_RXFC_POS                                      RBA_REG_I2C_UL(16)
#define RBA_REG_I2C0_FIFOCFG_RXFC_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_FIFOCFG_TXFC (RW) */
#define RBA_REG_I2C0_FIFOCFG_TXFC_POS                                      RBA_REG_I2C_UL(17)
#define RBA_REG_I2C0_FIFOCFG_TXFC_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_MRPSCTRL_MRPS (RWH) */
#define RBA_REG_I2C0_MRPSCTRL_MRPS_POS                                     RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_MRPSCTRL_MRPS_LEN                                     RBA_REG_I2C_UL(14)

/* RBA_REG_I2C0_RPSSTAT_RPS (RH) */
#define RBA_REG_I2C0_RPSSTAT_RPS_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_RPSSTAT_RPS_LEN                                       RBA_REG_I2C_UL(14)

/* RBA_REG_I2C0_TPSCTRL_TPS (RWH) */
#define RBA_REG_I2C0_TPSCTRL_TPS_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_TPSCTRL_TPS_LEN                                       RBA_REG_I2C_UL(14)

/* RBA_REG_I2C0_FFSSTAT_FFS (RH) */
#define RBA_REG_I2C0_FFSSTAT_FFS_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_FFSSTAT_FFS_LEN                                       RBA_REG_I2C_UL(6)

/* RBA_REG_I2C0_TIMCFG_SDA_DEL_HD_DAT (RW) */
#define RBA_REG_I2C0_TIMCFG_SDA_DEL_HD_DAT_POS                             RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_TIMCFG_SDA_DEL_HD_DAT_LEN                             RBA_REG_I2C_UL(6)

/* RBA_REG_I2C0_TIMCFG_HS_SDA_DEL_HD_DAT (RW) */
#define RBA_REG_I2C0_TIMCFG_HS_SDA_DEL_HD_DAT_POS                          RBA_REG_I2C_UL(6)
#define RBA_REG_I2C0_TIMCFG_HS_SDA_DEL_HD_DAT_LEN                          RBA_REG_I2C_UL(3)

/* RBA_REG_I2C0_TIMCFG_SCL_DEL_HD_STA (RW) */
#define RBA_REG_I2C0_TIMCFG_SCL_DEL_HD_STA_POS                             RBA_REG_I2C_UL(9)
#define RBA_REG_I2C0_TIMCFG_SCL_DEL_HD_STA_LEN                             RBA_REG_I2C_UL(3)

/* RBA_REG_I2C0_TIMCFG_EN_SCL_LOW_LEN (RW) */
#define RBA_REG_I2C0_TIMCFG_EN_SCL_LOW_LEN_POS                             RBA_REG_I2C_UL(14)
#define RBA_REG_I2C0_TIMCFG_EN_SCL_LOW_LEN_LEN                             RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_TIMCFG_FS_SCL_LOW (RW) */
#define RBA_REG_I2C0_TIMCFG_FS_SCL_LOW_POS                                 RBA_REG_I2C_UL(15)
#define RBA_REG_I2C0_TIMCFG_FS_SCL_LOW_LEN                                 RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_TIMCFG_HS_SDA_DEL (RW) */
#define RBA_REG_I2C0_TIMCFG_HS_SDA_DEL_POS                                 RBA_REG_I2C_UL(16)
#define RBA_REG_I2C0_TIMCFG_HS_SDA_DEL_LEN                                 RBA_REG_I2C_UL(3)

/* RBA_REG_I2C0_TIMCFG_SCL_LOW_LEN (RW) */
#define RBA_REG_I2C0_TIMCFG_SCL_LOW_LEN_POS                                RBA_REG_I2C_UL(24)
#define RBA_REG_I2C0_TIMCFG_SCL_LOW_LEN_LEN                                RBA_REG_I2C_UL(8)

/* RBA_REG_I2C0_ERRIRQSM_RXF_UFL (RW) */
#define RBA_REG_I2C0_ERRIRQSM_RXF_UFL_POS                                  RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_ERRIRQSM_RXF_UFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ERRIRQSM_RXF_OFL (RW) */
#define RBA_REG_I2C0_ERRIRQSM_RXF_OFL_POS                                  RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_ERRIRQSM_RXF_OFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ERRIRQSM_TXF_UFL (RW) */
#define RBA_REG_I2C0_ERRIRQSM_TXF_UFL_POS                                  RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_ERRIRQSM_TXF_UFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ERRIRQSM_TXF_OFL (RW) */
#define RBA_REG_I2C0_ERRIRQSM_TXF_OFL_POS                                  RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_ERRIRQSM_TXF_OFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ERRIRQSS_RXF_UFL (RH) */
#define RBA_REG_I2C0_ERRIRQSS_RXF_UFL_POS                                  RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_ERRIRQSS_RXF_UFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ERRIRQSS_RXF_OFL (RH) */
#define RBA_REG_I2C0_ERRIRQSS_RXF_OFL_POS                                  RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_ERRIRQSS_RXF_OFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ERRIRQSS_TXF_UFL (RH) */
#define RBA_REG_I2C0_ERRIRQSS_TXF_UFL_POS                                  RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_ERRIRQSS_TXF_UFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ERRIRQSS_TXF_OFL (RH) */
#define RBA_REG_I2C0_ERRIRQSS_TXF_OFL_POS                                  RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_ERRIRQSS_TXF_OFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ERRIRQSC_RXF_UFL (W) */
#define RBA_REG_I2C0_ERRIRQSC_RXF_UFL_POS                                  RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_ERRIRQSC_RXF_UFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ERRIRQSC_RXF_OFL (W) */
#define RBA_REG_I2C0_ERRIRQSC_RXF_OFL_POS                                  RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_ERRIRQSC_RXF_OFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ERRIRQSC_TXF_UFL (W) */
#define RBA_REG_I2C0_ERRIRQSC_TXF_UFL_POS                                  RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_ERRIRQSC_TXF_UFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ERRIRQSC_TXF_OFL (W) */
#define RBA_REG_I2C0_ERRIRQSC_TXF_OFL_POS                                  RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_ERRIRQSC_TXF_OFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSM_AM (RW) */
#define RBA_REG_I2C0_PIRQSM_AM_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_PIRQSM_AM_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSM_GC (RW) */
#define RBA_REG_I2C0_PIRQSM_GC_POS                                         RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_PIRQSM_GC_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSM_MC (RW) */
#define RBA_REG_I2C0_PIRQSM_MC_POS                                         RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_PIRQSM_MC_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSM_AL (RW) */
#define RBA_REG_I2C0_PIRQSM_AL_POS                                         RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_PIRQSM_AL_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSM_NACK (RW) */
#define RBA_REG_I2C0_PIRQSM_NACK_POS                                       RBA_REG_I2C_UL(4)
#define RBA_REG_I2C0_PIRQSM_NACK_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSM_TX_END (RW) */
#define RBA_REG_I2C0_PIRQSM_TX_END_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C0_PIRQSM_TX_END_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSM_RX (RW) */
#define RBA_REG_I2C0_PIRQSM_RX_POS                                         RBA_REG_I2C_UL(6)
#define RBA_REG_I2C0_PIRQSM_RX_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSS_AM (RH) */
#define RBA_REG_I2C0_PIRQSS_AM_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_PIRQSS_AM_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSS_GC (RH) */
#define RBA_REG_I2C0_PIRQSS_GC_POS                                         RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_PIRQSS_GC_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSS_MC (RH) */
#define RBA_REG_I2C0_PIRQSS_MC_POS                                         RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_PIRQSS_MC_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSS_AL (RH) */
#define RBA_REG_I2C0_PIRQSS_AL_POS                                         RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_PIRQSS_AL_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSS_NACK (RH) */
#define RBA_REG_I2C0_PIRQSS_NACK_POS                                       RBA_REG_I2C_UL(4)
#define RBA_REG_I2C0_PIRQSS_NACK_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSS_TX_END (RH) */
#define RBA_REG_I2C0_PIRQSS_TX_END_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C0_PIRQSS_TX_END_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSS_RX (RH) */
#define RBA_REG_I2C0_PIRQSS_RX_POS                                         RBA_REG_I2C_UL(6)
#define RBA_REG_I2C0_PIRQSS_RX_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSC_AM (W) */
#define RBA_REG_I2C0_PIRQSC_AM_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_PIRQSC_AM_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSC_GC (W) */
#define RBA_REG_I2C0_PIRQSC_GC_POS                                         RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_PIRQSC_GC_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSC_MC (W) */
#define RBA_REG_I2C0_PIRQSC_MC_POS                                         RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_PIRQSC_MC_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSC_AL (W) */
#define RBA_REG_I2C0_PIRQSC_AL_POS                                         RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_PIRQSC_AL_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSC_NACK (W) */
#define RBA_REG_I2C0_PIRQSC_NACK_POS                                       RBA_REG_I2C_UL(4)
#define RBA_REG_I2C0_PIRQSC_NACK_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSC_TX_END (W) */
#define RBA_REG_I2C0_PIRQSC_TX_END_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C0_PIRQSC_TX_END_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_PIRQSC_RX (W) */
#define RBA_REG_I2C0_PIRQSC_RX_POS                                         RBA_REG_I2C_UL(6)
#define RBA_REG_I2C0_PIRQSC_RX_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_RIS_LSREQ_INT (RH) */
#define RBA_REG_I2C0_RIS_LSREQ_INT_POS                                     RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_RIS_LSREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_RIS_SREQ_INT (RH) */
#define RBA_REG_I2C0_RIS_SREQ_INT_POS                                      RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_RIS_SREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_RIS_LBREQ_INT (RH) */
#define RBA_REG_I2C0_RIS_LBREQ_INT_POS                                     RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_RIS_LBREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_RIS_BREQ_INT (RH) */
#define RBA_REG_I2C0_RIS_BREQ_INT_POS                                      RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_RIS_BREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_RIS_I2C_ERR_INT (RH) */
#define RBA_REG_I2C0_RIS_I2C_ERR_INT_POS                                   RBA_REG_I2C_UL(4)
#define RBA_REG_I2C0_RIS_I2C_ERR_INT_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_RIS_I2C_P_INT (RH) */
#define RBA_REG_I2C0_RIS_I2C_P_INT_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C0_RIS_I2C_P_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IMSC_LSREQ_INT (RW) */
#define RBA_REG_I2C0_IMSC_LSREQ_INT_POS                                    RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_IMSC_LSREQ_INT_LEN                                    RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IMSC_SREQ_INT (RW) */
#define RBA_REG_I2C0_IMSC_SREQ_INT_POS                                     RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_IMSC_SREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IMSC_LBREQ_INT (RW) */
#define RBA_REG_I2C0_IMSC_LBREQ_INT_POS                                    RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_IMSC_LBREQ_INT_LEN                                    RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IMSC_BREQ_INT (RW) */
#define RBA_REG_I2C0_IMSC_BREQ_INT_POS                                     RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_IMSC_BREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IMSC_I2C_ERR_INT (RW) */
#define RBA_REG_I2C0_IMSC_I2C_ERR_INT_POS                                  RBA_REG_I2C_UL(4)
#define RBA_REG_I2C0_IMSC_I2C_ERR_INT_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_IMSC_I2C_P_INT (RW) */
#define RBA_REG_I2C0_IMSC_I2C_P_INT_POS                                    RBA_REG_I2C_UL(5)
#define RBA_REG_I2C0_IMSC_I2C_P_INT_LEN                                    RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_MIS_LSREQ_INT (RH) */
#define RBA_REG_I2C0_MIS_LSREQ_INT_POS                                     RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_MIS_LSREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_MIS_SREQ_INT (RH) */
#define RBA_REG_I2C0_MIS_SREQ_INT_POS                                      RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_MIS_SREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_MIS_LBREQ_INT (RH) */
#define RBA_REG_I2C0_MIS_LBREQ_INT_POS                                     RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_MIS_LBREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_MIS_BREQ_INT (RH) */
#define RBA_REG_I2C0_MIS_BREQ_INT_POS                                      RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_MIS_BREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_MIS_I2C_ERR_INT (RH) */
#define RBA_REG_I2C0_MIS_I2C_ERR_INT_POS                                   RBA_REG_I2C_UL(4)
#define RBA_REG_I2C0_MIS_I2C_ERR_INT_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_MIS_I2C_P_INT (RH) */
#define RBA_REG_I2C0_MIS_I2C_P_INT_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C0_MIS_I2C_P_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ICR_LSREQ_INT (W) */
#define RBA_REG_I2C0_ICR_LSREQ_INT_POS                                     RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_ICR_LSREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ICR_SREQ_INT (W) */
#define RBA_REG_I2C0_ICR_SREQ_INT_POS                                      RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_ICR_SREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ICR_LBREQ_INT (W) */
#define RBA_REG_I2C0_ICR_LBREQ_INT_POS                                     RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_ICR_LBREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ICR_BREQ_INT (W) */
#define RBA_REG_I2C0_ICR_BREQ_INT_POS                                      RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_ICR_BREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ISR_LSREQ_INT (W) */
#define RBA_REG_I2C0_ISR_LSREQ_INT_POS                                     RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_ISR_LSREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ISR_SREQ_INT (W) */
#define RBA_REG_I2C0_ISR_SREQ_INT_POS                                      RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_ISR_SREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ISR_LBREQ_INT (W) */
#define RBA_REG_I2C0_ISR_LBREQ_INT_POS                                     RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_ISR_LBREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ISR_BREQ_INT (W) */
#define RBA_REG_I2C0_ISR_BREQ_INT_POS                                      RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_ISR_BREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ISR_I2C_ERR_INT (W) */
#define RBA_REG_I2C0_ISR_I2C_ERR_INT_POS                                   RBA_REG_I2C_UL(4)
#define RBA_REG_I2C0_ISR_I2C_ERR_INT_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ISR_I2C_P_INT (W) */
#define RBA_REG_I2C0_ISR_I2C_P_INT_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C0_ISR_I2C_P_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_TXD_TXD (RW) */
#define RBA_REG_I2C0_TXD_TXD_POS                                           RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_TXD_TXD_LEN                                           RBA_REG_I2C_UL(32)

/* RBA_REG_I2C0_RXD_RXD (RH) */
#define RBA_REG_I2C0_RXD_RXD_POS                                           RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_RXD_RXD_LEN                                           RBA_REG_I2C_UL(32)

/* RBA_REG_I2C0_CLC_DISR (RW) */
#define RBA_REG_I2C0_CLC_DISR_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_CLC_DISR_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_CLC_DISS (RH) */
#define RBA_REG_I2C0_CLC_DISS_POS                                          RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_CLC_DISS_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_MODID_MOD_REV (R) */
#define RBA_REG_I2C0_MODID_MODREV_POS                                      RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_MODID_MODREV_LEN                                      RBA_REG_I2C_UL(8)

/* RBA_REG_I2C0_MODID_MOD_TYPE (R) */
#define RBA_REG_I2C0_MODID_MODTYPE_POS                                     RBA_REG_I2C_UL(8)
#define RBA_REG_I2C0_MODID_MODTYPE_LEN                                     RBA_REG_I2C_UL(8)

/* RBA_REG_I2C0_MODID_MOD_NUMBER (R) */
#define RBA_REG_I2C0_MODID_MODNUMBER_POS                                   RBA_REG_I2C_UL(16)
#define RBA_REG_I2C0_MODID_MODNUMBER_LEN                                   RBA_REG_I2C_UL(16)

/* RBA_REG_I2C0_GPCTL_PISEL (RW) */
#define RBA_REG_I2C0_GPCTL_PISEL_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_GPCTL_PISEL_LEN                                       RBA_REG_I2C_UL(3)

/* RBA_REG_I2C0_ACCEN0_EN0 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN0_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_ACCEN0_EN0_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN1 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN1_POS                                        RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_ACCEN0_EN1_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN2 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN2_POS                                        RBA_REG_I2C_UL(2)
#define RBA_REG_I2C0_ACCEN0_EN2_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN3 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN3_POS                                        RBA_REG_I2C_UL(3)
#define RBA_REG_I2C0_ACCEN0_EN3_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN4 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN4_POS                                        RBA_REG_I2C_UL(4)
#define RBA_REG_I2C0_ACCEN0_EN4_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN5 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN5_POS                                        RBA_REG_I2C_UL(5)
#define RBA_REG_I2C0_ACCEN0_EN5_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN6 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN6_POS                                        RBA_REG_I2C_UL(6)
#define RBA_REG_I2C0_ACCEN0_EN6_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN7 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN7_POS                                        RBA_REG_I2C_UL(7)
#define RBA_REG_I2C0_ACCEN0_EN7_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN8 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN8_POS                                        RBA_REG_I2C_UL(8)
#define RBA_REG_I2C0_ACCEN0_EN8_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN9 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN9_POS                                        RBA_REG_I2C_UL(9)
#define RBA_REG_I2C0_ACCEN0_EN9_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN10 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN10_POS                                       RBA_REG_I2C_UL(10)
#define RBA_REG_I2C0_ACCEN0_EN10_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN11 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN11_POS                                       RBA_REG_I2C_UL(11)
#define RBA_REG_I2C0_ACCEN0_EN11_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN12 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN12_POS                                       RBA_REG_I2C_UL(12)
#define RBA_REG_I2C0_ACCEN0_EN12_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN13 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN13_POS                                       RBA_REG_I2C_UL(13)
#define RBA_REG_I2C0_ACCEN0_EN13_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN14 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN14_POS                                       RBA_REG_I2C_UL(14)
#define RBA_REG_I2C0_ACCEN0_EN14_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN15 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN15_POS                                       RBA_REG_I2C_UL(15)
#define RBA_REG_I2C0_ACCEN0_EN15_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN16 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN16_POS                                       RBA_REG_I2C_UL(16)
#define RBA_REG_I2C0_ACCEN0_EN16_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN17 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN17_POS                                       RBA_REG_I2C_UL(17)
#define RBA_REG_I2C0_ACCEN0_EN17_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN18 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN18_POS                                       RBA_REG_I2C_UL(18)
#define RBA_REG_I2C0_ACCEN0_EN18_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN19 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN19_POS                                       RBA_REG_I2C_UL(19)
#define RBA_REG_I2C0_ACCEN0_EN19_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN20 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN20_POS                                       RBA_REG_I2C_UL(20)
#define RBA_REG_I2C0_ACCEN0_EN20_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN21 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN21_POS                                       RBA_REG_I2C_UL(21)
#define RBA_REG_I2C0_ACCEN0_EN21_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN22 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN22_POS                                       RBA_REG_I2C_UL(22)
#define RBA_REG_I2C0_ACCEN0_EN22_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN23 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN23_POS                                       RBA_REG_I2C_UL(23)
#define RBA_REG_I2C0_ACCEN0_EN23_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN24 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN24_POS                                       RBA_REG_I2C_UL(24)
#define RBA_REG_I2C0_ACCEN0_EN24_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN25 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN25_POS                                       RBA_REG_I2C_UL(25)
#define RBA_REG_I2C0_ACCEN0_EN25_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN26 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN26_POS                                       RBA_REG_I2C_UL(26)
#define RBA_REG_I2C0_ACCEN0_EN26_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN27 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN27_POS                                       RBA_REG_I2C_UL(27)
#define RBA_REG_I2C0_ACCEN0_EN27_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN28 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN28_POS                                       RBA_REG_I2C_UL(28)
#define RBA_REG_I2C0_ACCEN0_EN28_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN29 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN29_POS                                       RBA_REG_I2C_UL(29)
#define RBA_REG_I2C0_ACCEN0_EN29_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN30 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN30_POS                                       RBA_REG_I2C_UL(30)
#define RBA_REG_I2C0_ACCEN0_EN30_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN0_EN31 (RW) */
#define RBA_REG_I2C0_ACCEN0_EN31_POS                                       RBA_REG_I2C_UL(31)
#define RBA_REG_I2C0_ACCEN0_EN31_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_ACCEN1_RES (R) */
#define RBA_REG_I2C0_ACCEN1_RES_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_ACCEN1_RES_LEN                                        RBA_REG_I2C_UL(32)

/* RBA_REG_I2C0_KRST0_RST (RWH) */
#define RBA_REG_I2C0_KRST0_RST_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_KRST0_RST_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_KRST0_RSTSTAT (RH) */
#define RBA_REG_I2C0_KRST0_RSTSTAT_POS                                     RBA_REG_I2C_UL(1)
#define RBA_REG_I2C0_KRST0_RSTSTAT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_KRST1_RST (RWH) */
#define RBA_REG_I2C0_KRST1_RST_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_KRST1_RST_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C0_KRSTCLR_CLR (W) */
#define RBA_REG_I2C0_KRSTCLR_CLR_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C0_KRSTCLR_CLR_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_CLC1_DISR (RW) */
#define RBA_REG_I2C1_CLC1_DISR_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_CLC1_DISR_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_CLC1_DISS (RH) */
#define RBA_REG_I2C1_CLC1_DISS_POS                                         RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_CLC1_DISS_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_CLC1_SPEN (RW) */
#define RBA_REG_I2C1_CLC1_SPEN_POS                                         RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_CLC1_SPEN_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_CLC1_EDIS (RW) */
#define RBA_REG_I2C1_CLC1_EDIS_POS                                         RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_CLC1_EDIS_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_CLC1_SBWE (W) */
#define RBA_REG_I2C1_CLC1_SBWE_POS                                         RBA_REG_I2C_UL(4)
#define RBA_REG_I2C1_CLC1_SBWE_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_CLC1_FSOE (RW) */
#define RBA_REG_I2C1_CLC1_FSOE_POS                                         RBA_REG_I2C_UL(5)
#define RBA_REG_I2C1_CLC1_FSOE_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_CLC1_RMC (RWH) */
#define RBA_REG_I2C1_CLC1_RMC_POS                                          RBA_REG_I2C_UL(8)
#define RBA_REG_I2C1_CLC1_RMC_LEN                                          RBA_REG_I2C_UL(8)

/* RBA_REG_I2C1_ID_MOD_REV (R) */
#define RBA_REG_I2C1_ID_MODREV_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_ID_MODREV_LEN                                         RBA_REG_I2C_UL(8)

/* RBA_REG_I2C1_ID_MOD_NUMBER (R) */
#define RBA_REG_I2C1_ID_MODNUMBER_POS                                      RBA_REG_I2C_UL(8)
#define RBA_REG_I2C1_ID_MODNUMBER_LEN                                      RBA_REG_I2C_UL(8)

/* RBA_REG_I2C1_RUNCTRL_RUN (RW) */
#define RBA_REG_I2C1_RUNCTRL_RUN_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_RUNCTRL_RUN_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ENDDCTRL_SETRSC (W) */
#define RBA_REG_I2C1_ENDDCTRL_SETRSC_POS                                   RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_ENDDCTRL_SETRSC_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ENDDCTRL_SETEND (W) */
#define RBA_REG_I2C1_ENDDCTRL_SETEND_POS                                   RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_ENDDCTRL_SETEND_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_FDIVCFG_DEC (RW) */
#define RBA_REG_I2C1_FDIVCFG_DEC_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_FDIVCFG_DEC_LEN                                       RBA_REG_I2C_UL(11)

/* RBA_REG_I2C1_FDIVCFG_INC (RW) */
#define RBA_REG_I2C1_FDIVCFG_INC_POS                                       RBA_REG_I2C_UL(16)
#define RBA_REG_I2C1_FDIVCFG_INC_LEN                                       RBA_REG_I2C_UL(8)

/* RBA_REG_I2C1_FDIVHIGHCFG_DEC (RW) */
#define RBA_REG_I2C1_FDIVHIGHCFG_DEC_POS                                   RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_FDIVHIGHCFG_DEC_LEN                                   RBA_REG_I2C_UL(11)

/* RBA_REG_I2C1_FDIVHIGHCFG_INC (RW) */
#define RBA_REG_I2C1_FDIVHIGHCFG_INC_POS                                   RBA_REG_I2C_UL(16)
#define RBA_REG_I2C1_FDIVHIGHCFG_INC_LEN                                   RBA_REG_I2C_UL(8)

/* RBA_REG_I2C1_ADDRCFG_ADR (RW) */
#define RBA_REG_I2C1_ADDRCFG_ADR_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_ADDRCFG_ADR_LEN                                       RBA_REG_I2C_UL(10)

/* RBA_REG_I2C1_ADDRCFG_TBAM (RW) */
#define RBA_REG_I2C1_ADDRCFG_TBAM_POS                                      RBA_REG_I2C_UL(16)
#define RBA_REG_I2C1_ADDRCFG_TBAM_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ADDRCFG_GCE (RW) */
#define RBA_REG_I2C1_ADDRCFG_GCE_POS                                       RBA_REG_I2C_UL(17)
#define RBA_REG_I2C1_ADDRCFG_GCE_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ADDRCFG_MCE (RW) */
#define RBA_REG_I2C1_ADDRCFG_MCE_POS                                       RBA_REG_I2C_UL(18)
#define RBA_REG_I2C1_ADDRCFG_MCE_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ADDRCFG_MNS (RW) */
#define RBA_REG_I2C1_ADDRCFG_MNS_POS                                       RBA_REG_I2C_UL(19)
#define RBA_REG_I2C1_ADDRCFG_MNS_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ADDRCFG_SONA (RW) */
#define RBA_REG_I2C1_ADDRCFG_SONA_POS                                      RBA_REG_I2C_UL(20)
#define RBA_REG_I2C1_ADDRCFG_SONA_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ADDRCFG_SOPE (RW) */
#define RBA_REG_I2C1_ADDRCFG_SOPE_POS                                      RBA_REG_I2C_UL(21)
#define RBA_REG_I2C1_ADDRCFG_SOPE_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_BUSSTAT_BS (RH) */
#define RBA_REG_I2C1_BUSSTAT_BS_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_BUSSTAT_BS_LEN                                        RBA_REG_I2C_UL(2)

/* RBA_REG_I2C1_BUSSTAT_RNW (RH) */
#define RBA_REG_I2C1_BUSSTAT_RNW_POS                                       RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_BUSSTAT_RNW_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_FIFOCFG_RXBS (RW) */
#define RBA_REG_I2C1_FIFOCFG_RXBS_POS                                      RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_FIFOCFG_RXBS_LEN                                      RBA_REG_I2C_UL(2)

/* RBA_REG_I2C1_FIFOCFG_TXBS (RW) */
#define RBA_REG_I2C1_FIFOCFG_TXBS_POS                                      RBA_REG_I2C_UL(4)
#define RBA_REG_I2C1_FIFOCFG_TXBS_LEN                                      RBA_REG_I2C_UL(2)

/* RBA_REG_I2C1_FIFOCFG_RXFA (RW) */
#define RBA_REG_I2C1_FIFOCFG_RXFA_POS                                      RBA_REG_I2C_UL(8)
#define RBA_REG_I2C1_FIFOCFG_RXFA_LEN                                      RBA_REG_I2C_UL(2)

/* RBA_REG_I2C1_FIFOCFG_TXFA (RW) */
#define RBA_REG_I2C1_FIFOCFG_TXFA_POS                                      RBA_REG_I2C_UL(12)
#define RBA_REG_I2C1_FIFOCFG_TXFA_LEN                                      RBA_REG_I2C_UL(2)

/* RBA_REG_I2C1_FIFOCFG_RXFC (RW) */
#define RBA_REG_I2C1_FIFOCFG_RXFC_POS                                      RBA_REG_I2C_UL(16)
#define RBA_REG_I2C1_FIFOCFG_RXFC_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_FIFOCFG_TXFC (RW) */
#define RBA_REG_I2C1_FIFOCFG_TXFC_POS                                      RBA_REG_I2C_UL(17)
#define RBA_REG_I2C1_FIFOCFG_TXFC_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_MRPSCTRL_MRPS (RWH) */
#define RBA_REG_I2C1_MRPSCTRL_MRPS_POS                                     RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_MRPSCTRL_MRPS_LEN                                     RBA_REG_I2C_UL(14)

/* RBA_REG_I2C1_RPSSTAT_RPS (RH) */
#define RBA_REG_I2C1_RPSSTAT_RPS_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_RPSSTAT_RPS_LEN                                       RBA_REG_I2C_UL(14)

/* RBA_REG_I2C1_TPSCTRL_TPS (RWH) */
#define RBA_REG_I2C1_TPSCTRL_TPS_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_TPSCTRL_TPS_LEN                                       RBA_REG_I2C_UL(14)

/* RBA_REG_I2C1_FFSSTAT_FFS (RH) */
#define RBA_REG_I2C1_FFSSTAT_FFS_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_FFSSTAT_FFS_LEN                                       RBA_REG_I2C_UL(6)

/* RBA_REG_I2C1_TIMCFG_SDA_DEL_HD_DAT (RW) */
#define RBA_REG_I2C1_TIMCFG_SDA_DEL_HD_DAT_POS                             RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_TIMCFG_SDA_DEL_HD_DAT_LEN                             RBA_REG_I2C_UL(6)

/* RBA_REG_I2C1_TIMCFG_HS_SDA_DEL_HD_DAT (RW) */
#define RBA_REG_I2C1_TIMCFG_HS_SDA_DEL_HD_DAT_POS                          RBA_REG_I2C_UL(6)
#define RBA_REG_I2C1_TIMCFG_HS_SDA_DEL_HD_DAT_LEN                          RBA_REG_I2C_UL(3)

/* RBA_REG_I2C1_TIMCFG_SCL_DEL_HD_STA (RW) */
#define RBA_REG_I2C1_TIMCFG_SCL_DEL_HD_STA_POS                             RBA_REG_I2C_UL(9)
#define RBA_REG_I2C1_TIMCFG_SCL_DEL_HD_STA_LEN                             RBA_REG_I2C_UL(3)

/* RBA_REG_I2C1_TIMCFG_EN_SCL_LOW_LEN (RW) */
#define RBA_REG_I2C1_TIMCFG_EN_SCL_LOW_LEN_POS                             RBA_REG_I2C_UL(14)
#define RBA_REG_I2C1_TIMCFG_EN_SCL_LOW_LEN_LEN                             RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_TIMCFG_FS_SCL_LOW (RW) */
#define RBA_REG_I2C1_TIMCFG_FS_SCL_LOW_POS                                 RBA_REG_I2C_UL(15)
#define RBA_REG_I2C1_TIMCFG_FS_SCL_LOW_LEN                                 RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_TIMCFG_HS_SDA_DEL (RW) */
#define RBA_REG_I2C1_TIMCFG_HS_SDA_DEL_POS                                 RBA_REG_I2C_UL(16)
#define RBA_REG_I2C1_TIMCFG_HS_SDA_DEL_LEN                                 RBA_REG_I2C_UL(3)

/* RBA_REG_I2C1_TIMCFG_SCL_LOW_LEN (RW) */
#define RBA_REG_I2C1_TIMCFG_SCL_LOW_LEN_POS                                RBA_REG_I2C_UL(24)
#define RBA_REG_I2C1_TIMCFG_SCL_LOW_LEN_LEN                                RBA_REG_I2C_UL(8)

/* RBA_REG_I2C1_ERRIRQSM_RXF_UFL (RW) */
#define RBA_REG_I2C1_ERRIRQSM_RXF_UFL_POS                                  RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_ERRIRQSM_RXF_UFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ERRIRQSM_RXF_OFL (RW) */
#define RBA_REG_I2C1_ERRIRQSM_RXF_OFL_POS                                  RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_ERRIRQSM_RXF_OFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ERRIRQSM_TXF_UFL (RW) */
#define RBA_REG_I2C1_ERRIRQSM_TXF_UFL_POS                                  RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_ERRIRQSM_TXF_UFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ERRIRQSM_TXF_OFL (RW) */
#define RBA_REG_I2C1_ERRIRQSM_TXF_OFL_POS                                  RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_ERRIRQSM_TXF_OFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ERRIRQSS_RXF_UFL (RH) */
#define RBA_REG_I2C1_ERRIRQSS_RXF_UFL_POS                                  RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_ERRIRQSS_RXF_UFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ERRIRQSS_RXF_OFL (RH) */
#define RBA_REG_I2C1_ERRIRQSS_RXF_OFL_POS                                  RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_ERRIRQSS_RXF_OFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ERRIRQSS_TXF_UFL (RH) */
#define RBA_REG_I2C1_ERRIRQSS_TXF_UFL_POS                                  RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_ERRIRQSS_TXF_UFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ERRIRQSS_TXF_OFL (RH) */
#define RBA_REG_I2C1_ERRIRQSS_TXF_OFL_POS                                  RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_ERRIRQSS_TXF_OFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ERRIRQSC_RXF_UFL (W) */
#define RBA_REG_I2C1_ERRIRQSC_RXF_UFL_POS                                  RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_ERRIRQSC_RXF_UFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ERRIRQSC_RXF_OFL (W) */
#define RBA_REG_I2C1_ERRIRQSC_RXF_OFL_POS                                  RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_ERRIRQSC_RXF_OFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ERRIRQSC_TXF_UFL (W) */
#define RBA_REG_I2C1_ERRIRQSC_TXF_UFL_POS                                  RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_ERRIRQSC_TXF_UFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ERRIRQSC_TXF_OFL (W) */
#define RBA_REG_I2C1_ERRIRQSC_TXF_OFL_POS                                  RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_ERRIRQSC_TXF_OFL_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSM_AM (RW) */
#define RBA_REG_I2C1_PIRQSM_AM_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_PIRQSM_AM_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSM_GC (RW) */
#define RBA_REG_I2C1_PIRQSM_GC_POS                                         RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_PIRQSM_GC_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSM_MC (RW) */
#define RBA_REG_I2C1_PIRQSM_MC_POS                                         RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_PIRQSM_MC_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSM_AL (RW) */
#define RBA_REG_I2C1_PIRQSM_AL_POS                                         RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_PIRQSM_AL_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSM_NACK (RW) */
#define RBA_REG_I2C1_PIRQSM_NACK_POS                                       RBA_REG_I2C_UL(4)
#define RBA_REG_I2C1_PIRQSM_NACK_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSM_TX_END (RW) */
#define RBA_REG_I2C1_PIRQSM_TX_END_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C1_PIRQSM_TX_END_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSM_RX (RW) */
#define RBA_REG_I2C1_PIRQSM_RX_POS                                         RBA_REG_I2C_UL(6)
#define RBA_REG_I2C1_PIRQSM_RX_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSS_AM (RH) */
#define RBA_REG_I2C1_PIRQSS_AM_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_PIRQSS_AM_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSS_GC (RH) */
#define RBA_REG_I2C1_PIRQSS_GC_POS                                         RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_PIRQSS_GC_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSS_MC (RH) */
#define RBA_REG_I2C1_PIRQSS_MC_POS                                         RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_PIRQSS_MC_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSS_AL (RH) */
#define RBA_REG_I2C1_PIRQSS_AL_POS                                         RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_PIRQSS_AL_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSS_NACK (RH) */
#define RBA_REG_I2C1_PIRQSS_NACK_POS                                       RBA_REG_I2C_UL(4)
#define RBA_REG_I2C1_PIRQSS_NACK_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSS_TX_END (RH) */
#define RBA_REG_I2C1_PIRQSS_TX_END_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C1_PIRQSS_TX_END_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSS_RX (RH) */
#define RBA_REG_I2C1_PIRQSS_RX_POS                                         RBA_REG_I2C_UL(6)
#define RBA_REG_I2C1_PIRQSS_RX_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSC_AM (W) */
#define RBA_REG_I2C1_PIRQSC_AM_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_PIRQSC_AM_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSC_GC (W) */
#define RBA_REG_I2C1_PIRQSC_GC_POS                                         RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_PIRQSC_GC_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSC_MC (W) */
#define RBA_REG_I2C1_PIRQSC_MC_POS                                         RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_PIRQSC_MC_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSC_AL (W) */
#define RBA_REG_I2C1_PIRQSC_AL_POS                                         RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_PIRQSC_AL_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSC_NACK (W) */
#define RBA_REG_I2C1_PIRQSC_NACK_POS                                       RBA_REG_I2C_UL(4)
#define RBA_REG_I2C1_PIRQSC_NACK_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSC_TX_END (W) */
#define RBA_REG_I2C1_PIRQSC_TX_END_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C1_PIRQSC_TX_END_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_PIRQSC_RX (W) */
#define RBA_REG_I2C1_PIRQSC_RX_POS                                         RBA_REG_I2C_UL(6)
#define RBA_REG_I2C1_PIRQSC_RX_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_RIS_LSREQ_INT (RH) */
#define RBA_REG_I2C1_RIS_LSREQ_INT_POS                                     RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_RIS_LSREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_RIS_SREQ_INT (RH) */
#define RBA_REG_I2C1_RIS_SREQ_INT_POS                                      RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_RIS_SREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_RIS_LBREQ_INT (RH) */
#define RBA_REG_I2C1_RIS_LBREQ_INT_POS                                     RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_RIS_LBREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_RIS_BREQ_INT (RH) */
#define RBA_REG_I2C1_RIS_BREQ_INT_POS                                      RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_RIS_BREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_RIS_I2C_ERR_INT (RH) */
#define RBA_REG_I2C1_RIS_I2C_ERR_INT_POS                                   RBA_REG_I2C_UL(4)
#define RBA_REG_I2C1_RIS_I2C_ERR_INT_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_RIS_I2C_P_INT (RH) */
#define RBA_REG_I2C1_RIS_I2C_P_INT_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C1_RIS_I2C_P_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IMSC_LSREQ_INT (RW) */
#define RBA_REG_I2C1_IMSC_LSREQ_INT_POS                                    RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_IMSC_LSREQ_INT_LEN                                    RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IMSC_SREQ_INT (RW) */
#define RBA_REG_I2C1_IMSC_SREQ_INT_POS                                     RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_IMSC_SREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IMSC_LBREQ_INT (RW) */
#define RBA_REG_I2C1_IMSC_LBREQ_INT_POS                                    RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_IMSC_LBREQ_INT_LEN                                    RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IMSC_BREQ_INT (RW) */
#define RBA_REG_I2C1_IMSC_BREQ_INT_POS                                     RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_IMSC_BREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IMSC_I2C_ERR_INT (RW) */
#define RBA_REG_I2C1_IMSC_I2C_ERR_INT_POS                                  RBA_REG_I2C_UL(4)
#define RBA_REG_I2C1_IMSC_I2C_ERR_INT_LEN                                  RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_IMSC_I2C_P_INT (RW) */
#define RBA_REG_I2C1_IMSC_I2C_P_INT_POS                                    RBA_REG_I2C_UL(5)
#define RBA_REG_I2C1_IMSC_I2C_P_INT_LEN                                    RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_MIS_LSREQ_INT (RH) */
#define RBA_REG_I2C1_MIS_LSREQ_INT_POS                                     RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_MIS_LSREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_MIS_SREQ_INT (RH) */
#define RBA_REG_I2C1_MIS_SREQ_INT_POS                                      RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_MIS_SREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_MIS_LBREQ_INT (RH) */
#define RBA_REG_I2C1_MIS_LBREQ_INT_POS                                     RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_MIS_LBREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_MIS_BREQ_INT (RH) */
#define RBA_REG_I2C1_MIS_BREQ_INT_POS                                      RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_MIS_BREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_MIS_I2C_ERR_INT (RH) */
#define RBA_REG_I2C1_MIS_I2C_ERR_INT_POS                                   RBA_REG_I2C_UL(4)
#define RBA_REG_I2C1_MIS_I2C_ERR_INT_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_MIS_I2C_P_INT (RH) */
#define RBA_REG_I2C1_MIS_I2C_P_INT_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C1_MIS_I2C_P_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ICR_LSREQ_INT (W) */
#define RBA_REG_I2C1_ICR_LSREQ_INT_POS                                     RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_ICR_LSREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ICR_SREQ_INT (W) */
#define RBA_REG_I2C1_ICR_SREQ_INT_POS                                      RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_ICR_SREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ICR_LBREQ_INT (W) */
#define RBA_REG_I2C1_ICR_LBREQ_INT_POS                                     RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_ICR_LBREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ICR_BREQ_INT (W) */
#define RBA_REG_I2C1_ICR_BREQ_INT_POS                                      RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_ICR_BREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ISR_LSREQ_INT (W) */
#define RBA_REG_I2C1_ISR_LSREQ_INT_POS                                     RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_ISR_LSREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ISR_SREQ_INT (W) */
#define RBA_REG_I2C1_ISR_SREQ_INT_POS                                      RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_ISR_SREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ISR_LBREQ_INT (W) */
#define RBA_REG_I2C1_ISR_LBREQ_INT_POS                                     RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_ISR_LBREQ_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ISR_BREQ_INT (W) */
#define RBA_REG_I2C1_ISR_BREQ_INT_POS                                      RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_ISR_BREQ_INT_LEN                                      RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ISR_I2C_ERR_INT (W) */
#define RBA_REG_I2C1_ISR_I2C_ERR_INT_POS                                   RBA_REG_I2C_UL(4)
#define RBA_REG_I2C1_ISR_I2C_ERR_INT_LEN                                   RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ISR_I2C_P_INT (W) */
#define RBA_REG_I2C1_ISR_I2C_P_INT_POS                                     RBA_REG_I2C_UL(5)
#define RBA_REG_I2C1_ISR_I2C_P_INT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_TXD_TXD (RW) */
#define RBA_REG_I2C1_TXD_TXD_POS                                           RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_TXD_TXD_LEN                                           RBA_REG_I2C_UL(32)

/* RBA_REG_I2C1_RXD_RXD (RH) */
#define RBA_REG_I2C1_RXD_RXD_POS                                           RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_RXD_RXD_LEN                                           RBA_REG_I2C_UL(32)

/* RBA_REG_I2C1_CLC_DISR (RW) */
#define RBA_REG_I2C1_CLC_DISR_POS                                          RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_CLC_DISR_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_CLC_DISS (RH) */
#define RBA_REG_I2C1_CLC_DISS_POS                                          RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_CLC_DISS_LEN                                          RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_MODID_MOD_REV (R) */
#define RBA_REG_I2C1_MODID_MODREV_POS                                      RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_MODID_MODREV_LEN                                      RBA_REG_I2C_UL(8)

/* RBA_REG_I2C1_MODID_MOD_TYPE (R) */
#define RBA_REG_I2C1_MODID_MODTYPE_POS                                     RBA_REG_I2C_UL(8)
#define RBA_REG_I2C1_MODID_MODTYPE_LEN                                     RBA_REG_I2C_UL(8)

/* RBA_REG_I2C1_MODID_MOD_NUMBER (R) */
#define RBA_REG_I2C1_MODID_MODNUMBER_POS                                   RBA_REG_I2C_UL(16)
#define RBA_REG_I2C1_MODID_MODNUMBER_LEN                                   RBA_REG_I2C_UL(16)

/* RBA_REG_I2C1_GPCTL_PISEL (RW) */
#define RBA_REG_I2C1_GPCTL_PISEL_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_GPCTL_PISEL_LEN                                       RBA_REG_I2C_UL(3)

/* RBA_REG_I2C1_ACCEN0_EN0 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN0_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_ACCEN0_EN0_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN1 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN1_POS                                        RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_ACCEN0_EN1_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN2 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN2_POS                                        RBA_REG_I2C_UL(2)
#define RBA_REG_I2C1_ACCEN0_EN2_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN3 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN3_POS                                        RBA_REG_I2C_UL(3)
#define RBA_REG_I2C1_ACCEN0_EN3_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN4 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN4_POS                                        RBA_REG_I2C_UL(4)
#define RBA_REG_I2C1_ACCEN0_EN4_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN5 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN5_POS                                        RBA_REG_I2C_UL(5)
#define RBA_REG_I2C1_ACCEN0_EN5_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN6 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN6_POS                                        RBA_REG_I2C_UL(6)
#define RBA_REG_I2C1_ACCEN0_EN6_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN7 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN7_POS                                        RBA_REG_I2C_UL(7)
#define RBA_REG_I2C1_ACCEN0_EN7_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN8 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN8_POS                                        RBA_REG_I2C_UL(8)
#define RBA_REG_I2C1_ACCEN0_EN8_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN9 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN9_POS                                        RBA_REG_I2C_UL(9)
#define RBA_REG_I2C1_ACCEN0_EN9_LEN                                        RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN10 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN10_POS                                       RBA_REG_I2C_UL(10)
#define RBA_REG_I2C1_ACCEN0_EN10_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN11 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN11_POS                                       RBA_REG_I2C_UL(11)
#define RBA_REG_I2C1_ACCEN0_EN11_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN12 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN12_POS                                       RBA_REG_I2C_UL(12)
#define RBA_REG_I2C1_ACCEN0_EN12_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN13 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN13_POS                                       RBA_REG_I2C_UL(13)
#define RBA_REG_I2C1_ACCEN0_EN13_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN14 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN14_POS                                       RBA_REG_I2C_UL(14)
#define RBA_REG_I2C1_ACCEN0_EN14_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN15 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN15_POS                                       RBA_REG_I2C_UL(15)
#define RBA_REG_I2C1_ACCEN0_EN15_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN16 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN16_POS                                       RBA_REG_I2C_UL(16)
#define RBA_REG_I2C1_ACCEN0_EN16_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN17 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN17_POS                                       RBA_REG_I2C_UL(17)
#define RBA_REG_I2C1_ACCEN0_EN17_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN18 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN18_POS                                       RBA_REG_I2C_UL(18)
#define RBA_REG_I2C1_ACCEN0_EN18_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN19 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN19_POS                                       RBA_REG_I2C_UL(19)
#define RBA_REG_I2C1_ACCEN0_EN19_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN20 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN20_POS                                       RBA_REG_I2C_UL(20)
#define RBA_REG_I2C1_ACCEN0_EN20_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN21 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN21_POS                                       RBA_REG_I2C_UL(21)
#define RBA_REG_I2C1_ACCEN0_EN21_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN22 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN22_POS                                       RBA_REG_I2C_UL(22)
#define RBA_REG_I2C1_ACCEN0_EN22_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN23 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN23_POS                                       RBA_REG_I2C_UL(23)
#define RBA_REG_I2C1_ACCEN0_EN23_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN24 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN24_POS                                       RBA_REG_I2C_UL(24)
#define RBA_REG_I2C1_ACCEN0_EN24_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN25 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN25_POS                                       RBA_REG_I2C_UL(25)
#define RBA_REG_I2C1_ACCEN0_EN25_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN26 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN26_POS                                       RBA_REG_I2C_UL(26)
#define RBA_REG_I2C1_ACCEN0_EN26_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN27 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN27_POS                                       RBA_REG_I2C_UL(27)
#define RBA_REG_I2C1_ACCEN0_EN27_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN28 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN28_POS                                       RBA_REG_I2C_UL(28)
#define RBA_REG_I2C1_ACCEN0_EN28_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN29 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN29_POS                                       RBA_REG_I2C_UL(29)
#define RBA_REG_I2C1_ACCEN0_EN29_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN30 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN30_POS                                       RBA_REG_I2C_UL(30)
#define RBA_REG_I2C1_ACCEN0_EN30_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN0_EN31 (RW) */
#define RBA_REG_I2C1_ACCEN0_EN31_POS                                       RBA_REG_I2C_UL(31)
#define RBA_REG_I2C1_ACCEN0_EN31_LEN                                       RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_ACCEN1_RES (R) */
#define RBA_REG_I2C1_ACCEN1_RES_POS                                        RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_ACCEN1_RES_LEN                                        RBA_REG_I2C_UL(32)

/* RBA_REG_I2C1_KRST0_RST (RWH) */
#define RBA_REG_I2C1_KRST0_RST_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_KRST0_RST_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_KRST0_RSTSTAT (RH) */
#define RBA_REG_I2C1_KRST0_RSTSTAT_POS                                     RBA_REG_I2C_UL(1)
#define RBA_REG_I2C1_KRST0_RSTSTAT_LEN                                     RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_KRST1_RST (RWH) */
#define RBA_REG_I2C1_KRST1_RST_POS                                         RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_KRST1_RST_LEN                                         RBA_REG_I2C_UL(1)

/* RBA_REG_I2C1_KRSTCLR_CLR (W) */
#define RBA_REG_I2C1_KRSTCLR_CLR_POS                                       RBA_REG_I2C_UL(0)
#define RBA_REG_I2C1_KRSTCLR_CLR_LEN                                       RBA_REG_I2C_UL(1)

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
