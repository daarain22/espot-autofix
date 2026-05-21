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

#ifndef RBA_PSI5S_ST_DEV3PLUS_C1_H
#define RBA_PSI5S_ST_DEV3PLUS_C1_H

#include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_PSI5S_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module PSI5S on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 LINCR1;                                          //[0xF7F78000] : PSI5-S LIN Control Register 1
    volatile uint32 LINIER;                                          //[0xF7F78004] : PSI5-S LIN Interrupt enable register
    volatile uint32 LINSR;                                           //[0xF7F78008] : PSI5-S LIN Status Register
    volatile uint32 RESERVED0[1];                                    //[0xF7F7800C...0xF7F7800F] : reserved space
    volatile uint32 UARTCR;                                          //[0xF7F78010] : PSI5-S UART Mode Control Register
    volatile uint32 UARTSR;                                          //[0xF7F78014] : PSI5-S UART Mode Status Register
    volatile uint32 RESERVED1[3];                                    //[0xF7F78018...0xF7F78023] : reserved space
    volatile uint32 LINFBRR;                                         //[0xF7F78024] : PSI5-S LIN Fractional Baud Rate Register
    volatile uint32 LINIBRR;                                         //[0xF7F78028] : PSI5-S LIN Integer Baud Rate Register
    volatile uint32 RESERVED2[1];                                    //[0xF7F7802C...0xF7F7802F] : reserved space
    volatile uint32 LINCR2;                                          //[0xF7F78030] : PSI5-S LIN Control Register 2
    volatile uint32 RESERVED3[1];                                    //[0xF7F78034...0xF7F78037] : reserved space
    volatile uint32 BDRL;                                            //[0xF7F78038] : PSI5-S Buffer Data Register Least Significant
    volatile uint32 BDRM;                                            //[0xF7F7803C] : PSI5-S Buffer Data Register Most Significant
    volatile uint32 RESERVED4[3];                                    //[0xF7F78040...0xF7F7804B] : reserved space
    volatile uint32 GCR;                                             //[0xF7F7804C] : PSI5-S Global Control register
    volatile uint32 UARTPTO;                                         //[0xF7F78050] : PSI5-S UART Preset Timeout Register
    volatile uint32 UARTCTO;                                         //[0xF7F78054] : UPSI5-S ART Current Timeout register
    volatile uint32 DMATXE;                                          //[0xF7F78058] : DMA Tx Enable Register
    volatile uint32 DMARXE;                                          //[0xF7F7805C] : DMA Rx Enable Register
    volatile uint32 PTD;                                             //[0xF7F78060] : PSI5-S UART Tx Idle Delay Time Register
    volatile uint32 RESERVED5[20];                                   //[0xF7F78064...0xF7F780B3] : reserved space
    volatile uint32 GLCR;                                            //[0xF7F780B4] : PSI5-S Global Control Register
    volatile uint32 GLSR;                                            //[0xF7F780B8] : PSI5-S Global Status Register
    volatile uint32 CH_BASE_ADDR;                                    //[0xF7F780BC] : PSI5-S CHANNEL_BASE_ADDRESS
    volatile uint32 MRU_BUF2_REG[4];                                 //[0xF7F780C0...0xF7F780CC] : PSI5-S MRU OUTPUT BUFFER2 REGISTER0
    volatile uint32 WD_DDTRIG_CLKDIV[4];                             //[0xF7F780D0...0xF7F780DC] : PSI5-S Clock Divider "0" for WatchDog and DownStream Data Shift Register Trigger Counters. Used for Channel1 and Channel2
    volatile uint32 MBOX_SR_IRQ;                                     //[0xF7F780E0] : PSI5-S Mbox Status Irq
    volatile uint32 ERR_SR_IRQ;                                      //[0xF7F780E4] : PSI5-S Error Status Irq
    volatile uint32 MBOX_SEL_IRQ0;                                   //[0xF7F780E8] : PSI5-S Mailbox select IRQ[irq_n]
    volatile uint32 ERR_SEL_IRQ0;                                    //[0xF7F780EC] : PSI5-S Error Select IRQ[iq_n]
    volatile uint32 MBOX_SEL_IRQ1;                                   //[0xF7F780F0] : PSI5-S Mailbox select IRQ[irq_n]
    volatile uint32 ERR_SEL_IRQ1;                                    //[0xF7F780F4] : PSI5-S Error Select IRQ[iq_n]
    volatile uint32 MBOX_SEL_IRQ2;                                   //[0xF7F780F8] : PSI5-S Mailbox select IRQ[irq_n]
    volatile uint32 ERR_SEL_IRQ2;                                    //[0xF7F780FC] : PSI5-S Error Select IRQ[iq_n]
    volatile uint32 MBOX_SEL_IRQ3;                                   //[0xF7F78100] : PSI5-S Mailbox select IRQ[irq_n]
    volatile uint32 ERR_SEL_IRQ3;                                    //[0xF7F78104] : PSI5-S Error Select IRQ[iq_n]
    volatile uint32 MBOX_SEL_IRQ4;                                   //[0xF7F78108] : PSI5-S Mailbox select IRQ[irq_n]
    volatile uint32 ERR_SEL_IRQ4;                                    //[0xF7F7810C] : PSI5-S Error Select IRQ[iq_n]
    volatile uint32 MBOX_SEL_IRQ5;                                   //[0xF7F78110] : PSI5-S Mailbox select IRQ[irq_n]
    volatile uint32 ERR_SEL_IRQ5;                                    //[0xF7F78114] : PSI5-S Error Select IRQ[iq_n]
    volatile uint32 MBOX_SEL_IRQ6;                                   //[0xF7F78118] : PSI5-S Mailbox select IRQ[irq_n]
    volatile uint32 ERR_SEL_IRQ6;                                    //[0xF7F7811C] : PSI5-S Error Select IRQ[iq_n]
    volatile uint32 MBOX_SEL_IRQ7;                                   //[0xF7F78120] : PSI5-S Mailbox select IRQ[irq_n]
    volatile uint32 ERR_SEL_IRQ7;                                    //[0xF7F78124] : PSI5-S Error Select IRQ[iq_n]
    volatile uint32 WDGTSSR;                                         //[0xF7F78128] : PSI5-S Watchdog Error Status and Watchdog Timestamp status register
    volatile uint32 RESERVED6[16];                                   //[0xF7F7812C...0xF7F7816B] : reserved space
    volatile uint32 MSGA_CH0;                                        //[0xF7F7816C] : PSI5-S channel 0 message configuration register A
    volatile uint32 MSGB_CH0;                                        //[0xF7F78170] : PSI5-S channel 0 message configuration register B
    volatile uint32 RESERVED7[1];                                    //[0xF7F78174...0xF7F78177] : reserved space
    volatile uint32 MBOX_SR_CH0;                                     //[0xF7F78178] : PSI5-S Mailbox status register channel0
    volatile uint32 RESERVED8[5];                                    //[0xF7F7817C...0xF7F7818F] : reserved space
    volatile uint32 MSGA_CH1;                                        //[0xF7F78190] : PSI5-S channel message configuration register A
    volatile uint32 MSGB_CH1;                                        //[0xF7F78194] : PSI5-S channel message configuration register B
    volatile uint32 RESERVED9[1];                                    //[0xF7F78198...0xF7F7819B] : reserved space
    volatile uint32 MBOX_SR_CH1;                                     //[0xF7F7819C] : PSI5-S Mailbox status register channel
    volatile uint32 WD_CFGR_CH1;                                     //[0xF7F781A0] : PSI5-S channel watchdog configuration register
    volatile uint32 DDTRIG_OFFR_CH1;                                 //[0xF7F781A4] : PSI5-S DDSR Trigger offset register channel
    volatile uint32 DDTRIG_PERR_CH1;                                 //[0xF7F781A8] : PSI5-S DDSR Trigger period register channel
    volatile uint32 E2SCR_CH1;                                       //[0xF7F781AC] : PSI5-S ECU to Sensor Control Register
    volatile uint32 E2SSR_CH1;                                       //[0xF7F781B0] : PSI5-S ECU to Sensor Status Register
    volatile uint32 DDSR_H_CH1;                                      //[0xF7F781B4] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register High
    volatile uint32 DDSR_L_CH1;                                      //[0xF7F781B8] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register Low
    volatile uint32 RESERVED10[4];                                   //[0xF7F781BC...0xF7F781CB] : reserved space
    volatile uint32 MSGA_CH2;                                        //[0xF7F781CC] : PSI5-S channel message configuration register A
    volatile uint32 MSGB_CH2;                                        //[0xF7F781D0] : PSI5-S channel message configuration register B
    volatile uint32 RESERVED11[1];                                   //[0xF7F781D4...0xF7F781D7] : reserved space
    volatile uint32 MBOX_SR_CH2;                                     //[0xF7F781D8] : PSI5-S Mailbox status register channel
    volatile uint32 WD_CFGR_CH2;                                     //[0xF7F781DC] : PSI5-S channel watchdog configuration register
    volatile uint32 DDTRIG_OFFR_CH2;                                 //[0xF7F781E0] : PSI5-S DDSR Trigger offset register channel
    volatile uint32 DDTRIG_PERR_CH2;                                 //[0xF7F781E4] : PSI5-S DDSR Trigger period register channel
    volatile uint32 E2SCR_CH2;                                       //[0xF7F781E8] : PSI5-S ECU to Sensor Control Register
    volatile uint32 E2SSR_CH2;                                       //[0xF7F781EC] : PSI5-S ECU to Sensor Status Register
    volatile uint32 DDSR_H_CH2;                                      //[0xF7F781F0] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register High
    volatile uint32 DDSR_L_CH2;                                      //[0xF7F781F4] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register Low
    volatile uint32 RESERVED12[4];                                   //[0xF7F781F8...0xF7F78207] : reserved space
    volatile uint32 MSGA_CH3;                                        //[0xF7F78208] : PSI5-S channel message configuration register A
    volatile uint32 MSGB_CH3;                                        //[0xF7F7820C] : PSI5-S channel message configuration register B
    volatile uint32 RESERVED13[1];                                   //[0xF7F78210...0xF7F78213] : reserved space
    volatile uint32 MBOX_SR_CH3;                                     //[0xF7F78214] : PSI5-S Mailbox status register channel
    volatile uint32 WD_CFGR_CH3;                                     //[0xF7F78218] : PSI5-S channel watchdog configuration register
    volatile uint32 DDTRIG_OFFR_CH3;                                 //[0xF7F7821C] : PSI5-S DDSR Trigger offset register channel
    volatile uint32 DDTRIG_PERR_CH3;                                 //[0xF7F78220] : PSI5-S DDSR Trigger period register channel
    volatile uint32 E2SCR_CH3;                                       //[0xF7F78224] : PSI5-S ECU to Sensor Control Register
    volatile uint32 E2SSR_CH3;                                       //[0xF7F78228] : PSI5-S ECU to Sensor Status Register
    volatile uint32 DDSR_H_CH3;                                      //[0xF7F7822C] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register High
    volatile uint32 DDSR_L_CH3;                                      //[0xF7F78230] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register Low
    volatile uint32 RESERVED14[4];                                   //[0xF7F78234...0xF7F78243] : reserved space
    volatile uint32 MSGA_CH4;                                        //[0xF7F78244] : PSI5-S channel message configuration register A
    volatile uint32 MSGB_CH4;                                        //[0xF7F78248] : PSI5-S channel message configuration register B
    volatile uint32 RESERVED15[1];                                   //[0xF7F7824C...0xF7F7824F] : reserved space
    volatile uint32 MBOX_SR_CH4;                                     //[0xF7F78250] : PSI5-S Mailbox status register channel
    volatile uint32 WD_CFGR_CH4;                                     //[0xF7F78254] : PSI5-S channel watchdog configuration register
    volatile uint32 DDTRIG_OFFR_CH4;                                 //[0xF7F78258] : PSI5-S DDSR Trigger offset register channel
    volatile uint32 DDTRIG_PERR_CH4;                                 //[0xF7F7825C] : PSI5-S DDSR Trigger period register channel
    volatile uint32 E2SCR_CH4;                                       //[0xF7F78260] : PSI5-S ECU to Sensor Control Register
    volatile uint32 E2SSR_CH4;                                       //[0xF7F78264] : PSI5-S ECU to Sensor Status Register
    volatile uint32 DDSR_H_CH4;                                      //[0xF7F78268] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register High
    volatile uint32 DDSR_L_CH4;                                      //[0xF7F7826C] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register Low
    volatile uint32 RESERVED16[4];                                   //[0xF7F78270...0xF7F7827F] : reserved space
    volatile uint32 MSGA_CH5;                                        //[0xF7F78280] : PSI5-S channel message configuration register A
    volatile uint32 MSGB_CH5;                                        //[0xF7F78284] : PSI5-S channel message configuration register B
    volatile uint32 RESERVED17[1];                                   //[0xF7F78288...0xF7F7828B] : reserved space
    volatile uint32 MBOX_SR_CH5;                                     //[0xF7F7828C] : PSI5-S Mailbox status register channel
    volatile uint32 WD_CFGR_CH5;                                     //[0xF7F78290] : PSI5-S channel watchdog configuration register
    volatile uint32 DDTRIG_OFFR_CH5;                                 //[0xF7F78294] : PSI5-S DDSR Trigger offset register channel
    volatile uint32 DDTRIG_PERR_CH5;                                 //[0xF7F78298] : PSI5-S DDSR Trigger period register channel
    volatile uint32 E2SCR_CH5;                                       //[0xF7F7829C] : PSI5-S ECU to Sensor Control Register
    volatile uint32 E2SSR_CH5;                                       //[0xF7F782A0] : PSI5-S ECU to Sensor Status Register
    volatile uint32 DDSR_H_CH5;                                      //[0xF7F782A4] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register High
    volatile uint32 DDSR_L_CH5;                                      //[0xF7F782A8] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register Low
    volatile uint32 RESERVED18[4];                                   //[0xF7F782AC...0xF7F782BB] : reserved space
    volatile uint32 MSGA_CH6;                                        //[0xF7F782BC] : PSI5-S channel message configuration register A
    volatile uint32 MSGB_CH6;                                        //[0xF7F782C0] : PSI5-S channel message configuration register B
    volatile uint32 RESERVED19[1];                                   //[0xF7F782C4...0xF7F782C7] : reserved space
    volatile uint32 MBOX_SR_CH6;                                     //[0xF7F782C8] : PSI5-S Mailbox status register channel
    volatile uint32 WD_CFGR_CH6;                                     //[0xF7F782CC] : PSI5-S channel watchdog configuration register
    volatile uint32 DDTRIG_OFFR_CH6;                                 //[0xF7F782D0] : PSI5-S DDSR Trigger offset register channel
    volatile uint32 DDTRIG_PERR_CH6;                                 //[0xF7F782D4] : PSI5-S DDSR Trigger period register channel
    volatile uint32 E2SCR_CH6;                                       //[0xF7F782D8] : PSI5-S ECU to Sensor Control Register
    volatile uint32 E2SSR_CH6;                                       //[0xF7F782DC] : PSI5-S ECU to Sensor Status Register
    volatile uint32 DDSR_H_CH6;                                      //[0xF7F782E0] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register High
    volatile uint32 DDSR_L_CH6;                                      //[0xF7F782E4] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register Low
    volatile uint32 RESERVED20[4];                                   //[0xF7F782E8...0xF7F782F7] : reserved space
    volatile uint32 MSGA_CH7;                                        //[0xF7F782F8] : PSI5-S channel message configuration register A
    volatile uint32 MSGB_CH7;                                        //[0xF7F782FC] : PSI5-S channel message configuration register B
    volatile uint32 RESERVED21[1];                                   //[0xF7F78300...0xF7F78303] : reserved space
    volatile uint32 MBOX_SR_CH7;                                     //[0xF7F78304] : PSI5-S Mailbox status register channel
    volatile uint32 WD_CFGR_CH7;                                     //[0xF7F78308] : PSI5-S channel watchdog configuration register
    volatile uint32 DDTRIG_OFFR_CH7;                                 //[0xF7F7830C] : PSI5-S DDSR Trigger offset register channel
    volatile uint32 DDTRIG_PERR_CH7;                                 //[0xF7F78310] : PSI5-S DDSR Trigger period register channel
    volatile uint32 E2SCR_CH7;                                       //[0xF7F78314] : PSI5-S ECU to Sensor Control Register
    volatile uint32 E2SSR_CH7;                                       //[0xF7F78318] : PSI5-S ECU to Sensor Status Register
    volatile uint32 DDSR_H_CH7;                                      //[0xF7F7831C] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register High
    volatile uint32 DDSR_L_CH7;                                      //[0xF7F78320] : PSI5-S channel1 ECU to Sensor Downstream Data Shift Register Low
} rba_Reg_PSI5S_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_PSI5S_tst PSI5S          RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_PSI5S_LINCR1_INIT (RO) */
#define RBA_REG_PSI5S_LINCR1_INIT_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_LINCR1_INIT_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINCR1_SLEEP (RO) */
#define RBA_REG_PSI5S_LINCR1_SLEEP_POS                                     RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_LINCR1_SLEEP_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINCR1_RBLM (RW) */
#define RBA_REG_PSI5S_LINCR1_RBLM_POS                                      RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_LINCR1_RBLM_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINCR1_LBKM (RW) */
#define RBA_REG_PSI5S_LINCR1_LBKM_POS                                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_LINCR1_LBKM_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINCR1_SLFM (RW) */
#define RBA_REG_PSI5S_LINCR1_SLFM_POS                                      RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_LINCR1_SLFM_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINCR1_AUTOWU (RW) */
#define RBA_REG_PSI5S_LINCR1_AUTOWU_POS                                    RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_LINCR1_AUTOWU_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINIER_DTIE (RW) */
#define RBA_REG_PSI5S_LINIER_DTIE_POS                                      RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_LINIER_DTIE_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINIER_DRIE (RW) */
#define RBA_REG_PSI5S_LINIER_DRIE_POS                                      RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_LINIER_DRIE_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINIER_TOIE (RW) */
#define RBA_REG_PSI5S_LINIER_TOIE_POS                                      RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_LINIER_TOIE_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINIER_WUIE (RW) */
#define RBA_REG_PSI5S_LINIER_WUIE_POS                                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_LINIER_WUIE_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINIER_BOIE (RW) */
#define RBA_REG_PSI5S_LINIER_BOIE_POS                                      RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_LINIER_BOIE_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINIER_FEIE (RW) */
#define RBA_REG_PSI5S_LINIER_FEIE_POS                                      RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_LINIER_FEIE_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINIER_OCIE (RW) */
#define RBA_REG_PSI5S_LINIER_OCIE_POS                                      RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_LINIER_OCIE_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINIER_SZIE (RW) */
#define RBA_REG_PSI5S_LINIER_SZIE_POS                                      RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_LINIER_SZIE_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINSR_LINS0 (RO) */
#define RBA_REG_PSI5S_LINSR_LINS0_POS                                      RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_LINSR_LINS0_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINSR_LINS1 (RO) */
#define RBA_REG_PSI5S_LINSR_LINS1_POS                                      RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_LINSR_LINS1_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINSR_LINS2 (RO) */
#define RBA_REG_PSI5S_LINSR_LINS2_POS                                      RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_LINSR_LINS2_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINSR_LINS3 (RO) */
#define RBA_REG_PSI5S_LINSR_LINS3_POS                                      RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_LINSR_LINS3_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_UART (RW) */
#define RBA_REG_PSI5S_UARTCR_UART_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_UARTCR_UART_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_WL0 (RW) */
#define RBA_REG_PSI5S_UARTCR_WL0_POS                                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_UARTCR_WL0_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_PCE_RX (RW) */
#define RBA_REG_PSI5S_UARTCR_PCE_RX_POS                                    RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_UARTCR_PCE_RX_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_PC0 (RW) */
#define RBA_REG_PSI5S_UARTCR_PC0_POS                                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_UARTCR_PC0_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_TXEN (RW) */
#define RBA_REG_PSI5S_UARTCR_TXEN_POS                                      RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_UARTCR_TXEN_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_RXEN (RW) */
#define RBA_REG_PSI5S_UARTCR_RXEN_POS                                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_UARTCR_RXEN_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_PC1 (RW) */
#define RBA_REG_PSI5S_UARTCR_PC1_POS                                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_UARTCR_PC1_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_WL1 (RW) */
#define RBA_REG_PSI5S_UARTCR_WL1_POS                                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_UARTCR_WL1_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_TFBM (RW) */
#define RBA_REG_PSI5S_UARTCR_TFBM_POS                                      RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_UARTCR_TFBM_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_RFBM (RW) */
#define RBA_REG_PSI5S_UARTCR_RFBM_POS                                      RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_UARTCR_RFBM_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_RDFLRFC (RW) */
#define RBA_REG_PSI5S_UARTCR_RDFLRFC_POS                                   RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_UARTCR_RDFLRFC_LEN                                   RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_UARTCR_TDFLTFC (RW) */
#define RBA_REG_PSI5S_UARTCR_TDFLTFC_POS                                   RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_UARTCR_TDFLTFC_LEN                                   RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_UARTCR_WLS (RW) */
#define RBA_REG_PSI5S_UARTCR_WLS_POS                                       RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_UARTCR_WLS_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_SBUR (RW) */
#define RBA_REG_PSI5S_UARTCR_SBUR_POS                                      RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_UARTCR_SBUR_LEN                                      RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_UARTCR_PCE_TXDTU (RW) */
#define RBA_REG_PSI5S_UARTCR_PCE_TXDTU_POS                                 RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_UARTCR_PCE_TXDTU_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_NEF (RW) */
#define RBA_REG_PSI5S_UARTCR_NEF_POS                                       RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_UARTCR_NEF_LEN                                       RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_UARTCR_ROSE (RW) */
#define RBA_REG_PSI5S_UARTCR_ROSE_POS                                      RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_UARTCR_ROSE_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTCR_OSR (RW) */
#define RBA_REG_PSI5S_UARTCR_OSR_POS                                       RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_UARTCR_OSR_LEN                                       RBA_REG_PSI5S_UL(4)

/* RBA_REG_PSI5S_UARTCR_CSP (RW) */
#define RBA_REG_PSI5S_UARTCR_CSP_POS                                       RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_UARTCR_CSP_LEN                                       RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_UARTCR_MIS (RW) */
#define RBA_REG_PSI5S_UARTCR_MIS_POS                                       RBA_REG_PSI5S_UL(31)
#define RBA_REG_PSI5S_UARTCR_MIS_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_NF (W1C) */
#define RBA_REG_PSI5S_UARTSR_NF_POS                                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_UARTSR_NF_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_DTF (W1C) */
#define RBA_REG_PSI5S_UARTSR_DTF_POS                                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_UARTSR_DTF_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_DRF (W1C) */
#define RBA_REG_PSI5S_UARTSR_DRF_POS                                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_UARTSR_DRF_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_TO (W1C) */
#define RBA_REG_PSI5S_UARTSR_TO_POS                                        RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_UARTSR_TO_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_RFNE (RO) */
#define RBA_REG_PSI5S_UARTSR_RFNE_POS                                      RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_UARTSR_RFNE_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_WUF (W1C) */
#define RBA_REG_PSI5S_UARTSR_WUF_POS                                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_UARTSR_WUF_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_RDI (W1C) */
#define RBA_REG_PSI5S_UARTSR_RDI_POS                                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_UARTSR_RDI_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_BOF (W1C) */
#define RBA_REG_PSI5S_UARTSR_BOF_POS                                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_UARTSR_BOF_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_FEF (W1C) */
#define RBA_REG_PSI5S_UARTSR_FEF_POS                                       RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_UARTSR_FEF_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_RMB (W1C) */
#define RBA_REG_PSI5S_UARTSR_RMB_POS                                       RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_UARTSR_RMB_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_PE0 (W1C) */
#define RBA_REG_PSI5S_UARTSR_PE0_POS                                       RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_UARTSR_PE0_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_PE1 (W1C) */
#define RBA_REG_PSI5S_UARTSR_PE1_POS                                       RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_UARTSR_PE1_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_PE2 (W1C) */
#define RBA_REG_PSI5S_UARTSR_PE2_POS                                       RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_UARTSR_PE2_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_PE3 (W1C) */
#define RBA_REG_PSI5S_UARTSR_PE3_POS                                       RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_UARTSR_PE3_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_OCF (W1C) */
#define RBA_REG_PSI5S_UARTSR_OCF_POS                                       RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_UARTSR_OCF_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTSR_SZF (W1C) */
#define RBA_REG_PSI5S_UARTSR_SZF_POS                                       RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_UARTSR_SZF_LEN                                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_LINFBRR_FBR (RW) */
#define RBA_REG_PSI5S_LINFBRR_FBR_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_LINFBRR_FBR_LEN                                      RBA_REG_PSI5S_UL(4)

/* RBA_REG_PSI5S_LINIBRR_IBR (RW) */
#define RBA_REG_PSI5S_LINIBRR_IBR_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_LINIBRR_IBR_LEN                                      RBA_REG_PSI5S_UL(20)

/* RBA_REG_PSI5S_LINCR2_ABRQ (RO) */
#define RBA_REG_PSI5S_LINCR2_ABRQ_POS                                      RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_LINCR2_ABRQ_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_BDRL_DATA_TX0 (RW) */
#define RBA_REG_PSI5S_BDRL_DATA_TX0_POS                                    RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_BDRL_DATA_TX0_LEN                                    RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_BDRL_DATA_TX1 (RW) */
#define RBA_REG_PSI5S_BDRL_DATA_TX1_POS                                    RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_BDRL_DATA_TX1_LEN                                    RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_BDRL_DATA_TX2 (RW) */
#define RBA_REG_PSI5S_BDRL_DATA_TX2_POS                                    RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_BDRL_DATA_TX2_LEN                                    RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_BDRL_DATA_TX3 (RW) */
#define RBA_REG_PSI5S_BDRL_DATA_TX3_POS                                    RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_BDRL_DATA_TX3_LEN                                    RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_BDRM_DATA_RX0 (RW) */
#define RBA_REG_PSI5S_BDRM_DATA_RX0_POS                                    RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_BDRM_DATA_RX0_LEN                                    RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_BDRM_DATA_RX1 (RW) */
#define RBA_REG_PSI5S_BDRM_DATA_RX1_POS                                    RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_BDRM_DATA_RX1_LEN                                    RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_BDRM_DATA_RX2 (RW) */
#define RBA_REG_PSI5S_BDRM_DATA_RX2_POS                                    RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_BDRM_DATA_RX2_LEN                                    RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_BDRM_DATA_RX3 (RW) */
#define RBA_REG_PSI5S_BDRM_DATA_RX3_POS                                    RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_BDRM_DATA_RX3_LEN                                    RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_GCR_SR (RO) */
#define RBA_REG_PSI5S_GCR_SR_POS                                           RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_GCR_SR_LEN                                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_STOP (RO) */
#define RBA_REG_PSI5S_GCR_STOP_POS                                         RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_GCR_STOP_LEN                                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_RDLIS (RO) */
#define RBA_REG_PSI5S_GCR_RDLIS_POS                                        RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_GCR_RDLIS_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_TDLIS (RO) */
#define RBA_REG_PSI5S_GCR_TDLIS_POS                                        RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_GCR_TDLIS_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_RDFBM (RO) */
#define RBA_REG_PSI5S_GCR_RDFBM_POS                                        RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_GCR_RDFBM_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GCR_TDFBM (RO) */
#define RBA_REG_PSI5S_GCR_TDFBM_POS                                        RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_GCR_TDFBM_LEN                                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_UARTPTO_PTO (RW) */
#define RBA_REG_PSI5S_UARTPTO_PTO_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_UARTPTO_PTO_LEN                                      RBA_REG_PSI5S_UL(12)

/* RBA_REG_PSI5S_UARTCTO_CTO (RO) */
#define RBA_REG_PSI5S_UARTCTO_CTO_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_UARTCTO_CTO_LEN                                      RBA_REG_PSI5S_UL(12)

/* RBA_REG_PSI5S_DMATXE_DTE0 (RW) */
#define RBA_REG_PSI5S_DMATXE_DTE0_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DMATXE_DTE0_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DMARXE_DRE0 (RW) */
#define RBA_REG_PSI5S_DMARXE_DRE0_POS                                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DMARXE_DRE0_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_PTD_EN (RW) */
#define RBA_REG_PSI5S_PTD_EN_POS                                           RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_PTD_EN_LEN                                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_PTD_IFD (RW) */
#define RBA_REG_PSI5S_PTD_IFD_POS                                          RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_PTD_IFD_LEN                                          RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_GLCR_GLOBAL_MODE (RW) */
#define RBA_REG_PSI5S_GLCR_GLOBAL_MODE_POS                                 RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_GLCR_GLOBAL_MODE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_GLCR_TSCNTEN_G_L (RW) */
#define RBA_REG_PSI5S_GLCR_TSCNTEN_G_L_POS                                 RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_GLCR_TSCNTEN_G_L_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_TSCNTEN_G (RW) */
#define RBA_REG_PSI5S_GLCR_TSCNTEN_G_POS                                   RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_GLCR_TSCNTEN_G_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_TSCNT_EN_A (RW) */
#define RBA_REG_PSI5S_GLCR_TSCNT_EN_A_POS                                  RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_GLCR_TSCNT_EN_A_LEN                                  RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_TSCNT_EN_B (RW) */
#define RBA_REG_PSI5S_GLCR_TSCNT_EN_B_POS                                  RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_GLCR_TSCNT_EN_B_LEN                                  RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_CLRTSCNT_G_L (RW) */
#define RBA_REG_PSI5S_GLCR_CLRTSCNT_G_L_POS                                RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_GLCR_CLRTSCNT_G_L_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_CLRTSCNT_G (RW) */
#define RBA_REG_PSI5S_GLCR_CLRTSCNT_G_POS                                  RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_GLCR_CLRTSCNT_G_LEN                                  RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_CLR_CNTR_A (RW) */
#define RBA_REG_PSI5S_GLCR_CLR_CNTR_A_POS                                  RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_GLCR_CLR_CNTR_A_LEN                                  RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_CLR_CNTR_B (RW) */
#define RBA_REG_PSI5S_GLCR_CLR_CNTR_B_POS                                  RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_GLCR_CLR_CNTR_B_LEN                                  RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_TSCS_A (RW) */
#define RBA_REG_PSI5S_GLCR_TSCS_A_POS                                      RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_GLCR_TSCS_A_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_TSCS_B (RW) */
#define RBA_REG_PSI5S_GLCR_TSCS_B_POS                                      RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_GLCR_TSCS_B_LEN                                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_MRU_ERR_EN (RW) */
#define RBA_REG_PSI5S_GLCR_MRU_ERR_EN_POS                                  RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_GLCR_MRU_ERR_EN_LEN                                  RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_GL_MODETR_DONE_EN (RW) */
#define RBA_REG_PSI5S_GLCR_GL_MODETR_DONE_EN_POS                           RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_GLCR_GL_MODETR_DONE_EN_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_GL_DDSR_TRIG (RW) */
#define RBA_REG_PSI5S_GLCR_GL_DDSR_TRIG_POS                                RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_GLCR_GL_DDSR_TRIG_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_GTM_TRIG_SEL (RW) */
#define RBA_REG_PSI5S_GLCR_GTM_TRIG_SEL_POS                                RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_GLCR_GTM_TRIG_SEL_LEN                                RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_GLCR_DEBUG_EN (RW) */
#define RBA_REG_PSI5S_GLCR_DEBUG_EN_POS                                    RBA_REG_PSI5S_UL(18)
#define RBA_REG_PSI5S_GLCR_DEBUG_EN_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_IE_DIRCMD_RDY (RW) */
#define RBA_REG_PSI5S_GLCR_IE_DIRCMD_RDY_POS                               RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_GLCR_IE_DIRCMD_RDY_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLCR_DIRCMD_LEN (RW) */
#define RBA_REG_PSI5S_GLCR_DIRCMD_LEN_POS                                  RBA_REG_PSI5S_UL(22)
#define RBA_REG_PSI5S_GLCR_DIRCMD_LEN_LEN                                  RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_GLSR_CHID (RO) */
#define RBA_REG_PSI5S_GLSR_CHID_POS                                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_GLSR_CHID_LEN                                        RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_GLSR_FID (RO) */
#define RBA_REG_PSI5S_GLSR_FID_POS                                         RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_GLSR_FID_LEN                                         RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_GLSR_MRU_ERR (W1C) */
#define RBA_REG_PSI5S_GLSR_MRU_ERR_POS                                     RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_GLSR_MRU_ERR_LEN                                     RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLSR_GL_MODETR_DONE (W1C) */
#define RBA_REG_PSI5S_GLSR_GL_MODETR_DONE_POS                              RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_GLSR_GL_MODETR_DONE_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_GLSR_DIRCMD_RDY (W1C) */
#define RBA_REG_PSI5S_GLSR_DIRCMD_RDY_POS                                  RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_GLSR_DIRCMD_RDY_LEN                                  RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_CH_BASE_ADDR_MAILBOX_BASE_ADDR (RO) */
#define RBA_REG_PSI5S_CH_BASE_ADDR_MAILBOX_BASE_ADDR_POS                   RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_CH_BASE_ADDR_MAILBOX_BASE_ADDR_LEN                   RBA_REG_PSI5S_UL(32)

/* RBA_REG_PSI5S_MRU_BUF2_REG0_CHANNEL_SPECIFIC_MAILBOX_ADDR (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG0_CHANNEL_SPECIFIC_MAILBOX_ADDR_POS      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MRU_BUF2_REG0_CHANNEL_SPECIFIC_MAILBOX_ADDR_LEN      RBA_REG_PSI5S_UL(32)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_XCRC (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_XCRC_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_XCRC_LEN                               RBA_REG_PSI5S_UL(6)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_XCRC_ERR (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_XCRC_ERR_POS                           RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_XCRC_ERR_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_CRC (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_CRC_POS                                RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_CRC_LEN                                RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_CRC_ERR_P_ERR (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_CRC_ERR_P_ERR_POS                      RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_CRC_ERR_P_ERR_LEN                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_ERR (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_ERR_POS                                RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_ERR_LEN                                RBA_REG_PSI5S_UL(2)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_HD_ERR (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_HD_ERR_POS                             RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_HD_ERR_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_SCI_P_ERR (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_SCI_P_ERR_POS                          RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_SCI_P_ERR_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_SCI_F_ERR (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_SCI_F_ERR_POS                          RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_SCI_F_ERR_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_SCI_O_ERR (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_SCI_O_ERR_POS                          RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_SCI_O_ERR_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_F_WD_ERR (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_F_WD_ERR_POS                           RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_F_WD_ERR_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_R_OVL_ERR (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_R_OVL_ERR_POS                          RBA_REG_PSI5S_UL(18)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_R_OVL_ERR_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_FID (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_FID_POS                                RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_FID_LEN                                RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_CHID (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_CHID_POS                               RBA_REG_PSI5S_UL(22)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_CHID_LEN                               RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_N_ERR (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_N_ERR_POS                              RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_N_ERR_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_R_UVL_ERR (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_R_UVL_ERR_POS                          RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_R_UVL_ERR_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MRU_BUF2_REG1_DCI (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG1_DCI_POS                                RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_MRU_BUF2_REG1_DCI_LEN                                RBA_REG_PSI5S_UL(4)

/* RBA_REG_PSI5S_MRU_BUF2_REG2_PS_DATA (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG2_PS_DATA_POS                            RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MRU_BUF2_REG2_PS_DATA_LEN                            RBA_REG_PSI5S_UL(28)

/* RBA_REG_PSI5S_MRU_BUF2_REG2_DCI (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG2_DCI_POS                                RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_MRU_BUF2_REG2_DCI_LEN                                RBA_REG_PSI5S_UL(4)

/* RBA_REG_PSI5S_MRU_BUF2_REG3_TIMESTAMP (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG3_TIMESTAMP_POS                          RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MRU_BUF2_REG3_TIMESTAMP_LEN                          RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_MRU_BUF2_REG3_DCI (RO) */
#define RBA_REG_PSI5S_MRU_BUF2_REG3_DCI_POS                                RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_MRU_BUF2_REG3_DCI_LEN                                RBA_REG_PSI5S_UL(4)

/* RBA_REG_PSI5S_WD_DDTRIG_CLKDIV0_DDTRIG_CLKDIV0 (RW) */
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV0_DDTRIG_CLKDIV0_POS                 RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV0_DDTRIG_CLKDIV0_LEN                 RBA_REG_PSI5S_UL(10)

/* RBA_REG_PSI5S_WD_DDTRIG_CLKDIV0_WD_CLKDIV0 (RW) */
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV0_WD_CLKDIV0_POS                     RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV0_WD_CLKDIV0_LEN                     RBA_REG_PSI5S_UL(10)

/* RBA_REG_PSI5S_WD_DDTRIG_CLKDIV1_DDTRIG_CLKDIV1 (RW) */
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV1_DDTRIG_CLKDIV1_POS                 RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV1_DDTRIG_CLKDIV1_LEN                 RBA_REG_PSI5S_UL(10)

/* RBA_REG_PSI5S_WD_DDTRIG_CLKDIV1_WD_CLKDIV1 (RW) */
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV1_WD_CLKDIV1_POS                     RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV1_WD_CLKDIV1_LEN                     RBA_REG_PSI5S_UL(10)

/* RBA_REG_PSI5S_WD_DDTRIG_CLKDIV2_DDTRIG_CLKDIV2 (RW) */
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV2_DDTRIG_CLKDIV2_POS                 RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV2_DDTRIG_CLKDIV2_LEN                 RBA_REG_PSI5S_UL(10)

/* RBA_REG_PSI5S_WD_DDTRIG_CLKDIV2_WD_CLKDIV2 (RW) */
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV2_WD_CLKDIV2_POS                     RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV2_WD_CLKDIV2_LEN                     RBA_REG_PSI5S_UL(10)

/* RBA_REG_PSI5S_WD_DDTRIG_CLKDIV3_DDTRIG_CLKDIV3 (RW) */
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV3_DDTRIG_CLKDIV3_POS                 RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV3_DDTRIG_CLKDIV3_LEN                 RBA_REG_PSI5S_UL(10)

/* RBA_REG_PSI5S_WD_DDTRIG_CLKDIV3_WD_CLKDIV3 (RW) */
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV3_WD_CLKDIV3_POS                     RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_WD_DDTRIG_CLKDIV3_WD_CLKDIV3_LEN                     RBA_REG_PSI5S_UL(10)

/* RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH0 (RO) */
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH0_POS                             RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH0_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH1 (RO) */
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH1_POS                             RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH1_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH2 (RO) */
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH2_POS                             RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH2_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH3 (RO) */
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH3_POS                             RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH3_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH4 (RO) */
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH4_POS                             RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH4_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH5 (RO) */
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH5_POS                             RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH5_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH6 (RO) */
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH6_POS                             RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH6_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH7 (RO) */
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH7_POS                             RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SR_IRQ_MBOX_CH7_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SR_IRQ_XCRC_ERR (W1C) */
#define RBA_REG_PSI5S_ERR_SR_IRQ_XCRC_ERR_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_ERR_SR_IRQ_XCRC_ERR_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SR_IRQ_CRC_ERR_P_ERR (W1C) */
#define RBA_REG_PSI5S_ERR_SR_IRQ_CRC_ERR_P_ERR_POS                         RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_ERR_SR_IRQ_CRC_ERR_P_ERR_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SR_IRQ_HD_ERR (W1C) */
#define RBA_REG_PSI5S_ERR_SR_IRQ_HD_ERR_POS                                RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_ERR_SR_IRQ_HD_ERR_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SR_IRQ_SCI_P_ERR (W1C) */
#define RBA_REG_PSI5S_ERR_SR_IRQ_SCI_P_ERR_POS                             RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_ERR_SR_IRQ_SCI_P_ERR_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SR_IRQ_SCI_F_ERR (W1C) */
#define RBA_REG_PSI5S_ERR_SR_IRQ_SCI_F_ERR_POS                             RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_ERR_SR_IRQ_SCI_F_ERR_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SR_IRQ_SCI_O_ERR (W1C) */
#define RBA_REG_PSI5S_ERR_SR_IRQ_SCI_O_ERR_POS                             RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_ERR_SR_IRQ_SCI_O_ERR_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SR_IRQ_F_WD_ERR (W1C) */
#define RBA_REG_PSI5S_ERR_SR_IRQ_F_WD_ERR_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_ERR_SR_IRQ_F_WD_ERR_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SR_IRQ_R_OVL_ERR (W1C) */
#define RBA_REG_PSI5S_ERR_SR_IRQ_R_OVL_ERR_POS                             RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_ERR_SR_IRQ_R_OVL_ERR_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SR_IRQ_N_ERR (W1C) */
#define RBA_REG_PSI5S_ERR_SR_IRQ_N_ERR_POS                                 RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_ERR_SR_IRQ_N_ERR_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SR_IRQ_R_UVL_ERR (W1C) */
#define RBA_REG_PSI5S_ERR_SR_IRQ_R_UVL_ERR_POS                             RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_ERR_SR_IRQ_R_UVL_ERR_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH0_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH0_SEL_POS                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH0_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH1_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH1_SEL_POS                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH1_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH2_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH2_SEL_POS                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH2_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH3_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH3_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH3_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH4_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH4_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH4_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH5_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH5_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH5_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH6_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH6_SEL_POS                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH6_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH7_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH7_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ0_MBOX_CH7_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ0_XCRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_XCRC_ERR_SEL_POS                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_XCRC_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ0_CRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_CRC_ERR_SEL_POS                         RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_CRC_ERR_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ0_HD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_HD_ERR_SEL_POS                          RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_HD_ERR_SEL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ0_SCI_P_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_SCI_P_ERR_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_SCI_P_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ0_SCI_F_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_SCI_F_ERR_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_SCI_F_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ0_SCI_O_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_SCI_O_ERR_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_SCI_O_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ0_F_WD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_F_WD_ERR_SEL_POS                        RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_F_WD_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ0_R_OVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_R_OVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_R_OVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ0_N_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_N_ERR_SEL_POS                           RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_N_ERR_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ0_R_UVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_R_UVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_ERR_SEL_IRQ0_R_UVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH0_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH0_SEL_POS                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH0_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH1_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH1_SEL_POS                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH1_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH2_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH2_SEL_POS                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH2_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH3_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH3_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH3_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH4_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH4_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH4_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH5_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH5_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH5_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH6_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH6_SEL_POS                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH6_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH7_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH7_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ1_MBOX_CH7_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ1_XCRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_XCRC_ERR_SEL_POS                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_XCRC_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ1_CRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_CRC_ERR_SEL_POS                         RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_CRC_ERR_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ1_HD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_HD_ERR_SEL_POS                          RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_HD_ERR_SEL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ1_SCI_P_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_SCI_P_ERR_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_SCI_P_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ1_SCI_F_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_SCI_F_ERR_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_SCI_F_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ1_SCI_O_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_SCI_O_ERR_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_SCI_O_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ1_F_WD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_F_WD_ERR_SEL_POS                        RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_F_WD_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ1_R_OVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_R_OVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_R_OVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ1_N_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_N_ERR_SEL_POS                           RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_N_ERR_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ1_R_UVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_R_UVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_ERR_SEL_IRQ1_R_UVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH0_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH0_SEL_POS                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH0_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH1_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH1_SEL_POS                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH1_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH2_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH2_SEL_POS                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH2_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH3_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH3_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH3_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH4_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH4_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH4_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH5_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH5_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH5_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH6_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH6_SEL_POS                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH6_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH7_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH7_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ2_MBOX_CH7_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ2_XCRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_XCRC_ERR_SEL_POS                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_XCRC_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ2_CRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_CRC_ERR_SEL_POS                         RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_CRC_ERR_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ2_HD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_HD_ERR_SEL_POS                          RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_HD_ERR_SEL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ2_SCI_P_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_SCI_P_ERR_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_SCI_P_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ2_SCI_F_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_SCI_F_ERR_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_SCI_F_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ2_SCI_O_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_SCI_O_ERR_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_SCI_O_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ2_F_WD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_F_WD_ERR_SEL_POS                        RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_F_WD_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ2_R_OVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_R_OVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_R_OVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ2_N_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_N_ERR_SEL_POS                           RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_N_ERR_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ2_R_UVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_R_UVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_ERR_SEL_IRQ2_R_UVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH0_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH0_SEL_POS                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH0_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH1_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH1_SEL_POS                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH1_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH2_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH2_SEL_POS                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH2_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH3_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH3_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH3_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH4_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH4_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH4_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH5_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH5_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH5_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH6_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH6_SEL_POS                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH6_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH7_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH7_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ3_MBOX_CH7_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ3_XCRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_XCRC_ERR_SEL_POS                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_XCRC_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ3_CRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_CRC_ERR_SEL_POS                         RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_CRC_ERR_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ3_HD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_HD_ERR_SEL_POS                          RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_HD_ERR_SEL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ3_SCI_P_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_SCI_P_ERR_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_SCI_P_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ3_SCI_F_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_SCI_F_ERR_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_SCI_F_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ3_SCI_O_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_SCI_O_ERR_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_SCI_O_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ3_F_WD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_F_WD_ERR_SEL_POS                        RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_F_WD_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ3_R_OVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_R_OVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_R_OVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ3_N_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_N_ERR_SEL_POS                           RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_N_ERR_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ3_R_UVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_R_UVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_ERR_SEL_IRQ3_R_UVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH0_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH0_SEL_POS                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH0_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH1_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH1_SEL_POS                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH1_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH2_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH2_SEL_POS                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH2_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH3_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH3_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH3_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH4_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH4_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH4_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH5_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH5_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH5_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH6_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH6_SEL_POS                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH6_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH7_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH7_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ4_MBOX_CH7_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ4_XCRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_XCRC_ERR_SEL_POS                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_XCRC_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ4_CRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_CRC_ERR_SEL_POS                         RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_CRC_ERR_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ4_HD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_HD_ERR_SEL_POS                          RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_HD_ERR_SEL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ4_SCI_P_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_SCI_P_ERR_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_SCI_P_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ4_SCI_F_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_SCI_F_ERR_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_SCI_F_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ4_SCI_O_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_SCI_O_ERR_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_SCI_O_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ4_F_WD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_F_WD_ERR_SEL_POS                        RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_F_WD_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ4_R_OVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_R_OVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_R_OVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ4_N_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_N_ERR_SEL_POS                           RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_N_ERR_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ4_R_UVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_R_UVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_ERR_SEL_IRQ4_R_UVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH0_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH0_SEL_POS                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH0_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH1_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH1_SEL_POS                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH1_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH2_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH2_SEL_POS                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH2_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH3_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH3_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH3_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH4_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH4_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH4_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH5_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH5_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH5_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH6_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH6_SEL_POS                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH6_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH7_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH7_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ5_MBOX_CH7_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ5_XCRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_XCRC_ERR_SEL_POS                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_XCRC_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ5_CRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_CRC_ERR_SEL_POS                         RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_CRC_ERR_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ5_HD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_HD_ERR_SEL_POS                          RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_HD_ERR_SEL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ5_SCI_P_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_SCI_P_ERR_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_SCI_P_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ5_SCI_F_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_SCI_F_ERR_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_SCI_F_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ5_SCI_O_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_SCI_O_ERR_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_SCI_O_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ5_F_WD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_F_WD_ERR_SEL_POS                        RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_F_WD_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ5_R_OVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_R_OVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_R_OVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ5_N_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_N_ERR_SEL_POS                           RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_N_ERR_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ5_R_UVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_R_UVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_ERR_SEL_IRQ5_R_UVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH0_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH0_SEL_POS                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH0_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH1_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH1_SEL_POS                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH1_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH2_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH2_SEL_POS                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH2_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH3_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH3_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH3_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH4_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH4_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH4_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH5_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH5_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH5_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH6_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH6_SEL_POS                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH6_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH7_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH7_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ6_MBOX_CH7_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ6_XCRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_XCRC_ERR_SEL_POS                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_XCRC_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ6_CRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_CRC_ERR_SEL_POS                         RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_CRC_ERR_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ6_HD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_HD_ERR_SEL_POS                          RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_HD_ERR_SEL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ6_SCI_P_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_SCI_P_ERR_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_SCI_P_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ6_SCI_F_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_SCI_F_ERR_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_SCI_F_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ6_SCI_O_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_SCI_O_ERR_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_SCI_O_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ6_F_WD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_F_WD_ERR_SEL_POS                        RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_F_WD_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ6_R_OVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_R_OVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_R_OVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ6_N_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_N_ERR_SEL_POS                           RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_N_ERR_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ6_R_UVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_R_UVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_ERR_SEL_IRQ6_R_UVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH0_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH0_SEL_POS                       RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH0_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH1_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH1_SEL_POS                       RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH1_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH2_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH2_SEL_POS                       RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH2_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH3_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH3_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH3_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH4_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH4_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH4_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH5_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH5_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH5_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH6_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH6_SEL_POS                       RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH6_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH7_SEL (RW) */
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH7_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SEL_IRQ7_MBOX_CH7_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ7_XCRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_XCRC_ERR_SEL_POS                        RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_XCRC_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ7_CRC_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_CRC_ERR_SEL_POS                         RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_CRC_ERR_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ7_HD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_HD_ERR_SEL_POS                          RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_HD_ERR_SEL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ7_SCI_P_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_SCI_P_ERR_SEL_POS                       RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_SCI_P_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ7_SCI_F_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_SCI_F_ERR_SEL_POS                       RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_SCI_F_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ7_SCI_O_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_SCI_O_ERR_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_SCI_O_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ7_F_WD_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_F_WD_ERR_SEL_POS                        RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_F_WD_ERR_SEL_LEN                        RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ7_R_OVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_R_OVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_R_OVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ7_N_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_N_ERR_SEL_POS                           RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_N_ERR_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_ERR_SEL_IRQ7_R_UVL_ERR_SEL (RW) */
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_R_UVL_ERR_SEL_POS                       RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_ERR_SEL_IRQ7_R_UVL_ERR_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WDGTSSR_WDTS_STATUS (RO) */
#define RBA_REG_PSI5S_WDGTSSR_WDTS_STATUS_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WDGTSSR_WDTS_STATUS_LEN                              RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_WDGTSSR_F_WD_ERR_STATUS (RO) */
#define RBA_REG_PSI5S_WDGTSSR_F_WD_ERR_STATUS_POS                          RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_WDGTSSR_F_WD_ERR_STATUS_LEN                          RBA_REG_PSI5S_UL(7)

/* RBA_REG_PSI5S_MSGA_CH0_TSBUF_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH0_TSBUF_EN_POS                                RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MSGA_CH0_TSBUF_EN_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH0_TSBUF_CLR (RW) */
#define RBA_REG_PSI5S_MSGA_CH0_TSBUF_CLR_POS                               RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MSGA_CH0_TSBUF_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH0_TIMESTAMP_A_B_SEL (RW) */
#define RBA_REG_PSI5S_MSGA_CH0_TIMESTAMP_A_B_SEL_POS                       RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGA_CH0_TIMESTAMP_A_B_SEL_LEN                       RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH0_F0_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH0_F0_BYTE_POS                                 RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MSGA_CH0_F0_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGB_CH0_F0_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH0_F0_PAYLOAD_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGB_CH0_F0_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MBOX_SR_CH0_F0_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH0_F0_READ_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SR_CH0_F0_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH0_F0_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH0_F0_OV_POS                                RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SR_CH0_F0_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH0_F0_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH0_F0_ERR_POS                               RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SR_CH0_F0_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH0_F1_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH0_F1_READ_POS                              RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SR_CH0_F1_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH0_F1_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH0_F1_OV_POS                                RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SR_CH0_F1_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH0_F1_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH0_F1_ERR_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SR_CH0_F1_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_CH_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_CH_EN_POS                                   RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGA_CH1_CH_EN_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_G_PC (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_G_PC_POS                                    RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MSGA_CH1_G_PC_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_TSBUF_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_TSBUF_EN_POS                                RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MSGA_CH1_TSBUF_EN_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_TSBUF_CLR (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_TSBUF_CLR_POS                               RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MSGA_CH1_TSBUF_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_TMSG_TCMD (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_TMSG_TCMD_POS                               RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MSGA_CH1_TMSG_TCMD_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_TIME_STAMP_A_B_SEL (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_TIME_STAMP_A_B_SEL_POS                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGA_CH1_TIME_STAMP_A_B_SEL_LEN                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_MODE (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_MODE_POS                                    RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MSGA_CH1_MODE_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_L_PC0 (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_L_PC0_POS                                   RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MSGA_CH1_L_PC0_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_F0_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_F0_BYTE_POS                                 RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MSGA_CH1_F0_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH1_L_PC1 (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_L_PC1_POS                                   RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MSGA_CH1_L_PC1_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_F1_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_F1_BYTE_POS                                 RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MSGA_CH1_F1_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH1_L_PC2 (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_L_PC2_POS                                   RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGA_CH1_L_PC2_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_F2_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_F2_BYTE_POS                                 RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MSGA_CH1_F2_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH1_L_PC3 (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_L_PC3_POS                                   RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_MSGA_CH1_L_PC3_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_F3_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_F3_BYTE_POS                                 RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGA_CH1_F3_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH1_L_PC4 (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_L_PC4_POS                                   RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_MSGA_CH1_L_PC4_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_F4_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_F4_BYTE_POS                                 RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_MSGA_CH1_F4_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH1_L_PC5 (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_L_PC5_POS                                   RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_MSGA_CH1_L_PC5_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH1_F5_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_F5_BYTE_POS                                 RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_MSGA_CH1_F5_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH1_L_PC_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH1_L_PC_EN_POS                                 RBA_REG_PSI5S_UL(31)
#define RBA_REG_PSI5S_MSGA_CH1_L_PC_EN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGB_CH1_F0_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH1_F0_PAYLOAD_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGB_CH1_F0_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH1_F1_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH1_F1_PAYLOAD_POS                              RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGB_CH1_F1_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH1_F2_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH1_F2_PAYLOAD_POS                              RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MSGB_CH1_F2_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH1_F3_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH1_F3_PAYLOAD_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGB_CH1_F3_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH1_F4_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH1_F4_PAYLOAD_POS                              RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGB_CH1_F4_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH1_F5_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH1_F5_PAYLOAD_POS                              RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_MSGB_CH1_F5_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F0_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F0_READ_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F0_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F0_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F0_OV_POS                                RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F0_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F0_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F0_ERR_POS                               RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F0_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F1_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F1_READ_POS                              RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F1_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F1_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F1_OV_POS                                RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F1_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F1_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F1_ERR_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F1_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F2_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F2_READ_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F2_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F2_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F2_OV_POS                                RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F2_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F2_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F2_ERR_POS                               RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F2_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F3_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F3_READ_POS                              RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F3_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F3_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F3_OV_POS                                RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F3_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F3_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F3_ERR_POS                               RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F3_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F4_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F4_READ_POS                              RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F4_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F4_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F4_OV_POS                                RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F4_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F4_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F4_ERR_POS                               RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F4_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F5_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F5_READ_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F5_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F5_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F5_OV_POS                                RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F5_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH1_F5_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH1_F5_ERR_POS                               RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_MBOX_SR_CH1_F5_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH1_WD_TO (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH1_WD_TO_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WD_CFGR_CH1_WD_TO_LEN                                RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_WD_CFGR_CH1_WDEN (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH1_WDEN_POS                                 RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_WD_CFGR_CH1_WDEN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH1_WDCS (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH1_WDCS_POS                                 RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_WD_CFGR_CH1_WDCS_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH1_WDRST (RO) */
#define RBA_REG_PSI5S_WD_CFGR_CH1_WDRST_POS                                RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_WD_CFGR_CH1_WDRST_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDTRIG_OFFR_CH1_DDTRIG_OFFR (RW) */
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH1_DDTRIG_OFFR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH1_DDTRIG_OFFR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_DDTRIG_PERR_CH1_DDTRIG_PERR (RW) */
#define RBA_REG_PSI5S_DDTRIG_PERR_CH1_DDTRIG_PERR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_PERR_CH1_DDTRIG_PERR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_E2SCR_CH1_CMD_TYPE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_CMD_TYPE_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_E2SCR_CH1_CMD_TYPE_LEN                               RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_E2SCR_CH1_DDSR_RDY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_DDSR_RDY_IE_POS                            RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SCR_CH1_DDSR_RDY_IE_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH1_CMDPR_BZY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_CMDPR_BZY_IE_POS                           RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SCR_CH1_CMDPR_BZY_IE_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH1_CMDTR_NWRT_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_CMDTR_NWRT_IE_POS                          RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SCR_CH1_CMDTR_NWRT_IE_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH1_SYNCHRO_OVF_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_SYNCHRO_OVF_IE_POS                         RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SCR_CH1_SYNCHRO_OVF_IE_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH1_CMDTR_SW_CTRL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_CMDTR_SW_CTRL_POS                          RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_E2SCR_CH1_CMDTR_SW_CTRL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH1_DDSR_CLK_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_DDSR_CLK_SEL_POS                           RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_E2SCR_CH1_DDSR_CLK_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH1_DDSR_CLR (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_DDSR_CLR_POS                               RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_E2SCR_CH1_DDSR_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH1_DDSR_SHIFT_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_DDSR_SHIFT_SEL_POS                         RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_E2SCR_CH1_DDSR_SHIFT_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH1_DEFAULT_SYNC (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_DEFAULT_SYNC_POS                           RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_E2SCR_CH1_DEFAULT_SYNC_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH1_GL_TRIG_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_GL_TRIG_SEL_POS                            RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_E2SCR_CH1_GL_TRIG_SEL_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH1_CH_TRIG (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_CH_TRIG_POS                                RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_E2SCR_CH1_CH_TRIG_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH1_ACMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_ACMD_POS                                   RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_E2SCR_CH1_ACMD_LEN                                   RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SCR_CH1_CMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH1_CMD_POS                                    RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_E2SCR_CH1_CMD_LEN                                    RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SSR_CH1_DDSR_RDY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH1_DDSR_RDY_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SSR_CH1_DDSR_RDY_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH1_CMDPR_BZY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH1_CMDPR_BZY_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SSR_CH1_CMDPR_BZY_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH1_CMDTR_NWRT (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH1_CMDTR_NWRT_POS                             RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SSR_CH1_CMDTR_NWRT_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH1_SYCHRO_OVF (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH1_SYCHRO_OVF_POS                             RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SSR_CH1_SYCHRO_OVF_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDSR_H_CH1_DDSR_H (RO) */
#define RBA_REG_PSI5S_DDSR_H_CH1_DDSR_H_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_H_CH1_DDSR_H_LEN                                RBA_REG_PSI5S_UL(11)

/* RBA_REG_PSI5S_DDSR_L_CH1_DDSR_L2 (RW) */
#define RBA_REG_PSI5S_DDSR_L_CH1_DDSR_L2_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_L_CH1_DDSR_L2_LEN                               RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_DDSR_L_CH1_DDSR_L1 (RO) */
#define RBA_REG_PSI5S_DDSR_L_CH1_DDSR_L1_POS                               RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_DDSR_L_CH1_DDSR_L1_LEN                               RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_MSGA_CH2_CH_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_CH_EN_POS                                   RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGA_CH2_CH_EN_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_G_PC (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_G_PC_POS                                    RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MSGA_CH2_G_PC_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_TSBUF_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_TSBUF_EN_POS                                RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MSGA_CH2_TSBUF_EN_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_TSBUF_CLR (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_TSBUF_CLR_POS                               RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MSGA_CH2_TSBUF_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_TMSG_TCMD (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_TMSG_TCMD_POS                               RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MSGA_CH2_TMSG_TCMD_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_TIME_STAMP_A_B_SEL (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_TIME_STAMP_A_B_SEL_POS                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGA_CH2_TIME_STAMP_A_B_SEL_LEN                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_MODE (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_MODE_POS                                    RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MSGA_CH2_MODE_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_L_PC0 (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_L_PC0_POS                                   RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MSGA_CH2_L_PC0_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_F0_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_F0_BYTE_POS                                 RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MSGA_CH2_F0_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH2_L_PC1 (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_L_PC1_POS                                   RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MSGA_CH2_L_PC1_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_F1_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_F1_BYTE_POS                                 RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MSGA_CH2_F1_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH2_L_PC2 (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_L_PC2_POS                                   RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGA_CH2_L_PC2_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_F2_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_F2_BYTE_POS                                 RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MSGA_CH2_F2_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH2_L_PC3 (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_L_PC3_POS                                   RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_MSGA_CH2_L_PC3_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_F3_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_F3_BYTE_POS                                 RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGA_CH2_F3_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH2_L_PC4 (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_L_PC4_POS                                   RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_MSGA_CH2_L_PC4_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_F4_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_F4_BYTE_POS                                 RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_MSGA_CH2_F4_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH2_L_PC5 (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_L_PC5_POS                                   RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_MSGA_CH2_L_PC5_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH2_F5_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_F5_BYTE_POS                                 RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_MSGA_CH2_F5_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH2_L_PC_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH2_L_PC_EN_POS                                 RBA_REG_PSI5S_UL(31)
#define RBA_REG_PSI5S_MSGA_CH2_L_PC_EN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGB_CH2_F0_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH2_F0_PAYLOAD_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGB_CH2_F0_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH2_F1_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH2_F1_PAYLOAD_POS                              RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGB_CH2_F1_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH2_F2_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH2_F2_PAYLOAD_POS                              RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MSGB_CH2_F2_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH2_F3_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH2_F3_PAYLOAD_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGB_CH2_F3_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH2_F4_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH2_F4_PAYLOAD_POS                              RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGB_CH2_F4_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH2_F5_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH2_F5_PAYLOAD_POS                              RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_MSGB_CH2_F5_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F0_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F0_READ_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F0_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F0_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F0_OV_POS                                RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F0_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F0_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F0_ERR_POS                               RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F0_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F1_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F1_READ_POS                              RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F1_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F1_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F1_OV_POS                                RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F1_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F1_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F1_ERR_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F1_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F2_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F2_READ_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F2_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F2_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F2_OV_POS                                RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F2_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F2_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F2_ERR_POS                               RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F2_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F3_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F3_READ_POS                              RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F3_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F3_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F3_OV_POS                                RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F3_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F3_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F3_ERR_POS                               RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F3_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F4_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F4_READ_POS                              RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F4_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F4_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F4_OV_POS                                RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F4_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F4_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F4_ERR_POS                               RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F4_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F5_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F5_READ_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F5_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F5_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F5_OV_POS                                RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F5_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH2_F5_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH2_F5_ERR_POS                               RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_MBOX_SR_CH2_F5_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH2_WD_TO (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH2_WD_TO_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WD_CFGR_CH2_WD_TO_LEN                                RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_WD_CFGR_CH2_WDEN (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH2_WDEN_POS                                 RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_WD_CFGR_CH2_WDEN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH2_WDCS (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH2_WDCS_POS                                 RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_WD_CFGR_CH2_WDCS_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH2_WDRST (RO) */
#define RBA_REG_PSI5S_WD_CFGR_CH2_WDRST_POS                                RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_WD_CFGR_CH2_WDRST_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDTRIG_OFFR_CH2_DDTRIG_OFFR (RW) */
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH2_DDTRIG_OFFR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH2_DDTRIG_OFFR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_DDTRIG_PERR_CH2_DDTRIG_PERR (RW) */
#define RBA_REG_PSI5S_DDTRIG_PERR_CH2_DDTRIG_PERR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_PERR_CH2_DDTRIG_PERR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_E2SCR_CH2_CMD_TYPE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_CMD_TYPE_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_E2SCR_CH2_CMD_TYPE_LEN                               RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_E2SCR_CH2_DDSR_RDY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_DDSR_RDY_IE_POS                            RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SCR_CH2_DDSR_RDY_IE_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH2_CMDPR_BZY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_CMDPR_BZY_IE_POS                           RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SCR_CH2_CMDPR_BZY_IE_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH2_CMDTR_NWRT_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_CMDTR_NWRT_IE_POS                          RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SCR_CH2_CMDTR_NWRT_IE_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH2_SYNCHRO_OVF_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_SYNCHRO_OVF_IE_POS                         RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SCR_CH2_SYNCHRO_OVF_IE_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH2_CMDTR_SW_CTRL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_CMDTR_SW_CTRL_POS                          RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_E2SCR_CH2_CMDTR_SW_CTRL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH2_DDSR_CLK_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_DDSR_CLK_SEL_POS                           RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_E2SCR_CH2_DDSR_CLK_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH2_DDSR_CLR (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_DDSR_CLR_POS                               RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_E2SCR_CH2_DDSR_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH2_DDSR_SHIFT_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_DDSR_SHIFT_SEL_POS                         RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_E2SCR_CH2_DDSR_SHIFT_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH2_DEFAULT_SYNC (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_DEFAULT_SYNC_POS                           RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_E2SCR_CH2_DEFAULT_SYNC_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH2_GL_TRIG_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_GL_TRIG_SEL_POS                            RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_E2SCR_CH2_GL_TRIG_SEL_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH2_CH_TRIG (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_CH_TRIG_POS                                RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_E2SCR_CH2_CH_TRIG_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH2_ACMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_ACMD_POS                                   RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_E2SCR_CH2_ACMD_LEN                                   RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SCR_CH2_CMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH2_CMD_POS                                    RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_E2SCR_CH2_CMD_LEN                                    RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SSR_CH2_DDSR_RDY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH2_DDSR_RDY_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SSR_CH2_DDSR_RDY_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH2_CMDPR_BZY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH2_CMDPR_BZY_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SSR_CH2_CMDPR_BZY_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH2_CMDTR_NWRT (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH2_CMDTR_NWRT_POS                             RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SSR_CH2_CMDTR_NWRT_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH2_SYCHRO_OVF (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH2_SYCHRO_OVF_POS                             RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SSR_CH2_SYCHRO_OVF_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDSR_H_CH2_DDSR_H (RO) */
#define RBA_REG_PSI5S_DDSR_H_CH2_DDSR_H_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_H_CH2_DDSR_H_LEN                                RBA_REG_PSI5S_UL(11)

/* RBA_REG_PSI5S_DDSR_L_CH2_DDSR_L2 (RW) */
#define RBA_REG_PSI5S_DDSR_L_CH2_DDSR_L2_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_L_CH2_DDSR_L2_LEN                               RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_DDSR_L_CH2_DDSR_L1 (RO) */
#define RBA_REG_PSI5S_DDSR_L_CH2_DDSR_L1_POS                               RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_DDSR_L_CH2_DDSR_L1_LEN                               RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_MSGA_CH3_CH_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_CH_EN_POS                                   RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGA_CH3_CH_EN_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_G_PC (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_G_PC_POS                                    RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MSGA_CH3_G_PC_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_TSBUF_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_TSBUF_EN_POS                                RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MSGA_CH3_TSBUF_EN_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_TSBUF_CLR (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_TSBUF_CLR_POS                               RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MSGA_CH3_TSBUF_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_TMSG_TCMD (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_TMSG_TCMD_POS                               RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MSGA_CH3_TMSG_TCMD_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_TIME_STAMP_A_B_SEL (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_TIME_STAMP_A_B_SEL_POS                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGA_CH3_TIME_STAMP_A_B_SEL_LEN                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_MODE (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_MODE_POS                                    RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MSGA_CH3_MODE_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_L_PC0 (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_L_PC0_POS                                   RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MSGA_CH3_L_PC0_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_F0_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_F0_BYTE_POS                                 RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MSGA_CH3_F0_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH3_L_PC1 (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_L_PC1_POS                                   RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MSGA_CH3_L_PC1_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_F1_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_F1_BYTE_POS                                 RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MSGA_CH3_F1_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH3_L_PC2 (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_L_PC2_POS                                   RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGA_CH3_L_PC2_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_F2_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_F2_BYTE_POS                                 RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MSGA_CH3_F2_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH3_L_PC3 (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_L_PC3_POS                                   RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_MSGA_CH3_L_PC3_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_F3_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_F3_BYTE_POS                                 RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGA_CH3_F3_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH3_L_PC4 (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_L_PC4_POS                                   RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_MSGA_CH3_L_PC4_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_F4_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_F4_BYTE_POS                                 RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_MSGA_CH3_F4_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH3_L_PC5 (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_L_PC5_POS                                   RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_MSGA_CH3_L_PC5_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH3_F5_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_F5_BYTE_POS                                 RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_MSGA_CH3_F5_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH3_L_PC_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH3_L_PC_EN_POS                                 RBA_REG_PSI5S_UL(31)
#define RBA_REG_PSI5S_MSGA_CH3_L_PC_EN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGB_CH3_F0_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH3_F0_PAYLOAD_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGB_CH3_F0_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH3_F1_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH3_F1_PAYLOAD_POS                              RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGB_CH3_F1_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH3_F2_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH3_F2_PAYLOAD_POS                              RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MSGB_CH3_F2_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH3_F3_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH3_F3_PAYLOAD_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGB_CH3_F3_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH3_F4_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH3_F4_PAYLOAD_POS                              RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGB_CH3_F4_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH3_F5_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH3_F5_PAYLOAD_POS                              RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_MSGB_CH3_F5_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F0_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F0_READ_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F0_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F0_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F0_OV_POS                                RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F0_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F0_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F0_ERR_POS                               RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F0_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F1_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F1_READ_POS                              RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F1_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F1_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F1_OV_POS                                RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F1_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F1_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F1_ERR_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F1_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F2_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F2_READ_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F2_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F2_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F2_OV_POS                                RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F2_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F2_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F2_ERR_POS                               RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F2_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F3_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F3_READ_POS                              RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F3_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F3_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F3_OV_POS                                RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F3_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F3_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F3_ERR_POS                               RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F3_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F4_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F4_READ_POS                              RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F4_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F4_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F4_OV_POS                                RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F4_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F4_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F4_ERR_POS                               RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F4_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F5_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F5_READ_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F5_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F5_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F5_OV_POS                                RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F5_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH3_F5_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH3_F5_ERR_POS                               RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_MBOX_SR_CH3_F5_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH3_WD_TO (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH3_WD_TO_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WD_CFGR_CH3_WD_TO_LEN                                RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_WD_CFGR_CH3_WDEN (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH3_WDEN_POS                                 RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_WD_CFGR_CH3_WDEN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH3_WDCS (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH3_WDCS_POS                                 RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_WD_CFGR_CH3_WDCS_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH3_WDRST (RO) */
#define RBA_REG_PSI5S_WD_CFGR_CH3_WDRST_POS                                RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_WD_CFGR_CH3_WDRST_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDTRIG_OFFR_CH3_DDTRIG_OFFR (RW) */
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH3_DDTRIG_OFFR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH3_DDTRIG_OFFR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_DDTRIG_PERR_CH3_DDTRIG_PERR (RW) */
#define RBA_REG_PSI5S_DDTRIG_PERR_CH3_DDTRIG_PERR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_PERR_CH3_DDTRIG_PERR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_E2SCR_CH3_CMD_TYPE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_CMD_TYPE_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_E2SCR_CH3_CMD_TYPE_LEN                               RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_E2SCR_CH3_DDSR_RDY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_DDSR_RDY_IE_POS                            RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SCR_CH3_DDSR_RDY_IE_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH3_CMDPR_BZY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_CMDPR_BZY_IE_POS                           RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SCR_CH3_CMDPR_BZY_IE_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH3_CMDTR_NWRT_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_CMDTR_NWRT_IE_POS                          RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SCR_CH3_CMDTR_NWRT_IE_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH3_SYNCHRO_OVF_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_SYNCHRO_OVF_IE_POS                         RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SCR_CH3_SYNCHRO_OVF_IE_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH3_CMDTR_SW_CTRL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_CMDTR_SW_CTRL_POS                          RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_E2SCR_CH3_CMDTR_SW_CTRL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH3_DDSR_CLK_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_DDSR_CLK_SEL_POS                           RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_E2SCR_CH3_DDSR_CLK_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH3_DDSR_CLR (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_DDSR_CLR_POS                               RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_E2SCR_CH3_DDSR_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH3_DDSR_SHIFT_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_DDSR_SHIFT_SEL_POS                         RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_E2SCR_CH3_DDSR_SHIFT_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH3_DEFAULT_SYNC (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_DEFAULT_SYNC_POS                           RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_E2SCR_CH3_DEFAULT_SYNC_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH3_GL_TRIG_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_GL_TRIG_SEL_POS                            RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_E2SCR_CH3_GL_TRIG_SEL_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH3_CH_TRIG (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_CH_TRIG_POS                                RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_E2SCR_CH3_CH_TRIG_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH3_ACMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_ACMD_POS                                   RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_E2SCR_CH3_ACMD_LEN                                   RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SCR_CH3_CMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH3_CMD_POS                                    RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_E2SCR_CH3_CMD_LEN                                    RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SSR_CH3_DDSR_RDY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH3_DDSR_RDY_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SSR_CH3_DDSR_RDY_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH3_CMDPR_BZY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH3_CMDPR_BZY_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SSR_CH3_CMDPR_BZY_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH3_CMDTR_NWRT (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH3_CMDTR_NWRT_POS                             RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SSR_CH3_CMDTR_NWRT_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH3_SYCHRO_OVF (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH3_SYCHRO_OVF_POS                             RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SSR_CH3_SYCHRO_OVF_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDSR_H_CH3_DDSR_H (RO) */
#define RBA_REG_PSI5S_DDSR_H_CH3_DDSR_H_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_H_CH3_DDSR_H_LEN                                RBA_REG_PSI5S_UL(11)

/* RBA_REG_PSI5S_DDSR_L_CH3_DDSR_L2 (RW) */
#define RBA_REG_PSI5S_DDSR_L_CH3_DDSR_L2_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_L_CH3_DDSR_L2_LEN                               RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_DDSR_L_CH3_DDSR_L1 (RO) */
#define RBA_REG_PSI5S_DDSR_L_CH3_DDSR_L1_POS                               RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_DDSR_L_CH3_DDSR_L1_LEN                               RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_MSGA_CH4_CH_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_CH_EN_POS                                   RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGA_CH4_CH_EN_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_G_PC (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_G_PC_POS                                    RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MSGA_CH4_G_PC_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_TSBUF_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_TSBUF_EN_POS                                RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MSGA_CH4_TSBUF_EN_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_TSBUF_CLR (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_TSBUF_CLR_POS                               RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MSGA_CH4_TSBUF_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_TMSG_TCMD (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_TMSG_TCMD_POS                               RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MSGA_CH4_TMSG_TCMD_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_TIME_STAMP_A_B_SEL (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_TIME_STAMP_A_B_SEL_POS                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGA_CH4_TIME_STAMP_A_B_SEL_LEN                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_MODE (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_MODE_POS                                    RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MSGA_CH4_MODE_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_L_PC0 (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_L_PC0_POS                                   RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MSGA_CH4_L_PC0_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_F0_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_F0_BYTE_POS                                 RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MSGA_CH4_F0_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH4_L_PC1 (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_L_PC1_POS                                   RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MSGA_CH4_L_PC1_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_F1_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_F1_BYTE_POS                                 RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MSGA_CH4_F1_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH4_L_PC2 (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_L_PC2_POS                                   RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGA_CH4_L_PC2_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_F2_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_F2_BYTE_POS                                 RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MSGA_CH4_F2_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH4_L_PC3 (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_L_PC3_POS                                   RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_MSGA_CH4_L_PC3_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_F3_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_F3_BYTE_POS                                 RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGA_CH4_F3_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH4_L_PC4 (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_L_PC4_POS                                   RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_MSGA_CH4_L_PC4_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_F4_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_F4_BYTE_POS                                 RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_MSGA_CH4_F4_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH4_L_PC5 (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_L_PC5_POS                                   RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_MSGA_CH4_L_PC5_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH4_F5_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_F5_BYTE_POS                                 RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_MSGA_CH4_F5_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH4_L_PC_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH4_L_PC_EN_POS                                 RBA_REG_PSI5S_UL(31)
#define RBA_REG_PSI5S_MSGA_CH4_L_PC_EN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGB_CH4_F0_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH4_F0_PAYLOAD_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGB_CH4_F0_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH4_F1_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH4_F1_PAYLOAD_POS                              RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGB_CH4_F1_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH4_F2_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH4_F2_PAYLOAD_POS                              RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MSGB_CH4_F2_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH4_F3_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH4_F3_PAYLOAD_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGB_CH4_F3_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH4_F4_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH4_F4_PAYLOAD_POS                              RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGB_CH4_F4_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH4_F5_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH4_F5_PAYLOAD_POS                              RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_MSGB_CH4_F5_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F0_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F0_READ_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F0_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F0_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F0_OV_POS                                RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F0_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F0_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F0_ERR_POS                               RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F0_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F1_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F1_READ_POS                              RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F1_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F1_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F1_OV_POS                                RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F1_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F1_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F1_ERR_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F1_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F2_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F2_READ_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F2_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F2_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F2_OV_POS                                RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F2_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F2_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F2_ERR_POS                               RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F2_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F3_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F3_READ_POS                              RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F3_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F3_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F3_OV_POS                                RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F3_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F3_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F3_ERR_POS                               RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F3_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F4_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F4_READ_POS                              RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F4_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F4_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F4_OV_POS                                RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F4_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F4_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F4_ERR_POS                               RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F4_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F5_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F5_READ_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F5_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F5_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F5_OV_POS                                RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F5_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH4_F5_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH4_F5_ERR_POS                               RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_MBOX_SR_CH4_F5_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH4_WD_TO (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH4_WD_TO_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WD_CFGR_CH4_WD_TO_LEN                                RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_WD_CFGR_CH4_WDEN (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH4_WDEN_POS                                 RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_WD_CFGR_CH4_WDEN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH4_WDCS (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH4_WDCS_POS                                 RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_WD_CFGR_CH4_WDCS_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH4_WDRST (RO) */
#define RBA_REG_PSI5S_WD_CFGR_CH4_WDRST_POS                                RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_WD_CFGR_CH4_WDRST_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDTRIG_OFFR_CH4_DDTRIG_OFFR (RW) */
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH4_DDTRIG_OFFR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH4_DDTRIG_OFFR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_DDTRIG_PERR_CH4_DDTRIG_PERR (RW) */
#define RBA_REG_PSI5S_DDTRIG_PERR_CH4_DDTRIG_PERR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_PERR_CH4_DDTRIG_PERR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_E2SCR_CH4_CMD_TYPE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_CMD_TYPE_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_E2SCR_CH4_CMD_TYPE_LEN                               RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_E2SCR_CH4_DDSR_RDY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_DDSR_RDY_IE_POS                            RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SCR_CH4_DDSR_RDY_IE_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH4_CMDPR_BZY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_CMDPR_BZY_IE_POS                           RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SCR_CH4_CMDPR_BZY_IE_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH4_CMDTR_NWRT_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_CMDTR_NWRT_IE_POS                          RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SCR_CH4_CMDTR_NWRT_IE_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH4_SYNCHRO_OVF_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_SYNCHRO_OVF_IE_POS                         RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SCR_CH4_SYNCHRO_OVF_IE_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH4_CMDTR_SW_CTRL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_CMDTR_SW_CTRL_POS                          RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_E2SCR_CH4_CMDTR_SW_CTRL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH4_DDSR_CLK_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_DDSR_CLK_SEL_POS                           RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_E2SCR_CH4_DDSR_CLK_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH4_DDSR_CLR (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_DDSR_CLR_POS                               RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_E2SCR_CH4_DDSR_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH4_DDSR_SHIFT_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_DDSR_SHIFT_SEL_POS                         RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_E2SCR_CH4_DDSR_SHIFT_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH4_DEFAULT_SYNC (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_DEFAULT_SYNC_POS                           RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_E2SCR_CH4_DEFAULT_SYNC_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH4_GL_TRIG_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_GL_TRIG_SEL_POS                            RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_E2SCR_CH4_GL_TRIG_SEL_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH4_CH_TRIG (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_CH_TRIG_POS                                RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_E2SCR_CH4_CH_TRIG_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH4_ACMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_ACMD_POS                                   RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_E2SCR_CH4_ACMD_LEN                                   RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SCR_CH4_CMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH4_CMD_POS                                    RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_E2SCR_CH4_CMD_LEN                                    RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SSR_CH4_DDSR_RDY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH4_DDSR_RDY_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SSR_CH4_DDSR_RDY_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH4_CMDPR_BZY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH4_CMDPR_BZY_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SSR_CH4_CMDPR_BZY_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH4_CMDTR_NWRT (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH4_CMDTR_NWRT_POS                             RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SSR_CH4_CMDTR_NWRT_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH4_SYCHRO_OVF (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH4_SYCHRO_OVF_POS                             RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SSR_CH4_SYCHRO_OVF_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDSR_H_CH4_DDSR_H (RO) */
#define RBA_REG_PSI5S_DDSR_H_CH4_DDSR_H_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_H_CH4_DDSR_H_LEN                                RBA_REG_PSI5S_UL(11)

/* RBA_REG_PSI5S_DDSR_L_CH4_DDSR_L2 (RW) */
#define RBA_REG_PSI5S_DDSR_L_CH4_DDSR_L2_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_L_CH4_DDSR_L2_LEN                               RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_DDSR_L_CH4_DDSR_L1 (RO) */
#define RBA_REG_PSI5S_DDSR_L_CH4_DDSR_L1_POS                               RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_DDSR_L_CH4_DDSR_L1_LEN                               RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_MSGA_CH5_CH_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_CH_EN_POS                                   RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGA_CH5_CH_EN_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_G_PC (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_G_PC_POS                                    RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MSGA_CH5_G_PC_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_TSBUF_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_TSBUF_EN_POS                                RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MSGA_CH5_TSBUF_EN_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_TSBUF_CLR (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_TSBUF_CLR_POS                               RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MSGA_CH5_TSBUF_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_TMSG_TCMD (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_TMSG_TCMD_POS                               RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MSGA_CH5_TMSG_TCMD_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_TIME_STAMP_A_B_SEL (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_TIME_STAMP_A_B_SEL_POS                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGA_CH5_TIME_STAMP_A_B_SEL_LEN                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_MODE (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_MODE_POS                                    RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MSGA_CH5_MODE_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_L_PC0 (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_L_PC0_POS                                   RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MSGA_CH5_L_PC0_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_F0_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_F0_BYTE_POS                                 RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MSGA_CH5_F0_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH5_L_PC1 (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_L_PC1_POS                                   RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MSGA_CH5_L_PC1_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_F1_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_F1_BYTE_POS                                 RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MSGA_CH5_F1_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH5_L_PC2 (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_L_PC2_POS                                   RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGA_CH5_L_PC2_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_F2_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_F2_BYTE_POS                                 RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MSGA_CH5_F2_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH5_L_PC3 (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_L_PC3_POS                                   RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_MSGA_CH5_L_PC3_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_F3_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_F3_BYTE_POS                                 RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGA_CH5_F3_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH5_L_PC4 (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_L_PC4_POS                                   RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_MSGA_CH5_L_PC4_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_F4_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_F4_BYTE_POS                                 RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_MSGA_CH5_F4_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH5_L_PC5 (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_L_PC5_POS                                   RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_MSGA_CH5_L_PC5_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH5_F5_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_F5_BYTE_POS                                 RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_MSGA_CH5_F5_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH5_L_PC_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH5_L_PC_EN_POS                                 RBA_REG_PSI5S_UL(31)
#define RBA_REG_PSI5S_MSGA_CH5_L_PC_EN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGB_CH5_F0_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH5_F0_PAYLOAD_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGB_CH5_F0_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH5_F1_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH5_F1_PAYLOAD_POS                              RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGB_CH5_F1_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH5_F2_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH5_F2_PAYLOAD_POS                              RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MSGB_CH5_F2_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH5_F3_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH5_F3_PAYLOAD_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGB_CH5_F3_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH5_F4_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH5_F4_PAYLOAD_POS                              RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGB_CH5_F4_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH5_F5_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH5_F5_PAYLOAD_POS                              RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_MSGB_CH5_F5_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F0_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F0_READ_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F0_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F0_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F0_OV_POS                                RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F0_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F0_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F0_ERR_POS                               RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F0_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F1_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F1_READ_POS                              RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F1_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F1_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F1_OV_POS                                RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F1_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F1_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F1_ERR_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F1_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F2_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F2_READ_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F2_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F2_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F2_OV_POS                                RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F2_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F2_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F2_ERR_POS                               RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F2_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F3_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F3_READ_POS                              RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F3_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F3_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F3_OV_POS                                RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F3_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F3_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F3_ERR_POS                               RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F3_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F4_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F4_READ_POS                              RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F4_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F4_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F4_OV_POS                                RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F4_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F4_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F4_ERR_POS                               RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F4_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F5_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F5_READ_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F5_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F5_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F5_OV_POS                                RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F5_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH5_F5_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH5_F5_ERR_POS                               RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_MBOX_SR_CH5_F5_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH5_WD_TO (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH5_WD_TO_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WD_CFGR_CH5_WD_TO_LEN                                RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_WD_CFGR_CH5_WDEN (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH5_WDEN_POS                                 RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_WD_CFGR_CH5_WDEN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH5_WDCS (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH5_WDCS_POS                                 RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_WD_CFGR_CH5_WDCS_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH5_WDRST (RO) */
#define RBA_REG_PSI5S_WD_CFGR_CH5_WDRST_POS                                RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_WD_CFGR_CH5_WDRST_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDTRIG_OFFR_CH5_DDTRIG_OFFR (RW) */
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH5_DDTRIG_OFFR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH5_DDTRIG_OFFR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_DDTRIG_PERR_CH5_DDTRIG_PERR (RW) */
#define RBA_REG_PSI5S_DDTRIG_PERR_CH5_DDTRIG_PERR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_PERR_CH5_DDTRIG_PERR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_E2SCR_CH5_CMD_TYPE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_CMD_TYPE_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_E2SCR_CH5_CMD_TYPE_LEN                               RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_E2SCR_CH5_DDSR_RDY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_DDSR_RDY_IE_POS                            RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SCR_CH5_DDSR_RDY_IE_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH5_CMDPR_BZY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_CMDPR_BZY_IE_POS                           RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SCR_CH5_CMDPR_BZY_IE_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH5_CMDTR_NWRT_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_CMDTR_NWRT_IE_POS                          RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SCR_CH5_CMDTR_NWRT_IE_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH5_SYNCHRO_OVF_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_SYNCHRO_OVF_IE_POS                         RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SCR_CH5_SYNCHRO_OVF_IE_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH5_CMDTR_SW_CTRL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_CMDTR_SW_CTRL_POS                          RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_E2SCR_CH5_CMDTR_SW_CTRL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH5_DDSR_CLK_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_DDSR_CLK_SEL_POS                           RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_E2SCR_CH5_DDSR_CLK_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH5_DDSR_CLR (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_DDSR_CLR_POS                               RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_E2SCR_CH5_DDSR_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH5_DDSR_SHIFT_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_DDSR_SHIFT_SEL_POS                         RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_E2SCR_CH5_DDSR_SHIFT_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH5_DEFAULT_SYNC (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_DEFAULT_SYNC_POS                           RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_E2SCR_CH5_DEFAULT_SYNC_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH5_GL_TRIG_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_GL_TRIG_SEL_POS                            RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_E2SCR_CH5_GL_TRIG_SEL_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH5_CH_TRIG (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_CH_TRIG_POS                                RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_E2SCR_CH5_CH_TRIG_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH5_ACMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_ACMD_POS                                   RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_E2SCR_CH5_ACMD_LEN                                   RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SCR_CH5_CMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH5_CMD_POS                                    RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_E2SCR_CH5_CMD_LEN                                    RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SSR_CH5_DDSR_RDY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH5_DDSR_RDY_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SSR_CH5_DDSR_RDY_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH5_CMDPR_BZY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH5_CMDPR_BZY_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SSR_CH5_CMDPR_BZY_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH5_CMDTR_NWRT (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH5_CMDTR_NWRT_POS                             RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SSR_CH5_CMDTR_NWRT_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH5_SYCHRO_OVF (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH5_SYCHRO_OVF_POS                             RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SSR_CH5_SYCHRO_OVF_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDSR_H_CH5_DDSR_H (RO) */
#define RBA_REG_PSI5S_DDSR_H_CH5_DDSR_H_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_H_CH5_DDSR_H_LEN                                RBA_REG_PSI5S_UL(11)

/* RBA_REG_PSI5S_DDSR_L_CH5_DDSR_L2 (RW) */
#define RBA_REG_PSI5S_DDSR_L_CH5_DDSR_L2_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_L_CH5_DDSR_L2_LEN                               RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_DDSR_L_CH5_DDSR_L1 (RO) */
#define RBA_REG_PSI5S_DDSR_L_CH5_DDSR_L1_POS                               RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_DDSR_L_CH5_DDSR_L1_LEN                               RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_MSGA_CH6_CH_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_CH_EN_POS                                   RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGA_CH6_CH_EN_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_G_PC (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_G_PC_POS                                    RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MSGA_CH6_G_PC_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_TSBUF_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_TSBUF_EN_POS                                RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MSGA_CH6_TSBUF_EN_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_TSBUF_CLR (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_TSBUF_CLR_POS                               RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MSGA_CH6_TSBUF_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_TMSG_TCMD (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_TMSG_TCMD_POS                               RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MSGA_CH6_TMSG_TCMD_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_TIME_STAMP_A_B_SEL (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_TIME_STAMP_A_B_SEL_POS                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGA_CH6_TIME_STAMP_A_B_SEL_LEN                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_MODE (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_MODE_POS                                    RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MSGA_CH6_MODE_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_L_PC0 (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_L_PC0_POS                                   RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MSGA_CH6_L_PC0_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_F0_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_F0_BYTE_POS                                 RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MSGA_CH6_F0_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH6_L_PC1 (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_L_PC1_POS                                   RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MSGA_CH6_L_PC1_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_F1_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_F1_BYTE_POS                                 RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MSGA_CH6_F1_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH6_L_PC2 (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_L_PC2_POS                                   RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGA_CH6_L_PC2_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_F2_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_F2_BYTE_POS                                 RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MSGA_CH6_F2_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH6_L_PC3 (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_L_PC3_POS                                   RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_MSGA_CH6_L_PC3_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_F3_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_F3_BYTE_POS                                 RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGA_CH6_F3_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH6_L_PC4 (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_L_PC4_POS                                   RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_MSGA_CH6_L_PC4_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_F4_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_F4_BYTE_POS                                 RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_MSGA_CH6_F4_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH6_L_PC5 (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_L_PC5_POS                                   RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_MSGA_CH6_L_PC5_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH6_F5_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_F5_BYTE_POS                                 RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_MSGA_CH6_F5_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH6_L_PC_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH6_L_PC_EN_POS                                 RBA_REG_PSI5S_UL(31)
#define RBA_REG_PSI5S_MSGA_CH6_L_PC_EN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGB_CH6_F0_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH6_F0_PAYLOAD_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGB_CH6_F0_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH6_F1_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH6_F1_PAYLOAD_POS                              RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGB_CH6_F1_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH6_F2_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH6_F2_PAYLOAD_POS                              RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MSGB_CH6_F2_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH6_F3_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH6_F3_PAYLOAD_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGB_CH6_F3_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH6_F4_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH6_F4_PAYLOAD_POS                              RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGB_CH6_F4_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH6_F5_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH6_F5_PAYLOAD_POS                              RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_MSGB_CH6_F5_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F0_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F0_READ_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F0_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F0_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F0_OV_POS                                RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F0_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F0_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F0_ERR_POS                               RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F0_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F1_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F1_READ_POS                              RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F1_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F1_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F1_OV_POS                                RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F1_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F1_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F1_ERR_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F1_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F2_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F2_READ_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F2_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F2_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F2_OV_POS                                RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F2_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F2_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F2_ERR_POS                               RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F2_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F3_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F3_READ_POS                              RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F3_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F3_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F3_OV_POS                                RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F3_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F3_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F3_ERR_POS                               RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F3_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F4_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F4_READ_POS                              RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F4_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F4_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F4_OV_POS                                RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F4_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F4_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F4_ERR_POS                               RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F4_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F5_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F5_READ_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F5_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F5_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F5_OV_POS                                RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F5_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH6_F5_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH6_F5_ERR_POS                               RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_MBOX_SR_CH6_F5_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH6_WD_TO (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH6_WD_TO_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WD_CFGR_CH6_WD_TO_LEN                                RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_WD_CFGR_CH6_WDEN (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH6_WDEN_POS                                 RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_WD_CFGR_CH6_WDEN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH6_WDCS (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH6_WDCS_POS                                 RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_WD_CFGR_CH6_WDCS_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH6_WDRST (RO) */
#define RBA_REG_PSI5S_WD_CFGR_CH6_WDRST_POS                                RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_WD_CFGR_CH6_WDRST_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDTRIG_OFFR_CH6_DDTRIG_OFFR (RW) */
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH6_DDTRIG_OFFR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH6_DDTRIG_OFFR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_DDTRIG_PERR_CH6_DDTRIG_PERR (RW) */
#define RBA_REG_PSI5S_DDTRIG_PERR_CH6_DDTRIG_PERR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_PERR_CH6_DDTRIG_PERR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_E2SCR_CH6_CMD_TYPE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_CMD_TYPE_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_E2SCR_CH6_CMD_TYPE_LEN                               RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_E2SCR_CH6_DDSR_RDY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_DDSR_RDY_IE_POS                            RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SCR_CH6_DDSR_RDY_IE_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH6_CMDPR_BZY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_CMDPR_BZY_IE_POS                           RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SCR_CH6_CMDPR_BZY_IE_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH6_CMDTR_NWRT_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_CMDTR_NWRT_IE_POS                          RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SCR_CH6_CMDTR_NWRT_IE_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH6_SYNCHRO_OVF_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_SYNCHRO_OVF_IE_POS                         RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SCR_CH6_SYNCHRO_OVF_IE_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH6_CMDTR_SW_CTRL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_CMDTR_SW_CTRL_POS                          RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_E2SCR_CH6_CMDTR_SW_CTRL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH6_DDSR_CLK_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_DDSR_CLK_SEL_POS                           RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_E2SCR_CH6_DDSR_CLK_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH6_DDSR_CLR (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_DDSR_CLR_POS                               RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_E2SCR_CH6_DDSR_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH6_DDSR_SHIFT_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_DDSR_SHIFT_SEL_POS                         RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_E2SCR_CH6_DDSR_SHIFT_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH6_DEFAULT_SYNC (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_DEFAULT_SYNC_POS                           RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_E2SCR_CH6_DEFAULT_SYNC_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH6_GL_TRIG_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_GL_TRIG_SEL_POS                            RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_E2SCR_CH6_GL_TRIG_SEL_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH6_CH_TRIG (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_CH_TRIG_POS                                RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_E2SCR_CH6_CH_TRIG_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH6_ACMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_ACMD_POS                                   RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_E2SCR_CH6_ACMD_LEN                                   RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SCR_CH6_CMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH6_CMD_POS                                    RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_E2SCR_CH6_CMD_LEN                                    RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SSR_CH6_DDSR_RDY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH6_DDSR_RDY_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SSR_CH6_DDSR_RDY_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH6_CMDPR_BZY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH6_CMDPR_BZY_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SSR_CH6_CMDPR_BZY_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH6_CMDTR_NWRT (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH6_CMDTR_NWRT_POS                             RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SSR_CH6_CMDTR_NWRT_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH6_SYCHRO_OVF (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH6_SYCHRO_OVF_POS                             RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SSR_CH6_SYCHRO_OVF_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDSR_H_CH6_DDSR_H (RO) */
#define RBA_REG_PSI5S_DDSR_H_CH6_DDSR_H_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_H_CH6_DDSR_H_LEN                                RBA_REG_PSI5S_UL(11)

/* RBA_REG_PSI5S_DDSR_L_CH6_DDSR_L2 (RW) */
#define RBA_REG_PSI5S_DDSR_L_CH6_DDSR_L2_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_L_CH6_DDSR_L2_LEN                               RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_DDSR_L_CH6_DDSR_L1 (RO) */
#define RBA_REG_PSI5S_DDSR_L_CH6_DDSR_L1_POS                               RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_DDSR_L_CH6_DDSR_L1_LEN                               RBA_REG_PSI5S_UL(8)

/* RBA_REG_PSI5S_MSGA_CH7_CH_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_CH_EN_POS                                   RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGA_CH7_CH_EN_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_G_PC (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_G_PC_POS                                    RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MSGA_CH7_G_PC_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_TSBUF_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_TSBUF_EN_POS                                RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MSGA_CH7_TSBUF_EN_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_TSBUF_CLR (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_TSBUF_CLR_POS                               RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MSGA_CH7_TSBUF_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_TMSG_TCMD (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_TMSG_TCMD_POS                               RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MSGA_CH7_TMSG_TCMD_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_TIME_STAMP_A_B_SEL (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_TIME_STAMP_A_B_SEL_POS                      RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGA_CH7_TIME_STAMP_A_B_SEL_LEN                      RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_MODE (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_MODE_POS                                    RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MSGA_CH7_MODE_LEN                                    RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_L_PC0 (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_L_PC0_POS                                   RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MSGA_CH7_L_PC0_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_F0_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_F0_BYTE_POS                                 RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MSGA_CH7_F0_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH7_L_PC1 (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_L_PC1_POS                                   RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MSGA_CH7_L_PC1_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_F1_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_F1_BYTE_POS                                 RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MSGA_CH7_F1_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH7_L_PC2 (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_L_PC2_POS                                   RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGA_CH7_L_PC2_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_F2_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_F2_BYTE_POS                                 RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MSGA_CH7_F2_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH7_L_PC3 (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_L_PC3_POS                                   RBA_REG_PSI5S_UL(19)
#define RBA_REG_PSI5S_MSGA_CH7_L_PC3_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_F3_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_F3_BYTE_POS                                 RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGA_CH7_F3_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH7_L_PC4 (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_L_PC4_POS                                   RBA_REG_PSI5S_UL(23)
#define RBA_REG_PSI5S_MSGA_CH7_L_PC4_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_F4_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_F4_BYTE_POS                                 RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_MSGA_CH7_F4_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH7_L_PC5 (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_L_PC5_POS                                   RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_MSGA_CH7_L_PC5_LEN                                   RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGA_CH7_F5_BYTE (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_F5_BYTE_POS                                 RBA_REG_PSI5S_UL(28)
#define RBA_REG_PSI5S_MSGA_CH7_F5_BYTE_LEN                                 RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_MSGA_CH7_L_PC_EN (RW) */
#define RBA_REG_PSI5S_MSGA_CH7_L_PC_EN_POS                                 RBA_REG_PSI5S_UL(31)
#define RBA_REG_PSI5S_MSGA_CH7_L_PC_EN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MSGB_CH7_F0_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH7_F0_PAYLOAD_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MSGB_CH7_F0_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH7_F1_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH7_F1_PAYLOAD_POS                              RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MSGB_CH7_F1_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH7_F2_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH7_F2_PAYLOAD_POS                              RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MSGB_CH7_F2_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH7_F3_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH7_F3_PAYLOAD_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MSGB_CH7_F3_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH7_F4_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH7_F4_PAYLOAD_POS                              RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_MSGB_CH7_F4_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MSGB_CH7_F5_PAYLOAD (RW) */
#define RBA_REG_PSI5S_MSGB_CH7_F5_PAYLOAD_POS                              RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_MSGB_CH7_F5_PAYLOAD_LEN                              RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F0_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F0_READ_POS                              RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F0_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F0_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F0_OV_POS                                RBA_REG_PSI5S_UL(1)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F0_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F0_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F0_ERR_POS                               RBA_REG_PSI5S_UL(2)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F0_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F1_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F1_READ_POS                              RBA_REG_PSI5S_UL(3)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F1_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F1_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F1_OV_POS                                RBA_REG_PSI5S_UL(4)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F1_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F1_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F1_ERR_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F1_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F2_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F2_READ_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F2_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F2_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F2_OV_POS                                RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F2_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F2_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F2_ERR_POS                               RBA_REG_PSI5S_UL(8)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F2_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F3_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F3_READ_POS                              RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F3_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F3_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F3_OV_POS                                RBA_REG_PSI5S_UL(10)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F3_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F3_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F3_ERR_POS                               RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F3_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F4_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F4_READ_POS                              RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F4_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F4_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F4_OV_POS                                RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F4_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F4_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F4_ERR_POS                               RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F4_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F5_READ (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F5_READ_POS                              RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F5_READ_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F5_OV (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F5_OV_POS                                RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F5_OV_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_MBOX_SR_CH7_F5_ERR (W1C) */
#define RBA_REG_PSI5S_MBOX_SR_CH7_F5_ERR_POS                               RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_MBOX_SR_CH7_F5_ERR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH7_WD_TO (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH7_WD_TO_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_WD_CFGR_CH7_WD_TO_LEN                                RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_WD_CFGR_CH7_WDEN (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH7_WDEN_POS                                 RBA_REG_PSI5S_UL(25)
#define RBA_REG_PSI5S_WD_CFGR_CH7_WDEN_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH7_WDCS (RW) */
#define RBA_REG_PSI5S_WD_CFGR_CH7_WDCS_POS                                 RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_WD_CFGR_CH7_WDCS_LEN                                 RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_WD_CFGR_CH7_WDRST (RO) */
#define RBA_REG_PSI5S_WD_CFGR_CH7_WDRST_POS                                RBA_REG_PSI5S_UL(27)
#define RBA_REG_PSI5S_WD_CFGR_CH7_WDRST_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDTRIG_OFFR_CH7_DDTRIG_OFFR (RW) */
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH7_DDTRIG_OFFR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_OFFR_CH7_DDTRIG_OFFR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_DDTRIG_PERR_CH7_DDTRIG_PERR (RW) */
#define RBA_REG_PSI5S_DDTRIG_PERR_CH7_DDTRIG_PERR_POS                      RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDTRIG_PERR_CH7_DDTRIG_PERR_LEN                      RBA_REG_PSI5S_UL(16)

/* RBA_REG_PSI5S_E2SCR_CH7_CMD_TYPE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_CMD_TYPE_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_E2SCR_CH7_CMD_TYPE_LEN                               RBA_REG_PSI5S_UL(3)

/* RBA_REG_PSI5S_E2SCR_CH7_DDSR_RDY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_DDSR_RDY_IE_POS                            RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SCR_CH7_DDSR_RDY_IE_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH7_CMDPR_BZY_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_CMDPR_BZY_IE_POS                           RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SCR_CH7_CMDPR_BZY_IE_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH7_CMDTR_NWRT_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_CMDTR_NWRT_IE_POS                          RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SCR_CH7_CMDTR_NWRT_IE_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH7_SYNCHRO_OVF_IE (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_SYNCHRO_OVF_IE_POS                         RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SCR_CH7_SYNCHRO_OVF_IE_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH7_CMDTR_SW_CTRL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_CMDTR_SW_CTRL_POS                          RBA_REG_PSI5S_UL(11)
#define RBA_REG_PSI5S_E2SCR_CH7_CMDTR_SW_CTRL_LEN                          RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH7_DDSR_CLK_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_DDSR_CLK_SEL_POS                           RBA_REG_PSI5S_UL(12)
#define RBA_REG_PSI5S_E2SCR_CH7_DDSR_CLK_SEL_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH7_DDSR_CLR (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_DDSR_CLR_POS                               RBA_REG_PSI5S_UL(13)
#define RBA_REG_PSI5S_E2SCR_CH7_DDSR_CLR_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH7_DDSR_SHIFT_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_DDSR_SHIFT_SEL_POS                         RBA_REG_PSI5S_UL(14)
#define RBA_REG_PSI5S_E2SCR_CH7_DDSR_SHIFT_SEL_LEN                         RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH7_DEFAULT_SYNC (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_DEFAULT_SYNC_POS                           RBA_REG_PSI5S_UL(15)
#define RBA_REG_PSI5S_E2SCR_CH7_DEFAULT_SYNC_LEN                           RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH7_GL_TRIG_SEL (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_GL_TRIG_SEL_POS                            RBA_REG_PSI5S_UL(16)
#define RBA_REG_PSI5S_E2SCR_CH7_GL_TRIG_SEL_LEN                            RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH7_CH_TRIG (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_CH_TRIG_POS                                RBA_REG_PSI5S_UL(17)
#define RBA_REG_PSI5S_E2SCR_CH7_CH_TRIG_LEN                                RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SCR_CH7_ACMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_ACMD_POS                                   RBA_REG_PSI5S_UL(20)
#define RBA_REG_PSI5S_E2SCR_CH7_ACMD_LEN                                   RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SCR_CH7_CMD (RW) */
#define RBA_REG_PSI5S_E2SCR_CH7_CMD_POS                                    RBA_REG_PSI5S_UL(26)
#define RBA_REG_PSI5S_E2SCR_CH7_CMD_LEN                                    RBA_REG_PSI5S_UL(5)

/* RBA_REG_PSI5S_E2SSR_CH7_DDSR_RDY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH7_DDSR_RDY_POS                               RBA_REG_PSI5S_UL(5)
#define RBA_REG_PSI5S_E2SSR_CH7_DDSR_RDY_LEN                               RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH7_CMDPR_BZY (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH7_CMDPR_BZY_POS                              RBA_REG_PSI5S_UL(6)
#define RBA_REG_PSI5S_E2SSR_CH7_CMDPR_BZY_LEN                              RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH7_CMDTR_NWRT (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH7_CMDTR_NWRT_POS                             RBA_REG_PSI5S_UL(7)
#define RBA_REG_PSI5S_E2SSR_CH7_CMDTR_NWRT_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_E2SSR_CH7_SYCHRO_OVF (W1C) */
#define RBA_REG_PSI5S_E2SSR_CH7_SYCHRO_OVF_POS                             RBA_REG_PSI5S_UL(9)
#define RBA_REG_PSI5S_E2SSR_CH7_SYCHRO_OVF_LEN                             RBA_REG_PSI5S_UL(1)

/* RBA_REG_PSI5S_DDSR_H_CH7_DDSR_H (RO) */
#define RBA_REG_PSI5S_DDSR_H_CH7_DDSR_H_POS                                RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_H_CH7_DDSR_H_LEN                                RBA_REG_PSI5S_UL(11)

/* RBA_REG_PSI5S_DDSR_L_CH7_DDSR_L2 (RW) */
#define RBA_REG_PSI5S_DDSR_L_CH7_DDSR_L2_POS                               RBA_REG_PSI5S_UL(0)
#define RBA_REG_PSI5S_DDSR_L_CH7_DDSR_L2_LEN                               RBA_REG_PSI5S_UL(24)

/* RBA_REG_PSI5S_DDSR_L_CH7_DDSR_L1 (RO) */
#define RBA_REG_PSI5S_DDSR_L_CH7_DDSR_L1_POS                               RBA_REG_PSI5S_UL(24)
#define RBA_REG_PSI5S_DDSR_L_CH7_DDSR_L1_LEN                               RBA_REG_PSI5S_UL(8)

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
