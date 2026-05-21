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
 * $Author____:$e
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

/* Interface macros for access to cdshdg_gtmlib as per DOCMISC : cdshdg_gtmlib_usefulinformation.
   Definitions of bitfield positions and lengths for cdshdg_gtmlib sequence buffer. */

#ifndef _CDSHDG_GTMLIB_H
#define _CDSHDG_GTMLIB_H

#include "std_type.h"

#include "cdshdg_gtmlib_mcsass.h"
#include "rba_Gtm.h"
#include "rba_Reg.h"
#include "cdrv_gtmlib_conf.h"
#include "cdshdg_gtmlib_priv.h"

#ifndef LOCAL_INLINE
#error  "inline makro LOCAL_INLINE not defined"
#endif

/* MCS data that must not be written by CPU when MCS program is running.
   they have to be initialized on any new start of the MCS channel program. */
typedef struct
{
    /* counter which is incremented at every event, reset at pulse start */
    uint32 eventctr;
    /* interrupt state: set to eventctr in case the MCS channel performs a CPU interrupt, reset at pulse start  */
    uint32 irstate;
    /* pulse data address */
    uint32 plsdata_p;
    /* base address where captured data (SR0/SR1) shall be stored */
    uint32 storedata_p;
    /* remaining number of repetitions */
    uint32 cntrpt;
    /* MCS write address / port [0:23] */
    uint32 MCSWrSlot;
    /* ATOM write address / ATOMx_WRADDR[0..7] / [0x11F..0x146] / see ARU write address table */
    uint32 ATOMARUWr_p;
} CDShdg_GTMLib_ChlData_t;


/* MCS work data that must never be written by CPU. Internal MCS work data. */
#define CDSHDG_GTMLIB_CHLSTACKLEN 0x4
typedef struct
{
    /* actual address where captured data (SR0/SR1) shall be stored */
    uint32 storeactdata_p;
    /* channel program's stack area */
    uint32 stack[CDSHDG_GTMLIB_CHLSTACKLEN];
} CDShdg_GTMLib_ChlWrkData_t;



/* Layout of the MCS channel data */
typedef struct
{
    CDShdg_GTMLib_ChlData_t Data;
    CDShdg_GTMLib_ChlWrkData_t MCSWrkData;
} CDShdg_GTMLib_ChlMCSRam_t;

/* data structure for initialisation information */
typedef struct
{
    /* number of the used MCS module */
    uint8 numMCS;
    /* number of the used MCS channel */
    uint8 numMCSChl;
    /* pointer to the channel specific MCS data structure */
    CDShdg_GTMLib_ChlMCSRam_t* chlMCSRam_p;
    /* pointer to the MCS sequence RAM */
    uint32* seqBuf_p;
    /* pointer to the MCS RAM where captured data is stored */
    uint32* storeBuf_p;
    /* GT0 timer value, time at which the event shall be performed
       not required if swPerformIniSeq = 0 */
    uint32 valTEvt_u32;
    /* initial output level of the ATOM (CDSHDG_GTMLIB_OUTLVL_HIGH/CDSHDG_GTMLIB_OUTLVL_LOW)
       not required if swPerformIniSeq = 0 */
    boolean valIniLvl;
} CdShdg_GTMLib_InitMcsAtom_t;

typedef struct
{
    /* MCS ARU write adress pointer */
    uint32 MCSARUWr_p;
    /* number of used ATOM instance */
    uint8 ATOMNo;
    /* number of used ATOM channel */
    uint8 ATOMCh;
    uint8 MCSNo;
    uint8 MCSCh;
    /* enable/disable interrupts */
    uint8 ATOMIR;
    /* +++ ONLY VALID if no MCS used +++ selected compare mode */
    uint8 ATOMmode;
    /* +++ ONLY VALID if no MCS used +++ desired signal level for active state of ATOM channel when running (e.g. compare matches)*/
    uint8 ATOMactiveLvl;
    /* desired signal level for passive state of ATOM channel (e.g. after init, when stopped, ...) */
    boolean ATOMpassiveLvl;
    /* Standalone or MCS+ATOM use? */
    boolean ATOMMCS;
} CdShdg_GTMLib_InitAtom_t;


#define CDSHDG_GTMLIB_ATOM_CM_MSK     0x00ffffff
#define CDSHDG_GTMLIB_ATOM_SR_MSK     0x00ffffff

/* ATOM ACB definded modes */
#define CDSHDG_GTMLIB_ATOM_MODE_SRVFIRST0        0u
#define CDSHDG_GTMLIB_ATOM_MODE_SRVFIRST1        1u
#define CDSHDG_GTMLIB_ATOM_MODE_CCU0_TS0         2u
#define CDSHDG_GTMLIB_ATOM_MODE_CCU1_TS12        3u
#define CDSHDG_GTMLIB_ATOM_MODE_SRVLST_TS0       4u
#define CDSHDG_GTMLIB_ATOM_MODE_SRVLST_TS12      5u
#define CDSHDG_GTMLIB_ATOM_MODE_SRVLST_TS012     6u

/* ATOM signal level change modes */
#define CDSHDG_GTMLIB_ATOM_SL_NOCHG              0u
#define CDSHDG_GTMLIB_ATOM_SL_CHGTO1             1u
#define CDSHDG_GTMLIB_ATOM_SL_CHGTO0             2u
#define CDSHDG_GTMLIB_ATOM_SL_TOG                3u

/* ATOMx_AGC_GLB_CTRL; ATOMx_AGC_ENDIS_CTRL masks to enable or disable */
#define CDSHDG_GTMLIB_ATOM_AGC_ENABLE                         2u
#define CDSHDG_GTMLIB_ATOM_AGC_DISABLE                        1u
#define CDSHDG_GTMLIB_ATOM_AGC_DONTCARE                       3u

/* ATOM CHL_IRQ_NOTIFY and _IRQ_EN register masks to acknowledge and enable/disable CCU0/CCU1 IRs */
#define CDSHDG_GTMLIB_ATOM_CHL_IRQ_NOTIFY_CCU0TC (rba_Reg_MSK(GTM, ATOMx_CHy_IRQ_NOTIFY_CCU0TC)) /* ackn. CCU0 IR */
#define CDSHDG_GTMLIB_ATOM_CHL_IRQ_NOTIFY_CCU1TC (rba_Reg_MSK(GTM, ATOMx_CHy_IRQ_NOTIFY_CCU1TC)) /* ackn. CCU1 IR */
 /* ackn. CCU0 and CCU1 IR */
#define CDSHDG_GTMLIB_ATOM_CHL_IRQ_NOTIFY_CCU0_1TC (CDSHDG_GTMLIB_ATOM_CHL_IRQ_NOTIFY_CCU0TC | CDSHDG_GTMLIB_ATOM_CHL_IRQ_NOTIFY_CCU1TC)
#define CDSHDG_GTMLIB_ATOM_CHL_IRQ_EN_CCU0TC (rba_Reg_MSK(GTM, ATOMx_CHy_IRQ_EN_CCU0TC_IRQ_EN))  /* enable CCU0 IR */
#define CDSHDG_GTMLIB_ATOM_CHL_IRQ_EN_CCU1TC (rba_Reg_MSK(GTM, ATOMx_CHy_IRQ_EN_CCU1TC_IRQ_EN))  /* enable CCU1 IR */

#define CDSHDG_GTMLIB_ATOM_CHL_IRQ_EN_CCU0_1TC (CDSHDG_GTMLIB_ATOM_CHL_IRQ_EN_CCU0TC | CDSHDG_GTMLIB_ATOM_CHL_IRQ_EN_CCU1TC)

#define CDSHDG_GTMLIB_STDATA_ACBO_POS 24
#define CDSHDG_GTMLIB_STDATA_ACB_MSK 0xff000000   /* msbyte = acbo */
#define CDSHDG_GTMLIB_STDATA_VAL_MSK 0x00ffffff   /* 24bit capture data */
#define CDSHDG_GTMLIB_ACBOCCU0_POS 3              /* to be imported from BSW GTM header later */
#define CDSHDG_GTMLIB_ACBOCCU1_POS 4              /* to be imported from BSW GTM header later */
#define CDSHDG_GTMLIB_GET_STDATA_ACB(x) (((x) & CDSHDG_GTMLIB_STDATA_ACB_MSK) >> CDSHDG_GTMLIB_STDATA_ACBO_POS)
#define CDSHDG_GTMLIB_STDATA_WASCCU0(x) (((x) >> (CDSHDG_GTMLIB_STDATA_ACBO_POS + CDSHDG_GTMLIB_ACBOCCU0_POS)) & 1u)
#define CDSHDG_GTMLIB_STDATA_WASCCU1(x) (((x) >> (CDSHDG_GTMLIB_STDATA_ACBO_POS + CDSHDG_GTMLIB_ACBOCCU1_POS)) & 1u)

/*****************************************************************************
 * macro to check the MCS channel activity
 * 0: channel is inactive
 * 1: channel is active
 ****************************************************************************/

#define CDSHDG_GTMLIB_CHK_CHAN_ACTV(a, b) (GTM.MCS[a].CH[b].CTRL & (rba_Reg_MSK(GTM, MCSx_CHy_CTRL_EN)))

#define CDSHDG_GTMLIB_MCSCODEOFFS GTM_MCSCODE_START

/* number of 32-bit values to compose one event */
#define CDSHDG_GTMLIB_EVTDTA_NUM 2

/* Auxiliary macros to concat. two replaceable preproc. tokens */
#define CDSHDG_GTMLIB_CAT(x,y) x##y
#define CDSHDG_GTMLIB_XCAT(x,y) CDSHDG_GTMLIB_CAT(x,y)
#define CDSHDG_GTMLIB_APP_U(x)  CDSHDG_GTMLIB_CAT(x,u)   /* append "u"; unsigned suffix */

/* The sequence buffer is build up from pairs of 32bit words per event in sequence:
   1st word [lower address] describes compare parameter for time/CCU0
   2nd word [higher address] describes  compare parameter for angle/CCU0 */

/* macro for not relevant parameters */
#define CDSHDG_GTMLIB_NO_RELEVANCE 0u

#define CDSHDG_GTMLIB_EVTDTA_PARAMETER_POS 0u
#define CDSHDG_GTMLIB_EVTDTA_PARAMETER_LEN 24u
#define CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK 0x00ffffff    /* timestamps or angles are 24bits */
#define CDSHDG_GTMLIB_EVTDTA_FLGS_MSK 0xff000000         /* flags 8bits */

#define CDSHDG_GTMLIB_ADD_PARAMOFFS(x)     ((x) + CDSHDG_GTMLIB_EVTDTA_PARAMETER_LEN)
#define CDSHDG_GTMLIB_APPEND_U(x)          CDSHDG_GTMLIB_XCAT(x,u)

/* Different (concurrency) compare modes that can be set up [1st word] */
#define CDSHDG_GTMLIB_EVTDTA0_MODE_POS      CDSHDG_GTMLIB_ADD_PARAMOFFS(CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA0_MODE_POS))
#define CDSHDG_GTMLIB_EVTDTA0_MODE_LEN      CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA0_MODE_LEN)
#define CDSHDG_GTMLIB_EVTDTA0_MODE_MSK      (((1u<<CDSHDG_GTMLIB_EVTDTA0_MODE_LEN)-1u) << CDSHDG_GTMLIB_EVTDTA0_MODE_POS)

/* Defined as GTM ATOM ACB42 field: cf. GTM ATOM manual */
#define CDSHDG_GTMLIB_MODE_TI_OR_AG  CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_MODE_TI_OR_AG) /* compare time and angle concurrently;
                                                                                         first match wins; ATOM - serve first */
#define CDSHDG_GTMLIB_MODE_TI        CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_MODE_TI)       /* compare time [only use parameter 1st word] */
#define CDSHDG_GTMLIB_MODE_AG        CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_MODE_AG)       /* compare angle [only use parameter 2nd word] */
#define CDSHDG_GTMLIB_MODE_TIDOUBLE  CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_MODE_TIDOUBLE) /* double compare time; CCU0 then CCU1; CCU1 toggles */
#define CDSHDG_GTMLIB_MODE_AGDOUBLE  CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_MODE_AGDOUBLE) /* double compare angle; CCU0 then CCU1; CCU1 toggles */

#define CDSHDG_GTMLIB_MODE_TI_AND_AG CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_MODE_TI_AND_AG) /* compare time and angle concurrently;
                                                                                          both matches must occur to trigger event;
                                                                                          ATOM - serve last */

#define CDSHDG_GTMLIB_MODE_PMT       CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_MODE_PMT)      /* compare angle with DPLL "pos. minus time"; */

/* store/do not store captured data (SR0/SR1) [2nd word] */
#define CDSHDG_GTMLIB_EVTDTA1_SAVECAPVAL_POS   CDSHDG_GTMLIB_ADD_PARAMOFFS(CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA1_SAVECAPVAL_POS))
#define CDSHDG_GTMLIB_EVTDTA1_SAVECAPVAL_LEN   CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA1_SAVECAPVAL_LEN)
#define CDSHDG_GTMLIB_EVTDTA1_SAVECAPVAL_MSK   (((1u<<CDSHDG_GTMLIB_EVTDTA1_SAVECAPVAL_LEN)-1u) << \
                                                CDSHDG_GTMLIB_EVTDTA1_SAVECAPVAL_POS)
#define CDSHDG_GTMLIB_SAVECAPVAL_YES           CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_SAVECAPVAL_YES)
#define CDSHDG_GTMLIB_SAVECAPVAL_NO            CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_SAVECAPVAL_NO)

/* perform/skip the event [2nd word] */
#define CDSHDG_GTMLIB_EVTDTA1_PERFORMEVT_POS   CDSHDG_GTMLIB_ADD_PARAMOFFS(CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA1_PERFORMEVT_POS))
#define CDSHDG_GTMLIB_EVTDTA1_PERFORMEVT_LEN   CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA1_PERFORMEVT_LEN)
#define CDSHDG_GTMLIB_EVTDTA1_PERFORMEVT_MSK   (((1u<<CDSHDG_GTMLIB_EVTDTA1_PERFORMEVT_LEN)-1u) << \
                                                CDSHDG_GTMLIB_EVTDTA1_PERFORMEVT_POS)
#define CDSHDG_GTMLIB_PERFORMEVT               CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_PERFORMEVT)
#define CDSHDG_GTMLIB_SKIPEVT                  CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_SKIPEVT)

/* Interrupt mode: generate/ not generate [1/0] IR at given event in sequence [2nd word] */
#define CDSHDG_GTMLIB_EVTDTA1_ENIR_POS      CDSHDG_GTMLIB_ADD_PARAMOFFS(CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA1_ENIR_POS))
#define CDSHDG_GTMLIB_EVTDTA1_ENIR_LEN      CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA1_ENIR_LEN)
#define CDSHDG_GTMLIB_EVTDTA1_ENIR_MSK      (((1u<<CDSHDG_GTMLIB_EVTDTA1_ENIR_LEN)-1u) << CDSHDG_GTMLIB_EVTDTA1_ENIR_POS)
#define CDSHDG_GTMLIB_ENIR_CCU0             CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_ENIR_CCU0)
#define CDSHDG_GTMLIB_ENIR_CCU1             CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_ENIR_CCU1)
#define CDSHDG_GTMLIB_ENIR_CCU0AND1         CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_ENIR_CCU0AND1)
#define CDSHDG_GTMLIB_ENIR_NO               CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_ENIR_NO)

/* Parameter update mode: allow/disallow [1/0] parameter update before given event in sequence [2nd word] */
#define CDSHDG_GTMLIB_EVTDTA1_ENUPD_POS     CDSHDG_GTMLIB_ADD_PARAMOFFS(CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA1_ENUPD_POS))
#define CDSHDG_GTMLIB_EVTDTA1_ENUPD_LEN     CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA1_ENUPD_LEN)
#define CDSHDG_GTMLIB_EVTDTA1_ENUPD_MSK     (((1u<<CDSHDG_GTMLIB_EVTDTA1_ENUPD_LEN)-1u) << \
                                             CDSHDG_GTMLIB_EVTDTA1_ENUPD_POS)
#define CDSHDG_GTMLIB_ENUPD_YES             CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_ENUPD_YES)
#define CDSHDG_GTMLIB_ENUPD_NO              CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_ENUPD_NO)

/* GTM ATOM output level [0/1] [1st word] */
#define CDSHDG_GTMLIB_EVTDTA0_OUTLVL_POS    CDSHDG_GTMLIB_ADD_PARAMOFFS(CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA0_OUTLVL_POS))
#define CDSHDG_GTMLIB_EVTDTA0_OUTLVL_LEN    CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA0_OUTLVL_LEN)
#define CDSHDG_GTMLIB_EVTDTA0_OUTLVL_MSK    (((1u<<CDSHDG_GTMLIB_EVTDTA0_OUTLVL_LEN)-1u) << \
                                             CDSHDG_GTMLIB_EVTDTA0_OUTLVL_POS)
#define CDSHDG_GTMLIB_OUTLVL_HIGH           CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_OUTLVL_HIGH)
#define CDSHDG_GTMLIB_OUTLVL_LOW            CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_OUTLVL_LOW)

/* GTM ATOM output level: active and passive (high and low depending on SL bit) */
#define CDSHDG_GTMLIB_OUTLVL_ACTV           CDSHDG_GTMLIB_OUTLVL_HIGH
#define CDSHDG_GTMLIB_OUTLVL_PAS            CDSHDG_GTMLIB_OUTLVL_LOW

/* Compare absolute or relative mode [1st and 2nd word] */
#define CDSHDG_GTMLIB_EVTDTA_CMPABSREL_POS  CDSHDG_GTMLIB_ADD_PARAMOFFS(CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA_CMPABSREL_POS))
#define CDSHDG_GTMLIB_EVTDTA_CMPABSREL_LEN  CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA_CMPABSREL_LEN)
#define CDSHDG_GTMLIB_EVTDTA_CMPABSREL_MSK  (((1u<<CDSHDG_GTMLIB_EVTDTA_CMPABSREL_LEN)-1u) << \
                                             CDSHDG_GTMLIB_EVTDTA_CMPABSREL_POS)

#define CDSHDG_GTMLIB_CMPABSREL_ABS    CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_CMPABSREL_ABS)   /* compare absolute:
                                                                               use parameter as compare value */
#define CDSHDG_GTMLIB_CMPABSREL_DMY    CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_CMPABSREL_DMY)   /* dummy:
                                                                               parameter not used */
#define CDSHDG_GTMLIB_CMPABSREL_RELTI  CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_CMPABSREL_RELTI) /* compare relative time: use parameter
                                                                               + capture(SR0) as compare value */
#define CDSHDG_GTMLIB_CMPABSREL_RELAG  CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_CMPABSREL_RELAG) /* compare relative angle: use parameter
                                                                               + capture(SR1) as compare value */

/* "Repeat event" marker: 1 - repeat the last N events; 0 - don't repeat [1st word] */
#define CDSHDG_GTMLIB_RPTEVT_POS          CDSHDG_GTMLIB_ADD_PARAMOFFS(CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_RPTEVT_POS))
#define CDSHDG_GTMLIB_RPTEVT_LEN          CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_RPTEVT_LEN)
#define CDSHDG_GTMLIB_RPTEVT_MSK          (((1u<<CDSHDG_GTMLIB_RPTEVT_LEN)-1u) << CDSHDG_GTMLIB_RPTEVT_POS)
#define CDSHDG_GTMLIB_RPTEVT_YES          CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_RPTEVT_YES)
#define CDSHDG_GTMLIB_RPTEVT_NO           CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_RPTEVT_NO)

/* pulse end identification flag: pulse end/continue [0/1] [2nd word] */
#define CDSHDG_GTMLIB_EVTDTA1_PLSEND_POS  CDSHDG_GTMLIB_ADD_PARAMOFFS(CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA1_PLSEND_POS))
#define CDSHDG_GTMLIB_EVTDTA1_PLSEND_LEN  CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_EVTDTA1_PLSEND_LEN)
#define CDSHDG_GTMLIB_EVTDTA1_PLSEND_MSK  (((1u<<CDSHDG_GTMLIB_EVTDTA1_PLSEND_LEN)-1u) << \
                                           CDSHDG_GTMLIB_EVTDTA1_PLSEND_POS)
#define CDSHDG_GTMLIB_PLSEND_YES          CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_PLSEND_YES)
#define CDSHDG_GTMLIB_PLSEND_NO           CDSHDG_GTMLIB_APP_U(CDSHDG_MCSASS_PLSEND_NO)

/* macro to generate the first 32-bit value needed to define a time based event */
#define CDSHDG_GTMLIB_SEQUENCE_PART0(cmpabsrel, outlvl, mode, param) ((uint32)(\
    ((((uint64)(param)) << CDSHDG_GTMLIB_EVTDTA_PARAMETER_POS) & CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK)     | \
	((((uint64)(mode)) << CDSHDG_GTMLIB_EVTDTA0_MODE_POS) & CDSHDG_GTMLIB_EVTDTA0_MODE_MSK)              | \
    ((((uint64)(outlvl)) << CDSHDG_GTMLIB_EVTDTA0_OUTLVL_POS)  & CDSHDG_GTMLIB_EVTDTA0_OUTLVL_MSK)       | \
	((((uint64)(cmpabsrel)) << CDSHDG_GTMLIB_EVTDTA_CMPABSREL_POS) & CDSHDG_GTMLIB_EVTDTA_CMPABSREL_MSK) | \
	((((uint64)(CDSHDG_GTMLIB_RPTEVT_NO)) << CDSHDG_GTMLIB_RPTEVT_POS) & CDSHDG_GTMLIB_RPTEVT_MSK) \
))

/* macro to generate the second 32-bit value needed to define an angle based event */
#define CDSHDG_GTMLIB_SEQUENCE_PART1(plsend, cmpabsrel, enupd, enir, performevt, storedta, param) (    \
    (((param) << CDSHDG_GTMLIB_EVTDTA_PARAMETER_POS) & CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK) |          \
    (((storedta) << CDSHDG_GTMLIB_EVTDTA1_SAVECAPVAL_POS) & CDSHDG_GTMLIB_EVTDTA1_SAVECAPVAL_MSK) |   \
    (((performevt) << CDSHDG_GTMLIB_EVTDTA1_PERFORMEVT_POS) & CDSHDG_GTMLIB_EVTDTA1_PERFORMEVT_MSK) | \
    (((enir) << CDSHDG_GTMLIB_EVTDTA1_ENIR_POS) & CDSHDG_GTMLIB_EVTDTA1_ENIR_MSK) |                   \
    (((enupd) << CDSHDG_GTMLIB_EVTDTA1_ENUPD_POS) & CDSHDG_GTMLIB_EVTDTA1_ENUPD_MSK) |                \
    (((cmpabsrel) << CDSHDG_GTMLIB_EVTDTA_CMPABSREL_POS) & CDSHDG_GTMLIB_EVTDTA_CMPABSREL_MSK) |      \
    (((plsend) << CDSHDG_GTMLIB_EVTDTA1_PLSEND_POS) & CDSHDG_GTMLIB_EVTDTA1_PLSEND_MSK) )

/* macro to generate the first 32-bit value needed to define a time based event */
#define CDSHDG_GTMLIB_RPT_SEQUENCE_PART0(numrpt) (                                              \
    (((numrpt) << CDSHDG_GTMLIB_EVTDTA_PARAMETER_POS) & CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK) |  \
    (((CDSHDG_GTMLIB_RPTEVT_YES) << CDSHDG_GTMLIB_RPTEVT_POS) & CDSHDG_GTMLIB_RPTEVT_MSK) )

/* macro to generate the second 32-bit value needed to define an angle based event */
#define CDSHDG_GTMLIB_RPT_SEQUENCE_PART1(plsend, numrptseqelement) (                                    \
    (((numrptseqelement) << CDSHDG_GTMLIB_EVTDTA_PARAMETER_POS) & CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK) |\
    (((plsend) << CDSHDG_GTMLIB_EVTDTA1_PLSEND_POS) & CDSHDG_GTMLIB_EVTDTA1_PLSEND_MSK) )



/* Make an address offset to be used for the MCS-RAM pointers within the MCS RAM structures.
 * (MCS code uses addresses relative to its MCS-RAM region.)
 */
LOCAL_INLINE uint32 CdShdg_GtmLib_MakeMCSRamPtr (const uint32 *address, uint8 mcs_channel);
LOCAL_INLINE uint32 CdShdg_GtmLib_MakeMCSRamPtr (const uint32 *address, uint8 mcs_channel)
{
	return (uint32)
		((unsigned)address -
		 (unsigned)&GTM.__MCS_MEM[mcs_channel].MEM[0]);
}



/* Return 24bit capture/compare data field from MCS RAM data. */
LOCAL_INLINE uint32 CdShdg_GtmLib_Get24(uint32 var);
LOCAL_INLINE uint32 CdShdg_GtmLib_Get24(uint32 var)
{
    return (var & CDSHDG_GTMLIB_EVTDTA_PARAMETER_MSK);
}

/************************************************************************************
*   load the MCS code to the MCS memory
*
*   parameter: void
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_ldMcsCode(void);

/* Initialize Atom */
void cdshdg_gtmlib_InitAtom(uint8 numATOM, uint8 numATOMChl, uint32 MCSARUWr_p, uint8 enableInterrupt);
void cdshdg_gtmlib_AtomInit(const CdShdg_GTMLib_InitAtom_t* InitAtomData);

/************************************************************************************
*   initialize MCSWrSlot and ATOM Aru write address in the MCS channel data
*
*   parameter: CdShdg_GTMLib_InitMcsAtom_t*: pointer to data structure with required
*              information to set up the initialization sequence
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_InitMCSData(CdShdg_GTMLib_InitMcsAtom_t* CdShdg_GTMLib_InitMcsAtom,
                                         uint32 MCSWrSlot, uint32 AtomWr);

/************************************************************************************
*   build the initialisation sequence for the MCS channel to det ATOM.out to
*   inactive signal level
*
*   parameter: CdShdg_GTMLib_InitMcsAtom_t*: pointer to data structure with required
*              information to set up the initialization sequence
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_MakeInitSequence(CdShdg_GTMLib_InitMcsAtom_t* CdShdg_GTMLib_InitMcsAtom);

/************************************************************************************
*   start the MCS channel
*
*   parameter: CdShdg_GTMLib_InitMcsAtom_t*: pointer to data structure with required
*              information to set up the initialization sequence
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_StartMcsChl (const CdShdg_GTMLib_InitMcsAtom_t* CdShdg_GTMLib_InitMcsAtom);

/************************************************************************************
*   reset/stop the MCS channel
*
*   parameter: CdShdg_GTMLib_InitMcsAtom_t*: pointer to data structure with required
*              information to set up the reset
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_StopMCSChan (const CdShdg_GTMLib_InitMcsAtom_t* ptrChanData);

/************************************************************************************
*   reset/stop the MCS channel
*
*   parameter: numMCSMod: Number of MCS-Module
*              nrMCSChl:  Number of MCS-Channel
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_MCSChanStop (uint8 numMCSMod, uint8 nrMCSChl);


/************************************************************************************
*   Start and Initialize Atom for use without MCS-Sequencer
*
*   parameter: ATOMNo: ATOM instance
*              ATOMCh: ATOM number
*              enableIR: choose desired IRQ behavior
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_StartAtom (const CdShdg_GTMLib_InitAtom_t* InitAtomData);

/************************************************************************************
*   Stop Atom for use without MCS-Sequencer
*
*   parameter: uint8 ATOMNo: ATOM instance
*              uint8 ATOMCh: ATOM number
*   return value: void
**************************************************************************************/
void cdshdg_gtmlib_StopAtom (const CdShdg_GTMLib_InitAtom_t* InitAtomData);

void cdshdg_gtmlib_AtomSrv(uint8 ATOMNo, uint8 ATOMCh, uint32 ATOMCM0, uint32 ATOMCM1);

void cdshdg_gtmlib_StopMCSATOMChan (const CdShdg_GTMLib_InitAtom_t* ptrChanData);
#endif
/* _CDSHDG_GTMLIB_H */
