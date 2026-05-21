/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/

#ifndef _DSM2AUTOSAR_DEM_PRIV_H
#define _DSM2AUTOSAR_DEM_PRIV_H

/*
 ***************************************************************************************************
 * Variable prototypes
 ***************************************************************************************************
 */
/* Extern declarations to allow INCA visibility */
#define DEM_START_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"
extern Dem_DTCStatusMaskType          Dem_DTCFltStatusMask;
extern Dem_DTCKindType                Dem_DTCFltKind;
extern Dem_DTCFormatType              Dem_DTCFltFormat;
extern Dem_DTCOriginType              Dem_DTCFltOrigin;
extern Dem_FilterWithSeverityType     Dem_DTCFltWithSeverity;
extern Dem_DTCSeverityType            Dem_DTCFltSeverity;
extern Dem_FilterForFDCType           Dem_DTCFltForFDC;
extern Dem_DTCFormatType              Dem_DTCFltRecFormat;

/* status of Dem_SetDTCFilter request, external linkage to allow INCA visibility */
extern uint8                          Dem_DTCFltSt;
#define DEM_STOP_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"

#define DEM_START_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"
/* loop variable for asynchronous filter processing */
extern uint16                         Dem_DTCFltProcIdx;

/* Number of DTCs found to current Dem_SetDTCFilter() request */
extern uint16                         Dem_DTCFltProcCnt;

/* loop variable to output filter result */
extern uint16                         Dem_DTCFltRsltIdx;      /* DTCFilter                      */

extern uint16                         Dem_DTCFltRecRsltIdx;   /* DTCFilterForRecords            */
#define DEM_STOP_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"

#define DEM_START_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"

extern boolean                        Dem_PTOSt;              /* current PTO state              */
#define DEM_STOP_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"

#define DEM_START_SEC_VAR_CLEARED_32
#include "Dem_MemMap.h"
extern uint32                         Dem_stEnaCond;          /* enable condition status        */
#define DEM_STOP_SEC_VAR_CLEARED_32
#include "Dem_MemMap.h"

#define DEM_START_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"
extern uint8                Dem_stInit;                       /* Initialization state of Dem     */
#define DEM_STOP_SEC_VAR_CLEARED_8
#include "Dem_MemMap.h"

#define DEM_START_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"
extern uint16               Dem_BswErrorBufferWriteIndex;     /* Write index for pre init buffer */
extern uint16               Dem_BswErrorBufferWriteCounter;   /* Write access counter            */
#define DEM_STOP_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"

#define DEM_START_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"
extern Dem_EventIdType      Dem_BswErrorBufferId[];           /* Error buffer                    */
extern Dem_EventStatusType  Dem_BswErrorBufferStatus[];       /* Type buffer                     */
#define DEM_STOP_SEC_VAR_CLEARED_16
#include "Dem_MemMap.h"

#endif /* _DSM2AUTOSAR_DEM_PRIV_H */

