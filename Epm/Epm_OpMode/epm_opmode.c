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

/**
 ***************************************************************************************************
 * \moduledescription
 * EPM opmode
 *
 * \scope INTERN
 ***************************************************************************************************
 */

/**
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 **/
#include "common.h"
/* IGNORE RULE 5220: Header e_intface.h from ETAS does not agree with BOSCH Stylegiude */
#include "epm_opmode_inf.h"

/**
 * Defines
 ***************************************************************************************************
 **/
#ifndef CMBTYP_SY
    #error >>>> 'CMBTYP_SY' not defined!
#endif
#ifndef CMBTYP_DS
    #error >>>> 'CMBTYP_DS' not defined!
#endif
#ifndef CMBTYP_GS
    #error >>>> 'CMBTYP_GS' not defined!
#endif
#ifndef EPM_SYNCSLV_SY
    #error >>>> 'EPM_SYNCSLV_SY' not defined!
#endif
#ifndef EPM_TIMING_SY
    #error >>>> 'EPM_TIMING_SY' not defined!
#endif
#ifndef CRS_BACKUP_SY
    #error >>>> 'CRS_BACKUP_SY' not defined!
#endif
#ifndef CRS_BACKUP_CASTYP_SY
    #error >>>> 'CRS_BACKUP_CASTYP_SY' not defined!
#endif
#ifndef CRS_BACKUP_DYN_SY
    #error >>>> 'CRS_BACKUP_DYN_SY' not defined!
#endif
#ifndef CAS_BACKUP_SY
    #error >>>> 'CAS_BACKUP_SY' not defined!
#endif
#ifndef EPMRRS_SY
    #error >>>> 'EPMRRS_SY' not defined!
#endif
#ifndef CRSSENSTYP_SY
    #error >>>> 'CRSSENSTYP_SY' not defined!
#endif
#ifndef EPM_KEEPDGISYNC_SC
    #error >>>> 'EPM_KEEPDGISYNC_SC' not defined!
#endif
#ifndef CAS_DIAG_SY
    #error >>>> 'CAS_DIAG_SY' not defined!
#endif
#ifndef CASTYP_SY
    #error >>>> 'CASTYP_SY' not defined!
#endif

#ifndef EPM_N_RES_REV                       /* from global pavast.xml */
    #error >>>> 'EPM_N_RES_REV' not defined!
#endif
#ifndef EPMHCRS_NUMINC
    #error >>>> 'EPMHCRS_NUMINC' not defined!
#endif
#ifndef EPM_NUMCRSREVWCY                    /* from epm_ini_pavast.xml */
    #error >>>> 'EPM_NUMCRSREVWCY' not defined!
#endif
#ifndef EPMHCRS_NUMGAP
    #error >>>> 'EPMHCRS_NUMGAP' not defined!
#endif
#ifndef EPM_PHIMAXMSK                       /* from epm_ini_pavast.xml   */
    #error >>>> 'EPM_PHIMAXMSK' not defined!
#endif
#ifndef EPM_PHIMAX                          /* from global pavast.xml  */
    #error >>>> 'EPM_PHIMAX' not defined!
#endif
#ifndef CAS_I1_SY                           /* from global pavast.xml  */
    #error >>>> 'CAS_I1_SY' not defined!
#endif
#ifndef CAS_O1_SY                           /* from global pavast.xml  */
    #error >>>> 'CAS_O1_SY' not defined!
#endif
#ifndef CAS_I2_SY                           /* from global pavast.xml  */
    #error >>>> 'CAS_I2_SY' not defined!
#endif
#ifndef CAS_O2_SY                           /* from global pavast.xml  */
    #error >>>> 'CAS_O2_SY' not defined!
#endif
#ifndef EPM_MEASURE_SY                           /* from global pavast.xml  */
    #error >>>> 'EPM_MEASURE_SY' not defined!
#endif
#ifndef EPM_STRTWOCAMSFTSIGDETN_SC
    #error >>>> 'EPM_STRTWOCAMSFTSIGDETN_SC' not defined!
#endif
#ifndef EPM_INDCAMSFTCFG_SC
    #error >>>> 'EPM_INDCAMSFTCFG_SC' not defined!
#endif


/* The following local defines may be moved into epm_opmode_pavast system-constant section: */

/* number of increments for interrupt distance during start. Start Interrupt Distance Low Speed */
#define STRT_INTRPT_DST_LOW_N    3
/* number of increments for interrupt distance during start. Start Interrupt Distance High Speed */
#define STRT_INTRPT_DST_HIGH_N         15
/* angle of one crank-shaft tooth period: */
#define EPM_PHIINC          ((sint16)(EPM_PHIMAX / (EPMHCRS_NUMINC * EPM_NUMCRSREVWCY_SY)))
/* 3 Teeth interrupt distance in degCrS, if <400rpm increment speed, before sync and during engine start:*/
#define EPM_PHI_THREE_INC           (STRT_INTRPT_DST_LOW_N*EPM_PHIINC)
#define EPM_PHI_FIFTEEN_INC           (STRT_INTRPT_DST_HIGH_N*EPM_PHIINC)
#define EPM_PHI_NEXT_INT_REL_START  (sint16) (EPM_PHI_THREE_INC)
/* 90 interrupt distance in degCrS, if >400rpm increment speed, before sync */
#define EPM_PHI_NEXT_INT_REL        (sint16) (EPM_PHI_FIFTEEN_INC)
#define EPM_NUM_REV_VERIFY         4        /* = number of CrS revolutions in state EPM_MODE_VERIFY */
#define EPM_NMAX_NOGAPSYNC  (400 * EPM_N_RES_REV) /* max nEng for slave sync w/o CrS GAP (400 rpm)*/

/* defines for local sub-state Epm_stALECaSSync for sync via engine stop position without DGI: */
#define ALECASSYNC                 TRUE   /* sync via engine stop position. ALE sync via CaS state in EpmSyn */
#define ALENOSYNC                  FALSE  /* NO sync via stop position. Sync via CaS */

/* define for used bits 0 and 1 of EPM_STRTECUINIOFFMSK */
#define EPM_STRTECUINIOFFMSK   ((1 << EPM_STRTECUINI) + (1 << EPM_STRTECUOFF))

#if (EPM_TIMING_SY == 2)
#define EPM_SLAVE_CYLINDER      1         /* this cylinder is served by the slave, HESrv_stRmtInjVlv_CA */
#endif
/**
 ***************************************************************************************************
 * Macros
 ***************************************************************************************************
 **/
#define EPM_HALT_INTERRUPT(IntTyp)              (((IntTyp) & EPMHINT_HALT) != 0UL)
#define EPM_WAITGAP_INTERRUPT(IntTyp)              (((IntTyp) & EPMHINT_WAITGAP) != 0UL)
#define EPM_KEEPDGISYNC_INTERRUPT(IntTyp)          (((IntTyp) & EPMHINT_KEEPDGISYNC) != 0UL)
#define EPM_GAPFOUND_INTERRUPT(IntTyp)          (((IntTyp) & EPMHINT_GAPFOUND) != 0UL)
#define EPM_RESYNCUPPERLVL_INTERRUPT(IntTyp)      (((IntTyp) & EPMHINT_RESYNCUPPERLVL) != 0UL)
#define EPM_CAS_INTERRUPT(IntTyp)                  (((IntTyp) & EPMHINT_CAS) != 0UL)




/****************************************************************************************************
 * local variable definitions:
 * static variables, ENVRAM variable, some maybe moved into pavast file
**************************************************************************************************/
uint16          Epm_ctCrSRevVerify;                     /* counter of CrS revs in mode verify */
static boolean    Epm_StrtSigEval = TRUE;                    /* signal evaluation is started */
#if (EPM_STRTWOCAMSFTSIGDETN_SC == 1)
static sint16   Epm_cntrRevOfs;                         /* Offset counter for CrS revolutions */
static uint8    stOpModePrev;                           /* Previous value of Epm_stOpMode */
#endif
#if ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1))
__PRAGMA_USE__epm__nsync__InitRAM__x8__START
static bool     Epm_bVerifyStart    = FALSE;            /* local save bit for master slave systems */
static bool     Epm_bCanFrameLost   = FALSE;            /* local save bit for master slave systems */
__PRAGMA_USE__epm__nsync__InitRAM__x8__END
#endif
__PRAGMA_USE__epm__nsync__InitRAM__x8__START
/* indicates that SyncIni was done by re-sync-upper-level. Must be known for state ALE afterwards */
static bool    Epm_bReSyncUpLvl = FALSE;
#if ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1))
/* indication: Broken post drive */
static bool Epm_stBrknPostDrv = FALSE;
#endif
__PRAGMA_USE__epm__nsync__InitRAM__x8__END

/**
 ***************************************************************************************************
 * declaration of local functions or subroutines which are used inside the main state machine
 *
 * if any time in far future pavast/DAMOS geneates these declarations into _dat.h, this my be
 * obsolete...
 ***************************************************************************************************
 **/
static void Epm_CheckHaltIR(void);              /* reason for HALT: either CrS error or start of backup CrS */
#if (CRS_BACKUP_SY > 0)
static void Epm_CheckCaSPos(void);              /* check camshaft position when backupmode is activated */
#endif
static void Epm_CheckCtReSync(void);            /* check if mx number of resyncs is reached */
static void Epm_ProgrammRelInt(void);           /* programming of next interrupt position*/
static bool Epm_CheckCaSNoError(void);          /* check for any camshaft without error entry */
#if (EPM_STRTWOCAMSFTSIGDETN_SC == 1)
static void Epm_SyncLossCdn(void);              /* State machine transition detection and CrS revolution calculation */
#endif
#if (EPMRRS_SY == 2)                            /* RDEALE (DGI and DG) */
static inline bool Epm_CheckStopPosValid (sint16 *phi);   /* subroutine for stop position usage and angle */
#endif
#if (EPM_TIMING_SY == 2)
static uint8 Epm_ChkSlaveCyl( uint8 ctCyl );    /* check cylinder counter on slave ECU*/
void Epm_setHeSyncPos(uint8 status);            /* hook fuction for Epm_he */
#endif
static void Epm_UpdateCtCyl(void);       /* update Epm_ctCyl to new value, set next interrupt */

#if (CRS_BACKUP_SY > 0)
/**
 ***************************************************************************************************
 * This function switches Opmode to backup mode searches for a camshaft position and programs the next
 * Synchro interrupt
 ***************************************************************************************************
 **/
static void Epm_CheckCaSPos(void)
{
    /* change position of sync-IR to calibrated values for backup-mode */
    EpmSeq_Init(EPMSEQ_INITBCR);
    /* Enable CaS-interrupts CrS and sync interrupts must be ignored*/
    #if (CRS_BACKUP_CASTYP_SY == 3)
    /* interrupts on all CaS must be activated for halfmoon flywheel */
    EpmHInt_SetEnableInt((uint32) EPMHINT_CAS);
    #else
    EpmHInt_SetEnableInt(((uint32)EPMHINT_CAS_I1) << EpmCaS_numPriCamShft);
    #endif
    #if ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1))
    Epm_stPosDGI = FALSE;   /* no sync via stop position going into backup CrS mode */
    #endif
    /* switch to backup-mode without CrS signal */
    EpmHCrS_StrtBkupMode();
}
#endif
/**
 ***************************************************************************************************
 * Check what action has to be done at an EPM-HALT-Interrupt
 *
 * This function checks why an HALT-Interrupt was triggered.
 * Either:
 *  activation-request of backup-CrS -> start backup mode if possible or restart system impossible
 *  Epm_stReSyncReason_mp = EPM_RESYNC_START_BCR
 * or:
 *  error on CrS-signal -> restart system
 *  Epm_stReSyncReason_mp = EPM_RESYNC_CRS_ERR_OR_STOP
 *  CaS speed = 0, normal engine standstill: EPM_RESYNC_BCR_NO_CAS_SPEED
 *
 * Type: function
 *
 ***************************************************************************************************
 **/
static void Epm_CheckHaltIR(void)
{
    #if (CRS_BACKUP_SY > 0)
    sint32 tiPer;
    EpmBCr_Strt_Direct();           /* if necessary, prepare the direct start of backup mode  */
    if (EpmBCr_stTmrModeStarted)
    {
        EpmBCr_Ini();
        /* if engine is rotating and CaS speed is available and valid: */
        /* use EpmCaS_stNEng to get CaS speed validity (128= Bit 7 set) to avoid backup mode activation with */
        /* max speed MAXSINT16 or non plausible speed. */
        /* MISRA RULE 37 VIOLATION: constant defined in header and included in epm_prot.h  */
        if ( (EpmCaS_nEng != 0) && (SrvB_GetBit(EpmCaS_stNEng, EPMCAS_STNENGVALID_POS)) )
        {
            /* set first period-time for backup mode of crank-shaft-signal evaluation using EpmCaS_nEng: */
            /* CAUTION: do not change the code sequence to ensure the triggering of SyncIni  */
            tiPer = ((EPM_N_RES_REV * 60000000) / EPMHCRS_NUMINC) / EpmCaS_nEng;
            tiPer = (sint32)EpmHwe_CnvModuleClockUS2Ticks(tiPer);
            EpmHAgClk_Gen_SetTiPerBkupMode(tiPer);
            Epm_stReSyncReason_mp = EPM_RESYNC_START_BCR;
            Epm_CheckCaSPos();
            EpmSeq_SetIniSync();    /* activate SyncIni process to initialize everything else */
            Epm_stOpMode = EPM_MODE_WAIT;
        }
        else   /* CaS-engine-speed is 0 or invalid - engine stopped in backup mode, try normal ReStart */
        {
            EpmBCr_stTmrModeStarted = FALSE;    /* try to start in normal mode next time */
            Epm_ReStart();
            EpmSeq_SetIniSync();
            Epm_stReSyncReason_mp = EPM_RESYNC_BCR_NO_CAS_SPEED;
            Epm_stOpMode = EPM_MODE_WAIT;
        }
    }
    else   /* backup CrS is not (yet) active or sync was lost in backup CrS or simply  no CrS signal  */
    {
        /* No CrS signal -> */
        Epm_ReStart();              /* new start */
        EpmSeq_SetIniSync();        /* new sync */
        Epm_stReSyncReason_mp = EPM_RESYNC_CRS_ERR_OR_STOP; /* error or engine stall */
        Epm_stOpMode = EPM_MODE_WAIT;
    }
    #else /* (CRS_BACKUP_SY = 0), no more CrS signal -> normal engine standstill (or CrS error) */
    Epm_ReStart();                  /* new start */
    EpmSeq_SetIniSync();            /* new sync */
    Epm_stReSyncReason_mp = EPM_RESYNC_CRS_ERR_OR_STOP; /* error or engine stall */
    Epm_stOpMode = EPM_MODE_WAIT;
    #endif
}


/**
 ***************************************************************************************************
 * Checks if maximum number of re-sync was reached
 *
 * This function checks if the maximum number of re-synchronizations was reached:
 * - yes -> switch to state EPM_MODE_LOCKRESYNC
 * - yes and backup CrS active: -> switch to state EPM_MODE_WAIT
 *
 * - no -> increment counter and switch back to EPM_MODE_WAIT and try new synchronization
 *
 * Type: function
 *
 ***************************************************************************************************
 */
static void Epm_CheckCtReSync(void)
{
    if(Epm_ctReSync <= Epm_numReSync_C)
    {
        Epm_stOpMode = EPM_MODE_WAIT;

        /* Epm_numReSync_C is set to 255(MAXUINT8) EPM_MODE_LOCKRESYNC is never reached. */
        /* This is intended! */
        if (Epm_ctReSync < MAXUINT8)
        {
            Epm_ctReSync++;
        }
        else
        {
            /* do not increase Epm_ctReSync */
        }
    }
    else /* number of resyncs > Epm_numReSync_C (the resync counter requires one additional count to switch to EPM_MODE_LOCKRESYNC) */
    {
        #if (CRS_BACKUP_SY > 0)
        if (EpmBCr_stTmrModeStarted )  /* if backup CrS is already active */
        {
            /* Backup-CrS was started - don't switch to state EPM_MODE_LOCKRESYNC */
            Epm_ctReSync = 0;
        }
        else
        #endif
        {
		    if
		    #if (PTACTVN_SC==0)
            ( Strt_stStaActv > 0 ) /* engine is being started: */
			#elif (PTACTVN_SC==1)
            ( (Strt_stStaActvTyp & Epm_stStrtActvTyp)> 0 )
            #endif
            {
                /* switch into LOCKRESYNC only with active starter */
                Epm_stOpMode = EPM_MODE_LOCKRESYNC;
            }
            else /* not an engine start via starter: stall, stop, vehicle pulled */
            {
                /* sync lost but starter not active: maybe engine stall or stop */
                Epm_ctReSync = 0;
            }
        }
    }
}


/**
 ***************************************************************************************************
 * Checks if at least one of all available CaS signals has no error
 *
 *
 * optional parameter:
 *  numCaS:
 * - number of first CaS found without an error.
 *   This may be used for switch into backup w/o crankshaft with a working CaS instead of CAS_I1
 *
 *  return:
 * - TRUE  -> at least one CaS has no error
 * - FALSE -> all CaSs have an error ... backup mode is necessary
 *
 * Type: function
 *
 ***************************************************************************************************
 */
static bool Epm_CheckCaSNoError(void)
{
    bool  stCaSNoErr;
    /* check if at least one camshaft has no error  */
    if (
        (FALSE)
        #if (CAS_I1_SY==1)
            || (DSM_GetDscPermission(FId_EpmCaSErrCaSI1))
        #endif
        #if (CAS_O1_SY==1)
            || ( DSM_GetDscPermission(FId_EpmCaSErrCaSO1) )
        #endif
        #if (CAS_I2_SY==1)
            || ( DSM_GetDscPermission(FId_EpmCaSErrCaSI2) )
        #endif
        #if (CAS_O2_SY==1)
            || ( DSM_GetDscPermission(FId_EpmCaSErrCaSO2) )
        #endif
        )
    {
        stCaSNoErr = TRUE;
    }
    else
    {
        stCaSNoErr = FALSE;
    }
    #if (EPM_MEASURE_SY > 0)
    Epm_stCaSNoErr_mp = (uint8) stCaSNoErr;
    #endif
    return(stCaSNoErr);
}


/**
 ***************************************************************************************************
 * Programming relative interrupt depending on the engine-speed: EPM_TI_SHORTINT = 2500us
 * -> 400rpm (60-2 trigger wheel)
 * -> 666rpm (36-2 trigger wheel)
 * threshold for shortened interrupt distance before synchronization
 *
 * Type: function
 *
 ***************************************************************************************************
 */
static void Epm_ProgrammRelInt(void)
{
    sint32  tiInc;
    /* increment period time from CrS signal evaluation */
    tiInc = EpmHwe_CnvTimeClockTicks2US ( (uint32)EpmHCrS_tiIncPer );

    if( tiInc > (sint32) EPM_TI_SHORTINT ) /* threshold for shortened interrupt distance*/
    {
        /* MISRA RULE 3.1 VIOLATION: value 3 * 6 = 18 or 3 * 10 = 30 degCRS will fit into sint16 result type */
        EpmSeq_SetNxtIntRel( EpmSyn_phiInt, EPM_PHI_NEXT_INT_REL_START); /* three teeth in degCRS */
    }
    else
    {
        EpmSeq_SetNxtIntRel( EpmSyn_phiInt, EPM_PHI_NEXT_INT_REL );      /* fifteen teeth in degCRS  */
    }
}

#if (EPM_TIMING_SY == 2)
__PRAGMA_USE__CODE__epm__HighSpeed__START
/**
 ***************************************************************************************************
 * Correction of cylinder counter in Slave ECU
 *
 * The cylinder counter of a slave's ECU is incremented either in the static interrupt or at the
 * end of the CAN callback for the MnPost injection (OS_SchedMnPost_Task). It is possible that
 * a CAN frame is lost and the slave's cylinder counter is not updated. This function checks
 * if the current cylinder counter is plausible with the current interrupt angle. If not it is
 * corrected. This is important for the setting of the next IR position which depends on a correct
 * value of the cylinder counter.
 *
 * Type: function
 *
 ***************************************************************************************************
 */
static uint8 Epm_ChkSlaveCyl( uint8 ctCyl )
{
    sint16  phiExpectedPos;
    sint16  phiExpectedPosLastCyl;
    sint16  phiExpectedPosNextCyl;
    sint16  phiUpperLim;
    sint16  phiLowerLim;
    sint16  phiTol;
    sint16  phiInt;

    if( Epm_stMSid == CPU_SLAVE_ECU )
    {

        Epm_ctCylChkSlaveIn_mp = ctCyl;



        #if (CRS_BACKUP_SY > 0)
        if (Epm_stOpMode == EPM_MODE_BACKUP_CRS)
        {
            phiInt = EpmSeq_phiIntBCr_CA[0];
        }
        else
        {
            phiInt = EpmSeq_phiInt_CA[0];
        }
        #else
            phiInt = EpmSeq_phiInt_CA[0];
        #endif
        /* check the plausibility of the slave's current cylinder counter by calculating the
           expected static S_0 interrupt position and comparing it with the current position.
           This is necessary because the slave's cylinder counter is also incremented by a
           CAN callback. It is possible that one CAN frame is lost. */
        /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
        phiExpectedPos  = (Epm_phiCyl [ctCyl] - phiInt) & ((sint16)EPM_PHIMAXMSK);
        /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
        phiExpectedPosLastCyl = (Epm_phiCyl [EpmSrv_GetLstCyl(ctCyl)] - phiInt) & ((sint16)EPM_PHIMAXMSK);
        /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
        phiExpectedPosNextCyl = (Epm_phiCyl [EpmSrv_GetNxtCyl(ctCyl)] - phiInt) & ((sint16)EPM_PHIMAXMSK);

        /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
        phiTol = ((phiExpectedPosNextCyl - phiExpectedPos)& ((sint16)EPM_PHIMAXMSK))/2;
        /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
        phiUpperLim     = (phiExpectedPos + phiTol) & ((sint16)EPM_PHIMAXMSK);
        /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
        phiTol = ((phiExpectedPos - phiExpectedPosLastCyl)& ((sint16)EPM_PHIMAXMSK))/2;
        /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
        phiLowerLim     = (phiExpectedPosLastCyl + phiTol) & ((sint16)EPM_PHIMAXMSK);

        /* if the current static IR position is later than a half TDC distance from the expected
        position, it is assumed that at least one CAN callback has been missed  */
        while (!EpmSrv_IntervLOpen(phiLowerLim, EpmSyn_phiInt, phiUpperLim))
        {
            ctCyl = EpmSrv_GetNxtCyl( ctCyl );

            /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
            phiExpectedPos  = (Epm_phiCyl [ctCyl] - phiInt) & ((sint16)EPM_PHIMAXMSK);
            /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
            phiExpectedPosNextCyl = (Epm_phiCyl [EpmSrv_GetNxtCyl(ctCyl)] - phiInt) & ((sint16)EPM_PHIMAXMSK);
            phiLowerLim = phiUpperLim;
            /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
            phiTol = ((phiExpectedPosNextCyl - phiExpectedPos)& ((sint16)EPM_PHIMAXMSK))/2;
            /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
            phiUpperLim     = (phiExpectedPos + phiTol) & ((sint16)EPM_PHIMAXMSK);
            /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
        }
        Epm_ctCylChkSlaveOut_mp = ctCyl;
    }
    return( ctCyl );
}


void Epm_setHeSyncPos(uint8 status)           /* hook fuction for Epm_He */
{
    Epm_stSyncReady = status;
}
__PRAGMA_USE__CODE__epm__HighSpeed__END
#endif  /* (EPM_TIMING_SY == 2)  */

/**
 **************************************************************************************************
 * Epm_UpdateCtCyl(): increment Epm_ctCyl cylinder counter in synchro interrupt
 * This is done without need to check if current system is using  S0/S1 or only S0.
 *
 * In systems with both S0 and S1 interrupts: increment in old S0 just before updated to S1
 * If EpmSeq_numInt has old value (S0), this will be updated to S1 immediately afterwards
 * with call of EpmSeq_SetNxtInt(). Therefore Epm_ctCyl is really incremented in S1 interrupt.
 * The call of EpmSeq_SetNxtInt() must follow this code!
 *
 * In systems with only S0 interrupt: increment Epm_ctCyl in S0 as call of EpmSeq_SetNxtInt()
 * will not change S0. This avoids need to have special a case treatment for this.
 *
 * For slave system a special call is used
 *
 * type: function
 **************************************************************************************************
*/
static void Epm_UpdateCtCyl(void)
{
    /* Update next Cylinder */
    #if (EPM_TIMING_SY == 0)
    if( (EpmSeq_numInt == S_0)         ||
    (EpmSeq_numInt == S_0_FIRST)       ||
    (EpmSeq_numInt == S_0_FIRST_START)    )
    {
        Epm_ctCyl = EpmSrv_GetNxtCyl (Epm_ctCyl);
    }
    #endif

    #if (EPM_TIMING_SY == 2)
    if (Epm_stOpMode == EPM_MODE_BACKUP_CRS)
    {
        /* Handshake for Epm_SwtTdcIntSlave_Proc, synchro position detection with
        EpmBCr_CheckSyncPosReached(EpmSyn_phiInt) will not work there. Cause call
        EpmSeq_SetNxtInt call in BACKUP_CRS mode below. So handshake with hook routine */
        Epm_setHeSyncPos(EPMHE_SYNCREADY);
    }
    /* check and correction of the slave's cylinder counter */
    Epm_ctCyl = Epm_ChkSlaveCyl (Epm_ctCyl);
    #endif
}

/**
 ***************************************************************************************************
 * Synchronization state of EPM in Epm_stSync.
 *
 * The Synchronization state enables or disables the release of mainly the injection/ignition.
 * This subroutine builds the states for the message Epm_stSync.
 *
 * Type: subroutine
 *
 ***************************************************************************************************
 */
void Epm_SetSyncState( void )
{

    bool bNEng;
    bNEng = FALSE;

    /* MISRA RULE 33 VIOLATION: DSM-call has no side-effect */
    if( (Epm_stOpMode == EPM_MODE_WAIT)                                 ||  /* OpMode Wait */
        (Epm_stOpMode == EPM_MODE_LOCKRESYNC)                           ||  /* OpMode Locked re-sync */
        (EpmRRS_bEngSwOff)                                              ||  /* emergency engine switch off */
        ( (Epm_stOpMode == EPM_MODE_VERIFY)                        &&       /* VERIFY +          */
          (DSM_GetDscPermission( FId_EpmOpMode_InjLock ) == FALSE)    )    )/* CaS Offset fault */
    {
        /* no synchronization in case of a shifted CaS OR a reverse running engine OR lock OR no sync */
        Epm_stSync = EPM_NO_SYNC;
    }
    else
    {
        switch( EpmSyn_stCrSPos )
        {
            case EPMSYN_NO_SYNC  :
            case EPMSYN_CRS_SYNC :
            {
                /**********************************************************************************/
                /* Build states for message Epm_stSync: State EPM_NO_SYNC                         */
                /* This state comes true if engine has no synchronization or engine has found a   */
                /* gap but no phase.                                                               */
                /**********************************************************************************/
                Epm_stSync = EPM_NO_SYNC;
                break;
            }

            case EPMSYN_CAS_SYNC:
            {
                if (Epm_stOpMode == EPM_MODE_BACKUP_CRS)
                {
                    #if (CRS_BACKUP_SY >= 2) && (CRS_BACKUP_DYN_SY == 1)
                    /* dynamic correction during start with test injection */
                    if(EpmBCr_stEnaInj)
                    {
                        Epm_stSync = EPM_FULL_SYNC;
                    }
                    else
                    {
                        Epm_stSync = EPM_NO_SYNC;
                    }
                    #else
                    Epm_stSync = EPM_FULL_SYNC;
                    #endif
                }
                else
                {
                    /******************************************************************************/
                    /* Build states for message Epm_stSync: EPM_CAS_SYNC                          */
                    /* This state comes true if phase information is available before gap is found*/
                    /* and injection is not blocked during EPMSYN_CAS_SYNC.                       */
                    /******************************************************************************/
                    #if (EPM_STRTWOCAMSFTSIGDETN_SC == 1)
                    bNEng = (bool) (SrvB_GetBit(EpmCaS_stErrPlaus, 7) ? TRUE : (Epm_nEngVerify > Epm_nNoSyncVerify_C));
                    #else
                    bNEng = (bool) (Epm_nEngVerify > Epm_nNoSyncVerify_C);
                    #endif

                    if( (Epm_swtBlkInjCaSSync_C != 0)         ||
                        ( (bNEng)   &&
                          ( (Epm_stOpMode == EPM_MODE_VERIFY) || (Epm_stOpMode == EPM_MODE_VERIFY_EXT))))
                    {
                        Epm_stSync = EPM_NO_SYNC;
                    }
                    else
                    {
                        /* in case of state EPM_DIRSTALE_SYNC, Epm_stSync should not go back to EPM_CAS_SYNC */
                        if (Epm_stSync != EPM_DIRSTALE_SYNC)
                        {
                            Epm_stSync = EPM_CAS_SYNC;
                        }
                    }
                }
                #if (EPMRRS_SY == 2)
                if ( Epm_stOpMode == EPM_MODE_ALE )
                {
                    /******************************************************************************/
                    /* Build states for message Epm_stSync: EPM_ALE_SYNC                          */
                    /******************************************************************************/
                    #if (CRSSENSTYP_SY == 0)
                    /* for standard sensor */
                    Epm_stSync = EPM_ALE_SYNC;
                    #elif (CRSSENSTYP_SY == 1)
                    /* for DGI sensor  */
                    if (DSM_GetDscPermission(FId_EpmOpMode_ALELock))
                    {
                        if(Epm_stEngPos == TRACKING_ACTUAL_POS)
                        {
                            Epm_stSync = EPM_DIRSTALE_SYNC;
                        }
                        else /* (Epm_stEngPos == STORED_STOP_POS)*/
                        {
                            Epm_stSync = EPM_ALE_SYNC;
                        }
                    }
                    else
                    {
                        Epm_stSync = EPM_NO_SYNC;
                    }
                    #endif
                }
                #endif /* EPMRRS_SY == 2   */

                break;
            }

            case EPMSYN_FULL_SYNC:
            {
                /**********************************************************************************/
                /* Build states for message Epm_stSync: State EPM_FULL_SYNC                       */
                /* This state comes true if gap and phase is found or                             */
                /* backup mode camshaft is active if camshaft signal is faulty.                   */
                /**********************************************************************************/
                #if (EPM_STRTWOCAMSFTSIGDETN_SC == 1)
                bNEng = (bool) (SrvB_GetBit(EpmCaS_stErrPlaus, 7) ? TRUE : (Epm_nEngVerify > Epm_nNoSyncVerify_C));
                #else
                bNEng = (bool) (Epm_nEngVerify > Epm_nNoSyncVerify_C);
                #endif
                if( (bNEng) &&
                    ((Epm_stOpMode == EPM_MODE_VERIFY) || (Epm_stOpMode == EPM_MODE_VERIFY_EXT)) )
                {
                    Epm_stSync = EPM_NO_SYNC; /* with high engine speed: no sync for MODE_VERIFY */
                }
                #if ((CAS_BACKUP_SY == 1) || (CAS_BACKUP_SY > 2))
                else if (Epm_stOpMode == EPM_MODE_BACKUP_CAS)
                {
                    #if (EPM_TIMING_SY > 0) /* Highend systems always start test injections in S_1*/
                    if ((EpmSeq_numInt == S_1)              ||
                        (EpmSeq_numInt == S_1_FIRST)        ||
                        (EpmSeq_numInt == S_1_FIRST_START))
                    #endif
                    {
                        /* check result of CaS backup function */
                        if (SrvB_GetBit(Epm_stTestInj, TSTINJ_POS))
                        {
                            /* test-injection requested or synchronization found after test-inj */
                            Epm_stSync = EPM_FULL_SYNC;
                        }
                        else
                        {
                            /* test-injection request must be cleared */
                            Epm_stSync = EPM_NO_SYNC;
                        }
                    }
                }
                #endif
                else        /* all is fine: */
                {
                    Epm_stSync = EPM_FULL_SYNC;
                }
                break;
            }
            default:
            {
                break;
            }
        }
    }
}

/**
 **************************************************************************************************
 *
 * Re-Start of Epm System
 *
 * Type: FUNCTION
 *
 * Initialize all relevant data for Epm after crankshaft error.
 * This function will call in the Epm_OpMode at each lost of crankshaft signal
 *
 **************************************************************************************************
 */
void Epm_ReStart( void )
{

    enum EpmHCaS_numCaS_t ctCaS;


    /*------------------------------------------------------------------------*
    * Functions of other sub components for restart necessary
    *------------------------------------------------------------------------*/
    EpmHInt_Init();                  /* Initialization of interrupt system */
    EpmCrS_Plaus_Ini();              /* Initialization of of CrS signal evaluation */
    EpmSyn_ResetBackRot();           /* Reset back rotation state in EpmSyn */

    /*------------------------------------------------------------------------*
    * Initialize variables only of EPM component
    *------------------------------------------------------------------------*/
    EpmHCaS_ResetCtValidEdge(CASMAX);         /* Clear all valid angles of edges from camshaft(s) */


    for (ctCaS = (enum EpmHCaS_numCaS_t)0 ;ctCaS < NUMCASMAX ; ctCaS++ )
    {
        #if(EPM_INDCAMSFTCFG_SC > 0)
            /* set the camshaft edge(s) which should  be deteced */
            EpmHCaS_SetActEdge(ctCaS, EpmCaS_stActEdge_CA[ctCaS]);
        #else
            /* set the camshaft edge(s) which should  be deteced */
            EpmHCaS_SetActEdge(ctCaS, EpmCaS_stActEdge_C);  /* set the camshaft edge(s) which should  be deteced */
        #endif
    }

    EpmHCaS_SetTiGlitchFilter(EpmCaS_tiGlitchFilter_C); /* programm filtertime to FPC-TIM-regs */
    Epm_StrtSigEval = FALSE;
}


/**
 **************************************************************************************************
 *
 * Function to reset the Epm-system due to a specified error
 *
 **************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__HighSpeed__START
void Epm_ResetEpm(uint8 stErrTyp)
{
    Epm_stOpMode  = EPM_MODE_WAIT;          /* initialize operation mode  */
    Epm_ReStart();
    EpmSeq_SetIniSync();
    Epm_stReSyncReason_mp = stErrTyp;
}
__PRAGMA_USE__CODE__epm__HighSpeed__END


#if (EPMRRS_SY == 2)  /* RDEALE */
/***************************************************************************************************
*
*  FUNCTION: This is part of the main Epm_OpMode state machine
*            - For normal DG: just read EpmRRS_bEngStopAg == EPMRRS_AG_VLD and add debounce angles to stop position
*
*            - For DGI and RDEALE: test all conditions when to use stop position or not
*              It is not enough to read EpmRRS_bEngStopAg == EPMRRS_AG_VLD as for standard DG sensor.
*
*            The angle *phi will be set to correct engine position depending on ECU initialization
*
***************************************************************************************************/
static inline bool Epm_CheckStopPosValid (sint16 *phi)
{
    bool stStopPosVld = FALSE;

#if (CRSSENSTYP_SY == 0) /* DG sensor */
    if (EpmRRS_bEngStopAg == EPMRRS_AG_VLD)
    {
        /* add debounce offset angle to stop position to get engine start position, consider overflow: */
        *phi = ( (EpmRRS_phiEngStop + EpmCrS_phiIgnInc + Epm_phiIgrOfs_C) & (sint16) EPM_PHIMAXMSK );
        stStopPosVld = TRUE;
    }
    else
    {
        *phi = MAXSINT16; /* return MAXSINT16 if position is not valid */
    }
#endif

#if (CRSSENSTYP_SY == 1) /* DGI sensor */

    Epm_stALEDiag = FALSE;

    /* Calculate engie stop position in case ECU was off */
    if (Epm_stEngPos == TRACKING_ACTUAL_POS)
    {
        /* Read position directly from HWE if available (Eg: Start-stop, broken post drive) */
        /* In case of broken post drive, sync via DGI position only when wished explicitly by calibration: BIT2 */
        if (Epm_stBrknPostDrv && (!((bool)(Epm_swtOpModeStgy_C & EPM_SWT_STRTDIRMSK))))
        {
            Epm_stPosDGI = FALSE;  /* No Sync via DGI position if not calibrated in broken post drive */
        }
        if (Epm_stPosDGI && (EpmRRS_AgDetect_RdPosDGI(phi)) ) /* phi  = (EpmHCrS_ctIncEngPosStrt - Epm_phiGap2Zero_C) and overflow */
        {
            stStopPosVld = TRUE;
            Epm_stALEDiag = TRUE; /* Activate diagnosos in case of available angle for engine stop position */
        }
        else
        {
            Epm_stPosDGI = FALSE;  /* Sync with DGI position not possible */
        }
    }
    else /* (Epm_stEngPos == STORED_STOP_POS) */
    {
        /* In case ECU was off, sync via stored stop position only when wished explicitly by calibration : BIT1 */
        if (((bool)(Epm_swtOpModeStgy_C & EPM_SWT_STRTALEMSK))&& (EpmRRS_bEngStopAg == EPMRRS_AG_VLD))
        {
            /* Read position directly from HWE */
            EpmRRS_AgDetect_RdPosDGI(phi);
            stStopPosVld = TRUE;
        }
    }
    // if angle clock starts one tooth before gap the additional ticks at gap are ignored
    // (HW-Bug: Profile is taken into account first after second tooth)
    if (EpmHCrS_ctGapRef == EPMHCRS_ONEBEFGAP)
    {
        *phi = ((*phi+(sint16)EPMHCRS_NUM_MISSINGMICROTICK) & EPM_PHIMAXMSK);
    }

    /* Allow sync via DGI position only at low speed or at any speed with upper level re-sync
    with available engine stop position and it's activation */
    if (((Epm_nEng <= Epm_nALESyncMax_C) || (Epm_bReSyncUpLvl)) && stStopPosVld)
    {
        stStopPosVld = TRUE;
    }
    else
    {
        *phi = MAXSINT16; /* return MAXSINT16 if position is not valid */
        stStopPosVld = FALSE;
    }

    Epm_stCheckStopPosValid_mp = stStopPosVld;
#endif /* CRSSENSTYP_SY == 1 */

    return stStopPosVld;
}
#endif

/**
 ***************************************************************************************************
 * Function    : Logic for State machine transition detection and CrS revolution calculation
 *               after Synchronization
 * Description : This function detects the operation mode transition from EPM_MODE_VERIFY state to
 *               EPM_MODE_WAIT state.
 *               The Sychronised revolution counter Epm_cntrSyncRev calculates the CrS-revolution
 *               from the Gap found position i.e., the state machine
 *               Epm_stOpMode is in EPM_MODE_VERIFY or EPM_MODE_OK.
 ***************************************************************************************************
 */
#if (EPM_STRTWOCAMSFTSIGDETN_SC == 1)
static void Epm_SyncLossCdn(void)          /* check for any camshaft without error entry */
{
    sint32 ctModCrSRev;     /* Modulus value of CrS Revolutions */
    sint32 phiCrSOld;       /* Old value of CrS Revolutions */
    sint32 phiCrSCurr;      /* Present value of CrS Revolutions */

    /* Initialisation of the variables*/
    if ((stOpModePrev == EPM_MODE_WAIT) && ((Epm_stOpMode == EPM_MODE_ALE) || (Epm_stOpMode == EPM_MODE_VERIFY)))
    {
        Epm_stOpModeTrans02 = FALSE;
        Epm_cntrSyncRev = 0;    /* reset the CrS revolution counter */
        Epm_cntrRevOfs = SrvB_MulDiv16(Epm_phiCurrPos, 2*REVCNT_RES, EPM_PHIMAXMSK);

    }

    if((((stOpModePrev == EPM_MODE_VERIFY) || (stOpModePrev == EPM_MODE_ALE)) && (Epm_stOpMode == EPM_MODE_WAIT)) && (!Epm_stOpModeTrans02))
    {
        Epm_stOpModeTrans02 = TRUE;
    }

    if((Epm_stOpMode == EPM_MODE_VERIFY) || (Epm_stOpMode == EPM_MODE_OK))
    {
        /* Calculate the Modulus of Total Crank Revolutions */
        ctModCrSRev = SrvB_Mod(SrvB_Add32(Epm_cntrSyncRev, Epm_cntrRevOfs), 2*REVCNT_RES);
        /* Conversion from Revolutions to Angle */
        phiCrSOld = SrvB_MulDiv32(ctModCrSRev, EPM_PHIMAXMSK, 2*REVCNT_RES);

        if(Epm_phiCurrPos >= phiCrSOld)
        {
            phiCrSCurr = SrvB_Sub32(Epm_phiCurrPos, phiCrSOld);
        }
        else
        {
            phiCrSCurr = SrvB_Sub32(SrvB_Add32(Epm_phiCurrPos, EPM_PHIMAXMSK), phiCrSOld);
        }
        /* update the final value of CrS Revolutions after sync */
        Epm_cntrSyncRev = SrvB_Add16(Epm_cntrSyncRev, SrvB_MulDiv16(phiCrSCurr, 2*REVCNT_RES, EPM_PHIMAXMSK));

    }

    /* update the previous value of Epm_stOpMode */
    stOpModePrev = Epm_stOpMode;

}
#endif
/**
***************************************************************************************************
* Processes called by OS
***************************************************************************************************
**/

#if (EPM_TIMING_SY > 0)
 /**
 ***************************************************************************************************
 * Set the synchronization state of EPM. This process has to be scheduled after Epm_SwtTDCInt_Proc.
 *
 * This process is only used for high-end systems having one interrupt position of type S_0.
 * Its purpose is to allow the start of test injections during backup CAM-shaft after the TDC and
 * the interrupt type have been switched.
 *
 * Type: process
 ***************************************************************************************************
 */
void Epm_OpModeSync_Proc( void )
{
    Epm_SetSyncState (); /* Synchronization state of Epm.*/
}
#endif

/**
 ***************************************************************************************************
 * Initialization process of Epm_OpMode in IniEnd Task
 * Epm_OpMode_Proc_IniEnd()
 *
 * Type: process
 *
 ***************************************************************************************************
 */
void Epm_OpMode_Proc_IniEnd( void )
{
    Epm_ctCyl           = 0;                      /* initialize cylinder counter */
    Epm_stOpMode        = EPM_MODE_WAIT;          /* initialize operation mode  */
    Epm_ctReSync        = 0;                      /* initialize re-sync counter */
    Epm_stReSyncReason_mp  = EPM_RESYNC_NORESYNC; /* initialize re-sync reason */
    Epm_stSync          = EPM_NO_SYNC;            /* initialize synchronization status */
    Epm_stCmbTestReq    = EPM_NO_CMBTEST;         /* initialize combustion test  */
    #if (EPM_STRTWOCAMSFTSIGDETN_SC == 1)
    Epm_stOpModeTrans02 = FALSE;                  /* initialize Mode transition interface */
    Epm_cntrSyncRev     = 0;                      /* initialize the CrS Revolution counter */
    stOpModePrev        = EPM_MODE_WAIT;          /* initialize the lod value of Epm Operation Mode */
    #endif
    #if (EPMRRS_SY == 2)
    Epm_phiDiffRRS      = 0;         /* reset angle difference of stop position and gap position  */
    #endif

    #if ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1))
    /* Epm_OpMode_Proc_IniEnd() is running in the OS_IniEnd_Task. Due to this the stored engine stop posistion is NOT ACCURATE because
    the car could be pushed engaged with a switched off engine or during one ECU-reset the engine could have moved on. */
    Epm_stEngPos = STORED_STOP_POS;
    Epm_stBrknPostDrv = FALSE;
    if ((Eep_EnvRamInvld == 0) && (Eep_EnvRamHist == 0))
    {
        if ((Epm_swtOpModeStgy_C & EPM_SWT_STRTALEMSK) && (EpmRRS_stEngStopAg == EPMRRS_VLD_STOP_POS))
        {
            EpmHCrS_RestoreStopPos();
        }
    }
    #endif
    Epm_stDirstaleReady = EPM_DIRST_NOT_READY;
}

#if ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1) && (CMBTYP_SY == 1))
/**
 ***************************************************************************************************
 * Initialization of Epm_OpMode in IniDrv task, e.g. if post-drive was interrupted
 * Epm_OpMode_Proc_IniDrv( void )
 *
 * Type: process
 *
 ***************************************************************************************************
 */
void Epm_OpMode_Proc_IniDrv(void)
{
    if (SyC_stSub == SYC_POSTDRIVE)
    {
    /* Indication: broken post drive */
        Epm_stBrknPostDrv = TRUE;
    }
}
#endif

/**
 ***************************************************************************************************
 * Initialization process of Epm_OpMode in SyncIni: Epm_OpMode_Proc_SyncIni
 *
 * Type: process
 *
 ***************************************************************************************************
 */
void Epm_OpMode_Proc_SyncIni(void)
{
    if (SrvB_GetBit(EpmSeq_numIntTyp, EPMSEQ_RESYNCUPPERLVL_POS))
    {
        Epm_stSyncRestore = Epm_stSync;     /* Remember current sync state for re-sync upper level */
        Epm_stSync = EPM_NO_SYNC;           /* reset sync state */
        Epm_bReSyncUpLvl = TRUE;            /* local bit: this is an upper level re-sync */
    }
    else
    {
        Epm_ctCyl = 0;
        Epm_stSync       = EPM_NO_SYNC;    /* initialize synchronization status  */
        Epm_bReSyncUpLvl = FALSE;          /* this is not an upper level re-sync */
        if(FALSE == Epm_StrtSigEval)
        {
            EpmHCrS_StrtSigMode();
            Epm_StrtSigEval = TRUE;           /* signal evaluation is started now */
        }
    }
}


/**
 ***************************************************************************************************
 * With the first called sync task this Epm_OpMode process will be called
 *
 * Type: process
 *
 * - Restore Epm_stSync after Re-sync Upper Level
 * - Clear Re-sync Upper Level bit
 ***************************************************************************************************
 */
void Epm_OpMode_Proc_SyncFirst(void)
{
    if (SrvB_GetBit(EpmSeq_numIntTyp, EPMSEQ_RESYNCUPPERLVL_POS))
    {
        Epm_stSync = Epm_stSyncRestore;         /* Restore sync state from saved value */
        EpmSeq_ClrResyncUpperLvl();             /* clear EPMSEQ_RESYNCUPPERLVL_POS in EpmSeq_numIntTyp*/
    }
}


/**
 ***************************************************************************************************
 * [Epm] [Op]eration [Mode] main process.
 *
 * Type: process
 *
 * The operation mode manages the synchronization and interupt handling of the EPM. Depending
 * on the differente states of crankshaft, camshaft, error handling and synchronization system the
 * function will switch to the corresponding operation mode. It will update the sync state also.
 *
 ***************************************************************************************************
 */
void Epm_OpMode_Proc( void )
{

    /* local static variables: */
__PRAGMA_USE__epm__nsync__RAM__x16__START
    #if (EPMRRS_SY == 2)
    static sint16   Epm_phiOffsOld; /* copy of EpmSyn_phiOffs to calculate difference */
    /* This is used to get angle difference if sync is found at CaS pattern or Gap */
    #endif

    static SrvB_SWTmrS16 Epm_tiLockReSync;
    /* static timer start value to measure time between interruts in state LOCKRESYNC */
    /* It can be measured in Epm_tiLockResync_mp */
    /* For correct measurement with SrvB SW Timer the <SrvB_SWTimerInc10ms_Proc must be */
    /* required (BCC: EPM epm_confdata.xml) and scheduled (os_sched) in 10ms Task!   */
__PRAGMA_USE__epm__nsync__RAM__x16__END
__PRAGMA_USE__epm__nsync__InitRAM__x8__START
    #if (EPMRRS_SY == 2)                        /* local sub state for sync via stop position, handled as "CaS" */
    static bool   Epm_stALECaSSync = ALENOSYNC;     /* to distinguish between ALE sync or CAS sync. */
    /*  reset to CaSSync = CAS */
    #endif
__PRAGMA_USE__epm__nsync__InitRAM__x8__END
    /* local variable definition and copies and initialization: */
    uint32  numIntTyp = EpmSyn_numIntTyp;  /* copy current interrupt type for data consistency  */
    #if (EPMRRS_SY == 2)                    /* RDEALE*/
    sint32  phiDiffRRS      = 0;         /* difference angle between engine stop position and*/
    /* first CaS-position or gap position at FULL_SYNC */
    /* This is used for diagnosis or triggers a new sync if angle too big */
    /* It is also copied to Epm_phiDiffRRS */
    #endif

    #if ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1))
    sint16          ctIncDiff       = 0;        /* increment counter difference between master and slave */
    #endif
    #if (EPMRRS_SY == 2)
    sint16  phiEng          = 0;        /* engine stop position from EpmRRS */
    #endif
    #if (CRS_BACKUP_SY != 0)
    uint8   stBCr           = 0;        /* local copy of EpmBCr_IntrCo state of  interrupt coordinator */
    uint8   stPos           = 0;        /* local copy of EpmBCr_Pos    state of  position  calculation */
    bool    stSyncIR        = FALSE;    /* backup-crank-shaft: current IR is not sync-IR */
    #endif

    #if ((CAS_BACKUP_SY == 1) || (CAS_BACKUP_SY > 2))
    uint16 nrTestInjMax;
    #endif

    /* Initialization of DAMOS defined variables every time this process is called: */
    #if ((CAS_BACKUP_SY == 1) || (CAS_BACKUP_SY > 2))
    Epm_stTestInj       = 0;      /* clear all bits in local copy of EpmBCr_stTestInj state */
    /*Bit0: test-injection requested or synchronization found after injection */
    /*Bit1: re-sync in backup mode necessary */
    /*Bit2: backup CaS test-injection was successful, transition to MODE_OK */
    #endif
    Epm_phiCurrPos      = EpmHCrS_GetCurrPos(); /* copy CrS-angle based on angle base to local variable */

    #if ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1))
    if (Epm_stMSid == CPU_SLAVE_ECU)    /* only for slave ECUs: increment difference and _mp's */
    {
        /* difference of the current and the master's interrupt position */
        /* MISRA RULE 37 VIOLATION: overflow avoided by sysco. EPM_PHIMAXMSK */
        Epm_phiIntDiffMS_mp = (EpmSyn_phiInt - EpmSyn_phiIntExt) & (sint16)EPM_PHIMAXMSK;

        /* increment counter difference between master and slave: will be used in state machine !*/
        ctIncDiff = (sint16) (EpmCrS_ctInc - EpmCrS_ctIncExt);

        /* if underflow add the number of teeth of two crankshaft revolutions */
        if( ctIncDiff < 0 )
        {
            ctIncDiff = (sint16)(ctIncDiff + (sint16)( EPMHCRS_NUMINC * EPM_NUMCRSREVWCY ));
        }
        /* update measurement point */
        Epm_ctIncDiffMS_mp = ctIncDiff;
    }
    /*--------------------------------------------------------------------------------------------*/
    #endif /* ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1))  */

    /*
    *-----------------------------------------------------------------------------------------------
    * main state machine:
    *-----------------------------------------------------------------------------------------------
    */
    switch( Epm_stOpMode )
    {
        case EPM_MODE_WAIT:
        /*------------------------------------------------------------------------------------------
        *
        * State       : EPM_MODE_WAIT
        *
        * Description : Wait for any synchronization
        *
        * Entry from  : ECU initialization
        *               EPM_MODE_VERIFY
        *               EPM_MODE_OK
        *               EPM_MODE_ALE
        *               EPM_MODE_LOCKRESYNC, EPM_MODE_OFSERR
        *               EPM_MODE_BACKUP_CAS if engine stopped
        *               EPM_MODE_BACKUP_CRS if engine stopped
        *
        * Exit to     : EPM_MODE_VERIFY
        *               EPM_MODE_VERIFY_EXT (only for a slave ECU at master/slave systems)
        *               EPM_MODE_ALE
        *               EPM_MODE_BACKUP_CAS
        *               EPM_MODE_BACKUP_CRS
        *
        *-----------------------------------------------------------------------------------------*/
        {
            /* Initializations in state WAIT:  */
            Epm_nEngVerify = 0;                     /* reset the copy of engine speed  */
            #if (EPMRRS_SY == 2) /* RDE+ALE */
            Epm_stALECaSSync = ALENOSYNC;               /* reset sub-state of sync via ALE */
            #endif
            #if ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1))
            Epm_stALEDiag = FALSE;  /* In MODE_WAIT reset state that diagnosis of DGI position was already done */
            #endif

            /* Check conditions to leave state WAIT: */
            if( EPM_HALT_INTERRUPT(numIntTyp) )    /* if called in a HALT interrupt */
            {
                Epm_CheckHaltIR();  /* Reason for HALT: either CrS error or start of backup CrS */
            }
            else /* for all other interrupt types: */
            {
                #if (((CAS_BACKUP_SY == 1) || (CAS_BACKUP_SY > 2)) && (CAS_BACKUPVAR_SY == 2))
                EpmBCa_TstInj_Init();
                #endif

                #if (CRS_BACKUP_SY > 0)
                // DPLL is triggered through a camshaft edge
                if (EMERGENCY_MODE == EpmHAgClk_Gen_GetAgClkMode())
                {
                    #if ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1))
                    Epm_stPosDGI = FALSE;   /* no sync via stop position going into backup CrS mode */
                    Epm_stBrknPostDrv = FALSE;
                    #endif

                    Epm_stOpMode = EPM_MODE_BACKUP_CRS;
                    EpmBCr_Pos(&stPos); /* Search the CaS-history in buffer for the current position */
                    if ((SrvB_GetBit(stPos, EPMBCR_POS_PLAUS_POS)) || (SrvB_GetBit(stPos, EPMBCR_POS_FIRSTPOS_POS)))
                    {
                        EpmSyn_SetPos(EpmBCr_phiPos);
                        Epm_ctCyl = EpmSeq_FndFirstInt(EpmBCr_phiPos);
                        EpmBCr_IntrCo(&stBCr, numIntTyp);
                    }
                    else
                    {
                        /* Set a timeout sync-IR - this interrupt is necessary to get back to
                        * EPM_MODE_WAIT if engine stopped. Otherwise the state-machine stays in
                        * EPM_MODE_BACKUP_CRS forever until ECU is off ... */
                        EpmSeq_SetTimeoutInt(EpmSyn_phiInt, EpmBCr_phiTimeoutInt_C );
                    }
                /* To avoid unwanted call of Epm_ProgrammRelInt() in code below
                  break only necessary for ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1))*/
                break;
                }
                #endif  /* (CRS_BACKUP_SY > 0) */

                #if ((CAS_BACKUP_SY == 1) || (CAS_BACKUP_SY > 2))
                nrTestInjMax = EpmBCa_CalcNrTestInjMax();
                #endif
                if  (((Epm_CheckCaSNoError()) /* Sync via CaS (or via ALE) ONLY if at least one CaS is ok */
                 #if ((CAS_BACKUP_SY == 1) || (CAS_BACKUP_SY > 2))  /* special case for system with test-injections: */
                    || (nrTestInjMax == 0)) /* if backup mode deactivated */
                 #else
                 )
                 #endif
                 #if ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1))
                 /* But concept did not use CAM for syncronisation. Cause to much changes to old
                    concept necessary. Also unification with GS master slave concept should be done.
                    Concept at the moment uses CAS signal on slave only for CRS backup. So here
                    if master is in BACKUP_CAS let slave also go to BACKUP_CAS
                 */
                        &&(!((Epm_stMSid == CPU_SLAVE_ECU) &&
                             (Epm_HE_stRxCan > 0) &&
                             (Epm_stOpModeExt == EPM_MODE_BACKUP_CAS)
                            )
                           )
                    #endif
                )
                {
                    /* Enable CaS and CrS interrupts at first WAITGAP interrupt */
                    if( (EPM_WAITGAP_INTERRUPT(numIntTyp))        /* on first WAITGAP interrupt */
                        #if (EPM_KEEPDGISYNC_SC == 1)
                        ||(EPM_KEEPDGISYNC_INTERRUPT(numIntTyp)) /* optional on KEEPDGISYNC interrupt */
                        #endif
                       )
                    {
                        /* Enable CrS and CaS interrupts */
                        EpmHInt_SetEnableInt( (uint32) (EPMHINT_CRS | EPMHINT_CAS) );
                        /* The SYNCRO interrupt will be enabled if next interrupt is programmed */
                    }

                    #if ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1))
                    /**************************************************************************/
                    /* For diesel systems with a second slave ECU:                            */
                    /* camshaft signal can be used for phase sync. This is true when:         */
                    /* - no slave ECU or                                                      */
                    /* - a slave ECU with connected phase signal (Epm_swtSyncSlv_C == 0) and  */
                    /* - CrS is waiting for GAP or has GAP found.                             */
                    /**************************************************************************/
                    if( ((Epm_stMSid != CPU_SLAVE_ECU) ||
                        ((Epm_stMSid == CPU_SLAVE_ECU) && (Epm_swtSyncSlv_C == 0))) &&
                        ((EpmCrS_stSigMode == WAITGAP) || (EpmCrS_stSigMode == GAPFOUND)) ) /* check if CRS_ok */
                    #else
                    /****************************************************************************/
                    /* For all standard systems:                                                */
                    /***************************************************************************/
                    if( (EpmCrS_stSigMode == WAITGAP) || (EpmCrS_stSigMode == GAPFOUND) )   /* check if CRS_ok */
                    /* CrS signal is de.bounced, waiting for the gap OR CrS gap is found */
                    #endif
                    {
                        if(    (EpmSyn_stCaSPos[EpmSyn_numCaSSync] == EPMSYN_CASPOS_VALID)
                            && (EpmSyn_stRR[EpmSyn_numCaSSync] == EPMSYN_FORWARDS)
                            && (EpmRRS_bEngSwOff == FALSE))
                            /* Sync via CaS pattern position of EpmSyn_numCaSSync: */
                            /* The evaluation of the CaS signal has detected an absolute position */
                            /* no CaS error and forward rotation and no emergency switch-off due to reverse rotation */
                        {
                            /* the CaS position is now the engine position and is checked against the CrS position: */
                            EpmSyn_SetPos( EpmSyn_phiCaSPos[EpmSyn_numCaSSync] );
                            /* if a absolute engine position has been found, the system is synchronized */
                            if( (EpmSyn_stCrSPos == EPMSYN_FULL_SYNC) || (EpmSyn_stCrSPos == EPMSYN_CAS_SYNC) )
                            {
                            /* Disable gap interrupt, because the EpmSeq generates regular sync interrupts now. */
                            /* A gap interrupt between synchos will confuse Epm_OpMode/EpmSeq statemachine */
                            /* WAITGAP interrupt is possible in case of EpmHCrS_stSigMode = KEEPDGISYNC */
                            /* for a second time and must be switched off too */
                                EpmHInt_SetEnableInt ( ( (uint32)EPMHINT_CRS)       &
                                                       (~(uint32)EPMHINT_GAPFOUND)  &
                                                       (~(uint32)EPMHINT_WAITGAP)  &
                                                       (~(uint32)EPMHINT_VERIFYGAP));
                                Epm_ctCyl = EpmSeq_FndFirstInt( EpmSyn_phiInt );
                                EpmCrS_StrtRevCnt( &Epm_ctCrSRevVerify);
                                #if (EPMRRS_SY == 2)
                                /* If sync was done via CaS, reset EpmRRS_bEngStopAg - it is valid again after engine stalls. */
                                EpmRRS_AgDetect_RstbEngStopAg();              /* RDEALE and DG or DGI sensor */
                                #endif
                                #if ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1)) /* RDEALE and DGI sensor */
                                if ((bool)(Epm_swtOpModeStgy_C & EPM_SWT_SYNCDGIVERIFYMSK)) /*bit5 selected via calibration */
                                {
                                    Epm_stPosDGI = TRUE; /* allow sync via stop position again, if going in MODE_VERIFY */
                                }
                                else
                                {
                                    Epm_stPosDGI = FALSE; /* dont use DGI position again if used once */
                                }
                                #endif
                                Epm_stReSyncReason_mp = EPM_RESYNC_NORESYNC; /* sync is found so reset last re-sync reason */
                                Epm_nEngVerify   = Epm_nEng; /* save the engine speed at the moment, switching to VERIFY */
                                Epm_stOpMode = EPM_MODE_VERIFY; /* trans_01: change to state VERIFY */
                            }
                            else    /* no absolute sync via CaS found: program next relative interrupt */
                            {
                                Epm_ProgrammRelInt();
                            }
                        } /* end if EpmSyn_numCaSSync CaSPos valid  */

                        #if (EPMRRS_SY == 2)  /* Systems with stop position detection: RDEALE  */
                        else if ((Epm_CheckStopPosValid(&phiEng))     /* Check conditions if stop position *phiEng valid to use */
                                #if (EPM_STRTWOCAMSFTSIGDETN_SC >0 )  /* Systems with Start without CAS detection: Active  */
                                    && (!(SrvB_GetBit(EpmCaS_stErrPlaus, 7)))
                                #endif
                                )
                        {
                            EpmSyn_SetPos(phiEng);       /* set EpmSyn_phiOffs to phiEng and update EpmSyn_stCrSPos */
                            Epm_phiOffsOld = EpmSyn_phiOffs; /* save offset to get shift angle after following sync with CaS or CrS gap */
                            /* Check if absolute position is now found: */
                            if( (EpmSyn_stCrSPos == EPMSYN_FULL_SYNC)     /* sync via gap before via stop position... OR */
                                || (EpmSyn_stCrSPos == EPMSYN_CAS_SYNC) ) /* sync via stop (has same state as sync via CaS...) */
                            {
                                /* transition 14: switch to MODE_ALE using last stop position */
                                /* Disable gap interrupt, because the EpmSeq generates regular sync interrupts now. */
                                /* A gap interrupt between synchos will confuse Epm_OpMode/EpmSeq statemachine */
                                /* WAITGAP interrupt is possible in case of EpmHCrS_stSigMode = KEEPDGISYNC */
                                /* for a second time and must be switched off too */
                                EpmHInt_SetEnableInt ( ( (uint32)EPMHINT_CRS)       &
                                                       (~(uint32)EPMHINT_GAPFOUND)  &
                                                       (~(uint32)EPMHINT_WAITGAP)  &
                                                       (~(uint32)EPMHINT_VERIFYGAP));
                                Epm_ctCyl    = EpmSeq_FndFirstInt (EpmSyn_phiInt);
                                Epm_stReSyncReason_mp = EPM_RESYNC_NORESYNC; /* reset last re-sync reason */
                                Epm_stOpMode = EPM_MODE_ALE; /* and finally set state do MODE_ALE */
                                #if(CRSSENSTYP_SY == 1) /* && (EPMRRS_SY ==2)... see above */
                                if ((bool)(Epm_swtOpModeStgy_C & EPM_SWT_SYNCDGIALEMSK)) /*bit4 selected via calibration */
                                {
                                    Epm_stPosDGI = TRUE; /* allow sync via stop position again, if going in MODE_ALE */
                                }
                                else
                                {
                                    Epm_stPosDGI = FALSE; /* dont use DGI position again if used once */
                                }
                                #endif
                            }
                            else
                            {
                                /* program EPM internal interrupt every 3 or 15 teeth (resp. 18/90 degCRS with 60-2 CRS.
                                   Stay in MODE_WAIT, try to sync next time */
                                Epm_ProgrammRelInt();  /* This is not regular as there was a valid stop position before */
                                // This will happen again until sync via CaS patter or CaS level at gap is found...
                                //#if(CRSSENSTYP_SY == 1)
                                //Epm_stPosDGI = FALSE; /* no sync via stop position again, if stop position not usable */
                                //#endif
                            }
                        }
                        #endif /* RDEALE */

                        else /* with special 1-pulse CaS trigger wheel or without any absolute sync position: */
                        {
                            #if ( (CASTYP_SY == 3) || (CASTYP_SY == 0) ) /* CAS_PULSE or CAS_INDIVIDUAL 1-pulse trigger wheels:*/
                            if( EPM_GAPFOUND_INTERRUPT(numIntTyp) &&    /*  If this is a GAP interrupt: */
                                 (EpmSeq_phiSyncInt_C < PHI(360))           )
                            {
                                /* set next "cas-synchronization interrupt" relative to this first gap: */
                                /* if no CaS edge occurs up to this coming interrupt the phase position is found */
                                EpmSeq_SetNxtIntRel( EpmSyn_phiInt, EpmSeq_phiSyncInt_C );
                            }
                            else
                            #endif
                            {
                                /* program EPM internal interrupt every 3 or 15 teeth (resp. 18/90 degCRS with 60-2 CRS.
                                   depending on tincPer */
                                Epm_ProgrammRelInt();
                            }
                        }
                    }  /* if: WAITGAP || GAPFOUND */
                    #if ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1)) /* DS systems with a slave ECU */
                    /* The slave ECU receives the engine position from the master via CAN.    */
                    else if ((Epm_stMSid == CPU_SLAVE_ECU)      &&  /* this is a slave ECU    */
                             (Epm_swtSyncSlv_C == 1)            &&  /* sync. via CAN          */
                             (Epm_HE_stRxCan > 0)               &&  /* a CAN frame is recvd.  */
                             ((Epm_stOpModeExt == EPM_MODE_VERIFY) || /* Mst in correct OpMode*/
                             (Epm_stOpModeExt == EPM_MODE_OK)
                             #if (EPMRRS_SY == 2)                   /* Mst in correct OpMode after*/
                             ||(Epm_stOpModeExt == EPM_MODE_ALE) /*engine stopp in start/stopp mode */
                             #endif
                             )
                                                                &&  /* AND                    */
                              (Epm_nEng > 0)                        /* eng. speed is present  */
                                                                &&  /* AND                    */
                              ((EpmCrS_stSigMode == GAPFOUND)   ||  /* (1.) GAP  found OR     */

                               ((EpmCrS_stSigMode == WAITGAP)   &&  /* (2.) GAP not found AND */
                                (Epm_nEng < EPM_NMAX_NOGAPSYNC))))  /* nEng below limit       */
                    {
                        if (Epm_HE_stRxCan > 0)
                        {
                            if (EpmCrS_stSigMode == GAPFOUND)
                            {
                                /* the interrupt position of the master is now the engine position */
                                EpmSyn_SetPos( EpmSyn_phiIntExt + EPM_PHIINC);
                            }
                            else
                            {
                                /* The crankshaft GAP is not found. The slave's interrupt     */
                                /* position is corrected by the difference of the increment   */
                                /* counters between slave and master.                         */
                                if (ctIncDiff <= STRT_INTRPT_DST_LOW_N)
                                {
                                    EpmSyn_SetPos( EpmSyn_phiIntExt + (EPM_PHIINC * ctIncDiff));
                                }
                            }
                        }

                        /* if a absolute engine position has been found, the system is
                        synchronized */
                        if( (EpmSyn_stCrSPos == EPMSYN_FULL_SYNC ) ||
                            (EpmSyn_stCrSPos == EPMSYN_CAS_SYNC) )
                        {
                            /* trans_18: switch to VERIFY_EXT */
                            /* Disable gap interrupt, because the EpmSeq generates regular sync interrupts now. */
                            /* A gap interrupt between synchos will confuse Epm_OpMode/EpmSeq statemachine */
                            /* WAITGAP interrupt is possible in case of EpmHCrS_stSigMode = KEEPDGISYNC */
                            /* for a second time and must be switched off too */
                            EpmHInt_SetEnableInt ( ( (uint32)EPMHINT_CRS)       &
                                                   (~(uint32)EPMHINT_GAPFOUND)  &
                                                       (~(uint32)EPMHINT_WAITGAP)  &
                                                       (~(uint32)EPMHINT_VERIFYGAP));

                            Epm_ctCyl = EpmSeq_FndFirstInt( EpmSyn_phiInt );
                            EpmCrS_StrtRevCnt( &Epm_ctCrSRevVerify);

                            Epm_stOpMode = EPM_MODE_VERIFY_EXT;

                            Epm_bVerifyStart  = TRUE;
                            Epm_bCanFrameLost = FALSE;

                            Epm_nEngVerify    = Epm_nEng; /* save the engine speed at the time, */
                                                          /* if switching to VERIFY */
                        }
                        else
                        {
                            /* without sync, program EPM internal
                               interrupt every 3 or 15 teeth (resp. 18/90 degCRS with 60-2 CRS. */
                            Epm_ProgrammRelInt();
                        }
                    }
                    else
                    {
                        /* without sync, program EPM internal interrupt every 3/15 teeth */
                        Epm_ProgrammRelInt();
                    }
                    #endif  /* ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1))  */
                    /* */
                }  /* endif (Epm_CheckCaSNoError() ): at least one CaS working fine or #test-injections = 0 */
                #if (CAS_BACKUP_SY > 0)
                else /* found an error on all available CaS signals (OR # test injections >0) and backup exists */
                {
                    #if ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1) && (EPM_TIMING_SY == 2))
                    if ( ((Epm_stOpModeExt == EPM_MODE_VERIFY) || (Epm_stOpModeExt == EPM_MODE_OK)
                            || (Epm_stOpModeExt == EPM_MODE_WAIT))
                            && ( Epm_stMSid == CPU_SLAVE_ECU ))
                    {
                        if (Epm_HE_stRxCan > 0)
                        {

                            if (EpmCrS_stSigMode == GAPFOUND)
                            {
                                /* the interrupt position of the master is now the engine     */
                                /* position and will be checked against the crankshaft position    */
                                EpmSyn_SetPos( EpmSyn_phiIntExt + EPM_PHIINC);
                            }
                            else
                            {
                                /* The crankshaft GAP is not found. The slave's interrupt     */
                                /* position is correcetd by the difference of the increment   */
                                /* counters between slave and master.                         */
                                if (ctIncDiff <= STRT_INTRPT_DST_LOW_N)
                                {
                                    EpmSyn_SetPos( EpmSyn_phiIntExt + (EPM_PHIINC * ctIncDiff));
                                }
                            }
                        }

                        /* if a absolute engine position has been found, the system is
                           synchronized */
                        if( (EpmSyn_stCrSPos == EPMSYN_FULL_SYNC ) ||
                            (EpmSyn_stCrSPos == EPMSYN_CAS_SYNC) )
                        {
                            /* disable gap interrupt, because the EpmSeq generates now syncro */
                            /* Interrupts. A gap interrupt after the function call */
                            /* EpmSeq_FndFirstInt will confuse the interrupt state machine */
                            EpmHInt_SetEnableInt ( ( (uint32)EPMHINT_CRS)      &
                                                       (~(uint32)EPMHINT_GAPFOUND) &
                                                       (~(uint32)EPMHINT_WAITGAP)  &
                                                       (~(uint32)EPMHINT_VERIFYGAP));

                            Epm_ctCyl = EpmSeq_FndFirstInt( EpmSyn_phiInt );
                            EpmCrS_StrtRevCnt( &Epm_ctCrSRevVerify);

                            Epm_stOpMode = EPM_MODE_VERIFY_EXT;

                            Epm_bVerifyStart  = TRUE;
                            Epm_bCanFrameLost = FALSE;

                            Epm_nEngVerify    = Epm_nEng; // save the engine speed at the time,
                                                          // if switching to VERIFY
                        }
                        else
                        {
                            Epm_ProgrammRelInt();
                        }

                    }
                    #endif /*((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1) && (EPM_TIMING_SY == 2))*/

                    if (EpmCrS_stSigMode == GAPFOUND) /* trans_05: switch to BACKUP_CAS */
                    {
                        #if ((CAS_BACKUP_SY == 1) || (CAS_BACKUP_SY > 2))
                        EpmBCa_TstInj_Init();
                        #endif
                        /***********************************************************
                        the current position of the CrS is set as position. With this call
                        the variable EpmSyn_stCrsPos will change to EPMSYN_FULL_SYNC and the
                        offset won't be calculated at every new gap of the CrS signal
                        ************************************************************/
                        EpmSyn_SetPos( EpmSyn_phiInt );
                        /* activate only CrS-interrupts during backup CaS */
                        EpmHInt_SetEnableInt( (uint32) EPMHINT_CRS );
                        /* position is correct for test-injections, program first sync-IR */
                        Epm_ctCyl = EpmSeq_FndFirstInt( EpmSyn_phiInt );
                        /* switch state machine to backup CaS mode */
                        Epm_stOpMode = EPM_MODE_BACKUP_CAS;

                        /* combustion test state requested */
                        if (Epm_swtOpModeStgy_C & EPM_SWT_BCA_ONLY_MI_MSK)
                        {
                            /* test-injections only with main-injection */
                            Epm_stCmbTestReq = EPM_CMBTEST;
                        }
                        else
                        {
                            /*  all injections can be released */
                            Epm_stCmbTestReq = EPM_NO_CMBTEST;
                        }
                    }
                }
                #endif
                #if (CAS_BACKUP_SY == 0) /* w/o CaS backup mode and all CaS with an error try alternative sync.  */
                else
                {
                    /* optional else: try to use sync e.g. via stop position here even if all CaS have an error  */
                }
                #endif
            }
            break;
        }  /* end of case EPM_MODE_WAIT */

        #if (EPMRRS_SY == 2) /* RDEALE */
        case EPM_MODE_ALE:
        /*--------------------------------------------------------------------------------------------
        *
        * State       : EPM_MODE_ALE
        *
        * Description : Use the engine stop angle for faster synchronization.  Set angle only once and
        *               reset the validity bit EpmRRS_bEngStopAg.
        *               This mode is only available with engine stop position detection EPMRRS_SY == 2.
        *
        *
        * Entry       : EPM_MODE_WAIT
        *
        * Exit        : + EPM_MODE_VERIFY    if CaS position is found (for DGI: if a gap+CaS level is found)
        *               - EPM_MODE_WAIT      if CrS signal missing or if all CaS with error or phiDiffRRS too big
        *                 => following sync is NOT possible via MODE_ALE to avoid wrong DGI pos error
        *
        *-------------------------------------------------------------------------------------------*/
        {
            if( EPM_HALT_INTERRUPT(numIntTyp) ) /* trans_16 back to MODE_WAIT if CrS signal is missing */
            {
                Epm_CheckHaltIR();      /* Reason for HALT: either CrS error or start of backup CrS */
            }
            else /* not a HALT interrupt in MODE_ALE: */
            {
                if ( Epm_CheckCaSNoError() )  /* Check again if now at least one CaS has no error to try sync via CaS: */
                {
                    if ( (EpmSyn_stCaSPos[EpmSyn_numCaSSync] == EPMSYN_CASPOS_VALID) /* CaS position valid */
                            && (EpmSyn_stRR[EpmSyn_numCaSSync] == EPMSYN_FORWARDS)  /* engine running forwards */
                            && (EpmRRS_bEngSwOff == FALSE)          /* no emergency switch-off */
                            #if (CRSSENSTYP_SY == 1)                /* For DGI systems only: */
                            &&( (EpmCrS_stSigMode == GAPFOUND) )    /* Sync via gap + CaS level is necessary with DGI */
                            #endif
                        )
                    {
                        /* pre-condition for: */
                        /* trans_15 to MODE_VERIFY OR trans_16 (_2) to MODE_WAIT: */
                        /* The position from CaS is now the engine position and is checked against */
                        /* the already used stop position. */
                        /* For DGI only the "CaS-level at gap position" is relevant:  */
                        EpmSyn_SetPos (EpmSyn_phiCaSPos[EpmSyn_numCaSSync]); /* calculate new EpmSyn_phiOffs */
                        /***************************************************************************
                        * The difference Epm_phiDiffRRS is the difference to the CaS signal.
                        * If the gap is later found in MODE_VERIFY state, Epm_phiDiffRRS will be
                        * calculated a second time, comparing this CaS position to gap position.
                        ***************************************************************************/
                        /* Epm_phiOffsOld was already set in MODE_WAIT with transition to MODE_ALE */
                        phiDiffRRS = SrvB_Sub16((sint32) EpmSyn_phiOffs, (sint32) Epm_phiOffsOld);
                        if( phiDiffRRS < (- (EPM_PHIMAX / 2)) )   /* < -360 degCRS underflow handling: */
                        {
                            phiDiffRRS += EPM_PHIMAX;
                        }
                        else if( phiDiffRRS > (EPM_PHIMAX / 2) ) /* > 360 degCRS overflow handling: */
                        {
                            phiDiffRRS -= EPM_PHIMAX;
                        }
                        else
                        {
                          /* do nothing if angle inside limit */
                        }
                        Epm_phiDiffRRS = (sint16)phiDiffRRS; /* write to message */

                        if( EpmSyn_stCrSPos == EPMSYN_CAS_SYNC ) /* set to ALECASSYNC: */
                        {
                            Epm_stALECaSSync = ALECASSYNC;   /* -> this is a sync via ALE stop position */
                        }
                        #if (CRSSENSTYP_SY == 1)
                        else /* EPMSYN_FULL_SYNC: diagnosis of DGI position with gap and CaS-level */
                        {
                            EpmCrS_Diag_ChkDGIErr(Epm_stALEDiag, Epm_phiDiffRRS); /* diagnostic check */
                            Epm_stALEDiag = FALSE; /* deactivate so diagnosis will not be done again */
                        }
                        #endif

                        phiDiffRRS = SrvB_Abs32(phiDiffRRS); /* get absolute for comparison with calibration */

                        if ( ( (EpmSyn_stCrSPos == EPMSYN_FULL_SYNC)    /* via GAP and CaS level */
                               || (EpmSyn_stCrSPos == EPMSYN_CAS_SYNC) )  /* this only possible for non DGI */
                             && ((EpmSyn_stCrSPosErr & EPMSYN_SHIFT_PLAUS) == 0) /* no shift was necessary */
                             && (phiDiffRRS < Epm_phiDiffMax_C) )
                             /* In  MODE_ALE: an absolute engine position via CaS was found through
                             *  GAP+level (FULL_SYNC) or pattern (CAS_SYNC but only non DGI) without
                             *  +/-360 degCRS shift necessary and the difference angle compared to ALE position is
                             *  less then Epm_phiDiffMax_C
                             *  => the system stays synchronized and changes into EPM_MODE_VERIFY */
                        {
                            EpmCrS_StrtRevCnt (&Epm_ctCrSRevVerify);
                            Epm_nEngVerify   = Epm_nEng; /* save the engine speed if switching to VERIFY  */
                            Epm_phiIntDelay_mp  = EpmSyn_phiInt - EpmSeq_phiNxtInt; /* for measurement only */
                            Epm_UpdateCtCyl();
                            EpmSeq_SetNxtInt(); /* set the next static IR position */
                            #if (CRSSENSTYP_SY == 1) /*  DGI sensor: set internal DGI position valid state: */
                            if ((bool)(Epm_swtOpModeStgy_C & EPM_SWT_SYNCDGIVERIFYMSK)) /*bit5 selected via calibration */
                            {
                                Epm_stPosDGI = TRUE; /* allow sync via stop position again, if going in MODE_VERIFY */
                            }
                            else
                            {
                                Epm_stPosDGI = FALSE; /* dont use DGI position again if used once */
                            }
                            #endif
                            Epm_stOpMode = EPM_MODE_VERIFY;
                        }
                        else  /* transition 16 back to MODE_WAIT if Epm_phiDiffRRS too big */
                              /* or a +/-360 degCRS shift at the gap occured due to wrong CaS level at gap */
                        {
                            EpmSeq_SetNxtIntRel (EpmSyn_phiInt, EPM_PHI_NEXT_INT_REL);
                            /* EpmSeq_SetIniSync must call behind EpmSeq_SetNxtIntRel, because
                            * EpmSeq_SetNxtIntRel set the EpmSeq_numInt to S_EPM. But the
                            * EpmSeq_numInt must be S_INI and this will be done by the function
                            * EpmSeq_SetIniSync */
                            EpmSeq_SetIniSync ();
                            /* disable the level information in the CrS GAP. This evaluation feature
                            * is turned on after a ECU initialization. */
                            EpmSyn_stGapPos = FALSE;

                            if (phiDiffRRS < Epm_phiDiffMax_C)
                            {
                                Epm_stReSyncReason_mp = EPM_RESYNC_SHIFT; /* shift at gap */
                            }
                            else /* phiDiffRRS too big -> sync is lost */
                            {
                                Epm_stReSyncReason_mp = EPM_RESYNC_RRS_SHIFT; /* too big shift from stop position to gap  */
                                #if (CRSSENSTYP_SY == 1) /*  DGI sensor: reset internal DGI valid state */
                                Epm_stPosDGI = FALSE;    /* do not use DGI position again if it was wrong!  */
                                #endif
                            }
                            Epm_stOpMode    = EPM_MODE_WAIT;
                        } /* endif CrS gap and CaS position found */
                    }
                    else /* no valid CaS position or gap and CaS-level position yet -> stay in MODE_ALE */
                    {
                        Epm_phiIntDelay_mp = EpmSyn_phiInt - EpmSeq_phiNxtInt; /* for measurement only */
                        Epm_UpdateCtCyl();          /* update cylinder counter */
                        EpmSeq_SetNxtInt ();        /* set the next regular static IR position  */
                        /* Epm_stOpMode = EPM_MODE_ALE -> stay in MODE_ALE */
                    } /* end if EpmSyn_stCaSPos */
                }
                else /* CaS-signals are with an error. transition 16 back to MODE_WAIT. Sync via ALE is lost but possible again: */
                {
                    EpmSeq_SetNxtIntRel (EpmSyn_phiInt, EPM_PHI_NEXT_INT_REL);
                    /* EpmSeq_SetIniSync must call behind EpmSeq_SetNxtIntRel, because
                    EpmSeq_SetNxtIntRel set the EpmSeq_numInt to S_EPM. But the
                    EpmSeq_numInt must be S_INI and this will be done by the function EpmSeq_SetIniSync  */
                    EpmSeq_SetIniSync ();
                    /* Disable level information on CrS GAP. It is turned on again after a ECU initialization.*/
                    EpmSyn_stGapPos = FALSE;

                    Epm_stReSyncReason_mp = EPM_RESYNC_CAS_ERROR;
                    Epm_stOpMode    = EPM_MODE_WAIT;
                }
            }

            if (EpmRRS_bEngStopAg == EPMRRS_AG_VLD) /* reset the stop angle validity once again inside MODE_ALE: */
            {
                EpmRRS_AgDetect_RstbEngStopAg ();   /* reset EpmRRS_bEngStopAg by function call */
            }
            break;
        }  /* end of case MODE_ALE */
        #endif /* EPMRRS_SY == RDEALE  */

        case EPM_MODE_VERIFY:
        /*------------------------------------------------------------------------------------------
        *
        * State       : EPM_MODE_VERIFY
        *
        * Description : Verify the synchronization between crankshaft and camshaft. If there was no error
        *               during this phase, switch to EPM_MODE_OK. The verification will done at least one
        *               and a half camshaft revolutions.
        *
        * Entry       : EPM_MODE_WAIT
        *               EPM_MODE_ALE        sync already done via engine stop position
        *
        * Exit        : trans_3: EPM_MODE_OK
        *               trans_2: EPM_MODE_WAIT
        *               trans_12:EPM_MODE_LOCKRESYNC
        *
        *-----------------------------------------------------------------------------------------*/
        {
            if ( EPM_HALT_INTERRUPT(numIntTyp) )  /* trans_16 to MODE_WAIT */
            {
                Epm_CheckHaltIR();      /* Reason for HALT: either CrS error or start of backup CrS */
                Epm_CheckCtReSync();    /* => Epm_stOpMode = LOCKRESYNC */
            }
            else
            {
                /* the evaluation of the CaS signal has detected an absolute position */
                if( (EpmSyn_stCaSPos[EpmSyn_numCaSSync] == EPMSYN_CASPOS_VALID) &&
                    (EpmSyn_stRR[EpmSyn_numCaSSync] == EPMSYN_FORWARDS)         &&
                    (EpmRRS_bEngSwOff == FALSE)                                     )
                {
                    /* the position from CaS is now the engine position and is checked  */
                    /* against the CrS position */
                    EpmSyn_SetPos( EpmSyn_phiCaSPos[EpmSyn_numCaSSync] );
                    /* if the gap was found and the position is plausible and the position was  */
                    /* not shifted: the synchronization is O.K. */
                    if( (EpmCrS_stSigMode == GAPFOUND)                   &&
                        (EpmSyn_stCrSPos == EPMSYN_FULL_SYNC)            &&
                        ((EpmSyn_stCrSPosErr & EPMSYN_SHIFT_PLAUS) == 0)    )
                    {
                        Epm_phiIntDelay_mp  = EpmSyn_phiInt - EpmSeq_phiNxtInt; /* only for measurement */
                        Epm_UpdateCtCyl();   /* update cylinder counter */
                        EpmSeq_SetNxtInt();  /* set the next static IR position  */

                        if (EpmCrS_DiffRevCnt (&Epm_ctCrSRevVerify, EPM_NUM_REV_VERIFY) )
                        {
                            #if (CAS_DIAG_SY == 0) /* no offset diagnosis selected: switch to EPM_MODE_OK */
                            /* after defined number of revolutions in EPM_MODE_VERIFY switch to MODE_OK:*/
                            Epm_stReSyncReason_mp = EPM_RESYNC_NORESYNC; /* reset re-sync reason */
                            Epm_stOpMode = EPM_MODE_OK;
                            #else /* with any offset diagnosis: */
                            /* check the result of the CaS offset diagnosis */
                            if ( ((Epm_swtOpModeStgy_C & EPM_SWT_WAITOFSDIAGMSK) == FALSE)      ||
                                 (EpmCaS_stOfsErr[EpmSyn_numCaSSync] == EPMCAS_OFS_OK)          ||
                                 (EpmCaS_stOfsErr[EpmSyn_numCaSSync] == EPMCAS_OFS_NOEQUI_EDGE)    )
                            {
                                /******************************************************************
                                * The result of the CaS offset diagnosis is:
                                *    - calibrated irrelevant or
                                *    - has not detected any fault or
                                *    - does not identify any equidistant edge.
                                *    ==> Goto EPM_MODE_OK
                                ******************************************************************/
                                Epm_stReSyncReason_mp = EPM_RESYNC_NORESYNC;
                                Epm_stOpMode = EPM_MODE_OK;
                            }

                            else if ((EpmCaS_stOfsErr[EpmSyn_numCaSSync] == EPMCAS_OFS_EXCEED)   ||
                                     (EpmCaS_stOfsErr[EpmSyn_numCaSSync] == EPMCAS_OFS_NOREFPOS)   )
                            {
                                /******************************************************************
                                * The camshaft offset diagnosis has detected a fault or the
                                * equidistant edges do not meet their reference positions.
                                ******************************************************************/
                                EpmSeq_SetNxtIntRel( EpmSyn_phiInt, EPM_PHI_NEXT_INT_REL );
                                EpmSeq_SetIniSync();
                                Epm_stReSyncReason_mp = EPM_RESYNC_OFSERR;
                                Epm_stOpMode         = EPM_MODE_LOCKRESYNC;
                            }
                            else
                            {
                                /******************************************************************
                                * The camshaft offset diagnosis has not yet any valid result.
                                * If the normal camshaft diagnosis has recognized a signal fault for the
                                * sync camshaft stop waiting for an offset diagnosis result.
                                ******************************************************************/
                                /* MISRA RULE 33 VIOLATION: no side effects on DSM-function */
                                if (
                                    (FALSE)
                                #if (CAS_I1_SY==1)
                                    ||((EpmSyn_numCaSSync == CAS_I1) &&
                                      (!DSM_GetDscPermission(FId_EpmCaSOfsDiagCaSI1)) )
                                #endif
                                #if (CAS_O1_SY==1)
                                    ||( (EpmSyn_numCaSSync == CAS_O1) &&
                                        (!DSM_GetDscPermission(FId_EpmCaSOfsDiagCaSO1)) )
                                #endif
                                #if (CAS_I2_SY==1)
                                    ||( (EpmSyn_numCaSSync == CAS_I2) &&
                                        (!DSM_GetDscPermission(FId_EpmCaSOfsDiagCaSI2)) )
                                #endif
                                #if (CAS_O2_SY==1)
                                    ||( (EpmSyn_numCaSSync == CAS_O2) &&
                                        (!DSM_GetDscPermission(FId_EpmCaSOfsDiagCaSO2)) )
                                #endif
                                )
                                {
                                    /**************************************************************
                                    * Diagnosis is locked for the synchronization-CaS:
                                    * EpmSyn_numCaSSync, there will be no result for offsdiag.
                                    * Switch to EPM_MODE_OK.
                                    **************************************************************/
                                    Epm_stReSyncReason_mp = EPM_RESYNC_NORESYNC;
                                    Epm_stOpMode = EPM_MODE_OK;
                                }
                                else
                                {
                                    /**************************************************************
                                    * The CaS diagnosis has either no valid result or no
                                    * signal error detected. Continue waiting for a result of
                                    * the offset diagnosis. Start revolution counter.
                                    **************************************************************/
                                    EpmCrS_StrtRevCnt( &Epm_ctCrSRevVerify);
                                }
                            }
                            #endif
                        }
                        #if (EPMRRS_SY == 2) /* RDEALE */
                        /***************************************************************************
                        * If the first synchronization was done with engine stop position: MODE_ALE
                        * Then the sync was done via CaS pattern position: MODE_VERIFY. The shift angle
                        * of EpmSyn_phiOffs related to the CaS was calculated: Epm_phiDiffRRS.
                        * Now the gap is present and the position updated again related to the
                        * CrS gap. A new shift angle will be generated.
                        ***************************************************************************/
                        if( Epm_stALECaSSync == ALECASSYNC ) /* sync via ALE with standard DG but not DGI: */
                        {
                            /* calculate difference between angle before and after set */
                            phiDiffRRS = (sint32) EpmSyn_phiOffs - (sint32) Epm_phiOffsOld;
                            if( phiDiffRRS < (- (EPM_PHIMAX / 2)) )
                            {
                                phiDiffRRS += EPM_PHIMAX;
                            }
                            else if( phiDiffRRS > (EPM_PHIMAX / 2) )
                            {
                                phiDiffRRS -= EPM_PHIMAX;
                            }
                            else
                            {
                                /* do nothing */
                            }
                            /* write measurement point  */
                            Epm_phiDiffRRS = (sint16)phiDiffRRS;
                            Epm_stALECaSSync = ALENOSYNC;    /* reset sub state: CAS sync through stop position */
                            /* No check of synchronization as done with DGI one time after gap was found necessary */
                            /* because correct stop position is not related to DGI sensor but to correct EpmRRS calibration */
                        }
                        #endif
                    }
                    else if( EpmCrS_stSigMode == WAITGAP )
                    {
                        /* The sync is still based on CaS or non-DGI-ALE position: keep MODE_VERIFY: */
                        Epm_phiIntDelay_mp  = EpmSyn_phiInt - EpmSeq_phiNxtInt;
                        Epm_UpdateCtCyl(); /* Update next Cylinder */
                        EpmSeq_SetNxtInt( ); /* set the next static IR position */
                    }
                    else /* Synchronization is lost: */
                    /* gap was found but not plausible to former position. Shift of +/- 360 degCrS */
                    {
                        EpmSeq_SetNxtIntRel( EpmSyn_phiInt, EPM_PHI_NEXT_INT_REL );
                        /* EpmSeq_SetIniSync must call behind EpmSeq_SetNxtIntRel, because   */
                        /* EpmSeq_SetNxtIntRel sets the EpmSeq_numInt to S_EPM. But the       */
                        /* EpmSeq_numInt must be S_INI in the end and this will be done by the function */
                        /* EpmSeq_SetIniSync */
                        EpmSeq_SetIniSync();
                        /* disable the level information in the CrS GAP. This evaluation feature
                        * is turned on after a ECU initialization. */
                        EpmSyn_stGapPos = FALSE;

                        Epm_CheckCtReSync(); /* => Epm_stOpMode = EPM_MODE_WAIT or EPM_MODE_LOCKRESYNC */
                        Epm_stReSyncReason_mp = EPM_RESYNC_SHIFT;
                    }
                }
                else if( (EpmSyn_stCaSPos[EpmSyn_numCaSSync] == EPMSYN_SIGTAB_NOUPDATE) &&
                         (EpmSyn_stRR[EpmSyn_numCaSSync] == EPMSYN_FORWARDS)            &&
                         (EpmRRS_bEngSwOff == FALSE)  )
                {
                    /* The the sync is still based on CaS or non-DGI-ALE position: keep MODE_VERIFY */
                    Epm_phiIntDelay_mp  = EpmSyn_phiInt - EpmSeq_phiNxtInt;
                    Epm_UpdateCtCyl();     /* Update next Cylinder */
                    EpmSeq_SetNxtInt(); /* set the next static IR position */
                }
                else /* any error on CaS pattern or reverse pattern or emergency switch off: */
                {
                    /* Synchronization is lost, save reason:  */
                    /* If the CaS has detected a reverse running engine:*/
                    if( EpmSyn_stRR[EpmSyn_numCaSSync] == EPMSYN_BACKWARDS )
                    {
                        Epm_stReSyncReason_mp = EPM_RESYNC_REVERSE_CAS;
                    }
                    /* If the CrS has detected a reverse running engine:*/
                    else if (EpmRRS_bEngSwOff)
                    {
                        Epm_stReSyncReason_mp = EPM_RESYNC_REVERSE_CRS;
                    }
                    else
                    {
                        Epm_stReSyncReason_mp = EPM_RESYNC_CAS_ERROR;
                    }
                    EpmSeq_SetNxtIntRel( EpmSyn_phiInt, EPM_PHI_NEXT_INT_REL );
                    /* EpmSeq_SetIniSync must call behind EpmSeq_SetNxtIntRel, because            */
                    /* EpmSeq_SetNxtIntRel set the EpmSeq_numInt to S_EPM. But the EpmSeq_numInt  */
                    /* mustbe S_INI and this will be done by the function EpmSeq_SetIniSync       */
                    EpmSeq_SetIniSync();
                    /* disable the level information in the CrS GAP. This evaluation feature */
                    /* is turned on after a ECU initialization. */
                    EpmSyn_stGapPos = FALSE;

                    Epm_CheckCtReSync(); /* Epm_stOpMode = EPM_MODE_WAIT or EPM_MODE_LOCKRESYNC */
                }
            }
            break;
        } /* end of case MODE_VERIFY */

        #if ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1) && (EPM_TIMING_SY == 2))
        /**
         *------------------------------------------------------------------------------------------
         *
         * State       : EPM_MODE_VERIFY_EXT
         *
         * Description : This state is only entered by a slave ECU. Salve and master have exact the same
         *               interrupt positions, the slave receives the information with a delay of one
         *               segment. The master position information is corrected and verified with the own
         *               position. If the verification is correct for Epm_ctCrSRevVerify revolutions and
         *               the master's operation mode is EPM_MODE_OK the slave also changes to EPM_MODE_OK.
         *
         * Entry       : EPM_MODE_WAIT
         *
         * Exit        : EPM_MODE_OK
         *               EPM_MODE_WAIT
         *               EPM_MODE_LOCKRESYNC, EPM_MODE_OFSERR
         *
         *------------------------------------------------------------------------------------------
         */
        case EPM_MODE_VERIFY_EXT:
        {
            if ( EPM_HALT_INTERRUPT(numIntTyp) )
            {
                /* No more CrS signal */
                /* Epm_CheckHaltIR(); */
                Epm_ReStart();          /* code of Epm_CheckHaltIR() */
                EpmSeq_SetIniSync();    /* code of Epm_CheckHaltIR() */
                Epm_stReSyncReason_mp = EPM_RESYNC_CRS_ERR_OR_STOP;
                Epm_CheckCtReSync(); /* => Epm_stOpMode = EPM_MODE_WAIT or EPM_MODE_LOCKRESYNC */
            }
            else
            {
                /*  A valid CAN msg is received from the master */
                if ((Epm_HE_stRxCan > 0)            ||     /* A CAN frame received */
                    (Epm_bVerifyStart != FALSE)     ||     /* the first frame may get lost */
                    (Epm_bCanFrameLost == FALSE))          /* CAN frame lost by int. interval chg.*/
                {
                    Epm_bVerifyStart = FALSE;

                    if (Epm_HE_stRxCan > 0)
                    {
                        if (EpmCrS_stSigMode == GAPFOUND)
                        {
                            /* the interrupt position of the master is now the engine position    */
                            /* and will check against the crankshaft position                     */
                            EpmSyn_SetPos( EpmSyn_phiIntExt + EPM_PHIINC);
                        }
                        else
                        {
                            /* The crankshaft GAP is not found. The slave's interrupt position    */
                            /* is correcetd by the difference of the increment counters between   */
                            /* slave and master.                                                  */
                            if (ctIncDiff <= STRT_INTRPT_DST_LOW_N)
                            {
                                EpmSyn_SetPos( EpmSyn_phiIntExt + (EPM_PHIINC * ctIncDiff));
                            }
                        }
                    }

                    else
                    {
                        /* by changing the interrupt type from S_0_START to S_0 the slave can     */
                        /* have one CAN frame lost. This is tolerated here.                       */
                        Epm_bCanFrameLost   = TRUE;

                        /* Restart the revolution counter to get a full verification cycle w/o    */
                        /* any CAN frame loss.                                                    */
                        EpmCrS_StrtRevCnt( &Epm_ctCrSRevVerify);
                    }
                    Epm_phiIntDelay_mp = EpmSyn_phiInt - EpmSeq_phiNxtInt; /* measurement*/
                    /* the master has left the allowed operation modes, go back to EPM_MODE-WAIT  */
                    if ( (Epm_stOpModeExt != EPM_MODE_VERIFY ) &&
                    (Epm_stOpModeExt != EPM_MODE_OK )
                    #if (EPMRRS_SY == 2)
                      && (Epm_stOpModeExt != EPM_MODE_ALE)
                    #endif
                    )
                    {
                        EpmSeq_SetNxtIntRel( EpmSyn_phiInt, EPM_PHI_NEXT_INT_REL );
                        /* EpmSeq_SetIniSync must call behind EpmSeq_SetNxtIntRel, because   */
                        /* EpmSeq_SetNxtIntRel set the EpmSeq_numInt to S_EPM. But the       */
                        /* EpmSeq_numInt must be S_INI and this will be done by the function */
                        /* EpmSeq_SetIniSync */
                        EpmSeq_SetIniSync();
                        /* Epm_stReSyncReason_mp = wrong EPM_OPMODE in slave CPU  */
                        Epm_stOpMode = EPM_MODE_WAIT;
                    }

                    /* if the gap was found and the position is plausible and the position was  */
                    /* not shifted, the synchronization is O.K. */
                    else if( (EpmCrS_stSigMode == GAPFOUND)         &&
                             (EpmSyn_stCrSPos == EPMSYN_FULL_SYNC)  &&
                             ((EpmSyn_stCrSPosErr & EPMSYN_SHIFT_PLAUS) == 0) )
                    {

                        /* check and correction of the slave's cylinder counter */
                        Epm_ctCyl = Epm_ChkSlaveCyl (Epm_ctCyl);
                        EpmSeq_SetNxtInt(); /* set the next static IR position */

                        if (EpmCrS_DiffRevCnt (&Epm_ctCrSRevVerify, EPM_NUM_REV_VERIFY) != FALSE)
                        {
                            /* If the verification cycles are over and the master is in           */
                            /* operation mode EPM_MODE_OK change also to EPM_MODE_OK.             */
                            if (Epm_stOpModeExt == EPM_MODE_OK)
                            {
                                Epm_stOpMode = EPM_MODE_OK;
                            }

                            else
                            {
                                /* Wait another cycle until the master enters EPM_MODE_OK         */
                                EpmCrS_StrtRevCnt( &Epm_ctCrSRevVerify);
                            }
                        }
                    }

                    /* the synchronization still based on the master's camshaft signal */
                    else if( EpmCrS_stSigMode == WAITGAP )
                    {
                        /* check and correction of the slave's cylinder counter */
                        Epm_ctCyl = Epm_ChkSlaveCyl (Epm_ctCyl);
                        EpmSeq_SetNxtInt(); /* set the next static IR position */

                    }
                    /* gap was found, but the position is not plausible to the gap */
                    else
                    {
                        /* lost of synchronization and back to EPM_MODE_WAIT */
                        EpmSeq_SetNxtIntRel( EpmSyn_phiInt, EPM_PHI_NEXT_INT_REL );
                        /* EpmSeq_SetIniSync must call behind EpmSeq_SetNxtIntRel, because   */
                        /* EpmSeq_SetNxtIntRel set the EpmSeq_numInt to S_EPM. But the       */
                        /* EpmSeq_numInt must be S_INI and this will be done by the function */
                        /* EpmSeq_SetIniSync */
                        EpmSeq_SetIniSync();
                        Epm_stReSyncReason_mp = EPM_RESYNC_SHIFT;
                        Epm_CheckCtReSync(); /* => Epm_stOpMode = EPM_MODE_WAIT or EPM_MODE_LOCKRESYNC */
                    }
                }
                else
                {
                    /* loss of master communication, go back to EPM_MODE_WAIT */
                    EpmSeq_SetNxtIntRel( EpmSyn_phiInt, EPM_PHI_NEXT_INT_REL );
                    /* EpmSeq_SetIniSync must call behind EpmSeq_SetNxtIntRel, because            */
                    /* EpmSeq_SetNxtIntRel set the EpmSeq_numInt to S_EPM. But the EpmSeq_numInt  */
                    /* mustbe S_INI and this will be done by the function EpmSeq_SetIniSync       */
                    EpmSeq_SetIniSync();
                    Epm_stReSyncReason_mp = EPM_RESYNC_CANERR;
                    Epm_CheckCtReSync(); /* => Epm_stOpMode = EPM_MODE_WAIT or EPM_MODE_LOCKRESYNC */
                }
            }
            break;
        } /* end of case MODE_VERIFY_EXT */
        #endif  /* ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1) && (EPM_TIMING_SY != 0)) */

        case EPM_MODE_LOCKRESYNC:
        /*------------------------------------------------------------------------------------------
        *
        * State       : EPM_MODE_LOCKRESYNC
        *
        * Description : Too many syncs lost in EPM_MODE_VERIFY. The sync loss counter: Epm_ctReSync
        *               reached its limit Epm_numReSync_C AND the starter is being activated.
        *               (See subroutine Epm_CheckCtReSync)
        *               This state is an special state which is kept until no CrS signal visible for a
        *               calibrated time period (complete engine standstill), 0s...5s.
        *
        * Entry       : EPM_MODE_VERIFY (or EPM_MODE_VERIFY_EXT with M/S systems) via: Epm_CheckCtReSync
        *
        * Exit        : EPM_MODE_BACKUP_CAS or EPM_MODE_BACKUP_CRS backup modes
        *               EPM_MODE_WAIT after Epm_tiLockReSync_C [ms] (max 5000[ms])
        *               without >any< CrS signal interrupt: EpmHCrS_stSigMode = WAITSIG
        *
        *-----------------------------------------------------------------------------------------*/
        {
            if( SrvB_TestSWTmrS16(&Epm_tiLockReSync) ) /* Test if timer was ever started and is running */
            {
                SrvB_StartSWTmrS16(&Epm_tiLockReSync); /* if timer is not already running, start it.  */
                /* For correct measurement with SrvB SW Timer the <SrvB_SWTimerInc10ms_Proc must be */
                /* required (BCC: EPM epm_confdata.xml) and scheduled (os_sched) in 10ms Task.   */
            }

            /* Check for any interrupts to reset or check the timer: */
            if ( EPM_HALT_INTERRUPT(numIntTyp) )     /* if this is again a HALT interrupt */
            {
                Epm_CheckHaltIR();    /* Reason for HALT: either CrS stop or error or start of backup CrS */
                #if (CRS_BACKUP_SY > 0)
                if (EpmBCr_stTmrModeStarted)  /* leave state LOCKRESYNC for backup mode: */
                {
                    SrvB_StopSWTmrS16(&Epm_tiLockReSync);  /* stop the stay-in-lock-re-sync-timer */
                    Epm_ctReSync           = 0;        /* reset Epm_ctReSync  */
                }
                else
                #endif
                {
                    /* HALT-interrupt: there is some CrS signal, the engine is still running: */
                    SrvB_StartSWTmrS16(&Epm_tiLockReSync);   /* start stay-in-lock-re-sync-timer */
                }
            }
            else  /* if this interrupt is <not> the HALT interrupt:  */
            {
                #if ((CAS_BACKUP_SY == 1) || (CAS_BACKUP_SY > 2)) /* test for transition to MODE_BACKUP_CAS */
                nrTestInjMax = EpmBCa_CalcNrTestInjMax();
                if( (Epm_CheckCaSNoError() )          /* at least one CaS without error OR */
                    || (nrTestInjMax == 0))           /* backup mode deactivated */
                #elif (CAS_BACKUP_SY == 2)                        /* test for transition to MODE_BACKUP_CAS */
                if  ( Epm_CheckCaSNoError() )           /* at least one CaS without error */
                #endif
                {
                    #if (EPM_MEASURE_SY > 0) /* copy current timer value to measurement point */
                    Epm_tiLockReSync_mp = SrvB_DiffSWTmrS16(&Epm_tiLockReSync); /* current timer value */
                    #endif
                    EpmSyn_SetPos( EpmSyn_phiInt ); /* Set any engine position for this interrupt */
                    /* Check if Epm_tiLockReSync_C miliseconds are over since entry in this state */
                    if ( (SrvB_DiffSWTmrS16(&Epm_tiLockReSync) >= Epm_tiLockReSync_C)  )
                    {
                        /* transition 11 "back to" MODE_WAIT: */
                        SrvB_StopSWTmrS16(&Epm_tiLockReSync);               /* stop the software timer*/
                        Epm_stOpMode = EPM_MODE_WAIT;                   /* next state is WAIT*/
                        Epm_ctReSync           = 0;                     /* reset Epm_ctReSync */
                        Epm_stReSyncReason_mp = EPM_RESYNC_LOCK_END;    /* set re-sync reason */
                        if( EPM_WAITGAP_INTERRUPT(numIntTyp)            /* 1.interrupt in state WAITGAP */
                        #if (EPM_KEEPDGISYNC_SC == 1)
                          || EPM_KEEPDGISYNC_INTERRUPT(numIntTyp)  /* opt on DGIPOS interrupt */
                        #endif
                          )
                        {
                            /* Enable all Interrupts, the SYNCRO interrupt will enabled if the    */
                            /* next interrupt will programmed */
                            EpmHInt_SetEnableInt( (uint32) (EPMHINT_CRS | EPMHINT_CAS) );
                        }
                        Epm_ProgrammRelInt();
                    }
                    else  /* Still Epm_tiLockReSync <= Epm_tiLockReSync_C */
                    {
                        /* The engine may be still running, start the timer again */
                        SrvB_StartSWTmrS16(&Epm_tiLockReSync);
                        /* set next relative angle synchronous interrupt for 15 teeth (90 degCRS CRS with 60-2CRS) later */
                        /* -> to stay alive as long as any CaS or CrS-signal occurs */
                        EpmSeq_SetNxtIntRel( EpmSyn_phiInt, EPM_PHI_NEXT_INT_REL );
                    }
                }
                #if (CAS_BACKUP_SY > 0)
                else /* all CaS-signals are de.bounced with an error but fortunately a backup-function exists: */
                {
                    /* transition 17 to MODE_BACKUP_CAS */
                    #if ((CAS_BACKUP_SY == 1) || (CAS_BACKUP_SY > 2))
                    EpmBCa_TstInj_Init();
                    #endif
                    SrvB_StopSWTmrS16(&Epm_tiLockReSync);    /*stop the software timer and leave LOCKRESYNC state */
                    /* the current position of the CrS is set as position. With this call
                    * the variable EpmSyn_stCrsPos will change to EPMSYN_FULL_SYNC and the
                    * offset won't be calculated at every new gap of the CrS signal */
                    EpmSyn_SetPos( EpmSyn_phiInt );
                    /* position is correct for test-injections, program first sync-IR   */
                    Epm_ctCyl = EpmSeq_FndFirstInt( EpmSyn_phiInt );
                    Epm_stOpMode = EPM_MODE_BACKUP_CAS; /* switch state machine to CaS-backup mode  */

                    /* combustion test state requested */
                    if (Epm_swtOpModeStgy_C & EPM_SWT_BCA_ONLY_MI_MSK)
                    {
                        /* test-injections only with main-injection */
                        Epm_stCmbTestReq = EPM_CMBTEST;
                    }
                    else
                    {
                        /*  all injections can be released */
                        Epm_stCmbTestReq = EPM_NO_CMBTEST;
                    }
                }
                #endif
            }
            break;
        }  /* end of case MODE_LOCKRESYNC */

        #if (CAS_BACKUP_SY > 0)
        case EPM_MODE_BACKUP_CAS:
        /*------------------------------------------------------------------------------------------
        *
        * State       : EPM_MODE_BACKUP_CAS
        *
        * Description : For DS and GS GDI systems:
        *               In this mode test-injections are programmed to find synchronization. If a test-
        *               injection was programmed on a wrong position EpmSyn_phiOffs will be changed until
        *               synchronization is found
        *
        *               For GS PFI systems: (no direct injection possible)
        *               This state will not be left and double ignition will be switched on
        *               to run without a phase information
        *
        * Entry       : EPM_MODE_WAIT
        *
        * Exit        : EPM_MODE_OK if synchronization found (only DS and GS-GDI systems)
        *               EPM_MODE_WAIT if engine stopped
        *
        *-----------------------------------------------------------------------------------------*/
        {
            if ( EPM_HALT_INTERRUPT(numIntTyp) )
            {
                EpmSeq_ClrResyncUpperLvl(); /* Clear EPMSEQ_RESYNCUPPERLVL_POS in EpmSeq_numIntTyp */
                Epm_CheckHaltIR();          /* Reason for HALT: either CrS error or start of backup CrS */
                Epm_ctReSync        = 0;
                Epm_stCmbTestReq = EPM_NO_CMBTEST;
            }
            else if ( EPM_RESYNCUPPERLVL_INTERRUPT(numIntTyp) )
            {
                Epm_ctCyl = EpmSeq_FndFirstInt( EpmSyn_phiInt ); /* */
                Epm_ctReSync           = 0; /* reset Epm_ctReSync to count a new sync cycle */
                Epm_stReSyncReason_mp  = EPM_RESYNC_UPPERLVL;  /* set resync reason */
            }
            else
            {
               Epm_phiIntDelay_mp  = EpmSyn_phiInt - EpmSeq_phiNxtInt;
               Epm_UpdateCtCyl();   /* update cylinder counter */
               EpmSeq_SetNxtInt();

               #if ((CAS_BACKUP_SY == 1) && (CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1) && (EPM_TIMING_SY == 2))
                    if (Epm_stMSid == CPU_SLAVE_ECU)        /* only for slave ECUs  */
                    {
                        if (Epm_stOpModeExt == EPM_MODE_BACKUP_CAS)
                        {
                           if (EpmCrS_stSigMode == GAPFOUND)
                           {
                               /* As long as master is in backup, do same angel assumption as
                                  master....*/
                               /* the interrupt position of the master is now the engine position    */
                               /* and will check against the crankshaft position                     */
                               EpmSyn_SetPos( EpmSyn_phiIntExt + EPM_PHIINC);
                           }
                           else
                           {
                               /* The crankshaft GAP is not found. The slave's interrupt position    */
                               /* is correcetd by the difference of the increment counters between   */
                               /* slave and master.                                                  */
                               if (ctIncDiff <= EPM_PHI_THREE_INC)
                               {
                                   EpmSyn_SetPos( EpmSyn_phiIntExt + (EPM_PHIINC * ctIncDiff));
                               }
                           }
                           /* calculate cylindercounter for angle assumption MASTER */
                           Epm_ctCyl = EpmSeq_FndFirstInt( EpmSyn_phiIntExt );

                           /* check if this is a slave cylinder */
                           if (HESrv_stRmtInjVlv_CA[Epm_ctCyl] == EPM_SLAVE_CYLINDER)
                           {
                               /* this is a slave cylinder so do also testinjections on slave as
                                  long master is in backup. */
                               Epm_stTestInj = EpmBCa_TstInj();
                           }
                           else
                           {
                               // only for MISRA
                               // do nothing
                           }

                           /* on slave there is no calculation of acceleration and no resynchronisation
                              this is done at master which observes every cylinder
                              At the moment no feedback from slave to master!  */
                        }
                        else if (Epm_stOpModeExt == EPM_MODE_OK)
                        {
                            // master has found position, do also transition to EPM_MODE_OK
                            Epm_stOpMode     = EPM_MODE_OK;
                        }
                        else
                        {
                            // only for MISRA
                            // do nothing

                        }
                    }
                    else   /* this is the master */
                    {
                        // the master does testinjection and acceleration calculation on every
                        // cylinder, cause slave does also test injection. So does not matter if
                        // test injection is on slave or on master
                        // call camshaft backup function
                        Epm_stTestInj = EpmBCa_TstInj();

                        if ( SrvB_GetBit(Epm_stTestInj, RESYNC_POS) != FALSE )
                        {
                            // resynchronisation necessary
                            /* MISRA RULE 37 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
                            EpmSyn_SetPos( (EpmSyn_phiInt +
                                           (sint16)(EPM_PHIMAX / (EPMHCRS_NUMGAP * EPM_NUMCRSREVWCY) )) &
                                            (sint16) EPM_PHIMAXMSK );
                            Epm_ctCyl = EpmSeq_FndFirstInt( EpmSyn_phiInt );
                        }

                        if ( SrvB_GetBit(Epm_stTestInj, SYNC_POS) != FALSE)
                        {
                            // synchronisation found
                            Epm_stCmbTestReq = EPM_NO_CMBTEST;
                            Epm_stOpMode     = EPM_MODE_OK;
                        }
                    }
               #elif ((CAS_BACKUP_SY == 1) || (CAS_BACKUP_SY > 2))  /* actions for backup with test injections: */
               /* call camshaft backup function   */
               Epm_stTestInj = EpmBCa_TstInj();
               if ( SrvB_GetBit(Epm_stTestInj, RESYNC_POS) )
               {
                   /* resynchronisation necessary  program next interrupt at
                     angle offset between two gaps. e.g.: phiInt + 360 degCRS */
                   /* MISRA RULE 37 VIOLATION: overflow is avoided by EPM_PHIMAXMSK */
                   EpmSyn_SetPos( (EpmSyn_phiInt +
                                  (sint16)(EPM_PHIMAX / (EPMHCRS_NUMGAP * EPM_NUMCRSREVWCY) )) &
                                   (sint16) EPM_PHIMAXMSK );
                   #if (CMBTYP_SY == CMBTYP_DS)
                   Epm_ctCyl = EpmSeq_FndFirstInt( EpmSyn_phiInt ); /* update cylinder counter */
                   #else
                   /* Trigger S_Ini via ReSyncUpperLEvel Feature to reset Injection driver but do not reset EPM ! */
                   EpmSeq_ResyncUpperLvl();    /* Set EpmSeq_numIntTyp to ResyncUpperLvl */
                                               /* in order not to reset EPM during next SyncIni */
                   EpmSeq_SetIniSync();        /* Request SyncIni */
                   EpmHCrS_ResyncUpperLvl();   /* Request ResyncUpperLvl interrupt from HW-Driver */
                   #endif /*(CMBTYP_SY == CMBTYP_DS)*/
               }
               /* backup CaS testinjections were successfull, pos is found, transition to MODE_OK: */
               if ( SrvB_GetBit(Epm_stTestInj, SYNC_POS) )
               {
                    Epm_stCmbTestReq = EPM_NO_CMBTEST;
                    Epm_stReSyncReason_mp  = EPM_RESYNC_NORESYNC;
                    Epm_stOpMode     = EPM_MODE_OK;
               }
               #endif /* ((CAS_BACKUP_SY == 1) || (CAS_BACKUP_SY > 2)) */
               /* #else: GS PFI systems without test injection backup  will stay in MODE_BACKUP_CAS */
               /* CaS phase is not searched and found */
               /* System is always running without phase but with double ignition */
            }
            break;
        } /* end of case MODE_BACKUP */
        #endif  /* end of optional MODE_BACKUP_CAS state */

        case EPM_MODE_OK:
        /*------------------------------------------------------------------------------------------
        *
        * State       : EPM_MODE_OK
        *
        * Description : In this state the crankshaft system is checked. The camshaft is not used
        *               to check the synchronization. A upper level resync request is also possible.
        *
        * Entry(transition) : EPM_MODE_VERIFY (3) , EPM_MODE_VERIFY_EXT (20) , EPM_MODE_BACKUP_CAS (7)
        *
        * Exit(transition)  : EPM_MODE_WAIT (4)
        *
        *-----------------------------------------------------------------------------------------*/
        {
            #if ((EPMRRS_SY == 2) && (CRSSENSTYP_SY == 1))
            Epm_stEngPos = TRACKING_ACTUAL_POS; /* ECU knows exactly the position of the engine */
            Epm_stPosDGI = TRUE; /* next sync via DGI position is now possible if sync is lost */
            Epm_stBrknPostDrv = FALSE;
            if (DSM_GetDscPermission(FId_EpmOpMode_DirStLock))
            {
                Epm_stDirstaleReady = EPM_DIRST_READY;
            }
            else
            {
                Epm_stDirstaleReady = EPM_DIRST_NOT_READY;
            }
            #else
            Epm_stDirstaleReady = EPM_DIRST_NOT_READY;
            #endif

            if ( EPM_HALT_INTERRUPT(numIntTyp) )
            {
                EpmSeq_ClrResyncUpperLvl(); /* Clear EPMSEQ_RESYNCUPPERLVL_POS in EpmSeq_numIntTyp */
                Epm_CheckHaltIR();          /* Reason for HALT: CrS error or start of backup CrS */
                Epm_ctReSync           = 0;     /* reset Epm_ctReSync */
            }
            else if ( EPM_RESYNCUPPERLVL_INTERRUPT(numIntTyp) )/* up-level resync, EPM will not resync */
            {
                EpmSeq_ResyncUpperLvl();    /* Do the re-sync upper level */
                Epm_ctCyl = EpmSeq_FndFirstInt( EpmSyn_phiInt ); /* then update cylinder counter */
                Epm_ctReSync           = 0; /* reset Epm_ctReSync to count a new sync cycle */
                Epm_stReSyncReason_mp  = EPM_RESYNC_UPPERLVL;  /* set re-sync reason */
            }
            else /* For all other interrupts: S0, S1, (_START), S_INI, S_EPM, normal operation: */
            {
                Epm_phiIntDelay_mp = EpmSyn_phiInt - EpmSeq_phiNxtInt; /* for measurement only */
                Epm_UpdateCtCyl();      /* update cylinder counter          */
                EpmSeq_SetNxtInt();     /* set the next static IR position  */
            }
            break;
        } /* end of case MODE_OK */

        #if (CRS_BACKUP_SY > 0)
        case EPM_MODE_BACKUP_CRS:
        /**
        *-------------------------------------------------------------------------------------------
        *
        * State       : EPM_MODE_BACKUP_CRS
        *
        * Description : In this mode the CrS-signal was lost. The position is calculated from the
        *               CaS-signal. If the CrS-signal is OK, the system will do a new sync
        *
        * Entry       : EPM_MODE_WAIT
        *
        * Exit        : EPM_MODE_WAIT if engine stops
        *
        *-------------------------------------------------------------------------------------------
        */
        {
            if (EPM_HALT_INTERRUPT(numIntTyp))
            {
                /* enable all interrupts for normal operation */
                EpmHInt_SetEnableInt((uint32)(EPMHINT_CRS | EPMHINT_CAS));
                EpmBCr_stTmrModeStarted = FALSE;
                Epm_ctReSync        = 0;                /* reset Epm_ctReSync */
                Epm_stOpMode        = EPM_MODE_WAIT;    /* transition to MODE_WAIT */
                EpmBCr_Ini();                           /* initialize backup CrS */
            }
            if (EPM_CAS_INTERRUPT(numIntTyp))
            {
                EpmBCr_Pos(&stPos); /* calc the current position, then check the result: */

                if ( SrvB_GetBit(stPos,EPMBCR_POS_NOTPLAUS_POS) ) /* transition 9 to MODE_WAIT */
                {
                    /* enable all interrupts for normal operation */
                    EpmHInt_SetEnableInt((uint32)(EPMHINT_CRS | EPMHINT_CAS));
                    EpmHCrS_StopBkupMode();                   /* stop the backup mode */
                    EpmBCr_stTmrModeStarted = FALSE;
                    Epm_ctReSync        = 0;                  /* reset Epm_ctReSync */
                    Epm_stOpMode        = EPM_MODE_WAIT;      /* transition to MODE_WAIT */
                    EpmBCr_Ini();                           /* initialize backup CrS */
                }
                if ( SrvB_GetBit(stPos, EPMBCR_POS_FIRSTPOS_POS) )
                {
                    EpmSyn_SetPos( EpmBCr_phiPos );
                    Epm_ctCyl = EpmSeq_FndFirstInt(EpmBCr_phiPos );
                }

                if  (SrvB_GetBit(stPos, EPMBCR_POS_PLAUS_POS))
                {
                    /* set the current position from backup-crankshaft as system-position
                    * -> this will change EpmSyn_phiOfs  */
                    EpmSyn_SetPos (EpmBCr_phiPos);
                }

                if (EpmBCr_stIntrCo == EPMBCR_STINTRCO_WAIT)
                {
                    /* This function restores a earlier programmed sync-IR that was overwritten
                    * from a programmed timeout-interrupt or CaS interrupt because of engine
                    * dynamics */
                    EpmSeq_RestoreSyncInt();  /* restore old sync-IR-position */
                }
            } /* end if CaS interrupt only */

            if (EpmBCr_CheckSyncPosReached(EpmSyn_phiInt)  &&      /* with sync found in BCr and   */
                 ((EpmBCr_stIntrCo ==  EPMBCR_STINTRCO_SYNCRO ) ||  /* either only BCR sync interrupt */
                 EPM_CAS_INTERRUPT(numIntTyp) ))                   /* or CaS edge interrupt and BCR int  */
            {
                /* if sync- (or CaS-) interrupt is at sync position: */
                EpmSeq_RestoreNumInt();  /* restore interrupt-type */
                /* Update next Cylinder - the value in EpmSeq_numInt shows the interrupt type at the
                * last sync-IR  */
                Epm_stReSyncReason_mp = EPM_RESYNC_BCR_NORESYNC;  /* sync is OK: reset re-sync reason  */
                Epm_phiIntDelay_mp  = EpmSyn_phiInt - EpmSeq_phiNxtInt;
                Epm_UpdateCtCyl();
                EpmSeq_SetNxtInt();
                /* program next sync-IR - as current position the position of the current sync-
                * IR must be given to the function, because of acceleration of the engine the
                * current position could be too late  */
                /* current IR is sync-IR */
                stSyncIR = TRUE;
            }
            else /* Sync Interrupt that is not at sync position because of CaS edge dynamic*/
            {
                if ( EpmBCr_stIntrCo !=  EPMBCR_STINTRCO_NOPOS )
                {
                    /* the position of the next sync-IR is not reached
                    * because of possible changes of EpmSyn_phiOffs the current programmed IR must
                    * be reprogrammed with the new offset of the angle-system  */
                    EpmSeq_ChgCurrInt();
                }
            } /* end if (CheckSyncPosReached() ) */

            EpmBCr_IntrCo( &stBCr, numIntTyp );  /* update the BCr interrupt coordinator */
            /* evaluate result of interrupt coordinator in stBCr: */
            if ( SrvB_GetBit(stBCr, EPMBCR_INTRCO_RESTART_POS) )
            {
                /* enable all interrupts for normal operation: */
                EpmHInt_SetEnableInt((uint32)(EPMHINT_CRS | EPMHINT_CAS));
                /* the sync was lost - start the system new */
                EpmHCrS_StopBkupMode();
                EpmBCr_stTmrModeStarted = FALSE;
                Epm_ctReSync        = 0;
                Epm_stOpMode        = EPM_MODE_WAIT;
                EpmBCr_Ini();
            }

            if ( SrvB_GetBit(stBCr, EPMBCR_INTRCO_PROGTIMEOUT_POS) )  /* */
            {
                /* program a time out sync-IR */
                EpmSeq_SetTimeoutInt(EpmSyn_phiInt, EpmBCr_phiTimeoutInt_C );
            }

            if (stSyncIR == FALSE)      /* */
            {
                /* the current IR is no sync-IR - the sequence-manager must set numIntTyp
                * EPM-internal to: S_EPM  */
                EpmSeq_NoSyncInt();
            }

            #if (CRS_BACKUP_DYN_SY == 1) /* dynamic correction during start using adapted values */
            if((EpmSeq_numInt == S_0) || (EpmSeq_numInt == S_1))
            {
                EpmBCr_TstInj();  /* trigger test injections during start */
            }
            #endif
            break;
        }  /* end of EPM_MODE_BACKUP_CRS optional state */
        #endif

        default:
        /*------------------------------------------------------------------------------------------
        *
        * State       : default
        *
        * Description : keep state and do nothing if Epm_stOpMode reaches this state
        *               This state cannot be reached via state machine,
        *               only e.g. due to overwriting Epm_stOpMode because of any HW/SW error
        *
        *-----------------------------------------------------------------------------------------*/
        {
            break;
        } /* end of default state */
    } /* end of: switch (Epm_stOpMode) */

    #if ((CMBTYP_SY == CMBTYP_DS) && (EPM_SYNCSLV_SY == 1))
        /* reset the reception for Master/Slave CAN frame
           uncondition at the end, to be ready for next run */
        Epm_HE_stRxCan      = 0;
    #endif

    /**********************************************************************************************/
    /* Update measurement points after Epm_OpMode state machine  */
    /**********************************************************************************************/
    Epm_ctTDCPhys_mp      = Epm_numFireSeg_C[Epm_ctCyl];    /* _mp for physical cylinder counter  */

    /**********************************************************************************************/
    /* Update sync state after Epm_OpMode state machine update                                    */
    /**********************************************************************************************/
    Epm_SetSyncState ();                                    /* update sync state of EPM */

    #if (EPM_TIMING_SY != 0)
    /**********************************************************************************************/
    /* Update Cycle counter for HIGHEND applications Master/Slave or OneBox                       */
    /* In HIGHEND application, the cycle counter will be reseted in the Epm_SwtSeg_Proc           */
    /* In a Master/Slave system the cycle counter must be 0 in SLAVE ECU .                        */
    /* Otherwise EpmCrS_numSeg would show wrong values                                            */
    /**********************************************************************************************/
    #if (EPM_TIMING_SY == 2)
    if( Epm_stMSid == CPU_SLAVE_ECU )
    {
        Epm_ctCycle = 0; /* in SLAVE ECU the schedule sequence starts always with zero */
    }
    else
    #endif
    {
        Epm_ctCycle = 1; /* In HIGHEND applications and in MASTER ECU it starts with one */
        /* for the last segment  */
    }
    #endif
    #if (EPM_STRTWOCAMSFTSIGDETN_SC == 1)
    /* Check for Engine stall and Calculate the no. of CrS Revolutions */
    Epm_SyncLossCdn();
    #endif
} /* end of process: Epm_OpMode_Proc() */
