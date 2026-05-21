/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/*This header file should be included if locks from "rba_srv" module needs to be invoked */
#include "rba_BswSrv.h"

/*
 ***************************************************************************************************
 * Globals
 ***************************************************************************************************
 */
#define CANIF_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "canif_memmap.h"

rba_BswSrv_Lock_to CanIf_Lock_st;

#define CANIF_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "canif_memmap.h"
