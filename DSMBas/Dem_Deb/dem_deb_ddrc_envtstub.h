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

#ifndef DEM_DEB_DDRC_ENVTSTUB_H_
#define DEM_DEB_DDRC_ENVTSTUB_H_

#include "dem_deb_ddrc_envtstub_share.h"    /* shared stubbs */

/* rename CDG version of Dem_GetFaultDetectionCounter */
#define Dem_GetFaultDetectionCounter DemCdg_GetFaultDetectionCounter

/* rename CDG version of Dem_ResetEventDebounceStatus */
#define Dem_ResetEventDebounceStatus DemCdg_ResetEventDebounceStatus

/* rename CDG Dem_DebGetDebounceCounter4Calculation because it is no longer functional */
#define Dem_DebGetDebounceCounter4Calculation DemCdg_DebGetDebounceCounter4Calculation

/* rename CDG Dem_ManipulateEventDebounceStatus because it is no longer functional */
#define Dem_ManipulateEventDebounceStatus Dem_CdgManipulateEventDebounceStatus


DEM_INLINE uint16 idxDfcArDeb2numDfc(uint16 idxDfcArDeb);
DEM_INLINE uint16 idxDfcArDeb2numDfc(uint16 idxDfcArDeb)
{
    /* The data arrays of AUTOSAR debouncing start with 0,
     * but the start at DSM_ctCfgPreDebNoDebMax in dfc numbering.
     */
    return (idxDfcArDeb + DSM_ctCfgPreDebNoDebMax);
}


/*-- DEBOUNCER ACCESS --------------------------------------------------------*/
DEM_INLINE uint8 Dem_EvtGetDebounceMethodIndex(Dem_EventIdType EventId);
DEM_INLINE uint8 Dem_EvtGetDebounceMethodIndex(Dem_EventIdType EventId)
{
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    uint16 numDfc;
    uint8 idxDebMethod;

    /* set default value */
    idxDebMethod = DEM_DEBMETH_IDX_MONINTERNAL;

    numDfc = idxDfcArDeb2numDfc(EventId);

    if ((numDfc < DSM_ctCfgPreDebNoDebMax) || (numDfc >= DSM_ctCfgPreDebArMonInternalMax))
    {
        /* Event configured at Dem, cannot use DDRC debounce method!!! */
        ;
    }
    else
    {
        if (numDfc < DSM_ctCfgPreDebArTimeMax)
        {
            idxDebMethod = DEM_DEBMETH_IDX_ARTIME;
        }
        else if (numDfc < DSM_ctCfgPreDebArCounterMax)
        {
            idxDebMethod = DEM_DEBMETH_IDX_ARCOUNTER;
        }
#if (DDRC_CT_ARCTRBASECLASS_DEB > 0)
        else if (numDfc < DSM_ctCfgPreDebArCtrBaseClassMax)
        {
            idxDebMethod = DEM_DEBMETH_IDX_ARCTRBASECLASS;
        }
#endif
        else
        {
            idxDebMethod = DEM_DEBMETH_IDX_MONINTERNAL;
        }
    }

    return (idxDebMethod);
}


#if (0) //unused
DEM_INLINE uint16 Dem_EvtGetDebounceParamSetIndex(Dem_EventIdType EventId);
DEM_INLINE uint16 Dem_EvtGetDebounceParamSetIndex(Dem_EventIdType EventId)
{
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    uint16 numDfc;
    uint16 idxParamSet;

    /* set default value */
    idxParamSet = 0;

    numDfc = idxDfcArDeb2numDfc(EventId);

    if ((numDfc < DSM_ctCfgPreDebNoDebMax) || (numDfc >= DSM_ctCfgPreDebArMonInternalMax))
    {
        /* numDfc cannot use DDRC debounce method!!! */
    }
    else
    {
        if (numDfc < DSM_ctCfgPreDebArTimeMax)
        {
            idxParamSet  = (numDfc - DSM_ctCfgPreDebNoDebMax);
        }
        else if (numDfc < DSM_ctCfgPreDebArCounterMax)
        {
            idxParamSet  = (numDfc - DSM_ctCfgPreDebArTimeMax);
        }
#if (DDRC_CT_ARCTRBASECLASS_DEB > 0)
        else if (numDfc < DSM_ctCfgPreDebArCtrBaseClassMax)
        {
            idxParamSet  = DSM_idxCalibArCtrBaseClass[(numDfc - DSM_ctCfgPreDebArCounterMax)];
        }
#endif
        else
        {
            /* ArMonInternal has a paramSet for FDC callback */
            /* this mapping is not usable for Dem_Cfg_DebMonInternal_Paramset */
            idxParamSet  = (numDfc - DSM_ctCfgPreDebArCtrBaseClassMax);
        }
    }

    return (idxParamSet);
}
#endif


/* This lock is always required, as the monitorings are usually runing in different tasks as DEM and
 * therefore may interrupt the processing of DEM at any time.
 */
#define DEM_ENTERLOCK_MON()              DSM_LCK_START()
#define DEM_EXITLOCK_MON()               DSM_LCK_END()
#define DEM_ENTERLOCK_MON_BEFORE_INIT()  DSM_LCK_START()
#define DEM_EXITLOCK_MON_BEFORE_INIT()   DSM_LCK_END()


/* ---------------------------------------- */
/* DEM_CFG_EVENTMEMORYENTRY_ONFDCTHRESHOLD              */
/* ---------------------------------------- */
#define DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_ON   STD_ON
#define DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_OFF  STD_OFF
#define DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD  DEM_CFG_SUPPORTEVENTMEMORYENTRY_ONFDCTHRESHOLD_OFF


/*-- SUSPICION ---------------------------------------------------------------*/
#if (0) //unused
DEM_INLINE Dem_boolean_least Dem_EvtGetSuspicionLevel (Dem_EventIdType EventId);
DEM_INLINE Dem_boolean_least Dem_EvtGetSuspicionLevel (Dem_EventIdType EventId)
{
    /* SuspicionLevel is not supported */
    PARAM_UNUSED(EventId);
    return (FALSE);
}
#endif

DEM_INLINE void Dem_EvtSetSuspicionLevel (Dem_EventIdType EventId, Dem_boolean_least setBit);
DEM_INLINE void Dem_EvtSetSuspicionLevel (Dem_EventIdType EventId, Dem_boolean_least setBit)
{
    /* SuspicionLevel is not supported */
    PARAM_UNUSED(EventId);
    PARAM_UNUSED(setBit);
}


/* ---------------------------------------- */
/* DEM_DISTURBANCE_MEMORY_SUPPORT           */
/* ---------------------------------------- */
#define DEM_CFG_DISTURBANCE_MEMORY_ON   STD_ON
#define DEM_CFG_DISTURBANCE_MEMORY_OFF  STD_OFF
#define DEM_CFG_DISTURBANCE_MEMORY  DEM_CFG_DISTURBANCE_MEMORY_OFF


/*-- RESET CDB ---------------------------------------------------------------*/
DEM_INLINE void Dem_EvtRequestResetFailureFilter(Dem_EventIdType EventId, Dem_boolean_least setBit);
DEM_INLINE void Dem_EvtRequestResetFailureFilter(Dem_EventIdType EventId, Dem_boolean_least setBit)
{
    /* TryAndRollback replaces request ResetFailureFilter mechanism */
    /* Lock protection is outside at calling instance. */
    PARAM_UNUSED(EventId);
    PARAM_UNUSED(setBit);
#if(0)
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    if (setBit)
    {
        ((DDRC_stArDebReqRst[((EventId) >> 4u)]) |= (uint16)(1 << ((EventId) & 0xFu)));
    }
    else
    {
        ((DDRC_stArDebReqRst[((EventId) >> 4u)]) &=  (uint16)(~((uint)(1 << ((EventId) & 0xFu)))));
    }
#endif
}

DEM_INLINE Dem_boolean_least Dem_EvtIsResetFailureFilterRequested(Dem_EventIdType EventId);
DEM_INLINE Dem_boolean_least Dem_EvtIsResetFailureFilterRequested(Dem_EventIdType EventId)
{
    /* TryAndRollback replaces request ResetFailureFilter mechanism */
    PARAM_UNUSED(EventId);
#if (0)
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    return ((((DDRC_stArDebReqRst[((EventId) >> 4u)]) >> ((EventId) & 0xFu)) & 0x01));
#endif
    return (0uL);
}


/*-- DEBOUNCE LEVEL ----------------------------------------------------------*/
#if (0) // replaced by TryAndRollback
DEM_INLINE sint16 Dem_EvtGetDebounceLevel (Dem_EventIdType EventId);
DEM_INLINE sint16 Dem_EvtGetDebounceLevel (Dem_EventIdType EventId)
{
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    return (DDRC_ctArDebLvl[EventId]);
}

DEM_INLINE void Dem_EvtSetDebounceLevel (Dem_EventIdType EventId, sint16 debounceLevel)
{
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    /* Write access to debounce level is restricted to TryAndRollback
     * but implementation is necessary for DemCdg_ResetEventDebounceStatus()
     * which is renamed from Dem_ResetEventDebounceStatus  */
    PARAM_UNUSED(EventId);
    PARAM_UNUSED(debounceLevel);
    //DDRC_ctArDebLvl[EventId] = debounceLevel;
}

DEM_INLINE void Dem_EvtIncDebounceLevel (Dem_EventIdType EventId)
{
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    (DDRC_ctArDebLvl[EventId])++;
}

DEM_INLINE void Dem_EvtDecDebounceLevel (Dem_EventIdType EventId)
{
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    (DDRC_ctArDebLvl[EventId])--;
}
#endif



/*** EVENTID *****************************************************************/
#if (0) //unused
DEM_INLINE Dem_boolean_least Dem_isEventIdValid (uint16 checkID);
DEM_INLINE Dem_boolean_least Dem_isEventIdValid (uint16 checkID)
{
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    uint16 numDfc;

    numDfc = idxDfcArDeb2numDfc(checkID);

    return ((numDfc >= DSM_ctCfgPreDebNoDebMax) && (numDfc < DSM_ctCfgPreDebArMonInternalMax));
}

/*Iterator for EventId*/
typedef uint16_least Dem_EventIdIterator; /* do not change to uint8_least */

DEM_INLINE void Dem_EventIdIteratorNew(Dem_EventIdIterator *it)
{
   (*it) = 0;
}

DEM_INLINE Dem_boolean_least Dem_EventIdIteratorIsValid(const Dem_EventIdIterator *it)
{
    return (*it < (Dem_EventIdIterator)(DSM_ctCfgPreDebArMonInternalMax - DSM_ctCfgPreDebNoDebMax));
}

DEM_INLINE void Dem_EventIdIteratorNext(Dem_EventIdIterator *it)
{
   (*it)++;
}

DEM_INLINE Dem_EventIdType Dem_EventIdIteratorCurrent(const Dem_EventIdIterator *it)
{
   return (Dem_EventIdType)(*it);
}
#endif


/*------EventSuppression-------------------------------------------------------------------------------*/
DEM_INLINE Dem_boolean_least Dem_EvtIsSuppressed (Dem_EventIdType EventId);
DEM_INLINE Dem_boolean_least Dem_EvtIsSuppressed (Dem_EventIdType EventId)
{
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    /* DGS does not support AR41 feature Dem_SetEventSuppression() */
    PARAM_UNUSED(EventId);
    return (0uL);
}


/*-- LAST REPORTED EVENT -----------------------------------------------------*/
#if (0) // replaced by TryAndRollback
DEM_INLINE Dem_EventStatusType Dem_EvtGetLastReportedEvent (Dem_EventIdType EventId)
{
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    return (DDRC_stLstRprtEve[EventId]);
}

DEM_INLINE void Dem_EvtSetLastReportedEvent (Dem_EventIdType EventId, Dem_EventStatusType EventStatus)
{
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    DDRC_stLstRprtEve[EventId] = EventStatus;
}
#endif


#if (0) //unused
DEM_INLINE Dem_boolean_least Dem_OpMoIsInitialized(void)
{
    /* DGS has no operation mode state handling, so it is always initialized */
    return (TRUE);
}
#endif


DEM_INLINE Dem_boolean_least Dem_EvtAllEnableConditionsFulfilled (Dem_EventIdType EventId);
DEM_INLINE Dem_boolean_least Dem_EvtAllEnableConditionsFulfilled (Dem_EventIdType EventId)
{
    /* DGS handles enable conditions as disable feature together with DTCSetting at report interface,
     * and cyclic debounce process prior to this API call */
    PARAM_UNUSED(EventId);
    return (1uL);

#if (0)
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    uint16 numDfc;

    numDfc = idxDfcArDeb2numDfc(EventId);
    return ((DSM_GetDFCDisblSt(EventId) & (DSM_ST_DFC_DYN_DISBL_MSK|DSM_ST_DFC_STAT_DISBL_MSK)) == 0u);
#endif
}


#if (0) //unused
DEM_INLINE Dem_boolean_least Dem_isOperationCycleStarted (uint8 OperationCycleId)
{
    /* Operation cycle runs always at DGS */
    PARAM_UNUSED(OperationCycleId);
    return (TRUE);
}

DEM_INLINE uint8 Dem_EvtGetOperationCycleId (Dem_EventIdType EventId)
{
    /* DGS does not care about the event's operation cycle */
    PARAM_UNUSED(EventId);
    return ((uint8)0);
}
#endif


#if (0) //unused
DEM_INLINE Dem_boolean_least Dem_EvtAllowFailure (Dem_EventIdType EventId)
{
   return (!Dem_EvtIsSuppressed (EventId) );
}
#endif


/*************************CheckDTCSettingStatus****************************************************/
DEM_INLINE Dem_boolean_least Dem_IsEventEnabledByDtcSetting(Dem_EventIdType EventId);
DEM_INLINE Dem_boolean_least Dem_IsEventEnabledByDtcSetting(Dem_EventIdType EventId)
{
    /* DGS handles enable conditions as disable feature together with DTCSetting at report interface,
     * and cyclic debounce process prior to this API call */
    PARAM_UNUSED(EventId);
    return (1uL);

#if(0)
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    uint16 numDfc;

    numDfc = idxDfcArDeb2numDfc(EventId);

    if( (Dem_disableEventStatusUpdateGroup & getDTCGroupMskOfEvent(numDfc)) == 0u )
    {
        return (TRUE);
    }
    else
    {
        return (FALSE);
    }
#endif
}


/* ---------------------------------------- */
/* DEM_CFG_SETEVENTSTATUSALLOWEDCALLBACK    */
/* ---------------------------------------- */
#define DEM_CFG_SETEVENTSTATUSALLOWEDCALLBACK_OFF  STD_OFF
#define DEM_CFG_SETEVENTSTATUSALLOWEDCALLBACK_ON   STD_ON
#define DEM_CFG_SETEVENTSTATUSALLOWEDCALLBACK  DEM_CFG_SETEVENTSTATUSALLOWEDCALLBACK_OFF


/* ---------------------------------------- */
/* DEM_CFG_SETEVENTSTATUSCALLNOTIFICATION   */
/* ---------------------------------------- */
#define DEM_CFG_SETEVENTSTATUSCALLNOTIFICATION_OFF  STD_OFF
#define DEM_CFG_SETEVENTSTATUSCALLNOTIFICATION_ON   STD_ON

#if (defined DEM_SETEVENTSTATUSCALLNOTIFICATION)
   #define DEM_CFG_SETEVENTSTATUSCALLNOTIFICATION  DEM_CFG_SETEVENTSTATUSCALLNOTIFICATION_ON
#else
   #define DEM_CFG_SETEVENTSTATUSCALLNOTIFICATION  DEM_CFG_SETEVENTSTATUSCALLNOTIFICATION_OFF
#endif

#if (0) /* unused Forward passed, failed results at DGS within TryAndRollback */
DEM_INLINE void Dem_EvtProcessPassedAndFailed (Dem_EventIdType EventId, Dem_EventStatusType EventStatus
                      DEM_DEBUGDATA_PARAM(Dem_DebugDataType debug0_ul, Dem_DebugDataType debug1_ul));
DEM_INLINE void Dem_EvtProcessPassedAndFailed (Dem_EventIdType EventId, Dem_EventStatusType EventStatus
                      DEM_DEBUGDATA_PARAM(Dem_DebugDataType debug0_ul, Dem_DebugDataType debug1_ul))
{
    /* Forward passed, failed results at DGS within TryAndRollback */
    PARAM_UNUSED(EventId);
    PARAM_UNUSED(EventStatus);
}
#endif

#if (0) //unused
DEM_INLINE void Dem_EvMemGenReportFailedEvent(Dem_EventIdType EventId)
{
    /* There is no need to forward passed, pailed results at DGS */
    PARAM_UNUSED(EventId);
}
#endif

#if (0) //unused
DEM_INLINE Dem_boolean_least Dem_IsEvtDebBehaviorFreeze(Dem_EventIdType EventId)
{
    //return !DEM_EVTPARAM_ISBITSET(Dem_AllEventsParam[EventId].configFlags, DEM_EVT_BP_PARAM_DEBOUNCEBEHAVIOR);
    PARAM_UNUSED(EventId);
    return (FALSE);
}
#endif


/*-- TESTCOMPLETE ------------------------------------------------------------*/
DEM_INLINE Dem_boolean_least Dem_EvtIsTestCompleteTOC (Dem_EventIdType EventId);
DEM_INLINE Dem_boolean_least Dem_EvtIsTestCompleteTOC (Dem_EventIdType EventId)
{
    /* Parameter EventId acts as idxDfcArDeb in this context. */
    uint16 numDfc;

    numDfc = idxDfcArDeb2numDfc(EventId);
    return ((((DFC_st[numDfc]) & DSM_ST_CHECK_INT_TST_MSK) != 0u) ? 1uL : 0uL);
}

DEM_INLINE Dem_boolean_least Dem_EvtGetTestFailed(Dem_EventIdType EventId);
DEM_INLINE Dem_boolean_least Dem_EvtGetTestFailed(Dem_EventIdType EventId)
{
    /* Parameter EventId acts as idxDfcArDeb in this context.
     * It is neither testFailed TOC nor SLC, so it is last test failed dfc.ldf */
    uint16 numDfc;

    numDfc = idxDfcArDeb2numDfc(EventId);
    return ((((DFC_st[numDfc]) & DSM_ST_CHECK_INT_LDF_MSK) != 0u) ? 1uL : 0uL);
}


#endif /* DEM_DEB_DDRC_ENVTSTUB_H_ */
