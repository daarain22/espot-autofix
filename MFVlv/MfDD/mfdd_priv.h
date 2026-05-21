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
#ifndef MFDD_PRIV_H
#define MFDD_PRIV_H

#include "cdrv_shared.h"
#include "cdrv_gtmlib_conf.h"

#if (MFVLV_TSTRIFMOD_SY == 1)
 #include "ats.h"
#endif


/* Different states of the Mass Flow Valve Device Driver */
typedef enum MfDD_DrvStat
{
     MFDD_S_STOPPED = 0,
     MFDD_S_USR_TRIG,
     MFDD_S_SYN
}MfDD_DrvState_t;


#if (MFVLV_TSTRIFMOD_SY > 0 )
/* Different states of the Diagnosis state machine */
typedef enum MfDD_DiagStat
{
 MFDD_S_DISABLE = 0,
 MFDD_S_TESTPULSE,
 MFDD_S_HEALIDLE
}MfDD_DiagState_t;
static MfDD_DiagState_t MfDD_DiagState[INJGDI_NUMPRESCIR_SY + (INJGDI_NUMPRESCIR_SY * SY_2HDP2)];
#endif

typedef enum MfDD_stopStateE
{
   MFDD_ON = 0,
   MFDD_STOP_DELAYED,
   MFDD_START_DELAYED,
   MFDD_START_IMMEDIATELY
} MfDD_stopState_t;

/* Prototypes of the processes */
CODE_SLOW(void mfdd_proc_100ms(void));
CODE_SLOW(void mfdd_proc_ini(void));
CODE_SLOW(void mfdd_proc_inisyn(void));

#if (SY_HDRFREQ != 0 )
CODE_NORM(void mfdd_proc_10ms(void));
#else
CODE_SLOW(void mfdd_proc_20ms(void));
#endif

//INLINE_FUNCTION void mfdd_syn(void);
#if (MFVLV_TSTRIFMOD_SY > 0)
CODE_SLOW(void mfdd_activate_pulsetrain(uint8 chl , uint8 nop , uint16 theal));
CODE_SLOW(uint8 mfvlv_activate_test(uint8 chl));
CODE_SLOW(void mfdd_chlActrTstRst(uint8 chl ));
CODE_SLOW(void mfdd_proc_50ms(void));
#endif

/* pullin impulse time = 0.05ms/Inc  to 1us = * by 50 */
#define MFDD_50US_TO_1US  50
/* Offset for minimum TiTV1 calculation 1us */
#define MFDD_MINTITV1OFFSET 20

/* MSV start angle transformation                                               */
/* transform 0.1 GradKW to (720 / 2^15) Grad KW increments                      */
/* 0.1 * k = 0.02197265                                                         */
/* Therefore k = 0.2197265                                                      */
/* The factor used to match is : 1\k = 4.551111 = 45511\10000                   */
/* After multiplication with 45511 , max value is 7200 * 45511 = 1387FCE0(29Bits)*/
#define MFDD_ANG_MUL_UMQ       (1024) /* transformation multiplier constant.  */
#define MFDD_ANG_DIV_UMQ       (9*25) /* transformation divider constant.     */

/* runtime MACRO to change resolution            */
/* MISRA RULE 19.7 VIOLATION: Eine Umstellung dieses Makros auf eine Funktion ist
      * hier aus Resourcengruenden nicht angebracht  */
#define MFDD_ANG2HWE(angle)      (  ((sint32)(angle) * MFDD_ANG_MUL_UMQ) / MFDD_ANG_DIV_UMQ )
/* MISRA RULE 19.7 VIOLATION: Eine Umstellung dieses Makros auf eine Funktion ist
      * hier aus Resourcengruenden nicht angebracht  */
#define MFDD_HWE2ANG(angle)      (  ((sint32)((angle) * MFDD_ANG_DIV_UMQ)+(MFDD_ANG_MUL_UMQ/2)) / MFDD_ANG_MUL_UMQ )

#define MFDD_US2TICK CDRV_US2TICKS

#define MFDD_0P1DEG2TICK(deg) (((deg)*0x8000)/7200)

/* Status of MSV ACtuator Test*/
#define MFVLV_ACTRTST_NOREQUEST 251
#define MFVLV_ACTRTST_MAXPULSES 252
#define MFVLV_ACTRTST_FAULT 254
#define MFVLV_ACTRTST_SUCCESS   255

#define MFDD_NUM_MSV ((SY_2HDP2+1) * INJGDI_NUMPRESCIR_SY)

#endif /* MFDD_PRIV_H */

