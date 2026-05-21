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

#ifndef _DSM2AUTOSAR_DEM_DCM_CONF_H
#define _DSM2AUTOSAR_DEM_DCM_CONF_H

/**
 ***************************************************************************************************
 * \moduledescription
 *             Dem - Configuration header for the Dem adapter within DSM2AUTOSAR (currently contains
 *             only the configuration part relevant for interface to Dcm but not to other modules)
 *
 * \scope      INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* supported DTCOriginTypes in bit coding */
#define DEM_ORIGIN_PRIMARY                      (0x01)
#define DEM_ORIGIN_SECONDARY                    (0x02)
#define DEM_ORIGIN_MIRROR                       (0x04)
#define DEM_ORIGIN_PERMANENT                    (0x08)

/* processing speed for asynchronous DTC filtering */
#define DEM_DTCFLT_PROC_DTCS_PER_CYCLE          (32)
#define DEM_DTCFLT_PROC_ENTRIES_PER_CYCLE       (8)

#define DEM_DTC_STATUS_AVAILABILITY_MSK         (0xFF)

#define DEM_DTC_TRANSLATION_USED                (DEM_DTC_TRANSLATION_ISO15031_6)

#define DEM_ENV_CONFIG_DGS                      (0x01)
#define DEM_ENV_CONFIG_CC_FMHOBD                (0x02)
#define DEM_ENV_CONFIG                          (DEM_ENV_CONFIG_DGS)


/* valid range of EventId 1..(DSM_ctCfgDFCMax-1) */
#define INVALID_EVENT                           (0u)
#define FIRST_VALID_EVENT                       (1u)
#define LAST_INVALID_EVENT                      (DSM_ctCfgDFCMax)

/*
 ***************************************************************************************************
 * Function prototypes
 ***************************************************************************************************
 */

#define DEM_START_SEC_CODE
#include "Dem_MemMap.h"
uint getEventOfDTC (uint32 dtc, uint8 DTCFormat);

uint getDFESEntryOfDTC (uint32 dtc, uint8 DTCOriginMsk, uint8 StrtIdx, uint8 DTCFormat);

uint getEntryIdxOfDTC (uint32 dtc, uint8 DTCOriginMsk, uint8 StrtIdx, uint8 DTCFormat);

uint32 getDTCOfEvent (uint event, uint8 DTCFormat);

uint getDTCGroupMskOfEvent (uint event);

uint8 getDTCStatusOfEvent (uint event);

uint8 getDTCSeverityOfEvent (uint event);

uint8 getDTCFuncUnitOfEvent (uint event);

void setDTCFilterMark (uint event);

void setVisOfDTCSecFCM ( DFES_VisType* ptVis );

bool IsEntrySecFCM (uint idxEntry);

bool IsEventSecFCM (uint event);

bool IsEntryActive (uint idxEntry);

bool IsEventDOBD (uint event);

bool getDTCFilterMark (uint event);

void Dem_Filter(DFES_VisType *ptVis);

bool isDTCfiltered(uint16 event);

void clrAllDTCFilterMarks (void);

void Dem_Clear(void);

uint getDebMode(uint numDfc);

DSM_DFCType numEvent2DfcType(uint numEvent);

#define DEM_STOP_SEC_CODE
#include "Dem_MemMap.h"

#endif /* _DSM2AUTOSAR_DEM_DCM_CONF_H */

