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
* $Name______:Dem_DebCtrBaseClass$
* $Variant___:AR40.8.0.0$
* $Revision__:4$
**********************************************************************************************************************
</BASDKey>*/


#include "Dem_DebCtrBaseClass.h"
#include "Dem_DebArCounter.h"
#include "Dem_Deb.h"


#if(DEM_CFG_DEBCOUNTERBASECLASS == DEM_CFG_DEBCOUNTERBASECLASS_ON || DEM_CFG_DEBARCOUNTERBASE == DEM_CFG_DEBARCOUNTERBASE_ON)
#define DEM_START_SEC_ROM_CODE
#include "Dem_Cfg_MemMap.h"

#if(DEM_CFG_DEBCOUNTERBASECLASS == DEM_CFG_DEBCOUNTERBASECLASS_ON)
void Dem_DebCounterBaseClass_GetLimits(const void* paramSet, uint16 paramIndex,sint16_least* MinThreshold,sint16_least* MaxThreshold)
{
	*MaxThreshold = Dem_getDebCtrBaseClassFailedThreshold(paramSet,paramIndex);
	*MinThreshold = Dem_getDebCtrBaseClassPassedThreshold(paramSet,paramIndex);
}
#endif

#define DEMDEB_START_SEC_TRYANDROLLBACK
#include "dem_deb_ddrc_tryandrollback.h"
uint8_least Dem_DebCounterBaseClass_Filter(Dem_EventIdType EventId, Dem_EventStatusType* status, const void* paramSet, uint16 paramIndex, sint16 *ctLocDebLvl, Dem_EventStatusType *stLocLstRprtEve)
{
	sint32 maxThreshold = 0;
	sint32 minThreshold = 0;
	sint32 stepDown = 0;
	sint32 stepUp = 0;
	sint32 jumpUpValue = 0;
	sint32 jumpDownValue = 0;
	boolean isJumpUpEnabled = FALSE;
	boolean isJumpDownEnabled = FALSE;
	sint32 debLevel = 0;
	uint8_least debAction = DEM_DEBACTION_NOOP;
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
	sint32 FDCThreshold = 0;
#endif

#if(DEM_CFG_DEBCOUNTERBASECLASS == DEM_CFG_DEBCOUNTERBASECLASS_ON)
	if(Dem_EvtGetDebounceMethodIndex(EventId) == DEM_DEBMETH_IDX_ARCTRBASECLASS)
	{
		minThreshold = Dem_getDebCtrBaseClassPassedThreshold(paramSet,paramIndex);
		maxThreshold = Dem_getDebCtrBaseClassFailedThreshold(paramSet,paramIndex);
		jumpDownValue = Dem_getDebCtrBaseClassJumpDownValue(paramSet,paramIndex);
		jumpUpValue = Dem_getDebCtrBaseClassJumpUpValue(paramSet,paramIndex);
		isJumpDownEnabled = Dem_getDebCtrBaseClassIsJumpDown(paramSet,paramIndex);
		isJumpUpEnabled = Dem_getDebCtrBaseClassIsJumpUp(paramSet,paramIndex);
		stepDown = ((const Dem_DebCounterBaseClass_ParamSet*) paramSet)[paramIndex].stepDown;
		stepUp = ((const Dem_DebCounterBaseClass_ParamSet*) paramSet)[paramIndex].stepUp;
		debLevel = Dem_EvtGetDebounceLevel (EventId);
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
		FDCThreshold = Dem_getDebCtrBaseClassFailedThreshold(paramSet,paramIndex);
#endif
	}
#endif

#if(DEM_CFG_DEBARCOUNTERBASE == DEM_CFG_DEBARCOUNTERBASE_ON)
	if(Dem_EvtGetDebounceMethodIndex(EventId) == DEM_DEBMETH_IDX_ARCOUNTER)
	{
		minThreshold = ((const Dem_DebArCounter_ParamSet*) paramSet)[paramIndex].minThreshold;
		maxThreshold = ((const Dem_DebArCounter_ParamSet*) paramSet)[paramIndex].maxThreshold;
		jumpDownValue = ((const Dem_DebArCounter_ParamSet*) paramSet)[paramIndex].jumpDownValue;
		jumpUpValue = ((const Dem_DebArCounter_ParamSet*) paramSet)[paramIndex].jumpUpValue;
		isJumpDownEnabled = ((const Dem_DebArCounter_ParamSet*) paramSet)[paramIndex].isJumpDownActive;
		isJumpUpEnabled = ((const Dem_DebArCounter_ParamSet*) paramSet)[paramIndex].isJumpUpActive;
		stepDown = ((const Dem_DebArCounter_ParamSet*) paramSet)[paramIndex].stepDown;
		stepUp = ((const Dem_DebArCounter_ParamSet*) paramSet)[paramIndex].stepUp;
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
		FDCThreshold = ((const Dem_DebArCounter_ParamSet*) paramSet)[paramIndex].FDCThreshold;
#endif
		debLevel = Dem_EvtGetDebounceLevel (EventId);
	}

#endif


	if (Dem_EvtIsResetFailureFilterRequested(EventId))
	{
		debLevel = 0;
		DEM_ENTERLOCK_MON_BEFORE_INIT();
		Dem_EvtRequestResetFailureFilter(EventId, FALSE);
		DEM_EXITLOCK_MON_BEFORE_INIT();
	}

#if (DEM_CFG_DISTURBANCE_MEMORY == DEM_CFG_DISTURBANCE_MEMORY_ON)
	if ((*status == DEM_EVENT_STATUS_PASSED) || (*status == DEM_EVENT_STATUS_PREPASSED))
	{
		if ((debLevel < maxThreshold) && (Dem_EvtGetLastReportedEvent(EventId) == DEM_EVENT_STATUS_PREFAILED))
		{
			debAction |= DEM_DEBACTION_INC_DISTURBANCECTR;
		}
	}
#endif


	switch (*status)
	{
	case DEM_EVENT_STATUS_PREPASSED:
	{
		if (debLevel == minThreshold)
		{
			*status = DEM_EVENT_STATUS_PASSED;
			return debAction;
		}

		if (((Dem_EvtGetLastReportedEvent (EventId) == DEM_EVENT_STATUS_PREFAILED) || (Dem_EvtGetLastReportedEvent (
				EventId) == DEM_EVENT_STATUS_FAILED)) && isJumpDownEnabled && (debLevel > jumpDownValue)
				&& ((debLevel == maxThreshold) || (DEM_CFG_LIMIT_RELEVANTFOR_JUMPING != DEM_CFG_LIMIT_RELEVANTFOR_JUMPING_ON))
		)
		{
			debLevel = (jumpDownValue + stepDown);
		}
		else
		{
			debLevel = (debLevel + stepDown);
		}

		if (debLevel <= minThreshold)
		{
			debLevel = minThreshold;
			*status = DEM_EVENT_STATUS_PASSED;
			#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
			if(! Dem_EvtGetTestFailed(EventId) || (Dem_EvtIsRecoverable(EventId)))
			{
			debAction |= DEM_DEBACTION_RESETROBUSTNESS;
			}
			#endif
		}

		if (debLevel <= minThreshold)
		{
			debLevel = minThreshold;
			*status = DEM_EVENT_STATUS_PASSED;
		}
		break;
	}

	case DEM_EVENT_STATUS_PREFAILED:
	{

		if (debLevel == maxThreshold)
		{
			*status = DEM_EVENT_STATUS_FAILED;
			return debAction;
		}

		if ((((Dem_EvtGetLastReportedEvent (EventId) == DEM_EVENT_STATUS_PREPASSED) || (Dem_EvtGetLastReportedEvent (
				EventId) == DEM_EVENT_STATUS_PASSED))  && isJumpUpEnabled && (debLevel < jumpUpValue))
				&&((debLevel == minThreshold)  || (DEM_CFG_LIMIT_RELEVANTFOR_JUMPING != DEM_CFG_LIMIT_RELEVANTFOR_JUMPING_ON))
		)
		{
			debLevel = (jumpUpValue + stepUp);
		}
		else
		{
			debLevel = (debLevel + stepUp);
		}

#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
		if ( debLevel >= FDCThreshold)
		{
			debAction |= DEM_DEBACTION_SETROBUSTNESS;
		}
#endif

		if (debLevel >= maxThreshold)
		{
			debLevel = maxThreshold;
			#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
			debAction |= DEM_DEBACTION_SETROBUSTNESS;
			#endif
			*status = DEM_EVENT_STATUS_FAILED;
		}
		break;
	}

	case DEM_EVENT_STATUS_PASSED:
	{
		if (debLevel == minThreshold)
		{
			return debAction;
		}
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
		if(! Dem_EvtGetTestFailed(EventId) || (Dem_EvtIsRecoverable(EventId)))
		{
			debAction |= DEM_DEBACTION_RESETROBUSTNESS;
		}
#endif

		debLevel = minThreshold;
		break;
	}

	case DEM_EVENT_STATUS_FAILED:
	{

		if (debLevel == maxThreshold)
		{
			return debAction;
		}
#if(DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD == DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON)
			debAction |= DEM_DEBACTION_SETROBUSTNESS;
#endif
		debLevel = maxThreshold;
		break;
	}

	default:
	{
		return debAction;
	}
	}




	Dem_EvtSetDebounceLevel (EventId, (sint16) debLevel);
	Dem_EvtSetLastReportedEvent (EventId, *status);

	return debAction;
}
#define DEMDEB_STOP_SEC_TRYANDROLLBACK
#include "dem_deb_ddrc_tryandrollback.h"

#define DEM_STOP_SEC_ROM_CODE
#include "Dem_Cfg_MemMap.h"

#endif
/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.8.0.0; 4     17.07.2014 SAL2COB
*   CSCRM00501728
* 
* AR40.8.0.0; 3     16.07.2014 BRM2COB
*   CSCRM00688243
* 
* AR40.8.0.0; 2     20.03.2014 CLH2SI
*   CSCRM00633913
* 
* AR40.8.0.0; 1     17.03.2014 BRM2COB
*   CSCRM00632779
* 
* AR40.8.0.0; 0     11.03.2014 VSA2COB
*   CSCRM00619537_Comassochanges
* 
* AR40.7.0.0; 8     21.11.2013 AMN2KOR
*   CSCRM00591723
* 
* AR40.7.0.0; 7     21.11.2013 GIN9COB
*   CSCRM00598921
* 
* AR40.7.0.0; 6     20.11.2013 CLH2SI
*   CSCRM00575143
* 
* AR40.7.0.0; 5     18.11.2013 BPE4COB
*   CSCRM00560880: [Dem] Provided Memmap header
* 
* AR40.7.0.0; 4     24.10.2013 CRA1COB
*   CSCRM00574359
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
