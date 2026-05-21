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
* $Class_____:C$
* $Name______:Dem_DebArTime$
* $Variant___:AR40.8.0.0$
* $Revision__:2$
**********************************************************************************************************************
</BASDKey>*/

#include "Dem_DebArTime.h"
#include "Dem_Deb.h"


#define DEM_START_SEC_ROM_CODE
#include "Dem_Cfg_MemMap.h"

void Dem_DebArTime_GetLimits(const void* paramSet,
        uint16 paramIndex,
        sint16_least* MinThreshold,
        sint16_least* MaxThreshold)
{
	*MinThreshold = ((const Dem_DebArTime_ParamSet*) paramSet)[paramIndex].TimePassedThreshold;
	*MaxThreshold = ((const Dem_DebArTime_ParamSet*) paramSet)[paramIndex].TimeFailedThreshold;
}

#if (DEM_CFG_DEBARTIMEBASE == DEM_CFG_DEBARTIMEBASE_ON)

#define DEMDEB_START_SEC_TRYANDROLLBACK
#include "dem_deb_ddrc_tryandrollback.h"
uint8_least Dem_DebArTime_Filter(Dem_EventIdType EventId,
        Dem_EventStatusType* status,
        const void* paramSet,
        uint16 paramIndex,
        sint16 *ctLocDebLvl,
        Dem_EventStatusType *stLocLstRprtEve)
{
	uint8_least debAction = DEM_DEBACTION_NOOP;
	sint16_least TimePassedThreshold, TimeFailedThreshold;

#if (DEM_CFG_DISTURBANCE_MEMORY == DEM_CFG_DISTURBANCE_MEMORY_ON)
	if ((*status == DEM_EVENT_STATUS_PASSED) || (*status == DEM_EVENT_STATUS_PREPASSED))
	{
		if (   (Dem_EvtGetDebounceLevel(EventId) < ((const Dem_DebArTime_ParamSet*) paramSet)[paramIndex].TimeFailedThreshold)
				&& (Dem_EvtGetLastReportedEvent(EventId) == DEM_EVENT_STATUS_PREFAILED))
		{
			debAction |= DEM_DEBACTION_INC_DISTURBANCECTR;
		}
	}
#endif

	Dem_EvtSetLastReportedEvent (EventId, *status);

   /* MISRA RULE 16.7 VIOLATION: A pointer parameter in a function prototype should be declared as pointer to const if the pointer is not used to modify the addressed object */
   *status = *status;

#if 0
=> REMOVED setting debouncelevel to ensure that the cyclic task checks the debouncelevel once again and probably sets the eventstatus once again
		(Background: concurrent tasks for reporting eventstatus and Dem_Mainfunction)
#endif



   if ((*status == DEM_EVENT_STATUS_PASSED) || (*status == DEM_EVENT_STATUS_FAILED))
   {
	   DEM_ENTERLOCK_MON_BEFORE_INIT();
	   /* Could not be removed from event-based function as a FAILED report could be not correctly considered, if another report
	    * is following before the mainfunction runs.
	    */

	   switch (*status)
	   {

	   case DEM_EVENT_STATUS_PASSED:
	   {
		   TimePassedThreshold = ((const Dem_DebArTime_ParamSet*) paramSet)[paramIndex].TimePassedThreshold;
		   Dem_EvtSetDebounceLevel (EventId, (sint16) TimePassedThreshold);
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
		   if(! Dem_EvtGetTestFailed(EventId) || (Dem_EvtIsRecoverable(EventId)))
		   {
			   debAction |= DEM_DEBACTION_RESETROBUSTNESS;
		   }
#endif
		   break;
	   }

	   case DEM_EVENT_STATUS_FAILED:
	   {
		   TimeFailedThreshold = ((const Dem_DebArTime_ParamSet*) paramSet)[paramIndex].TimeFailedThreshold;
		   Dem_EvtSetDebounceLevel (EventId, (sint16) TimeFailedThreshold);
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
			debAction |= DEM_DEBACTION_SETROBUSTNESS;
#endif
		   break;
	   }
	   default:
	   {
		   break;
	   }
	   }
	   DEM_EXITLOCK_MON_BEFORE_INIT();
	}


	return debAction;
}

void Dem_DebArTime_Cyclic(Dem_EventIdType EventId, const void* paramSet, uint16 paramIndex, sint16 *ctLocDebLvl, Dem_EventStatusType *stLocLstRprtEve)
{
	sint16_least TimePassedThreshold, TimeFailedThreshold, FDCThreshold;
	Dem_EventStatusType status2report = DEM_EVENT_STATUS_INVALIDREPORT;
	uint8_least debAction = DEM_DEBACTION_NOOP;
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
	FDCThreshold = ((const Dem_DebArTime_ParamSet*) paramSet)[paramIndex].FDCThreshold;
#endif

	DEM_ENTERLOCK_MON();

	if (!Dem_EvtAllEnableConditionsFulfilled(EventId)|| !Dem_IsEventEnabledByDtcSetting(EventId))
	{
		if(Dem_IsEvtDebBehaviorReset(EventId))
		{
			Dem_EvtSetDebounceLevel(EventId, 0);
		}
		Dem_EvtSetLastReportedEvent(EventId, DEM_EVENT_STATUS_INVALIDREPORT);
	}

	if (Dem_EvtIsResetFailureFilterRequested(EventId))
	{
		Dem_EvtSetDebounceLevel (EventId, 0);
		Dem_EvtRequestResetFailureFilter(EventId, FALSE);
	}

	switch (Dem_EvtGetLastReportedEvent (EventId))
	{
		case DEM_EVENT_STATUS_PREPASSED:
		{
			TimePassedThreshold = ((const Dem_DebArTime_ParamSet*) paramSet)[paramIndex].TimePassedThreshold;
			/* if (Dem_EvtGetDebounceLevel (EventId) == TimePassedThreshold)
			{
				// return; INT-LOCK
			} => check not necessary, because it is the else-case of the next statement which also returns directly */

			if (Dem_EvtGetDebounceLevel (EventId) > TimePassedThreshold)
			{
				if (Dem_EvtGetDebounceLevel (EventId) > 0)
				{
					Dem_EvtSetDebounceLevel (EventId, 0);
				}
				Dem_EvtDecDebounceLevel (EventId);


				if (Dem_EvtGetDebounceLevel (EventId) == TimePassedThreshold)
				{
					status2report = DEM_EVENT_STATUS_PASSED;
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
					if((Dem_EvtIsRecoverable(EventId)))
					{
						debAction |= DEM_DEBACTION_RESETROBUSTNESS;
					}
#endif
				}
			}
			else
			{
				if (!Dem_EvtIsTestCompleteTOC(EventId))
				{
					status2report = DEM_EVENT_STATUS_PASSED;
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
					if((Dem_EvtIsRecoverable(EventId)))
					{
						debAction |= DEM_DEBACTION_RESETROBUSTNESS;
					}
#endif
				}
			}
			break;
		}

		case DEM_EVENT_STATUS_PREFAILED:
		{
			TimeFailedThreshold = ((const Dem_DebArTime_ParamSet*) paramSet)[paramIndex].TimeFailedThreshold;
			/* if (Dem_EvtGetDebounceLevel (EventId) == TimeFailedThreshold)
			{
				// return; INT-LOCK
			} => check not necessary, because it is the else-case of the next statement which also returns directly */

			if (Dem_EvtGetDebounceLevel (EventId) < TimeFailedThreshold)
			{
				if (Dem_EvtGetDebounceLevel (EventId) < 0)
				{
					Dem_EvtSetDebounceLevel (EventId, 0);
				}
				Dem_EvtIncDebounceLevel (EventId);
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
				if ( Dem_EvtGetDebounceLevel (EventId) >= FDCThreshold)
				{
					debAction |= DEM_DEBACTION_SETROBUSTNESS;
					status2report = DEM_EVENT_STATUS_PREFAILED;
				}
#endif
				if (Dem_EvtGetDebounceLevel (EventId) == TimeFailedThreshold)
				{
					status2report = DEM_EVENT_STATUS_FAILED;
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
					debAction |= DEM_DEBACTION_SETROBUSTNESS;
#endif
				}
			}

			else
			{
				if (!Dem_EvtGetTestFailed(EventId))
				{
					status2report = DEM_EVENT_STATUS_FAILED;
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
					debAction |= DEM_DEBACTION_SETROBUSTNESS;
#endif
				}
			}

			break;
		}

		case DEM_EVENT_STATUS_PASSED:
		{
			/* setEventStatus is handled in Dem_DebArTime_Filter */
			TimePassedThreshold = ((const Dem_DebArTime_ParamSet*) paramSet)[paramIndex].TimePassedThreshold;
/* FC_VariationPoint_START */
/* TODO: rework to reduce runtime			if (Dem_EvtGetDebounceLevel(EventId) > TimePassedThreshold) */
/* FC_VariationPoint_END */
			{

				Dem_EvtSetDebounceLevel (EventId, (sint16) TimePassedThreshold);

				if (Dem_EvtGetTestFailed(EventId))
				{
					status2report = DEM_EVENT_STATUS_PASSED;
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
		if(Dem_EvtIsRecoverable(EventId))
		{
		debAction |= DEM_DEBACTION_RESETROBUSTNESS;
		}
#endif
				}
				else
				{ 
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
					if(Dem_EvtIsRecoverable(EventId))
					{
						debAction |= DEM_DEBACTION_RESETROBUSTNESS;
					}
#endif
				}
			}
			break;
		}

		case DEM_EVENT_STATUS_FAILED:
		{
			/* setEventStatus is handled in Dem_DebArTime_Filter */
			TimeFailedThreshold = ((const Dem_DebArTime_ParamSet*) paramSet)[paramIndex].TimeFailedThreshold;
/* FC_VariationPoint_START */
/* TODO: rework to reduce runtime			if (Dem_EvtGetDebounceLevel(EventId) < TimeFailedThreshold) */
/* FC_VariationPoint_END */
			{
				Dem_EvtSetDebounceLevel (EventId, (sint16) TimeFailedThreshold);
				if (!Dem_EvtGetTestFailed(EventId))
				{
					status2report = DEM_EVENT_STATUS_FAILED;
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
			debAction |= DEM_DEBACTION_SETROBUSTNESS;
#endif
				}
			}
			break;
		}
		default:
		{
			break;
		}
	}

	Dem_DebHandleDebounceAction(EventId, debAction, status2report, 0,0);
	DEM_EXITLOCK_MON();

	#if(DEM_CFG_DISTURBANCE_MEMORY == DEM_CFG_DISTURBANCE_MEMORY_ON)
	if (Dem_DistMemIsReportFailedNecessary(EventId, status2report))
	{
		Dem_DistMemReportFailed(EventId
								DEM_DEBUGDATA_PARAM(0 ,0));
	}
	#endif

	if ((status2report == DEM_EVENT_STATUS_PASSED) || (status2report == DEM_EVENT_STATUS_FAILED))
	{
		Dem_EvtProcessPassedAndFailed(EventId, status2report
							   DEM_DEBUGDATA_PARAM(0 ,0));
	}

}
#define DEMDEB_STOP_SEC_TRYANDROLLBACK
#include "dem_deb_ddrc_tryandrollback.h"
#endif
#define DEM_STOP_SEC_ROM_CODE
#include "Dem_Cfg_MemMap.h"


/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.8.0.0; 2     17.07.2014 SAL2COB
*   CSCRM00501728
* 
* AR40.8.0.0; 1     18.04.2014 BPE4COB
*   CSCRM00474372
* 
* AR40.8.0.0; 0     11.03.2014 VSA2COB
*   CSCRM00619537_Comassochanges
* 
* AR40.7.0.0; 4     21.11.2013 AMN2KOR
*   CSCRM00591723
* 
* AR40.7.0.0; 3     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 2     20.11.2013 CLH2SI
*   CSCRM00575143
* 
* AR40.7.0.0; 1     18.11.2013 BPE4COB
*   CSCRM00560880: [Dem] Provided Memmap header
* 
* AR40.7.0.0; 0     08.08.2013 CLH2SI
*   CSCRM00532300
* 
* AR40.6.0.0; 0     23.05.2013 CRA1COB
*   CSCRM00467195
* 
* AR40.5.0.0; 5     17.04.2013 GJ83ABT
*   CSCRM00517299
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
