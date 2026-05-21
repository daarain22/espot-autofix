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
#define CANNM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "cannm_memmap.h"

rba_BswSrv_Lock_to CanNm_Lock_st;

#define CANNM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "cannm_memmap.h"
