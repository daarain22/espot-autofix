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


#ifndef _ATS_PRIV_H
#define _ATS_PRIV_H

/**
 ***************************************************************************************************
 * \moduledescription
 * Private header file for module ATS
 *
 * \scope              INTERN
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
 /* check for RCC system constant and Macro */

 #if ATS_RCC_SUPPORT != ATS_RCCSUPPORT
 #error >>> 'ATS_RCC_SUPPORT' and 'ATS_RCCSUPPORT' does not match!
 #endif

/* values for the Tester Monitoring State Machine*/
#define ATS_TST_MON_IDLE       0    /* idle state:    now tester demand active              */
#define ATS_TST_MON_PEND       1    /* pending state: demand active, time limit running     */
#define ATS_TST_MON_LOCK       2    /* locked state:  limit time reached, demand still act  */
#define ATS_TST_MON_HEAL       4    /* healing state: no more demand active healing to idle */


/* values for the Tester Demand Status (summary for all demands) */
#define ATS_TST_DEM_ACT        0x01 /* at least one demand is active */
#define ATS_TST_DEM_NEW        0x02 /* at least one new demand was activated since last
                                       monitoring cycle */

#define ATS_NO_TSTACTIVE       0x00 /* no test is active */

#define ATS_COMBRKN_TEST_STOP	0x01 /* Stop the intervention on communication break b/w tester and ECU */

#define ATS_IGNORE_TIMEMON     0xFFFB /* Limit type mask check ignoring time monitoring */

/*
 ***************************************************************************************************
 * Type definitions
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Extern declarations
 ***************************************************************************************************
 */

__PRAGMA_USE__ats__10ms__RAM__x16__START
extern uint16 ATS_stDemCntr;
__PRAGMA_USE__ats__10ms__RAM__x16__END

__PRAGMA_USE__ats__10ms__RAM__x8__START
extern uint8  ATS_stDem;          /* Summary Status of all Tester Demands */
extern bool  ATS_TstOver;        /* To check timer has elapsed */
__PRAGMA_USE__ats__10ms__RAM__x8__END

__PRAGMA_USE__ats__10ms__RAM__arr8__START
extern uint8  ATS_TstStatus[];
#if ATS_RCCACT_SC > 0
extern uint8  ATS_TstStatusRCC[];
#endif

extern uint8  ATS_tmpTstStatus[];

#ifdef ATS_SPCTMR_SUPPORT
#if ATS_SPCTMR_SUPPORT > 0
extern uint8 ATS_stMonTimeLimitSpc[];       /* Time monitoring status for spctmr elements */
extern uint8 TimeMonSpc[];
extern bool ATS_TstOverSpc[];
extern uint8 SpcTmrFlag_u8[];
#endif
#endif
__PRAGMA_USE__ats__10ms__RAM__arr8__END

#ifdef ATS_SPCTMR_SUPPORT
#if ATS_SPCTMR_SUPPORT > 0
extern SrvB_SWTmrS32 ATS_SpcTmr[];
#endif
#endif
extern SrvB_SWTmrS16 ATS_tiTstrReqTmr;

__PRAGMA_USE__ats__10ms__RAM__arr16__START
extern sint16 ATS_IntvVal[];
extern sint16 ATS_ActrVal[];
__PRAGMA_USE__ats__10ms__RAM__arr16__END

__PRAGMA_USE__ats__10ms__constant__arr8__START
extern const uint8 ATS_TstComBrkn_a [];     /* Array that stores the information on whether an intervention should be stopped on a
                                                a communication break between the tester and the ECU */
__PRAGMA_USE__ats__10ms__constant__arr8__END

__PRAGMA_USE__ats__10ms__constant__arr32__START
extern const CbkFunc_pfn  ATS_CfgCbkArray_p[];
__PRAGMA_USE__ats__10ms__constant__arr32__END


__PRAGMA_USE__CODE__ats__NormalSpeed__START
extern const ATS_CfgDataSINT16TimerHeal_s  * ATS_GetConfigByID(uint8 numId);
extern uint8  ATS_EnaCond_u8[];
void ATS_SetStatus(uint8 stTstDem, uint8 numActrID);
bool ATS_CnvFromInt(sint16 Val, sint32 Fac, sint16 Ofs, uint8 Norm, sint16* ConvVal);
bool ATS_CnvToInt(sint16 Val, sint32 Fac, sint16 Ofs, uint8 Norm, sint16* ConvVal);
__PRAGMA_USE__CODE__ats__NormalSpeed__END

#endif /* _ATS_PRIV_H */

