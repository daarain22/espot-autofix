/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

 *************************************************************************
 *    Administrative Information (automatically filled in by eASEE)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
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
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
</RBHead>*/

/*
 * rba_Emm_Ecc.h
 *
 *  Created on: 18.09.2013
 *      Author: sba1fe
 */

/*!
 * \rba_comp rba_Emm_Ecc
 *  @{
 */

#ifndef RBA_EMM_ECC_H
#define RBA_EMM_ECC_H

#include "Mcu.h"

#define RBA_EMM_ECC_CORR_ERR        0x1u
#define RBA_EMM_ECC_UNCORR_ERR      0x3u


typedef struct
{
    uint32 address_u32;
    uint32 syndrom_u32;
} rba_Emm_EccAddrSynd_tst;


#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

#include RBA_REG_MEMU_H     // MEMU hardware specific addressing inclusion

#define RBA_EMM_MEMU_INVERT_CONTROL     0x00001000u

#define RBA_EMM_MEMU_ERR_FLAG_SR_EBO_POS    RBA_REG_MEMU_ERR_FLAG_SR_EBO_POS     ///< System RAM ECC and MBIST Error buffer Overflow
#define RBA_EMM_MEMU_ERR_FLAG_SR_UCO_POS    RBA_REG_MEMU_ERR_FLAG_SR_UCO_POS     ///< System RAM ECC and MBIST Uncorrectable error Overflow flag
#define RBA_EMM_MEMU_ERR_FLAG_SR_CEO_POS    RBA_REG_MEMU_ERR_FLAG_SR_CEO_POS     ///< System RAM ECC and MBIST Correctable error Overflow flag
#define RBA_EMM_MEMU_ERR_FLAG_SR_UCE_POS    RBA_REG_MEMU_ERR_FLAG_SR_UCE_POS     ///< System RAM ECC and MBIST Uncorrectable Error Detect flag
#define RBA_EMM_MEMU_ERR_FLAG_SR_CE_POS     RBA_REG_MEMU_ERR_FLAG_SR_CE_POS      ///< System RAM ECC and MBIST Correctable Error detect flag

#define RBA_EMM_MEMU_ERR_FLAG_F_EBO_POS     RBA_REG_MEMU_ERR_FLAG_F_EBO_POS      ///< Flash ECC Error buffer Overflow
#define RBA_EMM_MEMU_ERR_FLAG_F_UCO_POS     RBA_REG_MEMU_ERR_FLAG_F_UCO_POS      ///< Flash ECC Uncorrectable Error Overflow flag
#define RBA_EMM_MEMU_ERR_FLAG_F_CEO_POS     RBA_REG_MEMU_ERR_FLAG_F_CEO_POS      ///< Flash ECC Correctable Error Overflow flag
#define RBA_EMM_MEMU_ERR_FLAG_F_UCE_POS     RBA_REG_MEMU_ERR_FLAG_F_UCE_POS      ///< Flash ECC Uncorrectable Error Detect flag
#define RBA_EMM_MEMU_ERR_FLAG_F_CE_POS      RBA_REG_MEMU_ERR_FLAG_F_CE_POS       ///< Flash ECC Correctable Error Detect flag

#define RBA_EMM_MEMU_ERR_FLAG_PR_EBO_POS    RBA_REG_MEMU_ERR_FLAG_PR_EBO_POS     ///< Peripheral RAM ECC Error buffer Overflow flag
#define RBA_EMM_MEMU_ERR_FLAG_PR_UCO_POS    RBA_REG_MEMU_ERR_FLAG_PR_UCO_POS     ///< Peripheral RAM ECC Uncorrectable error Overflow flag
#define RBA_EMM_MEMU_ERR_FLAG_PR_CEO_POS    RBA_REG_MEMU_ERR_FLAG_PR_CEO_POS     ///< Peripheral RAM ECC Correctable error Overflow flag
#define RBA_EMM_MEMU_ERR_FLAG_PR_UCE_POS    RBA_REG_MEMU_ERR_FLAG_PR_UCE_POS     ///< Peripheral RAM ECC Uncorrectable Error Detect flag
#define RBA_EMM_MEMU_ERR_FLAG_PR_CE_POS     RBA_REG_MEMU_ERR_FLAG_PR_CE_POS      ///< Peripheral RAM ECC Correctable Error detect flag

#define RBA_EMM_ECC_CORE_ADDR_BUFFER_SIZE   10u
#define RBA_EMM_ECC_FLASH_ADDR_BUFFER_SIZE  20u

/* JDP specific */
/* SYS RAM  */
typedef struct
{
    rba_Emm_EccAddrSynd_tst corrCoreAddr_ast[RBA_EMM_ECC_CORE_ADDR_BUFFER_SIZE];
} rba_Emm_EccCorrCoreAddr_tst;

typedef struct
{
    rba_Emm_EccAddrSynd_tst unCorrCoreAddr_ast[1];
} rba_Emm_EccUnCorrCoreAddr_tst;

/* FLASH */
typedef struct
{
    rba_Emm_EccAddrSynd_tst corrFlashAddr_ast[RBA_EMM_ECC_FLASH_ADDR_BUFFER_SIZE];
} rba_Emm_EccCorrFlashAddr_tst;

typedef struct
{
    rba_Emm_EccAddrSynd_tst unCorrFlashAddr_ast[1];
} rba_Emm_EccUnCorrFlashAddr_tst;


/* (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) */
#endif
/* ************************************** */


#if ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) && (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3))



#define RBA_EMM_ECC_UNKNOWN_MBIST   99u

#if(MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV2_ALL)
#define RBA_EMM_ECC_MBIST_COUNT     (25u - 4u) // 4 out 27 mbist-id's not actually used
#define RBA_EMM_ECC_MBIST_COUNT_CONFIG  14u

#define RBA_EMM_ECC_CORE_MBIST_COUNT    7u
#define RBA_EMM_ECC_ADDR_BUFFER_SIZE    5u

#define RBA_EMM_ECC_FLASH_ADDR_BUFFER_SIZE  20u
#endif

#if ((MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV3_ALL) && (MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3))
#define RBA_EMM_ECC_MBIST_COUNT     (32u - 4u) // 4 out 32 mbist-id's not actually used
#define RBA_EMM_ECC_MBIST_COUNT_CONFIG  19u

#define RBA_EMM_ECC_CORE_MBIST_COUNT    11u
#define RBA_EMM_ECC_ADDR_BUFFER_SIZE    5u

#define RBA_EMM_ECC_FLASH_ADDR_BUFFER_SIZE  20u
#endif

#if (MCU_RB_MACHINE_DEV == MCU_RB_IFX_UC1_DEV4_ALL)
#define RBA_EMM_ECC_MBIST_COUNT     (36u - 4u) // 4 out 36 mbist-id's not actually used
#define RBA_EMM_ECC_MBIST_COUNT_CONFIG  23u

#define RBA_EMM_ECC_CORE_MBIST_COUNT    14u
#define RBA_EMM_ECC_ADDR_BUFFER_SIZE    5u

#define RBA_EMM_ECC_FLASH_ADDR_BUFFER_SIZE  40u
#endif


typedef struct
{
    rba_Emm_EccAddrSynd_tst corrCoreAddr_ast[RBA_EMM_ECC_CORE_MBIST_COUNT * RBA_EMM_ECC_ADDR_BUFFER_SIZE];
} rba_Emm_EccCorrCoreAddr_tst;

typedef struct
{
    rba_Emm_EccAddrSynd_tst unCorrCoreAddr_ast[1];
} rba_Emm_EccUnCorrCoreAddr_tst;

typedef struct
{
    rba_Emm_EccAddrSynd_tst corrFlashAddr_ast[RBA_EMM_ECC_FLASH_ADDR_BUFFER_SIZE];
} rba_Emm_EccCorrFlashAddr_tst;

typedef struct
{
    rba_Emm_EccAddrSynd_tst unCorrFlashAddr_ast[1];
} rba_Emm_EccUnCorrFlashAddr_tst;


/* (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */
#endif
/* ************************************** */


/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */
/* ECC prototypes for IFX/JDP */

extern Std_ReturnType rba_Emm_EccCreateRamFailure(uint32 address_u32, uint16 failureMode_u16);
extern Std_ReturnType rba_Emm_EccCheckConfiguration(void);

#if ((MCU_RB_MACHINE_TYPE != MCU_RB_IFX_UC1_DEV3))
extern void rba_Emm_EccReadCorrCoreAddresses(rba_Emm_EccCorrCoreAddr_tst* rba_Emm_EccCorrCoreAddr_st);
extern void rba_Emm_EccReadUnCorrCoreAddresses(rba_Emm_EccUnCorrCoreAddr_tst* rba_Emm_EccUnCorrCoreAddr_st);

extern Std_ReturnType rba_Emm_EccClearCorrCoreAddresses(void);
extern void rba_Emm_EccClearUnCorrCoreAddresses(void);

extern void rba_Emm_EccReadCorrFlashAddresses(rba_Emm_EccCorrFlashAddr_tst* rba_Emm_EccCorrFlashAddr_st);
extern void rba_Emm_EccClearCorrFlashAddresses(void);

extern void rba_Emm_EccReadUnCorrFlashAddresses(rba_Emm_EccUnCorrFlashAddr_tst* rba_Emm_EccUnCorrFlashAddr_st);
extern void rba_Emm_EccClearUnCorrFlashAddresses(void);

#endif


/* Stop MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */


/* RBA_EMM_ECC_H */
#endif
/* ************* */

/*! @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

/*<RBHead>
 **********************************************************************************************************************
 * End of header file: $Name______:$
 **********************************************************************************************************************
</RBHead>*/
