/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                           ROBERT BOSCH GMBH                           *
 *                               STUTTGART                               *
 *                                                                       *
 *               Alle Rechte vorbehalten - All rights reserved           *
 *                                                                       *
 *************************************************************************
 *
 *   __   __   ___  ___
 *  /_ / /  / /__  /    /__/
 * /__/ /__/ __ / /__  /  /
 *
 *
 *************************************************************************
 *     Administrative Information (automatically filled in by eASEE)     *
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

#ifndef RBA_IOSIGSTM_H
#define RBA_IOSIGSTM_H

// Module IDs
#define RBA_IOSIGSTM_VENDOR_ID   (6)
#define RBA_IOSIGSTM_MODULE_ID   (254)
#define RBA_IOSIGSTM_INSTANCE_ID (11)

// AUTOSAR versions
#define RBA_IOSIGSTM_AR_RELEASE_MAJOR_VERSION    (4)
#define RBA_IOSIGSTM_AR_RELEASE_MINOR_VERSION    (0)
#define RBA_IOSIGSTM_AR_RELEASE_REVISION_VERSION (2)

// Software versions
#define RBA_IOSIGSTM_SW_MAJOR_VERSION (6)
#define RBA_IOSIGSTM_SW_MINOR_VERSION (6)
#define RBA_IOSIGSTM_SW_PATCH_VERSION (0)

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) || \
    (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGSTM_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) || \
    (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGSTM_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigDio.h"
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGSTM_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION != RBA_IOSIGSTM_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#include "rba_IoSigStm_Cfg.h"
#include "rba_IoSigStm_Types.h"

#if (RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)
/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
*/
#include "rba_IoSigStm_PBcfg.h"

#define  RBA_IOSIGSTM_START_SEC_CODE
#include RBA_IOSIGSTM_CFG_MEMMAP_H

#if (RBA_IOSIGSTM_CFG_VERSION_INFO_API == STD_ON)
extern Std_ReturnType rba_IoSigStm_GetVersionInfo( Std_VersionInfoType *VersionInfo_pst );
#endif

extern void rba_IoSigStm_Init( const rba_IoSigStm_ConfigType *PbConfig_pcst );

#if (RBA_IOSIGSTM_SIGDIO_CFG_MODULE_ACTIVE == STD_ON)
extern Std_ReturnType rba_IoSigStm_SwitchOn( rba_IoSigStm_idSignal_tu16 idSignal_u16 );
extern Std_ReturnType rba_IoSigStm_SwitchOff( rba_IoSigStm_idSignal_tu16 idSignal_u16 );
extern Std_ReturnType rba_IoSigStm_GetPsState( rba_IoSigStm_idSignal_tu16 idSignal_u16,
                                  CONSTP2VAR( rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA ) stPsState_cpu8 );
extern Std_ReturnType rba_IoSigStm_GetStartSig(
                                  CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stStartSig_cpu8 );
extern Std_ReturnType rba_IoSigStm_GetStartLatch(
                                  CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stStartLatch_cpu8 );
extern Std_ReturnType rba_IoSigStm_SetStartLatch( rba_IoSigStm_tu8 stStartLatch_u8 );
extern Std_ReturnType rba_IoSigStm_GetHto(
                                  CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stHto_cpu8 );
extern Std_ReturnType rba_IoSigStm_SetHto( rba_IoSigStm_tu8 stHto_u8 );
extern Std_ReturnType rba_IoSigStm_GetKl15(
                                  CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stK15_cpu8 );
extern Std_ReturnType rba_IoSigStm_GetLock(
                                  CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stLock_cpu8 );
extern Std_ReturnType rba_IoSigStm_GetWda(
                                  CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stWda_cpu8 );
extern Std_ReturnType rba_IoSigStm_GetTholdStat(
                                  CONSTP2VAR(rba_IoSigStm_tu8, AUTOMATIC, RBA_IOSIGSTM_APPL_DATA) stTholdStat_cpu8 );
#endif

#define  RBA_IOSIGSTM_STOP_SEC_CODE
#include RBA_IOSIGSTM_CFG_MEMMAP_H

#endif //(RBA_IOSIGSTM_CFG_MODULE_ACTIVE == STD_ON)

#endif
