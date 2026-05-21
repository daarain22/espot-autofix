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
#define COM_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "com_memmap.h"

rba_BswSrv_Lock_to Com_Lock_st;

#define COM_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "com_memmap.h"
