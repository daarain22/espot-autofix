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
#ifndef _MFH_PRIV_H
#define _MFH_PRIV_H

enum Mfh_NVH_e {
     MFH_CURRENTCONTR,
     MFH_NVHRECUR,
     MFH_NVHCSS,
     MFH_NVHDECL,
     MFH_NVHDECL_DENSO
};

#include "mfh.h"
#include "cdshdg_gtmlib.h"
#include "mfh_conf.h"
#include "rba_Gtm.h"
#include "rba_Reg.h"
#include "mcu.h"
#include "rba_gtm.h"
#include "epm.h"
#include "cdrv_gtmlib_conf.h"
#include "mfps_concy_conf.h"

#ifndef SY_CAMNMSV
#error >>>> 'SY_CAMNMSV' undefined!
#endif

#ifndef SY_2HDP2
#error >>>> 'SY_2HDP2' undefined!
#endif

#ifndef INJGDI_NUMPRESCIR_SY
#error >>>> 'INJGDI_NUMPRESCIR_SY' undefined!
#endif

/* Maximum number of cams (needed if number is calibratable) */
#define MFH_MAX_CAMNMSV (SY_CAMNMSV)



/* Number of MSV in the system */
#define MFH_NUM_MSV ((SY_2HDP2+1) * INJGDI_NUMPRESCIR_SY)
/* number of GTM channels used */
#define MFH_NUM_CHANNEL (MFH_CHANNEL_PER_MSV * MFH_NUM_MSV)
/* Number of channels per MSV */
#define MFH_CHANNEL_PER_MSV 2

#define MFH_BITPOS_PREANGLE          0
#define MFH_BITPOS_SENDSPIDATA       1
#define MFH_BITPOS_ENDOFCONTROL      2
#define MFH_BITPOS_TIMEBASED         3
#define MFH_BITPOS_PROTACCESS        4
#define MFH_BITPOS_DATAOUTOFBOUND    5
#define MFH_BITPOS_MCSNULLPOINTER    6
#define MFH_BITPOS_WRONGCORECONFIG   7

/**********************************************************************************************/
/* Pre-Angle-Interrupt */
/**********************************************************************************************/

#define MFH_GTMLIB_OUTLVL_PASSIVE         CDSHDG_GTMLIB_OUTLVL_LOW
#define MFH_GTMLIB_OUTLVL_ACTIVE          CDSHDG_GTMLIB_OUTLVL_HIGH

/* Begin of START signal */
#define MFH_START_PRE_AG_0 CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                  MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                  CDSHDG_GTMLIB_MODE_AG, \
                                                  0)

/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_PRE_AG_1(ANGLE) CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES,\
                                                         CDSHDG_GTMLIB_CMPABSREL_ABS,\
                                                         CDSHDG_GTMLIB_ENUPD_NO,\
                                                         CDSHDG_GTMLIB_ENIR_CCU1,\
                                                         CDSHDG_GTMLIB_PERFORMEVT,\
                                                         CDSHDG_GTMLIB_SAVECAPVAL_NO,\
                                                         (ANGLE))

/* Begin of STATE signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_PRE_AG_0(LEVEL) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                  (LEVEL), \
                                                  CDSHDG_GTMLIB_MODE_AG, \
                                                  0)

#define MFH_STATE_PRE_AG_1(ANGLE) CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES,\
                                                         CDSHDG_GTMLIB_CMPABSREL_ABS,\
                                                         CDSHDG_GTMLIB_ENUPD_NO,\
                                                         CDSHDG_GTMLIB_ENIR_NO,\
                                                         CDSHDG_GTMLIB_PERFORMEVT,\
                                                         CDSHDG_GTMLIB_SAVECAPVAL_NO,\
                                                         (ANGLE))

/* time based */
/* Begin of START signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_TI_BEGIN_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                          MFH_GTMLIB_OUTLVL_ACTIVE, \
                                                          CDSHDG_GTMLIB_MODE_TI, \
                                                          (TIME))

#define MFH_START_TI_BEGIN_1        CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO,\
                                                                 CDSHDG_GTMLIB_NO_RELEVANCE,\
                                                                 CDSHDG_GTMLIB_ENUPD_NO,\
                                                                 CDSHDG_GTMLIB_ENIR_NO,\
                                                                 CDSHDG_GTMLIB_PERFORMEVT,\
                                                                 CDSHDG_GTMLIB_SAVECAPVAL_NO,\
                                                                 (0))
/* End of START signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_TI_END_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                          MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                          CDSHDG_GTMLIB_MODE_TI, \
                                                          (TIME))

#define MFH_START_TI_END_1        CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES,\
                                                                 CDSHDG_GTMLIB_NO_RELEVANCE,\
                                                                 CDSHDG_GTMLIB_ENUPD_NO,\
                                                                 CDSHDG_GTMLIB_ENIR_CCU0,\
                                                                 CDSHDG_GTMLIB_PERFORMEVT,\
                                                                 CDSHDG_GTMLIB_SAVECAPVAL_NO,\
                                                                 (0))

/* Current controlled: Begin of STATE signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_TI_BEGIN_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                          MFH_GTMLIB_OUTLVL_ACTIVE, \
                                                          CDSHDG_GTMLIB_MODE_TI, \
                                                          (TIME))

#define MFH_STATE_TI_BEGIN_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO, \
                                                                 CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                                 CDSHDG_GTMLIB_ENUPD_NO, \
                                                                 CDSHDG_GTMLIB_ENIR_NO, \
                                                                 CDSHDG_GTMLIB_PERFORMEVT, \
                                                                 CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                                 (0))

/* Current controlled: Switch pullin->hold current - START signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_TI_SWITCH_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                           MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                           CDSHDG_GTMLIB_MODE_TI, \
                                                           (TIME))

#define MFH_STATE_TI_SWITCH_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO, \
                                                                  CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                                  CDSHDG_GTMLIB_ENUPD_NO, \
                                                                  CDSHDG_GTMLIB_ENIR_NO, \
                                                                  CDSHDG_GTMLIB_PERFORMEVT, \
                                                                  CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                                  (0))

/* Current controlled: End of START signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_TI_END_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                        MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                        CDSHDG_GTMLIB_MODE_TI, \
                                                        (TIME))

#define MFH_STATE_TI_END_1  CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES, \
                                                               CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                               CDSHDG_GTMLIB_ENUPD_NO, \
                                                               CDSHDG_GTMLIB_ENIR_NO, \
                                                               CDSHDG_GTMLIB_PERFORMEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               (0))



/**********************************************************************************************/
/* Current controll mode */
/**********************************************************************************************/

/* Begin of START signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_AG_BEGIN_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                          MFH_GTMLIB_OUTLVL_ACTIVE, \
                                                          CDSHDG_GTMLIB_MODE_TI, \
                                                          (TIME))

#define MFH_START_AG_BEGIN_1        CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO,\
                                                                 CDSHDG_GTMLIB_NO_RELEVANCE,\
                                                                 CDSHDG_GTMLIB_ENUPD_NO,\
                                                                 CDSHDG_GTMLIB_ENIR_NO,\
                                                                 CDSHDG_GTMLIB_PERFORMEVT,\
                                                                 CDSHDG_GTMLIB_SAVECAPVAL_NO,\
                                                                 (0))

/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_TI_START_SWITCH_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                           MFH_GTMLIB_OUTLVL_ACTIVE, \
                                                           CDSHDG_GTMLIB_MODE_TI, \
                                                           (TIME))

#define MFH_STATE_TI_START_SWITCH_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO, \
                                                                  CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                                  CDSHDG_GTMLIB_ENUPD_NO, \
                                                                  CDSHDG_GTMLIB_ENIR_NO, \
                                                                  CDSHDG_GTMLIB_PERFORMEVT, \
                                                                  CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                                  (0))
																 
/* End of START signal */
#define MFH_START_AG_END_0 CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                        MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                        0)
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_AG_END_1(ANGLE) CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES, \
                                                               CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                               CDSHDG_GTMLIB_ENUPD_NO, \
                                                               CDSHDG_GTMLIB_ENIR_CCU1, \
                                                               CDSHDG_GTMLIB_PERFORMEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               (ANGLE))


/* Current controlled: Begin of STATE signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_AG_BEGIN_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                          MFH_GTMLIB_OUTLVL_ACTIVE, \
                                                          CDSHDG_GTMLIB_MODE_TI, \
                                                          (TIME))

#define MFH_STATE_AG_BEGIN_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO, \
                                                                 CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                                 CDSHDG_GTMLIB_ENUPD_NO, \
                                                                 CDSHDG_GTMLIB_ENIR_NO, \
                                                                 CDSHDG_GTMLIB_PERFORMEVT, \
                                                                 CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                                 (0))


/* Current controlled: End of START signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_AG_END_0 CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                        MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                        0)

#define MFH_STATE_AG_END_1(ANGLE) CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES, \
                                                               CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                               CDSHDG_GTMLIB_ENUPD_NO, \
                                                               CDSHDG_GTMLIB_ENIR_NO, \
                                                               CDSHDG_GTMLIB_PERFORMEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               (ANGLE))

/**********************************************************************************************/
/* PWM controll mode */
/**********************************************************************************************/

/* Begin of START signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_RECAP_BEGIN_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                          MFH_GTMLIB_OUTLVL_ACTIVE, \
                                                          CDSHDG_GTMLIB_MODE_TI, \
                                                          (TIME))

#define MFH_START_RECAP_BEGIN_1        CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO,\
                                                                 CDSHDG_GTMLIB_NO_RELEVANCE,\
                                                                 CDSHDG_GTMLIB_ENUPD_NO,\
                                                                 CDSHDG_GTMLIB_ENIR_NO,\
                                                                 CDSHDG_GTMLIB_PERFORMEVT,\
                                                                 CDSHDG_GTMLIB_SAVECAPVAL_NO,\
                                                                 (0))

#if( MFVLV_NVHTYP_SC==2 )
/* Current controlled: Send SPI for deceleration impulse */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_RECAP_SPI_0_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                           MFH_GTMLIB_OUTLVL_ACTIVE, \
                                                           CDSHDG_GTMLIB_MODE_TI, \
                                                           (TIME))


/* Deceleration impulse: interrupt for SPI */
#define MFH_START_RECAP_SPI_0_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO, \
                                                                  CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                                  CDSHDG_GTMLIB_ENUPD_NO, \
                                                                  CDSHDG_GTMLIB_ENIR_CCU0, \
                                                                  CDSHDG_GTMLIB_PERFORMEVT, \
                                                                  CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                                  (0))
#endif

/* Get EndAngle event for START signal */

#define MFH_START_RECAP_SWITCH_0 CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                        MFH_GTMLIB_OUTLVL_ACTIVE, \
                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                        (0))
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_RECAP_SWITCH_1(ANGLE) CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO, \
                                                               CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                               CDSHDG_GTMLIB_ENUPD_NO, \
                                                               CDSHDG_GTMLIB_ENIR_NO, \
                                                               CDSHDG_GTMLIB_PERFORMEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               (ANGLE))


/* End of START signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_RECAP_END_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                        MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                        CDSHDG_GTMLIB_MODE_TI, \
                                                        (TIME))

#define MFH_START_RECAP_END_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                               CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                               CDSHDG_GTMLIB_ENUPD_NO, \
                                                               CDSHDG_GTMLIB_ENIR_CCU0, \
                                                               CDSHDG_GTMLIB_PERFORMEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               (0))


#define MFH_START_RECAP_ANGLEEND_BIMP_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                        MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                        CDSHDG_GTMLIB_MODE_TI_AND_AG, \
                                                        (TIME))
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_RECAP_ANGLEEND_BIMP_1(ANGLE) CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES, \
                                                               CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                               CDSHDG_GTMLIB_ENUPD_NO, \
                                                               CDSHDG_GTMLIB_ENIR_CCU1, \
                                                               CDSHDG_GTMLIB_PERFORMEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               (ANGLE))

#define MFH_START_RECAP_ANGLEEND_0 CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                        MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                        (0))
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_RECAP_ANGLEEND_1(ANGLE) CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES, \
                                                               CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                               CDSHDG_GTMLIB_ENUPD_NO, \
                                                               CDSHDG_GTMLIB_ENIR_CCU1, \
                                                               CDSHDG_GTMLIB_PERFORMEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               (ANGLE))

#if (MFVLV_NVHTYP_SC==4  && MFVLV_VAR_SY == 22)

#define MFH_START_RECAP_DECL_ANGLEEND_0 CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                        MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                        (0))


/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_RECAP_DECL_ANGLEEND_1(ANGLE) CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES, \
                                                               CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                               CDSHDG_GTMLIB_ENUPD_NO, \
                                                               CDSHDG_GTMLIB_ENIR_CCU1, \
                                                               CDSHDG_GTMLIB_PERFORMEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               (ANGLE))


#define MFH_STATE_RECAP_DECL_START_0 CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                        MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                        (0))


/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_RECAP_DECL_START_1(ANGLE) CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES, \
                                                               CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                               CDSHDG_GTMLIB_ENUPD_NO, \
                                                               CDSHDG_GTMLIB_ENIR_NO, \
                                                               CDSHDG_GTMLIB_PERFORMEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               (ANGLE))


#endif

/* Current controlled: Begin of STATE signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_RECAP_BEGIN_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                          MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                          CDSHDG_GTMLIB_MODE_TI, \
                                                          (TIME))

#define MFH_STATE_RECAP_BEGIN_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO, \
                                                                 CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                                 CDSHDG_GTMLIB_ENUPD_NO, \
                                                                 CDSHDG_GTMLIB_ENIR_NO, \
                                                                 CDSHDG_GTMLIB_PERFORMEVT, \
                                                                 CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                                 (0))

/* Current controlled: Switch pullin->PWM phase 1 - START signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_RECAP_SWITCH_0_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                           MFH_GTMLIB_OUTLVL_ACTIVE, \
                                                           CDSHDG_GTMLIB_MODE_TI, \
                                                           (TIME))
/* CSS: no interrupt for SPI */
#define MFH_STATE_RECAP_SWITCH_0_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO, \
                                                                  CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                                  CDSHDG_GTMLIB_ENUPD_NO, \
                                                                  CDSHDG_GTMLIB_ENIR_CCU0, \
                                                                  CDSHDG_GTMLIB_PERFORMEVT, \
                                                                  CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                                  (0))

/* Current controlled: Switch pwm phase 1 -> pwm phase 2 - START signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_RECAP_SWITCH_1_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                           MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                           CDSHDG_GTMLIB_MODE_TI, \
                                                           (TIME))

#define MFH_STATE_RECAP_SWITCH_1_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO, \
                                                                  CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                  CDSHDG_GTMLIB_ENUPD_NO, \
                                                                  CDSHDG_GTMLIB_ENIR_NO, \
                                                                  CDSHDG_GTMLIB_PERFORMEVT, \
                                                                  CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                                  (0))

/* Current controlled: Switch pwm phase 2 -> decel - START signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_RECAP_SWITCH_2_TIME_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                           MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                           CDSHDG_GTMLIB_MODE_TI, \
                                                           (TIME))
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_RECAP_SWITCH_2_TIME_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO, \
                                                                  CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                  CDSHDG_GTMLIB_ENUPD_NO, \
                                                                  CDSHDG_GTMLIB_ENIR_NO, \
                                                                  CDSHDG_GTMLIB_PERFORMEVT, \
                                                                  CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                                  0)

#define MFH_STATE_RECAP_SWITCH_2_ANGLE_0 CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                           MFH_GTMLIB_OUTLVL_ACTIVE, \
                                                           CDSHDG_GTMLIB_MODE_AG, \
                                                           0)
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_RECAP_SWITCH_2_ANGLE_1(ANGLE) CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_NO, \
                                                                  CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                                  CDSHDG_GTMLIB_ENUPD_NO, \
                                                                  CDSHDG_GTMLIB_ENIR_NO, \
                                                                  CDSHDG_GTMLIB_PERFORMEVT, \
                                                                  CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                                  (ANGLE))


/* End of START signal */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_RECAP_END_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_RELTI, \
                                                        MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                        CDSHDG_GTMLIB_MODE_TI, \
                                                        (TIME))

#define MFH_STATE_RECAP_END_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES, \
                                                               CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                               CDSHDG_GTMLIB_ENUPD_NO, \
                                                               CDSHDG_GTMLIB_ENIR_NO, \
                                                               CDSHDG_GTMLIB_PERFORMEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               (0))

/* End of START signal */
#define MFH_STATE_RECAP_ANGLEEND_0 CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                        MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                        CDSHDG_GTMLIB_MODE_AG, \
                                                        (0))
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_RECAP_ANGLEEND_1(ANGLE) CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES, \
                                                               CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                               CDSHDG_GTMLIB_ENUPD_NO, \
                                                               CDSHDG_GTMLIB_ENIR_NO, \
                                                               CDSHDG_GTMLIB_PERFORMEVT, \
                                                               CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                               (ANGLE))


/* Initialization sequences: set all ports to high level */
/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_START_INIT_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                        MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                        CDSHDG_GTMLIB_MODE_TI, \
                                                        (TIME))

#define MFH_START_INIT_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES, \
                                                                CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                                CDSHDG_GTMLIB_ENUPD_NO, \
                                                                CDSHDG_GTMLIB_ENIR_NO, \
                                                                CDSHDG_GTMLIB_PERFORMEVT, \
                                                                CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                                (0))

/* MISRA RULE 19.7 VIOLATION: the macro is used for efficiency */
#define MFH_STATE_INIT_0(TIME) CDSHDG_GTMLIB_SEQUENCE_PART0(CDSHDG_GTMLIB_CMPABSREL_ABS, \
                                                        MFH_GTMLIB_OUTLVL_PASSIVE, \
                                                        CDSHDG_GTMLIB_MODE_TI, \
                                                        (TIME))

#define MFH_STATE_INIT_1 CDSHDG_GTMLIB_SEQUENCE_PART1(CDSHDG_GTMLIB_PLSEND_YES, \
                                                                CDSHDG_GTMLIB_NO_RELEVANCE, \
                                                                CDSHDG_GTMLIB_ENUPD_NO, \
                                                                CDSHDG_GTMLIB_ENIR_NO, \
                                                                CDSHDG_GTMLIB_PERFORMEVT, \
                                                                CDSHDG_GTMLIB_SAVECAPVAL_NO, \
                                                                0)


enum Mfh_state_e{
    MFH_ST_IDLE,
    MFH_ST_PREANGLE,
    MFH_ST_SENDSPIDATA,
    MFH_ST_ENDOFCONTROL,
    MFH_ST_TIMEBASED
};

enum{
    MFH_MCS_START = 0,
    MFH_MCS_STATE = 1
};


typedef struct
{
    boolean bActive;
    enum Mfh_NVH_e controllState;
    enum Mfh_state_e state;
    enum Mfh_state_e stateOld;
    uint8   endAnglePhase3Counter;
    uint8   chanCounter;
	uint8   start_while_leadsetup;
    uint16  pumpTDCs[MFH_MAX_CAMNMSV];
    uint32  timeFirstImpulse;
    uint32  timeOpen;
    uint32  timePhase1;
#if (MFVLV_NVHTYP_SC==2)
    uint32  timePhase3;                     /* Deceleration impulse */
#endif
#if (MFVLV_NVHTYP_SC==3)
    sint32  endAnglePhase3[2];              /* CSS */
#endif
    uint32  deliveryAngle;
    sint32  endAngleRelTDC;
#if(MFVLV_VAR_SY == 22)
    uint16 pulseendCtr;
    uint16 startPullinCtr;
    uint32 startangle_decl;
    uint32 endAngle_decl;
#endif
} Mfh_ControlData_t;

typedef struct {
   uint32 sequences[12];
} Mfh_Sequence_t;

typedef struct
{
    uint32 time;
    uint32 angle;
} MfH_TStmps_t;

typedef struct {
    uint32  ATOM;       /* # ATOMxWRADDRy that is assigned to MCS channel */
    uint32  MCS;        /* # MCSxWRADDRy that is assigned to MCS channel */
    uint8   MCSNo;      /* # MCS instance */
    uint8   MCSCh;      /* # MCS channel */
    uint8   ATOMNo;     /* # ATOM instance */
    uint8   ATOMCh;     /* # ATOM channel */
    uint8   MCSWrSlot;  /* # MCS channel ARU write slot */
    Mfh_Sequence_t            *sequencep;
    MfH_TStmps_t              *tStmpsp;
    CDShdg_GTMLib_ChlMCSRam_t *mcsRamp;
} Mfh_ChannelRessources_t;   /* Mfh resources table */

/* Conversion from us to ticks */
#define MFH_US2TICK CDRV_US2TICKS

/* Time of one PWM period - needed for timing calculation of deceleration impulse */
#if (MFVLV_NVHTYP_SC !=4)
#define MFH_PWM_PERIOD (MFH_US2TICK(MFPS_PWM2PER_NS/1000))
#endif

#endif
