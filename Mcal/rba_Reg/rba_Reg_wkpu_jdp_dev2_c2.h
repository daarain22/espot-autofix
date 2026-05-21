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

 #ifndef RBA_WKPU_JDP_DEV2_C2_H
 #define RBA_WKPU_JDP_DEV2_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_WKPU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module WKPU on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 NSR;                                             //[0xFFF98000] : NMI Status Flag Register
    volatile uint32 RESERVED0[1];                                    //[0xFFF98004...0xFFF98007] : reserved space
    volatile uint32 NCR;                                             //[0xFFF98008] : NMI Configuration Register
    volatile uint32 RESERVED1[2];                                    //[0xFFF9800C...0xFFF98013] : reserved space
    volatile uint32 WISR;                                            //[0xFFF98014] : Wakeup/Interrupt Status Flag Register
    volatile uint32 IRER;                                            //[0xFFF98018] : Interrupt Request Enable Register
    volatile uint32 WRER;                                            //[0xFFF9801C] : Wakeup Request Enable Register
    volatile uint32 RESERVED2[2];                                    //[0xFFF98020...0xFFF98027] : reserved space
    volatile uint32 WIREER;                                          //[0xFFF98028] : Wakeup/Interrupt Rising-Edge Event Enable Register
    volatile uint32 WIFEER;                                          //[0xFFF9802C] : Wakeup/Interrupt Falling-Edge Event Enable Register
    volatile uint32 WIFER;                                           //[0xFFF98030] : Wakeup/Interrupt Filter Enable Register
    volatile uint32 WIPUER;                                          //[0xFFF98034] : Wakeup/Interrupt Pullup Enable Register
} rba_Reg_WKPU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_WKPU_tst WKPU            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_WKPU_NSR_ROVF (W1C) */
#define RBA_REG_WKPU_NSR_ROVF_POS                                          RBA_REG_WKPU_UL(6)
#define RBA_REG_WKPU_NSR_ROVF_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_RIF (W1C) */
#define RBA_REG_WKPU_NSR_RIF_POS                                           RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_NSR_RIF_LEN                                           RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NOVF2 (W1C) */
#define RBA_REG_WKPU_NSR_NOVF2_POS                                         RBA_REG_WKPU_UL(14)
#define RBA_REG_WKPU_NSR_NOVF2_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NIF2 (W1C) */
#define RBA_REG_WKPU_NSR_NIF2_POS                                          RBA_REG_WKPU_UL(15)
#define RBA_REG_WKPU_NSR_NIF2_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NOVF1 (W1C) */
#define RBA_REG_WKPU_NSR_NOVF1_POS                                         RBA_REG_WKPU_UL(22)
#define RBA_REG_WKPU_NSR_NOVF1_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NIF1 (W1C) */
#define RBA_REG_WKPU_NSR_NIF1_POS                                          RBA_REG_WKPU_UL(23)
#define RBA_REG_WKPU_NSR_NIF1_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NOVF0 (W1C) */
#define RBA_REG_WKPU_NSR_NOVF0_POS                                         RBA_REG_WKPU_UL(30)
#define RBA_REG_WKPU_NSR_NOVF0_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NSR_NIF0 (W1C) */
#define RBA_REG_WKPU_NSR_NIF0_POS                                          RBA_REG_WKPU_UL(31)
#define RBA_REG_WKPU_NSR_NIF0_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_RFEE (RW) */
#define RBA_REG_WKPU_NCR_RFEE_POS                                          RBA_REG_WKPU_UL(1)
#define RBA_REG_WKPU_NCR_RFEE_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_RREE (RW) */
#define RBA_REG_WKPU_NCR_RREE_POS                                          RBA_REG_WKPU_UL(2)
#define RBA_REG_WKPU_NCR_RREE_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_RWRE (RW) */
#define RBA_REG_WKPU_NCR_RWRE_POS                                          RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_NCR_RWRE_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_RDSS (RW) */
#define RBA_REG_WKPU_NCR_RDSS_POS                                          RBA_REG_WKPU_UL(5)
#define RBA_REG_WKPU_NCR_RDSS_LEN                                          RBA_REG_WKPU_UL(2)

/* RBA_REG_WKPU_NCR_RLOCK (RW) */
#define RBA_REG_WKPU_NCR_RLOCK_POS                                         RBA_REG_WKPU_UL(7)
#define RBA_REG_WKPU_NCR_RLOCK_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NFEE2 (RW) */
#define RBA_REG_WKPU_NCR_NFEE2_POS                                         RBA_REG_WKPU_UL(9)
#define RBA_REG_WKPU_NCR_NFEE2_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NREE2 (RW) */
#define RBA_REG_WKPU_NCR_NREE2_POS                                         RBA_REG_WKPU_UL(10)
#define RBA_REG_WKPU_NCR_NREE2_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NWRE2 (RW) */
#define RBA_REG_WKPU_NCR_NWRE2_POS                                         RBA_REG_WKPU_UL(12)
#define RBA_REG_WKPU_NCR_NWRE2_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NDSS2 (RW) */
#define RBA_REG_WKPU_NCR_NDSS2_POS                                         RBA_REG_WKPU_UL(13)
#define RBA_REG_WKPU_NCR_NDSS2_LEN                                         RBA_REG_WKPU_UL(2)

/* RBA_REG_WKPU_NCR_NLOCK2 (RW) */
#define RBA_REG_WKPU_NCR_NLOCK2_POS                                        RBA_REG_WKPU_UL(15)
#define RBA_REG_WKPU_NCR_NLOCK2_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NFEE1 (RW) */
#define RBA_REG_WKPU_NCR_NFEE1_POS                                         RBA_REG_WKPU_UL(17)
#define RBA_REG_WKPU_NCR_NFEE1_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NREE1 (RW) */
#define RBA_REG_WKPU_NCR_NREE1_POS                                         RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_NCR_NREE1_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NWRE1 (RW) */
#define RBA_REG_WKPU_NCR_NWRE1_POS                                         RBA_REG_WKPU_UL(20)
#define RBA_REG_WKPU_NCR_NWRE1_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NDSS1 (RW) */
#define RBA_REG_WKPU_NCR_NDSS1_POS                                         RBA_REG_WKPU_UL(21)
#define RBA_REG_WKPU_NCR_NDSS1_LEN                                         RBA_REG_WKPU_UL(2)

/* RBA_REG_WKPU_NCR_NLOCK1 (RW) */
#define RBA_REG_WKPU_NCR_NLOCK1_POS                                        RBA_REG_WKPU_UL(23)
#define RBA_REG_WKPU_NCR_NLOCK1_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NFE0 (RW) */
#define RBA_REG_WKPU_NCR_NFE0_POS                                          RBA_REG_WKPU_UL(24)
#define RBA_REG_WKPU_NCR_NFE0_LEN                                          RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NFEE0 (RW) */
#define RBA_REG_WKPU_NCR_NFEE0_POS                                         RBA_REG_WKPU_UL(25)
#define RBA_REG_WKPU_NCR_NFEE0_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NREE0 (RW) */
#define RBA_REG_WKPU_NCR_NREE0_POS                                         RBA_REG_WKPU_UL(26)
#define RBA_REG_WKPU_NCR_NREE0_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NWRE0 (RW) */
#define RBA_REG_WKPU_NCR_NWRE0_POS                                         RBA_REG_WKPU_UL(28)
#define RBA_REG_WKPU_NCR_NWRE0_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_NCR_NDSS0 (RW) */
#define RBA_REG_WKPU_NCR_NDSS0_POS                                         RBA_REG_WKPU_UL(29)
#define RBA_REG_WKPU_NCR_NDSS0_LEN                                         RBA_REG_WKPU_UL(2)

/* RBA_REG_WKPU_NCR_NLOCK0 (RW) */
#define RBA_REG_WKPU_NCR_NLOCK0_POS                                        RBA_REG_WKPU_UL(31)
#define RBA_REG_WKPU_NCR_NLOCK0_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WISR_EIFA (W1C) */
#define RBA_REG_WKPU_WISR_EIFA_POS                                         RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_WISR_EIFA_LEN                                         RBA_REG_WKPU_UL(11)

/* RBA_REG_WKPU_WISR_EIFC (W1C) */
#define RBA_REG_WKPU_WISR_EIFC_POS                                         RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_WISR_EIFC_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_IRER_EIREA (RW) */
#define RBA_REG_WKPU_IRER_EIREA_POS                                        RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_IRER_EIREA_LEN                                        RBA_REG_WKPU_UL(11)

/* RBA_REG_WKPU_IRER_EIREC (RW) */
#define RBA_REG_WKPU_IRER_EIREC_POS                                        RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_IRER_EIREC_LEN                                        RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WRER_WRE (RW) */
#define RBA_REG_WKPU_WRER_WRE_POS                                          RBA_REG_WKPU_UL(0)
#define RBA_REG_WKPU_WRER_WRE_LEN                                          RBA_REG_WKPU_UL(20)

/* RBA_REG_WKPU_WIREER_IREEA (RW) */
#define RBA_REG_WKPU_WIREER_IREEA_POS                                      RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_WIREER_IREEA_LEN                                      RBA_REG_WKPU_UL(11)

/* RBA_REG_WKPU_WIREER_IREEC (RW) */
#define RBA_REG_WKPU_WIREER_IREEC_POS                                      RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_WIREER_IREEC_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEEA (RW) */
#define RBA_REG_WKPU_WIFEER_IFEEA_POS                                      RBA_REG_WKPU_UL(4)
#define RBA_REG_WKPU_WIFEER_IFEEA_LEN                                      RBA_REG_WKPU_UL(11)

/* RBA_REG_WKPU_WIFEER_IFEEB (RW) */
#define RBA_REG_WKPU_WIFEER_IFEEB_POS                                      RBA_REG_WKPU_UL(17)
#define RBA_REG_WKPU_WIFEER_IFEEB_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFEER_IFEEC (RW) */
#define RBA_REG_WKPU_WIFEER_IFEEC_POS                                      RBA_REG_WKPU_UL(18)
#define RBA_REG_WKPU_WIFEER_IFEEC_LEN                                      RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIFER_IFE (RW) */
#define RBA_REG_WKPU_WIFER_IFE_POS                                         RBA_REG_WKPU_UL(0)
#define RBA_REG_WKPU_WIFER_IFE_LEN                                         RBA_REG_WKPU_UL(1)

/* RBA_REG_WKPU_WIPUER_IPUE (RW) */
#define RBA_REG_WKPU_WIPUER_IPUE_POS                                       RBA_REG_WKPU_UL(0)
#define RBA_REG_WKPU_WIPUER_IPUE_LEN                                       RBA_REG_WKPU_UL(20)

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
