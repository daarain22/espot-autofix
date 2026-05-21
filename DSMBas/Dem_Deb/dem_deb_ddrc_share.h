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

#ifndef _DEM_DEB_DDRC_SHARE_H
#define _DEM_DEB_DDRC_SHARE_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              Dem_Deb shared declarations with DDRC module
 *
 * \scope           INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "dem_types_share.h"
#include "dem_deb_ddrc_envtstub_share.h"
#include "dem_cfg_deb.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define  DEM_DEB_DEBLEVEL_MAXTHRESHOLD   (127)
#define  DEM_DEB_DEBLEVEL_MINTHRESHOLD   (-128)

typedef uint8_least (*Dem_DebFilter) (Dem_EventIdType EventId, Dem_EventStatusType* status, const void* paramSet, uint16 paramIndex, sint16 *ctLocDebLvl, Dem_EventStatusType *stLocLstRprtEve);
typedef void        (*Dem_DebGetLimits) (const void* paramSet, uint16 paramIndex, sint16_least* MinThreshold, sint16_least* MaxThreshold);
typedef void (*Dem_DebCyclic) (Dem_EventIdType EventId, const void* paramSet, uint16 paramIndex, sint16 *ctLocDebLvl, Dem_EventStatusType *stLocLstRprtEve);

typedef struct
{
   Dem_DebGetLimits funcPointer_GetLimits;
   Dem_DebCyclic funcPointer_Cyclic;
   const void* paramSet;
   uint16 paramCount;
   Dem_DebFilter funcPointer_Filter;
} Dem_DebClass;

#define DEM_START_SEC_ROM_CONST
#include "Dem_Cfg_MemMap.h"
extern const Dem_DebClass Dem_Cfg_DebClasses[DEM_CFG_DEB_NUMBEROFCLASSES];
#define DEM_STOP_SEC_ROM_CONST
#include "Dem_Cfg_MemMap.h"

Std_ReturnType Dem_ResetEventDebounceStatusInt (Dem_EventIdType EventId, Dem_DebounceResetStatusType DebounceResetStatus, sint16 *ctLocDebLvl, Dem_EventStatusType *stLocLstRprtEve);

#endif /* _DEM_DEB_DDRC_SHARE_H */
