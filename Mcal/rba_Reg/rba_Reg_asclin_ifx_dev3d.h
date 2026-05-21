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

 #ifndef RBA_ASCLIN_IFX_DEV3D_H
 #define RBA_ASCLIN_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_ASCLIN_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module ASCLIN on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             //[0xF0000700] : Clock Control Register
    volatile uint32 IOCR;                                            //[0xF0000704] : Input and Output Control Register
    volatile uint32 ID;                                              //[0xF0000708] : Module Identification Register
    volatile uint32 TXFIFOCON;                                       //[0xF000070C] : TX FIFO Configuration Register
    volatile uint32 RXFIFOCON;                                       //[0xF0000710] : RX FIFO Configuration Register
    volatile uint32 BITCON;                                          //[0xF0000714] : Bit Configuration Register
    volatile uint32 FRAMECON;                                        //[0xF0000718] : Frame Control Register
    volatile uint32 DATCON;                                          //[0xF000071C] : Data Configuration Register
    volatile uint32 BRG;                                             //[0xF0000720] : Baud Rate Generation Register
    volatile uint32 BRD;                                             //[0xF0000724] : Baud Rate Detection Register
    volatile uint32 LINCON;                                          //[0xF0000728] : LIN Control Register
    volatile uint32 LINBTIMER;                                       //[0xF000072C] : LIN Break Timer Register
    volatile uint32 LINHTIMER;                                       //[0xF0000730] : LIN Header Timer Register
    volatile uint32 FLAGS;                                           //[0xF0000734] : Flags Register
    volatile uint32 FLAGSSET;                                        //[0xF0000738] : Flags Set Register
    volatile uint32 FLAGSCLEAR;                                      //[0xF000073C] : Flags Clear Register
    volatile uint32 FLAGSENABLE;                                     //[0xF0000740] : Flags Enable Register
    volatile uint32 TXDATA;                                          //[0xF0000744] : Transmit Data Register
    volatile uint32 RXDATA;                                          //[0xF0000748] : Receive Data Register
    volatile uint32 CSR;                                             //[0xF000074C] : Clock Selection Register
    volatile uint32 RXDATAD;                                         //[0xF0000750] : Receive Data Debug Register
    volatile uint32 RESERVED0[37];                                   //[0xF0000754...0xF00007E7] : reserved space
    volatile uint32 OCS;                                             //[0xF00007E8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF00007EC] : Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF00007F0] : Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF00007F4] : Kernel Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF00007F8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF00007FC] : Access Enable Register 0
} rba_Reg_ASCLIN_tst;

typedef rba_Reg_ASCLIN_tst ASCLIN_RegMap_t;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_ASCLIN_tst ASCLIN0       RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_ASCLIN_tst ASCLIN1       RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_ASCLIN_tst ASCLIN2       RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_ASCLIN_tst ASCLIN3       RBA_REG_ATTR_MEM_ZBSS_SECTION;
extern rba_Reg_ASCLIN_tst ASCLIN[4]     RBA_REG_ATTR_MEM_ZBSS_SECTION;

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

/* RBA_REG_ASCLIN_CLC_DISR (RW) */
#define RBA_REG_ASCLIN_CLC_DISR_POS                                        RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_CLC_DISR_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_CLC_DISS (RH) */
#define RBA_REG_ASCLIN_CLC_DISS_POS                                        RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN_CLC_DISS_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_CLC_EDIS (RW) */
#define RBA_REG_ASCLIN_CLC_EDIS_POS                                        RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN_CLC_EDIS_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_IOCR_ALTI (RW) */
#define RBA_REG_ASCLIN_IOCR_ALTI_POS                                       RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_IOCR_ALTI_LEN                                       RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN_IOCR_DEPTH (RW) */
#define RBA_REG_ASCLIN_IOCR_DEPTH_POS                                      RBA_REG_ASCLIN_UL(4)
#define RBA_REG_ASCLIN_IOCR_DEPTH_LEN                                      RBA_REG_ASCLIN_UL(6)

/* RBA_REG_ASCLIN_IOCR_CTS (RW) */
#define RBA_REG_ASCLIN_IOCR_CTS_POS                                        RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_IOCR_CTS_LEN                                        RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN_IOCR_RCPOL (RW) */
#define RBA_REG_ASCLIN_IOCR_RCPOL_POS                                      RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN_IOCR_RCPOL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_IOCR_CPOL (RW) */
#define RBA_REG_ASCLIN_IOCR_CPOL_POS                                       RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN_IOCR_CPOL_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_IOCR_SPOL (RW) */
#define RBA_REG_ASCLIN_IOCR_SPOL_POS                                       RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN_IOCR_SPOL_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_IOCR_LB (RW) */
#define RBA_REG_ASCLIN_IOCR_LB_POS                                         RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN_IOCR_LB_LEN                                         RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_IOCR_CTSEN (RW) */
#define RBA_REG_ASCLIN_IOCR_CTSEN_POS                                      RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN_IOCR_CTSEN_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_IOCR_RXM (RH) */
#define RBA_REG_ASCLIN_IOCR_RXM_POS                                        RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN_IOCR_RXM_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_IOCR_TXM (RH) */
#define RBA_REG_ASCLIN_IOCR_TXM_POS                                        RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN_IOCR_TXM_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ID_MODREV (R) */
#define RBA_REG_ASCLIN_ID_MODREV_POS                                       RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_ID_MODREV_LEN                                       RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN_ID_MODTYPE (R) */
#define RBA_REG_ASCLIN_ID_MODTYPE_POS                                      RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN_ID_MODTYPE_LEN                                      RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN_ID_MODNUMBER (R) */
#define RBA_REG_ASCLIN_ID_MODNUMBER_POS                                    RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_ID_MODNUMBER_LEN                                    RBA_REG_ASCLIN_UL(16)

/* RBA_REG_ASCLIN_TXFIFOCON_FLUSH (W) */
#define RBA_REG_ASCLIN_TXFIFOCON_FLUSH_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_TXFIFOCON_FLUSH_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_TXFIFOCON_ENO (RW) */
#define RBA_REG_ASCLIN_TXFIFOCON_ENO_POS                                   RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN_TXFIFOCON_ENO_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_TXFIFOCON_INW (RW) */
#define RBA_REG_ASCLIN_TXFIFOCON_INW_POS                                   RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN_TXFIFOCON_INW_LEN                                   RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN_TXFIFOCON_INTLEVEL (RW) */
#define RBA_REG_ASCLIN_TXFIFOCON_INTLEVEL_POS                              RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN_TXFIFOCON_INTLEVEL_LEN                              RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN_TXFIFOCON_FILL (RH) */
#define RBA_REG_ASCLIN_TXFIFOCON_FILL_POS                                  RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_TXFIFOCON_FILL_LEN                                  RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN_RXFIFOCON_FLUSH (W) */
#define RBA_REG_ASCLIN_RXFIFOCON_FLUSH_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_RXFIFOCON_FLUSH_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_RXFIFOCON_ENI (RWH) */
#define RBA_REG_ASCLIN_RXFIFOCON_ENI_POS                                   RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN_RXFIFOCON_ENI_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_RXFIFOCON_OUTW (RW) */
#define RBA_REG_ASCLIN_RXFIFOCON_OUTW_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN_RXFIFOCON_OUTW_LEN                                  RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN_RXFIFOCON_INTLEVEL (RW) */
#define RBA_REG_ASCLIN_RXFIFOCON_INTLEVEL_POS                              RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN_RXFIFOCON_INTLEVEL_LEN                              RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN_RXFIFOCON_FILL (RH) */
#define RBA_REG_ASCLIN_RXFIFOCON_FILL_POS                                  RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_RXFIFOCON_FILL_LEN                                  RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN_RXFIFOCON_BUF (RW) */
#define RBA_REG_ASCLIN_RXFIFOCON_BUF_POS                                   RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN_RXFIFOCON_BUF_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_BITCON_PRESCALER (RW) */
#define RBA_REG_ASCLIN_BITCON_PRESCALER_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_BITCON_PRESCALER_LEN                                RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN_BITCON_OVERSAMPLING (RW) */
#define RBA_REG_ASCLIN_BITCON_OVERSAMPLING_POS                             RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_BITCON_OVERSAMPLING_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN_BITCON_SAMPLEPOINT (RW) */
#define RBA_REG_ASCLIN_BITCON_SAMPLEPOINT_POS                              RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN_BITCON_SAMPLEPOINT_LEN                              RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN_BITCON_SM (RW) */
#define RBA_REG_ASCLIN_BITCON_SM_POS                                       RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN_BITCON_SM_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FRAMECON_IDLE (RW) */
#define RBA_REG_ASCLIN_FRAMECON_IDLE_POS                                   RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN_FRAMECON_IDLE_LEN                                   RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN_FRAMECON_STOP (RW) */
#define RBA_REG_ASCLIN_FRAMECON_STOP_POS                                   RBA_REG_ASCLIN_UL(9)
#define RBA_REG_ASCLIN_FRAMECON_STOP_LEN                                   RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN_FRAMECON_LEAD (RW) */
#define RBA_REG_ASCLIN_FRAMECON_LEAD_POS                                   RBA_REG_ASCLIN_UL(12)
#define RBA_REG_ASCLIN_FRAMECON_LEAD_LEN                                   RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN_FRAMECON_MODE (RW) */
#define RBA_REG_ASCLIN_FRAMECON_MODE_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_FRAMECON_MODE_LEN                                   RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN_FRAMECON_MSB (RW) */
#define RBA_REG_ASCLIN_FRAMECON_MSB_POS                                    RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN_FRAMECON_MSB_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FRAMECON_CEN (RW) */
#define RBA_REG_ASCLIN_FRAMECON_CEN_POS                                    RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN_FRAMECON_CEN_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FRAMECON_PEN (RW) */
#define RBA_REG_ASCLIN_FRAMECON_PEN_POS                                    RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN_FRAMECON_PEN_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FRAMECON_ODD (RW) */
#define RBA_REG_ASCLIN_FRAMECON_ODD_POS                                    RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN_FRAMECON_ODD_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_DATCON_DATLEN (RW) */
#define RBA_REG_ASCLIN_DATCON_DATLEN_POS                                   RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_DATCON_DATLEN_LEN                                   RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN_DATCON_HO (RW) */
#define RBA_REG_ASCLIN_DATCON_HO_POS                                       RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN_DATCON_HO_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_DATCON_RM (RW) */
#define RBA_REG_ASCLIN_DATCON_RM_POS                                       RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN_DATCON_RM_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_DATCON_CSM (RW) */
#define RBA_REG_ASCLIN_DATCON_CSM_POS                                      RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN_DATCON_CSM_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_DATCON_RESPONSE (RW) */
#define RBA_REG_ASCLIN_DATCON_RESPONSE_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_DATCON_RESPONSE_LEN                                 RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN_BRG_DENOMINATOR (RW) */
#define RBA_REG_ASCLIN_BRG_DENOMINATOR_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_BRG_DENOMINATOR_LEN                                 RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN_BRG_NUMERATOR (RW) */
#define RBA_REG_ASCLIN_BRG_NUMERATOR_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_BRG_NUMERATOR_LEN                                   RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN_BRD_LOWERLIMIT (RW) */
#define RBA_REG_ASCLIN_BRD_LOWERLIMIT_POS                                  RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_BRD_LOWERLIMIT_LEN                                  RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN_BRD_UPPERLIMIT (RW) */
#define RBA_REG_ASCLIN_BRD_UPPERLIMIT_POS                                  RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN_BRD_UPPERLIMIT_LEN                                  RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN_BRD_MEASURED (RH) */
#define RBA_REG_ASCLIN_BRD_MEASURED_POS                                    RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_BRD_MEASURED_LEN                                    RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN_LINCON_CSI (RW) */
#define RBA_REG_ASCLIN_LINCON_CSI_POS                                      RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN_LINCON_CSI_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_LINCON_CSEN (RW) */
#define RBA_REG_ASCLIN_LINCON_CSEN_POS                                     RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN_LINCON_CSEN_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_LINCON_MS (RW) */
#define RBA_REG_ASCLIN_LINCON_MS_POS                                       RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN_LINCON_MS_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_LINCON_ABD (RW) */
#define RBA_REG_ASCLIN_LINCON_ABD_POS                                      RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN_LINCON_ABD_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_LINBTIMER_BREAK (RW) */
#define RBA_REG_ASCLIN_LINBTIMER_BREAK_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_LINBTIMER_BREAK_LEN                                 RBA_REG_ASCLIN_UL(6)

/* RBA_REG_ASCLIN_LINHTIMER_HEADER (RW) */
#define RBA_REG_ASCLIN_LINHTIMER_HEADER_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_LINHTIMER_HEADER_LEN                                RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN_FLAGS_TH (RH) */
#define RBA_REG_ASCLIN_FLAGS_TH_POS                                        RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_FLAGS_TH_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_TR (RH) */
#define RBA_REG_ASCLIN_FLAGS_TR_POS                                        RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN_FLAGS_TR_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_RH (RH) */
#define RBA_REG_ASCLIN_FLAGS_RH_POS                                        RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN_FLAGS_RH_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_RR (RH) */
#define RBA_REG_ASCLIN_FLAGS_RR_POS                                        RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN_FLAGS_RR_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_FED (RH) */
#define RBA_REG_ASCLIN_FLAGS_FED_POS                                       RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN_FLAGS_FED_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_RED (RH) */
#define RBA_REG_ASCLIN_FLAGS_RED_POS                                       RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN_FLAGS_RED_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_TWRQ (RH) */
#define RBA_REG_ASCLIN_FLAGS_TWRQ_POS                                      RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN_FLAGS_TWRQ_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_THRQ (RH) */
#define RBA_REG_ASCLIN_FLAGS_THRQ_POS                                      RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN_FLAGS_THRQ_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_TRRQ (RH) */
#define RBA_REG_ASCLIN_FLAGS_TRRQ_POS                                      RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN_FLAGS_TRRQ_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_PE (RH) */
#define RBA_REG_ASCLIN_FLAGS_PE_POS                                        RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_FLAGS_PE_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_TC (RH) */
#define RBA_REG_ASCLIN_FLAGS_TC_POS                                        RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN_FLAGS_TC_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_FE (RH) */
#define RBA_REG_ASCLIN_FLAGS_FE_POS                                        RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN_FLAGS_FE_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_HT (RH) */
#define RBA_REG_ASCLIN_FLAGS_HT_POS                                        RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN_FLAGS_HT_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_RT (RH) */
#define RBA_REG_ASCLIN_FLAGS_RT_POS                                        RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN_FLAGS_RT_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_BD (RH) */
#define RBA_REG_ASCLIN_FLAGS_BD_POS                                        RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN_FLAGS_BD_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_LP (RH) */
#define RBA_REG_ASCLIN_FLAGS_LP_POS                                        RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN_FLAGS_LP_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_LA (RH) */
#define RBA_REG_ASCLIN_FLAGS_LA_POS                                        RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN_FLAGS_LA_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_LC (RH) */
#define RBA_REG_ASCLIN_FLAGS_LC_POS                                        RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN_FLAGS_LC_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_CE (RH) */
#define RBA_REG_ASCLIN_FLAGS_CE_POS                                        RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN_FLAGS_CE_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_RFO (RH) */
#define RBA_REG_ASCLIN_FLAGS_RFO_POS                                       RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN_FLAGS_RFO_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_RFU (RH) */
#define RBA_REG_ASCLIN_FLAGS_RFU_POS                                       RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN_FLAGS_RFU_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_RFL (RH) */
#define RBA_REG_ASCLIN_FLAGS_RFL_POS                                       RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN_FLAGS_RFL_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_TFO (RH) */
#define RBA_REG_ASCLIN_FLAGS_TFO_POS                                       RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN_FLAGS_TFO_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGS_TFL (RH) */
#define RBA_REG_ASCLIN_FLAGS_TFL_POS                                       RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN_FLAGS_TFL_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_THS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_THS_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_FLAGSSET_THS_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_TRS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_TRS_POS                                    RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN_FLAGSSET_TRS_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_RHS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_RHS_POS                                    RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN_FLAGSSET_RHS_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_RRS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_RRS_POS                                    RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN_FLAGSSET_RRS_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_FEDS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_FEDS_POS                                   RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN_FLAGSSET_FEDS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_REDS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_REDS_POS                                   RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN_FLAGSSET_REDS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_TWRQS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_TWRQS_POS                                  RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN_FLAGSSET_TWRQS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_THRQS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_THRQS_POS                                  RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN_FLAGSSET_THRQS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_TRRQS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_TRRQS_POS                                  RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN_FLAGSSET_TRRQS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_PES (W) */
#define RBA_REG_ASCLIN_FLAGSSET_PES_POS                                    RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_FLAGSSET_PES_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_TCS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_TCS_POS                                    RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN_FLAGSSET_TCS_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_FES (W) */
#define RBA_REG_ASCLIN_FLAGSSET_FES_POS                                    RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN_FLAGSSET_FES_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_HTS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_HTS_POS                                    RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN_FLAGSSET_HTS_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_RTS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_RTS_POS                                    RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN_FLAGSSET_RTS_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_BDS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_BDS_POS                                    RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN_FLAGSSET_BDS_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_LPS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_LPS_POS                                    RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN_FLAGSSET_LPS_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_LAS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_LAS_POS                                    RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN_FLAGSSET_LAS_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_LCS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_LCS_POS                                    RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN_FLAGSSET_LCS_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_CES (W) */
#define RBA_REG_ASCLIN_FLAGSSET_CES_POS                                    RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN_FLAGSSET_CES_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_RFOS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_RFOS_POS                                   RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN_FLAGSSET_RFOS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_RFUS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_RFUS_POS                                   RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN_FLAGSSET_RFUS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_RFLS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_RFLS_POS                                   RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN_FLAGSSET_RFLS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_TFOS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_TFOS_POS                                   RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN_FLAGSSET_TFOS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSSET_TFLS (W) */
#define RBA_REG_ASCLIN_FLAGSSET_TFLS_POS                                   RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN_FLAGSSET_TFLS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_THC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_THC_POS                                  RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_FLAGSCLEAR_THC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_TRC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_TRC_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN_FLAGSCLEAR_TRC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_RHC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_RHC_POS                                  RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN_FLAGSCLEAR_RHC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_RRC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_RRC_POS                                  RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN_FLAGSCLEAR_RRC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_FEDC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_FEDC_POS                                 RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN_FLAGSCLEAR_FEDC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_REDC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_REDC_POS                                 RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN_FLAGSCLEAR_REDC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_TWRQC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_TWRQC_POS                                RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN_FLAGSCLEAR_TWRQC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_THRQC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_THRQC_POS                                RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN_FLAGSCLEAR_THRQC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_TRRQC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_TRRQC_POS                                RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN_FLAGSCLEAR_TRRQC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_PEC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_PEC_POS                                  RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_FLAGSCLEAR_PEC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_TCC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_TCC_POS                                  RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN_FLAGSCLEAR_TCC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_FEC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_FEC_POS                                  RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN_FLAGSCLEAR_FEC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_HTC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_HTC_POS                                  RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN_FLAGSCLEAR_HTC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_RTC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_RTC_POS                                  RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN_FLAGSCLEAR_RTC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_BDC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_BDC_POS                                  RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN_FLAGSCLEAR_BDC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_LPC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_LPC_POS                                  RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN_FLAGSCLEAR_LPC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_LAC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_LAC_POS                                  RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN_FLAGSCLEAR_LAC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_LCC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_LCC_POS                                  RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN_FLAGSCLEAR_LCC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_CEC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_CEC_POS                                  RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN_FLAGSCLEAR_CEC_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_RFOC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_RFOC_POS                                 RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN_FLAGSCLEAR_RFOC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_RFUC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_RFUC_POS                                 RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN_FLAGSCLEAR_RFUC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_RFLC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_RFLC_POS                                 RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN_FLAGSCLEAR_RFLC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_TFOC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_TFOC_POS                                 RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN_FLAGSCLEAR_TFOC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSCLEAR_TFLC (W) */
#define RBA_REG_ASCLIN_FLAGSCLEAR_TFLC_POS                                 RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN_FLAGSCLEAR_TFLC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_THE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_THE_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_FLAGSENABLE_THE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_TRE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_TRE_POS                                 RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN_FLAGSENABLE_TRE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_RHE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_RHE_POS                                 RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN_FLAGSENABLE_RHE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_RRE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_RRE_POS                                 RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN_FLAGSENABLE_RRE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_FEDE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_FEDE_POS                                RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN_FLAGSENABLE_FEDE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_REDE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_REDE_POS                                RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN_FLAGSENABLE_REDE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_PEE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_PEE_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_FLAGSENABLE_PEE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_TCE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_TCE_POS                                 RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN_FLAGSENABLE_TCE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_FEE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_FEE_POS                                 RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN_FLAGSENABLE_FEE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_HTE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_HTE_POS                                 RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN_FLAGSENABLE_HTE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_RTE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_RTE_POS                                 RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN_FLAGSENABLE_RTE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_BDE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_BDE_POS                                 RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN_FLAGSENABLE_BDE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_LPE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_LPE_POS                                 RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN_FLAGSENABLE_LPE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_ABE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_ABE_POS                                 RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN_FLAGSENABLE_ABE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_LCE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_LCE_POS                                 RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN_FLAGSENABLE_LCE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_CEE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_CEE_POS                                 RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN_FLAGSENABLE_CEE_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_RFOE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_RFOE_POS                                RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN_FLAGSENABLE_RFOE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_RFUE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_RFUE_POS                                RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN_FLAGSENABLE_RFUE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_RFLE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_RFLE_POS                                RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN_FLAGSENABLE_RFLE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_TFOE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_TFOE_POS                                RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN_FLAGSENABLE_TFOE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_FLAGSENABLE_TFLE (RW) */
#define RBA_REG_ASCLIN_FLAGSENABLE_TFLE_POS                                RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN_FLAGSENABLE_TFLE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_TXDATA_DATA (W) */
#define RBA_REG_ASCLIN_TXDATA_DATA_POS                                     RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_TXDATA_DATA_LEN                                     RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN_RXDATA_DATA (RH) */
#define RBA_REG_ASCLIN_RXDATA_DATA_POS                                     RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_RXDATA_DATA_LEN                                     RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN_CSR_CLKSEL (RW) */
#define RBA_REG_ASCLIN_CSR_CLKSEL_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_CSR_CLKSEL_LEN                                      RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN_CSR_CON (RH) */
#define RBA_REG_ASCLIN_CSR_CON_POS                                         RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN_CSR_CON_LEN                                         RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_RXDATAD_DATA (RH) */
#define RBA_REG_ASCLIN_RXDATAD_DATA_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_RXDATAD_DATA_LEN                                    RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN_OCS_SUS (RW) */
#define RBA_REG_ASCLIN_OCS_SUS_POS                                         RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN_OCS_SUS_LEN                                         RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN_OCS_SUS_P (W) */
#define RBA_REG_ASCLIN_OCS_SUS_P_POS                                       RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN_OCS_SUS_P_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_OCS_SUSSTA (RH) */
#define RBA_REG_ASCLIN_OCS_SUSSTA_POS                                      RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN_OCS_SUSSTA_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_KRSTCLR_CLR (W) */
#define RBA_REG_ASCLIN_KRSTCLR_CLR_POS                                     RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_KRSTCLR_CLR_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_KRST1_RST (RWH) */
#define RBA_REG_ASCLIN_KRST1_RST_POS                                       RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_KRST1_RST_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_KRST0_RST (RWH) */
#define RBA_REG_ASCLIN_KRST0_RST_POS                                       RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_KRST0_RST_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_KRST0_RSTSTAT (RH) */
#define RBA_REG_ASCLIN_KRST0_RSTSTAT_POS                                   RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN_KRST0_RSTSTAT_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN0 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN0_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN_ACCEN0_EN0_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN1 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN1_POS                                      RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN_ACCEN0_EN1_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN2 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN2_POS                                      RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN_ACCEN0_EN2_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN3 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN3_POS                                      RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN_ACCEN0_EN3_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN4 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN4_POS                                      RBA_REG_ASCLIN_UL(4)
#define RBA_REG_ASCLIN_ACCEN0_EN4_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN5 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN5_POS                                      RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN_ACCEN0_EN5_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN6 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN6_POS                                      RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN_ACCEN0_EN6_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN7 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN7_POS                                      RBA_REG_ASCLIN_UL(7)
#define RBA_REG_ASCLIN_ACCEN0_EN7_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN8 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN8_POS                                      RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN_ACCEN0_EN8_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN9 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN9_POS                                      RBA_REG_ASCLIN_UL(9)
#define RBA_REG_ASCLIN_ACCEN0_EN9_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN10 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN10_POS                                     RBA_REG_ASCLIN_UL(10)
#define RBA_REG_ASCLIN_ACCEN0_EN10_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN11 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN11_POS                                     RBA_REG_ASCLIN_UL(11)
#define RBA_REG_ASCLIN_ACCEN0_EN11_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN12 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN12_POS                                     RBA_REG_ASCLIN_UL(12)
#define RBA_REG_ASCLIN_ACCEN0_EN12_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN13 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN13_POS                                     RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN_ACCEN0_EN13_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN14 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN14_POS                                     RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN_ACCEN0_EN14_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN15 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN15_POS                                     RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN_ACCEN0_EN15_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN16 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN16_POS                                     RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN_ACCEN0_EN16_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN17 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN17_POS                                     RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN_ACCEN0_EN17_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN18 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN18_POS                                     RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN_ACCEN0_EN18_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN19 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN19_POS                                     RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN_ACCEN0_EN19_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN20 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN20_POS                                     RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN_ACCEN0_EN20_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN21 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN21_POS                                     RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN_ACCEN0_EN21_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN22 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN22_POS                                     RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN_ACCEN0_EN22_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN23 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN23_POS                                     RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN_ACCEN0_EN23_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN24 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN24_POS                                     RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN_ACCEN0_EN24_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN25 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN25_POS                                     RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN_ACCEN0_EN25_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN26 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN26_POS                                     RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN_ACCEN0_EN26_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN27 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN27_POS                                     RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN_ACCEN0_EN27_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN28 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN28_POS                                     RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN_ACCEN0_EN28_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN29 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN29_POS                                     RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN_ACCEN0_EN29_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN30 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN30_POS                                     RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN_ACCEN0_EN30_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN_ACCEN0_EN31 (RW) */
#define RBA_REG_ASCLIN_ACCEN0_EN31_POS                                     RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN_ACCEN0_EN31_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_CLC_DISR (RW) */
#define RBA_REG_ASCLIN0_CLC_DISR_POS                                       RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_CLC_DISR_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_CLC_DISS (RH) */
#define RBA_REG_ASCLIN0_CLC_DISS_POS                                       RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN0_CLC_DISS_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_CLC_EDIS (RW) */
#define RBA_REG_ASCLIN0_CLC_EDIS_POS                                       RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN0_CLC_EDIS_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_IOCR_ALTI (RW) */
#define RBA_REG_ASCLIN0_IOCR_ALTI_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_IOCR_ALTI_LEN                                      RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN0_IOCR_DEPTH (RW) */
#define RBA_REG_ASCLIN0_IOCR_DEPTH_POS                                     RBA_REG_ASCLIN_UL(4)
#define RBA_REG_ASCLIN0_IOCR_DEPTH_LEN                                     RBA_REG_ASCLIN_UL(6)

/* RBA_REG_ASCLIN0_IOCR_CTS (RW) */
#define RBA_REG_ASCLIN0_IOCR_CTS_POS                                       RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_IOCR_CTS_LEN                                       RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN0_IOCR_RCPOL (RW) */
#define RBA_REG_ASCLIN0_IOCR_RCPOL_POS                                     RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN0_IOCR_RCPOL_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_IOCR_CPOL (RW) */
#define RBA_REG_ASCLIN0_IOCR_CPOL_POS                                      RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN0_IOCR_CPOL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_IOCR_SPOL (RW) */
#define RBA_REG_ASCLIN0_IOCR_SPOL_POS                                      RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN0_IOCR_SPOL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_IOCR_LB (RW) */
#define RBA_REG_ASCLIN0_IOCR_LB_POS                                        RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN0_IOCR_LB_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_IOCR_CTSEN (RW) */
#define RBA_REG_ASCLIN0_IOCR_CTSEN_POS                                     RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN0_IOCR_CTSEN_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_IOCR_RXM (RH) */
#define RBA_REG_ASCLIN0_IOCR_RXM_POS                                       RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN0_IOCR_RXM_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_IOCR_TXM (RH) */
#define RBA_REG_ASCLIN0_IOCR_TXM_POS                                       RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN0_IOCR_TXM_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ID_MODREV (R) */
#define RBA_REG_ASCLIN0_ID_MODREV_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_ID_MODREV_LEN                                      RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN0_ID_MODTYPE (R) */
#define RBA_REG_ASCLIN0_ID_MODTYPE_POS                                     RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN0_ID_MODTYPE_LEN                                     RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN0_ID_MODNUMBER (R) */
#define RBA_REG_ASCLIN0_ID_MODNUMBER_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_ID_MODNUMBER_LEN                                   RBA_REG_ASCLIN_UL(16)

/* RBA_REG_ASCLIN0_TXFIFOCON_FLUSH (W) */
#define RBA_REG_ASCLIN0_TXFIFOCON_FLUSH_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_TXFIFOCON_FLUSH_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_TXFIFOCON_ENO (RW) */
#define RBA_REG_ASCLIN0_TXFIFOCON_ENO_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN0_TXFIFOCON_ENO_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_TXFIFOCON_INW (RW) */
#define RBA_REG_ASCLIN0_TXFIFOCON_INW_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN0_TXFIFOCON_INW_LEN                                  RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN0_TXFIFOCON_INTLEVEL (RW) */
#define RBA_REG_ASCLIN0_TXFIFOCON_INTLEVEL_POS                             RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN0_TXFIFOCON_INTLEVEL_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN0_TXFIFOCON_FILL (RH) */
#define RBA_REG_ASCLIN0_TXFIFOCON_FILL_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_TXFIFOCON_FILL_LEN                                 RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN0_RXFIFOCON_FLUSH (W) */
#define RBA_REG_ASCLIN0_RXFIFOCON_FLUSH_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_RXFIFOCON_FLUSH_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_RXFIFOCON_ENI (RWH) */
#define RBA_REG_ASCLIN0_RXFIFOCON_ENI_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN0_RXFIFOCON_ENI_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_RXFIFOCON_OUTW (RW) */
#define RBA_REG_ASCLIN0_RXFIFOCON_OUTW_POS                                 RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN0_RXFIFOCON_OUTW_LEN                                 RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN0_RXFIFOCON_INTLEVEL (RW) */
#define RBA_REG_ASCLIN0_RXFIFOCON_INTLEVEL_POS                             RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN0_RXFIFOCON_INTLEVEL_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN0_RXFIFOCON_FILL (RH) */
#define RBA_REG_ASCLIN0_RXFIFOCON_FILL_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_RXFIFOCON_FILL_LEN                                 RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN0_RXFIFOCON_BUF (RW) */
#define RBA_REG_ASCLIN0_RXFIFOCON_BUF_POS                                  RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN0_RXFIFOCON_BUF_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_BITCON_PRESCALER (RW) */
#define RBA_REG_ASCLIN0_BITCON_PRESCALER_POS                               RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_BITCON_PRESCALER_LEN                               RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN0_BITCON_OVERSAMPLING (RW) */
#define RBA_REG_ASCLIN0_BITCON_OVERSAMPLING_POS                            RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_BITCON_OVERSAMPLING_LEN                            RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN0_BITCON_SAMPLEPOINT (RW) */
#define RBA_REG_ASCLIN0_BITCON_SAMPLEPOINT_POS                             RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN0_BITCON_SAMPLEPOINT_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN0_BITCON_SM (RW) */
#define RBA_REG_ASCLIN0_BITCON_SM_POS                                      RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN0_BITCON_SM_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FRAMECON_IDLE (RW) */
#define RBA_REG_ASCLIN0_FRAMECON_IDLE_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN0_FRAMECON_IDLE_LEN                                  RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN0_FRAMECON_STOP (RW) */
#define RBA_REG_ASCLIN0_FRAMECON_STOP_POS                                  RBA_REG_ASCLIN_UL(9)
#define RBA_REG_ASCLIN0_FRAMECON_STOP_LEN                                  RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN0_FRAMECON_LEAD (RW) */
#define RBA_REG_ASCLIN0_FRAMECON_LEAD_POS                                  RBA_REG_ASCLIN_UL(12)
#define RBA_REG_ASCLIN0_FRAMECON_LEAD_LEN                                  RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN0_FRAMECON_MODE (RW) */
#define RBA_REG_ASCLIN0_FRAMECON_MODE_POS                                  RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_FRAMECON_MODE_LEN                                  RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN0_FRAMECON_MSB (RW) */
#define RBA_REG_ASCLIN0_FRAMECON_MSB_POS                                   RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN0_FRAMECON_MSB_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FRAMECON_CEN (RW) */
#define RBA_REG_ASCLIN0_FRAMECON_CEN_POS                                   RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN0_FRAMECON_CEN_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FRAMECON_PEN (RW) */
#define RBA_REG_ASCLIN0_FRAMECON_PEN_POS                                   RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN0_FRAMECON_PEN_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FRAMECON_ODD (RW) */
#define RBA_REG_ASCLIN0_FRAMECON_ODD_POS                                   RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN0_FRAMECON_ODD_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_DATCON_DATLEN (RW) */
#define RBA_REG_ASCLIN0_DATCON_DATLEN_POS                                  RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_DATCON_DATLEN_LEN                                  RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN0_DATCON_HO (RW) */
#define RBA_REG_ASCLIN0_DATCON_HO_POS                                      RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN0_DATCON_HO_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_DATCON_RM (RW) */
#define RBA_REG_ASCLIN0_DATCON_RM_POS                                      RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN0_DATCON_RM_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_DATCON_CSM (RW) */
#define RBA_REG_ASCLIN0_DATCON_CSM_POS                                     RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN0_DATCON_CSM_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_DATCON_RESPONSE (RW) */
#define RBA_REG_ASCLIN0_DATCON_RESPONSE_POS                                RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_DATCON_RESPONSE_LEN                                RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN0_BRG_DENOMINATOR (RW) */
#define RBA_REG_ASCLIN0_BRG_DENOMINATOR_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_BRG_DENOMINATOR_LEN                                RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN0_BRG_NUMERATOR (RW) */
#define RBA_REG_ASCLIN0_BRG_NUMERATOR_POS                                  RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_BRG_NUMERATOR_LEN                                  RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN0_BRD_LOWERLIMIT (RW) */
#define RBA_REG_ASCLIN0_BRD_LOWERLIMIT_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_BRD_LOWERLIMIT_LEN                                 RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN0_BRD_UPPERLIMIT (RW) */
#define RBA_REG_ASCLIN0_BRD_UPPERLIMIT_POS                                 RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN0_BRD_UPPERLIMIT_LEN                                 RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN0_BRD_MEASURED (RH) */
#define RBA_REG_ASCLIN0_BRD_MEASURED_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_BRD_MEASURED_LEN                                   RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN0_LINCON_CSI (RW) */
#define RBA_REG_ASCLIN0_LINCON_CSI_POS                                     RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN0_LINCON_CSI_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_LINCON_CSEN (RW) */
#define RBA_REG_ASCLIN0_LINCON_CSEN_POS                                    RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN0_LINCON_CSEN_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_LINCON_MS (RW) */
#define RBA_REG_ASCLIN0_LINCON_MS_POS                                      RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN0_LINCON_MS_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_LINCON_ABD (RW) */
#define RBA_REG_ASCLIN0_LINCON_ABD_POS                                     RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN0_LINCON_ABD_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_LINBTIMER_BREAK (RW) */
#define RBA_REG_ASCLIN0_LINBTIMER_BREAK_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_LINBTIMER_BREAK_LEN                                RBA_REG_ASCLIN_UL(6)

/* RBA_REG_ASCLIN0_LINHTIMER_HEADER (RW) */
#define RBA_REG_ASCLIN0_LINHTIMER_HEADER_POS                               RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_LINHTIMER_HEADER_LEN                               RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN0_FLAGS_TH (RH) */
#define RBA_REG_ASCLIN0_FLAGS_TH_POS                                       RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_FLAGS_TH_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_TR (RH) */
#define RBA_REG_ASCLIN0_FLAGS_TR_POS                                       RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN0_FLAGS_TR_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_RH (RH) */
#define RBA_REG_ASCLIN0_FLAGS_RH_POS                                       RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN0_FLAGS_RH_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_RR (RH) */
#define RBA_REG_ASCLIN0_FLAGS_RR_POS                                       RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN0_FLAGS_RR_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_FED (RH) */
#define RBA_REG_ASCLIN0_FLAGS_FED_POS                                      RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN0_FLAGS_FED_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_RED (RH) */
#define RBA_REG_ASCLIN0_FLAGS_RED_POS                                      RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN0_FLAGS_RED_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_TWRQ (RH) */
#define RBA_REG_ASCLIN0_FLAGS_TWRQ_POS                                     RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN0_FLAGS_TWRQ_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_THRQ (RH) */
#define RBA_REG_ASCLIN0_FLAGS_THRQ_POS                                     RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN0_FLAGS_THRQ_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_TRRQ (RH) */
#define RBA_REG_ASCLIN0_FLAGS_TRRQ_POS                                     RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN0_FLAGS_TRRQ_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_PE (RH) */
#define RBA_REG_ASCLIN0_FLAGS_PE_POS                                       RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_FLAGS_PE_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_TC (RH) */
#define RBA_REG_ASCLIN0_FLAGS_TC_POS                                       RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN0_FLAGS_TC_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_FE (RH) */
#define RBA_REG_ASCLIN0_FLAGS_FE_POS                                       RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN0_FLAGS_FE_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_HT (RH) */
#define RBA_REG_ASCLIN0_FLAGS_HT_POS                                       RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN0_FLAGS_HT_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_RT (RH) */
#define RBA_REG_ASCLIN0_FLAGS_RT_POS                                       RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN0_FLAGS_RT_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_BD (RH) */
#define RBA_REG_ASCLIN0_FLAGS_BD_POS                                       RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN0_FLAGS_BD_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_LP (RH) */
#define RBA_REG_ASCLIN0_FLAGS_LP_POS                                       RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN0_FLAGS_LP_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_LA (RH) */
#define RBA_REG_ASCLIN0_FLAGS_LA_POS                                       RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN0_FLAGS_LA_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_LC (RH) */
#define RBA_REG_ASCLIN0_FLAGS_LC_POS                                       RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN0_FLAGS_LC_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_CE (RH) */
#define RBA_REG_ASCLIN0_FLAGS_CE_POS                                       RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN0_FLAGS_CE_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_RFO (RH) */
#define RBA_REG_ASCLIN0_FLAGS_RFO_POS                                      RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN0_FLAGS_RFO_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_RFU (RH) */
#define RBA_REG_ASCLIN0_FLAGS_RFU_POS                                      RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN0_FLAGS_RFU_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_RFL (RH) */
#define RBA_REG_ASCLIN0_FLAGS_RFL_POS                                      RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN0_FLAGS_RFL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_TFO (RH) */
#define RBA_REG_ASCLIN0_FLAGS_TFO_POS                                      RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN0_FLAGS_TFO_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGS_TFL (RH) */
#define RBA_REG_ASCLIN0_FLAGS_TFL_POS                                      RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN0_FLAGS_TFL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_THS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_THS_POS                                   RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_FLAGSSET_THS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_TRS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_TRS_POS                                   RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN0_FLAGSSET_TRS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_RHS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_RHS_POS                                   RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN0_FLAGSSET_RHS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_RRS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_RRS_POS                                   RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN0_FLAGSSET_RRS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_FEDS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_FEDS_POS                                  RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN0_FLAGSSET_FEDS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_REDS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_REDS_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN0_FLAGSSET_REDS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_TWRQS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_TWRQS_POS                                 RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN0_FLAGSSET_TWRQS_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_THRQS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_THRQS_POS                                 RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN0_FLAGSSET_THRQS_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_TRRQS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_TRRQS_POS                                 RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN0_FLAGSSET_TRRQS_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_PES (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_PES_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_FLAGSSET_PES_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_TCS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_TCS_POS                                   RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN0_FLAGSSET_TCS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_FES (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_FES_POS                                   RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN0_FLAGSSET_FES_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_HTS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_HTS_POS                                   RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN0_FLAGSSET_HTS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_RTS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_RTS_POS                                   RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN0_FLAGSSET_RTS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_BDS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_BDS_POS                                   RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN0_FLAGSSET_BDS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_LPS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_LPS_POS                                   RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN0_FLAGSSET_LPS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_LAS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_LAS_POS                                   RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN0_FLAGSSET_LAS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_LCS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_LCS_POS                                   RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN0_FLAGSSET_LCS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_CES (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_CES_POS                                   RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN0_FLAGSSET_CES_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_RFOS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_RFOS_POS                                  RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN0_FLAGSSET_RFOS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_RFUS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_RFUS_POS                                  RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN0_FLAGSSET_RFUS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_RFLS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_RFLS_POS                                  RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN0_FLAGSSET_RFLS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_TFOS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_TFOS_POS                                  RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN0_FLAGSSET_TFOS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSSET_TFLS (W) */
#define RBA_REG_ASCLIN0_FLAGSSET_TFLS_POS                                  RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN0_FLAGSSET_TFLS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_THC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_THC_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_THC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_TRC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_TRC_POS                                 RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_TRC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_RHC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_RHC_POS                                 RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_RHC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_RRC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_RRC_POS                                 RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_RRC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_FEDC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_FEDC_POS                                RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_FEDC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_REDC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_REDC_POS                                RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_REDC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_TWRQC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_TWRQC_POS                               RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_TWRQC_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_THRQC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_THRQC_POS                               RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_THRQC_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_TRRQC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_TRRQC_POS                               RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_TRRQC_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_PEC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_PEC_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_PEC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_TCC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_TCC_POS                                 RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_TCC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_FEC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_FEC_POS                                 RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_FEC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_HTC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_HTC_POS                                 RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_HTC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_RTC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_RTC_POS                                 RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_RTC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_BDC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_BDC_POS                                 RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_BDC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_LPC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_LPC_POS                                 RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_LPC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_LAC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_LAC_POS                                 RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_LAC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_LCC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_LCC_POS                                 RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_LCC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_CEC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_CEC_POS                                 RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_CEC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_RFOC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_RFOC_POS                                RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_RFOC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_RFUC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_RFUC_POS                                RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_RFUC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_RFLC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_RFLC_POS                                RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_RFLC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_TFOC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_TFOC_POS                                RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_TFOC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSCLEAR_TFLC (W) */
#define RBA_REG_ASCLIN0_FLAGSCLEAR_TFLC_POS                                RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN0_FLAGSCLEAR_TFLC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_THE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_THE_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_FLAGSENABLE_THE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_TRE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_TRE_POS                                RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN0_FLAGSENABLE_TRE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_RHE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_RHE_POS                                RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN0_FLAGSENABLE_RHE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_RRE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_RRE_POS                                RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN0_FLAGSENABLE_RRE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_FEDE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_FEDE_POS                               RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN0_FLAGSENABLE_FEDE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_REDE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_REDE_POS                               RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN0_FLAGSENABLE_REDE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_PEE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_PEE_POS                                RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_FLAGSENABLE_PEE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_TCE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_TCE_POS                                RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN0_FLAGSENABLE_TCE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_FEE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_FEE_POS                                RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN0_FLAGSENABLE_FEE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_HTE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_HTE_POS                                RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN0_FLAGSENABLE_HTE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_RTE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_RTE_POS                                RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN0_FLAGSENABLE_RTE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_BDE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_BDE_POS                                RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN0_FLAGSENABLE_BDE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_LPE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_LPE_POS                                RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN0_FLAGSENABLE_LPE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_ABE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_ABE_POS                                RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN0_FLAGSENABLE_ABE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_LCE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_LCE_POS                                RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN0_FLAGSENABLE_LCE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_CEE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_CEE_POS                                RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN0_FLAGSENABLE_CEE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_RFOE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_RFOE_POS                               RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN0_FLAGSENABLE_RFOE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_RFUE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_RFUE_POS                               RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN0_FLAGSENABLE_RFUE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_RFLE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_RFLE_POS                               RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN0_FLAGSENABLE_RFLE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_TFOE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_TFOE_POS                               RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN0_FLAGSENABLE_TFOE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_FLAGSENABLE_TFLE (RW) */
#define RBA_REG_ASCLIN0_FLAGSENABLE_TFLE_POS                               RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN0_FLAGSENABLE_TFLE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_TXDATA_DATA (W) */
#define RBA_REG_ASCLIN0_TXDATA_DATA_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_TXDATA_DATA_LEN                                    RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN0_RXDATA_DATA (RH) */
#define RBA_REG_ASCLIN0_RXDATA_DATA_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_RXDATA_DATA_LEN                                    RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN0_CSR_CLKSEL (RW) */
#define RBA_REG_ASCLIN0_CSR_CLKSEL_POS                                     RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_CSR_CLKSEL_LEN                                     RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN0_CSR_CON (RH) */
#define RBA_REG_ASCLIN0_CSR_CON_POS                                        RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN0_CSR_CON_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_RXDATAD_DATA (RH) */
#define RBA_REG_ASCLIN0_RXDATAD_DATA_POS                                   RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_RXDATAD_DATA_LEN                                   RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN0_OCS_SUS (RW) */
#define RBA_REG_ASCLIN0_OCS_SUS_POS                                        RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN0_OCS_SUS_LEN                                        RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN0_OCS_SUS_P (W) */
#define RBA_REG_ASCLIN0_OCS_SUS_P_POS                                      RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN0_OCS_SUS_P_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_OCS_SUSSTA (RH) */
#define RBA_REG_ASCLIN0_OCS_SUSSTA_POS                                     RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN0_OCS_SUSSTA_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_KRSTCLR_CLR (W) */
#define RBA_REG_ASCLIN0_KRSTCLR_CLR_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_KRSTCLR_CLR_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_KRST1_RST (RWH) */
#define RBA_REG_ASCLIN0_KRST1_RST_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_KRST1_RST_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_KRST0_RST (RWH) */
#define RBA_REG_ASCLIN0_KRST0_RST_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_KRST0_RST_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_KRST0_RSTSTAT (RH) */
#define RBA_REG_ASCLIN0_KRST0_RSTSTAT_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN0_KRST0_RSTSTAT_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN0 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN0_POS                                     RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN0_ACCEN0_EN0_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN1 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN1_POS                                     RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN0_ACCEN0_EN1_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN2 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN2_POS                                     RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN0_ACCEN0_EN2_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN3 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN3_POS                                     RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN0_ACCEN0_EN3_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN4 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN4_POS                                     RBA_REG_ASCLIN_UL(4)
#define RBA_REG_ASCLIN0_ACCEN0_EN4_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN5 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN5_POS                                     RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN0_ACCEN0_EN5_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN6 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN6_POS                                     RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN0_ACCEN0_EN6_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN7 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN7_POS                                     RBA_REG_ASCLIN_UL(7)
#define RBA_REG_ASCLIN0_ACCEN0_EN7_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN8 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN8_POS                                     RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN0_ACCEN0_EN8_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN9 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN9_POS                                     RBA_REG_ASCLIN_UL(9)
#define RBA_REG_ASCLIN0_ACCEN0_EN9_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN10 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN10_POS                                    RBA_REG_ASCLIN_UL(10)
#define RBA_REG_ASCLIN0_ACCEN0_EN10_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN11 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN11_POS                                    RBA_REG_ASCLIN_UL(11)
#define RBA_REG_ASCLIN0_ACCEN0_EN11_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN12 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN12_POS                                    RBA_REG_ASCLIN_UL(12)
#define RBA_REG_ASCLIN0_ACCEN0_EN12_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN13 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN13_POS                                    RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN0_ACCEN0_EN13_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN14 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN14_POS                                    RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN0_ACCEN0_EN14_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN15 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN15_POS                                    RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN0_ACCEN0_EN15_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN16 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN16_POS                                    RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN0_ACCEN0_EN16_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN17 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN17_POS                                    RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN0_ACCEN0_EN17_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN18 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN18_POS                                    RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN0_ACCEN0_EN18_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN19 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN19_POS                                    RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN0_ACCEN0_EN19_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN20 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN20_POS                                    RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN0_ACCEN0_EN20_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN21 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN21_POS                                    RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN0_ACCEN0_EN21_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN22 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN22_POS                                    RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN0_ACCEN0_EN22_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN23 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN23_POS                                    RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN0_ACCEN0_EN23_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN24 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN24_POS                                    RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN0_ACCEN0_EN24_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN25 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN25_POS                                    RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN0_ACCEN0_EN25_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN26 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN26_POS                                    RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN0_ACCEN0_EN26_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN27 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN27_POS                                    RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN0_ACCEN0_EN27_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN28 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN28_POS                                    RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN0_ACCEN0_EN28_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN29 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN29_POS                                    RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN0_ACCEN0_EN29_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN30 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN30_POS                                    RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN0_ACCEN0_EN30_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN0_ACCEN0_EN31 (RW) */
#define RBA_REG_ASCLIN0_ACCEN0_EN31_POS                                    RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN0_ACCEN0_EN31_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_CLC_DISR (RW) */
#define RBA_REG_ASCLIN1_CLC_DISR_POS                                       RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_CLC_DISR_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_CLC_DISS (RH) */
#define RBA_REG_ASCLIN1_CLC_DISS_POS                                       RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN1_CLC_DISS_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_CLC_EDIS (RW) */
#define RBA_REG_ASCLIN1_CLC_EDIS_POS                                       RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN1_CLC_EDIS_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_IOCR_ALTI (RW) */
#define RBA_REG_ASCLIN1_IOCR_ALTI_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_IOCR_ALTI_LEN                                      RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN1_IOCR_DEPTH (RW) */
#define RBA_REG_ASCLIN1_IOCR_DEPTH_POS                                     RBA_REG_ASCLIN_UL(4)
#define RBA_REG_ASCLIN1_IOCR_DEPTH_LEN                                     RBA_REG_ASCLIN_UL(6)

/* RBA_REG_ASCLIN1_IOCR_CTS (RW) */
#define RBA_REG_ASCLIN1_IOCR_CTS_POS                                       RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_IOCR_CTS_LEN                                       RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN1_IOCR_RCPOL (RW) */
#define RBA_REG_ASCLIN1_IOCR_RCPOL_POS                                     RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN1_IOCR_RCPOL_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_IOCR_CPOL (RW) */
#define RBA_REG_ASCLIN1_IOCR_CPOL_POS                                      RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN1_IOCR_CPOL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_IOCR_SPOL (RW) */
#define RBA_REG_ASCLIN1_IOCR_SPOL_POS                                      RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN1_IOCR_SPOL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_IOCR_LB (RW) */
#define RBA_REG_ASCLIN1_IOCR_LB_POS                                        RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN1_IOCR_LB_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_IOCR_CTSEN (RW) */
#define RBA_REG_ASCLIN1_IOCR_CTSEN_POS                                     RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN1_IOCR_CTSEN_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_IOCR_RXM (RH) */
#define RBA_REG_ASCLIN1_IOCR_RXM_POS                                       RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN1_IOCR_RXM_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_IOCR_TXM (RH) */
#define RBA_REG_ASCLIN1_IOCR_TXM_POS                                       RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN1_IOCR_TXM_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ID_MODREV (R) */
#define RBA_REG_ASCLIN1_ID_MODREV_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_ID_MODREV_LEN                                      RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN1_ID_MODTYPE (R) */
#define RBA_REG_ASCLIN1_ID_MODTYPE_POS                                     RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN1_ID_MODTYPE_LEN                                     RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN1_ID_MODNUMBER (R) */
#define RBA_REG_ASCLIN1_ID_MODNUMBER_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_ID_MODNUMBER_LEN                                   RBA_REG_ASCLIN_UL(16)

/* RBA_REG_ASCLIN1_TXFIFOCON_FLUSH (W) */
#define RBA_REG_ASCLIN1_TXFIFOCON_FLUSH_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_TXFIFOCON_FLUSH_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_TXFIFOCON_ENO (RW) */
#define RBA_REG_ASCLIN1_TXFIFOCON_ENO_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN1_TXFIFOCON_ENO_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_TXFIFOCON_INW (RW) */
#define RBA_REG_ASCLIN1_TXFIFOCON_INW_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN1_TXFIFOCON_INW_LEN                                  RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN1_TXFIFOCON_INTLEVEL (RW) */
#define RBA_REG_ASCLIN1_TXFIFOCON_INTLEVEL_POS                             RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN1_TXFIFOCON_INTLEVEL_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN1_TXFIFOCON_FILL (RH) */
#define RBA_REG_ASCLIN1_TXFIFOCON_FILL_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_TXFIFOCON_FILL_LEN                                 RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN1_RXFIFOCON_FLUSH (W) */
#define RBA_REG_ASCLIN1_RXFIFOCON_FLUSH_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_RXFIFOCON_FLUSH_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_RXFIFOCON_ENI (RWH) */
#define RBA_REG_ASCLIN1_RXFIFOCON_ENI_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN1_RXFIFOCON_ENI_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_RXFIFOCON_OUTW (RW) */
#define RBA_REG_ASCLIN1_RXFIFOCON_OUTW_POS                                 RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN1_RXFIFOCON_OUTW_LEN                                 RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN1_RXFIFOCON_INTLEVEL (RW) */
#define RBA_REG_ASCLIN1_RXFIFOCON_INTLEVEL_POS                             RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN1_RXFIFOCON_INTLEVEL_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN1_RXFIFOCON_FILL (RH) */
#define RBA_REG_ASCLIN1_RXFIFOCON_FILL_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_RXFIFOCON_FILL_LEN                                 RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN1_RXFIFOCON_BUF (RW) */
#define RBA_REG_ASCLIN1_RXFIFOCON_BUF_POS                                  RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN1_RXFIFOCON_BUF_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_BITCON_PRESCALER (RW) */
#define RBA_REG_ASCLIN1_BITCON_PRESCALER_POS                               RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_BITCON_PRESCALER_LEN                               RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN1_BITCON_OVERSAMPLING (RW) */
#define RBA_REG_ASCLIN1_BITCON_OVERSAMPLING_POS                            RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_BITCON_OVERSAMPLING_LEN                            RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN1_BITCON_SAMPLEPOINT (RW) */
#define RBA_REG_ASCLIN1_BITCON_SAMPLEPOINT_POS                             RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN1_BITCON_SAMPLEPOINT_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN1_BITCON_SM (RW) */
#define RBA_REG_ASCLIN1_BITCON_SM_POS                                      RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN1_BITCON_SM_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FRAMECON_IDLE (RW) */
#define RBA_REG_ASCLIN1_FRAMECON_IDLE_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN1_FRAMECON_IDLE_LEN                                  RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN1_FRAMECON_STOP (RW) */
#define RBA_REG_ASCLIN1_FRAMECON_STOP_POS                                  RBA_REG_ASCLIN_UL(9)
#define RBA_REG_ASCLIN1_FRAMECON_STOP_LEN                                  RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN1_FRAMECON_LEAD (RW) */
#define RBA_REG_ASCLIN1_FRAMECON_LEAD_POS                                  RBA_REG_ASCLIN_UL(12)
#define RBA_REG_ASCLIN1_FRAMECON_LEAD_LEN                                  RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN1_FRAMECON_MODE (RW) */
#define RBA_REG_ASCLIN1_FRAMECON_MODE_POS                                  RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_FRAMECON_MODE_LEN                                  RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN1_FRAMECON_MSB (RW) */
#define RBA_REG_ASCLIN1_FRAMECON_MSB_POS                                   RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN1_FRAMECON_MSB_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FRAMECON_CEN (RW) */
#define RBA_REG_ASCLIN1_FRAMECON_CEN_POS                                   RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN1_FRAMECON_CEN_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FRAMECON_PEN (RW) */
#define RBA_REG_ASCLIN1_FRAMECON_PEN_POS                                   RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN1_FRAMECON_PEN_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FRAMECON_ODD (RW) */
#define RBA_REG_ASCLIN1_FRAMECON_ODD_POS                                   RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN1_FRAMECON_ODD_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_DATCON_DATLEN (RW) */
#define RBA_REG_ASCLIN1_DATCON_DATLEN_POS                                  RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_DATCON_DATLEN_LEN                                  RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN1_DATCON_HO (RW) */
#define RBA_REG_ASCLIN1_DATCON_HO_POS                                      RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN1_DATCON_HO_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_DATCON_RM (RW) */
#define RBA_REG_ASCLIN1_DATCON_RM_POS                                      RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN1_DATCON_RM_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_DATCON_CSM (RW) */
#define RBA_REG_ASCLIN1_DATCON_CSM_POS                                     RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN1_DATCON_CSM_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_DATCON_RESPONSE (RW) */
#define RBA_REG_ASCLIN1_DATCON_RESPONSE_POS                                RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_DATCON_RESPONSE_LEN                                RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN1_BRG_DENOMINATOR (RW) */
#define RBA_REG_ASCLIN1_BRG_DENOMINATOR_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_BRG_DENOMINATOR_LEN                                RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN1_BRG_NUMERATOR (RW) */
#define RBA_REG_ASCLIN1_BRG_NUMERATOR_POS                                  RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_BRG_NUMERATOR_LEN                                  RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN1_BRD_LOWERLIMIT (RW) */
#define RBA_REG_ASCLIN1_BRD_LOWERLIMIT_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_BRD_LOWERLIMIT_LEN                                 RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN1_BRD_UPPERLIMIT (RW) */
#define RBA_REG_ASCLIN1_BRD_UPPERLIMIT_POS                                 RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN1_BRD_UPPERLIMIT_LEN                                 RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN1_BRD_MEASURED (RH) */
#define RBA_REG_ASCLIN1_BRD_MEASURED_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_BRD_MEASURED_LEN                                   RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN1_LINCON_CSI (RW) */
#define RBA_REG_ASCLIN1_LINCON_CSI_POS                                     RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN1_LINCON_CSI_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_LINCON_CSEN (RW) */
#define RBA_REG_ASCLIN1_LINCON_CSEN_POS                                    RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN1_LINCON_CSEN_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_LINCON_MS (RW) */
#define RBA_REG_ASCLIN1_LINCON_MS_POS                                      RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN1_LINCON_MS_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_LINCON_ABD (RW) */
#define RBA_REG_ASCLIN1_LINCON_ABD_POS                                     RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN1_LINCON_ABD_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_LINBTIMER_BREAK (RW) */
#define RBA_REG_ASCLIN1_LINBTIMER_BREAK_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_LINBTIMER_BREAK_LEN                                RBA_REG_ASCLIN_UL(6)

/* RBA_REG_ASCLIN1_LINHTIMER_HEADER (RW) */
#define RBA_REG_ASCLIN1_LINHTIMER_HEADER_POS                               RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_LINHTIMER_HEADER_LEN                               RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN1_FLAGS_TH (RH) */
#define RBA_REG_ASCLIN1_FLAGS_TH_POS                                       RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_FLAGS_TH_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_TR (RH) */
#define RBA_REG_ASCLIN1_FLAGS_TR_POS                                       RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN1_FLAGS_TR_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_RH (RH) */
#define RBA_REG_ASCLIN1_FLAGS_RH_POS                                       RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN1_FLAGS_RH_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_RR (RH) */
#define RBA_REG_ASCLIN1_FLAGS_RR_POS                                       RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN1_FLAGS_RR_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_FED (RH) */
#define RBA_REG_ASCLIN1_FLAGS_FED_POS                                      RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN1_FLAGS_FED_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_RED (RH) */
#define RBA_REG_ASCLIN1_FLAGS_RED_POS                                      RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN1_FLAGS_RED_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_TWRQ (RH) */
#define RBA_REG_ASCLIN1_FLAGS_TWRQ_POS                                     RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN1_FLAGS_TWRQ_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_THRQ (RH) */
#define RBA_REG_ASCLIN1_FLAGS_THRQ_POS                                     RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN1_FLAGS_THRQ_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_TRRQ (RH) */
#define RBA_REG_ASCLIN1_FLAGS_TRRQ_POS                                     RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN1_FLAGS_TRRQ_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_PE (RH) */
#define RBA_REG_ASCLIN1_FLAGS_PE_POS                                       RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_FLAGS_PE_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_TC (RH) */
#define RBA_REG_ASCLIN1_FLAGS_TC_POS                                       RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN1_FLAGS_TC_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_FE (RH) */
#define RBA_REG_ASCLIN1_FLAGS_FE_POS                                       RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN1_FLAGS_FE_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_HT (RH) */
#define RBA_REG_ASCLIN1_FLAGS_HT_POS                                       RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN1_FLAGS_HT_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_RT (RH) */
#define RBA_REG_ASCLIN1_FLAGS_RT_POS                                       RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN1_FLAGS_RT_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_BD (RH) */
#define RBA_REG_ASCLIN1_FLAGS_BD_POS                                       RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN1_FLAGS_BD_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_LP (RH) */
#define RBA_REG_ASCLIN1_FLAGS_LP_POS                                       RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN1_FLAGS_LP_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_LA (RH) */
#define RBA_REG_ASCLIN1_FLAGS_LA_POS                                       RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN1_FLAGS_LA_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_LC (RH) */
#define RBA_REG_ASCLIN1_FLAGS_LC_POS                                       RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN1_FLAGS_LC_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_CE (RH) */
#define RBA_REG_ASCLIN1_FLAGS_CE_POS                                       RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN1_FLAGS_CE_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_RFO (RH) */
#define RBA_REG_ASCLIN1_FLAGS_RFO_POS                                      RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN1_FLAGS_RFO_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_RFU (RH) */
#define RBA_REG_ASCLIN1_FLAGS_RFU_POS                                      RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN1_FLAGS_RFU_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_RFL (RH) */
#define RBA_REG_ASCLIN1_FLAGS_RFL_POS                                      RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN1_FLAGS_RFL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_TFO (RH) */
#define RBA_REG_ASCLIN1_FLAGS_TFO_POS                                      RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN1_FLAGS_TFO_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGS_TFL (RH) */
#define RBA_REG_ASCLIN1_FLAGS_TFL_POS                                      RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN1_FLAGS_TFL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_THS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_THS_POS                                   RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_FLAGSSET_THS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_TRS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_TRS_POS                                   RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN1_FLAGSSET_TRS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_RHS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_RHS_POS                                   RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN1_FLAGSSET_RHS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_RRS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_RRS_POS                                   RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN1_FLAGSSET_RRS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_FEDS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_FEDS_POS                                  RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN1_FLAGSSET_FEDS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_REDS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_REDS_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN1_FLAGSSET_REDS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_TWRQS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_TWRQS_POS                                 RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN1_FLAGSSET_TWRQS_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_THRQS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_THRQS_POS                                 RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN1_FLAGSSET_THRQS_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_TRRQS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_TRRQS_POS                                 RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN1_FLAGSSET_TRRQS_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_PES (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_PES_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_FLAGSSET_PES_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_TCS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_TCS_POS                                   RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN1_FLAGSSET_TCS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_FES (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_FES_POS                                   RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN1_FLAGSSET_FES_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_HTS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_HTS_POS                                   RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN1_FLAGSSET_HTS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_RTS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_RTS_POS                                   RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN1_FLAGSSET_RTS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_BDS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_BDS_POS                                   RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN1_FLAGSSET_BDS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_LPS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_LPS_POS                                   RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN1_FLAGSSET_LPS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_LAS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_LAS_POS                                   RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN1_FLAGSSET_LAS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_LCS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_LCS_POS                                   RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN1_FLAGSSET_LCS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_CES (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_CES_POS                                   RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN1_FLAGSSET_CES_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_RFOS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_RFOS_POS                                  RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN1_FLAGSSET_RFOS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_RFUS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_RFUS_POS                                  RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN1_FLAGSSET_RFUS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_RFLS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_RFLS_POS                                  RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN1_FLAGSSET_RFLS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_TFOS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_TFOS_POS                                  RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN1_FLAGSSET_TFOS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSSET_TFLS (W) */
#define RBA_REG_ASCLIN1_FLAGSSET_TFLS_POS                                  RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN1_FLAGSSET_TFLS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_THC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_THC_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_THC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_TRC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_TRC_POS                                 RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_TRC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_RHC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_RHC_POS                                 RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_RHC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_RRC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_RRC_POS                                 RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_RRC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_FEDC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_FEDC_POS                                RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_FEDC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_REDC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_REDC_POS                                RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_REDC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_TWRQC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_TWRQC_POS                               RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_TWRQC_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_THRQC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_THRQC_POS                               RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_THRQC_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_TRRQC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_TRRQC_POS                               RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_TRRQC_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_PEC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_PEC_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_PEC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_TCC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_TCC_POS                                 RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_TCC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_FEC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_FEC_POS                                 RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_FEC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_HTC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_HTC_POS                                 RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_HTC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_RTC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_RTC_POS                                 RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_RTC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_BDC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_BDC_POS                                 RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_BDC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_LPC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_LPC_POS                                 RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_LPC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_LAC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_LAC_POS                                 RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_LAC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_LCC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_LCC_POS                                 RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_LCC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_CEC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_CEC_POS                                 RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_CEC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_RFOC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_RFOC_POS                                RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_RFOC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_RFUC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_RFUC_POS                                RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_RFUC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_RFLC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_RFLC_POS                                RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_RFLC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_TFOC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_TFOC_POS                                RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_TFOC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSCLEAR_TFLC (W) */
#define RBA_REG_ASCLIN1_FLAGSCLEAR_TFLC_POS                                RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN1_FLAGSCLEAR_TFLC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_THE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_THE_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_FLAGSENABLE_THE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_TRE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_TRE_POS                                RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN1_FLAGSENABLE_TRE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_RHE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_RHE_POS                                RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN1_FLAGSENABLE_RHE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_RRE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_RRE_POS                                RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN1_FLAGSENABLE_RRE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_FEDE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_FEDE_POS                               RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN1_FLAGSENABLE_FEDE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_REDE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_REDE_POS                               RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN1_FLAGSENABLE_REDE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_PEE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_PEE_POS                                RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_FLAGSENABLE_PEE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_TCE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_TCE_POS                                RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN1_FLAGSENABLE_TCE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_FEE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_FEE_POS                                RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN1_FLAGSENABLE_FEE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_HTE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_HTE_POS                                RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN1_FLAGSENABLE_HTE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_RTE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_RTE_POS                                RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN1_FLAGSENABLE_RTE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_BDE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_BDE_POS                                RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN1_FLAGSENABLE_BDE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_LPE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_LPE_POS                                RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN1_FLAGSENABLE_LPE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_ABE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_ABE_POS                                RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN1_FLAGSENABLE_ABE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_LCE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_LCE_POS                                RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN1_FLAGSENABLE_LCE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_CEE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_CEE_POS                                RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN1_FLAGSENABLE_CEE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_RFOE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_RFOE_POS                               RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN1_FLAGSENABLE_RFOE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_RFUE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_RFUE_POS                               RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN1_FLAGSENABLE_RFUE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_RFLE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_RFLE_POS                               RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN1_FLAGSENABLE_RFLE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_TFOE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_TFOE_POS                               RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN1_FLAGSENABLE_TFOE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_FLAGSENABLE_TFLE (RW) */
#define RBA_REG_ASCLIN1_FLAGSENABLE_TFLE_POS                               RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN1_FLAGSENABLE_TFLE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_TXDATA_DATA (W) */
#define RBA_REG_ASCLIN1_TXDATA_DATA_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_TXDATA_DATA_LEN                                    RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN1_RXDATA_DATA (RH) */
#define RBA_REG_ASCLIN1_RXDATA_DATA_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_RXDATA_DATA_LEN                                    RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN1_CSR_CLKSEL (RW) */
#define RBA_REG_ASCLIN1_CSR_CLKSEL_POS                                     RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_CSR_CLKSEL_LEN                                     RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN1_CSR_CON (RH) */
#define RBA_REG_ASCLIN1_CSR_CON_POS                                        RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN1_CSR_CON_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_RXDATAD_DATA (RH) */
#define RBA_REG_ASCLIN1_RXDATAD_DATA_POS                                   RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_RXDATAD_DATA_LEN                                   RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN1_OCS_SUS (RW) */
#define RBA_REG_ASCLIN1_OCS_SUS_POS                                        RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN1_OCS_SUS_LEN                                        RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN1_OCS_SUS_P (W) */
#define RBA_REG_ASCLIN1_OCS_SUS_P_POS                                      RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN1_OCS_SUS_P_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_OCS_SUSSTA (RH) */
#define RBA_REG_ASCLIN1_OCS_SUSSTA_POS                                     RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN1_OCS_SUSSTA_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_KRSTCLR_CLR (W) */
#define RBA_REG_ASCLIN1_KRSTCLR_CLR_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_KRSTCLR_CLR_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_KRST1_RST (RWH) */
#define RBA_REG_ASCLIN1_KRST1_RST_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_KRST1_RST_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_KRST0_RST (RWH) */
#define RBA_REG_ASCLIN1_KRST0_RST_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_KRST0_RST_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_KRST0_RSTSTAT (RH) */
#define RBA_REG_ASCLIN1_KRST0_RSTSTAT_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN1_KRST0_RSTSTAT_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN0 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN0_POS                                     RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN1_ACCEN0_EN0_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN1 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN1_POS                                     RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN1_ACCEN0_EN1_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN2 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN2_POS                                     RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN1_ACCEN0_EN2_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN3 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN3_POS                                     RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN1_ACCEN0_EN3_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN4 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN4_POS                                     RBA_REG_ASCLIN_UL(4)
#define RBA_REG_ASCLIN1_ACCEN0_EN4_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN5 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN5_POS                                     RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN1_ACCEN0_EN5_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN6 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN6_POS                                     RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN1_ACCEN0_EN6_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN7 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN7_POS                                     RBA_REG_ASCLIN_UL(7)
#define RBA_REG_ASCLIN1_ACCEN0_EN7_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN8 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN8_POS                                     RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN1_ACCEN0_EN8_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN9 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN9_POS                                     RBA_REG_ASCLIN_UL(9)
#define RBA_REG_ASCLIN1_ACCEN0_EN9_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN10 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN10_POS                                    RBA_REG_ASCLIN_UL(10)
#define RBA_REG_ASCLIN1_ACCEN0_EN10_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN11 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN11_POS                                    RBA_REG_ASCLIN_UL(11)
#define RBA_REG_ASCLIN1_ACCEN0_EN11_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN12 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN12_POS                                    RBA_REG_ASCLIN_UL(12)
#define RBA_REG_ASCLIN1_ACCEN0_EN12_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN13 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN13_POS                                    RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN1_ACCEN0_EN13_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN14 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN14_POS                                    RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN1_ACCEN0_EN14_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN15 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN15_POS                                    RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN1_ACCEN0_EN15_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN16 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN16_POS                                    RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN1_ACCEN0_EN16_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN17 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN17_POS                                    RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN1_ACCEN0_EN17_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN18 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN18_POS                                    RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN1_ACCEN0_EN18_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN19 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN19_POS                                    RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN1_ACCEN0_EN19_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN20 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN20_POS                                    RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN1_ACCEN0_EN20_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN21 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN21_POS                                    RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN1_ACCEN0_EN21_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN22 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN22_POS                                    RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN1_ACCEN0_EN22_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN23 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN23_POS                                    RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN1_ACCEN0_EN23_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN24 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN24_POS                                    RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN1_ACCEN0_EN24_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN25 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN25_POS                                    RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN1_ACCEN0_EN25_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN26 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN26_POS                                    RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN1_ACCEN0_EN26_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN27 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN27_POS                                    RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN1_ACCEN0_EN27_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN28 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN28_POS                                    RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN1_ACCEN0_EN28_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN29 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN29_POS                                    RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN1_ACCEN0_EN29_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN30 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN30_POS                                    RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN1_ACCEN0_EN30_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN1_ACCEN0_EN31 (RW) */
#define RBA_REG_ASCLIN1_ACCEN0_EN31_POS                                    RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN1_ACCEN0_EN31_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_CLC_DISR (RW) */
#define RBA_REG_ASCLIN2_CLC_DISR_POS                                       RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_CLC_DISR_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_CLC_DISS (RH) */
#define RBA_REG_ASCLIN2_CLC_DISS_POS                                       RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN2_CLC_DISS_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_CLC_EDIS (RW) */
#define RBA_REG_ASCLIN2_CLC_EDIS_POS                                       RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN2_CLC_EDIS_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_IOCR_ALTI (RW) */
#define RBA_REG_ASCLIN2_IOCR_ALTI_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_IOCR_ALTI_LEN                                      RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN2_IOCR_DEPTH (RW) */
#define RBA_REG_ASCLIN2_IOCR_DEPTH_POS                                     RBA_REG_ASCLIN_UL(4)
#define RBA_REG_ASCLIN2_IOCR_DEPTH_LEN                                     RBA_REG_ASCLIN_UL(6)

/* RBA_REG_ASCLIN2_IOCR_CTS (RW) */
#define RBA_REG_ASCLIN2_IOCR_CTS_POS                                       RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_IOCR_CTS_LEN                                       RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN2_IOCR_RCPOL (RW) */
#define RBA_REG_ASCLIN2_IOCR_RCPOL_POS                                     RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN2_IOCR_RCPOL_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_IOCR_CPOL (RW) */
#define RBA_REG_ASCLIN2_IOCR_CPOL_POS                                      RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN2_IOCR_CPOL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_IOCR_SPOL (RW) */
#define RBA_REG_ASCLIN2_IOCR_SPOL_POS                                      RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN2_IOCR_SPOL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_IOCR_LB (RW) */
#define RBA_REG_ASCLIN2_IOCR_LB_POS                                        RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN2_IOCR_LB_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_IOCR_CTSEN (RW) */
#define RBA_REG_ASCLIN2_IOCR_CTSEN_POS                                     RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN2_IOCR_CTSEN_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_IOCR_RXM (RH) */
#define RBA_REG_ASCLIN2_IOCR_RXM_POS                                       RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN2_IOCR_RXM_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_IOCR_TXM (RH) */
#define RBA_REG_ASCLIN2_IOCR_TXM_POS                                       RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN2_IOCR_TXM_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ID_MODREV (R) */
#define RBA_REG_ASCLIN2_ID_MODREV_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_ID_MODREV_LEN                                      RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN2_ID_MODTYPE (R) */
#define RBA_REG_ASCLIN2_ID_MODTYPE_POS                                     RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN2_ID_MODTYPE_LEN                                     RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN2_ID_MODNUMBER (R) */
#define RBA_REG_ASCLIN2_ID_MODNUMBER_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_ID_MODNUMBER_LEN                                   RBA_REG_ASCLIN_UL(16)

/* RBA_REG_ASCLIN2_TXFIFOCON_FLUSH (W) */
#define RBA_REG_ASCLIN2_TXFIFOCON_FLUSH_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_TXFIFOCON_FLUSH_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_TXFIFOCON_ENO (RW) */
#define RBA_REG_ASCLIN2_TXFIFOCON_ENO_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN2_TXFIFOCON_ENO_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_TXFIFOCON_INW (RW) */
#define RBA_REG_ASCLIN2_TXFIFOCON_INW_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN2_TXFIFOCON_INW_LEN                                  RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN2_TXFIFOCON_INTLEVEL (RW) */
#define RBA_REG_ASCLIN2_TXFIFOCON_INTLEVEL_POS                             RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN2_TXFIFOCON_INTLEVEL_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN2_TXFIFOCON_FILL (RH) */
#define RBA_REG_ASCLIN2_TXFIFOCON_FILL_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_TXFIFOCON_FILL_LEN                                 RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN2_RXFIFOCON_FLUSH (W) */
#define RBA_REG_ASCLIN2_RXFIFOCON_FLUSH_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_RXFIFOCON_FLUSH_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_RXFIFOCON_ENI (RWH) */
#define RBA_REG_ASCLIN2_RXFIFOCON_ENI_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN2_RXFIFOCON_ENI_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_RXFIFOCON_OUTW (RW) */
#define RBA_REG_ASCLIN2_RXFIFOCON_OUTW_POS                                 RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN2_RXFIFOCON_OUTW_LEN                                 RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN2_RXFIFOCON_INTLEVEL (RW) */
#define RBA_REG_ASCLIN2_RXFIFOCON_INTLEVEL_POS                             RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN2_RXFIFOCON_INTLEVEL_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN2_RXFIFOCON_FILL (RH) */
#define RBA_REG_ASCLIN2_RXFIFOCON_FILL_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_RXFIFOCON_FILL_LEN                                 RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN2_RXFIFOCON_BUF (RW) */
#define RBA_REG_ASCLIN2_RXFIFOCON_BUF_POS                                  RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN2_RXFIFOCON_BUF_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_BITCON_PRESCALER (RW) */
#define RBA_REG_ASCLIN2_BITCON_PRESCALER_POS                               RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_BITCON_PRESCALER_LEN                               RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN2_BITCON_OVERSAMPLING (RW) */
#define RBA_REG_ASCLIN2_BITCON_OVERSAMPLING_POS                            RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_BITCON_OVERSAMPLING_LEN                            RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN2_BITCON_SAMPLEPOINT (RW) */
#define RBA_REG_ASCLIN2_BITCON_SAMPLEPOINT_POS                             RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN2_BITCON_SAMPLEPOINT_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN2_BITCON_SM (RW) */
#define RBA_REG_ASCLIN2_BITCON_SM_POS                                      RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN2_BITCON_SM_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FRAMECON_IDLE (RW) */
#define RBA_REG_ASCLIN2_FRAMECON_IDLE_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN2_FRAMECON_IDLE_LEN                                  RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN2_FRAMECON_STOP (RW) */
#define RBA_REG_ASCLIN2_FRAMECON_STOP_POS                                  RBA_REG_ASCLIN_UL(9)
#define RBA_REG_ASCLIN2_FRAMECON_STOP_LEN                                  RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN2_FRAMECON_LEAD (RW) */
#define RBA_REG_ASCLIN2_FRAMECON_LEAD_POS                                  RBA_REG_ASCLIN_UL(12)
#define RBA_REG_ASCLIN2_FRAMECON_LEAD_LEN                                  RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN2_FRAMECON_MODE (RW) */
#define RBA_REG_ASCLIN2_FRAMECON_MODE_POS                                  RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_FRAMECON_MODE_LEN                                  RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN2_FRAMECON_MSB (RW) */
#define RBA_REG_ASCLIN2_FRAMECON_MSB_POS                                   RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN2_FRAMECON_MSB_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FRAMECON_CEN (RW) */
#define RBA_REG_ASCLIN2_FRAMECON_CEN_POS                                   RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN2_FRAMECON_CEN_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FRAMECON_PEN (RW) */
#define RBA_REG_ASCLIN2_FRAMECON_PEN_POS                                   RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN2_FRAMECON_PEN_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FRAMECON_ODD (RW) */
#define RBA_REG_ASCLIN2_FRAMECON_ODD_POS                                   RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN2_FRAMECON_ODD_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_DATCON_DATLEN (RW) */
#define RBA_REG_ASCLIN2_DATCON_DATLEN_POS                                  RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_DATCON_DATLEN_LEN                                  RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN2_DATCON_HO (RW) */
#define RBA_REG_ASCLIN2_DATCON_HO_POS                                      RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN2_DATCON_HO_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_DATCON_RM (RW) */
#define RBA_REG_ASCLIN2_DATCON_RM_POS                                      RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN2_DATCON_RM_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_DATCON_CSM (RW) */
#define RBA_REG_ASCLIN2_DATCON_CSM_POS                                     RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN2_DATCON_CSM_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_DATCON_RESPONSE (RW) */
#define RBA_REG_ASCLIN2_DATCON_RESPONSE_POS                                RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_DATCON_RESPONSE_LEN                                RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN2_BRG_DENOMINATOR (RW) */
#define RBA_REG_ASCLIN2_BRG_DENOMINATOR_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_BRG_DENOMINATOR_LEN                                RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN2_BRG_NUMERATOR (RW) */
#define RBA_REG_ASCLIN2_BRG_NUMERATOR_POS                                  RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_BRG_NUMERATOR_LEN                                  RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN2_BRD_LOWERLIMIT (RW) */
#define RBA_REG_ASCLIN2_BRD_LOWERLIMIT_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_BRD_LOWERLIMIT_LEN                                 RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN2_BRD_UPPERLIMIT (RW) */
#define RBA_REG_ASCLIN2_BRD_UPPERLIMIT_POS                                 RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN2_BRD_UPPERLIMIT_LEN                                 RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN2_BRD_MEASURED (RH) */
#define RBA_REG_ASCLIN2_BRD_MEASURED_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_BRD_MEASURED_LEN                                   RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN2_LINCON_CSI (RW) */
#define RBA_REG_ASCLIN2_LINCON_CSI_POS                                     RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN2_LINCON_CSI_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_LINCON_CSEN (RW) */
#define RBA_REG_ASCLIN2_LINCON_CSEN_POS                                    RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN2_LINCON_CSEN_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_LINCON_MS (RW) */
#define RBA_REG_ASCLIN2_LINCON_MS_POS                                      RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN2_LINCON_MS_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_LINCON_ABD (RW) */
#define RBA_REG_ASCLIN2_LINCON_ABD_POS                                     RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN2_LINCON_ABD_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_LINBTIMER_BREAK (RW) */
#define RBA_REG_ASCLIN2_LINBTIMER_BREAK_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_LINBTIMER_BREAK_LEN                                RBA_REG_ASCLIN_UL(6)

/* RBA_REG_ASCLIN2_LINHTIMER_HEADER (RW) */
#define RBA_REG_ASCLIN2_LINHTIMER_HEADER_POS                               RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_LINHTIMER_HEADER_LEN                               RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN2_FLAGS_TH (RH) */
#define RBA_REG_ASCLIN2_FLAGS_TH_POS                                       RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_FLAGS_TH_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_TR (RH) */
#define RBA_REG_ASCLIN2_FLAGS_TR_POS                                       RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN2_FLAGS_TR_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_RH (RH) */
#define RBA_REG_ASCLIN2_FLAGS_RH_POS                                       RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN2_FLAGS_RH_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_RR (RH) */
#define RBA_REG_ASCLIN2_FLAGS_RR_POS                                       RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN2_FLAGS_RR_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_FED (RH) */
#define RBA_REG_ASCLIN2_FLAGS_FED_POS                                      RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN2_FLAGS_FED_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_RED (RH) */
#define RBA_REG_ASCLIN2_FLAGS_RED_POS                                      RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN2_FLAGS_RED_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_TWRQ (RH) */
#define RBA_REG_ASCLIN2_FLAGS_TWRQ_POS                                     RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN2_FLAGS_TWRQ_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_THRQ (RH) */
#define RBA_REG_ASCLIN2_FLAGS_THRQ_POS                                     RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN2_FLAGS_THRQ_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_TRRQ (RH) */
#define RBA_REG_ASCLIN2_FLAGS_TRRQ_POS                                     RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN2_FLAGS_TRRQ_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_PE (RH) */
#define RBA_REG_ASCLIN2_FLAGS_PE_POS                                       RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_FLAGS_PE_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_TC (RH) */
#define RBA_REG_ASCLIN2_FLAGS_TC_POS                                       RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN2_FLAGS_TC_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_FE (RH) */
#define RBA_REG_ASCLIN2_FLAGS_FE_POS                                       RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN2_FLAGS_FE_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_HT (RH) */
#define RBA_REG_ASCLIN2_FLAGS_HT_POS                                       RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN2_FLAGS_HT_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_RT (RH) */
#define RBA_REG_ASCLIN2_FLAGS_RT_POS                                       RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN2_FLAGS_RT_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_BD (RH) */
#define RBA_REG_ASCLIN2_FLAGS_BD_POS                                       RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN2_FLAGS_BD_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_LP (RH) */
#define RBA_REG_ASCLIN2_FLAGS_LP_POS                                       RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN2_FLAGS_LP_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_LA (RH) */
#define RBA_REG_ASCLIN2_FLAGS_LA_POS                                       RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN2_FLAGS_LA_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_LC (RH) */
#define RBA_REG_ASCLIN2_FLAGS_LC_POS                                       RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN2_FLAGS_LC_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_CE (RH) */
#define RBA_REG_ASCLIN2_FLAGS_CE_POS                                       RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN2_FLAGS_CE_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_RFO (RH) */
#define RBA_REG_ASCLIN2_FLAGS_RFO_POS                                      RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN2_FLAGS_RFO_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_RFU (RH) */
#define RBA_REG_ASCLIN2_FLAGS_RFU_POS                                      RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN2_FLAGS_RFU_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_RFL (RH) */
#define RBA_REG_ASCLIN2_FLAGS_RFL_POS                                      RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN2_FLAGS_RFL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_TFO (RH) */
#define RBA_REG_ASCLIN2_FLAGS_TFO_POS                                      RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN2_FLAGS_TFO_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGS_TFL (RH) */
#define RBA_REG_ASCLIN2_FLAGS_TFL_POS                                      RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN2_FLAGS_TFL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_THS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_THS_POS                                   RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_FLAGSSET_THS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_TRS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_TRS_POS                                   RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN2_FLAGSSET_TRS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_RHS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_RHS_POS                                   RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN2_FLAGSSET_RHS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_RRS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_RRS_POS                                   RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN2_FLAGSSET_RRS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_FEDS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_FEDS_POS                                  RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN2_FLAGSSET_FEDS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_REDS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_REDS_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN2_FLAGSSET_REDS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_TWRQS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_TWRQS_POS                                 RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN2_FLAGSSET_TWRQS_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_THRQS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_THRQS_POS                                 RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN2_FLAGSSET_THRQS_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_TRRQS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_TRRQS_POS                                 RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN2_FLAGSSET_TRRQS_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_PES (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_PES_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_FLAGSSET_PES_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_TCS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_TCS_POS                                   RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN2_FLAGSSET_TCS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_FES (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_FES_POS                                   RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN2_FLAGSSET_FES_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_HTS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_HTS_POS                                   RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN2_FLAGSSET_HTS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_RTS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_RTS_POS                                   RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN2_FLAGSSET_RTS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_BDS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_BDS_POS                                   RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN2_FLAGSSET_BDS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_LPS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_LPS_POS                                   RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN2_FLAGSSET_LPS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_LAS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_LAS_POS                                   RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN2_FLAGSSET_LAS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_LCS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_LCS_POS                                   RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN2_FLAGSSET_LCS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_CES (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_CES_POS                                   RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN2_FLAGSSET_CES_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_RFOS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_RFOS_POS                                  RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN2_FLAGSSET_RFOS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_RFUS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_RFUS_POS                                  RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN2_FLAGSSET_RFUS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_RFLS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_RFLS_POS                                  RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN2_FLAGSSET_RFLS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_TFOS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_TFOS_POS                                  RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN2_FLAGSSET_TFOS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSSET_TFLS (W) */
#define RBA_REG_ASCLIN2_FLAGSSET_TFLS_POS                                  RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN2_FLAGSSET_TFLS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_THC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_THC_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_THC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_TRC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_TRC_POS                                 RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_TRC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_RHC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_RHC_POS                                 RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_RHC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_RRC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_RRC_POS                                 RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_RRC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_FEDC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_FEDC_POS                                RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_FEDC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_REDC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_REDC_POS                                RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_REDC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_TWRQC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_TWRQC_POS                               RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_TWRQC_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_THRQC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_THRQC_POS                               RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_THRQC_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_TRRQC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_TRRQC_POS                               RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_TRRQC_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_PEC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_PEC_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_PEC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_TCC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_TCC_POS                                 RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_TCC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_FEC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_FEC_POS                                 RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_FEC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_HTC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_HTC_POS                                 RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_HTC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_RTC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_RTC_POS                                 RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_RTC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_BDC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_BDC_POS                                 RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_BDC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_LPC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_LPC_POS                                 RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_LPC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_LAC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_LAC_POS                                 RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_LAC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_LCC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_LCC_POS                                 RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_LCC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_CEC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_CEC_POS                                 RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_CEC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_RFOC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_RFOC_POS                                RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_RFOC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_RFUC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_RFUC_POS                                RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_RFUC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_RFLC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_RFLC_POS                                RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_RFLC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_TFOC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_TFOC_POS                                RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_TFOC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSCLEAR_TFLC (W) */
#define RBA_REG_ASCLIN2_FLAGSCLEAR_TFLC_POS                                RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN2_FLAGSCLEAR_TFLC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_THE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_THE_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_FLAGSENABLE_THE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_TRE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_TRE_POS                                RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN2_FLAGSENABLE_TRE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_RHE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_RHE_POS                                RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN2_FLAGSENABLE_RHE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_RRE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_RRE_POS                                RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN2_FLAGSENABLE_RRE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_FEDE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_FEDE_POS                               RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN2_FLAGSENABLE_FEDE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_REDE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_REDE_POS                               RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN2_FLAGSENABLE_REDE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_PEE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_PEE_POS                                RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_FLAGSENABLE_PEE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_TCE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_TCE_POS                                RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN2_FLAGSENABLE_TCE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_FEE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_FEE_POS                                RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN2_FLAGSENABLE_FEE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_HTE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_HTE_POS                                RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN2_FLAGSENABLE_HTE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_RTE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_RTE_POS                                RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN2_FLAGSENABLE_RTE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_BDE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_BDE_POS                                RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN2_FLAGSENABLE_BDE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_LPE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_LPE_POS                                RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN2_FLAGSENABLE_LPE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_ABE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_ABE_POS                                RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN2_FLAGSENABLE_ABE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_LCE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_LCE_POS                                RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN2_FLAGSENABLE_LCE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_CEE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_CEE_POS                                RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN2_FLAGSENABLE_CEE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_RFOE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_RFOE_POS                               RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN2_FLAGSENABLE_RFOE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_RFUE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_RFUE_POS                               RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN2_FLAGSENABLE_RFUE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_RFLE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_RFLE_POS                               RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN2_FLAGSENABLE_RFLE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_TFOE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_TFOE_POS                               RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN2_FLAGSENABLE_TFOE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_FLAGSENABLE_TFLE (RW) */
#define RBA_REG_ASCLIN2_FLAGSENABLE_TFLE_POS                               RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN2_FLAGSENABLE_TFLE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_TXDATA_DATA (W) */
#define RBA_REG_ASCLIN2_TXDATA_DATA_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_TXDATA_DATA_LEN                                    RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN2_RXDATA_DATA (RH) */
#define RBA_REG_ASCLIN2_RXDATA_DATA_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_RXDATA_DATA_LEN                                    RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN2_CSR_CLKSEL (RW) */
#define RBA_REG_ASCLIN2_CSR_CLKSEL_POS                                     RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_CSR_CLKSEL_LEN                                     RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN2_CSR_CON (RH) */
#define RBA_REG_ASCLIN2_CSR_CON_POS                                        RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN2_CSR_CON_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_RXDATAD_DATA (RH) */
#define RBA_REG_ASCLIN2_RXDATAD_DATA_POS                                   RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_RXDATAD_DATA_LEN                                   RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN2_OCS_SUS (RW) */
#define RBA_REG_ASCLIN2_OCS_SUS_POS                                        RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN2_OCS_SUS_LEN                                        RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN2_OCS_SUS_P (W) */
#define RBA_REG_ASCLIN2_OCS_SUS_P_POS                                      RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN2_OCS_SUS_P_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_OCS_SUSSTA (RH) */
#define RBA_REG_ASCLIN2_OCS_SUSSTA_POS                                     RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN2_OCS_SUSSTA_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_KRSTCLR_CLR (W) */
#define RBA_REG_ASCLIN2_KRSTCLR_CLR_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_KRSTCLR_CLR_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_KRST1_RST (RWH) */
#define RBA_REG_ASCLIN2_KRST1_RST_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_KRST1_RST_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_KRST0_RST (RWH) */
#define RBA_REG_ASCLIN2_KRST0_RST_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_KRST0_RST_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_KRST0_RSTSTAT (RH) */
#define RBA_REG_ASCLIN2_KRST0_RSTSTAT_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN2_KRST0_RSTSTAT_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN0 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN0_POS                                     RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN2_ACCEN0_EN0_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN1 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN1_POS                                     RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN2_ACCEN0_EN1_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN2 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN2_POS                                     RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN2_ACCEN0_EN2_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN3 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN3_POS                                     RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN2_ACCEN0_EN3_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN4 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN4_POS                                     RBA_REG_ASCLIN_UL(4)
#define RBA_REG_ASCLIN2_ACCEN0_EN4_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN5 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN5_POS                                     RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN2_ACCEN0_EN5_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN6 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN6_POS                                     RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN2_ACCEN0_EN6_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN7 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN7_POS                                     RBA_REG_ASCLIN_UL(7)
#define RBA_REG_ASCLIN2_ACCEN0_EN7_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN8 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN8_POS                                     RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN2_ACCEN0_EN8_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN9 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN9_POS                                     RBA_REG_ASCLIN_UL(9)
#define RBA_REG_ASCLIN2_ACCEN0_EN9_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN10 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN10_POS                                    RBA_REG_ASCLIN_UL(10)
#define RBA_REG_ASCLIN2_ACCEN0_EN10_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN11 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN11_POS                                    RBA_REG_ASCLIN_UL(11)
#define RBA_REG_ASCLIN2_ACCEN0_EN11_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN12 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN12_POS                                    RBA_REG_ASCLIN_UL(12)
#define RBA_REG_ASCLIN2_ACCEN0_EN12_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN13 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN13_POS                                    RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN2_ACCEN0_EN13_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN14 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN14_POS                                    RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN2_ACCEN0_EN14_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN15 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN15_POS                                    RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN2_ACCEN0_EN15_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN16 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN16_POS                                    RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN2_ACCEN0_EN16_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN17 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN17_POS                                    RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN2_ACCEN0_EN17_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN18 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN18_POS                                    RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN2_ACCEN0_EN18_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN19 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN19_POS                                    RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN2_ACCEN0_EN19_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN20 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN20_POS                                    RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN2_ACCEN0_EN20_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN21 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN21_POS                                    RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN2_ACCEN0_EN21_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN22 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN22_POS                                    RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN2_ACCEN0_EN22_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN23 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN23_POS                                    RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN2_ACCEN0_EN23_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN24 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN24_POS                                    RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN2_ACCEN0_EN24_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN25 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN25_POS                                    RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN2_ACCEN0_EN25_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN26 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN26_POS                                    RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN2_ACCEN0_EN26_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN27 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN27_POS                                    RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN2_ACCEN0_EN27_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN28 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN28_POS                                    RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN2_ACCEN0_EN28_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN29 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN29_POS                                    RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN2_ACCEN0_EN29_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN30 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN30_POS                                    RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN2_ACCEN0_EN30_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN2_ACCEN0_EN31 (RW) */
#define RBA_REG_ASCLIN2_ACCEN0_EN31_POS                                    RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN2_ACCEN0_EN31_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_CLC_DISR (RW) */
#define RBA_REG_ASCLIN3_CLC_DISR_POS                                       RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_CLC_DISR_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_CLC_DISS (RH) */
#define RBA_REG_ASCLIN3_CLC_DISS_POS                                       RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN3_CLC_DISS_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_CLC_EDIS (RW) */
#define RBA_REG_ASCLIN3_CLC_EDIS_POS                                       RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN3_CLC_EDIS_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_IOCR_ALTI (RW) */
#define RBA_REG_ASCLIN3_IOCR_ALTI_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_IOCR_ALTI_LEN                                      RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN3_IOCR_DEPTH (RW) */
#define RBA_REG_ASCLIN3_IOCR_DEPTH_POS                                     RBA_REG_ASCLIN_UL(4)
#define RBA_REG_ASCLIN3_IOCR_DEPTH_LEN                                     RBA_REG_ASCLIN_UL(6)

/* RBA_REG_ASCLIN3_IOCR_CTS (RW) */
#define RBA_REG_ASCLIN3_IOCR_CTS_POS                                       RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_IOCR_CTS_LEN                                       RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN3_IOCR_RCPOL (RW) */
#define RBA_REG_ASCLIN3_IOCR_RCPOL_POS                                     RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN3_IOCR_RCPOL_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_IOCR_CPOL (RW) */
#define RBA_REG_ASCLIN3_IOCR_CPOL_POS                                      RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN3_IOCR_CPOL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_IOCR_SPOL (RW) */
#define RBA_REG_ASCLIN3_IOCR_SPOL_POS                                      RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN3_IOCR_SPOL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_IOCR_LB (RW) */
#define RBA_REG_ASCLIN3_IOCR_LB_POS                                        RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN3_IOCR_LB_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_IOCR_CTSEN (RW) */
#define RBA_REG_ASCLIN3_IOCR_CTSEN_POS                                     RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN3_IOCR_CTSEN_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_IOCR_RXM (RH) */
#define RBA_REG_ASCLIN3_IOCR_RXM_POS                                       RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN3_IOCR_RXM_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_IOCR_TXM (RH) */
#define RBA_REG_ASCLIN3_IOCR_TXM_POS                                       RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN3_IOCR_TXM_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ID_MODREV (R) */
#define RBA_REG_ASCLIN3_ID_MODREV_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_ID_MODREV_LEN                                      RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN3_ID_MODTYPE (R) */
#define RBA_REG_ASCLIN3_ID_MODTYPE_POS                                     RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN3_ID_MODTYPE_LEN                                     RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN3_ID_MODNUMBER (R) */
#define RBA_REG_ASCLIN3_ID_MODNUMBER_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_ID_MODNUMBER_LEN                                   RBA_REG_ASCLIN_UL(16)

/* RBA_REG_ASCLIN3_TXFIFOCON_FLUSH (W) */
#define RBA_REG_ASCLIN3_TXFIFOCON_FLUSH_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_TXFIFOCON_FLUSH_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_TXFIFOCON_ENO (RW) */
#define RBA_REG_ASCLIN3_TXFIFOCON_ENO_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN3_TXFIFOCON_ENO_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_TXFIFOCON_INW (RW) */
#define RBA_REG_ASCLIN3_TXFIFOCON_INW_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN3_TXFIFOCON_INW_LEN                                  RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN3_TXFIFOCON_INTLEVEL (RW) */
#define RBA_REG_ASCLIN3_TXFIFOCON_INTLEVEL_POS                             RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN3_TXFIFOCON_INTLEVEL_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN3_TXFIFOCON_FILL (RH) */
#define RBA_REG_ASCLIN3_TXFIFOCON_FILL_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_TXFIFOCON_FILL_LEN                                 RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN3_RXFIFOCON_FLUSH (W) */
#define RBA_REG_ASCLIN3_RXFIFOCON_FLUSH_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_RXFIFOCON_FLUSH_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_RXFIFOCON_ENI (RWH) */
#define RBA_REG_ASCLIN3_RXFIFOCON_ENI_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN3_RXFIFOCON_ENI_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_RXFIFOCON_OUTW (RW) */
#define RBA_REG_ASCLIN3_RXFIFOCON_OUTW_POS                                 RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN3_RXFIFOCON_OUTW_LEN                                 RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN3_RXFIFOCON_INTLEVEL (RW) */
#define RBA_REG_ASCLIN3_RXFIFOCON_INTLEVEL_POS                             RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN3_RXFIFOCON_INTLEVEL_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN3_RXFIFOCON_FILL (RH) */
#define RBA_REG_ASCLIN3_RXFIFOCON_FILL_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_RXFIFOCON_FILL_LEN                                 RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN3_RXFIFOCON_BUF (RW) */
#define RBA_REG_ASCLIN3_RXFIFOCON_BUF_POS                                  RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN3_RXFIFOCON_BUF_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_BITCON_PRESCALER (RW) */
#define RBA_REG_ASCLIN3_BITCON_PRESCALER_POS                               RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_BITCON_PRESCALER_LEN                               RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN3_BITCON_OVERSAMPLING (RW) */
#define RBA_REG_ASCLIN3_BITCON_OVERSAMPLING_POS                            RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_BITCON_OVERSAMPLING_LEN                            RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN3_BITCON_SAMPLEPOINT (RW) */
#define RBA_REG_ASCLIN3_BITCON_SAMPLEPOINT_POS                             RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN3_BITCON_SAMPLEPOINT_LEN                             RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN3_BITCON_SM (RW) */
#define RBA_REG_ASCLIN3_BITCON_SM_POS                                      RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN3_BITCON_SM_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FRAMECON_IDLE (RW) */
#define RBA_REG_ASCLIN3_FRAMECON_IDLE_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN3_FRAMECON_IDLE_LEN                                  RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN3_FRAMECON_STOP (RW) */
#define RBA_REG_ASCLIN3_FRAMECON_STOP_POS                                  RBA_REG_ASCLIN_UL(9)
#define RBA_REG_ASCLIN3_FRAMECON_STOP_LEN                                  RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN3_FRAMECON_LEAD (RW) */
#define RBA_REG_ASCLIN3_FRAMECON_LEAD_POS                                  RBA_REG_ASCLIN_UL(12)
#define RBA_REG_ASCLIN3_FRAMECON_LEAD_LEN                                  RBA_REG_ASCLIN_UL(3)

/* RBA_REG_ASCLIN3_FRAMECON_MODE (RW) */
#define RBA_REG_ASCLIN3_FRAMECON_MODE_POS                                  RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_FRAMECON_MODE_LEN                                  RBA_REG_ASCLIN_UL(2)

/* RBA_REG_ASCLIN3_FRAMECON_MSB (RW) */
#define RBA_REG_ASCLIN3_FRAMECON_MSB_POS                                   RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN3_FRAMECON_MSB_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FRAMECON_CEN (RW) */
#define RBA_REG_ASCLIN3_FRAMECON_CEN_POS                                   RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN3_FRAMECON_CEN_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FRAMECON_PEN (RW) */
#define RBA_REG_ASCLIN3_FRAMECON_PEN_POS                                   RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN3_FRAMECON_PEN_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FRAMECON_ODD (RW) */
#define RBA_REG_ASCLIN3_FRAMECON_ODD_POS                                   RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN3_FRAMECON_ODD_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_DATCON_DATLEN (RW) */
#define RBA_REG_ASCLIN3_DATCON_DATLEN_POS                                  RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_DATCON_DATLEN_LEN                                  RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN3_DATCON_HO (RW) */
#define RBA_REG_ASCLIN3_DATCON_HO_POS                                      RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN3_DATCON_HO_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_DATCON_RM (RW) */
#define RBA_REG_ASCLIN3_DATCON_RM_POS                                      RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN3_DATCON_RM_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_DATCON_CSM (RW) */
#define RBA_REG_ASCLIN3_DATCON_CSM_POS                                     RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN3_DATCON_CSM_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_DATCON_RESPONSE (RW) */
#define RBA_REG_ASCLIN3_DATCON_RESPONSE_POS                                RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_DATCON_RESPONSE_LEN                                RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN3_BRG_DENOMINATOR (RW) */
#define RBA_REG_ASCLIN3_BRG_DENOMINATOR_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_BRG_DENOMINATOR_LEN                                RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN3_BRG_NUMERATOR (RW) */
#define RBA_REG_ASCLIN3_BRG_NUMERATOR_POS                                  RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_BRG_NUMERATOR_LEN                                  RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN3_BRD_LOWERLIMIT (RW) */
#define RBA_REG_ASCLIN3_BRD_LOWERLIMIT_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_BRD_LOWERLIMIT_LEN                                 RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN3_BRD_UPPERLIMIT (RW) */
#define RBA_REG_ASCLIN3_BRD_UPPERLIMIT_POS                                 RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN3_BRD_UPPERLIMIT_LEN                                 RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN3_BRD_MEASURED (RH) */
#define RBA_REG_ASCLIN3_BRD_MEASURED_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_BRD_MEASURED_LEN                                   RBA_REG_ASCLIN_UL(12)

/* RBA_REG_ASCLIN3_LINCON_CSI (RW) */
#define RBA_REG_ASCLIN3_LINCON_CSI_POS                                     RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN3_LINCON_CSI_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_LINCON_CSEN (RW) */
#define RBA_REG_ASCLIN3_LINCON_CSEN_POS                                    RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN3_LINCON_CSEN_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_LINCON_MS (RW) */
#define RBA_REG_ASCLIN3_LINCON_MS_POS                                      RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN3_LINCON_MS_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_LINCON_ABD (RW) */
#define RBA_REG_ASCLIN3_LINCON_ABD_POS                                     RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN3_LINCON_ABD_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_LINBTIMER_BREAK (RW) */
#define RBA_REG_ASCLIN3_LINBTIMER_BREAK_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_LINBTIMER_BREAK_LEN                                RBA_REG_ASCLIN_UL(6)

/* RBA_REG_ASCLIN3_LINHTIMER_HEADER (RW) */
#define RBA_REG_ASCLIN3_LINHTIMER_HEADER_POS                               RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_LINHTIMER_HEADER_LEN                               RBA_REG_ASCLIN_UL(8)

/* RBA_REG_ASCLIN3_FLAGS_TH (RH) */
#define RBA_REG_ASCLIN3_FLAGS_TH_POS                                       RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_FLAGS_TH_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_TR (RH) */
#define RBA_REG_ASCLIN3_FLAGS_TR_POS                                       RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN3_FLAGS_TR_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_RH (RH) */
#define RBA_REG_ASCLIN3_FLAGS_RH_POS                                       RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN3_FLAGS_RH_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_RR (RH) */
#define RBA_REG_ASCLIN3_FLAGS_RR_POS                                       RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN3_FLAGS_RR_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_FED (RH) */
#define RBA_REG_ASCLIN3_FLAGS_FED_POS                                      RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN3_FLAGS_FED_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_RED (RH) */
#define RBA_REG_ASCLIN3_FLAGS_RED_POS                                      RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN3_FLAGS_RED_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_TWRQ (RH) */
#define RBA_REG_ASCLIN3_FLAGS_TWRQ_POS                                     RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN3_FLAGS_TWRQ_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_THRQ (RH) */
#define RBA_REG_ASCLIN3_FLAGS_THRQ_POS                                     RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN3_FLAGS_THRQ_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_TRRQ (RH) */
#define RBA_REG_ASCLIN3_FLAGS_TRRQ_POS                                     RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN3_FLAGS_TRRQ_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_PE (RH) */
#define RBA_REG_ASCLIN3_FLAGS_PE_POS                                       RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_FLAGS_PE_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_TC (RH) */
#define RBA_REG_ASCLIN3_FLAGS_TC_POS                                       RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN3_FLAGS_TC_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_FE (RH) */
#define RBA_REG_ASCLIN3_FLAGS_FE_POS                                       RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN3_FLAGS_FE_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_HT (RH) */
#define RBA_REG_ASCLIN3_FLAGS_HT_POS                                       RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN3_FLAGS_HT_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_RT (RH) */
#define RBA_REG_ASCLIN3_FLAGS_RT_POS                                       RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN3_FLAGS_RT_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_BD (RH) */
#define RBA_REG_ASCLIN3_FLAGS_BD_POS                                       RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN3_FLAGS_BD_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_LP (RH) */
#define RBA_REG_ASCLIN3_FLAGS_LP_POS                                       RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN3_FLAGS_LP_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_LA (RH) */
#define RBA_REG_ASCLIN3_FLAGS_LA_POS                                       RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN3_FLAGS_LA_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_LC (RH) */
#define RBA_REG_ASCLIN3_FLAGS_LC_POS                                       RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN3_FLAGS_LC_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_CE (RH) */
#define RBA_REG_ASCLIN3_FLAGS_CE_POS                                       RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN3_FLAGS_CE_LEN                                       RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_RFO (RH) */
#define RBA_REG_ASCLIN3_FLAGS_RFO_POS                                      RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN3_FLAGS_RFO_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_RFU (RH) */
#define RBA_REG_ASCLIN3_FLAGS_RFU_POS                                      RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN3_FLAGS_RFU_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_RFL (RH) */
#define RBA_REG_ASCLIN3_FLAGS_RFL_POS                                      RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN3_FLAGS_RFL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_TFO (RH) */
#define RBA_REG_ASCLIN3_FLAGS_TFO_POS                                      RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN3_FLAGS_TFO_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGS_TFL (RH) */
#define RBA_REG_ASCLIN3_FLAGS_TFL_POS                                      RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN3_FLAGS_TFL_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_THS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_THS_POS                                   RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_FLAGSSET_THS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_TRS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_TRS_POS                                   RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN3_FLAGSSET_TRS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_RHS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_RHS_POS                                   RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN3_FLAGSSET_RHS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_RRS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_RRS_POS                                   RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN3_FLAGSSET_RRS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_FEDS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_FEDS_POS                                  RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN3_FLAGSSET_FEDS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_REDS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_REDS_POS                                  RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN3_FLAGSSET_REDS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_TWRQS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_TWRQS_POS                                 RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN3_FLAGSSET_TWRQS_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_THRQS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_THRQS_POS                                 RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN3_FLAGSSET_THRQS_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_TRRQS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_TRRQS_POS                                 RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN3_FLAGSSET_TRRQS_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_PES (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_PES_POS                                   RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_FLAGSSET_PES_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_TCS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_TCS_POS                                   RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN3_FLAGSSET_TCS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_FES (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_FES_POS                                   RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN3_FLAGSSET_FES_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_HTS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_HTS_POS                                   RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN3_FLAGSSET_HTS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_RTS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_RTS_POS                                   RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN3_FLAGSSET_RTS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_BDS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_BDS_POS                                   RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN3_FLAGSSET_BDS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_LPS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_LPS_POS                                   RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN3_FLAGSSET_LPS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_LAS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_LAS_POS                                   RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN3_FLAGSSET_LAS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_LCS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_LCS_POS                                   RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN3_FLAGSSET_LCS_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_CES (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_CES_POS                                   RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN3_FLAGSSET_CES_LEN                                   RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_RFOS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_RFOS_POS                                  RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN3_FLAGSSET_RFOS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_RFUS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_RFUS_POS                                  RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN3_FLAGSSET_RFUS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_RFLS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_RFLS_POS                                  RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN3_FLAGSSET_RFLS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_TFOS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_TFOS_POS                                  RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN3_FLAGSSET_TFOS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSSET_TFLS (W) */
#define RBA_REG_ASCLIN3_FLAGSSET_TFLS_POS                                  RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN3_FLAGSSET_TFLS_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_THC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_THC_POS                                 RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_THC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_TRC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_TRC_POS                                 RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_TRC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_RHC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_RHC_POS                                 RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_RHC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_RRC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_RRC_POS                                 RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_RRC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_FEDC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_FEDC_POS                                RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_FEDC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_REDC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_REDC_POS                                RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_REDC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_TWRQC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_TWRQC_POS                               RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_TWRQC_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_THRQC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_THRQC_POS                               RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_THRQC_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_TRRQC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_TRRQC_POS                               RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_TRRQC_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_PEC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_PEC_POS                                 RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_PEC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_TCC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_TCC_POS                                 RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_TCC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_FEC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_FEC_POS                                 RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_FEC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_HTC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_HTC_POS                                 RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_HTC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_RTC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_RTC_POS                                 RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_RTC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_BDC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_BDC_POS                                 RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_BDC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_LPC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_LPC_POS                                 RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_LPC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_LAC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_LAC_POS                                 RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_LAC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_LCC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_LCC_POS                                 RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_LCC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_CEC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_CEC_POS                                 RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_CEC_LEN                                 RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_RFOC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_RFOC_POS                                RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_RFOC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_RFUC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_RFUC_POS                                RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_RFUC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_RFLC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_RFLC_POS                                RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_RFLC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_TFOC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_TFOC_POS                                RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_TFOC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSCLEAR_TFLC (W) */
#define RBA_REG_ASCLIN3_FLAGSCLEAR_TFLC_POS                                RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN3_FLAGSCLEAR_TFLC_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_THE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_THE_POS                                RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_FLAGSENABLE_THE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_TRE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_TRE_POS                                RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN3_FLAGSENABLE_TRE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_RHE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_RHE_POS                                RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN3_FLAGSENABLE_RHE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_RRE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_RRE_POS                                RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN3_FLAGSENABLE_RRE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_FEDE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_FEDE_POS                               RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN3_FLAGSENABLE_FEDE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_REDE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_REDE_POS                               RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN3_FLAGSENABLE_REDE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_PEE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_PEE_POS                                RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_FLAGSENABLE_PEE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_TCE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_TCE_POS                                RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN3_FLAGSENABLE_TCE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_FEE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_FEE_POS                                RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN3_FLAGSENABLE_FEE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_HTE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_HTE_POS                                RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN3_FLAGSENABLE_HTE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_RTE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_RTE_POS                                RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN3_FLAGSENABLE_RTE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_BDE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_BDE_POS                                RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN3_FLAGSENABLE_BDE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_LPE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_LPE_POS                                RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN3_FLAGSENABLE_LPE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_ABE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_ABE_POS                                RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN3_FLAGSENABLE_ABE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_LCE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_LCE_POS                                RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN3_FLAGSENABLE_LCE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_CEE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_CEE_POS                                RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN3_FLAGSENABLE_CEE_LEN                                RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_RFOE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_RFOE_POS                               RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN3_FLAGSENABLE_RFOE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_RFUE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_RFUE_POS                               RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN3_FLAGSENABLE_RFUE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_RFLE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_RFLE_POS                               RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN3_FLAGSENABLE_RFLE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_TFOE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_TFOE_POS                               RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN3_FLAGSENABLE_TFOE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_FLAGSENABLE_TFLE (RW) */
#define RBA_REG_ASCLIN3_FLAGSENABLE_TFLE_POS                               RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN3_FLAGSENABLE_TFLE_LEN                               RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_TXDATA_DATA (W) */
#define RBA_REG_ASCLIN3_TXDATA_DATA_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_TXDATA_DATA_LEN                                    RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN3_RXDATA_DATA (RH) */
#define RBA_REG_ASCLIN3_RXDATA_DATA_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_RXDATA_DATA_LEN                                    RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN3_CSR_CLKSEL (RW) */
#define RBA_REG_ASCLIN3_CSR_CLKSEL_POS                                     RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_CSR_CLKSEL_LEN                                     RBA_REG_ASCLIN_UL(5)

/* RBA_REG_ASCLIN3_CSR_CON (RH) */
#define RBA_REG_ASCLIN3_CSR_CON_POS                                        RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN3_CSR_CON_LEN                                        RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_RXDATAD_DATA (RH) */
#define RBA_REG_ASCLIN3_RXDATAD_DATA_POS                                   RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_RXDATAD_DATA_LEN                                   RBA_REG_ASCLIN_UL(32)

/* RBA_REG_ASCLIN3_OCS_SUS (RW) */
#define RBA_REG_ASCLIN3_OCS_SUS_POS                                        RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN3_OCS_SUS_LEN                                        RBA_REG_ASCLIN_UL(4)

/* RBA_REG_ASCLIN3_OCS_SUS_P (W) */
#define RBA_REG_ASCLIN3_OCS_SUS_P_POS                                      RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN3_OCS_SUS_P_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_OCS_SUSSTA (RH) */
#define RBA_REG_ASCLIN3_OCS_SUSSTA_POS                                     RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN3_OCS_SUSSTA_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_KRSTCLR_CLR (W) */
#define RBA_REG_ASCLIN3_KRSTCLR_CLR_POS                                    RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_KRSTCLR_CLR_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_KRST1_RST (RWH) */
#define RBA_REG_ASCLIN3_KRST1_RST_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_KRST1_RST_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_KRST0_RST (RWH) */
#define RBA_REG_ASCLIN3_KRST0_RST_POS                                      RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_KRST0_RST_LEN                                      RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_KRST0_RSTSTAT (RH) */
#define RBA_REG_ASCLIN3_KRST0_RSTSTAT_POS                                  RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN3_KRST0_RSTSTAT_LEN                                  RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN0 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN0_POS                                     RBA_REG_ASCLIN_UL(0)
#define RBA_REG_ASCLIN3_ACCEN0_EN0_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN1 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN1_POS                                     RBA_REG_ASCLIN_UL(1)
#define RBA_REG_ASCLIN3_ACCEN0_EN1_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN2 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN2_POS                                     RBA_REG_ASCLIN_UL(2)
#define RBA_REG_ASCLIN3_ACCEN0_EN2_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN3 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN3_POS                                     RBA_REG_ASCLIN_UL(3)
#define RBA_REG_ASCLIN3_ACCEN0_EN3_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN4 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN4_POS                                     RBA_REG_ASCLIN_UL(4)
#define RBA_REG_ASCLIN3_ACCEN0_EN4_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN5 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN5_POS                                     RBA_REG_ASCLIN_UL(5)
#define RBA_REG_ASCLIN3_ACCEN0_EN5_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN6 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN6_POS                                     RBA_REG_ASCLIN_UL(6)
#define RBA_REG_ASCLIN3_ACCEN0_EN6_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN7 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN7_POS                                     RBA_REG_ASCLIN_UL(7)
#define RBA_REG_ASCLIN3_ACCEN0_EN7_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN8 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN8_POS                                     RBA_REG_ASCLIN_UL(8)
#define RBA_REG_ASCLIN3_ACCEN0_EN8_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN9 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN9_POS                                     RBA_REG_ASCLIN_UL(9)
#define RBA_REG_ASCLIN3_ACCEN0_EN9_LEN                                     RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN10 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN10_POS                                    RBA_REG_ASCLIN_UL(10)
#define RBA_REG_ASCLIN3_ACCEN0_EN10_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN11 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN11_POS                                    RBA_REG_ASCLIN_UL(11)
#define RBA_REG_ASCLIN3_ACCEN0_EN11_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN12 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN12_POS                                    RBA_REG_ASCLIN_UL(12)
#define RBA_REG_ASCLIN3_ACCEN0_EN12_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN13 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN13_POS                                    RBA_REG_ASCLIN_UL(13)
#define RBA_REG_ASCLIN3_ACCEN0_EN13_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN14 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN14_POS                                    RBA_REG_ASCLIN_UL(14)
#define RBA_REG_ASCLIN3_ACCEN0_EN14_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN15 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN15_POS                                    RBA_REG_ASCLIN_UL(15)
#define RBA_REG_ASCLIN3_ACCEN0_EN15_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN16 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN16_POS                                    RBA_REG_ASCLIN_UL(16)
#define RBA_REG_ASCLIN3_ACCEN0_EN16_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN17 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN17_POS                                    RBA_REG_ASCLIN_UL(17)
#define RBA_REG_ASCLIN3_ACCEN0_EN17_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN18 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN18_POS                                    RBA_REG_ASCLIN_UL(18)
#define RBA_REG_ASCLIN3_ACCEN0_EN18_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN19 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN19_POS                                    RBA_REG_ASCLIN_UL(19)
#define RBA_REG_ASCLIN3_ACCEN0_EN19_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN20 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN20_POS                                    RBA_REG_ASCLIN_UL(20)
#define RBA_REG_ASCLIN3_ACCEN0_EN20_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN21 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN21_POS                                    RBA_REG_ASCLIN_UL(21)
#define RBA_REG_ASCLIN3_ACCEN0_EN21_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN22 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN22_POS                                    RBA_REG_ASCLIN_UL(22)
#define RBA_REG_ASCLIN3_ACCEN0_EN22_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN23 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN23_POS                                    RBA_REG_ASCLIN_UL(23)
#define RBA_REG_ASCLIN3_ACCEN0_EN23_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN24 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN24_POS                                    RBA_REG_ASCLIN_UL(24)
#define RBA_REG_ASCLIN3_ACCEN0_EN24_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN25 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN25_POS                                    RBA_REG_ASCLIN_UL(25)
#define RBA_REG_ASCLIN3_ACCEN0_EN25_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN26 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN26_POS                                    RBA_REG_ASCLIN_UL(26)
#define RBA_REG_ASCLIN3_ACCEN0_EN26_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN27 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN27_POS                                    RBA_REG_ASCLIN_UL(27)
#define RBA_REG_ASCLIN3_ACCEN0_EN27_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN28 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN28_POS                                    RBA_REG_ASCLIN_UL(28)
#define RBA_REG_ASCLIN3_ACCEN0_EN28_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN29 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN29_POS                                    RBA_REG_ASCLIN_UL(29)
#define RBA_REG_ASCLIN3_ACCEN0_EN29_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN30 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN30_POS                                    RBA_REG_ASCLIN_UL(30)
#define RBA_REG_ASCLIN3_ACCEN0_EN30_LEN                                    RBA_REG_ASCLIN_UL(1)

/* RBA_REG_ASCLIN3_ACCEN0_EN31 (RW) */
#define RBA_REG_ASCLIN3_ACCEN0_EN31_POS                                    RBA_REG_ASCLIN_UL(31)
#define RBA_REG_ASCLIN3_ACCEN0_EN31_LEN                                    RBA_REG_ASCLIN_UL(1)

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
