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
#define PDUR_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "pdur_memmap.h"

rba_BswSrv_Lock_to PduR_Lock_st;

#define PDUR_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "pdur_memmap.h"
