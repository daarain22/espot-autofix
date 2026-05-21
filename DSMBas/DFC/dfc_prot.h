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

#ifndef _DFC_PROT_H
#define _DFC_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 *              DSM - fault check status array definition
 *              Definition of the status array data
 *              Data types and access macros
 *
 * \scope           INTERN
 ***************************************************************************************************
 */
#include "Rte_Dem_Type.h" /* provides Dem_EventStatusType */
#include "dfc_demdeb_share.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#define DSM_NO_MULCYCLE_DEB (0xFFFF)
#define DSM_NO_INITMONITOR_CALLBACK (0xFFFF)
#define DSM_DEB_LARGE   (0)
#define DSM_DEB_SMALL   (1)
#define DSM_DEB_AUTOSAR (2)
#define DSM_DEB_NATIVE  (3)


/* Set macros = copy of value into destination, direct values are handled partly by preprocessor  */
/**************************************************************************************************/

/* Macros used for Final flag */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_GetStFinal(idxDFC)  (((DFC_stFinal[((idxDFC) >> 4u)]) >> ((idxDFC) & 0xFu)) & 0x01)

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_setStFinal(idxDFC)  ((DFC_stFinal[((idxDFC) >> 4u)]) |= (uint16)(1 << ((idxDFC) & 0xFu)))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_clrStFinal(idxDFC)  ((DFC_stFinal[((idxDFC) >> 4u)]) &=  (uint16)(~((uint)(1 << ((idxDFC) & 0xFu)))))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_clrStFinalWrd(idx)  (DFC_stFinal[(idx)] = 0)


/* Macros used for Mem flag */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_GetStMem(idxDFC)    (((DFC_stMem[((idxDFC) >> 4u)]) >> ((idxDFC) & 0xFu)) & 0x01)

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_setStMem(idxDFC)    ((DFC_stMem[((idxDFC) >> 4u)]) |= (uint16)(1 << ((idxDFC) & 0xFu)))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_clrStMem(idxDFC)    ((DFC_stMem[((idxDFC) >> 4u)]) &=  (uint16)(~((uint)(1 << ((idxDFC) & 0xFu)))))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_clrStMemWrd(idx)    (DFC_stMem[(idx)] = 0)


/* Macros used for Rdy flag */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_GetStRdy(idxDFC)    (((DFC_stRdy[((idxDFC) >> 4u)]) >> ((idxDFC) & 0xFu)) & 0x01)

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_setStRdy(idxDFC)    ((DFC_stRdy[((idxDFC) >> 4u)]) |= (uint16)(1 << ((idxDFC) & 0xFu)))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_clrStRdy(idxDFC)    ((DFC_stRdy[((idxDFC) >> 4u)]) &=  (uint16)(~((uint)(1 << ((idxDFC) & 0xFu)))))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_clrStRdyWrd(idx)    (DFC_stRdy[(idx)] = 0)


/* Macros used for DcyTransition flag.
 * Since the DFC-transitions are processed sequentially a single index variable is sufficient.
 * The status is only valid for idxDFC > 0 (0 means DFC_Unused anyway) during reInit and FCM clear */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_GetStTripTran(idxDFC) ((uint16)(idxDFC) <= DFC_idxTripTran)

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_SetStTripTran(idxDFC) (DFC_idxTripTran = (uint16)(idxDFC))


/**************************************************************************************************/
/* Macros for access to the reported values (simple values, not in the structure)                 */
/**************************************************************************************************/
/* internal fault status */

/* Defines for the arguments of dfc interface */
/* Fault levels */
#define   DSM_FAULT_INT_PERCENT_00      0u
#define   DSM_FAULT_INT_PERCENT_25      1u
#define   DSM_FAULT_INT_PERCENT_50      2u
#define   DSM_FAULT_INT_PERCENT_100     3u

/* MSB of 4 bit value = fault state for debouncing external representation */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetRepBoolCheckRes(stFault)    ((uint)(((stFault) & 0x8u) > 0u))

/* get fault level from DFC status in external representation */
/* 0% 00 -> 0000, 25% 01 -> 0100, 50% 10 -> 1000, 100% 11 -> 1100 */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DSM_GetSFCExtFL(stCheck) ((uint)(((uint)(stCheck) & DSM_ST_CHECK_INT_FAULT_MSK) << 2u))


/* maximum number of DFCs to be handled in reInit step */
#define DFC_REINIT_MAX_DFC_PER_STEP 300u

/* reInit markers for DINH and ResponseOnEvent */
#define DFC_NOCHNG          0u
#define DFC_ERR2OK          1u
#define DFC_ERR2OK_ACT      2u

/**************************************************************************************************/
/* Init of TestNotPassedSince DFC bits                                                            */
/**************************************************************************************************/
#define DFC_TNPSC_INIT 0xFFFF


/* Macros used for Test Not Passed Since Current Power Up */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_getStTnpsCPU(Offset) (((DFC_stTnpsCPU[((Offset) >> 4u)]) >> ((Offset) & 0xFu)) & 0x01)

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_setStTnpsCPU(Offset) ((DFC_stTnpsCPU[((Offset) >> 4u)]) |= (uint16)(1 << ((Offset) & 0xFu)))

/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_clrStTnpsCPU(Offset) ((DFC_stTnpsCPU[((Offset) >> 4u)]) &= (uint16)(~((uint)(1 << ((Offset) & 0xFu)))))


/* disable mask for unused DFCs to set the cycle flag in the init process */
#define DSM_SetZDisblMsk DFC_DISBL_MSK_DFC_UNUSED_MSK


/* access macros for DFC_stUnCfmdThisKeyOnCyc arrays (of datatype uint32) */
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_getStUnCfmdThisKeyOnCyc(numChk) (((DFC_stUnCfmdThisKeyOnCyc[((numChk)/32)])>>((numChk)%32)) & 0x01u)
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_setStUnCfmdThisKeyOnCyc(numChk) (( DFC_stUnCfmdThisKeyOnCyc[((numChk)/32)]) |=  (0x01u<<((numChk)%32)))
/* MISRA RULE 19.7 VIOLATION: MACRO is more efficient than function in this case */
#define DFC_clrStUnCfmdThisKeyOnCyc(numChk) (( DFC_stUnCfmdThisKeyOnCyc[((numChk)/32)]) &= ~(0x01u<<((numChk)%32)))

/* Layout of bit coded stDebState (used if DSMCONF_SUP_DFC_STUNCFMDTHISKEYONCYC == 1):

   7 6 5 4 3 2 1 0
   | | | | | | |  \_ FLT (current Fault >= 8)
   | | | | | |  \___ old DA
   | | | | |  \_____ old TST
   | | | |  \_______ old LDF
   | | |  \_________ new DA
   | |  \___________ new TST
   |  \_____________ new LDF
    \_______________ currently not used
*/
#define DEB_STATE_FLT_MSK      0x01u
#define DEB_STATE_DA_OLD_MSK   0x02u
#define DEB_STATE_TST_OLD_MSK  0x04u
#define DEB_STATE_LDF_OLD_MSK  0x08u
#define DEB_STATE_DA_NEW_MSK   0x10u
#define DEB_STATE_TST_NEW_MSK  0x20u
#define DEB_STATE_LDF_NEW_MSK  0x40u

/* Masks for determining the debounce state */

/* all relevant bits for First Debounced OK due to rising tested (!LDFNew | !FLT | TstNew | !TstOld) detection */
#define DEB_STATE_FIRST_DEBOUNCED_OK_RISING_TST_EVAL_MSK (DEB_STATE_LDF_NEW_MSK | DEB_STATE_FLT_MSK | DEB_STATE_TST_NEW_MSK | DEB_STATE_TST_OLD_MSK)
/* First Debounced OK due to rising tested (!LDFNew | !FLT | TstNew | !TstOld) */
#define DEB_STATE_FIRST_DEBOUNCED_OK_RISING_TST_VALUE (DEB_STATE_TST_NEW_MSK)

/* all relevant bits for First Debounced OK due to falling LDF (!LDFNew | LDFOld | TstNew) detection */
#define DEB_STATE_FIRST_DEBOUNCED_OK_FALLING_LDF_EVAL_MSK (DEB_STATE_LDF_NEW_MSK | DEB_STATE_LDF_OLD_MSK | DEB_STATE_TST_NEW_MSK)
/* First Debounced OK due to falling LDF (!LDFNew | LDFOld | TstNew) */
#define DEB_STATE_FIRST_DEBOUNCED_OK_FALLING_LDF_VALUE (DEB_STATE_LDF_OLD_MSK | DEB_STATE_TST_NEW_MSK)

/* all relevant bits for First Debounced OK after incomplete debouncing towards fault while tested (!LDFNew | !FLT | TstOld | !DANew | DAOld) detection */
#define DEB_STATE_FIRST_DEBOUNCED_OK_INCMPL_FAILED_DEB_EVAL_MSK (DEB_STATE_LDF_NEW_MSK | DEB_STATE_FLT_MSK | DEB_STATE_TST_OLD_MSK | DEB_STATE_DA_NEW_MSK | DEB_STATE_DA_OLD_MSK)
/* First Debounced OK after incomplete debouncing towards fault while tested (!LDFNew | !FLT | TstOld | !DANew | DAOld) */
#define DEB_STATE_FIRST_DEBOUNCED_OK_INCMPL_FAILED_DEB_VALUE (DEB_STATE_TST_OLD_MSK | DEB_STATE_DA_OLD_MSK)

/* all relevant bits for Debounce Towards Fault (!LDFNew | Flt) detection */
#define DEB_STATE_DEB_TOWARDS_FAILED_EVAL_MSK (DEB_STATE_LDF_NEW_MSK | DEB_STATE_FLT_MSK)
/* Debounce Towards Fault (!LDFNew | Flt) */
#define DEB_STATE_DEB_TOWARDS_FAILED_VALUE (DEB_STATE_FLT_MSK)

/* all relevant bits for First Debounced Failed due to rising tested (LDFNew | FLT | TstNew | !TstOld) detection */
#define DEB_STATE_FIRST_DEBOUNCED_FAILED_RISING_TST_EVAL_MSK (DEB_STATE_LDF_NEW_MSK | DEB_STATE_FLT_MSK | DEB_STATE_TST_NEW_MSK | DEB_STATE_TST_OLD_MSK)
/* First Debounced Failed due to rising tested (LDFNew | FLT | TstNew | !TstOld) */
#define DEB_STATE_FIRST_DEBOUNCED_FAILED_RISING_TST_VALUE (DEB_STATE_LDF_NEW_MSK | DEB_STATE_FLT_MSK | DEB_STATE_TST_NEW_MSK)

/* all relevant bits for First Debounced Failed due to rising LDF (LDFNew | !LDFOld | TstNew) detection */
#define DEB_STATE_FIRST_DEBOUNCED_FAILED_RISING_LDF_EVAL_MSK (DEB_STATE_LDF_NEW_MSK | DEB_STATE_LDF_OLD_MSK | DEB_STATE_TST_NEW_MSK)
/* First Debounced Failed due to rising LDF (LDFNew | !LDFOld | TstNew) */
#define DEB_STATE_FIRST_DEBOUNCED_FAILED_RISING_LDF_VALUE (DEB_STATE_LDF_NEW_MSK | DEB_STATE_TST_NEW_MSK)

/* all relevant bits for Tested Debouncing while Failed (LDFNew | Flt | !TstNew) detection */
#define DEB_STATE_TSTDEB_WHILE_FAILED_EVAL_MSK (DEB_STATE_LDF_NEW_MSK | DEB_STATE_FLT_MSK | DEB_STATE_TST_NEW_MSK)
/* Tested Debouncing while Failed (LDFNew | Flt | !TstNew) */
#define DEB_STATE_TSTDEB_WHILE_FAILED_VALUE (DEB_STATE_LDF_NEW_MSK | DEB_STATE_FLT_MSK)


/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

__PRAGMA_USE__dsm__1_5ms__RAM__x16__START
/* Temporary message containing the number of DFCs Tested. */
extern uint16 DFC_ctTstdTmp;
extern uint16 DFC_idxTripTran;
__PRAGMA_USE__dsm__1_5ms__RAM__x16__END

__PRAGMA_USE__dsm__1_5ms__constant__x16__START
/* total count of dfcs meaning last valid index + 1 */
extern const uint16 DSM_ctCfgDFCMax ;
__PRAGMA_USE__dsm__1_5ms__constant__x16__END

/* additional bit array for memory status */
MEMLAY_USE_ENVRAM(extern uint16, DFC_stMem[]);
/* additional bit array for PID01 readiness flags */
MEMLAY_USE_ENVRAM(extern uint16, DFC_stRdy[]);

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
/* Collection message array for testNotPassedSinceCurrentPowerUp */
extern uint16 DFC_stTnpsCPU[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

__PRAGMA_USE__dsm__1_5ms__RAM__arr16__START
/* additional bit array for final flags */
extern uint16 DFC_stFinal[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr16__END

__PRAGMA_USE__dsm__1_5ms__RAM__arr32__START
/* additional bit array for Unconfirmed This Cycle flags */
extern uint32 DFC_stUnCfmdThisKeyOnCyc[];
__PRAGMA_USE__dsm__1_5ms__RAM__arr32__END

__PRAGMA_USE__dsm__50ms_1s__constant__arr16__START
extern const uint16 DSM_idxDebEnvram[];
extern const uint16 DSM_idxInitMonEvtFunc[];
__PRAGMA_USE__dsm__50ms_1s__constant__arr16__END

/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

__PRAGMA_USE__CODE__dsm__LowSpeed__START
void DFC_MeasProc(void);
__PRAGMA_USE__CODE__dsm__LowSpeed__END
__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DSMDFC_Init(void);
void DFC_CntCllsn(uint32* glbCnt, uint32* locCnt, uint16 numDfc);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

__PRAGMA_USE__CODE__dsm__HighSpeed__START
bool DSM_RepCheckInt
    (
        DSM_DFCType CName,
        uint        stResult,
        uint        stTst,
        uint        stDeb,
        uint        stAttrib,
        bool        writeDdrc,
        uint32      stDdrcOld,
        uint32      stDdrcNew,
        Dem_EventStatusType stLstRprtEveOld,
        Dem_EventStatusType stLstRprtEveNew
    );
void DFC_ReInitDfcSerialized(uint16 numDfc);
uint8 DFC_GetDfcDebType(uint16 numDfc);
uint32 DFC_GetReInitDebStLarge(uint16 numDfc, uint32 oldDebCntr);
uint16 DFC_GetReInitDebStSmall(uint16 numDfc, uint16 oldDebCntrSm);
uint32 DFC_GetClrDebStLarge(uint16 numDfc, bool stLDF);
uint16 DFC_GetClrDebStSmall(uint16 numDfc, bool stLDF);
uint16 DFC_GetDebEnvramIdx(uint16 numDfc);
uint16 DFC_GetInitMonEvtFuncIdx(uint16 numDfc);

void DFC_ClrAllDfcInNewTrip(void);
__PRAGMA_USE__CODE__dsm__HighSpeed__END

__PRAGMA_USE__CODE__dsm__NormalSpeed__START
void DFC_DisblMskPtrInit(void);
__PRAGMA_USE__CODE__dsm__NormalSpeed__END

#endif
