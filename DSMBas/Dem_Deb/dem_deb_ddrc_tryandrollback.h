/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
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


#if defined DEMDEB_START_SEC_TRYANDROLLBACK
    #if defined DEMDEB_WAS_STARTED_SEC_TRYANDROLLBACK
        #error DEMDEB_WAS_STARTED_SEC_TRYANDROLLBACK already defined
    #endif

/* MISRA RULE 4.10, 4.9 VIOLATION: Multiple inclusion is wanted and necessary for memmapping,
   MACRO is more efficient than function in this case */
#define Dem_EvtGetDebounceLevel(EventId) (*ctLocDebLvl)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define Dem_EvtSetDebounceLevel(EventId, debounceLevel) (*ctLocDebLvl = (debounceLevel))
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define Dem_EvtIncDebounceLevel(EventId) ((*ctLocDebLvl)++)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define Dem_EvtDecDebounceLevel(EventId) ((*ctLocDebLvl)--)

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define Dem_EvtGetLastReportedEvent(EventId) (*stLocLstRprtEve)
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define Dem_EvtSetLastReportedEvent(EventId, EventStatus) (*stLocLstRprtEve = (EventStatus))
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define Dem_EvtProcessPassedAndFailed(EventId, EventStatus) (*stLocLstRprtEve = (EventStatus))

    #undef  DEMDEB_START_SEC_TRYANDROLLBACK
    #define DEMDEB_WAS_STARTED_SEC_TRYANDROLLBACK

#elif defined DEMDEB_STOP_SEC_TRYANDROLLBACK
    #if ! defined DEMDEB_WAS_STARTED_SEC_TRYANDROLLBACK
        #error DEMDEB_STOP_SEC_TRYANDROLLBACK without START_SEC
    #else
#undef Dem_EvtGetDebounceLevel
#undef Dem_EvtSetDebounceLevel
#undef Dem_EvtIncDebounceLevel
#undef Dem_EvtDecDebounceLevel

#undef Dem_EvtGetLastReportedEvent
#undef Dem_EvtSetLastReportedEvent
#undef Dem_EvtProcessPassedAndFailed

    #undef DEMDEB_WAS_STARTED_SEC_TRYANDROLLBACK

    #endif

#else
    #error include of dem_deb_ddrc_tryandrollback without any section definition
#endif
