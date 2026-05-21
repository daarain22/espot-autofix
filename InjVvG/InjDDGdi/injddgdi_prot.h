/* EasyCASE V6.5 29/03/2011 16:46:26 */
/* EasyCASE O
If=horizontal
LevelNumbers=no
LineNumbers=no
Colors=16777215,0,12582912,12632256,0,0,0,16711680,8388736,0,33023,32768,0,0,0,0,0,32768,12632256,255,65280,255,255,16711935
ScreenFont=Courier New,Standard,80,4,-11,0,400,0,0,0,0,0,0,3,2,1,49,96,96
PrinterFont=Courier New,,100,4,-83,0,400,0,0,0,0,0,0,3,2,1,49,600,600
LastLevelId=16 */
/* EasyCASE ( 1 */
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

#ifndef INJDDGDI_PROT_H
#define INJDDGDI_PROT_H

/* Include Headerfiles */
/* =================== */
#include <epm.h>         /* epm public header                            */
#include <gpta.h>        /* core, gpta public header                     */
#include <cdrv_shared.h> /* cdrv common header                           */
/* EasyCASE - */
/************************************************************************/
/*                 Check of system constants used in this module        */
/************************************************************************/
#ifndef SY_ZYLZA
    #error >>>> SY_ZYLZA not defined!
#endif

#ifndef SY_ESDFPMN
    #error >>>> SY_ESDFPMN not defined!
#endif
/* EasyCASE - */
/* Define-Constants                                                    */
/* ================                                                    */

/* CDRV_ACT_A720 is one camshaft revolution (720Ý crs, working cycle) in angle clock ticks (act)                */

#define I_W720          ( (sint32) CDRV_ACT_A720 )               /* 720 degree crankshaft in ac ticks           */
#define I_W_TOOTH       ( I_W720 /  (EPMHCRS_NUMINC * 2) )       /*  1 tooth in ac ticks                        */
#define I_W1            ( I_W720 / 720 )                         /* 1 degree crankshaft in ac ticks            */
#define I_W30           ( I_W720 / 24 )                          /* 30 degree crankshaft in ac ticks            */
#define I_W360          ( I_W720 / 2 )                           /* 360 degree crankshaft in ac ticks           */
#define I_W480          ( (I_W720 / 3) * 2 )                     /* 480 degree crankshaft in ac ticks           */
#define I_W1440         ( (uint32)(I_W720 * 2 ) )                /* 1440 degree crankshaft in ticks  */

#define G_W720          (720)                                    /* Working cycle in degree crankshaft.         */

#define G_SEGMENT       (G_W720/SY_ZYLZA)                        /* segment length in degree crankshaft.        */

#define I_SEGMENT       ( (uint16) (I_W720/SY_ZYLZA) )           /* segment length in increments                */

/* angle parameters */
#define INJVLVGDI_PHI_SEC_BUF           I_W30

#if ( (SY_ZYLZA == 3) || (SY_ZYLZA == 5) )
        #define INJVLVGDI_PHI_INJ_WINDOW        (I_W480 + I_W1)  /* angle of injection window considering CJ840)*/
                                                                 /* 480 + 1 because of comparison.              */
                                                                 /* note: larger window necessary because       */
                                                                 /*       of end-of-injection-cycle check.      */
#else
        #define INJVLVGDI_PHI_INJ_WINDOW        (I_W360 + I_W1)  /* angle of injection window considering CJ840)*/
                                                                 /* 360 + 1 because of comparison               */
#endif
/* EasyCASE - */
/* resolution change from 1 ÝKW to angle timer ticks.                           */

/* MACRO to change resolution            */
#define W1P0_W0P02197(angle)      ( (uint16) ( ((angle) * I_W720) / G_W720 ) )
/* EasyCASE - */
/* AWEA-quantisation w1esb_w, w2esb_w                                           */
/*                                                                              */
/* transform 0.0234375 GradKW to 0.02197 Grad KW increments (HWE-Resolution)    */
/* function resolution:        6.0/ 2^8 =       0.0234375  GradKW               */
/* hardware driver resolution: 720/2^15 =       0.02197    GradKW               */
/*                                                                              */
/* hwe = func * (6 / 2^8) / (720 / 2^15) =                                      */
/*     = func * (1        / (120 / 2^7 ) =                                      */
/*     = func * (2^7      / (2^3 * 15  ) = func * 2^4 / 15                      */

/* Input for service MulShiftU16 */
#define WESB_SHFL_UMQ   4               /* transformation shift left constant.  */
#define WESB_DIV_UMQ    15              /* transformation divisor.              */

/* runtime MACRO to change resolution of ASW to HWE resolution */
#define WESB2HWE(wesb)  ( (sint32)(((uint32) (wesb)) << WESB_SHFL_UMQ) / WESB_DIV_UMQ )
/* runtime MACRO to change resolution of HWE to ASW resolution */
#define HWE2WESB(hwe_ticks)     ( ((hwe_ticks) * WESB_DIV_UMQ) >> WESB_SHFL_UMQ )
/* EasyCASE - */
/* AWEA-quantisation wesabr                                                     */
/*                                                                              */
/* transform 0.75 GradKW to (720 / 2^15) Grad KW increments                     */
/* function resolution wesabr: (6.0 / 8  )  = (6.0/ 2^3)              GradKW    */
/* hwe resolution:             (720 / 2^15) = (6.0/ 2^3) * (15 / 2^9) GradKW    */
/*                                                                              */
/* hwe = func * (6.0/ 2^3) / (720 / 2^15)   = func * 2^9 / 15                   */


#define WESABR_SHFL_UMQ        9  /* transformation shift right constant.       */
#define WESABR_DIV_UMQ        15  /* transformation multiplicator constant.     */

/* runtime MACRO to change resolution            */
#define WESABR2HWE(angle)     ( (sint32)(((uint32) (angle)) << WESABR_SHFL_UMQ ) / WESABR_DIV_UMQ )
/* EasyCASE - */
/* RKTI-quantisation tix_l, tiy_l                                               */
/*                                                                              */
/* resolution %RKTI 18.10 injection time: 1,0 Ýs/inkr.                          */
/* GPTA-Module Macro GPTA_GT0_US_TO_TICKS is used.                              */

/* runtime MACRO to change microseconds to GT0 ticks                            */
#define RKTI2HWE(time)    ( GPTA_GT0_US_TO_TICKS(time) )
/* runtime MACRO to change GT0 ticks to microseconds                            */
#define HWE2RKTI(ticks)   (((ticks) > (sint32)0) ? ((sint32)(GPTA_GT0_TICKS_TO_US((uint32)(ticks)))) : (-((sint32)(GPTA_GT0_TICKS_TO_US((uint32)(-(ticks)))))))
/* EasyCASE - */
/* Angle horizon of future angles, angle > FUTPAST are considered past. This value used by EpmHCrS_CnvAg. */
#define INJDDGDI_FUTPASTLIMIT_IA   CDRV_DEG2ACT(720.)
/* EasyCASE - */
#if (INJTMNGDIAGPRS_SC > 0)
/* Macros needed for CSERS diagnosis */
/* mask for the two allowed injection angle modes for CSERS diagnosis */
#define CSERS_AMODE (INJ_START_ANGLE_INJ | INJ_END_ANGLE_INJ)   /* 0001b | 0010b = 0011b */
/* macro to change angle mode with type T_INJ_ANGLMODE to CSERS internal 8 bit structure (2 bit each injection pulse)
   INJ_TIME_BASED_SINGLE_INJ and INJ_TIME_BASED_MULTI_INJ will not be considered */
#define AMODE2BYTE(inj, amode) (((amode) < INJ_TIME_BASED_SINGLE_INJ) ? ((amode) << (2*(inj))) : 0 )
/* macro to extract angle mode information of one puls out of byte with four pulses */
#define GET_AMODE_FROM_BYTE(inj, amode) ( ( (amode) >> ( 2*(inj) ) ) & CSERS_AMODE )
/* CSERS error simulation modes: */
#define INJ_CSERS_ERRSIM_NONE     0
#define INJ_CSERS_ERRSIM_ANGLE    1
#define INJ_CSERS_ERRSIM_TIME     2
#endif /* (INJTMNGDIAGPRS_SC > 0) */
/* EasyCASE - */
/* EasyCASE < */
/* structure injection pulse data */
typedef struct
{

        uint32  ti;             /* injection time                                                       */
        sint32  tv;             /* time from injection angle to the start of the injection pulse        */
        sint16  wes;            /* injection angle of pulse start or pulse end                          */
        sint16  tpes;           /* pause time between two injection pulses                              */
        uint8   amode;          /* angle mode, i.e. start or end angle                                  */
#if (CVOCFG_SC > 0)
        bool    bcvomeaspuls;   /*Indication Bit: CVO Measurement Pulse                                 */
        sint16  dti;             /* Delta Ti                                                             */
                uint8   pulsenum;                /*Pulse number info for Pause time Computation!!*/
#endif
}injddgdi_pulseData_t;

/* injection angle mode */
typedef enum
{
INJ_NO_INJ              = 0u,
INJ_START_ANGLE_INJ     = 1u,
INJ_END_ANGLE_INJ       = 2u,
INJ_TIME_BASED_SINGLE_INJ      = 3u,    /* used for post injection only */
INJ_TIME_BASED_MULTI_INJ      = 4u              /* used for direct start */
}T_INJ_ANGLMODE;

#if (CVOCFG_SC > 0)
/*CVO Measurement trigger States*/
typedef enum
{
CVO_MEAS_INACTIVE    = 0u,              /*Measuremnt already completed or Still not triggered*/
CVO_MEAS_TRIGGERED   = 1u,              /*Measurement Triggered by Evaluation Module.Cylinder and Injection Pulse no. available for measurement*/
CVO_MEAS_ACTIVE      = 2u               /*Measurement triggered by component driver as requested by Evaluation module*/
}T_CVO_MEASSTATE;
#endif
/* EasyCASE > */
/* EasyCASE - */
/* EasyCASE < */
/* structure post injection pulse data */
typedef struct
{

        uint32  ti;       /* post injection time                                                */
        uint8   state;    /* output state                                                       */
}injddgdi_postPulseData_t;

/* post injection state */
typedef enum
{
INJ_PI_NO_REQ            = 0u,
INJ_PI_REQUEST           = 1u,
INJ_PI_MI_PENDING        = 2u,
INJ_PI_COMPLETED         = 3u
}T_INJ_pInjState;
/* EasyCASE > */
/* EasyCASE - */
/* EasyCASE = */
/* EasyCASE - */
#if (CVOCFG_SC > 0)

/* EasyCASE - */
/* EasyCASE < */
/*Data structure to Mark the Cyl no,inj no, Pause Time Limit for CVO measurement*/
typedef struct
{
        uint16  cvo_meascylmsk;          /*Cyl no.Mask for which CVO measurement is requested by Adaptation module*/
        uint8   cvo_measinjnum;          /*Inj Pulse no. for which CVO measurement is requested by Adaptation module. Can be 255!!*/
        uint16  cvo_paustlim;           /*Pause time Limit*/
}injddgdi_CVOMeasData_t;

#endif
/* EasyCASE > */
/* EasyCASE - */
/* EasyCASE = */
/* EasyCASE - */
/* maximum number of injections per cylinder per d.c. */

#if (SY_MDI > 0)
        #define INJVLV_NOI      4u
#else
        #define INJVLV_NOI      2u
#endif
/* EasyCASE - */
/* EasyCASE < */
/* structure channel (= cylinder) data */
typedef struct
{
         injddgdi_pulseData_t           regInjPls[INJVLV_NOI];  /* regular injection pulses     */
         injddgdi_postPulseData_t       postInjPls;             /* post injction pulse          */
}injddgdi_chanData_t;
/* EasyCASE > */
/* EasyCASE - */
/* EasyCASE < */
#if (INJTMNGDIAGPRS_SC > 0)
/* structure pulse measurement data for CSERS */
typedef struct
{
        sint16  injAg;          /* measured injection angle. Start or Ende Angle                                */
        sint32  tv;             /* measured time from injection angle to the start of the injection pulse       */
        uint32  ti;             /* measured injection time                                                      */
}injddgdi_pulseMeasData_t;

/* structure channel (= cylinder) measurement data for CSERS */
typedef struct
{
         injddgdi_pulseMeasData_t       measInjPls[INJVLV_NOI];         /* measured injection pulse                                      */
         uint8                          amode;                          /* angle mode of measured injection pulse (two bit per inj-pulse */
         uint8                          nrInjPls;                       /* number of measured injection pulses                           */
}injddgdi_chanMeasData_t;
#endif /*(INJTMNGDIAGPRS_SC > 0)*/
/* EasyCASE > */
/* EasyCASE - */
/* EasyCASE < */
/* injection mode */

typedef enum
{
INJ_INJMODE_BITPOS_STARTA       = 0u,   /* Bit position start angle                     */
INJ_INJMODE_BITPOS_ENDA         = 1u,   /* Bit position end angle                       */
INJ_INJMODE_BITPOS_TBSINGLE         = 2u,   /* Bit position post injection (time based single inj) */
INJ_INJMODE_BITPOS_TBMULTI         = 3u    /* Bit position time based multi inj         */
}T_INJ_INJMODE_BITPOS;

#define INJ_INJMODE_NOFBITS     4u      /* number of injmode Bits       */
/* EasyCASE > */
/* EasyCASE - */
#endif
/* EasyCASE ) */
