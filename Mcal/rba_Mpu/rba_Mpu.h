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

/*!
 * \rba_comp rba_Mpu
 *  @{
 */

#ifndef RBA_MPU_H
#define RBA_MPU_H

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "Std_Types.h"
#include "Mcu.h"


/* Vendor and module identification */
#define RBA_MPU_VENDOR_ID   (6)
#define RBA_MPU_MODULE_ID   (254)
#define RBA_MPU_INSTANCE_ID (39)

/* Autosar version information */
#define RBA_MPU_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_MPU_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_MPU_AR_RELEASE_REVISION_VERSION (2)

/* Module version information */
#define RBA_MPU_SW_MAJOR_VERSION (4)
#define RBA_MPU_SW_MINOR_VERSION (22)
#define RBA_MPU_SW_PATCH_VERSION (0)

/*
 ***************************************************************************************************
 * Defines for IFX/JDP
 ***************************************************************************************************
 */

/* core MPU specific stuff */
# if (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)

/*
 ***************************************************************************************************
 * Defines JDP
 ***************************************************************************************************
 */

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

/*
 ***************************************************************************************************
 * Prototypes JDP
 ***************************************************************************************************
 */

/* Start MemMap for default code */
# define RBA_MPU_START_SEC_DEFAULT_CODE
# include "rba_Mpu_MemMap.h"
/* ***************************** */

extern void rba_Mpu_SetCoreMpuCfg(void);
extern void rba_Mpu_EnableCoreMpu(void);

/* Stop MemMap for default code */
# define RBA_MPU_STOP_SEC_DEFAULT_CODE
# include "rba_Mpu_MemMap.h"
/* **************************** */

# define rba_Mpu_SetCfg rba_Mpu_SetCoreMpuCfg        // for compatibility
# define rba_Mpu_ReadMpuCfg rba_Mpu_ReadCoreMpuCfg   // for compatibility
# define rba_Mpu_EnableMpu rba_Mpu_EnableCoreMpu     // for compatibility


/* (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) */
# endif
/* ************************************** */


/* Crossbar MPU specific stuff */

/*
 ***************************************************************************************************
 * Structures for IFX/JDP
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Prototypes for IFX/JDP
 ***************************************************************************************************
 */

/* Start MemMap for default code */
#define RBA_MPU_START_SEC_DEFAULT_CODE
#include "rba_Mpu_MemMap.h"
/* ***************************** */

extern void rba_Mpu_CrossbarMpuInit(void);

/* Stop MemMap for default code */
#define RBA_MPU_STOP_SEC_DEFAULT_CODE
#include "rba_Mpu_MemMap.h"
/* ***************************** */

/* RBA_MPU_H */
#endif
/* ********* */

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

