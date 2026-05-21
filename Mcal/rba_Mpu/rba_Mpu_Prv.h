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
 * rba_Mpu_Prv.h
 *
 *  Created on: 21.06.2013
 *      Author: sba1fe
 */

/*!
 * \rba_comp rba_Mpu
 *  @{
 */

#ifndef RBA_MPU_PRV_H
#define RBA_MPU_PRV_H

/*
 ***************************************************************************************************
 * Defines for IFX/JDP
 ***************************************************************************************************
 */
#define RBA_MPU_CORE0ID             0xFF00FF00u
#define RBA_MPU_CORE1ID             0xFF00FF01u
#define RBA_MPU_CORE2ID             0xFF00FF02u
#define RBA_MPU_INVALID_ADDR        0xDEADDEADu

#define RBA_MPU_ALIGNMENT           0x0000001Fu

#define RBA_MPU_MAX_REGION_NUMBER       3u


/* core MPU specific stuff */
# if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

/*
 ***************************************************************************************************
 * Defines JDP
 ***************************************************************************************************
 */
# define RBA_MPU_WE()                      asm volatile ("mpuwe" : : : "memory")
# define RBA_MPU_RE()                      asm volatile ("mpure" : : : "memory")
# define RBA_MPU_SYNC()                    asm volatile ("mpusync" : : : "memory")

# define RBA_MPU_MPU0CSR0_MPUEN      0x00000001u      // MPU is enabled
# define RBA_MPU_MPU0CSR0_TIDCTL     0x00000008u      // No TID comparisons are performed for matching while in Supervisor mode

# define RBA_MPU_MPU0CSR0_BYPSR      0x00008000u      // Bypass MPU protections for Supervisor Read accesses
# define RBA_MPU_MPU0CSR0_BYPSW      0x00004000u      // Bypass MPU protections for Supervisor Write accesses
# define RBA_MPU_MPU0CSR0_BYPSX      0x00002000u      // Bypass MPU protections for Supervisor Instruction accesses
# define RBA_MPU_MPU0CSR0_BYPUR      0x00001000u      // Bypass MPU protections for User Read accesses
# define RBA_MPU_MPU0CSR0_BYPUW      0x00000800u      // Bypass MPU protections for User Write accesses
# define RBA_MPU_MPU0CSR0_BYPUX      0x00000400u      // Bypass MPU protections for User Instruction accesses

# define RBA_MPU_MAS0                624u
# define RBA_MPU_MAS1                625u
# define RBA_MPU_MAS2                626u
# define RBA_MPU_MAS3                627u

# define RBA_MPU_SPR_L1CSR0          1010u    // L1 cache control and status register 0
# define RBA_MPU_SPR_L1CSR1          1011u    // L1 cache control and status register 1
# define RBA_MPU_SPR_BUCSR           1013u    // Branch Unit Control and Status Register
# define RBA_MPU_SPR_MPU0CFG         1014u    // MPU0 configuration register

/* for crossbar MPU */
# define RBA_MPU_CORE0_START_ADDR    0x50000000u      // core 0 RAM start address
# define RBA_MPU_CORE0_END_ADDR      0x50FFFFFFu      // core 0 RAM end address
# define RBA_MPU_CORE1_START_ADDR    0x51000000u      // core 1 RAM start address
# define RBA_MPU_CORE1_END_ADDR      0x51FFFFFFu      // core 1 RAM end address
# define RBA_MPU_CORE2_START_ADDR    0x52000000u      // core 2 RAM start address
# define RBA_MPU_CORE2_END_ADDR      0x52FFFFFFu      // core 2 RAM end address

/* for core MPU */
# define RBA_MPU_MAX_INST_REGIONS    6u
# define RBA_MPU_MAX_DATA_REGIONS    12u
# define RBA_MPU_MAX_SHD_REGIONS     8u

/*
 ***************************************************************************************************
 * Enumerations JDP
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Structures JDP
 ***************************************************************************************************
 */
typedef struct
{
    uint32 cpuMas0_u32;
    uint32 cpuMas1_u32;
    uint32 cpuMas2_u32;
    uint32 cpuMas3_u32;
} rba_Mpu_Mas_tst;

typedef struct
{
    rba_Mpu_Mas_tst instCfg_ast[RBA_MPU_MAX_INST_REGIONS];
    rba_Mpu_Mas_tst dataCfg_ast[RBA_MPU_MAX_DATA_REGIONS];
    rba_Mpu_Mas_tst shdCfg_ast[RBA_MPU_MAX_SHD_REGIONS];
} rba_Mpu_MasValues_tst;

/*
 ***************************************************************************************************
 * Prototypes JDP
 ***************************************************************************************************
 */

/* Start MemMap for default code */
# define RBA_MPU_START_SEC_DEFAULT_CODE
# include "rba_Mpu_MemMap.h"
/* ***************************** */

rba_Mpu_MasValues_tst rba_Mpu_ReadCoreMpuCfg(void);
void rba_Mpu_EnableDataCache(void);
void rba_Mpu_EnableInstructionCache(void);
void rba_Mpu_EnableBranchTargetBuffer(void);

void rba_Mpu_DisableCrossbarMpu(void);

/* Stop MemMap for default code */
# define RBA_MPU_STOP_SEC_DEFAULT_CODE
# include "rba_Mpu_MemMap.h"
/* **************************** */

/* (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) */
# endif
/* ************************************** */


# if ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1))

# define RBA_MPU_CORE0_START_ADDR    0x70000000u      // core 0 RAM start address
# define RBA_MPU_CORE0_END_ADDR      0x7FFFFFFFu      // core 0 RAM end address
# define RBA_MPU_CORE1_START_ADDR    0x60000000u      // core 1 RAM start address
# define RBA_MPU_CORE1_END_ADDR      0x6FFFFFFFu      // core 1 RAM end address
# define RBA_MPU_CORE2_START_ADDR    0x50000000u      // core 2 RAM start address
# define RBA_MPU_CORE2_END_ADDR      0x5FFFFFFFu      // core 2 RAM end address

/* ((MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)) */
# endif
/* **************************************** */

/* Crossbar MPU specific stuff */

/*
 ***************************************************************************************************
 * Structures for IFX/JDP
 ***************************************************************************************************
 */
typedef struct
{
    uint32 startAddress_u32;
    uint32 endAddress_u32;
    uint32 accessCfg_u32;
} rba_Mpu_Region_tst;

/*
 ***************************************************************************************************
 * Prototypes for IFX/JDP
 ***************************************************************************************************
 */

/* Start MemMap for default code */
#define RBA_MPU_START_SEC_DEFAULT_CODE
#include "rba_Mpu_MemMap.h"
/* ***************************** */

void rba_Mpu_SetCrossbarMpuCfg(uint32 indexCores_u32,
        rba_Mpu_Region_tst rba_Mpu_Region_ast[][RBA_MPU_MAX_REGION_NUMBER], const uint32 regionCounter_au32[]);
void rba_Mpu_SetCrossbarMpuConfiguration(void);

void rba_Mpu_BubbleSort(uint32 regionCounter_u32, rba_Mpu_Region_tst rba_Mpu_Region_ast[]);
Std_ReturnType rba_Mpu_CheckCoreRegionCfg(uint32 regionCounter_u32, const rba_Mpu_Region_tst rba_Mpu_Region_ast[]);
uint32 rba_Mpu_CheckAddresses(uint32 regionCounter_u32, const rba_Mpu_Region_tst rba_Mpu_Region_ast[]);
Std_ReturnType rba_Mpu_CheckFor32ByteAddressAlignment(uint32 regionCounter_u32,
        const rba_Mpu_Region_tst  rba_Mpu_Region_ast[]);

/* Stop MemMap for default code */
#define RBA_MPU_STOP_SEC_DEFAULT_CODE
#include "rba_Mpu_MemMap.h"
/* **************************** */

/* RBA_MPU_PRV_H */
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

