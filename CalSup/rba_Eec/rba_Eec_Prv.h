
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

#ifndef RBA_EEC_PRV_H
#define RBA_EEC_PRV_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              rba_Eec_Prv.h: calibration software - interface headerfile
 *
 * \scope           API
 ***************************************************************************************************
 */

/*
 *********************************************************************
 * Defines
 *********************************************************************
 */

#define RBA_EEC_LOG

/* validate shutdown check configuration */
#ifndef RBA_EEC_CFG_SHUTDOWN_CHECK
#  define RBA_EEC_CFG_SHUTDOWN_CHECK 1
#endif
#if (RBA_EEC_CFG_SHUTDOWN_CHECK == 0) && (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1) && !defined(RBA_EEC_CFG_SHUTDOWN_CHECK_IGNORE_JDP_ERRATA_7365)
#  error "Shutdown check is required for JDP architekture because of errata e7365: PRAM: Reset may change RAM content"
#endif

/* values for stEdRam_u32 and rba_Eec_stEdRam_vu8. Order of values is significant. */
#define RBA_EEC_ST_EDRAM_AVAILABLE          0u  /* EDRAM available                        */
#define RBA_EEC_ST_EDRAM_CLEARED            1u  /* EDRAM cleared                          */
#define RBA_EEC_ST_EDRAM_INIT_ONCE          2u  /* EDRAM available, force initialisation  */
#define RBA_EEC_ST_EDRAM_IGNORE_ONCE        3u  /* ignore EDRAM until next reset          */
#define RBA_EEC_ST_EDRAM_IGNORE_PERMANENT   4u  /* permanently ignore EDRAM               */

#if (MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1)
#  define RBA_EEC_DATA_SYNC                 RBA_BSWSRV_IFX_DSYNC
#  define RBA_EEC_EDRAM_TILE_SIZE           0x10000uL
#  define RBA_EEC_EDRAM_FAST_CHECK_START    ((RBA_MEMLAY_EDRAM_END + 1u) - RBA_EEC_EDRAM_TILE_SIZE)

#elif (MCU_RB_MACHINE_FAM == MCU_RB_JDP_UC1)
#  define RBA_EEC_DATA_SYNC                 RBA_BSWSRV_JDP_MSYNC
#  define RBA_EEC_EDRAM_FAST_CHECK_START    ((RBA_MEMLAY_EDRAM_END + 1u) - 0x4000u)
#else
#  error "Machine family not supported"
#endif

#define RBA_EEC_RAM_DETECT_PATTERN    0xAF1881FAuL

/*
 *********************************************************************
 * Type definition
 *********************************************************************
 */


/*
 ***************************************************************************************************
 * Linker Symbol import
 ***************************************************************************************************
 */

#define RBA_EEC_START_SEC_LABEL_ONLY
#include "rba_Eec_MemMap.h"
extern uint8 __EDRAM_CLEAR_START[];
extern uint8 __EDRAM_CLEAR_SIZE[];
            
extern uint8 __EDRAM_FIXCAL_START[];
extern uint8 __EDRAM_FIXCAL_SIZE[];

/* Memory is cleared on poweron reset by rba_Eec_FirstInit() */
extern uint8 __EDRAM_PROTECTED_START[];
extern uint8 __EDRAM_PROTECTED_SIZE[];

/* Memory is cleared on ED power fail by rba_Eec_FirstInit() */
extern uint8 __EDRAM_STANDBY_START[];
extern uint8 __EDRAM_STANDBY_SIZE[];
            
extern uint8 __EDRAM_ETKS_START[];
extern uint8 __EDRAM_ETKS_SIZE[];
            
extern uint8 __EDRAM_OLDA_START[];
extern uint8 __EDRAM_OLDA_SIZE[];
#define RBA_EEC_STOP_SEC_LABEL_ONLY
#include "rba_Eec_MemMap.h"

/*
 *********************************************************************
 * Variables
 *********************************************************************
 */

#ifdef RBA_MEMLAY_EDRAM_START
#  define RBA_EEC_START_SEC_VAR_CLEARED_32
#  include "rba_Eec_MemMap.h"
#  ifdef RBA_EEC_LOG
extern uint32 rba_Eec_tiCheck_u32;
extern uint32 rba_Eec_tiInit_u32;
#  endif
#  define RBA_EEC_STOP_SEC_VAR_CLEARED_32
#  include "rba_Eec_MemMap.h"

#  define RBA_EEC_START_SEC_PROTRAM_8
#  include "rba_Eec_MemMap.h"
extern volatile uint8 rba_Eec_stProtRamValid_vu8;
#  define RBA_EEC_STOP_SEC_PROTRAM_8
#  include "rba_Eec_MemMap.h"

#  define RBA_EEC_START_SEC_VAR_PORST_CLEARED_8
#  include "rba_Eec_MemMap.h"
extern volatile uint8 rba_Eec_stEdRam_vu8;
#  if RBA_EEC_CFG_SHUTDOWN_CHECK
extern volatile uint8 rba_Eec_stPorstRamValid_vu8;
#  endif
#  define RBA_EEC_STOP_SEC_VAR_PORST_CLEARED_8
#  include "rba_Eec_MemMap.h"

#  define RBA_EEC_START_SEC_VAR_PORST_CLEARED_32
#  include "rba_Eec_MemMap.h"
#  ifdef RBA_EEC_LOG
extern uint32 rba_Eec_ctBootPorst_u32;
extern uint32 rba_Eec_ctFailPorst_u32;
#  endif
#  define RBA_EEC_STOP_SEC_VAR_PORST_CLEARED_32
#  include "rba_Eec_MemMap.h"

#  define RBA_EEC_START_SEC_EDRAM_CLEAR
#  include "rba_Eec_MemMap.h"
extern volatile uint32 rba_Eec_EdRamCheck_vu32;
#  if RBA_EEC_CFG_SHUTDOWN_CHECK
extern volatile uint32 rba_Eec_EdRamShutdownDone_vau32[4]; /* variable is cleared at boot after evaluation */
#  endif
#  define RBA_EEC_STOP_SEC_EDRAM_CLEAR
#  include "rba_Eec_MemMap.h"

#  define RBA_EEC_START_SEC_EDRAM_POWERFAIL
#  include "rba_Eec_MemMap.h"
extern uint32 rba_Eec_adAllocatedCalRamStart_u32;
extern uint32 rba_Eec_adClearedCalRamStart_u32;
extern rba_MemLay_uint64_t rba_Eec_CompRefEdram_u64;
#  ifdef RBA_EEC_LOG
extern uint32 rba_Eec_ctBootEdRam_u32;
#  endif
#  define RBA_EEC_STOP_SEC_EDRAM_POWERFAIL
#  include "rba_Eec_MemMap.h"

/* endif RBA_MEMLAY_EDRAM_START */
#endif

/*
 *********************************************************************
 * Prototypes
 *********************************************************************
 */

#define RBA_EEC_START_SEC_CODE
#include "rba_Eec_MemMap.h"
uint32 rba_Eec_CheckPowerfail(uint32 adStart_u32);
#define RBA_EEC_STOP_SEC_CODE
#include "rba_Eec_MemMap.h"

/* end #ifndef RBA_EEC_PRV_H */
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
