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

#ifndef _DDRC_PROT_H
#define _DDRC_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - Integrated Predebouncing Headerfile with prototypes
 *
 * \scope           INTERN
 ***************************************************************************************************
 */

#include "ddrc_auto_prot.h"     /* for DDRC_CT_ARxxx_DEB defines */
#include "Rte_Dem_Type.h"       /* provides Dem_EventStatusType */
#include "ddrc_demdeb_share.h"  /* shared declarations */
#include "dem_deb_ddrc_share.h" /* declarations provided by DemDeb */


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

/* assign number to the debounce methods = refference for predebounce function table              */
#define      TIME_IN_ROW              0u
#define      EVENT_IN_ROW             1u
#define      TIME_UP_DOWN             2u
#define      EVENT_UP_DOWN            3u
#define      TIME_UP_DOWN_SMALL       4u
#define      EVENT_UP_DOWN_SMALL      5u
#define      TIME_IN_ROW_SMALL        6u
#define      EVENT_IN_ROW_SMALL       7u
#define      NO_DEBOUNCE              8u
#define      NATIVE                   8u

/* Number of DDRC - DemDeb debounced events, i.e. without MonInternal */
#define DDRC_CT_ARDEB ((DDRC_CT_ARTIME_DEB) + (DDRC_CT_ARCOUNTER_DEB) + (DDRC_CT_ARCTRBASECLASS_DEB))
#define DDRC_CT_ARDEB_U16BITS (((DDRC_CT_ARDEB) /16) +1)


/***************************************************************************************************
 * Definitions for handling the status/timer ram of small debouncings
 ***************************************************************************************************
 */
/* Reference to assigned 16bit Ram value; count the 32 bit timers twice for index                 */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define ctPreDebSmall(numCheck)  (DSM_ctPreDebSm[(numCheck) - (uint)(DSM_ctCfgPreDebEvntUDMax)])

/* Last result is coded in Bit 15 = MSB */
#define DSM_CHECK_DEBSM_LAST_RES_POS               15u
/* Tested status is coded in Bit 14  */
#define DSM_CHECK_DEBSM_TESTED_POS                 14u
/* Test debouncing active is coded in Bit 13  */
#define DSM_CHECK_DEBSM_TEST_ACT_POS               13u
/* Maximum timer value and at the same time timer Mask (the bits 0 - 12) */
#define DSM_CHECK_DEBSM_TI_MAX                     0x1FFFu
/* Maximum timer value using up down debounce method */
#define DSM_CHECK_DEBSM_TI_UD_MAX                  0x7FFu

/* Mask to see only LAST_RES and TEST_ACT bit */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_CHECK_DEBSM_LAST_RES_TEST_ACT_MSK ((uint16)(1uL << DSM_CHECK_DEBSM_LAST_RES_POS)|(uint16)(1uL << DSM_CHECK_DEBSM_TEST_ACT_POS))

/* convert difference time to timer resolution (/1000 = int resolution equal to 1ms */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSMDRC_CnvUS2SmRes(tiUs)           ((uint) ((tiUs) / 1000uL))

/* convert timer resolution to us (*1000 = int resolution equal to 1ms */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSMDRC_CnvDebSm2usRes(tiDeb)            ((tiDeb) * 1000uL)

/* convert calibration parameter resolution (10 ms) to internal resolution (1ms) */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSMDRC_CnvCal2SmRes(tiCal)          ((uint32)(tiCal) * 10u)

/* Extract, set and clear contens from loacal copy of status/timer 16 bit value */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define GetDebSmLastRes(stLocal)      ((uint16)((stLocal) >>  (DSM_CHECK_DEBSM_LAST_RES_POS)))

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define GetDebSmTst(stLocal)          ((uint16)(((stLocal) >>  (DSM_CHECK_DEBSM_TESTED_POS)) & 0x01u   ))

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define GetDebSmTstAct(stLocal)       ((uint16)(((stLocal) >>  (DSM_CHECK_DEBSM_TEST_ACT_POS)) & 0x01u  ))

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define GetDebSmTi(stLocal)           ((uint16)((stLocal)  &   (DSM_CHECK_DEBSM_TI_MAX)))

/* Write back macros */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define SetDebSmLastRes(stLocal)      ((stLocal)  |=  (uint16)(0x01uL << (DSM_CHECK_DEBSM_LAST_RES_POS)))
/* set the tested status to finished */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define SetDebSmTst(stLocal)          ((stLocal)  |=  (uint16)(0x01uL << (DSM_CHECK_DEBSM_TESTED_POS)))
/* Set the test active status to active */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define SetDebSmTstAct(stLocal)       ((stLocal)  |=  (uint16)(0x01uL << (DSM_CHECK_DEBSM_TEST_ACT_POS)))

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define ClrDebSmLastRes(stLocal)      ((stLocal)  &= (uint16)(~(0x01uL << (DSM_CHECK_DEBSM_LAST_RES_POS))))

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define ClrDebSmTst(stLocal)          ((stLocal)  &= (uint16)(~(0x01uL << (DSM_CHECK_DEBSM_TESTED_POS))))

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define ClrDebSmTstAct(stLocal)       ((stLocal)  &= (uint16)(~(0x01uL << (DSM_CHECK_DEBSM_TEST_ACT_POS))))

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define CpyDebSmTi(stLocal, tiVal)   ((stLocal) = (uint16)((stLocal) & (uint16)(~(DSM_CHECK_DEBSM_TI_MAX))) | ((uint16)(tiVal)))

/***************************************************************************************************
 * Definitions for handling the status/timer ram of 32 bit debouncings
 ***************************************************************************************************
 */
/* Reference to assigned 32bit Ram value; cast to 32 bit (variable is declared 16 bit because this
   array is used for 16 and 32 bit debouncings                  */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define ctPreDeb(numCheck)  (DSM_ctPreDeb[(numCheck)])

/* Last result is coded in Bit 31 = MSB */
#define DSM_CHECK_DEB_LAST_RES_POS               31uL
/* Tested status is coded in Bit 30  */
#define DSM_CHECK_DEB_TESTED_POS                 30uL
/* Test debouncing active is coded in Bit 29  */
#define DSM_CHECK_DEB_TEST_ACT_POS               29uL
/* Maximum timer value and at the same time timer Mask (the bits 0 - 28) */
#define DSM_CHECK_DEB_TI_MAX                     0x1FFFFFFFuL

/* Mask to see only LAST_RES and TEST_ACT bit */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_CHECK_DEB_LAST_RES_TEST_ACT_MSK      ((1uL << DSM_CHECK_DEB_LAST_RES_POS)|(1uL << DSM_CHECK_DEB_TEST_ACT_POS))

/* convert difference time to timer resolution (/10 = int resolution equal to 10 us */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSMDRC_CnvUS2Res(tiUs)                   ((tiUs) /10uL)

/* convert timer resolution to us (*10 = int resolution equal to 10us */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSMDRC_CnvDeb2usRes(tiDeb)            ((tiDeb) * 10uL)

/* convert calibration parameter resolution (10 ms) to internal resolution (10 us) */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSMDRC_CnvCal2Res(tiCal)          ((uint32)(tiCal) * 1000uL)

/* Extract, set and clear contens from loacal copy of status/timer 16 bit value */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define GetDebLastRes(stLocal)      ((stLocal) >> (DSM_CHECK_DEB_LAST_RES_POS)) 

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define GetDebTst(stLocal)          (((stLocal) >> (DSM_CHECK_DEB_TESTED_POS)) & 0x01uL   )

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define GetDebTstAct(stLocal)       (((stLocal) >> (DSM_CHECK_DEB_TEST_ACT_POS)) & 0x01uL   )

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define GetDebTi(stLocal)           ((stLocal)  &  (DSM_CHECK_DEB_TI_MAX))

/* Write back macros */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define SetDebLastRes(stLocal)      ((stLocal)  |= (0x01uL << (DSM_CHECK_DEB_LAST_RES_POS)))
/* set the tested status to finished */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define SetDebTst(stLocal)          ((stLocal)  |= (0x01uL << (DSM_CHECK_DEB_TESTED_POS)))
/* Set the test active status to active */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define SetDebTstAct(stLocal)       ((stLocal)  |= (0x01uL << (DSM_CHECK_DEB_TEST_ACT_POS)))

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define ClrDebLastRes(stLocal)      ((stLocal)  &= ~(0x01uL << (DSM_CHECK_DEB_LAST_RES_POS)))

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define ClrDebTst(stLocal)          ((stLocal)  &= ~(0x01uL << (DSM_CHECK_DEB_TESTED_POS)))

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define ClrDebTstAct(stLocal)       ((stLocal) &= ~(0x01uL << (DSM_CHECK_DEB_TEST_ACT_POS)))

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define CpyDebTi(stLocal, tiVal)    ((stLocal) = ((stLocal) &  ~(DSM_CHECK_DEB_TI_MAX)) | (tiVal))


/* Access to Application parameters */
/* Array DSM_PreDebCalRef_CSTR contains one element per debounced check with same order. Each
   element contains the index which reffers to the assigned debounce parameters within the
   structure DSM_PreDebCal_G  if this structure is treated as an array by casting it */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define GetDebToDef(numCheck) (DDRC_adDebCal[((DSM_PreDebCalRef_CSTR [(numCheck)] *2u) + 1u)])

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define GetDebToOk(numCheck) (DDRC_adDebCal[((DSM_PreDebCalRef_CSTR [(numCheck)]) * 2u)])

/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define GetDebRatio(numCheck) (DDRC_adDebRatioCal[(DSM_PreDebCalRef_CSTR [(numCheck)])])


/* conversion of calibration resolution into us */
/* MISRA RULE 4.9 VIOLATION: MACRO is more efficient than function in this case */
#define DSMDRC_CnvCal2usRes(tiCal)          ((tiCal) * 10000uL)


/*
 ***************************************************************************************************
 * Variable Prototypes
 ***************************************************************************************************
 */


/* Arrays with RAM for the debouncings */

__PRAGMA_USE__dsm__1_5ms__RAM__arr32__START
/* for 32 bit normal debouncing */
extern uint32 DSM_ctPreDeb[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr32__END

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
/* for 16 bit small debouncings */
extern uint16 DSM_ctPreDebSm[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

__PRAGMA_USE__dsm__1_5ms__constant__arr16__START
/* Array with one element per fault check which contains the index of the assigned debouncing */
extern const uint16 DSM_PreDebCalRef_CSTR [] ;
__PRAGMA_USE__dsm__1_5ms__constant__arr16__END

extern uint (*const DSM_PreDebFunc[]) ( DSM_DFCType CName,
                                        uint stResult,
                                        uint stAttrib,
                                        uint32 tiDiff);

extern const uint16 * DDRC_adDebCal;          /* pointer to debounce calibration values           */
extern const uint8  * DDRC_adDebRatioCal;     /* pointer to debounce ratio calibration values     */

__PRAGMA_USE__dsm__50ms_1s__RAM__x16__START
extern uint16 DSM_xTabVersion;          /* signature of DSM tables                                */
__PRAGMA_USE__dsm__50ms_1s__RAM__x16__END

/* for 32 bit normal debouncing */
MEMLAY_USE_ENVRAM(extern uint32, DSM_ctPreDebEnvram[DDRC_CT_MULCYCL_DEB]);
/* for 16 bit small debouncings */
MEMLAY_USE_ENVRAM(extern uint16, DSM_ctPreDebSmEnvram[DDRC_CT_MULCYCL_DEBSM]);


 /*
 ***************************************************************************************************
 * internal function prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
uint DSM_DebNative
    (
        DSM_DFCType CName /* Reference for Check */
      , uint        stResult
      , uint        stAttrib
      , uint32      tiDiff
    );

void DSM_ArDebRepCheck(
        DSM_DFCType CName
       ,Dem_EventStatusType stResult
);

void DSM_ArDebResetDebounce(
        DSM_DFCType CName
);

void DDRC_Proc_ArDebMainFunction_10ms(void);

bool DSM_ArDebPassDfcRprt(
        DSM_DFCType CName,
        sint16 ctDebLvlOld,
        sint16 ctDebLvlNew,
        Dem_EventStatusType stResult,
        Dem_EventStatusType stLstRprtEveOld,
        Dem_EventStatusType stLstRprtEveNew
);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DDRC_Proc (void);
__PRAGMA_USE__CODE__dsm__LowSpeed__END

__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DSM_DebEnvRamWrite(void);
__PRAGMA_USE__CODE__dsm__LowSpeed__END

#endif

