/* EasyCASE V6.5 23.09.2013 14:52:09 */
/* EasyCASE O
If=horizontal
LevelNumbers=yes
LineNumbers=no
Colors=16777215,605339,12582912,12632256,0,0,0,16711680,16711680,0,33023,32768,0,0,0,0,0,32768,12632256,255,65280,255,255,16711935
ScreenFont=Courier New,Standard,100,4,-13,0,400,0,0,0,0,0,0,3,2,1,49,96,96
PrinterFont=Courier New,Standard,80,4,-138,0,400,0,0,0,0,0,0,3,2,1,49,600,600
LastLevelId=2006 */
/* EasyCASE ( 2006
   Component driver fuel direct injection */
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
 * Administrative Information (automatically filled in by [N]estor)      *
 *************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 *************************************************************************
 * $Repository:$
 * $User______:$
 * $Date______:$
 * $Class_____:$
 * $Name______:$
 * $Variant___:$
 * $Revision__:$
 * $Type______:$
 * $State_____:$
 * $generated_:$
 *************************************************************************
 *
 * $FDEF______:%INJDDGDI 6.50$
 *
 *************************************************************************
 * Points to be taken into consideration when/if the module is modified:
 *
 * $LinkTo____:$
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/
#define     INJDDGDI_ModId      /* Module Identifier                     */
/* EasyCASE - */
/* Include Headerfiles                                                   */
/* ===================                                                   */
#include PROJECT_H

#include "injddgdi_dat.h"       /* DAMOS definitions and declarations  */
#include "injddgdi_msg.h"       /* MCOP definitions and declarations   */
#include <srvb.h>               /* Basic service library.              */
#include <cdrv_shared.h>        /* cdrv shared header                  */
#include <cdrv_memlay.h>        /* cdrv memory location                */
#include <injhgdi_prot.h>       /* injection hwe protected header      */
#include <injhgdi.h>            /* injection hwe header                */
#include <ivgdips.h>            /* injection power stage header        */
#include <epm.h>                /* epm public header                   */
#include <injddgdi_prot.h>      /* module protected header             */
#include <injddgdi.h>           /* module public header                */
#if (CVOCFG_SC > 0)
#include <ivgdictl_cvoadpn.h>   /* CVO header adaption                 */
#endif
#if (INJVLV_ATS_SY > 0)
#include <ats.h>                /* ATS specific header file            */
#endif
#if (SY_CNG > 0)
#include <injddcng.h>
#endif
#if (SY_GDIPFI > 0)
#include <injddpfi.h>
#endif
/* EasyCASE ( 53
   Declarations */
/* EasyCASE ( 561
   Process Declarations */
void injddgdi_Proc_SyncFirst(void);
/* EasyCASE - */
void injddgdi_Proc_10ms(void);
/* EasyCASE - */
void injddgdi_Proc_SyncS0(void);
/* EasyCASE - */
#if (INJTMNGDIAGPRS_SC > 0)
void injddgdi_Proc_1_SyncS0(void);
#endif /* (INJTMNGDIAGPRS_SC > 0) */
/* EasyCASE - */
#if (SY_GRDWOF > 0)     /* if SY_GRDWOF > 0, than 2. syncro is used */
void injddgdi_Proc_SyncS1(void);
#endif /* (SY_GRDWOF > 0) */
/* EasyCASE - */
#if (INJTMNGDIAGPRS_SC > 0)
static void injddgdi_StoreMeasData(uint8 cyl);
static sint16 injddgdi_calc_tv(uint8 numInj, uint8 cyl, sint32 tv_ti);
#endif /* (INJTMNGDIAGPRS_SC > 0) */
/* EasyCASE - */
/* Static functions */
/* EasyCASE - */
#if (INJVLV_ATS_SY > 0)
static void injddgdi_ats(void);
#endif
/* EasyCASE - */
#if ( (SY_HDST > 1) && (SY_STA > 0) )
/* Options "automatic start" and "high pressure start" */
/* EasyCASE - */
static void injddgdi_HPST_setModeGDI(void);
/* EasyCASE - */
#endif /* ( (SY_HDST > 1) && (SY_STA > 0) ) */
/* EasyCASE - */
static sint32 injddgdiSync(void);
/* EasyCASE - */
static void injddgdi_StoreData(uint8 cyl);
/* EasyCASE - */
static uint32 setInjection(uint8 cyl, sint32 phiTDC, injddgdi_pulseData_t *plsData,
        injddgdi_postPulseData_t *postPlsData);
/* EasyCASE - */
#if (DRCTSTRT_SY == 2)
static void setInjectionTimeBasedMDI (uint8 cyl, const injddgdi_pulseData_t *plsData, sint32 t_ref);
#endif
/* EasyCASE - */
#if (CVOCFG_SC > 0)
/* EasyCASE - */
static uint16 injddgdi_calcPauseTime(uint8 cyl, uint8 injnum);
/* EasyCASE - */
static uint16 injddgdi_getTiDesOpen(uint8 cyl, uint8 injno);
/* EasyCASE - */
static IVGdiCtl_CvoAdpn_InjPlsInfo_t injddgdi_CvoCollDtiData(uint8 cyl, uint8 pls);
/* EasyCASE - */
#endif
/* EasyCASE - */
/* Inline functions */
/* EasyCASE - */
LOCAL_INLINE InjHGdi_InjDataSet_t injddgdi_InjDataSetColl(uint8 cyl, uint16 numPls, InjHGdi_InjType_e InjType,
        InjHGdi_InjAbort_e abort_b, sint32 phitInjRef, sint32 tiInjRef, sint32 tiInjDuration, sint32 tiInjPlsPause, InjHGdi_InjCVOMeas_e CVOMeas_b,
        sint32 InjAgAbort, uint32 tiValveOffTime);
/* EasyCASE - */
LOCAL_INLINE sint32 injddgdi_GT0TimeToGT1Angle(uint32 GT0Ticks);
/* EasyCASE - */
LOCAL_INLINE sint32 injddgdi_GT1AngleToGT0Time(sint32 GT1Ticks);
/* EasyCASE - */
#if (SY_MDI > 0 && SY_NSP > 0)
/* EasyCASE - */
LOCAL_INLINE uint32 setPstInjection (uint8 cyl, injddgdi_postPulseData_t *postPlsData);
/* EasyCASE - */
#endif
/* EasyCASE - */
LOCAL_INLINE void getFirstInjCyl(uint8 cyl);
/* EasyCASE - */
#if (INJVLV_ATS_SY > 0)
LOCAL_INLINE void injddgdi_ats_ini(void);
#endif
/* EasyCASE - */
LOCAL_INLINE uint8 getAngleMode(uint8 injNo, uint32 mode);
/* EasyCASE - */
LOCAL_INLINE sint32 injddgdi_getTDCAngle(uint8 cyl);
/* EasyCASE ) */
/* EasyCASE ( 44
   Module Internal Definitions */
/************************************************************************/
/*                 Module Internal Definitions                          */
/************************************************************************/

#if (MDG1MSGCNCPT_SC > 0)        /* MDG1 Message Concept */
    #define ANZESAB         (anzesab_w_msg)
    #define PHINXTINT       (EpmSeq_phiNxtInt_msg)
    #define BNOESAB         (GET_B_noesab_msg)
    #define BSTARTENDES     (GET_B_stendes_msg)
    #define INJMODE(cyl)    (injmode_l_msg[cyl])
    #define WESOT1(cyl)     (wesot1a_w_msg[cyl])
    #define TI1(cyl)        (ti1a_l_msg[cyl])
    #define TPES1(cyl)      (tpes1a_w_msg[cyl])
    #define WESOT2(cyl)     (wesot2a_w_msg[cyl])
    #define TI2(cyl)        (ti2a_l_msg[cyl])
    #define TPES2(cyl)      (tpes2a_w_msg[cyl])
    #define INJDDGDI_WESABR (wesabr_msg)
#if (SY_MDI > 0)
    #define WESOT3(cyl)     (wesot3a_w_msg[cyl])
    #define TI3(cyl)        (ti3a_l_msg[cyl])
    #define TPES3(cyl)      (tpes3a_w_msg[cyl])
    #define WESOT4(cyl)     (wesot4a_w_msg[cyl])
    #define TI4(cyl)        (ti4a_l_msg[cyl])
    #define TPES4(cyl)      (tpes4a_w_msg[cyl])
#if (SY_NSP > 0)
    #define TINSPA(cyl)     (tinspa_l_msg[cyl])
    #define TIMINNSP        (timinnsp_w_msg)
#endif
#endif
#if (CVOCFG_SC > 0)
    #define TEMPHDEV        (thdev_msg)
    #define EVZAUSTOT       (evz_austot_msg)
#endif
#if (SY_HDST > 0)
    #define BSTHDRPRE       (GET_B_sthdrpre_msg)
#endif
#if (DRCTSTRT_SY == 2)
    #define BEWDIRST        (GET_B_ewdirst_msg)
#endif
#if (SY_SGANZ > 1)
    #define BMASTERHW       (GET_B_masterhw_msg)
#endif
#if ((SY_GDIPFI == 0) && (SY_CNG == 0))
    #define FIRSTINJCYL     (frstinjcyl_msg)
#endif
#if (SY_DMDZAG > 1)
    #define FLGSTINJ        (flgstinj_w_msg)
#endif
#if ( (SY_HDST > 1) && (SY_STA > 0) )
    #define BSTHDRPRN       (GET_B_sthdrprn_msg)
    #define CLR_BINJNOMSV   (CLR_B_injnomsv_msg)
    #define SET_BINJNOMSV   (SET_B_injnomsv_msg)
    #define CLR_BINJPRNRY   (CLR_B_injprnry_msg)
    #define SET_BINJPRNRY   (SET_B_injprnry_msg)
#endif
#else                           /* old interfaces for Mx17 or MDG1 */
    #define ANZESAB         (anzesab_w)
    #define PHINXTINT       (EpmSeq_phiNxtInt)
    #define BNOESAB         (GET_B_noesab)
    #define BSTARTENDES     (GET_B_stendes)
    #define INJMODE(cyl)    (injmode_l[cyl])
    #define WESOT1(cyl)     (wesot1a_w[cyl])
    #define TI1(cyl)        (ti1a_l[cyl])
    #define TPES1(cyl)      (tpes1a_w[cyl])
    #define WESOT2(cyl)     (wesot2a_w[cyl])
    #define TI2(cyl)        (ti2a_l[cyl])
    #define TPES2(cyl)      (tpes2a_w[cyl])
    #define INJDDGDI_WESABR (wesabr)
#if (SY_MDI > 0)
    #define WESOT3(cyl)     (wesot3a_w[cyl])
    #define TI3(cyl)        (ti3a_l[cyl])
    #define TPES3(cyl)      (tpes3a_w[cyl])
    #define WESOT4(cyl)     (wesot4a_w[cyl])
    #define TI4(cyl)        (ti4a_l[cyl])
    #define TPES4(cyl)      (tpes4a_w[cyl])
#if (SY_NSP > 0)
    #define TINSPA(cyl)     (tinspa_l[cyl])
    #define TIMINNSP        (timinnsp_w)
#endif
#endif
#if (CVOCFG_SC > 0)
    #define TEMPHDEV        (thdev)
    #define EVZAUSTOT       (evz_austot)
#endif
#if (SY_HDST > 0)
    #define BSTHDRPRE       (GET_B_sthdrpre)
#endif
#if (DRCTSTRT_SY == 2)
    #define BEWDIRST        (GET_B_ewdirst)
#endif
#if (SY_SGANZ > 1)
    #define BMASTERHW       (GET_B_masterhw)
#endif
#if ((SY_GDIPFI == 0) && (SY_CNG == 0))
    #define FIRSTINJCYL     (frstinjcyl)
#endif
#if (SY_DMDZAG > 1)
    #define FLGSTINJ        (flgstinj_w)
#endif
#if ( (SY_HDST > 1) && (SY_STA > 0) )
    #define BSTHDRPRN       (GET_B_sthdrprn)
    #define CLR_BINJNOMSV   (CLR_B_injnomsv)
    #define SET_BINJNOMSV   (SET_B_injnomsv)
    #define CLR_BINJPRNRY   (CLR_B_injprnry)
    #define SET_BINJPRNRY   (SET_B_injprnry)
#endif
#endif

/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/
#ifndef CVOCFG_SC
#error >>>> 'CVOCFG_SC' undefined!
#endif

#ifndef INJSYS_BENCHCVO_SC
#error >>>> 'INJSYS_BENCHCVO_SC' undefined!
#endif

#ifndef DRCTSTRT_SY
#error >>>> 'DRCTSTRT_SY' undefined!
#endif

#ifndef SY_ZYLZA
#error >>>> 'SY_ZYLZA' undefined!
#endif

#ifndef SY_SGANZ
#error >>>> 'SY_SGANZ' undefined!
#endif

#ifndef SY_GRDWOF
#error >>>> 'SY_GRDWOF' undefined!
#endif

#ifndef SY_HDST
#error >>>> 'SY_HDST' undefined!
#endif

#ifndef SY_STA
#error >>>> 'SY_STA' undefined!
#endif

#ifndef SY_DMDZAG
#error >>>> 'SY_DMDZAG' undefined!
#endif

#ifndef SY_MDI
#error >>>> 'SY_MDI' undefined!
#endif

#ifndef SY_NSP
#error >>>> 'SY_NSP' undefined!
#endif

#ifndef SY_CNG
#error >>>> 'SY_CNG' undefined!
#endif

#ifndef SY_GDIPFI
#error >>>> 'SY_GDIPFI' undefined!
#endif

#ifndef SY_ESDFPMN
#error >>>> SY_ESDFPMN not defined!
#endif

#ifndef INJTMNGDIAGPRS_SC
#error >>>> 'INJTMNGDIAGPRS_SC' undefined!
#endif

#ifndef INJVLV_ATS_SY
#error >>>> 'INJVLV_ATS_SY' undefined!
#endif

#ifndef INJVLVPS_DIASMALLTI_SY
#error >>>> 'INJVLVPS_DIASMALLTI_SY' undefined!
#endif

#ifndef INJVLV_DURVLVOFFMN_SY
#error >>>> 'INJVLV_DURVLVOFFMN_SY' undefined!
#endif

#ifndef INJVLV_DURVLVOFFMNST_SY
#error >>>> 'INJVLV_DURVLVOFFMNST_SY' undefined!
#endif
/* EasyCASE - */
#if (SY_SGANZ > 2)
#error >>>> 'SY_SGANZ' > 2 is not supported!
#endif
/* EasyCASE - */
/* ATS interface */
#if (INJVLV_ATS_SY > 0)
#define GetInjStatus   0
#endif
/* EasyCASE - */
/* minimum  injection valve off time */

#if (INJVLV_DURVLVOFFMN_SY < 200)
#error >>>> 'INJVLV_DURVLVOFFMN_SY' must be >= 200 us !
#endif

#if (INJVLV_DURVLVOFFMNST_SY < INJVLV_DURVLVOFFMN_SY)
#error >>>> 'INJVLV_DURVLVOFFMNST_SY' must be >= INJVLV_DURVLVOFFMN_SY !
#endif
/* EasyCASE - */
/* ini value first injected cylinder */
#define NO_CYLINDER ( (uint8) 0xFF )
/* EasyCASE - */
/* injection request */

#define INJ_REQ         ( (sint32) 0x11111111 )

#define NO_INJ_REQ      ( (sint32) 0x00000000 )

/* injection mode */
#define NO_INJECTION         ( (uint8) 0x0 )
/* EasyCASE - */
/* EasyCASE < */
/* Driver Ini states */
typedef enum
{
    INJ_INI_STATE_NO_INI = 0x00,
    INJ_INI_STATE_INI_AND_STOP = 0x01,
    INJ_INI_STATE_STARTED = 0x02,
    INJ_INI_STATE_INI_ERROR = 0x80,
    INJ_INI_STATE_TSLOT_INI_AND_STOP = 0x81
} T_INJ_INI_STATES;
/* EasyCASE > */
/* EasyCASE - */
/* initialization High Pressure Start */

#define INJ_INI_HPST_NO_INI          0x00
#define INJ_INI_HPST_SYNC_INI        0x01
#define INJ_INI_HPST_SYNC_FIRST      0x02
/* EasyCASE - */
/* EasyCASE < */
/* States High Pressure Start II */
typedef enum
{
    INJ_HPST_STATE_IDLE = 0x00,
    INJ_HPST_STATE_REQ_MSV = 0x01,
    INJ_HPST_STATE_SET_PRE = 0x02,
    INJ_HPST_STATE_WAI_PRE = 0x80,
    INJ_HPST_STATE_PRE_FIN = 0x81,
    INJ_HPST_STATE_COMPLETE = 0x88
} T_INJ_HPST_STATES;
/* EasyCASE > */
/* EasyCASE - */
/* Use of InjHGDI_Inj_SetData-routine  */
#define SINGLE_PULSE            (uint16) 0x0
#define NO_PULSE_PAUSE          (uint32) 0x0
#define REFERENCE_TIME_ZERO     (sint32) 0x0
/* EasyCASE - */
/* States of Post Injection Mode */
#define PSTINJ_NO_REQ           0x00
#define PSTINJ_IMPLICIT         0x01
#define PSTINJ_EXPLICIT         0x02
#define PSTINJ_EXPLICIT_LIMITED 0x03
#define PSTINJ_SUPPRESSED       0x04
/* EasyCASE - */
/* Booster Time */
#define TIME_BOOSTER            ( GPTA_GT0_US_TO_TICKS( SY_ESDFPMN ) )
#define TIME_BOOSTER_SMALL      ( GPTA_GT0_US_TO_TICKS( 0u ) )          /* Zero */
/* EasyCASE - */
/** Actuator Test **/
/** MACRO to convert us into 10-ms-ticks **/
#define INJDDGDI_US_TO_10MS_INCR(microseconds) ( (microseconds)/(1000ul * 10ul) )

/** Minimal Pulse Period **/
#define INJDDGDI_TEST_PERIOD_MN_US      (10 * 1000)                                              /** 10 ms in microsec. **/
#define INJDDGDI_TEST_PERIOD_MN_INCR    ( INJDDGDI_US_TO_10MS_INCR(INJDDGDI_TEST_PERIOD_MN_US) ) /** in 10ms-ticks  **/

/** Maximum Pulse Period **/
#define INJDDGDI_TEST_PERIOD_MX_US      (65535 * 1000)                                           /** 65 sec in microsec.   **/
#define INJDDGDI_TEST_PERIOD_MX_INCR    ( INJDDGDI_US_TO_10MS_INCR(INJDDGDI_TEST_PERIOD_MX_US) ) /** in 10ms-ticks  **/
/* EasyCASE - */
/** Direct Start **/
#define DRCTSTRT_ACTIVE         TRUE
#define DRCTSTRT_INACTIVE       FALSE
/* EasyCASE - */
/* EasyCASE < */
/* Actuator Test States */
typedef enum
{
    INJ_TEST_STATE_NO_ACTION = 0x00,
    INJ_TEST_STATE_TRIGGERED = 0x01,
    INJ_TEST_STATE_PULSE_OUT = 0x02
} T_INJ_TEST_STATES;
/* EasyCASE > */
/* EasyCASE - */
/* EasyCASE < */
/* injection parameter set */

/* injection number */
typedef enum
{
    INJ_1 = 0u,
    INJ_2 = 1u,
    INJ_3 = 2u,
    INJ_4 = 3u,
    INJ_POST = 7u
} T_INJ_INJNO;
/* EasyCASE > */
/* EasyCASE - */
/* Buffer time  to take into account run time  of Synchro task */
#define INJVLVGDI_DUR_SEC_BUF   ( GPTA_GT0_US_TO_TICKS( 1000u ) ) /* 1000 us */
/* EasyCASE - */
/* Mask for angle clock values */
#define MASK_24BIT      ( (uint32) ((1<<24)-1) )
/* EasyCASE - */
/* EasyCASE < */
/* cylinder individual injection output control states */

typedef enum
{
    INJ_OUTPCTL_WAIT4_1ST, /* Wait for 1st injection of cylinder i                 */
    INJ_OUTPCTL_CYC_ACTIVE
/* injection duty cycle of cylinder i is running        */
} T_INJ_OUTPCTL_STATES;
/* EasyCASE > */
/* EasyCASE - */
/* Access to array */
#define INJ_INDEX_S0  0u
#define INJ_INDEX_S1  1u
/* EasyCASE - */
/* CSERS Diagnosis */
/* number of right shifts for calculation of injection time with factor 0...2 while 1 = 0x80 */
#define IVGDICTL_TI_FACTOR_CSERS_RSHIFT 7
#define MAXUINT24_INJ (0xFFFFFF)
/* EasyCASE ) */
/* EasyCASE ( 560
   structures declarations */
RAM_SBSS_NOREINI_FAST( static injddgdi_chanData_t injddgdi_chnlData[SY_ZYLZA]); /* injection pulse data structure */
/* EasyCASE - */
RAM_SBSS_NOREINI_FAST( static InjHGdi_InjDataSet_t injddgdi_InjDataSet); /* injection data set structure */
/* EasyCASE - */
#if (INJTMNGDIAGPRS_SC > 0)
RAM_SBSS_NOREINI_FAST( static injddgdi_chanMeasData_t injddgdi_chnlMeasData[SY_ZYLZA]); /* injection pulse measurement data structure for CSERS */
#endif /* (INJTMNGDIAGPRS_SC > 0) */
/* EasyCASE - */
#if (CVOCFG_SC > 0)
/* EasyCASE - */
RAM_SBSS_NOREINI_FAST( static injddgdi_CVOData_t injddgdi_CVOData_s); /*Data structure for the Adaptation module*/
/* EasyCASE - */
RAM_SBSS_NOREINI_FAST( static injddgdi_CVOMeasData_t injddgdi_CVOMeasData); /*Data structure for measurement trigger updated by Evaluation module*/
#endif
/* EasyCASE ) */
/* EasyCASE ) */
/* EasyCASE ( 591
   local functions */
/* EasyCASE ( 1428
   injddgdi_getTDCAngle */
/****************************************************************
 function: injddgdi_getTDCAngle
 purpose:  Get TDC position of cyl in angle clock ticks.
 input:    uint8  : channel cyl,
 output:   sint32 : charge exchange TDC in angle clock ticks
 ****************************************************************/
/* EasyCASE F */
LOCAL_INLINE sint32 injddgdi_getTDCAngle(uint8 cyl)
   {
   sint32  phiTDC_tmp_s32;
   /* EasyCASE - */
   #if (SY_SGANZ == 1)
   /* EasyCASE - */
   phiTDC_tmp_s32 = (sint32) CDRV_TDC_CYL[cyl];
   /* EasyCASE - */
   #else
   if (BMASTERHW)
      {
      phiTDC_tmp_s32 = (sint32) CDRV_TDC_CYL[cyl];
      }
   else
      {
      phiTDC_tmp_s32 = (sint32) CDRV_TDC_S1_CYL[cyl];
      }
   #endif
   /* EasyCASE - */
   phiTDC_tmp_s32 = EpmHCrS_CnvAg(phiTDC_tmp_s32, (sint32) INJDDGDI_FUTPASTLIMIT_IA);
   return phiTDC_tmp_s32;
   }
/* EasyCASE ) */
/* EasyCASE ( 1275
   injddgdi_GT0TimeToGT1Angle */
/****************************************************************
 function: injddgdi_GT0TimeToGT1Angle
 purpose:  Conversion of GT0 time to GT1 angle
 input:    uint32 : time in GT0 timer ticks
 output:   sint32 : angle in angle clock ticks

 Attention: No Limitation of output value.
 In this context not necessary,
 because max. input value is 204 ms
 ****************************************************************/
/* EasyCASE F */
LOCAL_INLINE sint32 injddgdi_GT0TimeToGT1Angle(uint32 GT0Ticks)
   {
   sint32 phi_tmp_s32;
   /* EasyCASE - */
   /* angle = time / tiIncPer * 720 DegCrS / 120 Teeth            */
   
   phi_tmp_s32 = (sint32)((sint32)(GT0Ticks * I_W_TOOTH) / EpmHCrS_tiIncPerAvrg);
   return phi_tmp_s32;
   }
/* EasyCASE ) */
/* EasyCASE ( 1662
   injddgdi_GT1AngleToGT0Time */
/****************************************************************
 function: injddgdi_GT1AngleToGT0Time
 purpose:  Conversion of GT1 angle to GT0 time
 input:    sint32 : Angle in GT1 timer ticks
 output:   sint32 : Time in GT0 clock ticks

 Attention: No Limitation of output value.


 ****************************************************************/
/* EasyCASE F */
LOCAL_INLINE sint32 injddgdi_GT1AngleToGT0Time(sint32 GT1Ticks)
   {
   sint32 phi_tmp_s32;
   /* EasyCASE - */
   /* Time Ticks = Angle Ticks * tiIncPer in Time Ticks/1 tooth in Angle Ticks*/
   
   phi_tmp_s32 = (sint32)((sint32)(EpmHCrS_tiIncPerAvrg * GT1Ticks) / I_W_TOOTH);
   return phi_tmp_s32;
   }
/* EasyCASE ) */
/* EasyCASE ( 605
   injddgdiSync */
/****************************************************************
 process: function injddgdiSync ()
 purpose: check all injections channels for injections
 which have to be started between the calling location
 and the next synchro task
 input:   -
 output:  injection trigger information (needed for INJHGDI)

 ****************************************************************/
/* EasyCASE F */
static sint32 injddgdiSync(void)
   {
   uint32 i;
   uint8 cyl, inj;
   sint32 trigtmp_s32;
   sint32 phiTDC_tmp_s32;
   sint32 phiNxtTDC_tmp_s32;
   sint32 phiInjWin_tmp_s32;
   #if ((SY_CNG > 0) || (SY_GDIPFI > 0))
   sint32 phiTDC_delta_minus;
   sint32 phiTDC_delta_plus;
   #endif
   uint32 loopCnt_u32;
   uint8 tdcCnt_u8;
   uint8 frstinjcyl_tmp_u8;
   /* EasyCASE - */
   /* Ini of injection trigger */
   trigtmp_s32 = NO_INJ_REQ;
   /* Ini of loop counter */
   loopCnt_u32 = 0;
   /* EasyCASE - */
   /*Initialisation of tdc counter*/
   tdcCnt_u8 = 0;
   /* EasyCASE - */
   /* cylinder which is checked first. */
   
   cyl = Epm_ctCyl;
   /* EasyCASE - */
   phiNxtTDC_tmp_s32 = phiTDC_tmp_s32 = injddgdi_getTDCAngle(cyl);
   /* EasyCASE - */
   phiInjWin_tmp_s32 = phiTDC_tmp_s32 + INJVLVGDI_PHI_INJ_WINDOW;
   /* EasyCASE - */
   #if (SY_CNG > 0)
   /* EasyCASE - */
   frstinjcyl_tmp_u8 = injddcng_getFrstInjCyl();
   /* EasyCASE - */
   #endif
   #if (SY_GDIPFI > 0)
   frstinjcyl_tmp_u8 = injddpfi_getFrstInjCyl();
   #endif
   #if ((SY_GDIPFI == 0) && (SY_CNG == 0))
   /* EasyCASE - */
   frstinjcyl_tmp_u8 = FIRSTINJCYL;
   /* EasyCASE - */
   #endif
   /* EasyCASE - */
   /*Search for the next immediate TDC with respect to Present Synchro Position.*/
   /* This computation is carried out to avoid missing injection pulses when the TDC to
    S_1 synchro distance is greater than segment length(Normally observed in 6-cyl or
    8-cyl project configurations) */
   /* EasyCASE - */
   /*The first Injected cylinder check ensures that the first ignition does not happen 720 deg later!! than expected
    in the scenario where S_1 synchro distance is greater than segment length and the very first synchro is an S_1 synchro*/
   if ((frstinjcyl_tmp_u8 < ((uint8) SY_ZYLZA)))
      {
      while ((tdcCnt_u8 < SY_ZYLZA) && ((sint32)(((uint32)(phiTDC_tmp_s32 - phiNxtTDC_tmp_s32)) << 8) <= 0))
         {
         tdcCnt_u8++;
         phiNxtTDC_tmp_s32 = injddgdi_getTDCAngle(((cyl + tdcCnt_u8) % (uint8) SY_ZYLZA));
         }
      cyl = (cyl + tdcCnt_u8) % (uint8) SY_ZYLZA;
      /* EasyCASE - */
      phiTDC_tmp_s32 = phiNxtTDC_tmp_s32;
      }
   while (((sint32)(((uint32)(phiTDC_tmp_s32 - phiInjWin_tmp_s32)) << 8) <= 0) && (loopCnt_u32 < (uint32) SY_ZYLZA))
      {
      /* Fail save routine in while loop:         */
      /* loop counter to high => force loop exit  */
      loopCnt_u32++;
      injddgdi_StoreData(cyl);
      switch (injddgdi_outpCtlState[cyl])
         {
         case INJ_OUTPCTL_WAIT4_1ST:
            if (SyC_stSub == SYC_POSTDRIVE)
               {
               /* don not setupt new injection pulses after T15 off. Clear all requested injections for inactive cylinder */
               /* already setup injection puls chains will not be affected. */
               for (inj = INJ_1; inj < INJVLV_NOI; inj++)
                  {
                  injddgdi_chnlData[cyl].regInjPls[inj].ti = 0;
                  }
               }
            /* Waiting for first injection on cylinder cyl */
            /* EasyCASE - */
            injddgdi_injNo[cyl] = INJ_1;
            /* EasyCASE - */
            /* no injection was requested yet for this cylinder. Reset InjVvG_PstInjMode */
            InjVvG_PstInjMode[cyl] = PSTINJ_NO_REQ;
            /* EasyCASE - */
            /*
             Attention !!!
             The order of the queries in the argument of the while loop below is fix.
             injddgdi_injNo [cyl] has to be queried first because setinjection()
             is not allowed to be called if injddgdi_injNo [cyl] == INJVLV_NOI is fullfilled.
             */
            while ((injddgdi_injNo[cyl] < INJVLV_NOI)
                    && (setInjection(cyl, phiTDC_tmp_s32, &injddgdi_chnlData[cyl].regInjPls[injddgdi_injNo[cyl]],
                            &injddgdi_chnlData[cyl].postInjPls) != NO_INJ_REQ))
               {
               /*Anzti Co-ordination*/
               if (injddgdi_injNo[cyl] == INJ_1)
                  {
                  /* EasyCASE ( 1928
                     calculation of BDE injection counters */
                  InjVvG_nrInjGdiWd++;
                  InjVvG_nrInjGdi = (uint8) InjVvG_nrInjGdiWd;
                  if (InjVvG_nrInjGdiLimWd < MAXWORD)
                     {
                     InjVvG_nrInjGdiLimWd++;
                     if (InjVvG_nrInjGdiLim < MAXBYTE)
                        {
                        InjVvG_nrInjGdiLim++;
                        }
                     }
                  /* EasyCASE ) */
                  #if (SY_CNG > 0)
                  /* EasyCASE ( 1699
                     Check the TDC array to verify if the TDC is already serviced by CNG */
                  /* EasyCASE = */
                  /* EasyCASE - */
                  phiTDC_delta_minus=(sint32)((uint32)(phiTDC_tmp_s32-I_W_TOOTH)& MASK_24BIT);
                  phiTDC_delta_plus=(sint32)((uint32)(phiTDC_tmp_s32+I_W_TOOTH)& MASK_24BIT);
                  if ((injddcng_getphiTdcLch(cyl,TDC_ARRAY_INDEX_0) > phiTDC_delta_minus) &&( injddcng_getphiTdcLch(cyl,TDC_ARRAY_INDEX_0)< phiTDC_delta_plus))
                     {
                     injddcng_resetphiTdcLch(cyl,TDC_ARRAY_INDEX_0);
                     }
                  else
                     {
                     if ((injddcng_getphiTdcLch(cyl,TDC_ARRAY_INDEX_1) > phiTDC_delta_minus) && (injddcng_getphiTdcLch(cyl,TDC_ARRAY_INDEX_1) < phiTDC_delta_plus))
                        {
                        injddcng_resetphiTdcLch(cyl,TDC_ARRAY_INDEX_1);
                        }
                     else
                        {
                        if (((uint32)injddcng_getphiTdcLch(cyl,TDC_ARRAY_INDEX_0)== MAXLWORD)||
                                ((sint32)((uint32)((phiTDC_tmp_s32)-(injddcng_getphiTdcLch(cyl,TDC_ARRAY_INDEX_0)))& (MASK_24BIT))>(I_W720 + I_SEGMENT)))
                           {
                           injddcng_calcAnzti();
                           injddcng_updtphiTdcLch(cyl,phiTDC_tmp_s32,TDC_ARRAY_INDEX_0);
                           }
                        else
                           {
                           if (((uint32)injddcng_getphiTdcLch(cyl,TDC_ARRAY_INDEX_1)== MAXLWORD)||
                                   ((sint32)((uint32)((phiTDC_tmp_s32)-(injddcng_getphiTdcLch(cyl,TDC_ARRAY_INDEX_1)))& (MASK_24BIT))>(I_W720 + I_SEGMENT)))
                              {
                              injddcng_calcAnzti();
                              injddcng_updtphiTdcLch(cyl,phiTDC_tmp_s32,TDC_ARRAY_INDEX_1);
                              }
                           }
                        }
                     }
                  /* EasyCASE ) */
                  #endif /* (SY_CNG > 0) */
                  /* EasyCASE - */
                  #if (SY_GDIPFI > 0)
                  /* EasyCASE ( 1699
                     Check the TDC array to verify if the TDC is already serviced by PFI */
                  /* EasyCASE = */
                  /* EasyCASE - */
                  phiTDC_delta_minus=(sint32)((uint32)(phiTDC_tmp_s32-I_W_TOOTH)& MASK_24BIT);
                  phiTDC_delta_plus=(sint32)((uint32)(phiTDC_tmp_s32+I_W_TOOTH)& MASK_24BIT);
                  if ((injddpfi_getphiTdcLch(cyl,TDC_ARRAY_INDEX_0) > phiTDC_delta_minus) &&( injddpfi_getphiTdcLch(cyl,TDC_ARRAY_INDEX_0)< phiTDC_delta_plus))
                     {
                     injddpfi_resetphiTdcLch(cyl,TDC_ARRAY_INDEX_0);
                     }
                  else
                     {
                     if ((injddpfi_getphiTdcLch(cyl,TDC_ARRAY_INDEX_1) > phiTDC_delta_minus) && (injddpfi_getphiTdcLch(cyl,TDC_ARRAY_INDEX_1) < phiTDC_delta_plus))
                        {
                        injddpfi_resetphiTdcLch(cyl,TDC_ARRAY_INDEX_1);
                        }
                     else
                        {
                        if (((uint32)injddpfi_getphiTdcLch(cyl,TDC_ARRAY_INDEX_0)== MAXLWORD)||
                                ((sint32)((uint32)((phiTDC_tmp_s32)-(injddpfi_getphiTdcLch(cyl,TDC_ARRAY_INDEX_0)))& (MASK_24BIT))>(I_W720 + I_SEGMENT)))
                           {
                           injddpfi_calcAnzti();
                           injddpfi_updtphiTdcLch(cyl,phiTDC_tmp_s32,TDC_ARRAY_INDEX_0);
                           }
                        else
                           {
                           if (((uint32)injddpfi_getphiTdcLch(cyl,TDC_ARRAY_INDEX_1)== MAXLWORD)||
                                   ((sint32)((uint32)((phiTDC_tmp_s32)-(injddpfi_getphiTdcLch(cyl,TDC_ARRAY_INDEX_1)))& (MASK_24BIT))>(I_W720 + I_SEGMENT)))
                              {
                              injddpfi_calcAnzti();
                              injddpfi_updtphiTdcLch(cyl,phiTDC_tmp_s32,TDC_ARRAY_INDEX_1);
                              }
                           }
                        }
                     }
                  /* EasyCASE ) */
                  #endif /* (SY_GDIPFI > 0) */
                  }
               injddgdi_injNo[cyl]++;
               /* EasyCASE - */
               trigtmp_s32 = INJ_REQ;
               /* EasyCASE - */
               /* First injected cylinder */
               /* EasyCASE - */
               getFirstInjCyl(cyl);
               }
            if (injddgdi_injNo[cyl] != INJ_1)
               {
               /* injection has been requested */
               /* EasyCASE - */
               /* set injection state to active */
               /* EasyCASE - */
               injddgdi_outpCtlState[cyl] = INJ_OUTPCTL_CYC_ACTIVE;
               }
            break;
         case INJ_OUTPCTL_CYC_ACTIVE:
            /* injection cycle of cylinder cyl is running */
            /* EasyCASE - */
            /*
             Attention !!!
             The order of the queries in the argument of the while loop below is fix.
             injddgdi_injNo [cyl] has to be queried first because setinjection()
             is not allowed to be called if injddgdi_injNo [cyl] == INJVLV_NOI is fullfilled.
             */
            while ((injddgdi_injNo[cyl] < INJVLV_NOI)
                    && (setInjection(cyl, phiTDC_tmp_s32, &injddgdi_chnlData[cyl].regInjPls[injddgdi_injNo[cyl]],
                            &injddgdi_chnlData[cyl].postInjPls) != NO_INJ_REQ))
               {
               injddgdi_injNo[cyl]++;
               /* EasyCASE - */
               trigtmp_s32 = INJ_REQ;
               }
            #if (SY_MDI > 0 && SY_NSP > 0)
            /* EasyCASE - */
            /* post-injection */
            if (setPstInjection (cyl, &injddgdi_chnlData[cyl].postInjPls) != NO_INJ_REQ)
               {
               trigtmp_s32 = INJ_REQ;
               }
            #endif
            if ((sint32)(((uint32)(injddgdi_phiEndofCycle[cyl] - (sint32)(EpmHCrS_GetAngleCnt))) << 8) < 0)
               {
               /* end angle of injection cycle reached */
               /* EasyCASE - */
               /* Clear injection time of old parameter set */
               for (i = INJ_1; i < INJVLV_NOI; i++)
                  {
                  injddgdi_chnlData[cyl].regInjPls[i].ti = 0;
                  }
               /* clear post injection parameters */
               injddgdi_chnlData[cyl].postInjPls.ti = 0;
               injddgdi_chnlData[cyl].postInjPls.state = INJ_PI_NO_REQ;
               /* EasyCASE - */
               #if (INJVLVPS_DIASMALLTI_SY > 0)
               /* EasyCASE - */
               /* Cj84x Diagnosis: End of Cyle message to INJVLVPS */
               
               InjVlvPs_CycleFinished( (uint8) cyl);
               /* EasyCASE - */
               #endif /* (INJVLVPS_DIASMALLTI_SY > 0) */
               /* EasyCASE - */
               #if (CVOCFG_SC > 0)
               /* EasyCASE - */
               /*Clearing Pending requests at the end of injection cycle is required to eliminate any stray measurement triggers after the adaptation has ended*/
               /* EasyCASE - */
               /*Background: The trigger requests from the ASW is kept valid for one zzylh cycle i.e 720deg CA. It can so happen that the adaption has ended and trigger
                request from ASW is still active, because of which the component driver still triggers a measurement to the HW driver.This injection measurement might be
                undesirable(non-ballistic ti).As the adaptation has already ended the callback function InjDDGdi_getCVOData() would never be called and hence resetting of already
                triggered measurement requests is not completed. This could confuse the controller(Regler) in the Adaption module. */
               for (i = 0; i < INJVLV_NOI; i++)
                  {
                  /*Clear all pending requests*/
                  injddgdi_chnlData[cyl].regInjPls[i].bcvomeaspuls =FALSE;
                  }
               #endif
               /* EasyCASE - */
               injddgdi_outpCtlState[cyl] = INJ_OUTPCTL_WAIT4_1ST;
               }
            break;
         default:
            injddgdi_outpCtlState[cyl] = INJ_OUTPCTL_WAIT4_1ST;
            break;
         }
      /* Get next cylinder */
      cyl = (uint8) cdrv_shared_addWithOverflow(cyl, 1, SY_ZYLZA);
      /* EasyCASE - */
      phiTDC_tmp_s32 = injddgdi_getTDCAngle(cyl);
      }
   /* Save the number of injections output during the last cycle.
    * Remark: The value taken by the variable cyl here corresponds to the the cylinder
    * whos injection window has not started yet, that means that injddgdi_injNo have
    * reached his maximal value for the previous cycle, and is here still not reset! */
   InjDDGdi_nrInjLstCyc[cyl] = injddgdi_injNo[cyl];
   
   #if (INJTMNGDIAGPRS_SC > 0)
   /* this is the cylinder whos injection window has not started yet */
   injddgdi_cylInjWndStrt = cyl;
   #endif /* (INJTMNGDIAGPRS_SC > 0) */
   return trigtmp_s32;
   }
/* EasyCASE ) */
/* EasyCASE ( 1260
   setInjection */
/****************************************************************
 process: function setInjection ()
 purpose: output injection pulses on channel cyl
 input:   uint8                 : channel cyl
 sint32                : TDC of cyl
 injddgdi_pulseData_t  : injection parameter of injection number n
 of cylinder cyl
 output:  uint32                : injection request status information
 Note: The pointer parameter plsData should not be defined as const because the
 member of the structure to which plsData is pointing to is written in the below
 function in case of CVO.
 ****************************************************************/
/* EasyCASE F */
static uint32 setInjection(uint8 cyl, sint32 phiTDC, injddgdi_pulseData_t *plsData,
        injddgdi_postPulseData_t *postPlsData)
   {
   sint32  wes_tmp_s32;
   sint32  wesabr_tmp_s32 = 0; /* suppress compiler warning */
   sint32  ti_tmp_s32;
   sint32  tv_tmp_s32;
   sint32  phiNowBuf_tmp_s32;
   sint32  phiNxtSync_tmp_s32;
   sint32  phiTv_tmp_s32;
   sint32  phiSecBuf_tmp_s32;
   sint32  phiStart_tmp_s32;
   sint32  phiOffstFrst_tmp_s32;
   uint8   frstinjcyl_tmp_u8;
   sint8   injSetDataRetVal_tmp_s8;
   InjHGdi_InjCVOMeas_e    bcvomeasactvn;
   InjHGdi_InjAbort_e      babortangle;
   /* EasyCASE - */
   #if (INJTMNGDIAGPRS_SC > 0)
   /* injection number is needed for CSERS error simulation */
   uint8 inj = injddgdi_injNo [cyl];
   #endif
   /* EasyCASE - */
   #if (SY_DMDZAG > 1)
   if (SrvB_GetBitU16_B ( FLGSTINJ, cyl ))
      {
      return NO_INJ_REQ;
      }
   #endif  /* (SY_DMDZAG > 1) */
   if (plsData->ti != 0)
      {
      /* EasyCASE ( 1300
         Check injection request */
      /* injection offset time duration */
      tv_tmp_s32 = (sint32) RKTI2HWE( (uint32)plsData->tv ); /* convertion to  GPTA timer ticks (without sign !) */
      /* EasyCASE - */
      /* Time to Angle Converion of security offset time buffer */
      phiSecBuf_tmp_s32 = injddgdi_GT0TimeToGT1Angle((uint32) INJVLVGDI_DUR_SEC_BUF);
      /* EasyCASE - */
      wes_tmp_s32 = (sint32) WESB2HWE( (sint32) plsData->wes ); /* change to hwe resolution */
      switch (plsData->amode)
         {
         case INJ_START_ANGLE_INJ:
            /* Reference injection, start angle*/
            /* EasyCASE - */
            /* Time to Angle Converion of injection offset time duration */
            phiTv_tmp_s32 = injddgdi_GT0TimeToGT1Angle((uint32) tv_tmp_s32); /* without sign ! */
            /* EasyCASE - */
            /* Remark: post injection time does not influence start angle calculation */
            /* EasyCASE - */
            tv_tmp_s32 = -tv_tmp_s32; /* HW Driver calculation of start angle is "phiStart = phiRef - phiTv" */
            /* EasyCASE - */
            phiTv_tmp_s32 = -phiTv_tmp_s32; /* HW Driver calculation of start angle is "phiStart = phiRef - phiTv" */
            /* EasyCASE - */
            /* Start angle in angle clock ticks */
            phiStart_tmp_s32 = phiTDC - wes_tmp_s32 - phiTv_tmp_s32;
            break;
         case INJ_END_ANGLE_INJ:
            /* Reference injection, end angle */
            /* EasyCASE ( 1857
               CSERS error simulation - ti manipulation */
            #if (INJTMNGDIAGPRS_SC > 0)
            /* CSERS error simulation
             For ti manipulation on end angle injections tv has to be updated, too. */
            if ((GET_InjSys_flgCatHeatgOpModDiag == TRUE) &&
                    (IVGdiCtl_ErrSimTyp_C == INJ_CSERS_ERRSIM_TIME) &&
                    (SrvB_GetBitU8_B(IVGdiCtl_ErrSimCyl_C,cyl) > 0) &&
                    (SrvB_GetBitU8_B(IVGdiCtl_ErrSimInjPls_C,inj) > 0))
               {
               /* manipulate tv for calculation of injection begin angle:
                tv = ti + tpes + ...
                only the ti-part has to be multiplied with the factor IVGdiCtl_ErrSimTiFac_C (0 ... 255)
                add offset to tv: offset = ti*factor - ti = -(ti-ti*factor)
                to avoid right shift operation with negativ values formula offset = ti*(factor-1) is not used! */
               ti_tmp_s32 = (sint32) RKTI2HWE( plsData->ti );
               ti_tmp_s32 = (ti_tmp_s32 > MAXUINT24_INJ) ? MAXUINT24_INJ : ti_tmp_s32; /* limit tv to 24bit due to multiplication with 8bit */
               /* calculate delta ti and subtract from tv */
               /* No right shift on negative signed data! Result would be a positiv value! */
               ti_tmp_s32 -= (sint32) ( (uint32)(ti_tmp_s32 * IVGdiCtl_ErrSimTiFac_C ) >> IVGDICTL_TI_FACTOR_CSERS_RSHIFT ); /* 24Bit * 8Bit = 32Bit; right shift of 7Bit */
               tv_tmp_s32 -= ti_tmp_s32;
               }
            #endif /* (INJTMNGDIAGPRS_SC > 0) */
            /* EasyCASE ) */
            if ((postPlsData->state == INJ_PI_REQUEST) || (postPlsData->state == INJ_PI_MI_PENDING))
               {
               /* Consider post injection time in start angle calculation */
               tv_tmp_s32 += (sint32) RKTI2HWE( postPlsData->ti );
               }
            /* Time to Angle Converion of injection offset time duration */
            phiTv_tmp_s32 = injddgdi_GT0TimeToGT1Angle((uint32) tv_tmp_s32); /* without sign ! */
            /* EasyCASE - */
            /* Start angle in angle clock ticks */
            phiStart_tmp_s32 = phiTDC - wes_tmp_s32 - phiTv_tmp_s32;
            break;
         default:
            return NO_INJ_REQ;
            break;
         }
      /* Get angle clock value of now */
      phiNowBuf_tmp_s32 = (sint32) EpmHCrS_GetAngleCnt;
      /* EasyCASE - */
      phiNowBuf_tmp_s32 -= INJVLVGDI_PHI_SEC_BUF; /* angle clock value of now minus security distance */
      /* EasyCASE - */
      /* Get angle clock value of next Synchro */
      phiNxtSync_tmp_s32 = EpmHCrS_CnvAg((sint32) PHINXTINT, (sint32) INJDDGDI_FUTPASTLIMIT_IA);
      
      /*
       S0: phiNextSnychro_s32 = TDC_angle[Epm_ctCyl] + 720DegCrS/SY_ZYLZA - EpmSeq_phiInt_CA[1]
       S1: phiNextSnychro_s32 = TDC_angle[Epm_ctCyl]                 - EpmSeq_phiInt_CA[0]
      
       Vorsicht: z.B. im Notlauf oder im 1. Synchro werden andere Labels verwendet: EpmSeq_phiIntBCr_CA
       EpmSeq_phiStrtInt_CA
       ODER: EpmSeq_phiNxtInt
       */
      /* EasyCASE - */
      /* Add security offset time buffer angle (consider synchro run time)*/
      phiNxtSync_tmp_s32 = phiNxtSync_tmp_s32 + phiSecBuf_tmp_s32;
      /* EasyCASE - */
      #if (SY_CNG > 0)
      /* EasyCASE - */
          frstinjcyl_tmp_u8 = injddcng_getFrstInjCyl();
      #endif
      #if (SY_GDIPFI > 0)
          frstinjcyl_tmp_u8 = injddpfi_getFrstInjCyl();
      #endif
      #if ((SY_GDIPFI == 0) && (SY_CNG == 0))
      frstinjcyl_tmp_u8 = FIRSTINJCYL;
      #endif
      if ((frstinjcyl_tmp_u8 > ((uint8)(SY_ZYLZA - 1))))
         {
         /* Distance from S0 to TDC plus 6 degrees crs.                       */
         /* Purpose: prevent output from last S0 before TDC in first Synchro, */
         /*          frstinjcyl will be set to late for igndd then.           */
         phiOffstFrst_tmp_s32 = EpmSeq_phiInt_CA[INJ_INDEX_S0] + I_W_TOOTH;
         }
      else
         {
         phiOffstFrst_tmp_s32 = 0;
         }
      /* EasyCASE ( 1848
         CSERS error simulation, angle offset >> modification of phiStart_tmp_s32 */
      #if (INJTMNGDIAGPRS_SC > 0)
      if ((GET_InjSys_flgCatHeatgOpModDiag == TRUE) &&
              (IVGdiCtl_ErrSimTyp_C == INJ_CSERS_ERRSIM_ANGLE) &&
              (SrvB_GetBitU8_B(IVGdiCtl_ErrSimCyl_C,cyl) > 0) &&
              (SrvB_GetBitU8_B(IVGdiCtl_ErrSimInjPls_C,inj) > 0))
         {
         /* manipulate start angle if actual injection puls is selected for error simulation.
          phiStart_tmp_s32 is a absolut value -> offset angle has to be substracted. */
         /* EasyCASE - */
         phiStart_tmp_s32 -= IVGdiCtl_ErrSimPhiOff_C;
         }
      #endif /* (INJTMNGDIAGPRS_SC > 0) */
      /* EasyCASE ) */
      if (((sint32)(((uint32)(phiStart_tmp_s32 - phiNxtSync_tmp_s32)) << 8) < 0)
              || ((sint32)(((uint32)(phiTDC - (phiNxtSync_tmp_s32 + phiOffstFrst_tmp_s32))) << 8) < 0)
          #if (SY_HDST > 0)
              || ( BSTHDRPRE )
          #endif /* (SY_HDST > 0) */
         )
         {
         /* phiStart is located before the next Synchro                      */
         /* or TDC is located before next Synchro => last Synchro before TDC */
         /* or pre-injection is requested                                    */
         /* EasyCASE ( 1301
            abort angle */
         if (!BNOESAB)
            {
            /* Get number of aborted injections */
            ANZESAB = (uint16) InjHGdi_Drv_GetAbortInjCtr() + injdd_anzesab;
            /* EasyCASE - */
            /* change resolution of wesabr from 0.75 deg incr. to 720/2^15 deg incr.        */
            wesabr_tmp_s32 = (sint32) WESABR2HWE(INJDDGDI_WESABR);
            /* EasyCASE - */
            /* Transform to absolute angle.                                                 */
            /* AbortAngle refers to the TDC of cylinder cyl.                                */
            
            wes_tmp_s32 = (sint32)((uint32)(phiTDC - wesabr_tmp_s32) & MASK_24BIT);
            /* EasyCASE - */
            /* Store absolute abort angle in static variable */
            injddgdi_InjAgAbort = wes_tmp_s32;
            }
         /* EasyCASE ) */
         /* EasyCASE ( 130
            Setup of injection pulse */
         if ((postPlsData->state == INJ_PI_REQUEST) || (postPlsData->state == INJ_PI_MI_PENDING))
            {
            /* injection pulse + post injection pulse */
            /* EasyCASE - */
            /* change to hwe resolution */
            ti_tmp_s32 = (sint32) RKTI2HWE( plsData->ti + postPlsData->ti );
            /* EasyCASE - */
            InjVvG_PstInjMode[cyl] = PSTINJ_IMPLICIT;
            /* EasyCASE - */
            postPlsData->state = INJ_PI_COMPLETED;
            /* EasyCASE - */
            injddgdi_piImpCtr++; /* post injection counter */
            }
         else
            {
            /* injection pulse only */
            /* EasyCASE - */
            /* change to hwe resolution */
            ti_tmp_s32 = (sint32) RKTI2HWE( plsData->ti );
            }
         #if (CVOCFG_SC > 0)
         /* CVO Adaption dti */
         ti_tmp_s32 = ti_tmp_s32 + plsData->dti;
         #endif
         /* EasyCASE - */
         wes_tmp_s32 = (sint32) WESB2HWE( (sint32) plsData->wes ); /* change to hwe resolution */
         /* EasyCASE ( 1849
            CSERS Errorsimulation */
         #if (INJTMNGDIAGPRS_SC > 0)
         /* EasyCASE - */
         /* modification of injection data has to be done before calculation of tv.
          Check if:
          - CSERS error simulation allowed because of kat heat,
          - actual cylinder is selected for error simulation */
         if ((GET_InjSys_flgCatHeatgOpModDiag == TRUE) &&
                 (SrvB_GetBitU8_B(IVGdiCtl_ErrSimCyl_C,cyl) > 0) &&
                 (SrvB_GetBitU8_B(IVGdiCtl_ErrSimInjPls_C,inj) > 0))
            {
            /* manipulate injection data if actual injection puls is selected for error simulation */
            switch (IVGdiCtl_ErrSimTyp_C)
               {
               case INJ_CSERS_ERRSIM_ANGLE:
                  /* Add offset to injection angle */
                  wes_tmp_s32 += IVGdiCtl_ErrSimPhiOff_C;
                  break;
               case INJ_CSERS_ERRSIM_TIME:
                  /* multiply injection time with factor */
                  ti_tmp_s32 = (ti_tmp_s32 > MAXUINT24_INJ) ? MAXUINT24_INJ : ti_tmp_s32; /* limit ti to 24bit due to multiplication with 8bit */
                  ti_tmp_s32 = (sint32) ( ( (uint32)ti_tmp_s32 * IVGdiCtl_ErrSimTiFac_C ) >> IVGDICTL_TI_FACTOR_CSERS_RSHIFT ); /* 24Bit * 8Bit = 32Bit; right shift of 7Bit */
                  break;
               default:
                  break;
               }
            }
         #endif /* (INJTMNGDIAGPRS_SC > 0) */
         /* EasyCASE ) */
         if (BNOESAB || (wesabr_tmp_s32 < (wes_tmp_s32 + phiTv_tmp_s32)))
            {
            /* Transform to absolute angle */
            
            wes_tmp_s32 = (sint32)((uint32)(phiTDC - wes_tmp_s32) & MASK_24BIT);
            /* EasyCASE - */
            /* tv < 0  : start angle injection with an time offset to this start angle              */
            /* tv = 0  : start angle injection                                                      */
            /* tv = ti : result is an end angle injection                                           */
            /* tv > ti : result is an end angle injection with a time offset to this end angel      */
            
            /* Only available: INJHGDI_AG or INJHGDI_TI                                             */
            /* Thus End angle is mapped to start angle plus tv                                      */
            /* EasyCASE - */
            #if (CVOCFG_SC >0)
            /* EasyCASE ( 1670
               CVO Measurement StateMachine */
            /*If a measurement was SET-UP in the previous synchros then
             Reset Measurement Trigger State if there is a Timeout or if the measurement is completed*/
            if (injddgdi_trigCvoState == CVO_MEAS_ACTIVE)
               {
               injddgdi_meastimeoutctr++;
               injddgdi_cvomeasctr = IVGdiCtl_CvoSigAcq_AcqCtr; /*Copy CVO MeasAcquisition counter*/
               if ((injddgdi_cvomeasctrold != injddgdi_cvomeasctr)||(injddgdi_meastimeoutctr >= (SY_ZYLZA<<1)))
                  {
                  injddgdi_trigCvoState = CVO_MEAS_INACTIVE;
                  injddgdi_meastimeoutctr = 0; /*Reset Timeout counter*/
                  }
               else
                  {
                  /*Do nothing*/
                  }
               }
            else
               {
               /*Reset Timeout counter*/
               injddgdi_meastimeoutctr=0;
               }
            injddgdi_cvomeasctrold = IVGdiCtl_CvoSigAcq_AcqCtr;
            /* EasyCASE ) */
            /* EasyCASE ( 1663
               Set up Injection Pulse and Tigger a CVO Measurement for the Pulse if conditions are satisfied */
            /*Check if this is the Pulse Identified for CVO Measurement*/
            if ((injddgdi_trigCvoState == CVO_MEAS_TRIGGERED)&&(plsData->bcvomeaspuls == TRUE))
               {
               /*Check if the Pause time limit condition is satisfied*/
               /* EasyCASE - */
               injddgdi_tPause = injddgdi_calcPauseTime (cyl,plsData->pulsenum);
               if ((plsData->pulsenum == INJ_1)||(injddgdi_tPause > injddgdi_CVOMeasData.cvo_paustlim))
                  {
                  /* EasyCASE ( 1668
                     Copy Data for adaptation module and Trigger HW Driver Interface to Release an Injection Pulse and to Perform a CVO measurement. */
                  /*Copy Data for adaptation module.*/
                  
                  injddgdi_CVOData_s.cyl = cyl;
                  
                  injddgdi_CVOData_s.ti = (uint16)RKTI2HWE( plsData->ti );
                  injddgdi_CVOData_s.tp = injddgdi_tPause;
                  injddgdi_CVOData_s.dti = plsData->dti;
                  injddgdi_CVOData_s.tiDesOpen = injddgdi_getTiDesOpen(cyl,plsData->pulsenum);
                  
                  injddgdi_CVOData_s.DeltaP = InjSys_pInjIndCvo_Ary[plsData->pulsenum];
                  injddgdi_CVOData_s.pPntOperCvo = InjSys_pPntOperCvo_Ary[plsData->pulsenum];
                  injddgdi_CVOData_s.tmpr = TEMPHDEV;
                  injddgdi_CVOData_s.tPntCvo = InjSys_tPntCvo;
                  injddgdi_CVOData_s.measpulsnum = plsData->pulsenum;
                  #if (CVOCFG_SC > 1)
                  injddgdi_CVOData_s.MeasMod = 0;
                  #else /*for (CVOCFG_SC = 1)*/
                  injddgdi_CVOData_s.MeasMod = !(SrvB_GetBitU8_B(InjSys_stAdpnEnadCvo_Ary[cyl], plsData->pulsenum));
                  #endif /*(CVOCFG_SC > 1)*/
                  /* EasyCASE - */
                  bcvomeasactvn = INJHGDI_CVO_MEASINJ_YES;
                  /* EasyCASE - */
                  injddgdi_trigCvoState = CVO_MEAS_ACTIVE; /*Set the CVO measurement State Machine to ACTIVE*/
                  #if (INJSYS_BENCHCVO_SC > 0)
                  if (InjSys_stTiBenchCvo_C > 0)
                     {
                     plsData->bcvomeaspuls = FALSE; /*Clear CVO Pulse Indication Bit only when it is a bench measurement pulse*/
                     }
                  #endif
                  /*********TEST CODE**************/
                  injddgdi_meascyl = cyl;
                  injddgdi_measpulse =plsData->pulsenum;
                  /*********TEST CODE**************/
                  /* EasyCASE ) */
                  }
               else
                  {
                  /*Set up Injection Pulse without CVO measurement.*/
                  bcvomeasactvn = INJHGDI_CVO_MEASINJ_NO;
                  /*Clear CVO Pulse Indication Bit*/
                  plsData->bcvomeaspuls = FALSE;
                  }
               }
            else
               {
               /*Set up Injection Pulse without CVO measurement.*/
               bcvomeasactvn = INJHGDI_CVO_MEASINJ_NO;
               }
            /* EasyCASE ) */
            #else /* (CVOCFG_SC >0) */
            /* EasyCASE - */
            /*Set up Injection Pulse without CVO measurement.*/
            bcvomeasactvn = INJHGDI_CVO_MEASINJ_NO;
            /* EasyCASE - */
            #endif /* (CVOCFG_SC >0) */
            /* EasyCASE - */
            #if(INJTMNGDIAGPRS_SC > 0)
            /* during CSERS error simulation it is possible that ti gets 0. Then SetData() function call hast to be suppressed  */
            if (ti_tmp_s32 > 0)
               {
               #endif /* (INJTMNGDIAGPRS_SC > 0) */
               /* EasyCASE - */
               babortangle = ( (BNOESAB) ? INJHGDI_ABORTINJ_NO : INJHGDI_ABORTINJ_YES );
               /* Fill Structure Injection Data Set */
               injddgdi_InjDataSet = injddgdi_InjDataSetColl(cyl, SINGLE_PULSE, INJHGDI_AG, babortangle,
                       wes_tmp_s32, tv_tmp_s32, ti_tmp_s32, NO_PULSE_PAUSE, bcvomeasactvn, injddgdi_InjAgAbort,
                       GPTA_GT0_US_TO_TICKS(InjVlvGdi_durVlvOffMn));
               
               /* Hint: injddgdi_InjDataSet declared as static to save stack size */
               /* EasyCASE - */
               /* Setup Injection Pulse */
               injSetDataRetVal_tmp_s8 = InjHGdi_Inj_SetData(&injddgdi_InjDataSet);
               /* EasyCASE - */
               #if(INJTMNGDIAGPRS_SC > 0)
               }
            #endif /* (INJTMNGDIAGPRS_SC > 0) */
            /* EasyCASE ( 1850
               CSERS injection puls measurement */
            #if(INJTMNGDIAGPRS_SC > 0)
            /* EasyCASE - */
            /* EasyCASE < */
            {
                uint8 numInj;
                /* ti of this puls may be set to 0 by error simulation. */
            /* EasyCASE > */
            if ((ti_tmp_s32 > 0) &&
                    (GET_InjSys_flgCatHeatgOpModDiag == TRUE))
               {
               numInj = injddgdi_chnlMeasData[cyl].nrInjPls;
               /* store measured injection data to local CSERS data structure */
               injddgdi_chnlMeasData[cyl].nrInjPls++;
               /* transform injection angle from absolut angle to relative angle */
               wes_tmp_s32 = (sint32) ( (uint32)( phiTDC - wes_tmp_s32 ) & MASK_24BIT);
               /* change resolution of injection angle to quantisation of ASW */
               injddgdi_chnlMeasData[cyl].measInjPls[numInj].injAg = (sint16)HWE2WESB(wes_tmp_s32);
               injddgdi_chnlMeasData[cyl].measInjPls[numInj].tv = HWE2RKTI(tv_tmp_s32);
               injddgdi_chnlMeasData[cyl].measInjPls[numInj].ti = (uint32)HWE2RKTI(ti_tmp_s32);
               /* for each pulse 2 bits are used to store the angle mode */
               /* time based single and multi injection angle modes are not considered */
               injddgdi_chnlMeasData[cyl].amode |= (uint8)AMODE2BYTE(numInj, plsData->amode);
               }
            /* EasyCASE < */
            }
            /* EasyCASE > */
            /* EasyCASE - */
            #endif /* (INJTMNGDIAGPRS_SC > 0) */
            /* EasyCASE ) */
            injddgdi_phiEndofCycle[cyl] = phiTDC;
            /* EasyCASE - */
            #if (INJVLVPS_DIASMALLTI_SY > 0)
            /* EasyCASE - */
            /* Cj84x Diagnosis: send latest injection time to INJVLVPS */
            
            InjVlvPs_DiaTi(cyl, ti_tmp_s32);
            /* EasyCASE - */
            #endif /* (INJVLVPS_DIASMALLTI_SY > 0) */
            return INJ_REQ;
            }
         else
            {
            /* injection omitted because
             of abort angle             */
            
            injdd_anzesab++;
            return NO_INJ_REQ;
            }
         /* EasyCASE ) */
         }
      else
         {
         /*    phiStart is located after next Synchro  */
         /* or last Synchro before TDC not yet reached */
         /* => main injection is pending               */
         if ((postPlsData->state == INJ_PI_REQUEST)
                 && ((sint32)(((uint32)(phiStart_tmp_s32 - (phiTDC - injddgdi_phiMrgPstInjMX_C))) << 8) < 0))
            {
            /* post injection pulse requested and  */
            /* angle treshold for merging post and */
            /* main injection not yet reached      */
            /* EasyCASE - */
            /* Merge main and post injection, i.e. wait for next main injection to add post injection */
            postPlsData->state = INJ_PI_MI_PENDING;
            }
         else
            {
            /* */
            }
         return NO_INJ_REQ;
         }
      /* EasyCASE ) */
      }
   else
      {
      return NO_INJ_REQ;
      }
   }
/* EasyCASE ) */
#if (DRCTSTRT_SY == 2)
/* EasyCASE ( 1615
   setInjectionTimeBasedMDI */
/****************************************************************
 process: function setInjectionTimeBasedMDI ()
 purpose: output time based multi injection pulses on channel cyl
 input:   uint8                 : channel cyl
 sint32                : TDC of cyl
 injddgdi_pulseData_t  : injection parameter of injection number n
 of cylinder cyl
 output:  void                  : -
 ****************************************************************/
/* EasyCASE F */
static void setInjectionTimeBasedMDI (uint8 cyl, const injddgdi_pulseData_t *plsData, sint32 t_ref)
   {
   sint32 ti_tmp_s32;
   sint32 StartTime_tmp_s32;
   sint32 tv_tmp_s32;
   sint8 injSetDataRetVal_tmp_s8;
   if ((plsData->ti != 0) && (plsData->amode == INJ_TIME_BASED_MULTI_INJ))
      {
      /* EasyCASE ( 1619
         setup injection */
      tv_tmp_s32 = plsData->tv;
      ti_tmp_s32 = (sint32) RKTI2HWE(plsData->ti); /* change to hwe resolution */
      /* EasyCASE - */
      #if (CVOCFG_SC > 0)
      /* CVO Adaption dti */
      ti_tmp_s32 = ti_tmp_s32 + plsData->dti;
      #endif
      /* EasyCASE - */
      /* MACRO RKTI2HWE() returns an unsigned value -> sign of tv has to be checked. */
      if (tv_tmp_s32 >= 0)
         {
         /* default calculation: tv is positive -> start time is before reference time*/
         StartTime_tmp_s32 = (sint32) ( (uint32)(t_ref - (sint32) RKTI2HWE(tv_tmp_s32)) & MASK_24BIT );
         }
      else
         {
         /* tv is negative -> start time is after reference time */
         StartTime_tmp_s32 = (sint32) ( (uint32)(t_ref + (sint32) RKTI2HWE(-tv_tmp_s32)) & MASK_24BIT );
         }
      /* pass injection puls data to hardware driver */
      /* EasyCASE - */
      /* Fill Structure Injection Data Set */
      injddgdi_InjDataSet = injddgdi_InjDataSetColl( cyl,
              SINGLE_PULSE,
              INJHGDI_TI,
              INJHGDI_ABORTINJ_NO,
              StartTime_tmp_s32,
              REFERENCE_TIME_ZERO,
              ti_tmp_s32,
              NO_PULSE_PAUSE,
              INJHGDI_CVO_MEASINJ_NO,
              injddgdi_InjAgAbort,
              GPTA_GT0_US_TO_TICKS(InjVlvGdi_durVlvOffMn));
      /* EasyCASE - */
      /* Setup Injection Pulse */
      injSetDataRetVal_tmp_s8 = InjHGdi_Inj_SetData(&injddgdi_InjDataSet);
      /* EasyCASE ) */
      }
   }
/* EasyCASE ) */
#endif
/* EasyCASE - */
#if (SY_MDI > 0 && SY_NSP > 0)
/* EasyCASE ( 1539
   setPstInjection */
/****************************************************************
 process: function setPstInjection ()
 purpose: output of post-injection pulses on channel cyl
 input:   uint8                     : channel cyl
 injddgdi_postPulseData_t  : injection parameter of post injection of cylinder cyl
 output:  uint32                    : injection request status information
 ****************************************************************/
/* EasyCASE F */
LOCAL_INLINE uint32 setPstInjection (uint8 cyl, injddgdi_postPulseData_t *postPlsData)
   {
   sint32  wes_tmp_s32;
   sint32  ti_tmp_s32;
   sint32  tv_tmp_s32;
   sint8   injSetDataRetVal_tmp_s8;
   InjHGdi_InjAbort_e      babortangle;
   /* EasyCASE - */
   #if (SY_DMDZAG > 1)
   if (SrvB_GetBitU16_B ( FLGSTINJ, cyl ))
      {
      return NO_INJ_REQ;
      }
   #endif  /* (SY_DMDZAG > 1) */
   if (postPlsData->state == INJ_PI_REQUEST)
      {
      /* post-injection is requested */
      if (postPlsData->ti >= (uint32)TIMINNSP)
         {
         /* post-injection is requested and greater equal */
         /* than treshold minimum injection time          */
         /* EasyCASE ( 1555
            Setup of post-injection pulse */
         /* post-injection pulse */
         /* EasyCASE - */
         /* check minimum limit of post injection time */
         if (postPlsData->ti < (uint32)TIMINP)
            {
            /* post injection time is lower than minimum limit TIMINP */
            ti_tmp_s32 = (sint32) RKTI2HWE(TIMINP);
            InjVvG_PstInjMode[cyl] = PSTINJ_EXPLICIT_LIMITED;
            }
         else
            {
            /* Use standard ti. Change to hwe resolution */
            ti_tmp_s32 = (sint32) RKTI2HWE( postPlsData->ti );
            InjVvG_PstInjMode[cyl] = PSTINJ_EXPLICIT;
            }
         #if (CVOCFG_SC > 0)
         /* CVO Adaption dti */
         ti_tmp_s32 = ti_tmp_s32 + injddgdi_chnlData[cyl].regInjPls[INJ_1].dti;/*Workaround:Clarification required from Mr.Joerg*/
         #endif
         /* EasyCASE - */
         postPlsData->state = INJ_PI_COMPLETED;
         /* EasyCASE - */
         injddgdi_piExpCtr++; /* post injection counter */
         /* EasyCASE - */
         wes_tmp_s32 = (sint32) EpmHCrS_GetAngleCnt; /* Get angle clock value of now as start angle */
         /* EasyCASE - */
         wes_tmp_s32 -= INJVLVGDI_PHI_SEC_BUF; /* angle clock value of now minus security distance => immediate injection */
         /* EasyCASE - */
         wes_tmp_s32 = (sint32) ( (uint32) wes_tmp_s32 & MASK_24BIT);
         /* EasyCASE - */
         tv_tmp_s32 = 0; /* start angle injection */
         /* EasyCASE - */
         /* tv < 0  : start angle injection with an time offset to this start angle              */
         /* tv = 0  : start angle injection                                                      */
         /* tv = ti : result is an end angle injection                                           */
         /* tv > ti : result is an end angle injection with a time offset to this end angel      */
         
         /* Only available: INJHGDI_AG or INJHGDI_TI                                             */
         /* Thus End angle is mapped to start angle plus tv                                      */
         /* EasyCASE - */
         babortangle = ( (BNOESAB) ? INJHGDI_ABORTINJ_NO : INJHGDI_ABORTINJ_YES );
         /* Fill Structure Injection Data Set */
         injddgdi_InjDataSet = injddgdi_InjDataSetColl( cyl,
                 SINGLE_PULSE,
                 INJHGDI_AG,
                 babortangle,
                 wes_tmp_s32,
                 tv_tmp_s32,
                 ti_tmp_s32,
                 NO_PULSE_PAUSE,
                 INJHGDI_CVO_MEASINJ_NO,
                 injddgdi_InjAgAbort,
                 GPTA_GT0_US_TO_TICKS(InjVlvGdi_durVlvOffMn));
         /* EasyCASE - */
         /* Setup Injection Pulse */
         injSetDataRetVal_tmp_s8 = InjHGdi_Inj_SetData(&injddgdi_InjDataSet);
         /* EasyCASE - */
         #if (INJVLVPS_DIASMALLTI_SY > 0)
         /* EasyCASE - */
         /* Cj84x Diagnosis: send latest injection time to INJVLVPS */
         
         InjVlvPs_DiaTi(cyl, ti_tmp_s32);
         /* EasyCASE - */
         #endif /* (INJVLVPS_DIASMALLTI_SY > 0) */
         return INJ_REQ;
         /* EasyCASE ) */
         }
      else
         {
         /* post-injection is lower than treshold */
         /* => discard post injection pulse       */
         /* EasyCASE - */
         postPlsData->state = INJ_PI_COMPLETED;
         InjVvG_PstInjMode[cyl] = PSTINJ_SUPPRESSED;
         return NO_INJ_REQ;
         }
      }
   else
      {
      return NO_INJ_REQ;
      }
   }
/* EasyCASE ) */
#endif
/* EasyCASE ( 599
   getFirstInjCyl */
/****************************************************************
 function: inline function getFirstInjCyl()
 purpose:  get the number of the first injected cylinder
 ****************************************************************/
/* EasyCASE F */
LOCAL_INLINE void getFirstInjCyl(uint8 cyl)
   {
   uint8 frstinjcyl_temp_u8;
   /* EasyCASE - */
   #if (SY_CNG > 0)
   /* EasyCASE - */
   frstinjcyl_temp_u8 = injddcng_getFrstInjCyl();
   #endif
   #if (SY_GDIPFI > 0)
   /* EasyCASE - */
   frstinjcyl_temp_u8 = injddpfi_getFrstInjCyl();
   #endif
   /* EasyCASE - */
   #if ((SY_GDIPFI == 0) && (SY_CNG == 0))
   frstinjcyl_temp_u8 = FIRSTINJCYL;
   #endif
   if ((frstinjcyl_temp_u8 > ((uint8)(SY_ZYLZA - 1))))
      {
      /* EasyCASE ( 1705
         if high pressure start is available check bit B_sthdrpre */
      #if (SY_HDST > 0)
      /* functionality must be available independent of SY_STA */
      if (BSTHDRPRE)
         {
         /* Pre-injection active -> Do nothing */
         return;
         }
      #endif /* (SY_HDST > 0) */
      /* EasyCASE ) */
      #if (SY_CNG > 0)
      /* EasyCASE - */
      injddcng_CalcFrstInjCyl(cyl);
      #endif
      #if (SY_GDIPFI > 0)
      injddpfi_CalcFrstInjCyl(cyl);
      #endif
      /* EasyCASE - */
      #if ((SY_GDIPFI == 0) && (SY_CNG == 0))
      /* EasyCASE - */
      FIRSTINJCYL = cyl;
      /* EasyCASE - */
      #endif
      }
   }
/* EasyCASE ) */
/* EasyCASE ( 1252
   injddgdi_HPST_setModeGDI */
#if ( (SY_HDST > 1) && (SY_STA > 0) )
/* Options "automatic start" and "high pressure start" */
/* EasyCASE - */
/****************************************************************
 function: injddgdi_HPST_setModeGDI
 purpose:  set injection parameters to drive mode
 input:    none
 output:   none
 ****************************************************************/
/* EasyCASE F */
static void injddgdi_HPST_setModeGDI(void)
   {
   if (( injddgdi_hpstState != INJ_HPST_STATE_IDLE )
          && ( injddgdi_hpstState != INJ_HPST_STATE_COMPLETE ))
      {
      /* Request normal mode from driver circuit cj840 */
      injvlvps_SetState(INJVLVPS_RQ_MODE_GDI);
      /* EasyCASE - */
      /* Set booster time to default value */
      InjHGdi_Drv_SetTBoost(TIME_BOOSTER);
      }
   injPreEndCtr = 0;
   }
#endif /* ( (SY_HDST > 1) && (SY_STA > 0) ) */
/* EasyCASE ) */
/* EasyCASE ( 1265
   injddgdi_ats */
/* EasyCASE F */
/****************************************************************
 function: injddgdi_ats
 purpose:  CDrv-Testerinterface
 input:    none
 output:   none
 ****************************************************************/
#if (INJVLV_ATS_SY > 0)
static void injddgdi_ats(void)
   {
   uint8 i; /* counter */
   uint8 atsStatus; /* Actuator ID to access test_specific values */
   uint8 enaMask; /* mask 1, 2, 4, 8, ... */
   injddgdi_test_status_t status;
   for (i=0; i<SY_ZYLZA; i++)
      {
      atsStatus = ATS_GetStatus( ACTR_TST_INJ_ATS[i] );
      enaMask = (uint8)(1 << i);
      /* check if INJx test is set to active */
      if ((atsStatus == ATS_ST_ACT) && ((ATS_InjTstFlg_u8 & enaMask)!= enaMask ))
         {
         /* Set injtest_flag to enabled */
         ATS_InjTstFlg_u8 |= enaMask;
         /* start inj-test-function */
         status = injddgdi_Test (enaMask, ATS_tiInjLngth_C, ATS_tiInjPer_C, ATS_numInjImp_C);
         /* Save status in ats actr-value-array. If the function is started the first time */
         /* it returns TEST_OK information but for better monitoring of the Injection-Test */
         /* RUNNING information will be written in the actr-value-array. */
         if (status == INJDDGDI_TEST_OK)
            {
            ATS_UpdActrVal8 (INJDDGDI_TEST_ALREADY_RUNNING, ACTR_TST_INJ_ATS[i]);
            }
         else
            {
            ATS_UpdActrVal8 ( (uint8) status, ACTR_TST_INJ_ATS[i]);
            }
         }
      else
         {
         if ((atsStatus == ATS_ST_ACT) && ((ATS_InjTstFlg_u8 & enaMask) == enaMask))
            {
            /* test is already started get status */
            status = injddgdi_Test (enaMask, ATS_tiInjLngth_C, ATS_tiInjPer_C, GetInjStatus);
            /* save status in ats actr-value-array */
            ATS_UpdActrVal8 ( (uint8) status, ACTR_TST_INJ_ATS[i]);
            }
         else
            {
            if ((atsStatus != ATS_ST_ACT) && ((ATS_InjTstFlg_u8 & enaMask) == enaMask))
               {
               /* ATS Test is set to inactive, injtest_flag is still enabled */
               /* Stop injection test */
               injddgdi_Stoptest();
               /* test is stopped update status */
               status = injddgdi_Test (enaMask, ATS_tiInjLngth_C, ATS_tiInjPer_C, GetInjStatus);
               /* save status in ats actr-value-array */
               ATS_UpdActrVal8 ( (uint8) status, ACTR_TST_INJ_ATS[i]);
               /* set injtest_flag to disable so that a restart is possible */
               ATS_InjTstFlg_u8 &= (uint8)(~(uint32)enaMask);
               }
            else
               {
               ;
               }
            }
         }
      }
   }
/* EasyCASE ) */
/* EasyCASE ( 1266
   injddgdi_ats_ini */
/* EasyCASE F */
/****************************************************************
 function: injddgdi_ats_ini
 purpose:  Initialisierung der ATS-Variablen
 input:    none
 output:   none
 ****************************************************************/
CDRV_INLINE void injddgdi_ats_ini(void)
   {
   ATS_InjTstFlg_u8 = 0;
   /* Umspeichern in ein Array, damit die Identifier nicht aufeinanderfolgend generiert werden muessen */
   #if (SY_ZYLZA > 0)
   ACTR_TST_INJ_ATS[0] = ACTR_TST_INJ1_ATS;
   #endif
   
   #if (SY_ZYLZA > 1)
   ACTR_TST_INJ_ATS[1] = ACTR_TST_INJ2_ATS;
   #endif
   
   #if (SY_ZYLZA > 2)
   ACTR_TST_INJ_ATS[2] = ACTR_TST_INJ3_ATS;
   #endif
   
   #if (SY_ZYLZA > 3)
   ACTR_TST_INJ_ATS[3] = ACTR_TST_INJ4_ATS;
   #endif
   
   #if (SY_ZYLZA > 4)
   ACTR_TST_INJ_ATS[4] = ACTR_TST_INJ5_ATS;
   #endif
   
   #if (SY_ZYLZA > 5)
   ACTR_TST_INJ_ATS[5] = ACTR_TST_INJ6_ATS;
   #endif
   
   #if (SY_ZYLZA > 6)
   ACTR_TST_INJ_ATS[6] = ACTR_TST_INJ7_ATS;
   #endif
   
   #if (SY_ZYLZA > 7)
   ACTR_TST_INJ_ATS[7] = ACTR_TST_INJ8_ATS;
   #endif
   }
#endif /* (INJVLV_ATS_SY > 0) */
/* EasyCASE ) */
/* EasyCASE ( 1337
   getAngleMode */
/****************************************************************
 function: inline function getAngleMode
 purpose:  get the angle mode of an injection
 input:    uint8    : number of injection pulse
 uint32   : injection mode
 output:   uint8    : angle mode of injection pulse
 ****************************************************************/
/* EasyCASE F */
CDRV_INLINE uint8 getAngleMode(uint8 injNo, uint32 mode)
   {
   uint32 mode_tmp_u32;
   /* EasyCASE - */
   uint8 amode_tmp_u8;
   /* EasyCASE - */
   mode_tmp_u32 = mode >> (INJ_INJMODE_NOFBITS * injNo);
   /* EasyCASE - */
   amode_tmp_u8 = INJ_NO_INJ;
   if (SrvB_GetBitU32_B(mode_tmp_u32, INJ_INJMODE_BITPOS_STARTA))
      {
      amode_tmp_u8 = INJ_START_ANGLE_INJ;
      }
   if (SrvB_GetBitU32_B(mode_tmp_u32, INJ_INJMODE_BITPOS_ENDA))
      {
      amode_tmp_u8 = INJ_END_ANGLE_INJ;
      }
   if (SrvB_GetBitU32_B(mode_tmp_u32, INJ_INJMODE_BITPOS_TBSINGLE))
      {
      amode_tmp_u8 = INJ_TIME_BASED_SINGLE_INJ;
      }
   if (SrvB_GetBitU32_B(mode_tmp_u32, INJ_INJMODE_BITPOS_TBMULTI))
      {
      amode_tmp_u8 = INJ_TIME_BASED_MULTI_INJ;
      }
   return amode_tmp_u8;
   }
/* EasyCASE ) */
/* EasyCASE ( 1603
   injddgdi_StoreData */
/* EasyCASE F */
static void injddgdi_StoreData(uint8 cyl)
   {
   uint32 i; /* counter */
   uint32 injNo_tmp_u32; /* injection number */
   sint32 tv_tmp_s32; /*  */
   sint32 wesot_tmp_s32; /* local injection angle */
   uint8 amode_tmp_u8; /* local angle mode */
   #if (CVOCFG_SC > 0)
   uint8 pulsMsk=0; /*local Inj Pulse Mask*/
   sint8 pulsidx=0; /*local Inj Pulse Index*/
   IVGdiCtl_CvoAdpn_InjPlsInfo_t injpulse_info; /*Injection pulse information for calculation of dti*/
   
   #endif
   if (INJMODE(cyl) != NO_INJECTION)
      {
      injddgdi_chnlData[cyl].regInjPls[INJ_1].wes = WESOT1(cyl);
      injddgdi_chnlData[cyl].regInjPls[INJ_1].ti = TI1(cyl);
      injddgdi_chnlData[cyl].regInjPls[INJ_1].tpes = TPES1(cyl);
      injddgdi_chnlData[cyl].regInjPls[INJ_1].amode = getAngleMode(INJ_1, INJMODE(cyl));
      #if (CVOCFG_SC > 0)
      injpulse_info = injddgdi_CvoCollDtiData(cyl, INJ_1);
      injddgdi_chnlData[cyl].regInjPls[INJ_1].dti = IVGdiCtl_CvoAdpn_Get_delta_ti(&injpulse_info);
      injddgdi_dtiInj1[cyl] = injddgdi_chnlData[cyl].regInjPls[INJ_1].dti;
      #endif
      /* EasyCASE - */
      injddgdi_chnlData[cyl].regInjPls[INJ_2].wes = WESOT2(cyl);
      injddgdi_chnlData[cyl].regInjPls[INJ_2].ti = TI2(cyl);
      injddgdi_chnlData[cyl].regInjPls[INJ_2].tpes = TPES2(cyl);
      injddgdi_chnlData[cyl].regInjPls[INJ_2].amode = getAngleMode(INJ_2, INJMODE(cyl));
      #if (CVOCFG_SC > 0)
      injpulse_info = injddgdi_CvoCollDtiData(cyl, INJ_2);
      injddgdi_chnlData[cyl].regInjPls[INJ_2].dti = IVGdiCtl_CvoAdpn_Get_delta_ti(&injpulse_info);
      injddgdi_dtiInj2[cyl] = injddgdi_chnlData[cyl].regInjPls[INJ_2].dti;
      #endif
      /* EasyCASE - */
      #if (SY_MDI > 0)
      /* EasyCASE - */
      injddgdi_chnlData[cyl].regInjPls[INJ_3].wes = WESOT3(cyl);
      injddgdi_chnlData[cyl].regInjPls[INJ_3].ti = TI3(cyl);
      injddgdi_chnlData[cyl].regInjPls[INJ_3].tpes = TPES3(cyl);
      injddgdi_chnlData[cyl].regInjPls[INJ_3].amode = getAngleMode(INJ_3, INJMODE(cyl));
      #if (CVOCFG_SC > 0)
      injpulse_info = injddgdi_CvoCollDtiData(cyl, INJ_3);
      injddgdi_chnlData[cyl].regInjPls[INJ_3].dti = IVGdiCtl_CvoAdpn_Get_delta_ti(&injpulse_info);
      injddgdi_dtiInj3[cyl] = injddgdi_chnlData[cyl].regInjPls[INJ_3].dti;
      #endif
      /* EasyCASE - */
      injddgdi_chnlData[cyl].regInjPls[INJ_4].wes = WESOT4(cyl);
      injddgdi_chnlData[cyl].regInjPls[INJ_4].ti = TI4(cyl);
      injddgdi_chnlData[cyl].regInjPls[INJ_4].tpes = TPES4(cyl);
      injddgdi_chnlData[cyl].regInjPls[INJ_4].amode = getAngleMode(INJ_4, INJMODE(cyl));
      #if (CVOCFG_SC > 0)
      injpulse_info = injddgdi_CvoCollDtiData(cyl, INJ_4);
      injddgdi_chnlData[cyl].regInjPls[INJ_4].dti = IVGdiCtl_CvoAdpn_Get_delta_ti(&injpulse_info);
      injddgdi_dtiInj4[cyl] = injddgdi_chnlData[cyl].regInjPls[INJ_4].dti;
      #endif
      /* EasyCASE - */
      #endif /*(SY_MDI > 0) */
      /* EasyCASE - */
      #if (SY_MDI > 0 && SY_NSP >0 )
      if (( getAngleMode(INJ_POST, INJMODE(cyl)) == INJ_TIME_BASED_SINGLE_INJ )
             && ( injddgdi_chnlData[cyl].postInjPls.state != INJ_PI_COMPLETED )
             && ( TINSPA(cyl) != 0 ))
         {
         injddgdi_chnlData[cyl].postInjPls.ti = TINSPA(cyl);
         injddgdi_chnlData[cyl].postInjPls.state = INJ_PI_REQUEST; /* Note: Overwrites maybe state INJ_PI_MI_PENDING */
         }
      #else /*(SY_MDI > 0 && SY_NSP >0) */
      /* EasyCASE - */
      injddgdi_chnlData[cyl].postInjPls.state = INJ_PI_NO_REQ;
      /* EasyCASE - */
      #endif /*(SY_MDI > 0 && SY_NSP >0) */
      /* EasyCASE - */
      #if (CVOCFG_SC > 0)
      /* EasyCASE - */
      #if (INJSYS_BENCHCVO_SC > 0)
      if (InjSys_stTiBenchCvo_C > 0)
         {
         if ((injddgdi_trigCvoState != CVO_MEAS_ACTIVE) && (SrvB_GetBitU16_B(IVGdiCtl_BenchCvoCylMsk_C,cyl)))
            {
            /*Trigger TEST measurement on the first Pulse*/
            injddgdi_chnlData[cyl].regInjPls[INJ_1].bcvomeaspuls = TRUE;
            
            injddgdi_trigCvoState = CVO_MEAS_TRIGGERED;
            }
         }
      else
         {
         #endif/*(INJSYS_BENCHCVO_SC > 0)*/
         if ((injddgdi_trigCvoState == CVO_MEAS_TRIGGERED)&&(SrvB_GetBitU16_B(injddgdi_CVOMeasData.cvo_meascylmsk,cyl)))
            {
            #if (CVOCFG_SC > 1)
            /* Identify the number of injection pulses, based on the previous injection cyle */
            pulsMsk = (uint8)((1 << InjDDGdi_nrInjLstCyc[cyl]) - 1);
            /* Only the injection pulses released by coordinator remains */
            pulsMsk &= InjSys_idxMaskCvo;
            #else /*for (CVOCFG_SC = 1)*/
            /*Compute Injection Pulse number from InjSys_stAdpnEnadCvo_Ary and InjSys_stCtrlEnadCvo_Ary*/
            pulsMsk=(InjSys_stAdpnEnadCvo_Ary [cyl] | InjSys_stCtrlEnadCvo_Ary [cyl]);
            #endif /*(CVOCFG_SC > 1)*/
            if (injddgdi_CVOMeasData.cvo_measinjnum!=MAXBYTE)
               {
               /*cvo_measinjnum has to be transformed to a mask information and considered*/
               pulsMsk &= ( 1u<<injddgdi_CVOMeasData.cvo_measinjnum );
               }
            /*********TEST CODE**************/
            injddgdi_measpulseMsk =pulsMsk;
            /*********TEST CODE**************/
            /*Reset the mask for cylinder if needed, or in case of Basic adaptation*/
            if (((injddgdi_meascylmsk & (~EVZAUSTOT)) == 0) || (InjSys_flgBascAdpnCvo))
               {
               injddgdi_meascylmsk = (uint8)((1 << SY_ZYLZA) - 1);
               }
            /*Check if the cylinder is released for measure*/
            if (SrvB_GetBitU8_B(injddgdi_meascylmsk, cyl))
               {
               /*********Select the rightmost pulse from the pulsemask computed above.
                for CVO measurement***********/
               if (injddgdi_lstMeasPulse[cyl] == INJ_1)
                  {
                  pulsidx = (sint8) INJ_4;
                  }
               else
                  {
                  /*Decrement the pulse number so that it points to the pulse
                   previous to the last measured pulse*/
                  pulsidx = (sint8) ((injddgdi_lstMeasPulse[cyl]) - 1u);
                  }
               /*loop through the pulse mask to select the right most pulse*/
               for (; pulsidx >= INJ_1; pulsidx--)
                  {
                  if (SrvB_GetBitU8_B(pulsMsk, pulsidx))
                     {
                     /* EasyCASE < */
                     injddgdi_chnlData[cyl].regInjPls[pulsidx].bcvomeaspuls = TRUE;
                     break;/*Once the pulse is identified for measurement breakout of the loop*/
                     /* EasyCASE > */
                     }
                  else
                     {
                     injddgdi_lstMeasPulse[cyl] = (uint8) pulsidx;
                     }
                  }
               }
            }
         else
            {
            /*Do nothing*/
            }
         #if (INJSYS_BENCHCVO_SC > 0)
         }
      #endif /*(INJSYS_BENCHCVO_SC > 0)*/
      #endif /* (CVOCFG_SC > 0) */
      for (i = INJ_1; i < INJVLV_NOI; i++)
         {
         amode_tmp_u8 = injddgdi_chnlData[cyl].regInjPls[i].amode;
         if ((injddgdi_chnlData[cyl].regInjPls[i].ti != 0) && (amode_tmp_u8 != INJ_NO_INJ))
            {
            injNo_tmp_u32 = i;
            switch (amode_tmp_u8)
               {
               case INJ_START_ANGLE_INJ:
                  /* reference injection with start angle*/
                  /* EasyCASE ( 1607
                     Search reference angle of inj i
                     (start angle) */
                  tv_tmp_s32 = 0;
                  /* EasyCASE - */
                  wesot_tmp_s32 = injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32].wes;
                  while ((injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32].tpes != 0) && (injNo_tmp_u32 > 0))
                     {
                     tv_tmp_s32 = tv_tmp_s32 + (sint32) injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32 - 1].ti
                             + (sint32) injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32].tpes;
                     /* EasyCASE - */
                     injNo_tmp_u32--;
                     /* EasyCASE - */
                     wesot_tmp_s32 = injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32].wes;
                     }
                  /* EasyCASE ) */
                  break;
               case INJ_END_ANGLE_INJ:
                  /* reference injection with end angle*/
                  /* EasyCASE ( 1611
                     Search reference angle of inj i
                     (end angle) */
                  /* Referenz-ES mit Endewinkel*/
                  tv_tmp_s32 = (sint32) injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32].ti;
                  wesot_tmp_s32 = injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32].wes;
                  while ((injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32].tpes != 0)
                          && (injNo_tmp_u32 < (INJVLV_NOI - 1)))
                     {
                     tv_tmp_s32 = tv_tmp_s32 + (sint32) injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32].tpes
                             + (sint32) injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32 + 1].ti;
                     /* EasyCASE - */
                     injNo_tmp_u32++;
                     /* EasyCASE - */
                     wesot_tmp_s32 = injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32].wes;
                     }
                  /* EasyCASE ) */
                  break;
               case INJ_TIME_BASED_MULTI_INJ:
                  /* time based multi injection*/
                  /* EasyCASE ( 1611
                     Search start time of time based multi injection */
                  /* Search start time of inj i.
                   Injection angle is always 0 */
                  /* EasyCASE - */
                  tv_tmp_s32 = 0;
                  wesot_tmp_s32 = 0;
                  while ((injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32].amode == INJ_TIME_BASED_MULTI_INJ)
                          && (injNo_tmp_u32 < (INJVLV_NOI)))
                     {
                     tv_tmp_s32 = tv_tmp_s32 + (sint32) injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32].tpes
                             + (sint32) injddgdi_chnlData[cyl].regInjPls[injNo_tmp_u32].ti;
                     /* EasyCASE - */
                     injNo_tmp_u32++;
                     }
                  /* EasyCASE ) */
                  break;
               default:
                  /* in case of invalid/no requests reset tv and wes */
                  /* EasyCASE - */
                  tv_tmp_s32 = 0;
                  wesot_tmp_s32 = 0;
                  break;
               }
            injddgdi_chnlData[cyl].regInjPls[i].tv = tv_tmp_s32;
            /* EasyCASE - */
            injddgdi_chnlData[cyl].regInjPls[i].wes = (sint16) wesot_tmp_s32;
            /* EasyCASE - */
            /* output parameter set for injection pulse No. i
            
             injddgdi_chnlData[cyl].regInjPls[i].ti
             injddgdi_chnlData[cyl].regInjPls[i].wes
             injddgdi_chnlData[cyl].regInjPls[i].tv
            
             */
            }
         else
            {
            /* No injection i on cylinder cyl */
            /* erase possible injection requests from i ... NO_INJ
             to avoid output of unwanted injection pulses */
            for (; i < INJVLV_NOI; i++)
               {
               injddgdi_chnlData[cyl].regInjPls[i].ti = 0;
               injddgdi_chnlData[cyl].regInjPls[i].amode = INJ_NO_INJ;
               }
            /* break out of loop, because no further injections will be considered */
            break;
            }
         }
      }
   else
      {
      /* no Update
       required */
      }
   }
/* EasyCASE ) */
/* EasyCASE ( 1981
   injddgdi_InjDataSetColl */
/****************************************************************
 function: injddgdi_InjDataSetColl
 purpose:  collect injection data for InjHgdi_setData() function.
 input:    uint8:                cylinder number
 uint16:               number of pulses in a pulse chain
 InjHGdi_InjType_e:    type of injection
 bool:                 abort angle active / inactive
 sint32:               reference mark (reference angle
 or reference time dependent from type)
 sint32:               time offset time to reference mark
 sint32:               injection time
 sint32:               pause time for pulse chain
 bool:                 measure valve voltage (CVO)
 sint32:               abort angle,
 uint32:               minimum Valve Off Time
 (delay between closing and reopening)
 output:               InjDataSet struct
 ****************************************************************/
/* EasyCASE F */
LOCAL_INLINE InjHGdi_InjDataSet_t injddgdi_InjDataSetColl(uint8 cyl, uint16 numPls, InjHGdi_InjType_e InjType,
        InjHGdi_InjAbort_e abort_b, sint32 phitInjRef, sint32 tiInjRef, sint32 tiInjDuration, sint32 tiInjPlsPause, InjHGdi_InjCVOMeas_e CVOMeas_b,
        sint32 InjAgAbort, uint32 tiValveOffTime)
   {
   InjHGdi_InjDataSet_t InjDataSet_tmp;
   /* EasyCASE - */
   /* channel */
   InjDataSet_tmp.chl = cyl;
   
   /* number of pulses in a pulse chain */
   InjDataSet_tmp.numPls = numPls;
   
   /* abort angle status */
   InjDataSet_tmp.abort_b = abort_b;
   
   /* reference angle / reference angle - reference time = start angle of injection */
   /* absolute value of the angle clock */
   InjDataSet_tmp.InjPosRef = (uint32) phitInjRef;
   
   /* reference time / reference angle - reference time = start angle of injection */
   InjDataSet_tmp.InjTiOffs = tiInjRef;
   
   /* injection time */
   InjDataSet_tmp.InjTi = (uint32) tiInjDuration;
   
   /* pause time for pulse chain */
   InjDataSet_tmp.InjTiPlsPause = (uint32) tiInjPlsPause;
   /* EasyCASE - */
   /* measure valve voltage (CVO) */
   InjDataSet_tmp.CVOMeas_b = CVOMeas_b;
   
   /* type of injection, angle or time based */
   /* EasyCASE - */
   InjDataSet_tmp.type = InjType;
   /* EasyCASE - */
   /* abort angle */
   InjDataSet_tmp.InjAgAbort = (uint32) InjAgAbort;
   /* EasyCASE - */
   /* valve lock time */
   InjDataSet_tmp.InjTLock = tiValveOffTime;
   return InjDataSet_tmp;
   }
/* EasyCASE ) */
#if (CVOCFG_SC > 0)
/* EasyCASE ( 1643
   injddgdi_calcPauseTime */
/****************************************************************
 function: injddgdi_calcPauseTime
 purpose:  Calculate Pause time for an Injection Pulse with respect to its predecessor
 input:    uint8 :      cylinder no.
 uint8:       Injection Pulse number.
 output:   Pause time(1us Quantisation)
 Note:     At the moment This function cannot handle negative injection angles(i.e Inj Pulses after TDC). This Topic will be taken later.
 ****************************************************************/
/* EasyCASE F */
static uint16 injddgdi_calcPauseTime(uint8 cyl, uint8 injnum)
   {
   uint32 tpause =0;
   sint16 diffangle_tmp_s16;
   uint8 amode_tmp_u8; /* local angle mode */
   if (injnum > INJ_1)
      {
      /* EasyCASE ( 1689
         Check Angle mode of Pulse */
      amode_tmp_u8=injddgdi_chnlData[cyl].regInjPls[injnum].amode;
      switch (amode_tmp_u8)
         {
         case INJ_START_ANGLE_INJ:
            if (injddgdi_chnlData[cyl].regInjPls[injnum].tpes == 0)
               {
               /* EasyCASE ( 1690
                  Direct Angle reference(Start Angle) */
               if (injddgdi_chnlData[cyl].regInjPls[injnum-1].amode==INJ_START_ANGLE_INJ)
                  {
                  tpause = injddgdi_chnlData[cyl].regInjPls[injnum-1].ti +(uint32)injddgdi_chnlData[cyl].regInjPls[injnum-1].tv;
                  }
               else
                  {
                  /*Do nothing*/
                  }
               diffangle_tmp_s16 = (injddgdi_chnlData[cyl].regInjPls[injnum-1].wes-injddgdi_chnlData[cyl].regInjPls[injnum].wes);
               /* EasyCASE - */
               /*Step1:Transformation of Angle Quantisation from 0.0234DegCA to 0.02197CA.
                Step2:Angle to Time Conversion(GT0 Quantisation)
                Step3:Transformation of Time Quantisation from 400ns to 1usecs .
                Step4:Compute Pause Time.
                */
               tpause = ((uint32)((injddgdi_GT1AngleToGT0Time(WESB2HWE(diffangle_tmp_s16))*4)/10)-(tpause));
               /* EasyCASE ) */
               }
            else
               {
               /* EasyCASE ( 1691
                  In-Direct Start Angle reference */
               tpause = (uint32)(injddgdi_chnlData[cyl].regInjPls[injnum].tpes);
               /* EasyCASE ) */
               }
            break;
         case INJ_END_ANGLE_INJ:
            if ((injddgdi_chnlData[cyl].regInjPls[injnum-1].amode==INJ_END_ANGLE_INJ)&&(injddgdi_chnlData[cyl].regInjPls[injnum-1].tpes > 0))
               {
               /* EasyCASE ( 1692
                  InDirect  End Angle reference(End Angle) */
               tpause = (uint32)injddgdi_chnlData[cyl].regInjPls[injnum-1].tpes;
               /* EasyCASE ) */
               }
            else
               {
               /* EasyCASE ( 1694
                  Previous Pulse could be a Direct or Indirect Start Angle Pulse OR a Direct End Angle Pulse */
               /* EasyCASE = */
               if ((injddgdi_chnlData[cyl].regInjPls[injnum-1].amode==INJ_START_ANGLE_INJ))
                  {
                  /*Direct or Indirect Start Angle Pulse*/
                  tpause = injddgdi_chnlData[cyl].regInjPls[injnum-1].ti +(uint32)(injddgdi_chnlData[cyl].regInjPls[injnum-1].tv+injddgdi_chnlData[cyl].regInjPls[injnum].tv);
                  }
               else
                  {
                  /* EasyCASE ( 1695
                     Direct End Angle Pulse */
                  tpause = (uint32)injddgdi_chnlData[cyl].regInjPls[injnum].tv;
                  /* EasyCASE ) */
                  }
               diffangle_tmp_s16 = (injddgdi_chnlData[cyl].regInjPls[injnum-1].wes-injddgdi_chnlData[cyl].regInjPls[injnum].wes);
               /*Step1:Transformation of Angle Quantisation from 0.0234fCA to 0.02197fCA.
                Step2:Angle to Time Conversion(GT0 Quantisation)
                Step3:Transformation of Time Quantisation from 400ns to 1usecs .
                Step4:Compute Final Pause Time.*/
               tpause = ((uint32)((injddgdi_GT1AngleToGT0Time(WESB2HWE(diffangle_tmp_s16))*4)/10)-(tpause));
               /* EasyCASE ) */
               }
            break;
         default:
            break;
         }
      /* EasyCASE ) */
      }
   else
      {
      /* First Injection Pulse : Pause time = 0*/
      tpause = 0;
      }
   /* EasyCASE < */
   return (uint16)(tpause);
   /* EasyCASE > */
   }
/* EasyCASE ) */
/* EasyCASE ( 1682
   injddgdi_getTiDesOpen */
/* EasyCASE = */
/* EasyCASE F */
static uint16 injddgdi_getTiDesOpen(uint8 cyl,uint8 injno)
   {
   uint16 tiDesOpen;
   switch (injno)
      {
      case 0:
         tiDesOpen=InjSys_tiDesOpenInjCvo1_Ary[cyl];
         break;
      case 1:
         tiDesOpen=InjSys_tiDesOpenInjCvo2_Ary[cyl];
         break;
      case 2:
         tiDesOpen=InjSys_tiDesOpenInjCvo3_Ary[cyl];
         break;
      case 3:
         tiDesOpen=InjSys_tiDesOpenInjCvo4_Ary[cyl];
         break;
      default:
         tiDesOpen=0;
         break;
      }
   /* EasyCASE < */
   return(tiDesOpen);
   /* EasyCASE > */
   }
/* EasyCASE ) */
#endif
/* EasyCASE - */
#if (INJTMNGDIAGPRS_SC > 0)
/* EasyCASE ( 1716
   injddgdi_StoreMeasData */
/****************************************************************
 function: injddgdi_StoreMeasData ()
 purpose: calculation and storage of CSERS measurement data to ASW interface.
 input:   uint8                     : channel cyl
 output:  void                      : -
 ****************************************************************/
/* EasyCASE F */
static void injddgdi_StoreMeasData(uint8 cyl)
   {
   uint inj;
   
   /* clear CSERS ASW interface variables before storage of new data */
   for (inj = INJ_1; inj < INJVLV_NOI; inj++)
      {
      InjVvG_agInjPlsMeas[inj] = MINSINT16; /* -32766 = -768DegKW is default value for injection angle */
      InjVvG_tiInjPlsMeas[inj] = 0;
      InjVvG_tiPseInjPlsMeas[inj] = MINSINT16; /* is default value for pause time (-32,7ms) */
      }
   if (GET_InjSys_flgCatHeatgOpModDiag == TRUE)
      {
      /* number of measured injection pulses */
      InjVvG_nrInjPlsMeas = injddgdi_chnlMeasData[cyl].nrInjPls;
      /* cylinder counter for measured pulses */
      InjVvG_cntCylInjPlsMeas = cyl;
      if (injddgdi_chnlMeasData[cyl].nrInjPls > 0)
         {
         /* Start calculation of tpes, injAngle and ti with puls 0.
          Return value of injddgdi_calc_tv() is not needed.
          ti_tv is set to FAULT value MINSINT16 because there is no previous puls available */
         /* MISRA RULE 16.2, 16.10 VIOLATION: Recursive call - function will be called max. 4 times, with a runtime of total max. 2,7us.
          The return value of injddgdi_calc_tv() is not needed here. */
         injddgdi_calc_tv(0, cyl, MINSINT16);
         }
      }
   else
      {
      /* reset number of measured injection pulses */
      InjVvG_nrInjPlsMeas = 0;
      /* reset cylinder counter for measured pulses */
      InjVvG_cntCylInjPlsMeas = 255;
      }
   /* EasyCASE ( 1786
      clear CSERS measurement data */
   injddgdi_chnlMeasData[cyl].nrInjPls = 0;
   injddgdi_chnlMeasData[cyl].amode = 0;
   for (inj = INJ_1; inj < INJVLV_NOI; inj++)
      {
      injddgdi_chnlMeasData[cyl].measInjPls[inj].injAg = MINSINT16; /* -32766 = -768degKW is default value for injection angle */
      injddgdi_chnlMeasData[cyl].measInjPls[inj].tv = 0;
      injddgdi_chnlMeasData[cyl].measInjPls[inj].ti = 0;
      }
   /* EasyCASE ) */
   }
/* EasyCASE ) */
/* EasyCASE ( 1720
   injddgdi_calc_tv */
/****************************************************************
 function: injddgdi_calc_tv
 purpose:  Function to calculate the pause time, the injection time and injection angle of an injection pulse
 input:    uint8 numInj:         injection number.
 uint8 cyl:            cylinder number.
 sint32 tv_ti:         calculated tv or ti of previous puls.
 output:   sint16 :              tv of end angle injection
 Note:     The cunction calculates the pause time of an injection pulse out of the measured time tv
 and the measured ti and tv of the previous puls (START ANLGE) or the following puls (END ANGLE).
 If the puls was an angle based puls, the angle is stored to the ASW interface. The injection time
 ti is allways stored to the ASW interface.
 injddgdi_calc_tv() calls itself recursive for calculation of the pause time. There will be max. 4 recursions.
 ****************************************************************/
/* EasyCASE F */
static sint16 injddgdi_calc_tv(uint8 numInj, uint8 cyl, sint32 tv_ti)
   {
   sint16 ret_tv = MAXSINT16; /* return value - set to default value for calculation of pausetime */
   sint32 tmp_s32; /* temporary variable for local calculations */
   /* pointer on structure of measured puls data of acutal injection puls */
   injddgdi_pulseMeasData_t *actMeasInjPls = &injddgdi_chnlMeasData[cyl].measInjPls[numInj];
   sint32 tv_s32 = actMeasInjPls->tv; /* measured tv for acutal puls */
   uint32 ti_u32 = actMeasInjPls->ti; /* measured injection time for acutal puls */
   uint8 amode_u8 = injddgdi_chnlMeasData[cyl].amode;
   amode_u8 = GET_AMODE_FROM_BYTE(numInj, amode_u8); /* angle mode of actual measured puls */
   switch (amode_u8)
      {
      case INJ_END_ANGLE_INJ:
         /* EasyCASE ( 1744
            End angle based injection */
         /* End angle injection:
          ti_0         ti_1         ti_2
          ____  tpes_0 ____  tpes_1 _____
          |____|------>|____|------>|_____|
          ^
          wesot_2
          tv_2 = ti_2;
          tv_1 = ti_1 + tpes_1 + ti_2 = ti_1 + tpes_1 + tv_2;
          tv_0 = ti_0 + tpes_0 + ti_1 + tpes_1 + ti_2 = ti_0 + tpes_0 + tv_1;
          ==> tpes[n] = tv[n] - ti[n] - tv[n+1];
          */
         if (((uint32)tv_s32 > ti_u32) &&
                 ((numInj + 1) < injddgdi_chnlMeasData[cyl].nrInjPls))
            {
            /* regular end angle based injection puls; calculate pause time for this puls: */
            /* tv_s32 is grater 0, no conflict with uint32 cast */
            /* calculation in START ANGLE mode:
             InjVvG_tiPseInjPlsMeas[numInj] = -tv_s32  - tv_ti + tmp_s32
             --> tv_ti has to be negative.
             tv_ti is only used for calculation of START ANGLE based injection pulses */
            /* MISRA RULE 16.2 VIOLATION: Recursive call - function will be called max. 4 times,
             with a total runtime of max. 2,7us */
            tmp_s32 = (sint32)injddgdi_calc_tv(numInj + 1, cyl, -(tv_s32 - (sint32)ti_u32));
            
            /* if reference puls is missing, calc_tv() returns MAXSINT16 --> set pause time to MAXSINT16 */
            InjVvG_tiPseInjPlsMeas[numInj] = (sint16)((tmp_s32 >= MAXSINT16) ? MAXSINT16 : ( tv_s32 - (sint32)ti_u32 - tmp_s32 ) );
            }
         else
            {
            /* EasyCASE ( 1743
               last end angle injection or
               reference injection with end angle */
            /* Check if this is the reference end angle based injection puls */
            if (((uint32)tv_s32 == ti_u32))
               {
               /* This is the reference end angle injection */
               InjVvG_agInjPlsMeas[numInj] = actMeasInjPls->injAg;
               /* EasyCASE - */
               /* This puls has no pause time. Set pause time to 0 */
               InjVvG_tiPseInjPlsMeas[numInj] = 0;
               }
            else
               {
               /* last end angle injection, but not the reference injection.
                Injection angle is unkonown and stays at default value -768øKW */
               }
            /* Check if last injection puls is reached */
            if ((numInj + 1) < injddgdi_chnlMeasData[cyl].nrInjPls)
               {
               /* This is not the last puls, calculate next puls.
                return value of injddgdi_calc_tv is not needed. */
               /* MISRA RULE 16.2, 16.10 VIOLATION: Recursive call - function will be called max. 4 times, with a runtime of total max. 2,7us.
                The return value of injddgdi_calc_tv() is not needed here. */
               injddgdi_calc_tv( numInj + 1, cyl, 0 );
               }
            else
               {
               /* last injection puls reached. No more measured injection pulses */
               }
            /* EasyCASE ) */
            }
         /* if this is not the first puls and
          if the angle of this puls and the previous puls is not equal, then return the time of the delta angle for tv.
          Don't change order! If numInj is 0, there would be access to array element [-1]. */
         /* IGNORE RULE 489: operation on pointer needed in the following block */
         if ((numInj > 0) &&
                 (actMeasInjPls->injAg != (actMeasInjPls-1)->injAg))
            {
            /* this puls and the previous puls don't have the same reference angle.
             Return time of difference angle minus tv to calculate tpes.
             Angles are relative to TDC */
            tmp_s32 = (sint32)((actMeasInjPls-1)->injAg - actMeasInjPls->injAg);
            tmp_s32 = HWE2RKTI( injddgdi_GT1AngleToGT0Time( WESB2HWE(tmp_s32) ) );
            ret_tv = -((sint16)(tmp_s32 - tv_s32));
            }
         else
            {
            /* return value tv will be used to calculate pause time of previous puls */
            ret_tv = (sint16)tv_s32;
            }
         break;
         /* EasyCASE ) */
      case INJ_START_ANGLE_INJ:
         /* EasyCASE ( 1741
            Start angle based injection puls */
         /* Start angle injection:
          ti_0         ti_1         ti_2
          ____  tpes_1 ____  tpes_2 _____
          |____|<------|____|<------|_____|
          ^
          wesot_0
         
          tv_0 = 0;
          tv_1 = tpes_1 + ti_0;
          tv_2 = tpes_2 + ti_1 + tpes_1 + ti_0 = tpes_2 + ti_1 + tv_1;
          ==> tpes[n] = tv[n] - ti[n-1] - tv[n-1];
          */
         if (tv_s32 == 0)
            {
            /* This is the rreference pulse with start angle */
            InjVvG_tiPseInjPlsMeas[numInj] = 0;
            InjVvG_agInjPlsMeas[numInj] = actMeasInjPls->injAg;
            /* EasyCASE - */
            /* If the previous puls is an end angle based injection with reference time,
             whos reference puls is missing, then the angle difference has to be calculated.
             When tv[n-1] > ti[n-1] puls n-1 must be an end angle based pulse with pause time */
            /* IGNORE RULE 489: operation on pointer needed in the following block */
            if ((numInj > 0) &&
                    ( (actMeasInjPls-1)->tv > (sint32)((actMeasInjPls-1)->ti) ))
               {
               /* The previous puls is end angle based with reference time. The reference puls
                is missing. Return time of difference angle for tpes calculation in END ANGLE based
                injection puls. Angles are relative to TDC */
               tmp_s32 = (sint32)((actMeasInjPls-1)->injAg - actMeasInjPls->injAg);
               tmp_s32 = HWE2RKTI( injddgdi_GT1AngleToGT0Time( WESB2HWE(tmp_s32) ) );
               /* if the pausetime exceeds the max. value, the pause time will be set to FAULT value */
               tmp_s32 = (tmp_s32 > MAXSINT16) ? MINSINT16 : tmp_s32;
               
               /* calculation in END ANGLE mode:
                tpes =  tv_s32 - ti_u32 - injddgdi_calc_tv()
                injddgdi_calc_tv() return value has to be ti(angleDiff)*(-1) */
               ret_tv = (sint16)(-tmp_s32);
               }
            }
         else
            {
            /* EasyCASE ( 1864
               start angle injection with pause time */
            if (tv_ti > MINSINT16)
               {
               /* Check if reference puls for start angle based puls with pause time is missing.
                Check for (numInj > 0) is not necessary because tv_ti is greater MINSINT16
                which is set at the first function call of injddgdi_calc_tv() */
               /* IGNORE RULE 489: operation on pointer needed in the following block */
               if (actMeasInjPls->injAg != (actMeasInjPls-1)->injAg)
                  {
                  /* the reference puls for this puls is missing or has moved.
                   calculate pause time out of difference angle */
                  /* EasyCASE - */
                  /* this puls and the previous puls don't have the same reference angle.
                   Return time of difference angle for tv.
                   Angles are relative to TDC */
                  tmp_s32 = (sint32)((actMeasInjPls-1)->injAg - actMeasInjPls->injAg);
                  tmp_s32 = HWE2RKTI( injddgdi_GT1AngleToGT0Time( WESB2HWE(tmp_s32) ) );
                  /* if the pausetime exceeds the max. value, the pause time will be set to FAULT value */
                  tmp_s32 = (tmp_s32 > MAXSINT16) ? MINSINT16 : tmp_s32;
                  
                  /* calculation in END ANGLE mode:
                   tpes =  tv_s32 - ti_u32 - injddgdi_calc_tv()
                   injddgdi_calc_tv() return value has to be (ti(angleDiff) + tv)*(-1) */
                  /* tv_s32 is negativ */
                  ret_tv = (sint16)(tv_s32 - tmp_s32);
                  }
               else
                  {
                  tmp_s32 = 0;
                  }
               /* calculation of pause time */
               InjVvG_tiPseInjPlsMeas[numInj] = (sint16)( (tmp_s32 - tv_ti) - tv_s32 );
               /* EasyCASE - */
               /* no measured injection angle available for this pulse.
                InjVvG_agInjPlsMeas[numInj] stays at default value -768øKW */
               }
            else
               {
               /* first measured puls in this puls chain.
                Reference puls is missing -> no pause time available */
               /* InjVvG_tiPseInjPlsMeas[numInj] stays at default value */
               }
            /* EasyCASE ) */
            }
         if ((numInj + 1) < injddgdi_chnlMeasData[cyl].nrInjPls)
            {
            /* if this is not the last puls, calculate next puls.
             return value of injddgdi_calc_tv is not needed. */
            /* MISRA RULE 16.2, 16.10 VIOLATION: Recursive call - function will be called max. 4 times, with
             a runtime of total max. 2,7us. The return value of injddgdi_calc_tv() is not needed here. */
            injddgdi_calc_tv( numInj + 1, cyl, -tv_s32 + (sint32)ti_u32 );
            }
         else
            {
            /* no more measured injection pulses */
            }
         /* EasyCASE ) */
         break;
      default:
         /* this case should never happen. amode has to be start or end angle based */
         break;
      }
   /* storage of ti is the same for all angle modes */
   InjVvG_tiInjPlsMeas[numInj] = ti_u32;
   /* EasyCASE - */
   /* EasyCASE < */
   return ret_tv;
   /* EasyCASE > */
   }
/* EasyCASE ) */
#endif /* (INJTMNGDIAGPRS_SC > 0) */
/* EasyCASE ) */
/* EasyCASE ( 299
   functions */
/* EasyCASE ( 313
   injddgdi_MonNumInj */
/****************************************************************
 function: injddgdi_MonNumInj
 purpose:  returns the number of injections for system monitoring
 input:    none
 output:   number of monitored injections (with overflow)
 ****************************************************************/
/* EasyCASE F */
uint32 injddgdi_MonNumInj(void)
   {
   uint32 injPlsStrtCtr_tmp_u32;
   /* EasyCASE - */
   /* injection monitoring */
   injPlsStrtCtr_tmp_u32 = InjHGdi_Drv_GetStartedInjCtr();
   /* EasyCASE - */
   /* EasyCASE < */
   return (injPlsStrtCtr_tmp_u32);
   /* EasyCASE > */
   }
/* EasyCASE ) */
/* EasyCASE ( 860
   injddgdi_InjSetPulseTimeBased */
/****************************************************************
 function: injddgdi_InjSetPulseTimeBased
 purpose:  Setup Injection Pulse, time-based
 input:    uint8  : channel cyl,
 sint32 : time offset in æs counted from
 calling point of this routine,
 sint32 : pulse duration time in æs
 output:   void
 ****************************************************************/
/* EasyCASE F */
void injddgdi_InjSetPulseTimeBased(uint8 cyl, sint32 pulseStartTimeOffset, sint32 pulseDuration)
   {
   sint32 ti_tmp_s32;
   sint32 StartTime_tmp_s32;
   sint8 injSetDataRetVal_tmp_s8;
   /* EasyCASE - */
   ti_tmp_s32 = (sint32) RKTI2HWE((uint32)pulseDuration); /* change to hwe resolution */
   /* EasyCASE - */
   #if (CVOCFG_SC > 0)
   /* CVO Adaption dti */
   ti_tmp_s32 = ti_tmp_s32 + injddgdi_chnlData[cyl].regInjPls[INJ_1].dti;/*Workaround:Clarification required from Mr.Joerg*/
   #endif
   /* EasyCASE - */
   StartTime_tmp_s32 = (sint32)(RKTI2HWE((uint32)pulseStartTimeOffset) + Gpta_GetGT0_GPTA0); /* change to hwe resolution */
   /* EasyCASE - */
   /* Fill Structure Injection Data Set */
   injddgdi_InjDataSet = injddgdi_InjDataSetColl(cyl, SINGLE_PULSE, INJHGDI_TI, INJHGDI_ABORTINJ_NO,
           StartTime_tmp_s32, REFERENCE_TIME_ZERO, ti_tmp_s32, NO_PULSE_PAUSE, INJHGDI_CVO_MEASINJ_NO, injddgdi_InjAgAbort,
           GPTA_GT0_US_TO_TICKS(InjVlvGdi_durVlvOffMn));
   /* EasyCASE - */
   /* Setup Injection Pulse */
   injSetDataRetVal_tmp_s8 = InjHGdi_Inj_SetData(&injddgdi_InjDataSet);
   /* EasyCASE - */
   InjHGdi_Drv_Trig(); /* Trigger hwe */
   }
/* EasyCASE ) */
/* EasyCASE ( 1051
   injddgdi_Test */
/****************************************************************
 function: injddgdi_Test
 purpose:  Setup Injection activator test
 input:    uint16   : channel cylmsk, bit coded
 sint32   : duration of injection pulse in æs
 uint32   : period of injection pulses  in æs
 uint16   : number of injection pulses
 output:   status_t : status of activator test activities
 ****************************************************************/
/* EasyCASE F */
injddgdi_test_status_t injddgdi_Test(uint16 cylmsk, uint32 duration, uint32 period, uint16 nof)
   {
   uint8 retVal_tmp_u8;
   uint8 cyl_tmp_u8;
   if (Epm_nEng > 0)
      {
      /** No Actuator Test allowed **/
      /* EasyCASE - */
      retVal_tmp_u8 = INJDDGDI_TEST_NMOT_GT_0;
      }
   else
      {
      /** Actuator Test allowed **/
      if (injddgdi_Test_State != INJ_TEST_STATE_NO_ACTION)
         {
         /** Actuator Test already running  **/
         /* EasyCASE - */
         retVal_tmp_u8 = INJDDGDI_TEST_ALREADY_RUNNING;
         }
      else
         {
         if (nof == 0)
            {
            /** Actuator Test ready
             for new Request     **/
            /* EasyCASE - */
            retVal_tmp_u8 = INJDDGDI_TEST_OK;
            }
         else
            {
            /** New Actuator Test Request **/
            for (cyl_tmp_u8 = 0; cyl_tmp_u8 < SY_ZYLZA; cyl_tmp_u8++)
               {
               if ((cylmsk & (1u << cyl_tmp_u8)) != 0)
                  {
                  /** cylinder number found **/
                  /* EasyCASE ( 1092
                     Setup Actuator Test */
                  injddgdi_Test_cyl = cyl_tmp_u8;
                  if (duration > GPTA_GT0_TICKS_TO_US(((GPTA_MAX_GT0_TICKS >> 1) - 1)))
                     {
                     injddgdi_Test_plsDur = GPTA_GT0_TICKS_TO_US(((GPTA_MAX_GT0_TICKS >> 1) - 1));
                     }
                  else
                     {
                     injddgdi_Test_plsDur = duration;
                     }
                  if (period <= INJDDGDI_TEST_PERIOD_MN_US)
                     {
                     injddgdi_Test_plsPeriod = INJDDGDI_TEST_PERIOD_MN_INCR;
                     }
                  else
                     {
                     if (period > INJDDGDI_TEST_PERIOD_MX_US)
                        {
                        injddgdi_Test_plsPeriod = INJDDGDI_TEST_PERIOD_MX_INCR;
                        }
                     else
                        {
                        injddgdi_Test_plsPeriod = (uint16) INJDDGDI_US_TO_10MS_INCR(period);
                        }
                     }
                  injddgdi_Test_nofPlss = nof;
                  /* EasyCASE - */
                  injddgdi_Test_plsCnt = nof;
                  /* EasyCASE - */
                  injddgdi_Test_plsPerCnt = 0u;
                  if (injddgdi_iniState == INJ_INI_STATE_INI_AND_STOP)
                     {
                     /* injhgdi not yet started - switch to time slot starting routine */
                     /* EasyCASE - */
                     injddgdi_iniState = INJ_INI_STATE_TSLOT_INI_AND_STOP;
                     }
                  injddgdi_Test_State = INJ_TEST_STATE_TRIGGERED;
                  /* EasyCASE ) */
                  /** Exit Loop **/
                  return INJDDGDI_TEST_OK;
                  }
               else
                  {
                  /** No Cylinder found **/
                  /* EasyCASE - */
                  retVal_tmp_u8 = INJDDGDI_TEST_NEG_RESPONSE;
                  }
               }
            }
         }
      }
   return (injddgdi_test_status_t) retVal_tmp_u8;
   }
/* EasyCASE ) */
/* EasyCASE ( 987
   injddgdi_Stoptest */
/****************************************************************
 function: injddgdi_Stoptest
 purpose:  Stop Injection activator test
 input:    -
 output:   -
 ****************************************************************/
/* EasyCASE F */
void injddgdi_Stoptest(void)
   {
   injddgdi_Test_State = INJ_TEST_STATE_NO_ACTION;
   /* EasyCASE - */
   injddgdi_Test_cyl = 0u;
   /* EasyCASE - */
   injddgdi_Test_plsDur = 0ul;
   /* EasyCASE - */
   injddgdi_Test_plsPeriod = 0u;
   /* EasyCASE - */
   injddgdi_Test_plsPerCnt = 0u;
   /* EasyCASE - */
   injddgdi_Test_plsCnt = 0u;
   /* EasyCASE - */
   injddgdi_Test_nofPlss = 0u;
   /* EasyCASE - */
   /* Ini of hwe driver */
   InjHGdi_Drv_Init();
   
   /* After this Ini the driver is in mode INJHGDI_DRV_MD_STOP */
   /* EasyCASE - */
   injddgdi_iniState = INJ_INI_STATE_INI_AND_STOP;
   }
/* EasyCASE ) */
/* EasyCASE ( 11
   injddgdi_testNumInj */
/****************************************************************
 function: injddgdi_TestNumInj
 purpose:  returns the number of injection test pulses
 input:    none
 output:   number of output test injections (with overflow)
 ****************************************************************/
/* EasyCASE F */
uint32 injddgdi_testNumInj(void)
   {
   uint32 injPlsCtr_tmp_u32;
   /* EasyCASE - */
   injPlsCtr_tmp_u32 = (uint32) injddgdi_Test_nofPlss - (uint32) injddgdi_Test_plsCnt;
   /* EasyCASE - */
   /* EasyCASE < */
   return (injPlsCtr_tmp_u32);
   /* EasyCASE > */
   }
/* EasyCASE ) */
#if (DRCTSTRT_SY == 2)
/* EasyCASE ( 1599
   InjVlv_trigTimeBased */
/****************************************************************
 function: InjVlv_trigTimeBased
 purpose:  set up time based multi injection pulse
 input:    uint8 :       cylinder for time based injection
 sint32:       reference time in timer ticks
 output:   none
 ****************************************************************/
/* EasyCASE F */
void InjVlv_trigTimeBased(uint8 cyl, sint32 t_ref)
   {
   sint16 injNo_tmp_s16; /* local injection counter */
   /* EasyCASE - */
   injddgdi_StoreData(cyl);
   injNo_tmp_s16 = INJVLV_NOI;
   /* EasyCASE - */
   /* start hardware driver */
   if (InjHGdi_Drv_Start() != VALID)
      {
      injddgdi_iniState = INJ_INI_STATE_INI_ERROR;
      }
   else
      {
      injddgdi_iniState = INJ_INI_STATE_STARTED;
      /* EasyCASE - */
      /* set up injection pulses */
      for (injNo_tmp_s16 = (INJVLV_NOI - 1); injNo_tmp_s16 >= 0; injNo_tmp_s16--)
         {
         setInjectionTimeBasedMDI(cyl, &injddgdi_chnlData[cyl].regInjPls[injNo_tmp_s16], t_ref);
         injddgdi_chnlData[cyl].regInjPls[injNo_tmp_s16].ti = 0;
         }
      InjHGdi_Drv_Trig(); /* Trigger hwe only once after request of all pulses */
      }
   }
/* EasyCASE ) */
#endif
/* EasyCASE - */
#if (CVOCFG_SC > 0)
/* EasyCASE ( 2005
   injddgdi_CvoCollDtiData */
/* EasyCASE F */
/****************************************************************
 function: injddgdi_CvoCollDtiData
 purpose:  Callback function to collect Cvo data for Get_delta_ti function.
 input:    uint8:       cylinder number
 uint8:       injection pulse number
 output:      Get_delta_ti function input struct
 ****************************************************************/
static IVGdiCtl_CvoAdpn_InjPlsInfo_t injddgdi_CvoCollDtiData(uint8 cyl, uint8 pls)
   {
   IVGdiCtl_CvoAdpn_InjPlsInfo_t temp_injpulse_info;
   temp_injpulse_info.cyl_u8 = cyl;
   temp_injpulse_info.pressure_u8 = InjSys_pInjIndCvo_Ary[pls];
   temp_injpulse_info.pls_u8 = pls;
   temp_injpulse_info.ti_u32 = injddgdi_chnlData[cyl].regInjPls[pls].ti;
   #if (CVOCFG_SC > 1) /* for CVO step2 only */
   temp_injpulse_info.topen_u16 = injddgdi_getTiDesOpen(cyl, pls);
   #endif
   return temp_injpulse_info;
   }
/* EasyCASE ) */
/* EasyCASE ( 1650
   injddgdi_trigCvoMeas */
/****************************************************************
 function: injddgdi_trigCvoMeas
 purpose:  Callback function to trigger Cvo Measurement by Adaptation module.
 input:    uint16 :     cylinder Mask
 uint8:       Injection Pulse number(255 means any Pulse can be selected)
 uint16:      Pause Time Limit
 output:      none
 ****************************************************************/
/* EasyCASE F */
bool injddgdi_trigCvoMeas(uint16 cylMsk,uint8 injNo,uint16 limPT)
   {
   if (injddgdi_trigCvoState == CVO_MEAS_ACTIVE)
      {
      if (injddgdi_cvomeasctrold != IVGdiCtl_CvoSigAcq_AcqCtr)
         {
         injddgdi_trigCvoState = CVO_MEAS_INACTIVE;
         injddgdi_meastimeoutctr = 0; /*Reset Timeout counter*/
         }
      }
   if ((injddgdi_trigCvoState == CVO_MEAS_INACTIVE)||(injddgdi_trigCvoState == CVO_MEAS_TRIGGERED))
      {
      /* EasyCASE < */
      injddgdi_CVOMeasData.cvo_meascylmsk = cylMsk; /*Mark Cylinder Mask, Pulse no, Pause time limit for CVO measurement*/
      injddgdi_CVOMeasData.cvo_measinjnum = injNo;
      injddgdi_CVOMeasData.cvo_paustlim = limPT;
      injddgdi_trigCvoState = CVO_MEAS_TRIGGERED; /*SET CVO state machine to Triggered*/
      return TRUE;
      /* EasyCASE > */
      }
   else
      {
      /* EasyCASE < */
      return FALSE;
      /* EasyCASE > */
      }
   }
/* EasyCASE ) */
/* EasyCASE ( 1683
   InjDDGdi_getCVOData */
/****************************************************************
 function: InjDDGdi_getCVOData
 purpose:  Interface function to access CVO Measurement Data Structure
 by Adaptation module.
 The invocation of this function in the Adaptation module marks
 the end of a measurement cycle. At this point pending CVO triggers
 are cleared and last measured pulse is updated.
 input:    none
 output:    Pointer to CVO Measurement Data Structure
 ****************************************************************/
/* EasyCASE F */
injddgdi_CVOData_t *InjDDGdi_getCVOData(void)
   {
   uint inj, cyl;
   /* EasyCASE - */
   /*Check if a Valid measurement has been triggered to the HW driver */
   if ((injddgdi_CVOData_s.cyl < SY_ZYLZA )&&
           (injddgdi_chnlData[injddgdi_CVOData_s.cyl].regInjPls[injddgdi_CVOData_s.measpulsnum].bcvomeaspuls ==TRUE))
      {
      /*update measured pulse number*/
      injddgdi_lstMeasPulse[injddgdi_CVOData_s.cyl] = injddgdi_CVOData_s.measpulsnum;
      /*update measured cylinder*/
      SrvB_ClrBitU8(&injddgdi_meascylmsk, injddgdi_CVOData_s.cyl);
      }
   for (cyl = 0; cyl < SY_ZYLZA; cyl++)
      {
      for (inj = 0; inj < INJVLV_NOI; inj++)
         {
         /*Clear all pending requests*/
         injddgdi_chnlData[cyl].regInjPls[inj].bcvomeaspuls =FALSE;
         }
      }
   /* EasyCASE = */
   /* EasyCASE - */
   /* EasyCASE < */
   return (&injddgdi_CVOData_s);
   /* EasyCASE > */
   }
/* EasyCASE ) */
#endif
/* EasyCASE ( 1908
   injddgdi_UnlckInjIf */
/****************************************************************
 function: injddgdi_UnlckInjIf
 purpose:  Reset of the internal state machine injddgdi_outpCtlState[]
 input:    cylinder number
 output:
 The function is only for Ford
 ****************************************************************/
/* EasyCASE F */
void injddgdi_UnlckInjIf(uint8 cyl)
   {
   uint32 i;
   for (i = INJ_1; i < INJVLV_NOI; i++)
      {
      injddgdi_chnlData[cyl].regInjPls[i].ti = 0;
      }
   /* clear post injection parameters */
   /* EasyCASE - */
   injddgdi_chnlData[cyl].postInjPls.ti = 0;
   /* EasyCASE - */
   injddgdi_chnlData[cyl].postInjPls.state = INJ_PI_NO_REQ;
   /* EasyCASE - */
   # if (INJVLVPS_DIASMALLTI_SY > 0)
   /* EasyCASE - */
   /* Cj84x Diagnosis: End of Cyle message to INJVLVPS */
   /* EasyCASE - */
   InjVlvPs_CycleFinished( (uint8) cyl);
   /* EasyCASE - */
   #endif /* (INJVLVPS_DIASMALLTI_SY > 0) */
   /* EasyCASE - */
   #if (CVOCFG_SC > 0)
   /* EasyCASE - */
   /*Clearing Pending requests at the end of injection cycle is required to eliminate any stray measurement triggers after the adaptation has ended*/
   /*Background: The trigger requests from the ASW is kept valid for one zzylh cycle i.e 720o CA. It can so happen that the adaption has ended and trigger
    request from ASW is still active, because of which the component driver still triggers a measurement to the HW driver.This injection measurement might be
    undesirable(non-ballistic ti).As the adaptation has already ended the callback function InjDDGdi_getCVOData() would never be called and hence resetting of already
    triggered measurement requests is not completed. This could confuse the controller(Regler) in the Adaption module. */
   for (i = 0; i < INJVLV_NOI; i++)
      {
      injddgdi_chnlData[cyl].regInjPls[i].bcvomeaspuls =FALSE;
      }
   #endif
   /* EasyCASE - */
   injddgdi_outpCtlState[cyl] = INJ_OUTPCTL_WAIT4_1ST;
   }
/* EasyCASE ) */
/* EasyCASE ( 1909
   injddgdi_SetFirstInjCyl */
/****************************************************************
 function: injddgdi_SetFirstInjCyl ()
 purpose:  This function sets the frstinjcyl as wished
 input:    cyl
 output:
 This function is only for Ford
 ****************************************************************/
/* EasyCASE F */
void injddgdi_SetFirstInjCyl(uint8 cyl)
   {
   #if (SY_CNG > 0)
   /* EasyCASE - */
   injddcng_CalcFrstInjCyl(cyl);
   /* EasyCASE - */
   #endif
   /* EasyCASE - */
   #if (SY_GDIPFI > 0)
   /* EasyCASE - */
   injddpfi_CalcFrstInjCyl(cyl);
   /* EasyCASE - */
   #endif
   /* EasyCASE - */
   #if ((SY_GDIPFI == 0) && (SY_CNG == 0))
   /* EasyCASE - */
   FIRSTINJCYL = cyl;
   /* EasyCASE - */
   #endif
   }
/* EasyCASE ) */
/* EasyCASE ) */
/* EasyCASE ( 31
   injddgdi_Proc_IniEnd */
/****************************************************************
 process: injddgdi_Proc_IniEnd
 purpose: Initialisation BDE-Injection
 ****************************************************************/
/* EasyCASE F */
void injddgdi_Proc_IniEnd(void)
   {
   /* Unconditioned Ini at least one time because of fail safe reasons  */
   
   /* Ini of hwe driver in INI2-Task after PCP initialization  */
   InjHGdi_Drv_Init();
   
   /* After this Ini the driver is in mode INJHGDI_DRV_MD_STOP */
   /* EasyCASE - */
   injddgdi_iniState = INJ_INI_STATE_INI_AND_STOP;
   /* EasyCASE - */
   /* Initialization of the ATS-Variables */
   #if (INJVLV_ATS_SY > 0)
   injddgdi_ats_ini();
   #endif
   }
/* EasyCASE ) */
/* EasyCASE ( 43
   injddgdi_Proc_SyncIni */
/****************************************************************
 process: injddgdi_Proc_SyncIni
 purpose: Initialisation of BDE-Injection after Synchro is lost
 ****************************************************************/
/* EasyCASE F */
void injddgdi_Proc_SyncIni(void)
   {
   uint32 cyl, inj;
   /* EasyCASE - */
   /*
    Conditioned Ini to save runtime.
   
    Attention:
    Task order in case of KL.15-ON: Ini -> SyncIni -> EndIni.
    This case is covered by query " injddgdi_iniState != INJ_INI_STATE_NO_INI ".
    */
   if ((injddgdi_iniState == INJ_INI_STATE_INI_ERROR) || ((injddgdi_iniState == INJ_INI_STATE_STARTED)
       #if (DRCTSTRT_SY == 2)
           /* do only initialize a started hwe driver if direct start is NOT active */
           && (BEWDIRST == DRCTSTRT_INACTIVE)
       #endif
           ))
      {
      injddgdi_iniState = INJ_INI_STATE_INI_AND_STOP;
      /* EasyCASE - */
      /* Ini of hwe driver */
      InjHGdi_Drv_Init();
      }
   else
      {
      /* no action necessary because
       hw driver was not in injection mode */
      }
   #if ( (SY_HDST > 1) && (SY_STA > 0) )
   /* Options "automatic start" and "high pressure start" */
   /* EasyCASE - */
   /* Request for Initialisation HPST II */
   injddgdi_hpstIniReq = INJ_INI_HPST_SYNC_INI;
   /* EasyCASE - */
   #endif /* ( (SY_HDST > 1) && (SY_STA > 0) ) */
   /* EasyCASE - */
   #if ((SY_GDIPFI == 0) && (SY_CNG == 0))
   /* reset first injected cylinder */
   FIRSTINJCYL = NO_CYLINDER;
   #endif
   /* EasyCASE - */
   /* injection abort counters */
   ANZESAB = 0;
   
   injdd_anzesab = 0;
   /* EasyCASE - */
   /* injection pulse counters */
   injPlsStrtCtr = 0;
   injPlsEndCtr = 0;
   /* EasyCASE - */
   /* post injection counters*/
   injddgdi_piExpCtr = 0;
   injddgdi_piImpCtr = 0;
   /* EasyCASE - */
   /* BDE injection counters */
   InjVvG_nrInjGdiWd = 0;
   InjVvG_nrInjGdi = 0;
   InjVvG_nrInjGdiLimWd = 0;
   InjVvG_nrInjGdiLim = 0;
   /* EasyCASE - */
   /* Minimum injection valve off time during engine start */
   InjVlvGdi_durVlvOffMn = INJVLV_DURVLVOFFMNST_SY; /* q = 1 us/incr */
   /* EasyCASE - */
   /* Ini of injection Output Control states */
   for (cyl = 0; cyl < SY_ZYLZA; cyl++)
      {
      #if (INJTMNGDIAGPRS_SC > 0)
      /* clear CSERS measurement data */
      injddgdi_chnlMeasData[cyl].nrInjPls = 0;
      injddgdi_chnlMeasData[cyl].amode = 0;
      #endif /* (INJTMNGDIAGPRS_SC > 0) */
      for (inj = INJ_1; inj < INJVLV_NOI; inj++)
         {
         #if (INJTMNGDIAGPRS_SC > 0)
         /* clear CSERS measurement data */
         injddgdi_chnlMeasData[cyl].measInjPls[inj].injAg = MINSINT16; /* -32766 = -768DegKW is default value for injection angle */
         injddgdi_chnlMeasData[cyl].measInjPls[inj].tv = 0;
         injddgdi_chnlMeasData[cyl].measInjPls[inj].ti = 0;
         #endif /* (INJTMNGDIAGPRS_SC > 0) */
         /* EasyCASE - */
         injddgdi_chnlData[cyl].regInjPls[inj].ti = 0;
         }
      /* Clear injection time of old parameter set */
      /* EasyCASE - */
      injddgdi_outpCtlState[cyl] = INJ_OUTPCTL_WAIT4_1ST;
      /* EasyCASE - */
      injddgdi_chnlData[cyl].postInjPls.ti = 0;
      /* EasyCASE - */
      injddgdi_chnlData[cyl].postInjPls.state = INJ_PI_NO_REQ;
      /* EasyCASE - */
      InjVvG_PstInjMode[cyl] = PSTINJ_NO_REQ;
      /* EasyCASE - */
      /* Initialise the number of injections output during the last cycle */
      InjDDGdi_nrInjLstCyc[cyl] = 0;
      /* EasyCASE - */
      #if(SY_GDIPFI > 0)
      /* EasyCASE - */
      /* GDIPFI: Init of TDC arrays for anzti calculation */
      /* EasyCASE - */
      injddpfi_resetphiTdcLch(cyl,TDC_ARRAY_INDEX_0);
      injddpfi_resetphiTdcLch(cyl,TDC_ARRAY_INDEX_1);
      /* EasyCASE - */
      #endif /* (SY_GDIPFI > 0) */
      }
   #if (INJTMNGDIAGPRS_SC > 0)
   /* initialization of CSERS ASW interface */
   for (inj = INJ_1; inj < INJVLV_NOI; inj++)
      {
      InjVvG_agInjPlsMeas[inj] = MINSINT16; /* -32766 = -768DegKW is default value for injection angle */
      InjVvG_tiInjPlsMeas[inj] = 0;
      InjVvG_tiPseInjPlsMeas[inj] = MINSINT16; /* is default value for pause time (-32,7ms) */
      }
   InjVvG_nrInjPlsMeas = 0;
   InjVvG_cntCylInjPlsMeas = 255;
   injddgdi_cylInjWndStrt = 255;
   injddgdi_cylInjWndStrt_S0 = 255;
   #endif /* (INJTMNGDIAGPRS_SC > 0) */
   /* EasyCASE - */
   #if (CVOCFG_SC > 0)
   /* EasyCASE - */
   injddgdi_trigCvoState = CVO_MEAS_INACTIVE;
   injddgdi_meastimeoutctr = 0; /*Reset Timeout counter*/
   injddgdi_cvomeasctrold = 0;
   injddgdi_cvomeasctr=0;
   /* EasyCASE - */
   /* EasyCASE < */
   /*Initialise CVO Measurement Data Structure*/
   injddgdi_CVOData_s.cyl = MAXBYTE;
   
   injddgdi_CVOData_s.ti = 0;
   injddgdi_CVOData_s.tp = 0;
   injddgdi_CVOData_s.dti = 0;
   injddgdi_CVOData_s.tiDesOpen = 0;
   
   injddgdi_CVOData_s.DeltaP = 0;
   injddgdi_CVOData_s.pPntOperCvo =0;
   injddgdi_CVOData_s.tmpr = 0;
   injddgdi_CVOData_s.tPntCvo = 0;
   injddgdi_CVOData_s.measpulsnum = INJ_1;
   injddgdi_CVOData_s.MeasMod = 0;
   /*Initialise CVO Measurement Trigger Data Structure*/
   injddgdi_CVOMeasData.cvo_meascylmsk = 0;
   injddgdi_CVOMeasData.cvo_measinjnum = 0;
   injddgdi_CVOMeasData.cvo_paustlim = 0;
   
   for (cyl=0;cyl<SY_ZYLZA;cyl++ )
   {
       for (inj = INJ_1; inj < INJVLV_NOI; inj++ )
       {
           injddgdi_chnlData[cyl].regInjPls[inj].bcvomeaspuls =FALSE;
           injddgdi_chnlData[cyl].regInjPls[inj].pulsenum = (uint8)inj;
   
       }
       injddgdi_lstMeasPulse[cyl]= INJ_1;
   }
   
   injddgdi_meascylmsk = (uint8)((1<<SY_ZYLZA)-1);
   /* EasyCASE > */
   /* EasyCASE - */
   #endif
   }
/* EasyCASE ) */
/* EasyCASE ( 586
   injddgdi_Proc_SyncFirst */
/****************************************************************
 process: injddgdi_Proc_SyncFirst
 purpose: Initialisation of BDE-Injection before first Synchro
 ****************************************************************/
/* EasyCASE F */
void injddgdi_Proc_SyncFirst(void)
   {
   /* start hw driver */
   switch (injddgdi_iniState)
      {
      case INJ_INI_STATE_INI_AND_STOP:
         if (InjHGdi_Drv_Start() != VALID)
            {
            injddgdi_iniState = INJ_INI_STATE_INI_ERROR;
            }
         else
            {
            injddgdi_iniState = INJ_INI_STATE_STARTED;
            }
         break;
      case INJ_INI_STATE_STARTED:
         /* Driver is still started -> nothing to do */
         break;
      default:
         injddgdi_iniState = INJ_INI_STATE_INI_ERROR;
         break;
      }
   #if ( (SY_HDST > 1) && (SY_STA > 0) )
   /* Options "automatic start" and "high pressure start" */
   /* EasyCASE - */
   /* Request for Initialisation HPST II */
   injddgdi_hpstIniReq = INJ_INI_HPST_SYNC_FIRST;
   /* EasyCASE - */
   #endif /* ( (SY_HDST > 1) && (SY_STA > 0) ) */
   }
/* EasyCASE ) */
/* EasyCASE ( 216
   injddgdi_Proc_10ms */
/****************************************************************
 process: injddgdi_Proc_10ms
 purpose: component driver BDE-Injection, 10 ms process
 ****************************************************************/
/* EasyCASE F */
void injddgdi_Proc_10ms(void)
   {
   #if ( (SY_HDST > 1) && (SY_STA > 0) )       /* Options "automatic start" and "high pressure start" */
   /* EasyCASE ( 686
      Pre-injection HPST II */
   uint8   cyltmp;
   /* EasyCASE - */
   sint32  ti_tmp_s32;
   uint8   injPlsEndCtr_tmp_u8;
   sint8   injSetDataRetVal_tmp_s8;
   /* EasyCASE ( 1239
      Initialisation of HPST II */
   switch (injddgdi_hpstIniReq)
      {
      case INJ_INI_HPST_NO_INI:
         break;
      case INJ_INI_HPST_SYNC_INI:
         /* set parameters for drive mode */
         injddgdi_HPST_setModeGDI();
         /* EasyCASE - */
         CLR_BINJNOMSV;
         CLR_BINJPRNRY;
         /* EasyCASE - */
         /* set HPST state = IDLE: waiting for request of pre-injection */
         injddgdi_hpstState = INJ_HPST_STATE_IDLE;
         /* EasyCASE - */
         injddgdi_hpstIniReq = INJ_INI_HPST_NO_INI;
         break;
      case INJ_INI_HPST_SYNC_FIRST:
         /* set parameters for drive mode */
         injddgdi_HPST_setModeGDI();
         /* EasyCASE - */
         /* set HPST state =  pre-injection completed*/
         injddgdi_hpstState = INJ_HPST_STATE_COMPLETE;
         /* EasyCASE - */
         injddgdi_hpstIniReq = INJ_INI_HPST_NO_INI;
         break;
      default:
         break;
      }
   /* EasyCASE ) */
   switch (injddgdi_hpstState)
      {
      case INJ_HPST_STATE_COMPLETE:
         /* state "pre-injection sequence completed" */
         /* EasyCASE - */
         /* Nothing to do for this driving cycle */
         break;
      case INJ_HPST_STATE_IDLE:
         /* state "IDLE", waiting for request of pre-injection */
         if (BSTHDRPRN)
            {
            /* Pre-injection requested -> leave state "IDLE" */
            injddgdi_hpstState = INJ_HPST_STATE_REQ_MSV;
            if (injddgdi_iniState == INJ_INI_STATE_INI_AND_STOP)
               {
               /* injhgdi not yet started - switch to time slot starting routine */
               /* EasyCASE - */
               injddgdi_iniState = INJ_INI_STATE_TSLOT_INI_AND_STOP;
               }
            }
         else
            {
            /* Keep state "IDLE" */
            }
         break;
      case INJ_HPST_STATE_REQ_MSV:
         /* state "request for MSV mode with diagnosis sequence" */
         if (injddgdi_iniState == INJ_INI_STATE_STARTED)
            {
            /* injhgdi initialisation complete -> request msv with diag seq from injvlvps */
            /* EasyCASE - */
            injvlvps_SetState(INJVLVPS_RQ_MODE_MSV);
            /* EasyCASE - */
            injddgdi_hpstState = INJ_HPST_STATE_SET_PRE;
            }
         else
            {
            /* Keep state */
            }
         break;
      case INJ_HPST_STATE_SET_PRE:
         /* state "set up pre-injection" */
         if (injvlvps_GetState() == INJVLVPS_ST_MODE_MSV)
            {
            /* driver circuit cj840 switched to MSV-mode -> set up injection */
            /* EasyCASE - */
            /* Set booster time to Zero */
            InjHGdi_Drv_SetTBoost(TIME_BOOSTER_SMALL);
            /* EasyCASE - */
            /* Get pulse end counter */
            injPreEndCtr = InjHGdi_Drv_GetFinishedInjCtr();
            for (cyltmp=0; cyltmp < SY_ZYLZA; cyltmp++)
               {
               if (TI1(cyltmp) != 0)
                  {
                  /* EasyCASE ( 717
                     injection pulse */
                  ti_tmp_s32 = (sint32) RKTI2HWE( TI1(cyltmp) ); /* change to hwe resolution */
                  /* EasyCASE - */
                  /* Fill Structure Injection Data Set */
                  injddgdi_InjDataSet = injddgdi_InjDataSetColl( cyltmp,
                          SINGLE_PULSE,
                          INJHGDI_TI,
                          INJHGDI_ABORTINJ_NO,
                          (sint32) Gpta_GetGT0_GPTA0,
                          REFERENCE_TIME_ZERO,
                          ti_tmp_s32,
                          NO_PULSE_PAUSE,
                          INJHGDI_CVO_MEASINJ_NO,
                          injddgdi_InjAgAbort,
                          GPTA_GT0_US_TO_TICKS(InjVlvGdi_durVlvOffMn));
                  /* EasyCASE - */
                  /* Setup Injection Pulse */
                  injSetDataRetVal_tmp_s8 = InjHGdi_Inj_SetData(&injddgdi_InjDataSet);
                  /* EasyCASE ) */
                  injPreEndCtr++; /* one more pulse expected */
                  }
               }
            /* Trigger hwe */
            InjHGdi_Drv_Trig();
            /* EasyCASE - */
            injddgdi_hpstState = INJ_HPST_STATE_WAI_PRE;
            }
         else
            {
            /* Keep state */
            }
         /* Check if MSV mode is available */
         if (injvlvps_GetState() == INJVLVPS_ST_NO_MSV)
            {
            SET_BINJNOMSV;
            /* EasyCASE - */
            injddgdi_hpstState = INJ_HPST_STATE_COMPLETE;
            /* EasyCASE - */
            /* Ini of hwe driver */
            InjHGdi_Drv_Init();
            
            /* After this Ini the driver is in mode INJHGDI_DRV_MD_STOP */
            /* EasyCASE - */
            injddgdi_iniState = INJ_INI_STATE_INI_AND_STOP;
            }
         break;
      case INJ_HPST_STATE_WAI_PRE:
         /* state "wait until pre-injection is finished" */
         /* EasyCASE - */
         /* Get pulse end counter */
         injPlsEndCtr_tmp_u8 = (uint8) InjHGdi_Drv_GetFinishedInjCtr();
         if (( (sint8) (injPlsEndCtr_tmp_u8 - injPreEndCtr) ) >= 0)
            {
            /* expected no. equal to detected no. of pulses => pre-injection completed */
            /* EasyCASE - */
            /* Request normal mode from driver circuit cj840 */
            injvlvps_SetState(INJVLVPS_RQ_MODE_GDI);
            /* EasyCASE - */
            injddgdi_hpstState = INJ_HPST_STATE_PRE_FIN;
            }
         break;
      case INJ_HPST_STATE_PRE_FIN:
         /* state "pre-injection is finished" */
         if (injvlvps_GetState() == INJVLVPS_ST_MODE_GDI)
            {
            /* Set booster time to default value */
            InjHGdi_Drv_SetTBoost(TIME_BOOSTER);
            /* EasyCASE - */
            SET_BINJPRNRY;
            /* EasyCASE - */
            injddgdi_hpstState = INJ_HPST_STATE_COMPLETE;
            /* EasyCASE - */
            /* Ini of hwe driver and thus set booster time to default value */
            InjHGdi_Drv_Init();
            
            /* After this Ini the driver is in mode INJHGDI_DRV_MD_STOP */
            /* EasyCASE - */
            injddgdi_iniState = INJ_INI_STATE_INI_AND_STOP;
            }
         break;
      default:
         /* set HPST state =  pre-injection completed*/
         injddgdi_hpstState = INJ_HPST_STATE_COMPLETE;
         /* EasyCASE - */
         /* Request normal mode from driver circuit cj840 */
         injvlvps_SetState(INJVLVPS_RQ_MODE_GDI);
         /* EasyCASE - */
         /* Set booster time to default value */
         InjHGdi_Drv_SetTBoost(TIME_BOOSTER);
         /* EasyCASE - */
         injPreEndCtr = 0;
         break;
      }
   /* EasyCASE ) */
   #endif /* ( (SY_HDST > 1) && (SY_STA > 0) ),   Options "automatic start" and "high pressure start" */
   /* EasyCASE ( 685
      INJHGDI driver initialisation */
   switch (injddgdi_iniState)
      {
      case INJ_INI_STATE_STARTED:
         /* Ini done successfully and no Error -> Nothing to do */
         break;
      case INJ_INI_STATE_INI_ERROR:
         /* Ini Error occured ->  request initialisation of injhgdi */
         /* EasyCASE - */
         /* Ini of hwe driver  */
         InjHGdi_Drv_Init();
         
         /* After this Ini the driver is in mode INJHGDI_DRV_MD_STOP */
         /* EasyCASE - */
         injddgdi_iniState = INJ_INI_STATE_TSLOT_INI_AND_STOP;
         break;
      case INJ_INI_STATE_TSLOT_INI_AND_STOP:
         /* Error occured -> request start of injhgdi */
         if (InjHGdi_Drv_Start() != VALID)
            {
            injddgdi_iniState = INJ_INI_STATE_INI_ERROR;
            }
         else
            {
            injddgdi_iniState = INJ_INI_STATE_STARTED;
            }
         break;
      default:
         break;
      }
   /* EasyCASE ) */
   #if (INJVLV_ATS_SY > 0)
   injddgdi_ats(); /* ATS interface for injection test */
   #endif
   /* EasyCASE ( 899
      Actuator Test */
   switch (injddgdi_Test_State)
      {
      case INJ_TEST_STATE_NO_ACTION:
         #if (INJVLV_PSIC_SC == 5)
         /* Reset cylinder masking when diagnose is not active */
         InjVlvPs_Dia_SetLokAbmMask(0u);
         #endif
         break;
      case INJ_TEST_STATE_TRIGGERED:
         if (injddgdi_iniState == INJ_INI_STATE_STARTED)
            {
            injddgdi_Test_State = INJ_TEST_STATE_PULSE_OUT;
            }
         else
            {
            /* Keep state */
            }
         break;
      case INJ_TEST_STATE_PULSE_OUT:
         if (Epm_nEng > 0)
            {
            /* engine speed > 0  */
            /* EasyCASE - */
            injddgdi_Stoptest();
            }
         else
            {
            if (injddgdi_Test_plsPerCnt > 0)
               {
               /* period counting */
               /* EasyCASE - */
               injddgdi_Test_plsPerCnt--;
               }
            else
               {
               if (injddgdi_Test_plsCnt > 0)
                  {
                  #if (INJVLV_PSIC_SC == 5)
                  /* Indicates to InjVlvPs_Dia which cylinder is currently diagnosed */
                  /* EasyCASE - */
                  InjVlvPs_Dia_SetLokAbmMask((uint8)(~(uint8)(1 << injddgdi_Test_cyl)));
                  #endif
                  /* pulse chain is still running  */
                  /* EasyCASE - */
                  /* One more Pulse                */
                  /* EasyCASE - */
                  injddgdi_InjSetPulseTimeBased(injddgdi_Test_cyl, 0, (sint32) injddgdi_Test_plsDur);
                  /* EasyCASE - */
                  injddgdi_Test_plsCnt--;
                  /* EasyCASE - */
                  injddgdi_Test_plsPerCnt = injddgdi_Test_plsPeriod - 1;
                  }
               else
                  {
                  /* pulse chain finished  */
                  /* EasyCASE - */
                  injddgdi_Stoptest();
                  }
               }
            }
         break;
      default:
         injddgdi_Test_State = INJ_TEST_STATE_NO_ACTION;
         /* EasyCASE - */
         injddgdi_Test_plsCnt = 0u;
         break;
      }
   /* EasyCASE ) */
   /* EasyCASE ( 1583
      Engine Start INJVLV Parameters */
   if (BSTARTENDES)
      {
      /* Minimum injection valve off time after engine start. */
      /* q = 1 us/incr                                        */
      InjVlvGdi_durVlvOffMn = INJVLV_DURVLVOFFMN_SY;
      }
   else
      {
      /* Minimum injection valve off time during engine start. */
      /* q = 1 us/incr                                         */
      InjVlvGdi_durVlvOffMn = INJVLV_DURVLVOFFMNST_SY;
      }
   /* EasyCASE ) */
   }
/* EasyCASE ) */
/* EasyCASE ( 1259
   injddgdi_Proc_SyncS1 */
#if (SY_GRDWOF > 0)     /* if SY_GRDWOF > 0, than 2. syncro is used */
/* EasyCASE - */
/****************************************************************
 process: injddgdi_Proc_SyncS1
 purpose: component driver BDE-Injection, syns process
 ****************************************************************/
/* EasyCASE F */
void injddgdi_Proc_SyncS1(void)
   {
   if (injddgdiSync () != NO_INJ_REQ)
      {
      /* Trigger hwe */
      InjHGdi_Drv_Trig();
      }
   }
#endif /* (SY_GRDWOF > 0) */
/* EasyCASE ) */
/* EasyCASE ( 30
   injddgdi_Proc_SyncS0 */
/****************************************************************
 process: injddgdi_Proc_SyncS0
 purpose: component driver BDE-Injection, synchro process
 ****************************************************************/
/* EasyCASE F */
void injddgdi_Proc_SyncS0(void)
   {
   uint32 injPlsStrtCtr_tmp_u32;
   uint32 injPlsEndCtr_tmp_u32;
   if (injddgdiSync() != NO_INJ_REQ)
      {
      /* Trigger hwe */
      InjHGdi_Drv_Trig();
      }
   /* injection monitoring */
   injPlsStrtCtr_tmp_u32 = InjHGdi_Drv_GetStartedInjCtr();
   injPlsEndCtr_tmp_u32 = InjHGdi_Drv_GetFinishedInjCtr();
   /* EasyCASE - */
   injPlsStrtCtr = (uint16) injPlsStrtCtr_tmp_u32;
   injPlsEndCtr = (uint16) injPlsEndCtr_tmp_u32;
   /* EasyCASE - */
   #if (INJTMNGDIAGPRS_SC > 0)
   /* EasyCASE - */
   /* this is the cylinder whos injection window starts now,
    value calculated in S0 Synchro is needed for CSERS calculation to send
    measurement data of this cylinder to ASW. Add 1 because value is used in next synchro. */
   if (injddgdi_cylInjWndStrt < SY_ZYLZA)
      {
      injddgdi_cylInjWndStrt_S0 = injddgdi_cylInjWndStrt;
      /* set injddgdi_cylInjWndStrt to default value, so actual value is used only once. */
      injddgdi_cylInjWndStrt = 255;
      }
   else
      {
      /* set injddgdi_cylInjWndStrt_S0 to default value if new injddgdi_cylInjWndStrt is not calculated yet. */
      injddgdi_cylInjWndStrt_S0 = 255;
      }
   #endif /* (INJTMNGDIAGPRS_SC > 0) */
   }
/* EasyCASE ) */
#if (INJTMNGDIAGPRS_SC > 0)
/* EasyCASE ( 1868
   injddgdi_Proc_1_SyncS0 */
/****************************************************************
 process: injddgdi_Proc_1_SyncS0
 purpose: component driver BDE-Injection, second synchro process needed for CSERS diagnosis
 ****************************************************************/
/* EasyCASE F */
void injddgdi_Proc_1_SyncS0(void)
   {
   /* only call injddgdi_StoreMeasData() if a new value of injddgdi_cylInjWndStrt_S0 is available */
   if (injddgdi_cylInjWndStrt_S0 < SY_ZYLZA)
      {
      injddgdi_StoreMeasData(injddgdi_cylInjWndStrt_S0);
      }
   }
/* EasyCASE ) */
#endif /* (INJTMNGDIAGPRS_SC > 0) */
/* EasyCASE ( 2
   InjVlv_InjImRst */
/* EasyCASE F */
/****************************************************************
 function: InjVlv_InjImRst
 purpose:  initialization function for the driver.
 This function initializes the internal data structures of the driver.
 It initializes and activates the SRN's belonging to the driver.
 An internal stop service is called to disable and initialize all PCP channels
 The start of the drivers occurs in the 10ms-process.
 input:    void
 output:   void
 ****************************************************************/
INLINE_FUNCTION void InjVlv_InjImRst(void)
   {
   injddgdi_Proc_SyncIni();
   injddgdi_Proc_IniEnd();
   }
/* EasyCASE ) */
/* EasyCASE ( 3
   InjVlv_InjImTiBd */
/* EasyCASE F */
/****************************************************************
 function: InjVlv_InjImTiBd
 purpose:  Setup Immediate Injection Pulse, time-based
 input:    uint8  : channel cyl,
 uint16 : pulse duration time in æs
 output:   void
 ****************************************************************/
INLINE_FUNCTION void InjVlv_InjImTiBd(uint8 cyl_u8, uint16 ti_duration_u16)
   {
   injddgdi_InjSetPulseTimeBased(cyl_u8, 0, (sint32) ti_duration_u16);
   }
/* EasyCASE ) */
/* EasyCASE ( 4
   GDItest */
/* EasyCASE F */
INLINE_FUNCTION status_t GDItest(uint16 cyl, uint32 duration, uint32 period, uint16 count)
   {
   return (injddgdi_Test(cyl, duration, period, count));
   }
/* EasyCASE ) */
/* EasyCASE ( 5
   Stoptest */
/* EasyCASE F */
INLINE_FUNCTION void Stoptest(void)
   {
   injddgdi_Stoptest();
   }
/* EasyCASE ) */
/* EasyCASE ( 6
   kt_es_MonNumInj */
/* EasyCASE F */
INLINE_FUNCTION uint32 kt_es_MonNumInj(void)
   {
   return (injddgdi_MonNumInj());
   }
/* EasyCASE ) */
/* EasyCASE ) */
