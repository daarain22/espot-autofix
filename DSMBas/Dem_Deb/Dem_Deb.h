/* BASDKey_start */
/*<BASDKey>
**********************************************************************************************************************
*
* COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
* The reproduction, distribution and utilization of this document as well as the communication of its contents to
* others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
* All rights reserved in the event of the grant of a patent, utility model or design.
*
**********************************************************************************************************************/
/* BASDKey_end */
/* Administrative Information (automatically filled in)
* $Domain____:BASD$
* $Namespace_:\Comp\Dem$
* $Class_____:H$
* $Name______:Dem_Deb$
* $Variant___:AR40.8.0.0$
* $Revision__:7$
**********************************************************************************************************************
</BASDKey>*/


#ifndef DEM_DEB_H
#define DEM_DEB_H

#include "Dem_Types.h"
#include "Dem_Cfg_Deb.h"

#include "dem_deb_ddrc_share.h"
#include "dem_deb_ddrc_declare.h"
#include "dem_deb_ddrc_envtstub.h"


typedef Std_ReturnType(*Dem_GetFaultDetectionCounterOfIntDebMonitors)(sint8 * faultDetCtr);

typedef struct
{
  /* Pointer to DemCallBackGetFaultDetectionCounter Function */
	Dem_GetFaultDetectionCounterOfIntDebMonitors funcPointer_GetFDC;
}Dem_DebounceMonitorInternal;


Std_ReturnType Dem_DebGetDebounceCounter4Calculation (Dem_EventIdType EventId, sint16 *debounceCounter);
sint8 Dem_DebCalculateFaultDetectionCounter(Dem_EventIdType EventId, sint16 debounceCounter);


#if (0) // APIs do not work at DGS
DEM_INLINE Dem_DebouncedActionType Dem_DebCallFilter (Dem_EventIdType EventId, Dem_EventStatusType* status)
{
	Dem_DebFilter funcPoint;
	const void* paramSet;

	if (Dem_EvtGetDebounceMethodIndex(EventId) == 0)
	{
		DEM_ASSERT (*status != DEM_EVENT_STATUS_PREPASSED, DEM_DET_APIID_DEBCALLFILTER, 0);
		DEM_ASSERT (*status != DEM_EVENT_STATUS_PREFAILED, DEM_DET_APIID_DEBCALLFILTER, 1);
		return DEM_DEBACTION_NOOP;
	}

	funcPoint = Dem_Cfg_DebClasses[Dem_EvtGetDebounceMethodIndex(EventId)].funcPointer_Filter;
	paramSet = Dem_Cfg_DebClasses[Dem_EvtGetDebounceMethodIndex(EventId)].paramSet;
	DEM_ASSERT (Dem_EvtGetDebounceParamSetIndex(EventId) < Dem_Cfg_DebClasses[Dem_EvtGetDebounceMethodIndex(EventId)].paramCount, DEM_DET_APIID_DEBCALLFILTER, 2);
	return (*funcPoint) (EventId, status, paramSet, Dem_EvtGetDebounceParamSetIndex(EventId));
}
#endif


DEM_INLINE void Dem_DebHandleDebounceAction(Dem_EventIdType EventId, Dem_DebouncedActionType debAction, Dem_EventStatusType EventStatus, Dem_DebugDataType debug0 ,Dem_DebugDataType debug1)
{

   DEM_ENTERLOCK_MON_BEFORE_INIT();
   
   #if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
	if (debAction & DEM_DEBACTION_SETROBUSTNESS)
	{
		if(!Dem_EvtGetFDCThresholdReached(EventId))
		{

			Dem_EvtSetFDCThresholdReached(EventId,1);

			if(((EventStatus == DEM_EVENT_STATUS_PREFAILED) && (EventStatus != DEM_EVENT_STATUS_FAILED)) ||
			#if(DEM_CFG_DEBMONINTERNAL == DEM_CFG_DEBMONINTERNAL_ON)
								(EventStatus == DEM_EVENT_STATUS_FDC_THRESHOLD_REACHED)
			#endif
						)
			{
			Dem_EvBuffInsert(C_EVENTTYPE_UNROBUST, EventId DEM_DEBUGDATA_PARAM(debug0, debug1));
			}
		}

	}


	else
	{
		if (debAction & DEM_DEBACTION_RESETROBUSTNESS)
		{
			Dem_EvtSetFDCThresholdReached(EventId,0);
		}
	}
#else
	DEM_UNUSED_PARAM(EventStatus);
	DEM_UNUSED_PARAM(debug0);
	DEM_UNUSED_PARAM(debug1);
#endif

   if (debAction & DEM_DEBACTION_SETSUSPICIOUS)
   {
      Dem_EvtSetSuspicionLevel(EventId,1);
   }
   else
   {
      if (debAction & DEM_DEBACTION_RESETSUSPICIOUS)
      {
         Dem_EvtSetSuspicionLevel(EventId,0);
      }
   }
   
   DEM_EXITLOCK_MON_BEFORE_INIT();

#if(DEM_CFG_DISTURBANCE_MEMORY == DEM_CFG_DISTURBANCE_MEMORY_ON)
   if (debAction & DEM_DEBACTION_INC_DISTURBANCECTR)
   {
	   /* increment the disturbance ctr of the event in disturbance memory */
	    if(Dem_EvtIsEventStoredInDistMem(EventId))
	    {
	    	Dem_DistMemReportPassed(EventId);
	    }
   }
#endif


}

#define DEM_START_SEC_ROM_CODE
#include "Dem_Cfg_MemMap.h"
/**
 * @ingroup DEM_H
 *
 * AR4.1.1: Stops the debounce counter
 * <b>Note:</b>\n
 * @param[in]  EventId  Identification of an event by assigned EventId.
 * @param[in]  DebounceResetStatus  This parameter specifies what to to with the debounce counter.
 * Timebased filter may be stopped using FREEZE. In case of using RESET, the counter will be reset additionally.
 * The TestFailed flag is not changed with calling this interface.

 * @return       Always returns E_OK
 */
Std_ReturnType Dem_ResetEventDebounceStatus (Dem_EventIdType EventId, Dem_DebounceResetStatusType DebounceResetStatus);

/**
 * @ingroup DEM_EXT_H
 *
 * Interface to manipulate the dem-internal debouncing
 *
 * @param [in] EventId the identifier of the calling event
 * @param [in] DebugData0 free defineable debug data
 * @param [in] DebugData1 free defineable debug data
 * @param [in] manipulationValue The parameter specifies the value which is to be added to the current debounce level
 *
 * @return  E_OK = Operation was successful
 */

Std_ReturnType Dem_ManipulateEventDebounceStatus (Dem_EventIdType EventId, Dem_DebugDataType debug0, Dem_DebugDataType debug1, sint16 manipulationValue);

void Dem_DebMainFunction(void);


void Dem_DebSwitchToAlternativeParameters(void);
#define DEM_STOP_SEC_ROM_CODE
#include "Dem_Cfg_MemMap.h"

#endif

/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.8.0.0; 7     22.07.2014 SAL2COB
*   CSCRM00635981
* 
* AR40.8.0.0; 6     18.07.2014 UDKOEGEL
*   CSCRM00533942
* 
* AR40.8.0.0; 5     17.07.2014 SAL2COB
*   CSCRM00501728
* 
* AR40.8.0.0; 4     16.07.2014 BRM2COB
*   CSCRM00688243
* 
* AR40.8.0.0; 3     15.05.2014 VSA2COB
*   CSCRM00662943
* 
* AR40.8.0.0; 2     21.03.2014 VSA2COB
*   CSCRM00619537
* 
* AR40.8.0.0; 1     10.03.2014 VSA2COB
*   CSCRM00619537_ComassoChanges
* 
* AR40.8.0.0; 0     20.02.2014 CLH2SI
*   CSCRM00594825
* 
* AR40.7.0.0; 4     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 3     20.11.2013 CLH2SI
*   CSCRM00575143
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
