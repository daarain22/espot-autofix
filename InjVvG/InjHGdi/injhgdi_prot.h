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

#ifndef _INJHGDI_PROT_H
#define _INJHGDI_PROT_H

#include "cdshdg_gtmlib.h"
#include "injhgdi_conf.h"
#include "injhgdi.h"
#include "rba_Gtm.h"

/* macro to be used, if parameters are not evaluated by MCS pulse function */
#define PARAM_NOT_USED 0u

typedef enum
{
    INJHGDI_EVST_PENDING = 0,
    INJHGDI_EVST_ACTIVE = 1,
    INJHGDI_EVST_LOCKED = 2,
    INJHGDI_EVST_IDLE = 3
} InjHGdi_InjEvtSt_e;

typedef enum
{
    INJHGDI_MODE_INI = 0,
    INJHGDI_MODE_RUN = 1
} InjHGdi_InjMode_e;

typedef enum
{
    INJHGDI_EVIDX_IDLE0 = 0,
    INJHGDI_EVIDX_IDLE1 = 1,
    INJHGDI_EVIDX_PENDING0 = 2,
    INJHGDI_EVIDX_PENDING1 = 3,
    INJHGDI_EVIDX_ACTIVE0 = 4,
    INJHGDI_EVIDX_ACTIVE1 = 5,
    INJHGDI_EVIDX_MAXNUM = 6
} InjHGdi_EVIDX_e;

typedef enum
{
    INJHGDI_GDI,
    INJHGDI_PFI,
    INJHGDI_NUMUNIT
} InjHGdi_InjTyp_e;

typedef struct
{
    uint8 numMaxInj;
    uint8 numMaxCapInj;
    uint8 numChl;
    rba_Gtm_AtomId_ten ATOMBasisId;
    rba_Gtm_McsId_ten MCSBasisId;
    uint32 tBoost;
    uint32 InjMinOffTime;
} InjHGdi_DrvConst_t;

typedef struct
{
    uint32 valCapP2A_CCU0;
    uint32 valCapP2A_CCU1;
    uint32 valCapA2L_CCU0;
    uint32 valCapA2L_CCU1;
    uint32 valCapL2I_CCU0;
    uint32 valCapL2I_CCU1;
} InjHGdi_MCSStoreData_t;

typedef struct
{
    sint32 injId;
    uint32 chl;
    uint32 InjHGdi_InjDta[INJHGDI_EVIDX_MAXNUM];
} InjHGdi_InjData_t;

typedef struct
{
    /* Injection scheme (GDI or PFI) */
    InjHGdi_InjTyp_e InjTyp;
} InjHGdi_ChlConst_t;


typedef struct
{
    InjHGdi_DrvConst_t InjHGdi_DrvConst;
    InjHGdi_ChlConst_t InjHGdi_ChlConst[INJHGDI_NUMCHL];
} InjHGdi_Const_t;

typedef struct
{
    sint8  injId;
    uint8  injChl;
    uint8  injBnk;
    uint32 InjTi;
    uint32 InjTiCorr;
} InjHGdi_CvoData_t;

typedef struct
{
    sint8 idxNextInj;
    sint8 injId;
    uint8 idxCapVal;
    uint8 IdleCtr;
    uint8 numAvailableApplChl;
    uint32 tBoost;
    uint32 numAbortedInj;
    uint32 numStartedInj;
    uint32 numStartedInjOld;
    uint32 numFinishedInj;
    uint32 latestTimeStamp;
    uint32 InjHGdi_TrgFktLock;
    uint32 InjHGdi_RecalcFkt;
    uint32 InjPreRunTime;
    InjHGdi_CvoData_t InjHGdi_CvoData;
} InjHGdi_DrvData_t;

typedef struct
{
    uint32 AgAbort;
    InjHGdi_InjMode_e mode;
    InjHGdi_InjEvtSt_e state;
    uint32 numStartedInj;
    uint32 numFinishedInj;
    /* unit number of the used MCS */
    uint8 numMCS;
    /* channel number of the used MCS */
    uint8 numMCSChl;
    /* unit number of the used ATOM */
    uint8 numATOM;
    /* channel number of the used ATOM */
    uint8 numATOMChl;
    /* MCS write slot [0..23] */
    uint8 MCSWrSlot;
    /* ARU write address of the used ATOM */
    uint32 ATOMARUWr_p;
    /* ARU write address of the used MCS */
    uint8 MCSARUWr_p;
    /* complementary channel of the injection bank */
    sint8 cplChl;
} InjHGdi_ChlData_t;

/* data type as return value for aquiring captured MCS data */
typedef struct
{
    /* injection ID */
    sint8 injId;
    /* angle in CCU1 angle ticks at the begin of the injection */
    uint32 valAgBg;
    /* time in CCU0 time ticks at the begin of the injection */
    uint32 valTBg;
    /* time in CCU0 time ticks at the end of the injection */
    uint32 valTEnd;
} InjHGdi_InjCapCCUData_t;

typedef struct
{
    InjHGdi_DrvData_t InjHGdi_DrvData;
    InjHGdi_ChlData_t InjHGdi_ChlData[INJHGDI_NUMCHL];
    InjHGdi_InjData_t InjHGdi_InjData[INJHGDI_NUMMAXINJ];
    InjHGdi_InjCapCCUData_t InjHGdi_InjCapCCUData[INJHGDI_NUMMAXCAPINJ];
} InjHGdi_Data_t;

/* structure to keep pointer to MCS ram */
typedef struct
{
    CDShdg_GTMLib_ChlMCSRam_t* InjHGdi_MCSChlData[INJHGDI_NUMCHL];
    InjHGdi_InjData_t* InjHGdi_MCSInjData[INJHGDI_NUMCHL];
    InjHGdi_MCSStoreData_t* InjHGdi_MCSStoreData[INJHGDI_NUMCHL];
} InjHGdi_MCSData_t;

/************************************************************************************************
                               IR                                           IR                      IR
EvSt   IDLE          PENDING     INJHGDI_EVST_ACTIVE                           INJHGDI_EVST_LOCKED         IDLE
                               +--------------------------------------------+
                               |                                            |
                     ----------+                                            +------------------------+----------
                            EVENT1x                                      EVENT2x                  EVENT3x
                          (booster time)                              injection time           valve lock time
                           start angle                                 (abort angle)

*************************************************************************************************/

/* set up begin angle of the injection and booster time */
/* compose the first 32-bit value of the event / set up time events on CCU0 */
/* MISRA RULE 12.9 VIOLATION: Function-like macro is the best solution here */
#define INJHGDI_EVENT10(INJHGDI_PARAM) CDSHDG_GTMLIB_SEQUENCE_PART0       \
                                     ( CDSHDG_GTMLIB_CMPABSREL_ABS,       \
                                       CDSHDG_GTMLIB_OUTLVL_LOW,          \
                                       CDSHDG_GTMLIB_MODE_TI_AND_AG,      \
                                       INJHGDI_PARAM )

/* compose the second 32-bit value of the event / set up angle events on CCU1 */
/* MISRA RULE 12.9 VIOLATION: Function-like macro is the best solution here */
#define INJHGDI_EVENT11(INJHGDI_PARAM) CDSHDG_GTMLIB_SEQUENCE_PART1       \
                                     ( CDSHDG_GTMLIB_PLSEND_NO,           \
                                       CDSHDG_GTMLIB_CMPABSREL_ABS,       \
                                       CDSHDG_GTMLIB_ENUPD_NO,            \
                                       CDSHDG_GTMLIB_ENIR_CCU1,           \
                                       CDSHDG_GTMLIB_PERFORMEVT,          \
                                       CDSHDG_GTMLIB_SAVECAPVAL_YES,      \
                                       INJHGDI_PARAM )

/*************************************************************************************************/
/* set up injection time and abort angle parallel, output level:low */

/* consider the abort angle */
/* compose the first 32-bit value of the event / set up time events on CCU0 */
/* MISRA RULE 12.9 VIOLATION: Function-like macro is the best solution here */
#define INJHGDI_EVENT20(INJHGDI_PARAM) CDSHDG_GTMLIB_SEQUENCE_PART0       \
                                     ( CDSHDG_GTMLIB_CMPABSREL_RELTI,     \
                                       CDSHDG_GTMLIB_OUTLVL_HIGH,         \
                                       CDSHDG_GTMLIB_MODE_TI_OR_AG,       \
                                       INJHGDI_PARAM )

/* compose the second 32-bit value of the event / set up angle events on CCU1 */
/* MISRA RULE 12.9 VIOLATION: Function-like macro is the best solution here */
#define INJHGDI_EVENT21(INJHGDI_PARAM) CDSHDG_GTMLIB_SEQUENCE_PART1       \
                                     ( CDSHDG_GTMLIB_PLSEND_NO,           \
                                       CDSHDG_GTMLIB_CMPABSREL_ABS,       \
                                       CDSHDG_GTMLIB_ENUPD_YES,           \
                                       CDSHDG_GTMLIB_ENIR_CCU0AND1,       \
                                       CDSHDG_GTMLIB_PERFORMEVT,          \
                                       CDSHDG_GTMLIB_SAVECAPVAL_YES,      \
                                       INJHGDI_PARAM )

/* do not consider the abort angle */
/* compose the first 32-bit value of the event / set up time events on CCU0 */
/* MISRA RULE 12.9 VIOLATION: Function-like macro is the best solution here */
#define INJHGDI_EVENT22(INJHGDI_PARAM) CDSHDG_GTMLIB_SEQUENCE_PART0       \
                                     ( CDSHDG_GTMLIB_CMPABSREL_RELTI,     \
                                       CDSHDG_GTMLIB_OUTLVL_HIGH,         \
                                       CDSHDG_GTMLIB_MODE_TI,             \
                                       INJHGDI_PARAM )

/* compose the second 32-bit value of the event / set up angle events on CCU1 */
/* MISRA RULE 12.9 VIOLATION: Function-like macro is the best solution here */
#define INJHGDI_EVENT23(INJHGDI_PARAM) CDSHDG_GTMLIB_SEQUENCE_PART1       \
                                     ( CDSHDG_GTMLIB_PLSEND_NO,           \
                                       CDSHDG_GTMLIB_NO_RELEVANCE,        \
                                       CDSHDG_GTMLIB_ENUPD_YES,           \
                                       CDSHDG_GTMLIB_ENIR_CCU0,           \
                                       CDSHDG_GTMLIB_PERFORMEVT,          \
                                       CDSHDG_GTMLIB_SAVECAPVAL_YES,      \
                                       INJHGDI_PARAM )

/*************************************************************************************************/
/* set up valve lock time, generate an interrupt, output level:low  */
/* compose the first 32-bit value of the event / set up time events on CCU0 */
/* MISRA RULE 12.9 VIOLATION: Function-like macro is the best solution here */
#define INJHGDI_EVENT30(INJHGDI_PARAM) CDSHDG_GTMLIB_SEQUENCE_PART0       \
                                     ( CDSHDG_GTMLIB_CMPABSREL_RELTI,     \
                                       CDSHDG_GTMLIB_OUTLVL_HIGH,         \
                                       CDSHDG_GTMLIB_MODE_TI,             \
                                       INJHGDI_PARAM )

/* compose the second 32-bit value of the event / set up angle events on CCU1 */
/* MISRA RULE 12.9 VIOLATION: Function-like macro is the best solution here */
#define INJHGDI_EVENT31(INJHGDI_PARAM) CDSHDG_GTMLIB_SEQUENCE_PART1       \
                                     ( CDSHDG_GTMLIB_PLSEND_YES,          \
                                       CDSHDG_GTMLIB_NO_RELEVANCE,        \
                                       CDSHDG_GTMLIB_ENUPD_NO,            \
                                       CDSHDG_GTMLIB_ENIR_CCU0,           \
                                       CDSHDG_GTMLIB_PERFORMEVT,          \
                                       CDSHDG_GTMLIB_SAVECAPVAL_NO,       \
                                       INJHGDI_PARAM )

/* macro for actualisation of the injection time in a MCS sequence */
/* MISRA RULE 12.9 VIOLATION: Function-like macro is the best solution here */
#define INJHGDI_UPDTI(INJHGDI_PARAM, INJHGDI_EVTVAL)                                             \
(((INJHGDI_EVTVAL) & ~((uint32)CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK << CDSHDG_GTMLIB_EVTDTA_PARAMETER_POS)) \
| ((INJHGDI_PARAM) & ((uint32)CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK << CDSHDG_GTMLIB_EVTDTA_PARAMETER_POS)))

/***********************************/
/* extern declaration of variables */
/***********************************/
extern const InjHGdi_Const_t InjHGdi_Const;

/********************************************************************
 *   function to copy data from the CPU injection data buffer to the
 *   MCS injection data buffer
 ********************************************************************/
void InjHGdi_Inj_CopyDataCPU2MCS(uint8 chl, uint8 numInjIdx);

/********************************************************************
 *   function to update the booster time of an injection pulse sequence
 ********************************************************************/
void InjHGdi_Inj_SetSeqTBoost(InjHGdi_InjData_t* InjData, uint32 InjTBoost_u32);

/********************************************************************
 *   search the CPU injection data buffer for the next free entry
 ********************************************************************/
sint8 InjHGdi_Drv_SearchFreeBuff(void);

/********************************************************************
 *   search the next injection to be started
 ********************************************************************/
sint8 InjHGdi_Drv_SearchNextInj(uint32 AgAct_u32);

/********************************************************************
 *   function to be called by MCS injection channel interrupts
 ********************************************************************/
void InjHGdi_Chl_HWIR(uint8 InjChl);

/********************************************************************
 *   calculate the timestamp of the last finished injection on channel
 ********************************************************************/
void InjHGdi_Chl_CalcLatestTimeStamp(uint32 valCapP2A_CCU0);

/********************************************************************
 *   start a MCS channel
 ********************************************************************/
void InjHGdi_Chl_StartMCS(uint8 chl);

/********************************************************************
 *   stop a MCS channel
 ********************************************************************/
void InjHGdi_Chl_StopMCS(uint8 chl);

/********************************************************************
 *   calculate the TBU compare value value for the booster time
 ********************************************************************/
uint32 InjHGdi_Drv_CalcTBoost(void);

/********************************************************************
 *   set CPU state of the channel
 ********************************************************************/
void InjHGdi_Chl_SetState(uint8 chl);

/********************************************************************
 *   get CPU state of the channel
 ********************************************************************/
InjHGdi_InjEvtSt_e InjHGdi_Chl_GetState(uint8 chl);

/********************************************************************
 *   copy P2A time stamp to CPU buffer
 ********************************************************************/
uint8 InjHGdi_Inj_P2ACCU0Copy2CPU(uint8 chl, uint32 valCapP2A_CCU0);

/********************************************************************
 *   copy A2L time stamp to CPU buffer
 ********************************************************************/
uint8 InjHGdi_Inj_A2LCCU0Copy2CPU(uint8 chl);

/********************************************************************
 *   check if driver is still in mode INI and change it to mode RUN
 ********************************************************************/
void InjHGdi_Chl_ChgMode2RUN(uint8 chl);

#endif

