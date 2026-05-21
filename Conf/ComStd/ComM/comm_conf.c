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
#define COMM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "comm_cfg_memmap.h"

rba_BswSrv_Lock_to ComM_Lock_st;

#define COMM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "comm_cfg_memmap.h"
