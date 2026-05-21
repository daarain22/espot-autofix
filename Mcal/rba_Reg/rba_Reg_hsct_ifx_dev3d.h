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

 #ifndef RBA_HSCT_IFX_DEV3D_H
 #define RBA_HSCT_IFX_DEV3D_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_HSCT_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module HSCT on TC27x-D-C
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 CLC;                                             //[0xF0090000] : Clock Control Register
    volatile uint32 RESERVED0[1];                                    //[0xF0090004...0xF0090007] : reserved space
    volatile uint32 ID;                                              //[0xF0090008] : Module Identification Register
    volatile uint32 RESERVED1[1];                                    //[0xF009000C...0xF009000F] : reserved space
    volatile uint32 INIT;                                            //[0xF0090010] : Initialization register
    volatile uint32 IFCTRL;                                          //[0xF0090014] : CPU transfer control register
    volatile uint32 SLEEPCTRL;                                       //[0xF0090018] : Sleep Control Register
    volatile uint32 CTSCTRL;                                         //[0xF009001C] : Clear To Send Control Register
    volatile uint32 DISABLE;                                         //[0xF0090020] : Transmission Disable Register
    volatile uint32 STAT;                                            //[0xF0090024] : Status Register
    volatile uint32 IFSTAT;                                          //[0xF0090028] : Interface Status Register
    volatile uint32 RESERVED2[1];                                    //[0xF009002C...0xF009002F] : reserved space
    volatile uint32 CONFIGPHY;                                       //[0xF0090030] : Configuration physical layer register
    volatile uint32 STATPHY;                                         //[0xF0090034] : STATPHY
    volatile uint32 RESERVED3[2];                                    //[0xF0090038...0xF009003F] : reserved space
    volatile uint32 IRQ;                                             //[0xF0090040] : Interrupt register
    volatile uint32 IRQEN;                                           //[0xF0090044] : Interrupt enable register
    volatile uint32 IRQCLR;                                          //[0xF0090048] : Interrupt clear register
    volatile uint32 RESERVED4[1];                                    //[0xF009004C...0xF009004F] : reserved space
    volatile uint32 USMR;                                            //[0xF0090050] : Unsolicited Status Message Received
    volatile uint32 USMS;                                            //[0xF0090054] : Unsolicited Status Message Send
    volatile uint32 RESERVED5[16356];                                //[0xF0090058...0xF009FFE7] : reserved space
    volatile uint32 OCS;                                             //[0xF009FFE8] : OCDS Control and Status
    volatile uint32 KRSTCLR;                                         //[0xF009FFEC] : Reset Status Clear Register
    volatile uint32 KRST1;                                           //[0xF009FFF0] : Reset Register 1
    volatile uint32 KRST0;                                           //[0xF009FFF4] : Reset Register 0
    volatile uint32 ACCEN1;                                          //[0xF009FFF8] : Access Enable Register 1
    volatile uint32 ACCEN0;                                          //[0xF009FFFC] : Access Enable Register 0
} rba_Reg_HSCT_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_HSCT_tst HSCT            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_HSCT_CLC_DISR (RW) */
#define RBA_REG_HSCT_CLC_DISR_POS                                          RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_CLC_DISR_LEN                                          RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_CLC_DISS (R) */
#define RBA_REG_HSCT_CLC_DISS_POS                                          RBA_REG_HSCT_UL(1)
#define RBA_REG_HSCT_CLC_DISS_LEN                                          RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_CLC_EDIS (RW) */
#define RBA_REG_HSCT_CLC_EDIS_POS                                          RBA_REG_HSCT_UL(3)
#define RBA_REG_HSCT_CLC_EDIS_LEN                                          RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ID_MOD_REV (R) */
#define RBA_REG_HSCT_ID_MOD_REV_POS                                        RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_ID_MOD_REV_LEN                                        RBA_REG_HSCT_UL(8)

/* RBA_REG_HSCT_ID_MOD_TYPE (R) */
#define RBA_REG_HSCT_ID_MOD_TYPE_POS                                       RBA_REG_HSCT_UL(8)
#define RBA_REG_HSCT_ID_MOD_TYPE_LEN                                       RBA_REG_HSCT_UL(8)

/* RBA_REG_HSCT_ID_MOD_NUM (R) */
#define RBA_REG_HSCT_ID_MOD_NUM_POS                                        RBA_REG_HSCT_UL(16)
#define RBA_REG_HSCT_ID_MOD_NUM_LEN                                        RBA_REG_HSCT_UL(16)

/* RBA_REG_HSCT_INIT_SYS_CLK_EN (RW) */
#define RBA_REG_HSCT_INIT_SYS_CLK_EN_POS                                   RBA_REG_HSCT_UL(1)
#define RBA_REG_HSCT_INIT_SYS_CLK_EN_LEN                                   RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_INIT_SRCF (RW) */
#define RBA_REG_HSCT_INIT_SRCF_POS                                         RBA_REG_HSCT_UL(2)
#define RBA_REG_HSCT_INIT_SRCF_LEN                                         RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_INIT_IFM (RW) */
#define RBA_REG_HSCT_INIT_IFM_POS                                          RBA_REG_HSCT_UL(3)
#define RBA_REG_HSCT_INIT_IFM_LEN                                          RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_INIT_LHLR (RW) */
#define RBA_REG_HSCT_INIT_LHLR_POS                                         RBA_REG_HSCT_UL(10)
#define RBA_REG_HSCT_INIT_LHLR_LEN                                         RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_INIT_TXHD (RW) */
#define RBA_REG_HSCT_INIT_TXHD_POS                                         RBA_REG_HSCT_UL(16)
#define RBA_REG_HSCT_INIT_TXHD_LEN                                         RBA_REG_HSCT_UL(3)

/* RBA_REG_HSCT_INIT_RXHD (RW) */
#define RBA_REG_HSCT_INIT_RXHD_POS                                         RBA_REG_HSCT_UL(19)
#define RBA_REG_HSCT_INIT_RXHD_LEN                                         RBA_REG_HSCT_UL(3)

/* RBA_REG_HSCT_IFCTRL_IFCVS (RW) */
#define RBA_REG_HSCT_IFCTRL_IFCVS_POS                                      RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_IFCTRL_IFCVS_LEN                                      RBA_REG_HSCT_UL(8)

/* RBA_REG_HSCT_IFCTRL_SIFCV (W) */
#define RBA_REG_HSCT_IFCTRL_SIFCV_POS                                      RBA_REG_HSCT_UL(8)
#define RBA_REG_HSCT_IFCTRL_SIFCV_LEN                                      RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IFCTRL_MRXSPEED (RW) */
#define RBA_REG_HSCT_IFCTRL_MRXSPEED_POS                                   RBA_REG_HSCT_UL(16)
#define RBA_REG_HSCT_IFCTRL_MRXSPEED_LEN                                   RBA_REG_HSCT_UL(2)

/* RBA_REG_HSCT_IFCTRL_MTXSPEED (RW) */
#define RBA_REG_HSCT_IFCTRL_MTXSPEED_POS                                   RBA_REG_HSCT_UL(18)
#define RBA_REG_HSCT_IFCTRL_MTXSPEED_LEN                                   RBA_REG_HSCT_UL(2)

/* RBA_REG_HSCT_IFCTRL_IFTESTMD (RW) */
#define RBA_REG_HSCT_IFCTRL_IFTESTMD_POS                                   RBA_REG_HSCT_UL(20)
#define RBA_REG_HSCT_IFCTRL_IFTESTMD_LEN                                   RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_SLEEPCTRL_SLPEN (RW) */
#define RBA_REG_HSCT_SLEEPCTRL_SLPEN_POS                                   RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_SLEEPCTRL_SLPEN_LEN                                   RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_SLEEPCTRL_SLPCLKG (RW) */
#define RBA_REG_HSCT_SLEEPCTRL_SLPCLKG_POS                                 RBA_REG_HSCT_UL(1)
#define RBA_REG_HSCT_SLEEPCTRL_SLPCLKG_LEN                                 RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_CTSCTRL_CTS_FRAME (RW) */
#define RBA_REG_HSCT_CTSCTRL_CTS_FRAME_POS                                 RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_CTSCTRL_CTS_FRAME_LEN                                 RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_CTSCTRL_CTS_TXD (RW) */
#define RBA_REG_HSCT_CTSCTRL_CTS_TXD_POS                                   RBA_REG_HSCT_UL(1)
#define RBA_REG_HSCT_CTSCTRL_CTS_TXD_LEN                                   RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_CTSCTRL_CTS_RXD (RW) */
#define RBA_REG_HSCT_CTSCTRL_CTS_RXD_POS                                   RBA_REG_HSCT_UL(2)
#define RBA_REG_HSCT_CTSCTRL_CTS_RXD_LEN                                   RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_CTSCTRL_HSSL_CTS_FBD (RW) */
#define RBA_REG_HSCT_CTSCTRL_HSSL_CTS_FBD_POS                              RBA_REG_HSCT_UL(3)
#define RBA_REG_HSCT_CTSCTRL_HSSL_CTS_FBD_LEN                              RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_DISABLE_TX_DIS (RW) */
#define RBA_REG_HSCT_DISABLE_TX_DIS_POS                                    RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_DISABLE_TX_DIS_LEN                                    RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_DISABLE_RX_DIS (RW) */
#define RBA_REG_HSCT_DISABLE_RX_DIS_POS                                    RBA_REG_HSCT_UL(1)
#define RBA_REG_HSCT_DISABLE_RX_DIS_LEN                                    RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_DISABLE_RX_HEPD (RW) */
#define RBA_REG_HSCT_DISABLE_RX_HEPD_POS                                   RBA_REG_HSCT_UL(2)
#define RBA_REG_HSCT_DISABLE_RX_HEPD_LEN                                   RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_STAT_RX_PSIZE (RH) */
#define RBA_REG_HSCT_STAT_RX_PSIZE_POS                                     RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_STAT_RX_PSIZE_LEN                                     RBA_REG_HSCT_UL(3)

/* RBA_REG_HSCT_STAT_RX_CHANNEL (RH) */
#define RBA_REG_HSCT_STAT_RX_CHANNEL_POS                                   RBA_REG_HSCT_UL(3)
#define RBA_REG_HSCT_STAT_RX_CHANNEL_LEN                                   RBA_REG_HSCT_UL(4)

/* RBA_REG_HSCT_STAT_RX_SLEEP (RH) */
#define RBA_REG_HSCT_STAT_RX_SLEEP_POS                                     RBA_REG_HSCT_UL(7)
#define RBA_REG_HSCT_STAT_RX_SLEEP_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_STAT_TX_SLEEP (RH) */
#define RBA_REG_HSCT_STAT_TX_SLEEP_POS                                     RBA_REG_HSCT_UL(8)
#define RBA_REG_HSCT_STAT_TX_SLEEP_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_STAT_TX_PSIZE (RH) */
#define RBA_REG_HSCT_STAT_TX_PSIZE_POS                                     RBA_REG_HSCT_UL(12)
#define RBA_REG_HSCT_STAT_TX_PSIZE_LEN                                     RBA_REG_HSCT_UL(3)

/* RBA_REG_HSCT_STAT_TX_CHANNEL_TYPE (RH) */
#define RBA_REG_HSCT_STAT_TX_CHANNEL_TYPE_POS                              RBA_REG_HSCT_UL(16)
#define RBA_REG_HSCT_STAT_TX_CHANNEL_TYPE_LEN                              RBA_REG_HSCT_UL(4)

/* RBA_REG_HSCT_STAT_LIFCCMDR (RH) */
#define RBA_REG_HSCT_STAT_LIFCCMDR_POS                                     RBA_REG_HSCT_UL(24)
#define RBA_REG_HSCT_STAT_LIFCCMDR_LEN                                     RBA_REG_HSCT_UL(8)

/* RBA_REG_HSCT_IFSTAT_RX_STAT (RH) */
#define RBA_REG_HSCT_IFSTAT_RX_STAT_POS                                    RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_IFSTAT_RX_STAT_LEN                                    RBA_REG_HSCT_UL(3)

/* RBA_REG_HSCT_IFSTAT_TX_STAT (RH) */
#define RBA_REG_HSCT_IFSTAT_TX_STAT_POS                                    RBA_REG_HSCT_UL(3)
#define RBA_REG_HSCT_IFSTAT_TX_STAT_LEN                                    RBA_REG_HSCT_UL(2)

/* RBA_REG_HSCT_CONFIGPHY_PLLPON (RW) */
#define RBA_REG_HSCT_CONFIGPHY_PLLPON_POS                                  RBA_REG_HSCT_UL(1)
#define RBA_REG_HSCT_CONFIGPHY_PLLPON_LEN                                  RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_CONFIGPHY_PLLPE (RW) */
#define RBA_REG_HSCT_CONFIGPHY_PLLPE_POS                                   RBA_REG_HSCT_UL(2)
#define RBA_REG_HSCT_CONFIGPHY_PLLPE_LEN                                   RBA_REG_HSCT_UL(6)

/* RBA_REG_HSCT_CONFIGPHY_PLLWMF (RW) */
#define RBA_REG_HSCT_CONFIGPHY_PLLWMF_POS                                  RBA_REG_HSCT_UL(8)
#define RBA_REG_HSCT_CONFIGPHY_PLLWMF_LEN                                  RBA_REG_HSCT_UL(6)

/* RBA_REG_HSCT_CONFIGPHY_PLLKPKI (RW) */
#define RBA_REG_HSCT_CONFIGPHY_PLLKPKI_POS                                 RBA_REG_HSCT_UL(14)
#define RBA_REG_HSCT_CONFIGPHY_PLLKPKI_LEN                                 RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_CONFIGPHY_PHYRST (RW) */
#define RBA_REG_HSCT_CONFIGPHY_PHYRST_POS                                  RBA_REG_HSCT_UL(15)
#define RBA_REG_HSCT_CONFIGPHY_PHYRST_LEN                                  RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_CONFIGPHY_PLLKP (RW) */
#define RBA_REG_HSCT_CONFIGPHY_PLLKP_POS                                   RBA_REG_HSCT_UL(16)
#define RBA_REG_HSCT_CONFIGPHY_PLLKP_LEN                                   RBA_REG_HSCT_UL(3)

/* RBA_REG_HSCT_CONFIGPHY_PLLKI (RW) */
#define RBA_REG_HSCT_CONFIGPHY_PLLKI_POS                                   RBA_REG_HSCT_UL(19)
#define RBA_REG_HSCT_CONFIGPHY_PLLKI_LEN                                   RBA_REG_HSCT_UL(3)

/* RBA_REG_HSCT_CONFIGPHY_PLLIVR (RW) */
#define RBA_REG_HSCT_CONFIGPHY_PLLIVR_POS                                  RBA_REG_HSCT_UL(22)
#define RBA_REG_HSCT_CONFIGPHY_PLLIVR_LEN                                  RBA_REG_HSCT_UL(4)

/* RBA_REG_HSCT_CONFIGPHY_OSCCLKEN (RW) */
#define RBA_REG_HSCT_CONFIGPHY_OSCCLKEN_POS                                RBA_REG_HSCT_UL(28)
#define RBA_REG_HSCT_CONFIGPHY_OSCCLKEN_LEN                                RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_STATPHY_PLOCK (RH) */
#define RBA_REG_HSCT_STATPHY_PLOCK_POS                                     RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_STATPHY_PLOCK_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_STATPHY_RXLSA (RH) */
#define RBA_REG_HSCT_STATPHY_RXLSA_POS                                     RBA_REG_HSCT_UL(1)
#define RBA_REG_HSCT_STATPHY_RXLSA_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_STATPHY_TXLSA (RH) */
#define RBA_REG_HSCT_STATPHY_TXLSA_POS                                     RBA_REG_HSCT_UL(2)
#define RBA_REG_HSCT_STATPHY_TXLSA_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQ_HER (RH) */
#define RBA_REG_HSCT_IRQ_HER_POS                                           RBA_REG_HSCT_UL(1)
#define RBA_REG_HSCT_IRQ_HER_LEN                                           RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQ_PYER (RH) */
#define RBA_REG_HSCT_IRQ_PYER_POS                                          RBA_REG_HSCT_UL(2)
#define RBA_REG_HSCT_IRQ_PYER_LEN                                          RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQ_CER (RH) */
#define RBA_REG_HSCT_IRQ_CER_POS                                           RBA_REG_HSCT_UL(3)
#define RBA_REG_HSCT_IRQ_CER_LEN                                           RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQ_IFCFS (RH) */
#define RBA_REG_HSCT_IRQ_IFCFS_POS                                         RBA_REG_HSCT_UL(4)
#define RBA_REG_HSCT_IRQ_IFCFS_LEN                                         RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQ_SMER (RH) */
#define RBA_REG_HSCT_IRQ_SMER_POS                                          RBA_REG_HSCT_UL(5)
#define RBA_REG_HSCT_IRQ_SMER_LEN                                          RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQ_USMSF (RH) */
#define RBA_REG_HSCT_IRQ_USMSF_POS                                         RBA_REG_HSCT_UL(6)
#define RBA_REG_HSCT_IRQ_USMSF_LEN                                         RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQ_PLER (RH) */
#define RBA_REG_HSCT_IRQ_PLER_POS                                          RBA_REG_HSCT_UL(7)
#define RBA_REG_HSCT_IRQ_PLER_LEN                                          RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQ_USM (RH) */
#define RBA_REG_HSCT_IRQ_USM_POS                                           RBA_REG_HSCT_UL(8)
#define RBA_REG_HSCT_IRQ_USM_LEN                                           RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQ_PAR (RH) */
#define RBA_REG_HSCT_IRQ_PAR_POS                                           RBA_REG_HSCT_UL(9)
#define RBA_REG_HSCT_IRQ_PAR_LEN                                           RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQ_TXTE (RH) */
#define RBA_REG_HSCT_IRQ_TXTE_POS                                          RBA_REG_HSCT_UL(10)
#define RBA_REG_HSCT_IRQ_TXTE_LEN                                          RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQ_SFO (RH) */
#define RBA_REG_HSCT_IRQ_SFO_POS                                           RBA_REG_HSCT_UL(11)
#define RBA_REG_HSCT_IRQ_SFO_LEN                                           RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQ_SFU (RH) */
#define RBA_REG_HSCT_IRQ_SFU_POS                                           RBA_REG_HSCT_UL(12)
#define RBA_REG_HSCT_IRQ_SFU_LEN                                           RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQEN_HEREN (RW) */
#define RBA_REG_HSCT_IRQEN_HEREN_POS                                       RBA_REG_HSCT_UL(1)
#define RBA_REG_HSCT_IRQEN_HEREN_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQEN_PYEREN (RW) */
#define RBA_REG_HSCT_IRQEN_PYEREN_POS                                      RBA_REG_HSCT_UL(2)
#define RBA_REG_HSCT_IRQEN_PYEREN_LEN                                      RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQEN_CEREN (RW) */
#define RBA_REG_HSCT_IRQEN_CEREN_POS                                       RBA_REG_HSCT_UL(3)
#define RBA_REG_HSCT_IRQEN_CEREN_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQEN_IFCFSEN (RW) */
#define RBA_REG_HSCT_IRQEN_IFCFSEN_POS                                     RBA_REG_HSCT_UL(4)
#define RBA_REG_HSCT_IRQEN_IFCFSEN_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQEN_SMEREN (RW) */
#define RBA_REG_HSCT_IRQEN_SMEREN_POS                                      RBA_REG_HSCT_UL(5)
#define RBA_REG_HSCT_IRQEN_SMEREN_LEN                                      RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQEN_USMSFEN (RW) */
#define RBA_REG_HSCT_IRQEN_USMSFEN_POS                                     RBA_REG_HSCT_UL(6)
#define RBA_REG_HSCT_IRQEN_USMSFEN_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQEN_PLEREN (RW) */
#define RBA_REG_HSCT_IRQEN_PLEREN_POS                                      RBA_REG_HSCT_UL(7)
#define RBA_REG_HSCT_IRQEN_PLEREN_LEN                                      RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQEN_USMEN (RW) */
#define RBA_REG_HSCT_IRQEN_USMEN_POS                                       RBA_REG_HSCT_UL(8)
#define RBA_REG_HSCT_IRQEN_USMEN_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQEN_PAREN (RW) */
#define RBA_REG_HSCT_IRQEN_PAREN_POS                                       RBA_REG_HSCT_UL(9)
#define RBA_REG_HSCT_IRQEN_PAREN_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQEN_TXTEEN (RW) */
#define RBA_REG_HSCT_IRQEN_TXTEEN_POS                                      RBA_REG_HSCT_UL(10)
#define RBA_REG_HSCT_IRQEN_TXTEEN_LEN                                      RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQEN_SFOEN (RW) */
#define RBA_REG_HSCT_IRQEN_SFOEN_POS                                       RBA_REG_HSCT_UL(11)
#define RBA_REG_HSCT_IRQEN_SFOEN_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQEN_SFUEN (RW) */
#define RBA_REG_HSCT_IRQEN_SFUEN_POS                                       RBA_REG_HSCT_UL(12)
#define RBA_REG_HSCT_IRQEN_SFUEN_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQCLR_HERCLR (W) */
#define RBA_REG_HSCT_IRQCLR_HERCLR_POS                                     RBA_REG_HSCT_UL(1)
#define RBA_REG_HSCT_IRQCLR_HERCLR_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQCLR_PYERCLR (W) */
#define RBA_REG_HSCT_IRQCLR_PYERCLR_POS                                    RBA_REG_HSCT_UL(2)
#define RBA_REG_HSCT_IRQCLR_PYERCLR_LEN                                    RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQCLR_CERCLR (W) */
#define RBA_REG_HSCT_IRQCLR_CERCLR_POS                                     RBA_REG_HSCT_UL(3)
#define RBA_REG_HSCT_IRQCLR_CERCLR_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQCLR_IFCFSCLR (W) */
#define RBA_REG_HSCT_IRQCLR_IFCFSCLR_POS                                   RBA_REG_HSCT_UL(4)
#define RBA_REG_HSCT_IRQCLR_IFCFSCLR_LEN                                   RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQCLR_SMERCLR (W) */
#define RBA_REG_HSCT_IRQCLR_SMERCLR_POS                                    RBA_REG_HSCT_UL(5)
#define RBA_REG_HSCT_IRQCLR_SMERCLR_LEN                                    RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQCLR_USMSFCLR (W) */
#define RBA_REG_HSCT_IRQCLR_USMSFCLR_POS                                   RBA_REG_HSCT_UL(6)
#define RBA_REG_HSCT_IRQCLR_USMSFCLR_LEN                                   RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQCLR_PLERCLR (W) */
#define RBA_REG_HSCT_IRQCLR_PLERCLR_POS                                    RBA_REG_HSCT_UL(7)
#define RBA_REG_HSCT_IRQCLR_PLERCLR_LEN                                    RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQCLR_USMCLR (W) */
#define RBA_REG_HSCT_IRQCLR_USMCLR_POS                                     RBA_REG_HSCT_UL(8)
#define RBA_REG_HSCT_IRQCLR_USMCLR_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQCLR_PARCLR (W) */
#define RBA_REG_HSCT_IRQCLR_PARCLR_POS                                     RBA_REG_HSCT_UL(9)
#define RBA_REG_HSCT_IRQCLR_PARCLR_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQCLR_TXTECLR (W) */
#define RBA_REG_HSCT_IRQCLR_TXTECLR_POS                                    RBA_REG_HSCT_UL(10)
#define RBA_REG_HSCT_IRQCLR_TXTECLR_LEN                                    RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQCLR_SFOCLR (W) */
#define RBA_REG_HSCT_IRQCLR_SFOCLR_POS                                     RBA_REG_HSCT_UL(11)
#define RBA_REG_HSCT_IRQCLR_SFOCLR_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_IRQCLR_SFUCLR (W) */
#define RBA_REG_HSCT_IRQCLR_SFUCLR_POS                                     RBA_REG_HSCT_UL(12)
#define RBA_REG_HSCT_IRQCLR_SFUCLR_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_USMR_USMR (RH) */
#define RBA_REG_HSCT_USMR_USMR_POS                                         RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_USMR_USMR_LEN                                         RBA_REG_HSCT_UL(32)

/* RBA_REG_HSCT_USMS_USMS (RW) */
#define RBA_REG_HSCT_USMS_USMS_POS                                         RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_USMS_USMS_LEN                                         RBA_REG_HSCT_UL(32)

/* RBA_REG_HSCT_OCS_TGS (RW) */
#define RBA_REG_HSCT_OCS_TGS_POS                                           RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_OCS_TGS_LEN                                           RBA_REG_HSCT_UL(2)

/* RBA_REG_HSCT_OCS_TGB (RW) */
#define RBA_REG_HSCT_OCS_TGB_POS                                           RBA_REG_HSCT_UL(2)
#define RBA_REG_HSCT_OCS_TGB_LEN                                           RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_OCS_TG_P (W) */
#define RBA_REG_HSCT_OCS_TG_P_POS                                          RBA_REG_HSCT_UL(3)
#define RBA_REG_HSCT_OCS_TG_P_LEN                                          RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_OCS_SUS (RW) */
#define RBA_REG_HSCT_OCS_SUS_POS                                           RBA_REG_HSCT_UL(24)
#define RBA_REG_HSCT_OCS_SUS_LEN                                           RBA_REG_HSCT_UL(4)

/* RBA_REG_HSCT_OCS_SUS_P (W) */
#define RBA_REG_HSCT_OCS_SUS_P_POS                                         RBA_REG_HSCT_UL(28)
#define RBA_REG_HSCT_OCS_SUS_P_LEN                                         RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_OCS_SUSSTA (RH) */
#define RBA_REG_HSCT_OCS_SUSSTA_POS                                        RBA_REG_HSCT_UL(29)
#define RBA_REG_HSCT_OCS_SUSSTA_LEN                                        RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_KRSTCLR_CLR (W) */
#define RBA_REG_HSCT_KRSTCLR_CLR_POS                                       RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_KRSTCLR_CLR_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_KRST1_RST (RWH) */
#define RBA_REG_HSCT_KRST1_RST_POS                                         RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_KRST1_RST_LEN                                         RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_KRST0_RST (RWH) */
#define RBA_REG_HSCT_KRST0_RST_POS                                         RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_KRST0_RST_LEN                                         RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_KRST0_RSTSTAT (RH) */
#define RBA_REG_HSCT_KRST0_RSTSTAT_POS                                     RBA_REG_HSCT_UL(1)
#define RBA_REG_HSCT_KRST0_RSTSTAT_LEN                                     RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN0 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN0_POS                                        RBA_REG_HSCT_UL(0)
#define RBA_REG_HSCT_ACCEN0_EN0_LEN                                        RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN1 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN1_POS                                        RBA_REG_HSCT_UL(1)
#define RBA_REG_HSCT_ACCEN0_EN1_LEN                                        RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN2 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN2_POS                                        RBA_REG_HSCT_UL(2)
#define RBA_REG_HSCT_ACCEN0_EN2_LEN                                        RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN3 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN3_POS                                        RBA_REG_HSCT_UL(3)
#define RBA_REG_HSCT_ACCEN0_EN3_LEN                                        RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN4 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN4_POS                                        RBA_REG_HSCT_UL(4)
#define RBA_REG_HSCT_ACCEN0_EN4_LEN                                        RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN5 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN5_POS                                        RBA_REG_HSCT_UL(5)
#define RBA_REG_HSCT_ACCEN0_EN5_LEN                                        RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN6 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN6_POS                                        RBA_REG_HSCT_UL(6)
#define RBA_REG_HSCT_ACCEN0_EN6_LEN                                        RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN7 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN7_POS                                        RBA_REG_HSCT_UL(7)
#define RBA_REG_HSCT_ACCEN0_EN7_LEN                                        RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN8 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN8_POS                                        RBA_REG_HSCT_UL(8)
#define RBA_REG_HSCT_ACCEN0_EN8_LEN                                        RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN9 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN9_POS                                        RBA_REG_HSCT_UL(9)
#define RBA_REG_HSCT_ACCEN0_EN9_LEN                                        RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN10 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN10_POS                                       RBA_REG_HSCT_UL(10)
#define RBA_REG_HSCT_ACCEN0_EN10_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN11 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN11_POS                                       RBA_REG_HSCT_UL(11)
#define RBA_REG_HSCT_ACCEN0_EN11_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN12 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN12_POS                                       RBA_REG_HSCT_UL(12)
#define RBA_REG_HSCT_ACCEN0_EN12_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN13 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN13_POS                                       RBA_REG_HSCT_UL(13)
#define RBA_REG_HSCT_ACCEN0_EN13_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN14 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN14_POS                                       RBA_REG_HSCT_UL(14)
#define RBA_REG_HSCT_ACCEN0_EN14_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN15 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN15_POS                                       RBA_REG_HSCT_UL(15)
#define RBA_REG_HSCT_ACCEN0_EN15_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN16 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN16_POS                                       RBA_REG_HSCT_UL(16)
#define RBA_REG_HSCT_ACCEN0_EN16_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN17 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN17_POS                                       RBA_REG_HSCT_UL(17)
#define RBA_REG_HSCT_ACCEN0_EN17_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN18 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN18_POS                                       RBA_REG_HSCT_UL(18)
#define RBA_REG_HSCT_ACCEN0_EN18_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN19 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN19_POS                                       RBA_REG_HSCT_UL(19)
#define RBA_REG_HSCT_ACCEN0_EN19_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN20 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN20_POS                                       RBA_REG_HSCT_UL(20)
#define RBA_REG_HSCT_ACCEN0_EN20_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN21 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN21_POS                                       RBA_REG_HSCT_UL(21)
#define RBA_REG_HSCT_ACCEN0_EN21_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN22 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN22_POS                                       RBA_REG_HSCT_UL(22)
#define RBA_REG_HSCT_ACCEN0_EN22_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN23 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN23_POS                                       RBA_REG_HSCT_UL(23)
#define RBA_REG_HSCT_ACCEN0_EN23_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN24 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN24_POS                                       RBA_REG_HSCT_UL(24)
#define RBA_REG_HSCT_ACCEN0_EN24_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN25 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN25_POS                                       RBA_REG_HSCT_UL(25)
#define RBA_REG_HSCT_ACCEN0_EN25_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN26 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN26_POS                                       RBA_REG_HSCT_UL(26)
#define RBA_REG_HSCT_ACCEN0_EN26_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN27 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN27_POS                                       RBA_REG_HSCT_UL(27)
#define RBA_REG_HSCT_ACCEN0_EN27_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN28 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN28_POS                                       RBA_REG_HSCT_UL(28)
#define RBA_REG_HSCT_ACCEN0_EN28_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN29 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN29_POS                                       RBA_REG_HSCT_UL(29)
#define RBA_REG_HSCT_ACCEN0_EN29_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN30 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN30_POS                                       RBA_REG_HSCT_UL(30)
#define RBA_REG_HSCT_ACCEN0_EN30_LEN                                       RBA_REG_HSCT_UL(1)

/* RBA_REG_HSCT_ACCEN0_EN31 (RW) */
#define RBA_REG_HSCT_ACCEN0_EN31_POS                                       RBA_REG_HSCT_UL(31)
#define RBA_REG_HSCT_ACCEN0_EN31_LEN                                       RBA_REG_HSCT_UL(1)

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
