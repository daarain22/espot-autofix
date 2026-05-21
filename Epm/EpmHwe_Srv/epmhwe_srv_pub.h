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

#ifndef _EPMHWE_SRV_PUB_H
#define _EPMHWE_SRV_PUB_H

/**
 ***************************************************************************************************
 * \moduledescription
 *  public interface of EPM Hardware Encapsulation
 *
 * \scope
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
 
 // define maximum range of timer converted to us for overflow-handling
#define EPMHWE_TIMESTAMPMAX    rba_Gtm_Tbu0Ticks2Us(0xFFFFFFUL)

// EPM_FACSPD_TBU0 = EPM_FACSPD * 2,5
// the factor 2,5 is required to convert time from micro second to the resolution of TBU_TS0
#define EPM_FACSPD_TBU0            18310L

#define EPMHWE_LIS_MSK             8

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

typedef enum
{
    EPMHWE_OVRFLWCHK_FULL,          // 0
    EPMHWE_OVRFLWCHK_HALF           // 1
}EpmHwe_OvrFlwHdl_t;




/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
extern sint32 EpmHwe_CnvAg2HweT(sint16 phi,sint16 nEng);
extern sint16 EpmHwe_CnvHweT2Ag(sint32 ti,sint16 nEng);
extern sint32 EpmHwe_CnvTimeClockTicks2US(uint32 ticks);
extern sint32 EpmHwe_CnvModuleClockTicks2NS(uint32 ticks);
extern uint32 EpmHwe_CnvTimeClockUS2Ticks(sint32 ti);
extern uint32 EpmHwe_GetTimeClock(void);
extern sint32 EpmHwe_CnvModuleClockTicks2US(uint32 ticks);
extern uint32 EpmHwe_CnvModuleClockUS2Ticks(sint32 ti);
extern sint32 EpmHwe_GetTimeUs(void);
extern sint32 EpmHwe_GetTimeDiff(sint32 tiNew, sint32 tiOld, EpmHwe_OvrFlwHdl_t range);
extern uint32 EpmHwe_GetCaSTimestampMax(void);
extern sint32 EpmHwE_Srv_GetTiIncPer(void);

/* _EPMHWE_SRV_PUB_H */
#endif
