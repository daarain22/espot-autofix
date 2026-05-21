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

 #ifndef RBA_MEMU_JDP_DEV2_C2_H
 #define RBA_MEMU_JDP_DEV2_C2_H

 #include "rba_Reg_attrb.h"

/* add ul suffix if file is used in C context */

#define RBA_REG_MEMU_UL(x) x##UL
/**
 ***************************************************************************************************
 * \moduledescription
 *              Register definitions for peripheral module MEMU on
 *
 * \scope           [API]
 ***************************************************************************************************
*/
/* C-structure definition for hardware module */
typedef struct
{
    volatile uint32 FLASH_CERR_STS;
    volatile uint32 FLASH_CERR_ADDR;
} rba_Reg_MEMU_Flash_tst;

 typedef struct
{
    volatile uint32 PERIPH_RAM_CERR_STS;
    volatile uint32 PERIPH_RAM_CERR_ADDR;
} rba_Reg_MEMU_Perip_Ram_tst;

 typedef struct
{
    volatile uint32 SYS_RAM_CERR_STS;
    volatile uint32 SYS_RAM_CERR_ADDR;
} rba_Reg_MEMU_Sys_Ram_tst;

typedef struct
{
    volatile uint32 CTRL;                                            //[0xFFF50000] : Control register
    volatile uint32 ERR_FLAG;                                        //[0xFFF50004] : Error flag register
    volatile uint32 RESERVED0[1];                                    //[0xFFF50008...0xFFF5000B] : reserved space
    volatile uint32 DEBUG;                                           //[0xFFF5000C] : System RAM correctable error reporting table status register
    volatile uint32 RESERVED1[4];                                    //[0xFFF50010...0xFFF5001F] : reserved space
    rba_Reg_MEMU_Sys_Ram_tst       CHANNEL0[10];
    volatile uint32 SYS_RAM_UNCERR_STS;                              //[0xFFF50070] : System RAM uncorrectable error reporting table status register
    volatile uint32 SYS_RAM_UNCERR_ADDR;                             //[0xFFF50074] : System RAM uncorrectable error reporting table address register
    volatile uint32 SYS_RAM_OFLW[3];                                 //[0xFFF50078...0xFFF50080] : System RAM concurrent overflow register
    volatile uint32 RESERVED2[359];                                  //[0xFFF50084...0xFFF5061F] : reserved space
    rba_Reg_MEMU_Perip_Ram_tst     CHANNEL1[2];
    volatile uint32 PERIPH_RAM_UNCERR_STS;                           //[0xFFF50630] : Peripheral RAM uncorrectable error reporting table status register
    volatile uint32 PERIPH_RAM_UNCERR_ADDR;                          //[0xFFF50634] : Peripheral RAM uncorrectable error reporting table address register
    volatile uint32 PERIPH_RAM_OFLW;                                 //[0xFFF50638] : Peripheral RAM concurrent overflow register
    volatile uint32 RESERVED3[377];                                  //[0xFFF5063C...0xFFF50C1F] : reserved space
    rba_Reg_MEMU_Flash_tst         CHANNEL2[20];
    volatile uint32 FLASH_UNCERR_STS;                                //[0xFFF50CC0] : Flash memory uncorrectable error reporting table status register
    volatile uint32 FLASH_UNCERR_ADDR;                               //[0xFFF50CC4] : Flash memory uncorrectable error reporting table address register
    volatile uint32 FLASH_OFLW;                                      //[0xFFF50CC8] : Flash memory concurrent overflow register
} rba_Reg_MEMU_tst;

/* 'extern' declaration for the module struct. */
/* The module's base address will be assigned by the linker/locator. */
extern rba_Reg_MEMU_tst MEMU            RBA_REG_ATTR_MEM_BSS_SECTION;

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

/* RBA_REG_MEMU_CTRL_SWR (RW) */
#define RBA_REG_MEMU_CTRL_SWR_POS                                          RBA_REG_MEMU_UL(15)
#define RBA_REG_MEMU_CTRL_SWR_LEN                                          RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_SR_EBO (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_SR_EBO_POS                                   RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_ERR_FLAG_SR_EBO_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_SR_UCO (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_SR_UCO_POS                                   RBA_REG_MEMU_UL(1)
#define RBA_REG_MEMU_ERR_FLAG_SR_UCO_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_SR_CEO (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_SR_CEO_POS                                   RBA_REG_MEMU_UL(2)
#define RBA_REG_MEMU_ERR_FLAG_SR_CEO_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_SR_UCE (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_SR_UCE_POS                                   RBA_REG_MEMU_UL(3)
#define RBA_REG_MEMU_ERR_FLAG_SR_UCE_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_SR_CE (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_SR_CE_POS                                    RBA_REG_MEMU_UL(4)
#define RBA_REG_MEMU_ERR_FLAG_SR_CE_LEN                                    RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_F_EBO (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_F_EBO_POS                                    RBA_REG_MEMU_UL(8)
#define RBA_REG_MEMU_ERR_FLAG_F_EBO_LEN                                    RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_F_UCO (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_F_UCO_POS                                    RBA_REG_MEMU_UL(9)
#define RBA_REG_MEMU_ERR_FLAG_F_UCO_LEN                                    RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_F_CEO (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_F_CEO_POS                                    RBA_REG_MEMU_UL(10)
#define RBA_REG_MEMU_ERR_FLAG_F_CEO_LEN                                    RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_F_UCE (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_F_UCE_POS                                    RBA_REG_MEMU_UL(11)
#define RBA_REG_MEMU_ERR_FLAG_F_UCE_LEN                                    RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_F_CE (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_F_CE_POS                                     RBA_REG_MEMU_UL(12)
#define RBA_REG_MEMU_ERR_FLAG_F_CE_LEN                                     RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_PR_EBO (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_PR_EBO_POS                                   RBA_REG_MEMU_UL(16)
#define RBA_REG_MEMU_ERR_FLAG_PR_EBO_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_PR_UCO (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_PR_UCO_POS                                   RBA_REG_MEMU_UL(17)
#define RBA_REG_MEMU_ERR_FLAG_PR_UCO_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_PR_CEO (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_PR_CEO_POS                                   RBA_REG_MEMU_UL(18)
#define RBA_REG_MEMU_ERR_FLAG_PR_CEO_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_PR_UCE (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_PR_UCE_POS                                   RBA_REG_MEMU_UL(19)
#define RBA_REG_MEMU_ERR_FLAG_PR_UCE_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_ERR_FLAG_PR_CE (W1C) */
#define RBA_REG_MEMU_ERR_FLAG_PR_CE_POS                                    RBA_REG_MEMU_UL(20)
#define RBA_REG_MEMU_ERR_FLAG_PR_CE_LEN                                    RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_SR_EBO (RW) */
#define RBA_REG_MEMU_DEBUG_FR_SR_EBO_POS                                   RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_DEBUG_FR_SR_EBO_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_SR_UCO (RW) */
#define RBA_REG_MEMU_DEBUG_FR_SR_UCO_POS                                   RBA_REG_MEMU_UL(1)
#define RBA_REG_MEMU_DEBUG_FR_SR_UCO_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_SR_CEO (RW) */
#define RBA_REG_MEMU_DEBUG_FR_SR_CEO_POS                                   RBA_REG_MEMU_UL(2)
#define RBA_REG_MEMU_DEBUG_FR_SR_CEO_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_SR_UCE (RW) */
#define RBA_REG_MEMU_DEBUG_FR_SR_UCE_POS                                   RBA_REG_MEMU_UL(3)
#define RBA_REG_MEMU_DEBUG_FR_SR_UCE_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_SR_CE (RW) */
#define RBA_REG_MEMU_DEBUG_FR_SR_CE_POS                                    RBA_REG_MEMU_UL(4)
#define RBA_REG_MEMU_DEBUG_FR_SR_CE_LEN                                    RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_F_EBO (RW) */
#define RBA_REG_MEMU_DEBUG_FR_F_EBO_POS                                    RBA_REG_MEMU_UL(8)
#define RBA_REG_MEMU_DEBUG_FR_F_EBO_LEN                                    RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_F_UCO (RW) */
#define RBA_REG_MEMU_DEBUG_FR_F_UCO_POS                                    RBA_REG_MEMU_UL(9)
#define RBA_REG_MEMU_DEBUG_FR_F_UCO_LEN                                    RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_F_CEO (RW) */
#define RBA_REG_MEMU_DEBUG_FR_F_CEO_POS                                    RBA_REG_MEMU_UL(10)
#define RBA_REG_MEMU_DEBUG_FR_F_CEO_LEN                                    RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_F_UCE (RW) */
#define RBA_REG_MEMU_DEBUG_FR_F_UCE_POS                                    RBA_REG_MEMU_UL(11)
#define RBA_REG_MEMU_DEBUG_FR_F_UCE_LEN                                    RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_F_CE (RW) */
#define RBA_REG_MEMU_DEBUG_FR_F_CE_POS                                     RBA_REG_MEMU_UL(12)
#define RBA_REG_MEMU_DEBUG_FR_F_CE_LEN                                     RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_PR_EBO (RW) */
#define RBA_REG_MEMU_DEBUG_FR_PR_EBO_POS                                   RBA_REG_MEMU_UL(16)
#define RBA_REG_MEMU_DEBUG_FR_PR_EBO_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_PR_UCO (RW) */
#define RBA_REG_MEMU_DEBUG_FR_PR_UCO_POS                                   RBA_REG_MEMU_UL(17)
#define RBA_REG_MEMU_DEBUG_FR_PR_UCO_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_PR_CEO (RW) */
#define RBA_REG_MEMU_DEBUG_FR_PR_CEO_POS                                   RBA_REG_MEMU_UL(18)
#define RBA_REG_MEMU_DEBUG_FR_PR_CEO_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_PR_UCE (RW) */
#define RBA_REG_MEMU_DEBUG_FR_PR_UCE_POS                                   RBA_REG_MEMU_UL(19)
#define RBA_REG_MEMU_DEBUG_FR_PR_UCE_LEN                                   RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_DEBUG_FR_PR_CE (RW) */
#define RBA_REG_MEMU_DEBUG_FR_PR_CE_POS                                    RBA_REG_MEMU_UL(20)
#define RBA_REG_MEMU_DEBUG_FR_PR_CE_LEN                                    RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_SYS_RAM_CERR_STSx_BAD_BIT (RW) */
#define RBA_REG_MEMU_SYS_RAM_CERR_STSx_BAD_BIT_POS                         RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_SYS_RAM_CERR_STSx_BAD_BIT_LEN                         RBA_REG_MEMU_UL(8)

/* RBA_REG_MEMU_SYS_RAM_CERR_STSx_VLD (RW) */
#define RBA_REG_MEMU_SYS_RAM_CERR_STSx_VLD_POS                             RBA_REG_MEMU_UL(31)
#define RBA_REG_MEMU_SYS_RAM_CERR_STSx_VLD_LEN                             RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_SYS_RAM_CERR_ADDRx_ERR_ADD (RW) */
#define RBA_REG_MEMU_SYS_RAM_CERR_ADDRx_ERR_ADD_POS                        RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_SYS_RAM_CERR_ADDRx_ERR_ADD_LEN                        RBA_REG_MEMU_UL(32)

/* RBA_REG_MEMU_SYS_RAM_UNCERR_STS_VLD (RW) */
#define RBA_REG_MEMU_SYS_RAM_UNCERR_STS_VLD_POS                            RBA_REG_MEMU_UL(31)
#define RBA_REG_MEMU_SYS_RAM_UNCERR_STS_VLD_LEN                            RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_SYS_RAM_UNCERR_ADDR_ERR_ADD (RW) */
#define RBA_REG_MEMU_SYS_RAM_UNCERR_ADDR_ERR_ADD_POS                       RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_SYS_RAM_UNCERR_ADDR_ERR_ADD_LEN                       RBA_REG_MEMU_UL(32)

/* RBA_REG_MEMU_SYS_RAM_OFLWx_OFLW (W1C) */
#define RBA_REG_MEMU_SYS_RAM_OFLWx_OFLW_POS                                RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_SYS_RAM_OFLWx_OFLW_LEN                                RBA_REG_MEMU_UL(32)

/* RBA_REG_MEMU_PERIPH_RAM_CERR_STS0_BAD_BIT (RW) */
#define RBA_REG_MEMU_PERIPH_RAM_CERR_STS0_BAD_BIT_POS                      RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_PERIPH_RAM_CERR_STS0_BAD_BIT_LEN                      RBA_REG_MEMU_UL(8)

/* RBA_REG_MEMU_PERIPH_RAM_CERR_STS0_VLD (RW) */
#define RBA_REG_MEMU_PERIPH_RAM_CERR_STS0_VLD_POS                          RBA_REG_MEMU_UL(31)
#define RBA_REG_MEMU_PERIPH_RAM_CERR_STS0_VLD_LEN                          RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_PERIPH_RAM_CERR_ADDR0_ERR_ADD (RW) */
#define RBA_REG_MEMU_PERIPH_RAM_CERR_ADDR0_ERR_ADD_POS                     RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_PERIPH_RAM_CERR_ADDR0_ERR_ADD_LEN                     RBA_REG_MEMU_UL(32)

/* RBA_REG_MEMU_PERIPH_RAM_CERR_ADDR1_ERR_ADD (RW) */
#define RBA_REG_MEMU_PERIPH_RAM_CERR_ADDR1_ERR_ADD_POS                     RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_PERIPH_RAM_CERR_ADDR1_ERR_ADD_LEN                     RBA_REG_MEMU_UL(32)

/* RBA_REG_MEMU_PERIPH_RAM_UNCERR_STS_VLD (RW) */
#define RBA_REG_MEMU_PERIPH_RAM_UNCERR_STS_VLD_POS                         RBA_REG_MEMU_UL(31)
#define RBA_REG_MEMU_PERIPH_RAM_UNCERR_STS_VLD_LEN                         RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_PERIPH_RAM_UNCERR_ADDR_ERR_ADD (RW) */
#define RBA_REG_MEMU_PERIPH_RAM_UNCERR_ADDR_ERR_ADD_POS                    RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_PERIPH_RAM_UNCERR_ADDR_ERR_ADD_LEN                    RBA_REG_MEMU_UL(32)

/* RBA_REG_MEMU_PERIPH_RAM_OFLW_OFLW (W1C) */
#define RBA_REG_MEMU_PERIPH_RAM_OFLW_OFLW_POS                              RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_PERIPH_RAM_OFLW_OFLW_LEN                              RBA_REG_MEMU_UL(32)

/* RBA_REG_MEMU_FLASH_CERR_STSx_BAD_BIT (RW) */
#define RBA_REG_MEMU_FLASH_CERR_STSx_BAD_BIT_POS                           RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_FLASH_CERR_STSx_BAD_BIT_LEN                           RBA_REG_MEMU_UL(8)

/* RBA_REG_MEMU_FLASH_CERR_STSx_VLD (RW) */
#define RBA_REG_MEMU_FLASH_CERR_STSx_VLD_POS                               RBA_REG_MEMU_UL(31)
#define RBA_REG_MEMU_FLASH_CERR_STSx_VLD_LEN                               RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_FLASH_CERR_ADDRx_ERR_ADD (RW) */
#define RBA_REG_MEMU_FLASH_CERR_ADDRx_ERR_ADD_POS                          RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_FLASH_CERR_ADDRx_ERR_ADD_LEN                          RBA_REG_MEMU_UL(32)

/* RBA_REG_MEMU_FLASH_UNCERR_STS_VLD (RW) */
#define RBA_REG_MEMU_FLASH_UNCERR_STS_VLD_POS                              RBA_REG_MEMU_UL(31)
#define RBA_REG_MEMU_FLASH_UNCERR_STS_VLD_LEN                              RBA_REG_MEMU_UL(1)

/* RBA_REG_MEMU_FLASH_UNCERR_ADDR_ERR_ADD (RW) */
#define RBA_REG_MEMU_FLASH_UNCERR_ADDR_ERR_ADD_POS                         RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_FLASH_UNCERR_ADDR_ERR_ADD_LEN                         RBA_REG_MEMU_UL(32)

/* RBA_REG_MEMU_FLASH_OFLW_OFLW (W1C) */
#define RBA_REG_MEMU_FLASH_OFLW_OFLW_POS                                   RBA_REG_MEMU_UL(0)
#define RBA_REG_MEMU_FLASH_OFLW_OFLW_LEN                                   RBA_REG_MEMU_UL(32)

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
