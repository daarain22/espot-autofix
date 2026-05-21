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

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"                                 /* common types */
#include "epm_spd_inf.h"                            /* all import includes */

/*
 ***************************************************************************************************
 * Check system constant defines : ADJUSTABLE system constant -> from epm_spd_dat.h
 ***************************************************************************************************
 */
#ifndef EPM_ATS_SY
    #error >>>> 'EPM_ATS_SY' not defined!
#endif
#ifndef CRSTYP_SY
    #error >>>> 'CRSTYP_SY' not defined!
#endif
#ifndef CRSSENSTYP_SY
    #error >>>> 'CRSSENSTYP_SY' not defined!
#endif
#ifndef CRS_BACKUP_SY
    #error >>>> 'CRS_BACKUP_SY' not defined!
#endif
#ifndef EPM_MEASURE_SY
    #error >>>> 'EPM_MEASURE_SY' not defined!
#endif
#ifndef EPM_KEEPDGISYNC_SC
    #error >>>> 'EPM_KEEPDGISYNC_SC' not defined!
#endif
#ifndef EPM_SPD_CALC_SY
    #error >>>> 'EPM_SPD_CALC_SY' not defined!
#endif
#ifndef HEM_SY
    #error >>>> 'HEM_SY' not defined!
#endif

/*
 * *************************************************************************************************
 *  Check if constant values are big enough for functionality:
 ***************************************************************************************************
*/
/* check if calculation of Epm_nEngRaw is possible
if the buffer is too small for the requested teeths Epm_nEngRaw is zero  */
#if (EPMHCRS_NUMINC >= EPMHCRS_SIGBUF_MAX)
    #error >>>> 'EPMHCRS_SIGBUF_MAX' is smaller than 'EPMHCRS_NUMINC'!
    #error >>>> CrS buffersize too small for Epm_nEngRaw calculation!
#endif

/*
 ***************************************************************************************************
 * Local defines
 ***************************************************************************************************
*/
#define ANGLENTOOTH     (EPMSRV_CNVINC2AG (EPM_SIXTEETH)) /* angle of n=6 teeth                   */
#define ANGLEONETOOTH   (EPMSRV_CNVINC2AG (EPM_ONETOOTH)) /* angle of one tooth                   */
#define FACUSRPM_FL       (1000000.0F / 6.0F)                   /* factor [deg/us] -> [rpm]  */
#define FACNSRPM          (20000000L / 6L)                      /* factor [deg/50ns] -> [rpm]       */
#define FACUSS_FL          1000000.0F                            /* factor [us] -> [s]            */
#define NUMINC_IN_GAP   (EPMHCRS_NUMINCGAP - 1)     /* number if missing teeth/inc in gap e.g. 2  */
 /* Total tooth count w/o gap teeth e.g. : 58 = 60 - ((3 - 1) * 1)    */
 /* But(!) : EPMHCRS_NUMINCGAP is number of PERIODS (!) in gap, not number of teeth in gap !    */

/* *** defines for raw speed calculation */
#define RAWINC          (EPMHCRS_NUMINC - (NUMINC_IN_GAP * EPMHCRS_NUMGAP)) /* e.g. 58 = 60-2   */
/* angle for EPMHCRS_NUMINC (default 360 AngleCrS)      */
#define RAWAG           (EPMSRV_CNVINC2AG (EPMHCRS_NUMINC))

#if ((EPM_SPD_CALC_SY >= 2) && (CRSSENSTYP_SY == 1))
    /* *** defines for ctInc gap position position with ctInc = 0 ... EPMHCRS_NUMINC-1: e.g. 0 ... 119          */
    #define GAP1            (EPMHCRS_NUMINC - 1)                /* ctInc of gap1 (1st fal. edge after gap)      */
    #define GAP2            ((2*EPMHCRS_NUMINC) - 1)              /* ctInc of gap2 (1st fal. edge after 2nd gap)*/
    /* *** defines for positions before and after gap : */
    #define ONEBEFGAP1      (GAP1 - NUMINC_IN_GAP - 1)          /* ctInc of fal. edge bef gap1 e.g. 60-2 = 56   */
    #define ONEBEFGAP2      (GAP2-NUMINC_IN_GAP-1)              /* ctInc of tooth before gap2 e.g. 60-2 = 116   */
    /* *** defines for speed limits or ranges */
    #define RPM200          400                                 /* 200rpm in 0.5rpm resolution          */
    #define RPM900          1800                                /* 900rpm */
    #define NLOWSPDMAX      RPM900                              /* max speed 900rpm for low speed calculation */
    /* *** defines for time limits */
    #define dT_us           DT                                  /* current scheduling period in µs */
    #define TI200MS         200                                 /* timeout for linear extrapolation and prediction after 200ms without new tooth   */
    #define TI2SUS          (TI200MS * 10 * 1000)               /* max timeout after 2s [us] without new tooth  */

    #define EPM_PSEUDO_EXTRAPOLATION 0
    #define EPM_LINEAR_EXTRAPOLATION 1

    #define EPM_EXTRPOL_NOUPDATE     0
    #define EPM_EXTRPOL_UPDATE       1
#endif

/*
 ***************************************************************************************************
 * Local function declarations
 ***************************************************************************************************
*/
LOCAL_INLINE bool CRS_OK_cond (uint8 stSigMode) ;
LOCAL_INLINE bool HOLD_TO_ZERO_cond (uint16 tiSpd2Zero, sint16 nEng, uint8 stEngStop);
#if (CRS_BACKUP_SY > 0)
LOCAL_INLINE bool CRS_BACKUP_cond (uint8 stOpMode, uint8 stPos);
LOCAL_INLINE bool NO_CRS_BACKUP_cond (uint8 stOpMode);
#endif
LOCAL_INLINE bool CAS_SPD_OK_cond (sint16 ctCaSEdgeDiff, sint16 CaS_nEng, uint8 stNEng);
LOCAL_INLINE bool NO_CAS_SPD_cond (uint8 stNEng);

#if ((EPM_SPD_CALC_SY >= 2) && (CRSSENSTYP_SY == 1))
static real32 EpmSpd_Gradient(void);
static sint16 EpmSpd_ExtraPol(sint32 dx, sint16 y, sint32 x, uint8 update, uint8 extrp_type, uint8 extrp_wide);
#endif
static sint16 EpmSpd_Seg2Spd (sint16 phiSeg, sint32 tiSeg);      /* convert segment time into engine speed */
static sint32 EpmSpd_Seg2SpdHiRes (sint32 phiSeg, sint32 tiSeg); /* convert segment time into high resolution engine speed */
#if(COMVERS_SC == 3)
static uint8 EpmSpd_CalcSigQl(uint8 stSigQlFallBck); /* calculation of the signal quality */
static uint8 EpmSpd_CalcStSigNEng(uint8 stSpd); /* calculation of the signal quality of Epm_nEng */
#endif
/*
 **************************************************************************************************
 * Type definitions:
 **************************************************************************************************
no type definitions here. See PaVaSt file*/

/*
 ***************************************************************************************************
 * Local variables
 ***************************************************************************************************
no local variables here.  See PaVaSt file*/

/*
 ***************************************************************************************************
 * Process to initialize state machine for engine speed selection to state EPM_SPD_ZERO
 ***************************************************************************************************
 */
void Epm_Spd_Proc_IniEnd( void )
{
    Epm_stSpd = EPM_SPD_ZERO;  /* initial state is: EPM_SPD_ZERO */
#if(COMVERS_SC == 3)
    Epm_stSigNEng = COM_STSIG_INIVAL;
    Epm_stSigNEngTooth10ms = COM_STSIG_INIVAL;
    Epm_stSigNEngInc10ms = COM_STSIG_INIVAL;
    Epm_stSigNEng10ms = COM_STSIG_INIVAL;
#if(HEM_SY > 0)
    Epm_stSigNEngHEM10ms = COM_STSIG_INIVAL;
#endif
#endif
}


/*
 ***************************************************************************************************
 * Process to calculate engine speed Epm_nEng and Epm_nEngCurr angle synchronous.
 *
 * resolution is 0,5 revolutions/bit, rounded to nearest 0.25 revolutions/bit
 * Called at: OS_Sync_S0_Task
 *
 ***************************************************************************************************
 */
void Epm_Spd_Syn_Proc(void)
{
    /* only if there is a valid crank-shaft signal and no crank-shaft error and the a segment time
     * was calculated:   */
    /* MISRA RULE 33 VIOLATION: DSM-call has no side-effect */
    if( ( (EpmCrS_stSigMode == GAPFOUND) ||
          ((EpmCrS_stSigMode == WAITGAP) && DSM_GetDscPermission (FId_EpmCrSErr)) )
          && (EpmCrS_tiSeg != MAXSINT32) )
    {
        Epm_nEng = EpmSpd_Seg2Spd (EpmCrS_phiSeg, EpmCrS_tiSeg);
        Epm_nEngCurr = EpmSpd_Seg2Spd ((EpmCrS_phiSeg / 2), EpmCrS_tiSegCurr);


#if (EPM_VAR_SY == 1)
        if ( (EpmSeq_numInt == S_0) || (EpmSeq_numInt == S_1) )

#endif
        {
        /* Calculate the High resolution Engine speed based on the new segment time - EpmCrS_tiSegHiRes */
            Epm_nEngHiRes  = EpmSpd_Seg2SpdHiRes (EpmCrS_phiSegHiRes, EpmCrS_tiSegHiRes);
        }

#if(COMVERS_SC == 3)
        Epm_stSigNEng = COM_STSIG_OK;
#endif
    }
    #if (EPM_ATS_SY == 1)
    /* function overwrites Epm_nEng if ATS tester-demand is set. */
    /* Global element Epm_nEng_ATS (out of ATS package!) is not exprted via DAMOS  */
    ATS_SubsVal(&Epm_nEng, Epm_nEng_ATS);
    #endif
}


/**
 ***************************************************************************************************
 * 10ms process of speed calculation.
 *
 * The process returns 10ms engine speeds and zero values for all Epm_nEng variables if
 * CrS system loses the synchronization (low speed or signal timeout).
 *
 * \return Global variables Epm_stSpd, Epm_nEngLRes, Epm_nEngXXX10ms
 *         and zero for Epm_nEng, Epm_nEngLRes, Epm_nEngCurr
 ***************************************************************************************************
 */
void Epm_Spd_10ms_Proc(void)
{
    /************************************************* local variable definitions ***********/
    sint32              tiSeg           = 0L;       /* segment time for 10ms speed          */
    sint16              numValidTeeth   = 0;        /* number of valid teeth in the buffer  */
    sint16              ctCaSEdgeDiff   = 0;        /* camshaft edge difference             */
    uint8               stSigMode       = 0;        /* copy of EpmHCrS_stSigMode            */
__PRAGMA_USE__epm__10ms__RAM__x16__START
    static sint16      Epm_ctCaSEdge;               /* CaS edge counter in state HOLD       */
__PRAGMA_USE__epm__10ms__RAM__x16__END
    EpmHCaS_stBufCtr_t CaSBuf;                      /* CaS buffer access variable           */
    stSigMode = (uint8) EpmHCrS_stSigMode;          /* copy of HCrS state to get consistant value */
                                                    /* EpmHCrS_stSigMode is not a message */

/**************************************************************************************************/
/* State-machine: Epm_stSpd to control 10ms speed calculation */
/**************************************************************************************************/

    switch (Epm_stSpd)
    {
        /***--------------------------------------------------------------------------------------*/
        /*** engine speed is calculated via crankshaft signal*/
        /***--------------------------------------------------------------------------------------*/
        case EPM_SPD_CRS:
        {
            /*----------------------------------------------*/
            /* static actions inside this state:*/
            /*----------------------------------------------*/
            /*----------------------------------------------------------------------------*/
            /* conditions to leave this state, entry actions for next state:  */
            /*----------------------------------------------------------------------------*/
            if (!CRS_OK_cond(stSigMode))
            {
                Epm_tiSpd2Zero = 0;       /* reset the counter for HOLD */
                if( EpmHCaS_PrepBuf( (enum EpmHCaS_numCaS_t)EpmCaS_numPriCamShft, &CaSBuf ))  /* prepare buffer access */
                {
                    Epm_ctCaSEdge = EpmHCaS_GetCtEdge( &CaSBuf ); /* get current CaS edge counter*/
                }
                Epm_stSpd = EPM_SPD_HOLD;    /* transition to HOLD */
            }
            #if (CRS_BACKUP_SY > 0)
            else if (CRS_BACKUP_cond(Epm_stOpMode, EpmBCr_stPos))
            {
                Epm_stSpd = EPM_SPD_BACKUP;  /* transition to BACKUP */
            }
            #endif
            else
            {
                Epm_stSpd = EPM_SPD_CRS;     /* keep old state */
            }
            break;
        }
        /***--------------------------------------------------------------------------------------*/
        /*** engine speed is held to last calculated value, waiting for engine */
        /*** standstill of speed from CaS signal */
        /***--------------------------------------------------------------------------------------*/
        case EPM_SPD_HOLD:
        {
            /*----------------------------------------------*/
            /* static actions inside this state:*/
            /*----------------------------------------------*/
            Epm_tiSpd2Zero ++;                       /* increment timeout timer */
            if (Epm_tiSpd2Zero > Epm_tiSpd2Zero_C)
            {
               Epm_tiSpd2Zero = Epm_tiSpd2Zero_C; /* limit the counter */
            }
            /*check CaS edge counter: */
            if (EpmHCaS_PrepBuf( (enum EpmHCaS_numCaS_t)EpmCaS_numPriCamShft, &CaSBuf ) != FALSE)  /* prepare CaS buffer access */
            {
            /* MISRA RULE 37 VIOLATION: the edge counter can not be negative */
                ctCaSEdgeDiff = (EpmHCaS_GetCtEdge( &CaSBuf ) - Epm_ctCaSEdge) &EPMHCAS_EDGECNT_MAX;
            }
            else  /* any problem with the buffer? : set the edge difference to zero */
            {
                ctCaSEdgeDiff = 0;
            }
            /*----------------------------------------------------------------------------*/
            /* conditions to leave this state, entry actions for next state:  */
            /*----------------------------------------------------------------------------*/
            if (CRS_OK_cond(stSigMode))
            {
                Epm_stSpd = EPM_SPD_CRS;     /* transition to CRS */
            }
            #if (CRS_BACKUP_SY > 0)
            else if (CRS_BACKUP_cond(Epm_stOpMode, EpmBCr_stPos))
            {
                Epm_stSpd = EPM_SPD_BACKUP;  /* transition to BACKUP */
            }
            #endif
            else if (CAS_SPD_OK_cond(ctCaSEdgeDiff, EpmCaS_nEng, EpmCaS_stNEng))
            {
                Epm_stSpd = EPM_SPD_CAS;     /* transition to CAS */
            }
            else if (HOLD_TO_ZERO_cond(Epm_tiSpd2Zero, Epm_nEng, EpmRRS_stEngStop))
            /* check if counter has reached calibrated value */
            {
                Epm_stSpd = EPM_SPD_ZERO;    /* transition to ZERO */
            }
            else
            {
                Epm_stSpd = EPM_SPD_HOLD;    /* stay in this state */
            }
            break;
        }
        /***--------------------------------------------------------------------------------------*/
        /*** engine speed is set to 0 rpm. This also is the init state */
        /***--------------------------------------------------------------------------------------*/
        case EPM_SPD_ZERO:
        {
            /*----------------------------------------------*/
            /** static actions inside this state:*/
            /*----------------------------------------------*/
            /*check CaS edge counter: */
            if (EpmHCaS_PrepBuf( (enum EpmHCaS_numCaS_t)EpmCaS_numPriCamShft, &CaSBuf ) != FALSE)  /* prepare CaS buffer access */
            {
            /* MISRA RULE 37 VIOLATION: the edge counter can not be negative */
                ctCaSEdgeDiff = (EpmHCaS_GetCtEdge( &CaSBuf ) - Epm_ctCaSEdge) &EPMHCAS_EDGECNT_MAX;
            }
            else  /* any problem with the buffer? : set the edge difference to zero */
            {
                ctCaSEdgeDiff = 0;
            }
            /*----------------------------------------------------------------------------*/
            /* conditions to leave this state, entry actions for next state:  */
            /*----------------------------------------------------------------------------*/
            if (CRS_OK_cond(stSigMode))               /* check if CrS is available */
            {
                Epm_stSpd = EPM_SPD_CRS;
            }
            else if (CAS_SPD_OK_cond(ctCaSEdgeDiff, EpmCaS_nEng, EpmCaS_stNEng)) /* check CAS */
            {
                Epm_stSpd = EPM_SPD_CAS;
            }
            #if (CRS_BACKUP_SY > 0)
            else if (CRS_BACKUP_cond(Epm_stOpMode, EpmBCr_stPos))          /* test if backup is active */
            {
                Epm_stSpd = EPM_SPD_BACKUP;
            }
            #endif
            else                                 /* stay in this state */
            {
                 Epm_stSpd = EPM_SPD_ZERO;
            }
            break;
        }
        /***--------------------------------------------------------------------------------------*/
        /*** engine speed is calculated via one full camshaft signal revolution */
        /***--------------------------------------------------------------------------------------*/
        case EPM_SPD_CAS:
        {
            /*----------------------------------------------*/
            /** static actions inside this state:*/
            /*----------------------------------------------*/
            /*----------------------------------------------------------------------------*/
            /* conditions to leave this state, entry actions for next state:  */
            /*----------------------------------------------------------------------------*/
            if (CRS_OK_cond(stSigMode))          /* test if CrS is available again */
            {
                Epm_stSpd = EPM_SPD_CRS;
            }
            #if (CRS_BACKUP_SY > 0)
            else if(CRS_BACKUP_cond(Epm_stOpMode, EpmBCr_stPos))           /* test if backup mode is active */
            {
                Epm_stSpd = EPM_SPD_BACKUP;
            }
            #endif
            else if (NO_CAS_SPD_cond(EpmCaS_stNEng))          /* test if CaS speed is not available */
            {
                Epm_tiSpd2Zero = 0;                         /* reset the counter for HOLD */
                if( EpmHCaS_PrepBuf( (enum EpmHCaS_numCaS_t)EpmCaS_numPriCamShft, &CaSBuf ))  /* prepare buffer access */
                {
                    Epm_ctCaSEdge = EpmHCaS_GetCtEdge( &CaSBuf ); /* get current CaS edge counter*/
                }
                Epm_stSpd = EPM_SPD_HOLD;
            }
            else
            {                               /* stay in this state */
                Epm_stSpd = EPM_SPD_CAS;
            }
            break;
        }
        #if (CRS_BACKUP_SY > 0)
        /***--------------------------------------------------------------------------------------*/
        /*** engine speed is calculated via camshaft edges in backup CrS mode */
        /***--------------------------------------------------------------------------------------*/
        case EPM_SPD_BACKUP:
        {
            /*----------------------------------------------*/
            /** static actions inside this state:*/
            /*----------------------------------------------*/
            /*----------------------------------------------------------------------------*/
            /* conditions to leave this state, entry actions for next state:  */
            /*----------------------------------------------------------------------------*/
            if (CRS_OK_cond(stSigMode))
            {
                Epm_stSpd = EPM_SPD_CRS;
            }
            else if (NO_CRS_BACKUP_cond(Epm_stOpMode))
            {
                Epm_tiSpd2Zero = 0;             /* entry action: reset the counter for HOLD */
                if( EpmHCaS_PrepBuf( (enum EpmHCaS_numCaS_t)EpmCaS_numPriCamShft, &CaSBuf ))  /* prepare buffer access */
                {
                    Epm_ctCaSEdge = EpmHCaS_GetCtEdge( &CaSBuf ); /* get current CaS edge counter*/
                }
                Epm_stSpd = EPM_SPD_HOLD;
            }
            else                            /* stay in this state */
            {
                Epm_stSpd = EPM_SPD_BACKUP;
            }
            break;
        }
        #endif
        /***--------------------------------------------------------------------------------------*/
        /*** default action: keep old state and previous speed */
        /***--------------------------------------------------------------------------------------*/
        default:             /* default, no engine speed calculation */
            break;
    } /* end of state-machine, switch case */


/**************************************************************************************************/
/* Set basic synchro engine speed to ZERO or CAS or to BACKUP speed if state was reached in 10ms  */
/* it will also be used by following 10ms speeds as fall back value                               */
/**************************************************************************************************/
    if (Epm_stSpd == EPM_SPD_ZERO)
    {
        Epm_nEng        = 0;
        Epm_nEngCurr    = 0;
        Epm_nEngHiRes   = 0;
    }
    else if (Epm_stSpd == EPM_SPD_CAS)
    {
        Epm_nEng        = EpmCaS_nEng;
        Epm_nEngCurr    = EpmCaS_nEng;
        /* Epm_nEngHiRes   = EpmCaS_nEng * (0.5/0.125) */
        Epm_nEngHiRes   = (sint32)SrvB_Mul32(EpmCaS_nEng, 4);
    }
#if (CRS_BACKUP_SY > 0)
    else if (Epm_stSpd == EPM_SPD_BACKUP)
    {
        Epm_nEng        = EpmBCr_nEng;
        Epm_nEngCurr    = EpmBCr_nEng;
        /* Epm_nEngHiRes   = EpmBCr_nEng * (0.5/0.125) */
        Epm_nEngHiRes   = (sint32)SrvB_Mul32(EpmBCr_nEng ,4);
    }
#endif
    else /* EPM_SPD_CRS, EPM_SPD_HOLD */
    {
        /* do nothing in this case */
    }

#if(COMVERS_SC == 3)
    Epm_stSigNEng = EpmSpd_CalcStSigNEng(Epm_stSpd);
#endif

/**************************************************************************************************/
/* Limit engine speed to EPM_NMAX (10000 rpm) */
/**************************************************************************************************/
    if (Epm_nEng > EPM_NMAX)
    {
        Epm_nEngCurr = EPM_NMAX;
        Epm_nEng     = EPM_NMAX;
        Epm_nEngHiRes   = (sint32)SrvB_Mul32(EPM_NMAX,8);
#if(COMVERS_SC == 3)
        Epm_stSigNEng = COM_STSIG_ERRVAL;
#endif
    }

/**************************************************************************************************/
/* Calculation of current 10ms engine speeds for special applications like start stop             */
/* This is done by using direct access to the CrS buffer and HWE                                  */
/**************************************************************************************************/


    /*********************************************************************************************/
    /* Get number of valid teeth for this 10ms from buffer. If this value is still too small     */
    /* during engine start some of the following engine speeds cannot be calculated              */
    /* Copy numValidTeeth to Epm_numValidTeeth_mp to measurement point                           */
    /*********************************************************************************************/
    numValidTeeth = EpmHCrS_GetNumValidTooth();
    #if (EPM_MEASURE_SY >0)
    Epm_numValidTeeth_mp = numValidTeeth;
    #endif

    /*********************************************************************************************/
    /* Calculate Epm_nEngInc10ms: 1-tooth engine speed                                           */
    /* Calculate Epm_stSigNEngInc10ms: according signal status of Epm_nEngInc10ms                */
    /*********************************************************************************************/
#if(COMVERS_SC == 3)
    Epm_stSigNEngInc10ms = EpmSpd_CalcSigQl(Epm_stSigNEng);
#endif
    if ( numValidTeeth > (EPM_ONETOOTH+EPM_ADDTOOTH) ) /* if more than one element in the buffer   */
        /* and additionally +2 for buffer consistency */
    {
        if (EpmCrS_tiSegCalc (stSigMode, EPM_ONETOOTH, &tiSeg))  /* calculate time of EPM_ONETOOTH */
        {
            #if (EPM_MEASURE_SY >0)
            Epm_tiSegONETOOTH_mp = tiSeg;         /* copy to measurement point   */
            #endif
            /* calculate the speed based on this one-tooth time without gap     */
            Epm_nEngInc10ms = EpmSpd_Seg2Spd (ANGLEONETOOTH, tiSeg);
#if(COMVERS_SC == 3)
            Epm_stSigNEngInc10ms = COM_STSIG_OK;
#endif
        }
        else /* no segment time was available: */
        {
            Epm_nEngInc10ms = Epm_nEng;
        }
    }
    else if ((Epm_stSpd == EPM_SPD_ZERO) || (Epm_stSpd == EPM_SPD_CAS) || (Epm_stSpd == EPM_SPD_BACKUP))
    {
        /* if Epm_stSpd is EPM_MODE_BACKUP, EPM_SPD_CAS or in EPM_SPD_ZERO Epm_nEngInc10ms can't */
        /* be calculated out of the incrementbuffer, Epm_nEng is used for this calculation  */
        Epm_nEngInc10ms = Epm_nEng;
    }
    else if ((Epm_stSpd == EPM_SPD_CRS) && ((stSigMode == WAITGAP)||
    #if (EPM_KEEPDGISYNC_SC == 1)
                                            (stSigMode == KEEPDGISYNC) || (stSigMode == VERIFYGAP) ||
    #endif
                                             (stSigMode == GAPFOUND)))
    {
        /* If 10ms is interrupted by SyncIni, the state may still be CRS but buffer is not available. */
        /* In this case use Epm_nEng speed value as preparation to EPM_SPD_HOLD  */
        /* if Epm_nEngTooth10ms cannot be calculated out of the buffer because of not enough teeth*/
        /* and during start, the buffer has <2 teeth and state WAITGAP or GAPFOUND */
        Epm_nEngInc10ms = Epm_nEng;
    }
    else /* Epm_stSpd ==  EPM_SPD_HOLD remaining or EPM_SPD_CRS but not WAITGAP or GAPFOUND */
    {
        /* do nothing in this case to keep former engine speed */
#if(COMVERS_SC == 3)
        Epm_stSigNEngInc10ms = COM_STSIG_MDLVAL;
#endif
    }


    /****************************************************************************************************/
    /* Calculate Epm_nEngTooth10ms: EPM_SIXTEETH =  six-teeth engine speed including CrS gap handling   */
    /* Calculate Epm_stSigNEngTooth10ms: according signal status of Epm_nEngTooth10ms                   */
    /****************************************************************************************************/
#if(COMVERS_SC == 3)
    Epm_stSigNEngTooth10ms = EpmSpd_CalcSigQl(Epm_stSigNEng);
#endif
    if ( numValidTeeth > (EPM_SIXTEETH+EPM_ADDTOOTH) ) /* Minimum EPM_SIXTEETH+1 elements are in the buffer */
                                                       /* additionally +2 for buffer  consistency */
    {
        if (EpmCrS_tiSegCalc (stSigMode, EPM_SIXTEETH, &tiSeg))  /* calculate segment time of EPM_SIXTEETH */
        {
            #if (EPM_MEASURE_SY >0)
            Epm_tiSegNTEETH_mp = tiSeg;         /* copy to measurement point */
            #endif
            /* calculate engine speed with help of tiSeg */
            Epm_nEngTooth10ms = EpmSpd_Seg2Spd (ANGLENTOOTH, tiSeg);
#if(COMVERS_SC == 3)
            Epm_stSigNEngTooth10ms = COM_STSIG_OK;
#endif
        }
        else /* if no segment time was availale: */
        {
            Epm_nEngTooth10ms = Epm_nEngInc10ms;
#if(COMVERS_SC == 3)
            Epm_stSigNEngTooth10ms = EpmSpd_CalcSigQl(Epm_stSigNEngInc10ms);
#endif
        }
    }
    else if ((Epm_stSpd == EPM_SPD_ZERO) || (Epm_stSpd == EPM_SPD_CAS) || (Epm_stSpd == EPM_SPD_BACKUP))
    /* if EPM_SPD_ZERO or EPM_SPD_CAS or EPM_SPD_BACKUP,use Epm_nEng as a fallback value.  */
    {
        Epm_nEngTooth10ms = Epm_nEng;
    }
    else if ((Epm_stSpd == EPM_SPD_CRS) && ((stSigMode == WAITGAP)||
    #if (EPM_KEEPDGISYNC_SC == 1)
                                            (stSigMode == KEEPDGISYNC) || (stSigMode == VERIFYGAP) ||
    #endif
                                            (stSigMode == GAPFOUND)))
    {
        /* if Epm_nEngTooth10ms cant be calculated out of the buffer because of not enough teeth*/
        /* and during start, the buffer has <6 teeth and state WAITGAP or GAPFOUND */
        Epm_nEngTooth10ms = Epm_nEng;
    }
    else /* Epm_stSpd ==  EPM_SPD_HOLD remaining or EPM_SPD_CRS but not WAITGAP or GAPFOUND */
    {
        /* do nothing in this case to keep former engine speed */
#if(COMVERS_SC == 3)
        Epm_stSigNEngTooth10ms = COM_STSIG_MDLVAL;
#endif
    }

    /**********************************************************************************************/
    /* Calculate Epm_nEng10ms: engine speed via full cylinder segment                             */
    /* Calculate Epm_stSigNEng10ms: according signal status of Epm_nEng10ms                       */
    /**********************************************************************************************/
#if(COMVERS_SC == 3)
    Epm_stSigNEng10ms = EpmSpd_CalcSigQl(Epm_stSigNEng);
#endif
    if (numValidTeeth > (EpmCrS_numIncPerSeg+EPM_ADDTOOTH)) /* if there is one cylinder segment in the buffer */
                                                           /*  additionally +2 for buffer consistency */
    {
        if (EpmCrS_tiSegCalc (stSigMode, EpmCrS_numIncPerSeg, &tiSeg)) /* calculate the segment time */
        {
            #if (EPM_MEASURE_SY >0)
            Epm_tiSegPARTSEG_mp = tiSeg;             /* copy to measurement point */
            #endif
            /* calculate engine speed with help of tiSeg */
            Epm_nEng10ms = EpmSpd_Seg2Spd (EpmCrS_phiSeg, tiSeg);
#if(COMVERS_SC == 3)
            Epm_stSigNEng10ms = COM_STSIG_OK;
#endif
        }
        else /* if no segment time was available: */
        {
            Epm_nEng10ms = Epm_nEngTooth10ms;
#if(COMVERS_SC == 3)
            Epm_stSigNEng10ms = EpmSpd_CalcSigQl(Epm_stSigNEngTooth10ms);
#endif
        }
    }
    else if ((Epm_stSpd == EPM_SPD_ZERO) || (Epm_stSpd == EPM_SPD_CAS) || (Epm_stSpd == EPM_SPD_BACKUP))
    {
        /* if Epm_stSpd is EPM_SPD_BACKUP, EPM_SPD_CAS or in EPM_SPD_ZERO, Epm_nEng10ms can't */
        /* be calculated out of the increment buffer, instead Epm_nEng is used as backup value */
        Epm_nEng10ms = Epm_nEng;
    }
    else if ((Epm_stSpd == EPM_SPD_CRS) && ((stSigMode == WAITGAP)||
    #if (EPM_KEEPDGISYNC_SC == 1)
                                            (stSigMode == KEEPDGISYNC) || (stSigMode == VERIFYGAP) ||
    #endif
                                            (stSigMode == GAPFOUND)))
    {
        /* Epm_nEng10ms could not be calculated out of the buffer because of not enough teeth:
        if during start the buffer is not filled with enough teeth but state WAITGAP or GAPFOUND,
        use Epm_nEng as backup value until enough teeth are available. */
        Epm_nEng10ms = Epm_nEng;
    }
    else /* Epm_stSpd ==  EPM_SPD_HOLD remaining or EPM_SPD_CRS but not WAITGAP or GAPFOUND */
    {
        /* keep old speed value */
#if(COMVERS_SC == 3)
        Epm_stSigNEng10ms = COM_STSIG_MDLVAL;
#endif
    }

    /**********************************************************************************************/
    /* Calculate Epm_nEngHEM10ms: engine speed via full cylinder segment in the half engine mode  */
    /* Calculate Epm_stSigNEngHEM10ms: according signal status of Epm_nEngHEM10ms                 */
    /**********************************************************************************************/
#if(HEM_SY > 0)
    Epm_nEngHEM10ms = Epm_nEng10ms;/*use Epm_nEng10ms except HEM engine speed is requested and can be calculated */
#if(COMVERS_SC == 3)
    Epm_stSigNEngHEM10ms = Epm_stSigNEng10ms;
#endif
    if(GET_IgnSys_bHEMIA)
    {   /* if the half engine mode is active, the engine speed must be averaged over two segments */
        if (numValidTeeth > ((EpmCrS_numIncPerSeg*2)+EPM_ADDTOOTH)) /* segment length will be doubled */
        {
            if (EpmCrS_tiSegCalc (stSigMode, EpmCrS_numIncPerSeg*2, &tiSeg)) /* segment time for doubled length */
            {
                /* calculate engine speed with help of tiSeg */
                Epm_nEngHEM10ms = EpmSpd_Seg2Spd (EpmCrS_phiSeg*2, tiSeg);
#if(COMVERS_SC == 3)
                Epm_stSigNEngHEM10ms = COM_STSIG_OK;
#endif
            }
        }
    }

#endif

    /******************************************************************************************************/
    /* Calculate Epm_nEngLRes: use Epm_nEng at higher speed as it is more accurate. */
    /******************************************************************************************************/
    if (Epm_nEng < EPM_NENG10MSMAX)         /* 2550 rpm */
    {
        /* resolution is 40 revolutions/bit use Epm_nEng10ms at low engine speed */
        Epm_nEngLRes         = SrvB_Div8 (Epm_nEng10ms, (ENG_N_RES_REV * ENG_N_L_RES));
    }
    else
    {
        /* resolution is 40 revolutions/bit use Epm_nEng at higher engine speed  */
        Epm_nEngLRes         = SrvB_Div8 (Epm_nEng, (ENG_N_RES_REV * ENG_N_L_RES));
    }
    #if (EPM_ATS_SY == 1)
    /* function modifies Epm_nEng if tester-demand is set */
    ATS_SubsVal(&Epm_nEng, Epm_nEng_ATS);
    #endif
} /* end of Epm_Spd_10ms_Proc */


#if ((EPM_SPD_CALC_SY >= 2) && (CRSSENSTYP_SY == 1))
/*
 *************************************************************************************************
 * Optional 10ms process for low/negative engine speed calculation:
 * calculation of Epm_nEngLowSpd: 1-tooth, low speed down to 0.5rpm,  0.5rpm res
 * Also negative speed if engine rotating backwards.  Plausible values for -900rpm to 900rpm
 * Range is limited to +/- 900rpm. The calulation stopps at 900 rpm.
 *
 *
 * For DGI systems only
 *************************************************************************************************
*/
void Epm_Spd_LowSpd_Proc( void )
{
    static uint8 first_activation = TRUE;

    if ( Epm_nEng < NLOWSPDMAX)
    {
        if(first_activation == FALSE)
        {
            if(EpmHCrS_GetCurrBufCont(&Epm_tiFallLowSpd, &Epm_tiFallLowSpdPrev, &Epm_ctIncLowSpd, &Epm_ctIncLowSpdPrev, &Epm_stRotLowSpd))
            {
                bool   stNewInc = FALSE;
                if (Epm_ctIncLowSpd != Epm_ctIncLowSpdOld)
                {
                    uint32 tiCalcPeriodLowSpd;
                    /* Periode time since last calculation  */
                    Epm_tiCalcPeriodLowSpdOld  = Epm_tiCalcPeriodLowSpd;
                    tiCalcPeriodLowSpd = (Epm_tiFallLowSpd - Epm_tiFallLowSpdOld)  & EPMHCRS_SIGBUF_TIMAX;
                    Epm_tiCalcPeriodLowSpd = EpmHwe_CnvModuleClockTicks2US(tiCalcPeriodLowSpd);
                    /* with a new edge, reset timeout  */
                    Epm_tiTimeoutLowSpd = 0;
                    stNewInc = TRUE;
                }

                if (stNewInc && (Epm_ctIncLowSpdPrev != EPMHCRS_POS_UNDEF))     /* if a new and valid edge was detected */
                {
                    /* Segment time corresponding to Epm_phiDiffLowSpd */
                    uint32 tiSegLowSpd     = (Epm_tiFallLowSpd - Epm_tiFallLowSpdPrev) & EPMHCRS_SIGBUF_TIMAX;
                    Epm_tiSegLowSpd        = EpmHwe_CnvModuleClockTicks2US(tiSegLowSpd);

                    if ( ((Epm_stRotLowSpd == EPMHCRS_ROT_FWD) && (Epm_stRotLowSpdOld == EPMHCRS_ROT_FWD))  ||   /* has rotation direction realy changed */
                         ((Epm_stRotLowSpd == EPMHCRS_ROT_RVS) && (Epm_stRotLowSpdOld == EPMHCRS_ROT_RVS))    )  /* or was it a single ambigous state ?  */
                    {
                        if(Epm_stRotLowSpd == EPMHCRS_ROT_RVS)
                        {
                            Epm_ctIncDiff = -(((2*EPMHCRS_NUMINC) - (Epm_ctIncLowSpdOld-Epm_ctIncLowSpdPrevOld)) % (2*EPMHCRS_NUMINC));
                        }
                        else
                        {
                            Epm_ctIncDiff =  (((2*EPMHCRS_NUMINC) + (Epm_ctIncLowSpd-Epm_ctIncLowSpdPrev)) % (2*EPMHCRS_NUMINC));
                            // check, if there is any phase resynchronisation
                            if (Epm_ctIncDiff > EpmHCrS_numIncGap_Var)
                            {
                                // resynchonisation can in general not occurr dirctly after gap and not at reverse rotation
                                Epm_ctIncDiff = 1;
                            }
                        }
                        Epm_phiDiffLowSpd = EpmSrv_CnvInc2Ag(Epm_ctIncDiff);   /* ctInc -> degCrS (in ANGLE_RES_FL)  */

                        Epm_nEngLowSpd = EpmSpd_Seg2Spd(Epm_phiDiffLowSpd, Epm_tiSegLowSpd);
                        Epm_nEngLowSpdXP = EpmSpd_ExtraPol(0, Epm_nEngLowSpd, Epm_tiCalcPeriodLowSpd, EPM_EXTRPOL_UPDATE, EPM_PSEUDO_EXTRAPOLATION, 0);
                        Epm_stLowSpdXP   = EPM_HOLD_LAST_PERIOD_e; /* reset state with new increment */

                        /* Calculate float engine speed and gradient: */
                        Epm_dnEngLowSpdFl   = EpmSpd_Gradient();        /* Gradient in float, rpm/s */
                        Epm_dnEngLowSpd     = (sint16) (Epm_dnEngLowSpdFl * 2); /* measure in 0.5 rpm/s per bit.. */
                    }
                    else /* direction change (FWD_REV or REV FWD) happened:  */
                    {
                        Epm_nEngLowSpd = -(Epm_nEngLowSpd/2);  /* at the same edge the absolut value of speed should be halve of the previous value after change of direction */
                        Epm_nEngLowSpdXP = EpmSpd_ExtraPol(0, Epm_nEngLowSpd, Epm_tiCalcPeriodLowSpd, EPM_EXTRPOL_UPDATE, EPM_PSEUDO_EXTRAPOLATION, 0);
                        Epm_stLowSpdXP = EPM_DIR_CHANGE_e;

                        /* save old engine speed for next gradient calculation */
                        Epm_nEngOldFl = Epm_nEngReal1ms;
                        Epm_nEngReal1ms = (real32)Epm_nEngLowSpd;
                    }


                    /*************************************************************************************/
                    /* Calculate the predicted engine speed in: Strt_tiDurEngmt [ms] time from this 1ms  */
                    /* For test purposes also Epm_tiPredict_C [ms] or current period time may be used */
                    /*************************************************************************************/
                    if (Epm_tiPredict_C == 1) /* special case 1: use last period time for testing purpose */
                    {
                        Epm_nEngLowSpdPredict = EpmSpd_ExtraPol(Epm_tiCalcPeriodLowSpd, 0, 0, EPM_EXTRPOL_NOUPDATE, EPM_LINEAR_EXTRAPOLATION, 3);
                    }
                    else
                    {
                        if (Epm_tiPredict_C > 1) /* special case 2: use calibrated prediciton time: */
                        {
                            Epm_nEngLowSpdPredict = EpmSpd_ExtraPol(Epm_tiPredict_C, 0, 0, EPM_EXTRPOL_NOUPDATE, EPM_LINEAR_EXTRAPOLATION, 3);
                        }
                        else
                        {
                            #if ((EPM_SPD_CALC_SY == 3) && (CRSSENSTYP_SY == 1))
                            Epm_nEngLowSpdPredict = EpmSpd_ExtraPol(Strt_tiDurEngmt*1000, 0, 0, EPM_EXTRPOL_NOUPDATE, EPM_LINEAR_EXTRAPOLATION, 3);
                            #endif
                        }
                    }
                }
                else /* no new CrS tooth since last call: start timeout */
                {
                    if(Epm_ctIncLowSpdPrev == EPMHCRS_POS_UNDEF)
                    {
                        Epm_nEngLowSpd = Epm_nEngInc10ms;                      /* use standard speed instead */
                        Epm_nEngLowSpdXP = Epm_nEngInc10ms;
                    }
                    else
                    {
                        uint32 temp_tiTimOut = Epm_tiTimeoutLowSpd + dT_us;

                        if(temp_tiTimOut < TI2SUS)
                        {
                            Epm_tiTimeoutLowSpd  =  temp_tiTimOut;   /* increment timeout by dT */
                            Epm_nEngLowSpdXP = EpmSpd_ExtraPol(Epm_tiTimeoutLowSpd, 0, 0, EPM_EXTRPOL_NOUPDATE, EPM_PSEUDO_EXTRAPOLATION, 0);  /* timeout and extrapolation calculations */
                        }
                        else
                        {
                            Epm_nEngLowSpd = 0;
                            Epm_nEngLowSpdXP = 0;
                        }
                        /*************************************************************************************/
                        /* Calculate the predicted engine speed in: Strt_tiDurEngmt [ms] time from this 1ms  */
                        /* For test purposes also Epm_tiPredict_C [ms] or current period time may be used */
                        /*************************************************************************************/
                        if (Epm_tiPredict_C == 1) /* special case 1: use last period time for testing purpose */
                        {
                            Epm_nEngLowSpdPredict = EpmSpd_ExtraPol(Epm_tiCalcPeriodLowSpd+Epm_tiTimeoutLowSpd, 0, 0, EPM_EXTRPOL_NOUPDATE, EPM_LINEAR_EXTRAPOLATION, 3);
                        }
                        else
                        {
                            if (Epm_tiPredict_C > 1) /* special case 2: use calibrated prediciton time: */
                            {
                                Epm_nEngLowSpdPredict = EpmSpd_ExtraPol(Epm_tiPredict_C+Epm_tiTimeoutLowSpd, 0, 0, EPM_EXTRPOL_NOUPDATE, EPM_LINEAR_EXTRAPOLATION, 3);
                            }
                            else
                            {
                            #if ((EPM_SPD_CALC_SY == 3) && (CRSSENSTYP_SY == 1))
                                Epm_nEngLowSpdPredict = EpmSpd_ExtraPol(Strt_tiDurEngmt*1000 + Epm_tiTimeoutLowSpd, 0, 0, EPM_EXTRPOL_NOUPDATE, EPM_LINEAR_EXTRAPOLATION, 3);
                            #endif
                            }
                        }
                    }
                } /* else, no new tooth */
                Epm_tiFallLowSpdOld     = Epm_tiFallLowSpd;
                Epm_ctIncLowSpdOld      = Epm_ctIncLowSpd;
                Epm_ctIncLowSpdPrevOld  = Epm_ctIncLowSpdPrev;
                Epm_stRotLowSpdOld      = Epm_stRotLowSpd;
            }
            else  /* buffer contents is NOT valid */
            {
                    Epm_nEngLowSpd = Epm_nEngInc10ms;                      /* use standard speed instead */
                    Epm_nEngLowSpdXP = Epm_nEngInc10ms;
                    first_activation = TRUE;
            }
        }
        else /* first_activation = true */
        {
            uint32 i;
            Epm_tiTimeoutLowSpd     = 0;
            Epm_tiCalcPeriodLowSpd  = 0;
            Epm_tiFallLowSpdOld     = Epm_tiFallLowSpd;
            Epm_ctIncLowSpdOld      = Epm_ctIncLowSpd;
            Epm_ctIncLowSpdPrevOld  = Epm_ctIncLowSpdPrev;
            Epm_stRotLowSpdOld      = Epm_stRotLowSpd;

            first_activation = !EpmHCrS_GetCurrBufCont(&Epm_tiFallLowSpd, &Epm_tiFallLowSpdPrev, &Epm_ctIncLowSpd, &Epm_ctIncLowSpdPrev, &Epm_stRotLowSpd);
            Epm_nEngLowSpd   = Epm_nEngInc10ms;
            Epm_nEngLowSpdXP = Epm_nEngInc10ms;
            Epm_stLowSpdXP = EPM_HOLD_LAST_PERIOD_e;
            for(i=0; (i<EPM_NUMEXTRAPOLMAXELEM); i++)
            {
                Epm_SpdExtrplX[i] = 200000*((EPM_NUMEXTRAPOLMAXELEM-1)-i);
                Epm_SpdExtrplY[i] = Epm_nEngInc10ms;
            }
        }
    } /* endif Epm_nEngInc10ms < NLOWSPDMAX rpm */
    else /* engine speed too high for low speed calculation or extrapolation: */
    {
        first_activation = TRUE;
    }
}
#endif



/**
 ***************************************************************************************************
 * OBDSrv process of speed calculation.
 *
 * The process returns Epm_nEngRaw for OBD-Scantool
 *
 * RAWINC: total tooth count w/o gap teeth e.g.:  58 = 60 - ((3 - 1) * 1)
 *
 * \return Global variable Epm_nEngRaw
 ***************************************************************************************************
 */
void Epm_Spd_OBDSrv_Proc_200ms(void)
{
    sint32        tiSegRaw   = 0;             /* segment time for given angle           */
    uint32        tiStampTmp = 0;             /* time stamp                             */
    static uint32 tiStampOld;                 /* old time stamp                         */

    if (Epm_stSpd == EPM_SPD_CRS)             /* if CrS available                       */
    {
        Epm_nEngRaw = Epm_nEng;               /* use basic engine speed                 */
    }
    else                                      /* EPM_SPD_HOLD, _BACKUP, _CAS, _ZERO     */
    {
        if (EpmHCrS_GetBufSegOBD(RAWINC, &tiSegRaw, &tiStampTmp) != EPMHCRS_ERROR)
        {
        /* read time from buffer for one crank-shaft rev w/o gap-> gap is not considered */
            if (tiStampTmp != tiStampOld)
            {
                /* new time stamp is not same as old and therefore valid                */
                /* calculate Epm_nEngRaw in the same range and quantisation as Epm_nEng */
                /* but as raw speed without rounding                                    */
                /* MISRA RULE 18 VIOLATION: constant is calculated by a macro           */
                Epm_nEngRaw = SrvB_Div16((RAWAG * EPM_FACSPD), tiSegRaw);
                tiStampOld  = tiStampTmp;     /* store time stamp for validity check    */
            }
            else                               /* no new timestamp->engine standtill     */
            {
                Epm_nEngRaw = 0;
            }
            #if (EPM_MEASURE_SY >0)
            Epm_tiSegRaw_mp = tiSegRaw;       /* copy to measure point                  */
            #endif
        }
        else
        {
            /* Epm_nEngRaw is ZERO, if the buffer is not available (not enough elements)*/
            Epm_nEngRaw = 0;                  /* buffer is not available                */
        }                                     /* end if read buffer                      */
    }                                         /* end if Epm_stSpd                        */
} /* end of Epm_Spd_OBDSrv_Proc_200ms */


/**************************************************************************************************/
/* Methods of Epm_stSpd state machine: state transition conditions:                               */
/**************************************************************************************************/
/*                                                                                                */
/**************************************************************************************************/
/*  CRS_OK_cond: CrS signal is ok if gap was found or if debouncing finished and no error entry   */
/**************************************************************************************************/
LOCAL_INLINE bool CRS_OK_cond (uint8 stSigMode)
{
    if( (stSigMode == GAPFOUND) ||
    #if (EPM_KEEPDGISYNC_SC == 1)
        (stSigMode == KEEPDGISYNC) || (stSigMode == VERIFYGAP) ||
    #endif
        ((stSigMode == WAITGAP) && DSM_GetDscPermission (FId_EpmCrSErr)) )
    {
        return (TRUE);
    }
    else
    {
        return (FALSE);
    }
}

/**************************************************************************************************/
/* HOLD_TO_ZERO_cond: calibratable hold time has passed or engine stop was detected in EpmRRS */
/**************************************************************************************************/
LOCAL_INLINE bool HOLD_TO_ZERO_cond (uint16 tiSpd2Zero,sint16 nEng, uint8 stEngStop)
{
    sint16 nDiagHldThd; /* local variable for selecting calibration*/
    #if (EPM_VAR_SY == 1)
    nDiagHldThd = Epm_nSpd2Zero_C;
    #else
    nDiagHldThd = EpmCrS_nDiagOff_C;
    #endif
    if ( (tiSpd2Zero >= Epm_tiSpd2Zero_C) || (stEngStop  &&  (nEng  < nDiagHldThd)))
    {
        return (TRUE);
    }
    else
    {
        return(FALSE);
    }
}

#if (CRS_BACKUP_SY > 0)
/**************************************************************************************************/
/*  CRS_BACKUP_cond: an active backup mode was detected */
/**************************************************************************************************/
LOCAL_INLINE bool CRS_BACKUP_cond (uint8 stOpMode, uint8 stPos)
{

    if ((stOpMode == EPM_MODE_BACKUP_CRS) && (stPos == EPMBCR_STPOS_POSFOUND))
    {
       return (TRUE);
    }
    else
    {
        return(FALSE);
    }
}
#endif

#if (CRS_BACKUP_SY > 0)
/**************************************************************************************************/
/*  NO_CRS_BACKUP_cond: inverse of CRS_BACKUP_cond() */
/**************************************************************************************************/
LOCAL_INLINE bool NO_CRS_BACKUP_cond (uint8 stOpMode)
{
    if (stOpMode != EPM_MODE_BACKUP_CRS)
    {
        return (TRUE);
    }
    else
    {
        return (FALSE);
    }
}
#endif

/**************************************************************************************************/
/*  CAS_SPD_OK_cond:  condition is TRUE if     */
/*                    - no error on CaS &&     */
/*                    - two CaS revolutions and engine speed from EpmCS_Seg without problems */
/*                    - and higher threshold to hav an accurate and current speed value */
/**************************************************************************************************/
LOCAL_INLINE bool CAS_SPD_OK_cond (sint16 ctCaSEdgeDiff, sint16 CaS_nEng, uint8 stNEng)
{
    sint16 nDiagThd; /* local variable for selecting calibration*/
    bool stPerms;
    stPerms = FALSE;

#if (CAS_I1_SY > 0)
    if (EpmCaS_numPriCamShft == CAS_I1)
    {
    stPerms = DSM_GetDscPermission(FId_EpmCaSErrCaSI1); /* no error on CaSI1 */
    }
#endif
#if (CAS_O1_SY > 0)
    if (EpmCaS_numPriCamShft == CAS_O1)
    {
    stPerms = DSM_GetDscPermission(FId_EpmCaSErrCaSO1); /* no error on CaSO1, system w/o CaSI1*/
    }
    #endif

#if (CAS_I2_SY > 0)
    if (EpmCaS_numPriCamShft == CAS_I2)
    {
        stPerms = DSM_GetDscPermission(FId_EpmCaSErrCaSI2); /* no error on CaSI2 */
    }
#endif

#if (CAS_O2_SY > 0)
    if (EpmCaS_numPriCamShft == CAS_O2)
    {
        stPerms = DSM_GetDscPermission(FId_EpmCaSErrCaSO2); /* no error on CaSO2 */
    }
#endif
    #if (EPM_VAR_SY == 1)
    nDiagThd = EpmCrS_nDiagFrz_C;
    #else
    nDiagThd = EpmCrS_nDiagOff_C;
    #endif

    if (stPerms &&
       (ctCaSEdgeDiff >= (EpmCaS_numSegSerLst[EpmCaS_numPriCamShft] + 2))  /* one full CaS revolution finished */
        &&
       (CaS_nEng >= nDiagThd) &&                                /* CaS speed higher threshold */
       (SrvB_GetBit(stNEng, EPMCAS_STNENGVALID_POS)) )       /* (EpmCaS_stNEng == 128) */
    {
        return (TRUE);
    }
    else
    {
        return (FALSE);
    }
}

/**************************************************************************************************/
/* NO_CAS_SPD_cond: return from CaS speed to EPM_SPD_HOLD because */
/*                  there is no CAS speed AND no CrS speed  AND no BACKUP speed available */
/**************************************************************************************************/
LOCAL_INLINE bool NO_CAS_SPD_cond (uint8 stNEng)
{
    if (!(SrvB_GetBit(stNEng, EPMCAS_STNENGVALID_POS)))
    /* (EpmCaS_stNEng != 128)   plausibility error on CaS speed clculation in EpmCaS_Seg */
    {
        return (TRUE);
    }
    else
    {
        return (FALSE);
    }
}


/*
 *************************************************************************************************
 * engine speed out of segment time, angle of segment length.
 *
 * parameters: phiSeg   : variable segment angle in [degCrS], 1/45.511111 (1/ANGLE_RES) resolution
 *             tiSeg    : variable segment time in [us], 200ns resolution
 *
 * resolution is 0.5 rpm/bit
 * round to nearest 0.25 rpm/bit (+ for forward, - for reverse running engine)
 *
 * Conversion of nEng from [CrS/us] to rpm [360deg/min] with resolution 0,5rpm:
 * EPM_FAC_SPD          : 7324 = result (rounded) of all used constants for speed calculation:
 * which are ===>
 * - 1/ANGLE_RES_FL      : 1/45,511111 = 2*720deg/2^16 = 0.022 (+/-720deg in sint16)
 * - phiSeg [degCrS]        : with 1/ANGLE_RESFL (1/45.511111)= 0.02197deg resolution
 * - tiSeg [us]         : with 0.2 us per increment (200ns) GT0 resolution
 *                        us->s , s->min : 1*10^6 * 60 = 60 000 000
 * 360deg in ANGLE_RES_FL  : EPM_PHIMAX / 2 => (720/2) * 45.511111 = 16384
 * nEng res of 0.5 rpm   : NENGRESFAC  = 2
 *
 * ==> 7324 = NENGRESFAC * ((1000000 * 60) / ((EPM_PHIMAX / 2) * ANGLE_RES_FL))
 * EPM_FAC_SPD     = 7324(,21875) = 2*(1000000 * 60 ) / 16384)
 * EPM_FACSPD_RND  = 8 : round up factor to use full 16 bit resolution
 * EPM_OFFSSPD_RND = 4 :
 *
 * phiSeg >= 0 (positive Speed):
 *
 *              phiSeg * (7324 * 8)
 *              -------------------  + 4
 *                      tiSeg
 *  nEng =    ----------------------------
 *                      8
 *
 * phiSeg < 0 (negative Speed):
 *
 *              phiSeg * (7324 * 8)
 *              -------------------  - 4
 *                      tiSeg
 *  nEng =    ----------------------------
 *                      8
 ***************************************************************************************************
*/
static sint16 EpmSpd_Seg2Spd (sint16 phiSeg, sint32 tiSeg)
{
    sint32 nEng;                            /* local engine speed  */

    if(tiSeg > 0)
    {
        if (phiSeg >= 0L)                       /* engine running forwards: */
        {
            nEng = (((((sint32)phiSeg * (EPM_FACSPD*EPM_FACSPD_RND)) / tiSeg) + EPM_OFFSSPD_RND) / EPM_FACSPD_RND);
        }
        else                                    /* engine running backwards: */
        {
            nEng = (((((sint32)phiSeg * (EPM_FACSPD*EPM_FACSPD_RND)) / tiSeg) - EPM_OFFSSPD_RND) / EPM_FACSPD_RND);
        }

        if (nEng > EPM_NMAX)    /* limit engine speed to maximum EPM_NMAX */
        {
            nEng = EPM_NMAX;
        }
        else
        {
            if (nEng < -EPM_NMAX)
            {
                nEng = -EPM_NMAX;
            }
        }
    }
    else
    {
        nEng = 0;
    }
    return ((sint16)nEng);
}

/*
 *************************************************************************************************
 * engine speed out of segment time, angle of segment length.
 *
 * parameters: phiSeg   : variable segment angle in [degCrS], 1/45.511111*16 (1/(ANGLE_RES*16)) resolution = 1/728.177776
 *             tiSeg    : variable segment time in [us], 50ns resolution
 *
 * resolution is 0.125 rpm/bit
 * round to nearest 0.0625 rpm/bit (+ for forward, - for reverse running engine)
 *
 * Conversion of nEng from [CrS/us] to rpm [360deg/min] with resolution 0.125rpm:
 * EPM_FAC_SPD          : 36621 = result (rounded) of all used constants for speed calculation:
 * which are ===>
 * - 1/ANGLE_RES_FL     : 1/728.177776 = (2*360deg)/((2^16)*16) = 0.00137329 (+/-720deg in sint16)
 * - phiSeg [degCrS]    : with 1/(ANGLE_RESFL * 16) = (1/(45.511111*16))= 0.00137329 deg resolution
 * - tiSeg [us]         : with 50ns per increment (50ns) GT0 resolution
 *                        us->s , s->min : 1*10^6 * 60 = 60 000 000
 * 360deg in ANGLE_RES_FL  : EPM_PHIMAX / 2 => (720/2) * 45.511111 * 16 = 262143.99936 = 262144(rounded)
 * nEng res of 0.125 rpm   : NENGRESFAC  = 8
 *
 * ==> 7324 = NENGRESFAC * ((1000000 * 60) / ((EPM_PHIMAX / 2) * ANGLE_RES_FL))
 * EPM_FAC_SPD     = 8*(1000000 * 60 * 20) / 262144) = 36621.09375 = 36621 (rounded)
 * EPM_FACSPD_RND  = 8 : round up factor to use full 16 bit resolution
 * EPM_OFFSSPD_RND = 1 :
 *
 * phiSeg >= 0 (positive Speed):
 *
 *              phiSeg * (36621 * 8)
 *              -------------------  + 1
 *                      tiSeg
 *  nEng =    ----------------------------
 *                      8
 *
 * phiSeg < 0 (negative Speed):
 *
 *              phiSeg * (36621 * 8)
 *              -------------------  - 1
 *                      tiSeg
 *  nEng =    ----------------------------
 *                      8
 ***************************************************************************************************
*/
static sint32 EpmSpd_Seg2SpdHiRes (sint32 phiSeg, sint32 tiSeg)
{
    /* local variable definitions: */
    sint32 nEng;                            /* local engine speed  */

    if (phiSeg >= 0L)                       /* engine running forwards: */
    {
        nEng = SrvB_Div32((SrvB_MulDiv32((sint32)phiSeg,36621 * 8, tiSeg) + 1), 8);
    }
    else                                   /* engine running backwards: */
    {
        nEng = SrvB_Div32((SrvB_MulDiv32((sint32)phiSeg,36621 * 8, tiSeg) - 1), 8);
    }

    /* limit engine speed to maximum EPM_NMAX */
    if (nEng > (EPM_NMAX*8))
    {
        nEng = (EPM_NMAX*8);
    }
    else if (nEng < -(EPM_NMAX*8))
    {
        nEng = -(EPM_NMAX*8);
    }
    else
    {
        /* do nothing if speed inside range */
    }
    return (nEng);
}

#if ((EPM_SPD_CALC_SY == 3) && (CRSSENSTYP_SY == 1))
/*
 ***************************************************************************************************
 * This function calculates high resolution engine speed at specified absolute angle and over
 * specified amount of teeth.
 * parameters: phiStart  : absolute angle at which calculation will be done
 *             numInc    : amount of teeth used for engine speed calculation
 *             nEngHiRes : pointer of high resolution engine speed (return value)
 *
 * retval    : TRUE      : nEngHiRes is valid
 *             FALSE     : nEngHiRes is invalid
 *
 *             !!! This function needs special EpmHCrS_SigBuf 4.1.x and EpmSrv modules and can
 *                only be activated with EPM_SPD_CALC_SY == 3 inside a special EPM package.
 ***************************************************************************************************
*/
bool EpmSpd_GetNEng(sint16 phiStart, uint16 numInc, sint32* nEngHiRes)
{
    /* nEngHiRes resolution is 0,03125 rpm/bit. to convert to 0,5 rpm/bit -> nEngHiRes / 16 */
    sint32 tiSegment = 0;
    uint8 incStartAbs;  /* increment from which the engine speed will be calculated */
    bool retval;

    incStartAbs = EpmSrv_CnvAgAbs2IncLo(phiStart);
    /* convert the start angle to to the tooth counter related to the start of the angle clock */


    if(EpmHCrS_GetBufPerDAbs(&tiSegment, numInc, incStartAbs)) /* get segment time (50ns/bit) from buffer */
    {
        /* nEng = SrvB_Div16((sint32)EpmSrv_CnvInc2Ag(numInc), tiSegment); */
        if (tiSegment != 0)   /* avoid division by zero */
        {
            *nEngHiRes  = (sint32) (32 * (((real32)numInc * (EPM_INCAGFAC * (real32)FACNSRPM)) / ((real32) tiSegment)));
            retval = TRUE;
        }
        else
        {
            retval = FALSE;
        }
    }
    else
    {
        retval = FALSE;
    }
    return (retval);
}
#endif

#if ((EPM_SPD_CALC_SY >= 2) && (CRSSENSTYP_SY == 1))
/********************************************************************************
 * local subroutine:
 * calculate low speed gradient
********************************************************************************/
static real32 EpmSpd_Gradient(void)
{
    real32 dnEngFl = 0.0F; /* float gradient [rpm/ms] */
    real32 nEngDiffFl;     /* float engine speed difference for gradient */
    real32 tiAvrgFl;       /* tiSeg difference */

    /* Float speed calculation for gradient and speed prediction: */
    if (Epm_tiSegLowSpd > 0) /* avoid division by zero */
    {
        Epm_nEngOldFl = Epm_nEngReal1ms;    /* update <old> engine speed for next difference */
        Epm_nEngReal1ms  = ((((real32)Epm_ctIncDiff * EPM_INCAGFAC) * FACUSRPM_FL) / ((real32)Epm_tiSegLowSpd));
    }

    /* Float speed-difference calculation */
    nEngDiffFl = (Epm_nEngReal1ms - Epm_nEngOldFl);
    Epm_nEngDiffFl = nEngDiffFl; /* copy to message. Direct message usage will lead to swb problems ...*/

    /* Average segment time of last two segment times in float: */
    tiAvrgFl = ((real32)(Epm_tiCalcPeriodLowSpd + Epm_tiCalcPeriodLowSpdOld) / 2.0F); /* average time, float */
    #if (EPM_MEASURE_SY > 0)
    Epm_tiSegAvrgLowSpd_mp = (sint32) tiAvrgFl; /* cast to 1us/bit in _mp */
    #endif
    /* Low speed gradient [rpm/ms] calculation for prediction into x[ms] future: */
    if (tiAvrgFl > 0.0F) /* avoid division by 0 */
    {
        dnEngFl = (nEngDiffFl / tiAvrgFl) * FACUSS_FL;  /* dn[rpm] / dT[us -> s] */
        /* dnEngFl2 = (nEngDiffFl / tiAvrgFl) * FACUSS_FL;*/
    }
    return dnEngFl;
}
#endif

#if ((EPM_SPD_CALC_SY >= 2) && (CRSSENSTYP_SY == 1))
/*
 ************************************************************************
 *  - if last tooth period time is reached and no direction change
 *  => extrapolate low engine speed
 *  - set Epm_nEngLowSpdXP  = 0 if max timeout reached
 ************************************************************************
*/
static sint16 EpmSpd_ExtraPol(sint32 dx, sint16 y, sint32 x, uint8 update, uint8 extrp_type, uint8 extrp_wide)
{
    sint16 nEngLowSpdXP = 0;
    uint8 stLowSpdXP = EPM_SET_TO_ZERO_e;
    sint32 idx;
    uint32 temp_X;

    if (update == EPM_EXTRPOL_UPDATE)
    {
        temp_X = Epm_SpdExtrplX[EPM_NUMEXTRAPOLMAXELEM-2] - Epm_SpdExtrplX[EPM_NUMEXTRAPOLMAXELEM-1];
        for (idx = EPM_NUMEXTRAPOLMAXELEM-1; idx>0; idx--)
        {
            Epm_SpdExtrplY[idx] = Epm_SpdExtrplY[idx-1];
            Epm_SpdExtrplX[idx] = Epm_SpdExtrplX[idx-1] - temp_X;
        }
        Epm_SpdExtrplY[0] = y;
        Epm_SpdExtrplX[0] = Epm_SpdExtrplX[1] + x;
    }

    if (dx < TI2SUS)
    {
        if(extrp_type == EPM_PSEUDO_EXTRAPOLATION)
        {
            sint16 temp_Speed = Epm_SpdExtrplY[0];
            sint32 temp_dTi = Epm_SpdExtrplX[0] - Epm_SpdExtrplX[1];
            if(dx > temp_dTi)
            {
                if  ( (Epm_ctIncLowSpd == ONEBEFGAP1) || (Epm_ctIncLowSpd == ONEBEFGAP2) )  /* is position 1 before gap: */
                {
                    if(dx > (EPMHCRS_NUMINCGAP*temp_dTi))
                    {
                        temp_Speed = EpmSpd_Seg2Spd(EpmSrv_CnvInc2Ag(EPMHCRS_NUMINCGAP), dx);  /* extrapolated speed  */
                    }
                }
                else /* not at gap, then extrapolate */
                {
                    temp_Speed  = EpmSpd_Seg2Spd(EpmSrv_CnvInc2Ag(1), dx);  /* extrapolated speed  */
                    stLowSpdXP = EPM_EXTRAPOLATE_e;
                }
            }
            if(temp_Speed == Epm_SpdExtrplY[0])
            {
                stLowSpdXP = EPM_HOLD_LAST_PERIOD_e;
                nEngLowSpdXP = temp_Speed;
            }
            else
            {
                stLowSpdXP = EPM_EXTRAPOLATE_e;
                nEngLowSpdXP = (Epm_stRotLowSpd == EPMHCRS_ROT_RVS) ? -temp_Speed : temp_Speed;
            }
        }
        else
        {
            real32 sumY     = (real32)Epm_SpdExtrplY[extrp_wide-1];
            real32 sumX     = (real32)Epm_SpdExtrplX[extrp_wide-1];
            real32 sumXSqr  = sumX * sumX;
            real32 sumYX    = sumX * sumY;
            real32 sumXCub  = sumX * sumXSqr;
            real32 sumXQuad = sumXSqr * sumXSqr;
            real32 sumYXSqr = sumXSqr * sumY;
            real32 Coeff_A0;
            real32 Coeff_A1;

            for(idx = (extrp_wide-2); idx >= 0; idx--)
            {
                real32 TempX = (real32)Epm_SpdExtrplX[idx];
                real32 TempY = (real32)Epm_SpdExtrplY[idx];

                sumY += TempY;
                sumX += TempX;
                sumYX += TempY * TempX;
                TempX *= TempX;
                sumXSqr += TempX;
                sumYXSqr += TempY * TempX;
                sumXCub += TempX * Epm_SpdExtrplX[idx];
                TempX *= TempX;
                sumXQuad += TempX;
            }

            if(extrp_type == EPM_LINEAR_EXTRAPOLATION)
            {
                Coeff_A0 = (extrp_wide*sumXSqr - sumX*sumX);
                if(Coeff_A0 != 0.0f)
                {
                    Coeff_A1 = (extrp_wide*sumYX - sumX*sumY) / Coeff_A0;
                    Coeff_A0 = (sumXSqr*sumY - sumX*sumYX) / Coeff_A0;
                    nEngLowSpdXP = (sint16)((real32)(Epm_SpdExtrplX[0] + (dx < TI200MS ? dx : TI200MS)) * Coeff_A1 + Coeff_A0 + 0.5f);
                    stLowSpdXP = EPM_EXTRAPOLATE_e;
                }
            }
        }
    }
    Epm_stLowSpdXP = stLowSpdXP;
    return nEngLowSpdXP;
}
#endif


#if(COMVERS_SC == 3)
/*
 ***************************************************************************************************
 * Calculation of the signal quality by the usage of the fall back signal quality
 ***************************************************************************************************
 */
static uint8 EpmSpd_CalcSigQl(uint8 stSigQlFallBck)
{
    uint8 stSigQl;

    if (stSigQlFallBck == COM_STSIG_OK)
    {
        stSigQl = COM_STSIG_MDLVAL; /* Fall-back-signal is OK -> set signal quality to modelled value */
    }
    else
    {
        stSigQl = stSigQlFallBck; /* Fall-back-signal is NOT OK -> set signal quality to it's value */
    }
    return stSigQl;
}
#endif

#if(COMVERS_SC == 3)
/*
 ***************************************************************************************************
 * Calculation of the signal quality of Epm_nEng
 ***************************************************************************************************
 */
static uint8 EpmSpd_CalcStSigNEng(uint8 stSpd)
{
    uint8 stSigNEng;

    switch (stSpd)
    {
    case EPM_SPD_CRS:
        stSigNEng = COM_STSIG_OK;
        break;
    case EPM_SPD_HOLD:
        stSigNEng = COM_STSIG_MDLVAL;
        break;
    case EPM_SPD_ZERO:
        stSigNEng = COM_STSIG_OK;
        break;
    case EPM_SPD_CAS:
        stSigNEng = COM_STSIG_MDLVAL;
        break;
    case EPM_SPD_BACKUP:
        stSigNEng = COM_STSIG_MDLVAL;
        break;
    default:
        stSigNEng = COM_STSIG_MDLVAL;
        break;
    }
    return (stSigNEng);
}
#endif
