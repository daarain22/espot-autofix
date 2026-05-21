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
 *************************************************************************
</RBHead>*/

#ifndef RBA_IOEXTL9959_H
#define RBA_IOEXTL9959_H


// Module IDs
#define RBA_IOEXTL9959_VENDOR_ID   (6)
#define RBA_IOEXTL9959_MODULE_ID   (254)
#define RBA_IOEXTL9959_INSTANCE_ID (130)

// Autosar versions
#define RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOEXTL9959_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOEXTL9959_SW_MAJOR_VERSION (5)
#define RBA_IOEXTL9959_SW_MINOR_VERSION (0)
#define RBA_IOEXTL9959_SW_PATCH_VERSION (0)

#define RBA_IOEXTL9959_MEMMAP_H                         "rba_IoExtL9959_MemMap.h"
/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) ||                                        \
             (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoExtL9959_Cfg.h"

#if (RBA_IOEXTL9959_CFG_MODULE_ACTIVE == STD_ON)

# include "rba_IoExtL9959_PBcfg.h"

# if (RBA_IOEXTL9959_CFG_PVMT_API == STD_ON)
# include "rba_IoSigPwr.h"
# if (!defined(RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (RBA_IOSIGPWR_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION) ||                                        \
             (RBA_IOSIGPWR_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif
# endif

# include "rba_IoSigHbr.h"
# if (!defined(RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION) ||                                        \
             (RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

# include "rba_IoSigDio.h"
# if (!defined(RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION) ||                                        \
             (RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

# include "rba_IoSigPwm.h"
# if (!defined(RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (RBA_IOSIGPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION) ||                                        \
             (RBA_IOSIGPWM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

# include "rba_IoDiagHbr.h"
# if (!defined(RBA_IODIAGHBR_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (RBA_IODIAGHBR_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(RBA_IODIAGHBR_AR_RELEASE_MINOR_VERSION) ||                                        \
             (RBA_IODIAGHBR_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

# include "rba_IoExtLib.h"
# if (!defined(RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION) ||                                        \
             (RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

# include "Mfx.h"
# if (!defined(MFX_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(MFX_AR_RELEASE_MINOR_VERSION) ||                                        \
             (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

# include "Bfx.h"
# if (!defined(BFX_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (BFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(BFX_AR_RELEASE_MINOR_VERSION) ||                                        \
             (BFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

# include "Spi.h"
# if (!defined(SPI_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (SPI_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(SPI_AR_RELEASE_MINOR_VERSION) ||                                        \
             (SPI_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

# include "rba_IoMcuDio.h"
# if (!defined(RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (RBA_IOMCUDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION) ||                                        \
             (RBA_IOMCUDIO_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif

# include "rba_IoMcuPwm.h"
# if (!defined(RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION) ||                                        \
             (RBA_IOMCUPWM_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MAJOR_VERSION))
#  error "AUTOSAR major version undefined or mismatched"
# endif
# if (!defined(RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION) ||                                        \
             (RBA_IOMCUPWM_AR_RELEASE_MINOR_VERSION != RBA_IOEXTL9959_AR_RELEASE_MINOR_VERSION))
#  error "AUTOSAR minor version undefined or mismatched"
# endif


typedef uint32 rba_IoExtL9959_ConfigType;

/*
**********************************************************************************************************************
* Constants
**********************************************************************************************************************
*/
# define  RBA_IOEXTL9959_START_SEC_CONST_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H
/*
**********************************************************************************************************************
* Extern declarations
**********************************************************************************************************************
*/
// Structure containing interface functions
extern const rba_IoSigHbr_DeviceInterface_tst   rba_IoExtL9959_HbrInterface_cst;

# if (RBA_IOEXTL9959_CFG_DIAG_API == STD_ON)
extern const rba_IoDiagHbr_DeviceInterface_tst  rba_IoExtL9959_DiagInterface_cst;
# endif

// Structure containing PVMT interface functions
# if (RBA_IOEXTL9959_CFG_PVMT_API == STD_ON)
extern const rba_IoSigPwr_PvmtInterface_tst     rba_IoExtL9959_PvmtInterface_cst;
# endif

# define  RBA_IOEXTL9959_STOP_SEC_CONST_UNSPECIFIED
# include RBA_IOEXTL9959_MEMMAP_H
/*
**********************************************************************************************************************
* Prototypes
**********************************************************************************************************************
*/
// Prototypes of processes
# define  RBA_IOEXTL9959_START_SEC_CODE_FAST
# include RBA_IOEXTL9959_MEMMAP_H
extern void rba_IoExtL9959_Proc_2ms(void);
# define RBA_IOEXTL9959_STOP_SEC_CODE_FAST
# include RBA_IOEXTL9959_MEMMAP_H

# define  RBA_IOEXTL9959_START_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H
extern void rba_IoExtL9959_Init(const rba_IoExtL9959_ConfigType* idPbConfig_pcst);
extern Std_ReturnType rba_IoExtL9959_MoInitCheck(const rba_IoExtL9959_ConfigType *idPbConfig_pcst);
extern void rba_IoExtL9959_Ini(void);
extern void rba_IoExtL9959_Proc_10ms(void);
extern Std_ReturnType rba_IoExtL9959_KeepAliveErrorIni(uint32 idxDev_u32, boolean* isAliveErr_pb);
extern Std_ReturnType rba_IoExtL9959_KeepAliveError(uint32 idxDev_u32, boolean* isAliveErr_pb);
# define  RBA_IOEXTL9959_STOP_SEC_CODE
# include RBA_IOEXTL9959_MEMMAP_H

# define  RBA_IOEXTL9959_START_SEC_CODE_SLOW
# include RBA_IOEXTL9959_MEMMAP_H
// Returns the version information of this module
# if (RBA_IOEXTL9959_CFG_VERSION_INFO_API == STD_ON)
extern void rba_IoExtL9959_GetVersionInfo(Std_VersionInfoType *VersionInfo_pst);
# endif
# define  RBA_IOEXTL9959_STOP_SEC_CODE_SLOW
# include RBA_IOEXTL9959_MEMMAP_H

# endif

#endif


