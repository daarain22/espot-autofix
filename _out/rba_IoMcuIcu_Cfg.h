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

#ifndef RBA_IOMCUICU_CFG_H
#define RBA_IOMCUICU_CFG_H

/*-------------------------------------------------------------------------------------------------------------------*
 * Includes
 *-------------------------------------------------------------------------------------------------------------------*/

#include "Icu.h"
#if (!defined(ICU_AR_RELEASE_MAJOR_VERSION) || \
        (ICU_AR_RELEASE_MAJOR_VERSION != RBA_IOMCUICU_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(ICU_AR_RELEASE_MINOR_VERSION) || \
        (ICU_AR_RELEASE_MINOR_VERSION != RBA_IOMCUICU_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/*-------------------------------------------------------------------------------------------------------------------*
 * Macros
 *-------------------------------------------------------------------------------------------------------------------*/

#define RBA_IOMCUICU_MEMMAP_H                   "Icu_Cfg_MemMap.h"

#define RBA_IOMCUICU_CFG_VERSION_INFO_API STD_ON
#define RBA_IOMCUICU_CFG_DEV_ERROR_DETECT STD_ON


#define rba_IoMcuIcuConf_rba_IoMcuIcu_SignalIcu_GbxNPos_I_P          IcuConf_IcuChannel_GbxNPos_I_P
#define rba_IoMcuIcuConf_rba_IoMcuIcu_SignalIcu_E_F_HFM1             IcuConf_IcuChannel_E_F_HFM1
#define rba_IoMcuIcuConf_rba_IoMcuIcu_SignalIcu_E_F_FETH             IcuConf_IcuChannel_E_F_FETH


#endif

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
