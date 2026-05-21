/*<BASDKey>
 **********************************************************************************************************************
 *
 * COPYRIGHT RESERVED, 2011 Robert Bosch GmbH. All rights reserved.
 * The reproduction, distribution and utilization of this document as well as the communication of its contents to
 * others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
 * All rights reserved in the event of the grant of a patent, utility model or design.
 *
 **********************************************************************************************************************
 * Administrative Information (automatically filled in)
 * $Domain____:BASD$
 * $Namespace_:\Comp\NvM$
 * $Class_____:C$
 * $Name______:NvM$
 * $Variant___:AR40.6.0.0$
 * $Revision__:0$
 **********************************************************************************************************************
</BASDKey>*/

// TRACE[NVM076] NvM module's main C file containing module-wide variables; the actual NvM code is in NvM_*.c

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/

#include "NvM.h"

#include "Rte_NvM.h"

#include "NvM_Prv.h"

/*
 **********************************************************************************************************************
 * Variables
 **********************************************************************************************************************
*/

// Common (i.e. not block-specific) states
#define NVM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "NvM_Cfg_MemMap.h"
NvM_Prv_MainStates_tst NvM_Prv_Main_st;
#define NVM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "NvM_Cfg_MemMap.h"


// TRACE[NVM134] Administrative block (as separate arrays for memory mapping, debugging, and struct packing reasons)
// RAM block states are located in saved zone
#define NVM_START_SEC_VAR_SAVED_ZONE_8
#include "NvM_Cfg_MemMap.h"
uint8 NvM_Prv_stBlock_rAwAM_au8[NVM_PRV_NR_BLOCKS];
#define NVM_STOP_SEC_VAR_SAVED_ZONE_8
#include "NvM_Cfg_MemMap.h"
// Other parts of administrative blocks are located in standard cleared RAM
#define NVM_START_SEC_VAR_CLEARED_16
#include "NvM_Cfg_MemMap.h"
uint16 NvM_Prv_stRequests_rAMwAM_au16[NVM_PRV_NR_BLOCKS];
#define NVM_STOP_SEC_VAR_CLEARED_16
#include "NvM_Cfg_MemMap.h"
#define NVM_START_SEC_VAR_CLEARED_8
#include "NvM_Cfg_MemMap.h"
NvM_RequestResultType NvM_Prv_stRequestResult_rAwAM_au8[NVM_PRV_NR_BLOCKS];
uint8 NvM_Prv_idxDataSet_rAMwA_au8[NVM_PRV_NR_BLOCKS]; // TRACE[NVM144] The dataset index stored separately
                                                 // TRACE[NVM160] The dataset index is not persisted anywhere
                                                 // TRACE[NVM134] The dataset index is located in RAM as part of the administrative data
#define NVM_STOP_SEC_VAR_CLEARED_8
#include "NvM_Cfg_MemMap.h"

// RAM mirror definition used in explicit synchronization
// TRACE[NVM512] No NvM mirror is allocated if no block uses explicit synchronization
// TRACE[NVM513] Only one mirror is allocated
#if (NVM_PRV_HAS_RAM_MIRROR == STD_ON)
# define NVM_START_SEC_VAR_CLEARED_8
# include "NvM_Cfg_MemMap.h"
uint8 NvM_Prv_RamMirror_au8[NVM_PRV_SIZE_RAM_MIRROR];
# define NVM_STOP_SEC_VAR_CLEARED_8
# include "NvM_Cfg_MemMap.h"
#endif

// Variable saving blocks' errors (usefull for debugging)
// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2811] public block specific production error array
// TRACE[BSW_SWS_AR4_0_R2_NVRAMManager_Ext-2812] public summary production errors' variable (index # 0)
#define NVM_START_SEC_VAR_CLEARED_8
#include "NvM_Cfg_MemMap.h"
uint8 NvM_Rb_stBlockErrors_au8[NVM_PRV_NR_BLOCKS];
#define NVM_STOP_SEC_VAR_CLEARED_8
#include "NvM_Cfg_MemMap.h"

// Variable used to check if saved zone is not lost after a reset
#if (NVM_RB_RAM_INIT_CHECK == NVM_RB_RAM_INIT_CHECK_QUICK)
# define NVM_START_SEC_VAR_SAVED_ZONE_32
# include "NvM_Cfg_MemMap.h"
uint32 NvM_Prv_SavedZoneMarker_u32;
# define NVM_STOP_SEC_VAR_SAVED_ZONE_32
# include "NvM_Cfg_MemMap.h"
#endif

// Dynamic configuration / Init at layoput change variables
#if (NVM_DYNAMIC_CONFIGURATION)
# define NVM_START_SEC_VAR_SAVED_ZONE_8
# include "NvM_Cfg_MemMap.h"
boolean                         NvM_Prv_isConfigIdChanged_rMwM_b;
# define NVM_STOP_SEC_VAR_SAVED_ZONE_8
# include "NvM_Cfg_MemMap.h"
#endif

#if (NVM_DYNAMIC_CONFIGURATION || NVM_RB_INIT_AT_LAYOUT_CHANGE)

# define NVM_START_SEC_VAR_SAVED_ZONE_16
# include "NvM_Cfg_MemMap.h"
uint16                          NvM_Prv_idConfigStored_rMwM_u16;            // RAM block of the config ID block
# define NVM_STOP_SEC_VAR_SAVED_ZONE_16
# include "NvM_Cfg_MemMap.h"

# define NVM_START_SEC_VAR_SAVED_ZONE_UNSPECIFIED
# include "NvM_Cfg_MemMap.h"
NvM_Prv_ConfigIdBlockWriteTime_ten   NvM_Prv_ConfigIdBlockWriteTime_en;
# define NVM_STOP_SEC_VAR_SAVED_ZONE_UNSPECIFIED
# include "NvM_Cfg_MemMap.h"

#endif

// Queues variables
// ----------------

// Queues head and tail indices
#define NVM_START_SEC_VAR_CLEARED_16
#include "NvM_Cfg_MemMap.h"
uint16 NvM_Prv_idxBlockStdQueueHead_rAwA_u16;
uint16 NvM_Prv_idxBlockStdQueueTail_rAMwM_u16;
#if (NVM_JOB_PRIORITIZATION)
uint16 NvM_Prv_idxBlockImmQueueHead_rAwA_u16;
uint16 NvM_Prv_idxBlockImmQueueTail_rAMwM_u16;
#endif
#define NVM_STOP_SEC_VAR_CLEARED_16
#include "NvM_Cfg_MemMap.h"

// Free queue entries variables
#define NVM_START_SEC_VAR_SAVED_ZONE_8
#include "NvM_Cfg_MemMap.h"
uint8 NvM_Prv_nrFreeStdQueueEntries_wAwM_u8;
uint8 NvM_Rb_minNrFreeStdQueueEntries_u8;
# if (NVM_JOB_PRIORITIZATION)
uint8 NvM_Prv_nrFreeImmQueueEntries_wAwM_u8;
uint8 NvM_Rb_minNrFreeImmQueueEntries_u8;
# endif
#define NVM_STOP_SEC_VAR_SAVED_ZONE_8
#include "NvM_Cfg_MemMap.h"


/*<BASDKey>
 **********************************************************************************************************************
 * $History__:$
 **********************************************************************************************************************
 </BASDKey>*/
