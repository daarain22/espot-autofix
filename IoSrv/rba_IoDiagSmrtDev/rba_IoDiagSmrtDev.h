/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

#ifndef RBA_IODIAGSMRTDEV_H
#define RBA_IODIAGSMRTDEV_H

/*
**********************************************************************************************************************
* AUTOSAR Defines
**********************************************************************************************************************
*/
/* Module IDs */
#define RBA_IODIAGSMRTDEV_VENDOR_ID    6
#define RBA_IODIAGSMRTDEV_MODULE_ID    254
#define RBA_IODIAGSMRTDEV_INSTANCE_ID  67

/* AUTOSAR versions */
#define RBA_IODIAGSMRTDEV_AR_RELEASE_MAJOR_VERSION     4
#define RBA_IODIAGSMRTDEV_AR_RELEASE_MINOR_VERSION     0
#define RBA_IODIAGSMRTDEV_AR_RELEASE_REVISION_VERSION  2

/* Software versions */
#define RBA_IODIAGSMRTDEV_SW_MAJOR_VERSION  6
#define RBA_IODIAGSMRTDEV_SW_MINOR_VERSION  13
#define RBA_IODIAGSMRTDEV_SW_PATCH_VERSION  0


/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
    (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGSMRTDEV_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
    (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IODIAGSMRTDEV_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoDiagSmrtDev_Types.h"

#include "rba_IoDiagSmrtDev_Cfg.h"
#include "rba_IoDiagSmrtDev_PBcfg.h"

#if( RBA_IODIAGSMRTDEV_CFG_MODULE_ACTIVE == STD_ON )
/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
#define  RBA_IODIAGSMRTDEV_START_SEC_CODE_SLOW
#include RBA_IODIAGSMRTDEV_MEMMAP_H
extern FUNC(void, RBA_IODIAGSMRTDEV_CODE_SLOW) rba_IoDiagSmrtDev_Init(
        CONSTP2CONST( rba_IoDiagSmrtDev_ConfigType, AUTOMATIC, RBA_IODIAGSMRTDEV_APPL_CONST) idConfigSet_cpcu8
    );

# if (RBA_IODIAGSMRTDEV_VERSION_INFO_API == STD_ON)
extern FUNC(void, RBA_IODIAGSMRTDEV_CODE_SLOW) rba_IoDiagSmrtDev_GetVersionInfo(
        CONSTP2VAR( Std_VersionInfoType, AUTOMATIC, RBA_IODIAGSMRTDEV_APPL_DATA) VersionInfo_cpst
    );
# endif
#define  RBA_IODIAGSMRTDEV_STOP_SEC_CODE_SLOW
#include RBA_IODIAGSMRTDEV_MEMMAP_H



#endif /* RBA_IODIAGSMRTDEV_CFG_MODULE_ACTIVE */

#endif /* RBA_IODIAGSMRTDEV_H */
