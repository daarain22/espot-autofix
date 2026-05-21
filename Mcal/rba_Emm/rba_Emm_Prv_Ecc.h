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
 * rba_Emm_Prv_Ecc.h
 *
 *  Created on: 16.10.2013
 *      Author: sba1fe
 */

/*!
 * \rba_comp rba_Emm_Ecc
 *  @{
 */

#ifndef RBA_EMM_PRV_ECC_H
#define RBA_EMM_PRV_ECC_H

#include "Mcu.h"

#if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/* ECC prototypes */
void rba_Emm_EccErrorFlagClear(uint32 value_u32);

void rba_Emm_EccMemuReset(void);

/* Start MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/* (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) */
#endif
/* ************************************** */

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)

/**
 *
 * \struct    rba_Emm_EccMbistInfo_tst
 *
 * \brief   structure for the MBIST <> addresses relationship
**/
typedef struct
{
    uint32 startAddress_u32;    ///< MBIST start address
    uint32 endAddress_u32;      ///< MBIST end address
    uint16 mbistId_u16;         ///< MBIST controler index (for example MC)
} rba_Emm_EccMbistInfo_tst;

/**
 *
 * \struct    rba_Emm_EccMbistInfo_tst
 *
 * \brief   structure for the MBIST <> addresses relationship
**/
typedef struct
{
    uint16 mbistId_u16;         ///< MBIST controler index for MC register
    uint16 configValue_u16;     ///< configuration value of the ECCD register
} rba_Emm_EccConfigInfo_tst;

/* Start MemMap for default code */
#define RBA_EMM_START_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* ***************************** */

/* ECC prototypes */
void rba_Emm_EccAcknowledgeFailures(uint16 mbistIndex_u16);

uint16 rba_Emm_EccGetMbistId(uint32 memAddress_u32);
uint32 rba_Emm_EccGetBaseAddress(uint16 mbistId_u16);
void rba_Emm_EccClearError(uint16 mbistIndex_u16);
uint32 rba_Emm_EccAddressCalculation(uint16 mbistIndex_u16, uint32 etrrValue_u32);

/* Stop MemMap for default code */
#define RBA_EMM_STOP_SEC_DEFAULT_CODE
#include "rba_Emm_MemMap.h"
/* **************************** */

/* (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1) */
#endif
/* ************************************** */

/* RBA_EMM_PRV_ECC_H */
#endif
/* ***************** */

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

