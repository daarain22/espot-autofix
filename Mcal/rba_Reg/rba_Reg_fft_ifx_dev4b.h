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

 #ifndef RBA_FFT_IFX_DEV4B_H
 #define RBA_FFT_IFX_DEV4B_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_FFT_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module FFT on TC29x
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             //[0xF8700C00] : FFT Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF8700C04...0xF8700C07] : reserved space
    volatile uint32 ID;                                              //[0xF8700C08] : FFT Identification Register
    volatile uint32 RESERVED1[13];                                   //[0xF8700C0C...0xF8700C3F] : reserved space
    volatile uint32 CSR;                                             //[0xF8700C40] : FFT Control and Status Register
    volatile uint32 RESERVED2[7];                                    //[0xF8700C44...0xF8700C5F] : reserved space
    volatile uint32 HISTORY0;                                        //[0xF8700C60] : FFT History0 Register
    volatile uint32 RESERVED3[3];                                    //[0xF8700C64...0xF8700C6F] : reserved space
    volatile uint32 HISTORY1;                                        //[0xF8700C70] : FFT History1 Register
    volatile uint32 RESERVED4[28];                                   //[0xF8700C74...0xF8700CE3] : reserved space
    volatile uint32 ODA;                                             //[0xF8700CE4] : FFT OCDS Debug Access Register
    volatile uint32 OCS;                                             //[0xF8700CE8] : FFT OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF8700CEC] : FFT Kernel Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF8700CF0] : FFT Kernel Reset Register 1
    volatile uint32 KRST0;                                           //[0xF8700CF4] : FFT Kernel Reset Register 0
} rba_Reg_FFT_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_FFT_tst FFT              RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_FFT_CLC_DISR (RW) */
#define RBA_REG_FFT_CLC_DISR_POS                                           RBA_REG_FFT_UL(0)
#define RBA_REG_FFT_CLC_DISR_LEN                                           RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_CLC_DISS (RH) */
#define RBA_REG_FFT_CLC_DISS_POS                                           RBA_REG_FFT_UL(1)
#define RBA_REG_FFT_CLC_DISS_LEN                                           RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_ID_MOD_REV (R) */
#define RBA_REG_FFT_ID_MOD_REV_POS                                         RBA_REG_FFT_UL(0)
#define RBA_REG_FFT_ID_MOD_REV_LEN                                         RBA_REG_FFT_UL(8)

/* RBA_REG_FFT_ID_MOD_TYPE (R) */
#define RBA_REG_FFT_ID_MOD_TYPE_POS                                        RBA_REG_FFT_UL(8)
#define RBA_REG_FFT_ID_MOD_TYPE_LEN                                        RBA_REG_FFT_UL(8)

/* RBA_REG_FFT_ID_MOD_NUMBER (R) */
#define RBA_REG_FFT_ID_MOD_NUMBER_POS                                      RBA_REG_FFT_UL(16)
#define RBA_REG_FFT_ID_MOD_NUMBER_LEN                                      RBA_REG_FFT_UL(16)

/* RBA_REG_FFT_CSR_START (RWH) */
#define RBA_REG_FFT_CSR_START_POS                                          RBA_REG_FFT_UL(0)
#define RBA_REG_FFT_CSR_START_LEN                                          RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_CSR_LENGTH (RW) */
#define RBA_REG_FFT_CSR_LENGTH_POS                                         RBA_REG_FFT_UL(8)
#define RBA_REG_FFT_CSR_LENGTH_LEN                                         RBA_REG_FFT_UL(4)

/* RBA_REG_FFT_CSR_IFFT (RW) */
#define RBA_REG_FFT_CSR_IFFT_POS                                           RBA_REG_FFT_UL(12)
#define RBA_REG_FFT_CSR_IFFT_LEN                                           RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_CSR_WIN_BYP (RW) */
#define RBA_REG_FFT_CSR_WIN_BYP_POS                                        RBA_REG_FFT_UL(13)
#define RBA_REG_FFT_CSR_WIN_BYP_LEN                                        RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_CSR_IN_FMT (RW) */
#define RBA_REG_FFT_CSR_IN_FMT_POS                                         RBA_REG_FFT_UL(16)
#define RBA_REG_FFT_CSR_IN_FMT_LEN                                         RBA_REG_FFT_UL(2)

/* RBA_REG_FFT_CSR_OUT_FMT (RW) */
#define RBA_REG_FFT_CSR_OUT_FMT_POS                                        RBA_REG_FFT_UL(18)
#define RBA_REG_FFT_CSR_OUT_FMT_LEN                                        RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_CSR_BUSY (RH) */
#define RBA_REG_FFT_CSR_BUSY_POS                                           RBA_REG_FFT_UL(19)
#define RBA_REG_FFT_CSR_BUSY_LEN                                           RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_CSR_RFS (RH) */
#define RBA_REG_FFT_CSR_RFS_POS                                            RBA_REG_FFT_UL(20)
#define RBA_REG_FFT_CSR_RFS_LEN                                            RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_HISTORY0_LENGTH (RH) */
#define RBA_REG_FFT_HISTORY0_LENGTH_POS                                    RBA_REG_FFT_UL(8)
#define RBA_REG_FFT_HISTORY0_LENGTH_LEN                                    RBA_REG_FFT_UL(4)

/* RBA_REG_FFT_HISTORY0_IFFT (RH) */
#define RBA_REG_FFT_HISTORY0_IFFT_POS                                      RBA_REG_FFT_UL(12)
#define RBA_REG_FFT_HISTORY0_IFFT_LEN                                      RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_HISTORY0_WIN_BYP (RH) */
#define RBA_REG_FFT_HISTORY0_WIN_BYP_POS                                   RBA_REG_FFT_UL(13)
#define RBA_REG_FFT_HISTORY0_WIN_BYP_LEN                                   RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_HISTORY0_IN_FMT (RH) */
#define RBA_REG_FFT_HISTORY0_IN_FMT_POS                                    RBA_REG_FFT_UL(16)
#define RBA_REG_FFT_HISTORY0_IN_FMT_LEN                                    RBA_REG_FFT_UL(2)

/* RBA_REG_FFT_HISTORY0_OUT_FMT (RH) */
#define RBA_REG_FFT_HISTORY0_OUT_FMT_POS                                   RBA_REG_FFT_UL(18)
#define RBA_REG_FFT_HISTORY0_OUT_FMT_LEN                                   RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_HISTORY0_BUSY (RH) */
#define RBA_REG_FFT_HISTORY0_BUSY_POS                                      RBA_REG_FFT_UL(19)
#define RBA_REG_FFT_HISTORY0_BUSY_LEN                                      RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_HISTORY0_RFS (RH) */
#define RBA_REG_FFT_HISTORY0_RFS_POS                                       RBA_REG_FFT_UL(20)
#define RBA_REG_FFT_HISTORY0_RFS_LEN                                       RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_HISTORY1_LENGTH (RH) */
#define RBA_REG_FFT_HISTORY1_LENGTH_POS                                    RBA_REG_FFT_UL(8)
#define RBA_REG_FFT_HISTORY1_LENGTH_LEN                                    RBA_REG_FFT_UL(4)

/* RBA_REG_FFT_HISTORY1_IFFT (RH) */
#define RBA_REG_FFT_HISTORY1_IFFT_POS                                      RBA_REG_FFT_UL(12)
#define RBA_REG_FFT_HISTORY1_IFFT_LEN                                      RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_HISTORY1_WIN_BYP (RH) */
#define RBA_REG_FFT_HISTORY1_WIN_BYP_POS                                   RBA_REG_FFT_UL(13)
#define RBA_REG_FFT_HISTORY1_WIN_BYP_LEN                                   RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_HISTORY1_IN_FMT (RH) */
#define RBA_REG_FFT_HISTORY1_IN_FMT_POS                                    RBA_REG_FFT_UL(16)
#define RBA_REG_FFT_HISTORY1_IN_FMT_LEN                                    RBA_REG_FFT_UL(2)

/* RBA_REG_FFT_HISTORY1_OUT_FMT (RH) */
#define RBA_REG_FFT_HISTORY1_OUT_FMT_POS                                   RBA_REG_FFT_UL(18)
#define RBA_REG_FFT_HISTORY1_OUT_FMT_LEN                                   RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_HISTORY1_BUSY (RH) */
#define RBA_REG_FFT_HISTORY1_BUSY_POS                                      RBA_REG_FFT_UL(19)
#define RBA_REG_FFT_HISTORY1_BUSY_LEN                                      RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_HISTORY1_RFS (RH) */
#define RBA_REG_FFT_HISTORY1_RFS_POS                                       RBA_REG_FFT_UL(20)
#define RBA_REG_FFT_HISTORY1_RFS_LEN                                       RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_ODA_DDREN (RW) */
#define RBA_REG_FFT_ODA_DDREN_POS                                          RBA_REG_FFT_UL(0)
#define RBA_REG_FFT_ODA_DDREN_LEN                                          RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_ODA_DRDIS (RW) */
#define RBA_REG_FFT_ODA_DRDIS_POS                                          RBA_REG_FFT_UL(1)
#define RBA_REG_FFT_ODA_DRDIS_LEN                                          RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_OCS_SUS (RW) */
#define RBA_REG_FFT_OCS_SUS_POS                                            RBA_REG_FFT_UL(24)
#define RBA_REG_FFT_OCS_SUS_LEN                                            RBA_REG_FFT_UL(4)

/* RBA_REG_FFT_OCS_SUS_P (W) */
#define RBA_REG_FFT_OCS_SUS_P_POS                                          RBA_REG_FFT_UL(28)
#define RBA_REG_FFT_OCS_SUS_P_LEN                                          RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_OCS_SUSSTA (RH) */
#define RBA_REG_FFT_OCS_SUSSTA_POS                                         RBA_REG_FFT_UL(29)
#define RBA_REG_FFT_OCS_SUSSTA_LEN                                         RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_KRSTCLR_CLR (W) */
#define RBA_REG_FFT_KRSTCLR_CLR_POS                                        RBA_REG_FFT_UL(0)
#define RBA_REG_FFT_KRSTCLR_CLR_LEN                                        RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_KRST1_RST (RWH) */
#define RBA_REG_FFT_KRST1_RST_POS                                          RBA_REG_FFT_UL(0)
#define RBA_REG_FFT_KRST1_RST_LEN                                          RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_KRST0_RST (RWH) */
#define RBA_REG_FFT_KRST0_RST_POS                                          RBA_REG_FFT_UL(0)
#define RBA_REG_FFT_KRST0_RST_LEN                                          RBA_REG_FFT_UL(1)

/* RBA_REG_FFT_KRST0_RSTSTAT (RH) */
#define RBA_REG_FFT_KRST0_RSTSTAT_POS                                      RBA_REG_FFT_UL(1)
#define RBA_REG_FFT_KRST0_RSTSTAT_LEN                                      RBA_REG_FFT_UL(1)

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
