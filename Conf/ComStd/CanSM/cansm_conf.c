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
#define CANSM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "cansm_memmap.h"

rba_BswSrv_Lock_to CanSM_Lock_st;

#define CANSM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "cansm_memmap.h"
