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
* $Name______:Dem_Deb$
* $Variant___:AR40.8.0.0$
* $Revision__:8$
**********************************************************************************************************************
</BASDKey>*/


#include "Rte_Dem.h"
#include "Dem_Deb.h"
#include "Dem_DebArCounter.h"
#include "Dem_DebArTime.h"
#include "Dem_DebCtrBaseClass.h"

#if (0) // DGS uses calibration instead of configuration
#define DEM_START_SEC_ROM_CONST
#include "Dem_Cfg_MemMap.h"
DEM_CFG_DEB_DEFINE_ALL_PARAMSETS
#define DEM_STOP_SEC_ROM_CONST
#include "Dem_Cfg_MemMap.h"
#endif

#if (DEM_CFG_DEBCOUNTERBASECLASS == DEM_CFG_DEBCOUNTERBASECLASS_ON) && (0)
// DGS does not support Dem_DebSwitchToAlternativeParameters()
#define DEM_START_SEC_RAM_INIT
#include "Dem_Cfg_MemMap.h"
Dem_DebClass Dem_Cfg_DebClasses[DEM_CFG_DEB_NUMBEROFCLASSES] = DEM_CFG_DEB_CLASSES;
#define DEM_STOP_SEC_RAM_INIT
#include "Dem_Cfg_MemMap.h"
#else
#define DEM_START_SEC_ROM_CONST
#include "Dem_Cfg_MemMap.h"
const Dem_DebClass Dem_Cfg_DebClasses[DEM_CFG_DEB_NUMBEROFCLASSES] = DEM_CFG_DEB_CLASSES;
#define DEM_STOP_SEC_ROM_CONST
#include "Dem_Cfg_MemMap.h"
#endif

#define DEM_START_SEC_ROM_CODE
#include "Dem_Cfg_MemMap.h"

#if (0) // APIs do not work at DGS
void Dem_DebSwitchToAlternativeParameters(void)
{
#if (DEM_CFG_DEBCOUNTERBASECLASS == DEM_CFG_DEBCOUNTERBASECLASS_ON)
	Dem_Cfg_DebClasses[DEM_DEBMETH_IDX_ARCTRBASECLASS].paramSet = &Dem_Cfg_DebCounterBaseClass_Paramset_Alternative;
#endif
}


Std_ReturnType Dem_DebGetDebounceCounter4Calculation (Dem_EventIdType EventId, sint16 *debounceCounter)
{
#if (DEM_CFG_DEBMONINTERNAL == DEM_CFG_DEBMONINTERNAL_ON)
	sint8 faultDetectionCounter;
#endif
	Std_ReturnType result;

#if (DEM_CFG_DEBMONINTERNAL == DEM_CFG_DEBMONINTERNAL_ON)
	if(Dem_EvtGetDebounceMethodIndex(EventId) == DEM_DEBMETH_IDX_MONINTERNAL)
	{
		/* Get the FDC value from the application. */
#ifdef DEM_CFG_GENERAL_GETFDC
		if(Dem_Cfg_DebMonInternal_Paramset[Dem_EvtGetDebounceParamSetIndex(EventId)].funcPointer_GetFDC==NULL_PTR)
		{
		   result = DEM_CFG_GENERAL_GETFDC(EventId,&faultDetectionCounter);
		}
		else
#endif
		{
		   result = Dem_Cfg_DebMonInternal_Paramset[Dem_EvtGetDebounceParamSetIndex(EventId)].funcPointer_GetFDC(&faultDetectionCounter);
		}
		*debounceCounter = faultDetectionCounter;
	}
	else
#endif
	{
		if (!Dem_EvtIsResetFailureFilterRequested(EventId))
		{
			*debounceCounter = Dem_EvtGetDebounceLevel(EventId);
		}
		else
		{
			*debounceCounter = 0;
		}
		result = E_OK;
	}
	return result;
}

sint8 Dem_DebCalculateFaultDetectionCounter(Dem_EventIdType EventId, sint16 debounceCounter)
{
	Dem_DebGetLimits funcPoint;
	const void* paramSet;
	sint16_least MinThreshold;
	sint16_least MaxThreshold;

#if (DEM_CFG_DEBMONINTERNAL == DEM_CFG_DEBMONINTERNAL_ON)
	if(Dem_EvtGetDebounceMethodIndex(EventId) == DEM_DEBMETH_IDX_MONINTERNAL)
	{
		/* calculation was already done in Dem_DebGetDebounceCounter4Calculation. */
		return (sint8)debounceCounter;
	}
	else
#endif
	{
		funcPoint
				= Dem_Cfg_DebClasses[Dem_EvtGetDebounceMethodIndex(EventId)].funcPointer_GetLimits;
		paramSet = Dem_Cfg_DebClasses[Dem_EvtGetDebounceMethodIndex(EventId)].paramSet;

		(*funcPoint) (paramSet, Dem_EvtGetDebounceParamSetIndex(EventId), &MinThreshold,
				&MaxThreshold);

		{
			if (debounceCounter > 0)
			{
				DEM_ASSERT(MaxThreshold > 0,DEM_DET_APIID_GETFAULTDETECTIONCOUNTER, 0);

				return (sint8) (((sint32)debounceCounter * DEM_DEB_DEBLEVEL_MAXTHRESHOLD) / (MaxThreshold));
			}
			else if (debounceCounter < 0)
			{
				DEM_ASSERT(MaxThreshold>0,DEM_DET_APIID_GETFAULTDETECTIONCOUNTER,1);

				return  (sint8) (((sint32)debounceCounter * DEM_DEB_DEBLEVEL_MINTHRESHOLD) / (MinThreshold));
			}
			else
			{
			   /* Do Nothing */
			}
		}
		return 0;
	}
}



Std_ReturnType Dem_GetFaultDetectionCounter(Dem_EventIdType EventId, sint8* FaultDetectionCounter)
{
	sint16 debounceCounter;
	Std_ReturnType result;
	sint8 faultDetectionCtrVal = 0;

	if (!Dem_isEventIdValid(EventId))
	{
		DEM_DET(DEM_DET_APIID_GETFAULTDETECTIONCOUNTER, 2);
		return E_NOT_OK;
	}

	if(Dem_EvtIsSuppressed(EventId))
	{
		return E_NOT_OK;
	}

	result = Dem_DebGetDebounceCounter4Calculation (EventId, &debounceCounter);
	faultDetectionCtrVal = Dem_DebCalculateFaultDetectionCounter(EventId, debounceCounter);

	if (result == E_OK)
	{
		*FaultDetectionCounter = faultDetectionCtrVal;
	}
	return result;
}
#endif


#define DEMDEB_START_SEC_TRYANDROLLBACK
#include "dem_deb_ddrc_tryandrollback.h"
Std_ReturnType Dem_ResetEventDebounceStatusInt (Dem_EventIdType EventId, Dem_DebounceResetStatusType DebounceResetStatus, sint16 *ctLocDebLvl, Dem_EventStatusType *stLocLstRprtEve)
{

	if(Dem_EvtIsSuppressed(EventId))
	{
		return E_NOT_OK;
	}

	DEM_ENTERLOCK_MON();

	Dem_EvtSetLastReportedEvent(EventId, DEM_EVENT_STATUS_INVALIDREPORT);
	if (DebounceResetStatus == DEM_DEBOUNCE_STATUS_RESET)
	{
		Dem_EvtSetDebounceLevel(EventId, 0);
	}

	DEM_EXITLOCK_MON();
	return E_OK;
}
#define DEMDEB_STOP_SEC_TRYANDROLLBACK
#include "dem_deb_ddrc_tryandrollback.h"


#if (0) // APIs do not work at DGS
Std_ReturnType Dem_ResetEventDebounceStatus (Dem_EventIdType EventId, Dem_DebounceResetStatusType DebounceResetStatus)
{

	if(Dem_EvtIsSuppressed(EventId))
	{
		return E_NOT_OK;
	}

	DEM_ENTERLOCK_MON();

	Dem_EvtSetLastReportedEvent(EventId, DEM_EVENT_STATUS_INVALIDREPORT);
	if (DebounceResetStatus == DEM_DEBOUNCE_STATUS_RESET)
	{
		Dem_EvtSetDebounceLevel(EventId, 0);
	}

	DEM_EXITLOCK_MON();
	return E_OK;
}

Std_ReturnType Dem_ManipulateEventDebounceStatus (Dem_EventIdType EventId, Dem_DebugDataType debug0, Dem_DebugDataType debug1, sint16 manipulationValue)
{
	sint32 maxThreshold = 0;
	sint32 minThreshold = 0;
	const void* paramSet;
	uint16 paramIndex = 0;
	sint32 jumpUpValue = 0;
	sint32 jumpDownValue = 0;
	boolean isJumpUpEnabled = FALSE;
	boolean isJumpDownEnabled = FALSE;

	sint32 debLevel;
	uint8_least debAction = DEM_DEBACTION_NOOP;
	Dem_EventStatusType status = DEM_EVENT_STATUS_INVALIDREPORT;

#if (DEM_CFG_DEBUGDATA == DEM_CFG_DEBUGDATA_OFF)
		DEM_UNUSED_PARAM(debug0);
		DEM_UNUSED_PARAM(debug1);
#endif

	if (!Dem_isEventIdValid(EventId))
	{
		return E_NOT_OK;
	}

	if(Dem_EvtIsSuppressed(EventId))
	{
		return E_NOT_OK;
	}

	if (!Dem_OpMoIsInitialized())
	{
		DEM_DET(DEM_DET_APIID_SETEVENTSTATUS, DEM_E_UNINIT);
		return E_NOT_OK;
	}

	if ( !Dem_EvtAllEnableConditionsFulfilled(EventId)
		|| !Dem_isOperationCycleStarted(Dem_EvtGetOperationCycleId(EventId))
		|| !Dem_EvtAllowFailure(EventId)
		|| !Dem_IsEventEnabledByDtcSetting(EventId))
	{
		return E_NOT_OK;
	}

	if (Dem_EvtGetDebounceMethodIndex(EventId) == 0)
	{
		return E_NOT_OK;
	}

#if (DEM_CFG_DEBARTIMEBASE == DEM_CFG_DEBARTIMEBASE_ON)
	if(Dem_EvtGetDebounceMethodIndex(EventId) == DEM_DEBMETH_IDX_ARTIME)
	{
		return E_NOT_OK;
	}
#endif

	paramSet = Dem_Cfg_DebClasses[Dem_EvtGetDebounceMethodIndex(EventId)].paramSet;
	paramIndex = Dem_EvtGetDebounceParamSetIndex(EventId);

#if(DEM_CFG_DEBCOUNTERBASECLASS == DEM_CFG_DEBCOUNTERBASECLASS_ON)
	if(Dem_EvtGetDebounceMethodIndex(EventId) == DEM_DEBMETH_IDX_ARCTRBASECLASS)
	{
		minThreshold = Dem_getDebCtrBaseClassPassedThreshold(paramSet,paramIndex);
		maxThreshold = Dem_getDebCtrBaseClassFailedThreshold(paramSet,paramIndex);
		jumpDownValue = Dem_getDebCtrBaseClassJumpDownValue(paramSet,paramIndex);
		jumpUpValue = Dem_getDebCtrBaseClassJumpUpValue(paramSet,paramIndex);
		isJumpDownEnabled = Dem_getDebCtrBaseClassIsJumpDown(paramSet,paramIndex);
		isJumpUpEnabled = Dem_getDebCtrBaseClassIsJumpUp(paramSet,paramIndex);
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
	}
#endif

	debLevel = Dem_EvtGetDebounceLevel (EventId);

	if (Dem_EvtIsResetFailureFilterRequested(EventId))
	{
		debLevel = 0;
		DEM_ENTERLOCK_MON_BEFORE_INIT();
		Dem_EvtRequestResetFailureFilter(EventId, FALSE);
		DEM_EXITLOCK_MON_BEFORE_INIT();
	}

   /*--------DISTURBANCE_MEMORY---------------------------------------------------------------------------------*/
#if (DEM_CFG_DISTURBANCE_MEMORY == DEM_CFG_DISTURBANCE_MEMORY_ON)
	if (manipulationValue < 0)
	{
		if ((debLevel < maxThreshold) && (Dem_EvtGetLastReportedEvent(EventId) == DEM_EVENT_STATUS_PREFAILED))
		{
			debAction = DEM_DEBACTION_INC_DISTURBANCECTR;
		}
	}
#endif

	/*--------Check for minimum threshold---------------------------------------------------------------------------------*/

	if((debLevel == minThreshold) && (manipulationValue < 0))
	{

		return E_OK;
	}
	/*--------Check for maximum threshold---------------------------------------------------------------------------------*/
	if ((debLevel == maxThreshold) && (manipulationValue > 0))
	{

		return E_OK;
	}


	/*--------Jump down condition full filled?---------------------------------------------------------------------------------*/
	if ((manipulationValue < 0) && (((Dem_EvtGetLastReportedEvent (EventId) == DEM_EVENT_STATUS_PREFAILED) || (Dem_EvtGetLastReportedEvent (
					EventId) == DEM_EVENT_STATUS_FAILED)) && isJumpDownEnabled && (debLevel > jumpDownValue)
					&& ((debLevel == maxThreshold) || (DEM_CFG_LIMIT_RELEVANTFOR_JUMPING != DEM_CFG_LIMIT_RELEVANTFOR_JUMPING_ON))
	))
	{
		debLevel = jumpDownValue;
	}

	/*--------Jump up condition full filled?---------------------------------------------------------------------------------*/
	if ((manipulationValue > 0) && ((((Dem_EvtGetLastReportedEvent (EventId) == DEM_EVENT_STATUS_PREPASSED) || (Dem_EvtGetLastReportedEvent (
			EventId) == DEM_EVENT_STATUS_PASSED))  && isJumpUpEnabled && (debLevel < jumpUpValue))
			&&((debLevel == minThreshold)  || (DEM_CFG_LIMIT_RELEVANTFOR_JUMPING != DEM_CFG_LIMIT_RELEVANTFOR_JUMPING_ON))
	))
	{
		debLevel = jumpUpValue;
	}

	/*------------------Manipulation-----------------------------------------------------------------------*/
	debLevel = debLevel + manipulationValue;
	if (debLevel <= minThreshold)
	{
		debLevel = minThreshold;
		status = DEM_EVENT_STATUS_PASSED;
	}
	else if(debLevel < 0)
	{
		status = DEM_EVENT_STATUS_PREPASSED;
	}
	else
	{
		/* do nothing */
	}

	if (debLevel >= maxThreshold)
	{
		debLevel = maxThreshold;
		status = DEM_EVENT_STATUS_FAILED;
	}
	else if(debLevel > 0)
	{
		status = DEM_EVENT_STATUS_PREFAILED;
	}
	else
	{
		/* do nothing */
	}

	Dem_EvtSetDebounceLevel (EventId, (sint16) debLevel);
	Dem_EvtSetLastReportedEvent (EventId, status);

	if (debAction != DEM_DEBACTION_NOOP)
    {
      Dem_DebHandleDebounceAction(EventId, debAction, status,debug0,debug1);
    }

	if ((status == DEM_EVENT_STATUS_PASSED) || (status == DEM_EVENT_STATUS_FAILED))
   {

	#if (DEM_CFG_SETEVENTSTATUSALLOWEDCALLBACK == DEM_CFG_SETEVENTSTATUSALLOWEDCALLBACK_ON)
		  if (Dem_SetEventStatusAllowedHook(EventId, status) == E_OK)
	#endif
      {
    	  Dem_EvtProcessPassedAndFailed (EventId, status
                                 DEM_DEBUGDATA_PARAM(debug0 ,debug1));


         #if (DEM_CFG_SETEVENTSTATUSCALLNOTIFICATION == DEM_CFG_SETEVENTSTATUSCALLNOTIFICATION_ON)
         Dem_SetEventStatusCallNotification (EventId, faultlevel, debug0, debug1);
         #endif
      }
   }

   /*--------DISTURBANCE_MEMORY---------------------------------------------------------------------------------*/
#if(DEM_CFG_DISTURBANCE_MEMORY == DEM_CFG_DISTURBANCE_MEMORY_ON)
	if(Dem_DistMemIsReportFailedNecessary(EventId, status))
	{
			Dem_DistMemReportFailed(EventId
									DEM_DEBUGDATA_PARAM(debug0 ,debug1));
	}
#endif

   if (status == DEM_EVENT_STATUS_FAILED)
   {
      Dem_EvMemGenReportFailedEvent(EventId);
   }

	return E_OK;
}

void Dem_DebMainFunction(void)
{
#if (DEM_CFG_DEBARTIMEBASE == DEM_CFG_DEBARTIMEBASE_ON)

	Dem_EventIdIterator eventIt;
	Dem_DebCyclic funcPoint;
	Dem_EventIdType eventId;
	const void* paramSet;

	for (Dem_EventIdIteratorNew (&eventIt); Dem_EventIdIteratorIsValid (&eventIt); Dem_EventIdIteratorNext (
			&eventIt))
	{
		eventId = Dem_EventIdIteratorCurrent(&eventIt);
		funcPoint = Dem_Cfg_DebClasses[Dem_EvtGetDebounceMethodIndex (eventId)].funcPointer_Cyclic;
		paramSet = Dem_Cfg_DebClasses[Dem_EvtGetDebounceMethodIndex (eventId)].paramSet;

		if (funcPoint != NULL_PTR)
		{
			DEM_ASSERT (Dem_EvtGetDebounceParamSetIndex (eventId) < Dem_Cfg_DebClasses[Dem_EvtGetDebounceMethodIndex (eventId)].paramCount, DEM_DET_APIID_DEBMAINFUNCTION, 0);
			(*funcPoint) (eventId, paramSet, Dem_EvtGetDebounceParamSetIndex (eventId));
		}
	}

#endif
}
#endif


#define DEM_STOP_SEC_ROM_CODE
#include "Dem_Cfg_MemMap.h"
/* FC_VariationPoint_START */
/*<BASDKey>
**********************************************************************************************************************
* $History___:
* 
* AR40.8.0.0; 8     18.07.2014 GJ83ABT
*   CSCRM00697002
* 
* AR40.8.0.0; 7     17.07.2014 SAL2COB
*   CSCRM00501728
* 
* AR40.8.0.0; 6     16.07.2014 BRM2COB
*   CSCRM00688243
* 
* AR40.8.0.0; 5     17.04.2014 CLH2SI
*   CSCRM00649098
* 
* AR40.8.0.0; 4     10.04.2014 VSA2COB
*   CSCRM00507066
* 
* AR40.8.0.0; 3     21.03.2014 VSA2COB
*   CSCRM00619537
* 
* AR40.8.0.0; 2     18.03.2014 NAL2KOR
*   CSCRM00633565_EventSuppression
* 
* AR40.8.0.0; 1     10.03.2014 VSA2COB
*   CSCRM00619537_ComassoChanges
* 
* AR40.8.0.0; 0     20.02.2014 CLH2SI
*   CSCRM00594825
* 
* AR40.7.0.0; 7     21.11.2013 AMN2KOR
*   CSCRM00591723
* 
* $
**********************************************************************************************************************
</BASDKey>*/
/* FC_VariationPoint_END */
