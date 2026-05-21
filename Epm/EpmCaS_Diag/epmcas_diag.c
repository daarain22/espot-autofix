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
 * camshaft diagnose-system
 *
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "common.h"
#include "epmcas_diag_inf.h"


/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */
#ifndef CMBTYP_SY
#error >>>> 'CMBTYP_SY' not defined!
#endif

#ifndef CMBTYP_DS
#error >>>> 'CMBTYP_DS' not defined!
#endif

#ifndef EPM_SYNCSLV_SY
#error >>>> 'EPM_SYNCSLV_SY' not defined!
#endif

#ifndef EPM_TIMING_SY
#error >>>> 'EPM_TIMING_SY' not defined!
#endif

#ifndef CAS_I1_SY
#error >>>> 'CAS_I1_SY' not defined!
#endif
#ifndef CAS_O1_SY
#error >>>> 'CAS_O1_SY' not defined!
#endif
#ifndef CAS_I2_SY
#error >>>> 'CAS_I2_SY' not defined!
#endif
#ifndef CAS_O2_SY
#error >>>> 'CAS_O2_SY' not defined!
#endif

#ifndef CAMSFT_VARIINTK_SC
#error >>>> 'CAMSFT_VARIINTK_SC' not defined!
#endif
#ifndef CAMSFT_VARIOUTL_SC
#error >>>> 'CAMSFT_VARIOUTL_SC' not defined!
#endif

#ifndef EPM_NUMCRSREVWCY
#error >>>> 'EPM_NUMCRSREVWCY' not defined!
#endif

#ifndef CAS_DIAG_SY
#error >>>> 'CAS_DIAG_SY' not defined!
#endif

#ifndef EPM_DIAGSPC_SY
#error >>>> 'EPM_DIAGSPC_SY' not defined!
#endif

#ifndef CASTYP_SY
#error >>>> 'CASTYP_SY' not defined!
#endif

#ifndef EPM_STRTWOCAMSFTSIGDETN_SC
#error >>>> 'EPM_STRTWOCAMSFTSIGDETN_SC' not defined!
#endif


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */
/**  states for EpmCaS_stSPC */
enum
{
    SPC_DIAG_OFF,
    SPC_DIAG_RUNNING,
    SPC_DIAG_WAIT
};

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */
__PRAGMA_USE__epm__nsync__RAM__x8__START
static bool EpmCaS_stDiagStopCondition;
static uint8 EpmCaS_stDiagModeInt;
__PRAGMA_USE__epm__nsync__RAM__x8__END


__PRAGMA_USE__epm__nsync__RAM__x8__START
#if ((CAMSFT_VARIINTK_SC == 0) && (CAMSFT_VARIOUTL_SC == 0) && ((CASTYP_SY == 5) || (CASTYP_SY == 0)))
// make a copy of the application value to save resources
static uint8 EpmCaS_numEdgeTolInt;
#else
static uint8 EpmCaS_flgSwtSnglEdgeTolInt;
#endif
static bool EpmCaS_stDiagErrChgd;
__PRAGMA_USE__epm__nsync__RAM__x8__END

__PRAGMA_USE__epm__nsync__RAM__x16__START
static uint16 EpmCaS_numErrSigOkInt;
static uint16 EpmCaS_numErrSigDefInt;
static uint16 EpmCaS_numNoSigDefInt;
__PRAGMA_USE__epm__nsync__RAM__x16__END


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__HighSpeed__START
LOCAL_INLINE bool EpmCaS_DiagChckPatmat2Nosig(enum EpmHCaS_numCaS_t numCaS, sint16 ctEdgeDiff);
LOCAL_INLINE bool EpmCaS_DiagChckPatmat2Ctedge(enum EpmHCaS_numCaS_t numCaS);
LOCAL_INLINE bool EpmCaS_DiagChckCtedge2Patmat(enum EpmHCaS_numCaS_t numCaS);

LOCAL_INLINE bool EpmCaS_DiagChckErr2Stop(enum EpmHCaS_numCaS_t numCaS);

LOCAL_INLINE void EpmCaS_DiagDSMReport(void);
LOCAL_INLINE void EpmCaS_DiagSetErrState(enum EpmHCaS_numCaS_t numCaS);

#if ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3))
LOCAL_INLINE void EpmCaS_SPCInit(enum EpmHCaS_numCaS_t ctCaS);
LOCAL_INLINE void EpmCaS_DSMSPC(void);
#endif

__PRAGMA_USE__CODE__epm__HighSpeed__END

/**
 ***************************************************************************************************
 * init camshaft diagnostic system
 *
 * Type: Ini-Process
 *
 * The process initializes the camshaft diagnostic system in case of system init.
 *
 ***************************************************************************************************
 */
void EpmCaS_Diag_Proc_IniEnd(void)
{
    enum EpmHCaS_numCaS_t ctCaS;

    /* reset each camshaft */
    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
    {
        EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_OFF;
        EpmCaS_stDiagErr[ctCaS] = EPMCAS_DIAG_AMBI;
#if ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3))
        EpmCaS_SPCInit(ctCaS);
#endif
    }

    EpmCaS_stDiagStopCondition = FALSE;

    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(&EpmCaS_bActivatePatmat, FALSE, sizeof(EpmCaS_bActivatePatmat));

#if (EPM_STRTWOCAMSFTSIGDETN_SC == 1)
    /* Initialize the error plausibility check */
    EpmCaS_stErrPlaus = 0;
    EpmCaS_stErrPlausSyncn = 0;
    EpmCaS_bClrStrtErrDetn = FALSE;
#endif
#if (CAS_DIAG_SY == 0 || CAS_DIAG_SY == 1)
#if(CAS_I1_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_I1] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSI1NoSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif

#if(CAS_O1_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_O1] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSO1NoSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif

#if(CAS_I2_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_I2] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSI2NoSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if(CAS_O2_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_O2] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSO2NoSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#endif
#if (CAS_DIAG_SY == 2 || CAS_DIAG_SY == 3)
#if(CAS_I1_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_I1] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSI1NoSigMax,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
        DSM_RepCheck(   DFC_EpmCaSI1NoSigMin,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if(CAS_O1_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_O1] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSO1NoSigMax,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
        DSM_RepCheck(   DFC_EpmCaSO1NoSigMin,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if(CAS_I2_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_I2] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSI2NoSigMax,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
        DSM_RepCheck(   DFC_EpmCaSI2NoSigMin,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if(CAS_O2_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_O2] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSO2NoSigMax,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
        DSM_RepCheck(   DFC_EpmCaSO2NoSigMin,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#endif
#if(CAS_I1_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_I1] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSI1ErrSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if(CAS_O1_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_O1] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSO1ErrSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if(CAS_I2_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_I2] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSI2ErrSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if(CAS_O2_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_O2] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSO2ErrSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3))
#if (CAS_I1_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_I1] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSI1SPC,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if (CAS_O1_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_O1] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSO1SPC,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if (CAS_I2_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_I2] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSI2SPC,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if (CAS_O2_SY == 1)
    if(EpmCaS_stSnsrDeActvn[CAS_O2] == TRUE)
    {
        DSM_RepCheck(   DFC_EpmCaSO2SPC,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#endif
}
/**
 ***************************************************************************************************
 * init camshaft diagnostic system
 *
 * Type: SyncIni-Process
 *
 * The process initializes the camshaft diagnostic system in case of system init and
 * loss of synchronization.
 ***************************************************************************************************
 */
void EpmCaS_Diag_Proc_SyncIni(void)
{
    /* make a copy of the application value to global variable to save runtime resources */
    EpmCaS_numErrSigOkInt = EpmCaS_numErrSigOk_C;
    EpmCaS_numErrSigDefInt = EpmCaS_numErrSigDef_C;
    EpmCaS_numNoSigDefInt = EpmCaS_numNoSigDef_C;

#if ((CAMSFT_VARIINTK_SC == 0) && (CAMSFT_VARIOUTL_SC == 0) && ((CASTYP_SY == 5) || (CASTYP_SY == 0)))
    EpmCaS_numEdgeTolInt = EpmCaS_numEdgeTol_C;
#else
    EpmCaS_flgSwtSnglEdgeTolInt = EpmCaS_flgSwtSnglEdgeTol_C;
#endif

    EpmCaS_stDiagModeInt = EpmCaS_stDiagMode_C;
}

#if (CMBTYP_SY == 1 )
/**
 ***************************************************************************************************
 * Reinitialize Stop camshaft diagnostic system
 *
 * Type: ReIni_Process
 *
 * The process Reinitialize the camshaft diagnostic system in aborted postdrive
 ***************************************************************************************************
 */
void EpmCaS_Diag_Proc_ReIni(void)
{
    EpmCaS_bCaSDiagflgClr = TRUE;
}

#endif
/***************************************************************************************************
 * reset diagnostic system
 * initialise again
 ***************************************************************************************************
 */
void EpmCaS_Diag_fcmclr(void)
{
    if (
        FALSE
#if ((CAS_I1_SY == 1) && ((CAS_DIAG_SY == 0) || (CAS_DIAG_SY == 1)))
        || DFES_DFCClrRequest(DFC_EpmCaSI1NoSig)
#endif
#if ((CAS_I1_SY == 1) && ((CAS_DIAG_SY == 2) || (CAS_DIAG_SY == 3)))
        || DFES_DFCClrRequest(DFC_EpmCaSI1NoSigMax) || DFES_DFCClrRequest(DFC_EpmCaSI1NoSigMin)
#endif
#if ((CAS_O1_SY == 1) && ((CAS_DIAG_SY == 0) || (CAS_DIAG_SY == 1)))
        || DFES_DFCClrRequest(DFC_EpmCaSO1NoSig)
#endif
#if ((CAS_O1_SY == 1) && ((CAS_DIAG_SY == 2) || (CAS_DIAG_SY == 3)))
        || DFES_DFCClrRequest(DFC_EpmCaSO1NoSigMax) || DFES_DFCClrRequest(DFC_EpmCaSO1NoSigMin)
#endif
#if ((CAS_I2_SY == 1) && ((CAS_DIAG_SY == 0) || (CAS_DIAG_SY == 1)))
        || DFES_DFCClrRequest(DFC_EpmCaSI2NoSig)
#endif
#if ((CAS_I2_SY == 1) && ((CAS_DIAG_SY == 2) || (CAS_DIAG_SY == 3)))
        || DFES_DFCClrRequest(DFC_EpmCaSI2NoSigMax) || DFES_DFCClrRequest(DFC_EpmCaSI2NoSigMin)
#endif
#if ((CAS_O2_SY == 1) && ((CAS_DIAG_SY == 0) || (CAS_DIAG_SY == 1)))
        || DFES_DFCClrRequest(DFC_EpmCaSO2NoSig)
#endif
#if ((CAS_O2_SY == 1) && ((CAS_DIAG_SY == 2) || (CAS_DIAG_SY == 3)))
        || DFES_DFCClrRequest(DFC_EpmCaSO2NoSigMax) || DFES_DFCClrRequest(DFC_EpmCaSO2NoSigMin)
#endif
#if (CAS_I1_SY == 1)
        || DFES_DFCClrRequest(DFC_EpmCaSI1ErrSig)
#endif
#if (CAS_O1_SY == 1)
        || DFES_DFCClrRequest(DFC_EpmCaSO1ErrSig)
#endif
#if (CAS_I2_SY == 1)
        || DFES_DFCClrRequest(DFC_EpmCaSI2ErrSig)
#endif
#if (CAS_O2_SY == 1)
        || DFES_DFCClrRequest(DFC_EpmCaSO2ErrSig)
#endif
#if ((CAS_I1_SY == 1) && ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3)))
        || DFES_DFCClrRequest(DFC_EpmCaSI1SPC)
#endif
#if ((CAS_O1_SY == 1) && ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3)))
        || DFES_DFCClrRequest(DFC_EpmCaSO1SPC)
#endif
#if ((CAS_I2_SY == 1) && ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3)))
        || DFES_DFCClrRequest(DFC_EpmCaSI2SPC)
#endif
#if ((CAS_O2_SY == 1) && ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3)))
        || DFES_DFCClrRequest(DFC_EpmCaSO2SPC)
#endif
    )  /* clear request for DFC_EpmCaS is present */
    {
        EpmCaS_bCaSDiagflgClr = TRUE;    /* internal states must be reset */
    }
}


/**
 ***************************************************************************************************
 * process for camshaft diagnostic system
 *
 * Type: Process
 *
 * The process checks the camshaft signal for timeout, errors and defects. It is called in angle
 * synchronous tasks.
 *
 ***************************************************************************************************
 */
void EpmCaS_Diag_Proc(void)
{

    EpmHCaS_stBufCtr_t CaSBuf;
    sint16 ctEdgeNew;
    sint16 ctEdgeDiff;
    enum EpmHCaS_numCaS_t ctCaS;
    bool GenPermission;
    bool FIdPermission;
    bool BufPermission;
    bool OffCondition;

    if (EpmCaS_bCaSDiagflgClr)/* clear request for DFC_EpmCaSErr */
    {
        /* reset each camshaft */
        for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
        {
            EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_OFF;
            EpmCaS_stDiagErr[ctCaS] = EPMCAS_DIAG_AMBI;
#if ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3))
            EpmCaS_SPCInit(ctCaS);
#endif
        }
        EpmCaS_stDiagStopCondition = FALSE;
        /* MISRA RULE 86 VIOLATION: return value not needed */
        SrvB_MemFill(&EpmCaS_bActivatePatmat, FALSE, sizeof(EpmCaS_bActivatePatmat));

        EpmCaS_bCaSDiagflgClr = FALSE;/* -> new clear request could be detected */
    }
    else/* diagnose won't be done if fcmclr-bit set */
    {
        //**********************************************************************************************
        //* Start diagnosis checks
        //* skip diagnosis if:
        //*    - GAP is not found
        //*    - for slave-ECU's at master/slave systems
        //**********************************************************************************************
        GenPermission = (bool)((EpmCrS_stSigMode == GAPFOUND)
#if ((CMBTYP_SY == CMBTYP_DS) && (EPM_TIMING_SY == 2) && (EPM_SYNCSLV_SY == 1))    // Master/slave w. calibratable sync via CAN:
                               // diagnosis runs always on master or on slave when camshaft signal is used for syncronization
                               && ((Epm_stMSid != CPU_SLAVE_ECU) || (Epm_swtSyncSlv_C == 0))
#endif
                              );

        for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
        {
            switch(ctCaS)
            {
#if (CAS_I1_SY == 1)
            case CAS_I1:
            {
                FIdPermission = DSM_GetDscPermission(FId_EpmCaSDiagI1);
                break;
            }
#endif
#if (CAS_O1_SY == 1)
            case CAS_O1:
            {
                FIdPermission = DSM_GetDscPermission(FId_EpmCaSDiagO1);
                break;
            }
#endif
#if (CAS_I2_SY == 1)
            case CAS_I2:
            {
                FIdPermission = DSM_GetDscPermission(FId_EpmCaSDiagI2);
                break;
            }
#endif
#if (CAS_O2_SY == 1)
            case CAS_O2:
            {
                FIdPermission = DSM_GetDscPermission(FId_EpmCaSDiagO2);
                break;
            }
#endif
            default:
            {
                FIdPermission = FALSE;
                break;
            }
            }

#if (EPM_STRTWOCAMSFTSIGDETN_SC == 1)
            /* call EpmCaS_NoSigCaSErrPlaus */
            /* Check for no camshaft signal error */

            if((EpmCaS_stDiag[ctCaS] != EPMCAS_DIAG_OFF) &&
                    (EpmCaS_ctErrSig[ctCaS] > 0) &&
                    (EpmCaS_stDiagErr[ctCaS] != EPMCAS_DIAG_ERRSIG))
            {
                SrvB_SetBit(EpmCaS_stErrPlausSyncn, 0);
            }
            else
            {
                //do nothing
            }

            if((EpmCaS_stDiag[ctCaS] != EPMCAS_DIAG_OFF) &&
                    (EpmCaS_ctNoSig[ctCaS] > 0) &&
                    (EpmCaS_stDiagErr[ctCaS] != EPMCAS_DIAG_NOSIG))
            {
                SrvB_SetBit(EpmCaS_stErrPlausSyncn, 1);
            }
            else
            {
                //do nothing
            }
#endif

            BufPermission = EpmHCaS_PrepBuf( ctCaS, &CaSBuf );
            if(BufPermission)
            {
                //**********************************************************************************
                // Get new, old, difference and current value of camshaft edges
                //**********************************************************************************
                ctEdgeNew = EpmHCaS_GetCtEdge(&CaSBuf);
                /* MISRA RULE 37 VIOLATION: overflow is avoided by EPMHCAS_EDGECNT_MAX */
                ctEdgeDiff = ((ctEdgeNew - EpmCaS_ctEdgeLst[ctCaS])  & EPMHCAS_EDGECNT_MAX);

                EpmCaS_ctEdgeLst[ctCaS] = ctEdgeNew;
            }
            else
            {
                ctEdgeDiff = 0;
            }
            EpmCaS_numCurrEdge[ctCaS] += ctEdgeDiff;
            /*The number of edges may be wrong after initialization. This is OK, because the diagnosis
            is in EPMCAS_DIAG_OFF state, where the number of edges is not used*/

            if((Epm_stOpMode == EPM_MODE_OK) &&
                    (EpmCaS_stDiagModeInt > 0)
              )
            {
                EpmCaS_stDiagStopCondition = TRUE;
                //stop diagnosis for the camshaft where an error was detected
            }
            else
            {
                //do nothing
            }


            OffCondition=((GenPermission==FALSE) || (FIdPermission==FALSE) || (BufPermission==FALSE)
                          || (EpmCaS_stSnsrDeActvn[ctCaS] == TRUE));

            switch(EpmCaS_stDiag[ctCaS])
            {
            case EPMCAS_DIAG_OFF:
            {
                EpmCaS_ctSigOk[ctCaS] = 0;
                EpmCaS_ctErrSig[ctCaS] = 0;
                EpmCaS_ctNoSig[ctCaS] = 0;
#if ((CAS_DIAG_SY >= 2)&&(ECU_GENR_SY ==6 || ECU_GENR_SY == 3 || ECU_GENR_SY == 2))
                EpmCaS_cntrNoSigLvl[ctCaS] = 0;
#endif
                if(!OffCondition)
                {
                    EpmCaS_stSegFault[ctCaS] = FALSE;
                    EpmCrS_StrtRevCnt(&EpmCaS_ctRevNoSig[ctCaS]);
                    EpmCrS_StrtRevCnt(&EpmCaS_ctRevSig[ctCaS]);
                    /* init EpmCaS_cntrEdgeLstCyc[ctCaS] with the correct number of edges before pattern matching is activated */
                    EpmCaS_cntrEdgeLstCyc[ctCaS] = EpmCaS_numSegSerLst[ctCaS] + 1;
                    EpmCaS_numCurrEdge[ctCaS] = 0;
                    EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_PATMAT;
                }

                break;
            }
            case EPMCAS_DIAG_PATMAT:
            {
                if(OffCondition)
                {
                    EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_OFF;
                }
                else
                {
                    if(EpmCaS_DiagChckErr2Stop(ctCaS))
                    {
                        EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_STOP;
                    }
                    else if(EpmCaS_DiagChckPatmat2Nosig(ctCaS, ctEdgeDiff))
                    {
                        EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_NO_SIG;
                    }
                    else if(EpmCaS_DiagChckPatmat2Ctedge(ctCaS))
                    {
                        EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_CTEDGE;
                    }
                    else
                    {
                        //do nothing
                    }
                }
                break;
            }
            case EPMCAS_DIAG_CTEDGE:
            {
                if(OffCondition)
                {
                    EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_OFF;
                }
                else
                {
                    if(EpmCaS_DiagChckCtedge2Patmat(ctCaS))
                    {
                        EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_PATMAT;
                    }
                }
                break;
            }
            case EPMCAS_DIAG_NO_SIG:
            {
                if(OffCondition)
                {
                    EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_OFF;
                }
                else
                {
                    if(EpmCaS_DiagChckErr2Stop(ctCaS))
                    {
                        EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_STOP;
                    }
                    else
                    {
                        if(ctEdgeDiff > 0)
                        {
                            EpmCaS_ctSigOk[ctCaS]   = 0;
                            EpmCaS_ctErrSig[ctCaS]  = 0;
                            EpmCaS_ctNoSig[ctCaS]   = 0;
                            EpmCaS_stSegFault[ctCaS] = FALSE;
#if ((CAS_DIAG_SY >= 2)&&(ECU_GENR_SY ==6 || ECU_GENR_SY == 3 || ECU_GENR_SY == 2))
                            EpmCaS_cntrNoSigLvl[ctCaS] = 0;
#endif
                            EpmCrS_StrtRevCnt(&EpmCaS_ctRevNoSig[ctCaS]);
                            EpmCrS_StrtRevCnt(&EpmCaS_ctRevSig[ctCaS]);
                            EpmCaS_cntrEdgeLstCyc[ctCaS] = EpmCaS_numCurrEdge[ctCaS];
                            EpmCaS_numCurrEdge[ctCaS] = 0;
                            EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_PATMAT;
                        }
                    }
                }
                break;
            }
            case EPMCAS_DIAG_STOP:
            {
                if(!EpmCaS_stDiagStopCondition)
                {
                    EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_OFF;
                }
                break;
            }
            default:
            {
                EpmCaS_stDiag[ctCaS] = EPMCAS_DIAG_OFF;
                break;
            }
            }
            EpmCaS_DiagSetErrState(ctCaS);

            /**********************************************************************************************/
            /* Sensor Polarity Check */
            /**********************************************************************************************/
#if ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3))
            EpmCaS_SPC(ctCaS);
#endif

        }
#if (EPM_STRTWOCAMSFTSIGDETN_SC == 1)
        /* set bit 2 of EpmCaS_stErrPlausSyncn based on the engine speed */
        #if((ECU_GENR_SY == 6) && (EPM_VAR_SY == 1) && (CMBTYP_SY == CMBTYP_DS))
        if(Epm_nEng10ms >= SwSADa_nEngMaxThd)
        #else
        if(Epm_nEng10ms >= StSys_nEngMaxThd)
        #endif /* endif ((ECU_GENR_SY == 6) && (EPM_VAR_SY == 1) && (CMBTYP_SY == CMBTYP_DS))*/
        {
            SrvB_SetBit(EpmCaS_stErrPlausSyncn, 2);
        }
        else
        {
            // do nothing
        }
        /* reset the error condition */
        if(EpmCaS_bClrStrtErrDetn)
        {
            EpmCaS_stErrPlausSyncn = 0;
        }
        else
        {
            //do nothing
        }
#endif

        /* report DSM DFC states only if there was a change done to these states to save runtime resources */
        if(EpmCaS_stDiagErrChgd)
        {
            EpmCaS_DiagDSMReport();

            /* Set EpmCaS_stDiagErrChgd to FALSE to disable report DSM state. EpmCaS_stDiagErrChgd is
               used to reduce the frequency of DSM state reporting to save runtime resources */
            EpmCaS_stDiagErrChgd = FALSE;
        }

        /**********************************************************************************************/
        /* Sensor Polarity Check DSM reporting*/
        /**********************************************************************************************/
#if ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3))
        EpmCaS_DSMSPC();
#endif
    }

}

/**
 ***************************************************************************************************
 * process for camshaft error plausibility check and confirmation
 *
 * Type: Process
 *
 * The process checks the camshaft signal for plausibility. It is called every 100ms.
 *
 ***************************************************************************************************
 */
#if (EPM_STRTWOCAMSFTSIGDETN_SC == 1)
void EpmCaS_Diag_100ms_Proc(void)
{
    /* start error detection */
    EpmCaS_stErrPlaus = (EpmCaS_stErrPlaus | (EpmCaS_stErrPlausSyncn & 0x07));

    SrvB_PutBit(EpmCaS_stErrPlaus, 3, Epm_stOpModeTrans02);

    SrvB_PutBit(EpmCaS_stErrPlaus, 4, (Epm_cntrSyncRev <=  EpmCaS_cntrSyncErrThres_C));

    if(((EpmCaS_stErrPlaus & EpmCaS_swtStrtErrDetnEnblMsk_C) == EpmCaS_swtStrtErrDetnEnblMsk_C) && (Epm_nEng10ms == 0))
    {
        SrvB_SetBit(EpmCaS_stErrPlaus, 7);
    }
    else
    {
        // do nothing
    }

    /* reset error detection */
    if(((Epm_stOpMode == EPM_MODE_OK) || (Epm_stOpMode == EPM_MODE_BACKUP_CAS)) || (EpmCaS_swtStrtErrDetnEnblMsk_C == 0xFF))
    {
        EpmCaS_bClrStrtErrDetn = TRUE;
    }
    else
    {
        // do nothing
    }

    if(EpmCaS_bClrStrtErrDetn)
    {
        EpmCaS_stErrPlaus = 0;
    }
    else
    {
        // do nothing
    }

    if(Epm_nEng10ms == 0)
    {
        EpmCaS_bClrStrtErrDetn = FALSE;
        EpmCaS_stErrPlaus = (EpmCaS_stErrPlaus & (uint8)0x80) ;
        EpmCaS_stErrPlausSyncn = 0;
    }
    else
    {
        // do nothing
    }

}
#endif
/**
***************************************************************************************************
* Handle transition between evaluation of pattern matching results to no signal mode
*
*
* /param numCaS: number of camshaft that is checked for edge failures
* /param ctEdgeDiff: number of new camshaft edges since last synchro
* /return:
* /retval: TRUE if transition allowed
***************************************************************************************************
*/
LOCAL_INLINE bool EpmCaS_DiagChckPatmat2Nosig(enum EpmHCaS_numCaS_t numCaS, sint16 ctEdgeDiff)
{
    bool retval;
    retval = FALSE;
    if(ctEdgeDiff > 0)
    {
        //******************************************************************************
        //* Edge counter has changed since last check. Reset debounce counter
        //******************************************************************************
        EpmCaS_ctNoSig[numCaS] = 0;
#if ((CAS_DIAG_SY >= 2)&&(ECU_GENR_SY ==6 || ECU_GENR_SY == 3 || ECU_GENR_SY == 2))
        EpmCaS_cntrNoSigLvl[numCaS] = 0;
#endif
        EpmCrS_StrtRevCnt(&EpmCaS_ctRevNoSig[numCaS]);
    }
    else
    {
        //******************************************************************************
        //* Edge counter has not changed since last working cycle. Add crankshaft increments to
        //* EpmCaS_ctNoSig[ctCaS] if it is below calibrated level EpmCaS_numNoSigDef_C
        //* and check the result again against level EpmCaS_numNoSigDef_C. If this level
        //* is reached now, a no-signal-error for this camshaft is set. Otherwise in
        //* case of reached level nothing is done so that EpmCaS_ctNoSig[ctCaS] is
        //* frozen.
        //******************************************************************************
        if(EpmCaS_stDiagErr[numCaS] != EPMCAS_DIAG_NOSIG)
        {
#if ((CAS_DIAG_SY >= 2)&&(ECU_GENR_SY == 3 || ECU_GENR_SY == 2 ||ECU_GENR_SY == 6))
            EpmCaS_ReadPortLvl(numCaS);
#endif
            if(EpmCrS_DiffRevCnt(&EpmCaS_ctRevNoSig[numCaS], EPM_NUMCRSREVWCY))
            {
                EpmCrS_StrtRevCnt(&EpmCaS_ctRevNoSig[numCaS]);
                EpmCaS_ctNoSig[numCaS] += (uint16)(EPM_NUMCRSREVWCY * EPMHCRS_NUMINC);
                //**********************************************************************************
                //* Reset the healing debounce counter.
                //**********************************************************************************
                EpmCaS_ctSigOk[numCaS] = 0;
                EpmCrS_StrtRevCnt(&EpmCaS_ctRevSig[numCaS]);
                EpmCaS_cntrEdgeLstCyc[numCaS] = EpmCaS_numCurrEdge[numCaS];
                EpmCaS_numCurrEdge[numCaS] = 0;
                EpmCaS_stSegFault[numCaS] = FALSE;
            }
        }
        else
        {
			EpmSyn_ResetSigTab(numCaS);
            retval = TRUE;
        }
    }

    return(retval);
}


/**
***************************************************************************************************
* Handle transition between evaluation of pattern matching results to count edges mode
*
*
* /param numCaS: number of camshaft that is checked for edge failures
* /return:
* /retval: TRUE if transition allowed
***************************************************************************************************
*/
LOCAL_INLINE bool EpmCaS_DiagChckPatmat2Ctedge(enum EpmHCaS_numCaS_t numCaS)
{
    bool retval = FALSE;

#if (!((CAMSFT_VARIINTK_SC == 0) && (CAMSFT_VARIOUTL_SC == 0)&&((CASTYP_SY == 5) || (CASTYP_SY == 0))))
    uint8 stActEdge = EpmHCaS_stActEdge[numCaS];
#endif

    //**************************************************************************************
    //* check result of pattern matching
    //**************************************************************************************
    if((EpmSyn_stCaSPos[numCaS] == EPMSYN_WRONG_SEG_LEN) ||
            (EpmSyn_stCaSPos[numCaS] == EPMSYN_SIGTAB_END) ||
            (EpmSyn_stCaSPos[numCaS] == EPMSYN_SIGTAB_SEQ) ||
            (EpmSyn_stCaSPos[numCaS] == EPMSYN_EXCEED_TOLC)
      )
    {
        //**********************************************************************************
        //* A fault is detected by pattern matching, set the camshaft fault flag
        //**********************************************************************************

        EpmCaS_stSegFault[numCaS] = TRUE;

        //**********************************************************************************
        //* Reset the healing debounce counter.
        //**********************************************************************************
        EpmCaS_ctSigOk[numCaS] = 0;
        //reset signal table
        EpmSyn_ResetSigTab(numCaS);
    }
    if(EpmCrS_DiffRevCnt(&EpmCaS_ctRevSig[numCaS], EPM_NUMCRSREVWCY))
    {
        if(EpmCaS_stSegFault[numCaS] == FALSE)
        {
            //**********************************************************************************
            //* Increment healing debounce counter
            //**********************************************************************************
            if( EpmCaS_stDiagErr[numCaS] != EPMCAS_DIAG_OK)
            {
                EpmCaS_ctSigOk[numCaS]    += (uint16)(EPM_NUMCRSREVWCY * EPMHCRS_NUMINC);
            }
            else
            {
#if ((CAMSFT_VARIINTK_SC == 0) && (CAMSFT_VARIOUTL_SC == 0) && ((CASTYP_SY == 5) || (CASTYP_SY == 0)))
                if((EpmCaS_numCurrEdge[numCaS] > ((EpmCaS_numSegSerLst[numCaS] + 1) + EpmCaS_numEdgeTolInt)) ||
                        (EpmCaS_numCurrEdge[numCaS] < ((EpmCaS_numSegSerLst[numCaS] + 1) - EpmCaS_numEdgeTolInt))
                  )
#else
                if((((EpmCaS_flgSwtSnglEdgeTolInt == 0) || /* single edge tolerance for systems with camshaft control deactivated */
                        (stActEdge != EPMCAS_DETECTBOTHEDGES)) && /* single edge tolerance for systems with impulse camshaft trigger wheel deactivated */
                        (EpmCaS_numCurrEdge[numCaS] != (EpmCaS_numSegSerLst[numCaS] + 1))
                   )

                        ||

                        ((EpmCaS_flgSwtSnglEdgeTolInt != 0) && /* single edge tolerance for systems with camshaft control activated */
                         (stActEdge == EPMCAS_DETECTBOTHEDGES) && /* single edge tolerance only for systems with rising and falling edge detection */
                         ((EpmCaS_numCurrEdge[numCaS] > ((EpmCaS_numSegSerLst[numCaS] + 1) + 1)) ||
                          (EpmCaS_numCurrEdge[numCaS] < ((EpmCaS_numSegSerLst[numCaS] + 1) - 1)) ||
                          ((EpmCaS_numCurrEdge[numCaS] == ((EpmCaS_numSegSerLst[numCaS] + 1) + 1)) && (EpmCaS_cntrEdgeLstCyc[numCaS] == ((EpmCaS_numSegSerLst[numCaS] + 1)+ 1))) ||
                          ((EpmCaS_numCurrEdge[numCaS] == ((EpmCaS_numSegSerLst[numCaS] + 1) - 1)) && (EpmCaS_cntrEdgeLstCyc[numCaS] == ((EpmCaS_numSegSerLst[numCaS] + 1)- 1)))
                         )
                        )
                  ) // end if
#endif

                {
                    /* EPMCAS_DIAG_CTEDGE error detection condition fulfilled -> retval = FALSE -> continue pattern matching */
                }
                else
                {
                    retval = TRUE;	/* ctedge error detection condition not fulfilled -> go to EPMCAS_DIAG_CTEDGE */
#if ((CAS_DIAG_SY >= 2)&&(ECU_GENR_SY == 3 || ECU_GENR_SY == 2 ||ECU_GENR_SY == 6))
                    /* RQONE00391118 - MDG1: A24409 - Einfuhrung Min und Max Fehler fur NW-Diagnose (Teil2) (Epm)*/
                    /* Problem is during transistion from PATMAT->CTEGDE the last debounced value are frozen */
                    /* workaround solution to reset the Port level signal debouncing */
                    EpmCaS_cntrNoSigLvl[numCaS] = 0;
#endif
                }
            }
            EpmCaS_ctErrSig[numCaS] = 0;
        }
        else
        {
            //**********************************************************************************
            //* Increment debounce counter
            //**********************************************************************************
            if( EpmCaS_stDiagErr[numCaS] != EPMCAS_DIAG_ERRSIG)
            {
                EpmCaS_ctErrSig[numCaS]    += (uint16)(EPM_NUMCRSREVWCY * EPMHCRS_NUMINC);
            }
        }
        EpmCrS_StrtRevCnt(&EpmCaS_ctRevSig[numCaS]);
        EpmCaS_cntrEdgeLstCyc[numCaS] = EpmCaS_numCurrEdge[numCaS];
        EpmCaS_numCurrEdge[numCaS]   = 0;
        EpmCaS_stSegFault[numCaS] = FALSE;
    }
    return(retval);
}


/**
***************************************************************************************************
* Handle transition between evaluation of pattern matching results to count edges mode
*
*
* /param numCaS: number of camshaft that is checked for edge failures
* /return:
* /retval: TRUE if transition allowed
***************************************************************************************************
*/
LOCAL_INLINE bool EpmCaS_DiagChckCtedge2Patmat(enum EpmHCaS_numCaS_t numCaS)
{
    bool retval = FALSE;

#if (!((CAMSFT_VARIINTK_SC == 0) && (CAMSFT_VARIOUTL_SC == 0)&&((CASTYP_SY == 5) || (CASTYP_SY == 0))))
    uint8 stActEdge = EpmHCaS_stActEdge[numCaS];
#endif

    if((EpmCrS_DiffRevCnt(&EpmCaS_ctRevSig[numCaS], EPM_NUMCRSREVWCY)) || EpmCaS_bActivatePatmat[numCaS])
    {
#if ((CAMSFT_VARIINTK_SC == 0) && (CAMSFT_VARIOUTL_SC == 0) && ((CASTYP_SY == 5) || (CASTYP_SY == 0)))
        if((EpmCaS_numCurrEdge[numCaS] > ((EpmCaS_numSegSerLst[numCaS] + 1) + EpmCaS_numEdgeTolInt)) ||
                (EpmCaS_numCurrEdge[numCaS] < ((EpmCaS_numSegSerLst[numCaS] + 1) - EpmCaS_numEdgeTolInt)) ||
                EpmCaS_bActivatePatmat[numCaS] /* Force pattern matching */
          )
#else
        if((((EpmCaS_flgSwtSnglEdgeTolInt == 0) || /* single edge tolerance for systems with camshaft control deactivated */
                (stActEdge != EPMCAS_DETECTBOTHEDGES)) && /* single edge tolerance for systems with impulse camshaft trigger wheel deactivated */
                (EpmCaS_numCurrEdge[numCaS] != (EpmCaS_numSegSerLst[numCaS] + 1))
           )

                ||

                ((EpmCaS_flgSwtSnglEdgeTolInt != 0) && /* single edge tolerance for systems with camshaft control activated */
                 (stActEdge == EPMCAS_DETECTBOTHEDGES) && /* single edge tolerance only for systems with rising and falling edge detection */
                 ((EpmCaS_numCurrEdge[numCaS] > ((EpmCaS_numSegSerLst[numCaS] + 1)+ 1)) ||
                  (EpmCaS_numCurrEdge[numCaS] < ((EpmCaS_numSegSerLst[numCaS] + 1)- 1)) ||
                  ((EpmCaS_numCurrEdge[numCaS] == ((EpmCaS_numSegSerLst[numCaS] + 1)+ 1)) && (EpmCaS_cntrEdgeLstCyc[numCaS] == ((EpmCaS_numSegSerLst[numCaS] + 1)+ 1))) ||
                  ((EpmCaS_numCurrEdge[numCaS] == ((EpmCaS_numSegSerLst[numCaS] + 1)- 1)) && (EpmCaS_cntrEdgeLstCyc[numCaS] == ((EpmCaS_numSegSerLst[numCaS] + 1)- 1)))
                 )
                )

                ||

                EpmCaS_bActivatePatmat[numCaS] /* Force pattern matching */
          ) // end if
#endif
        {
            EpmCaS_bActivatePatmat[numCaS] = FALSE;
            EpmCaS_ctSigOk[numCaS] = 0;
            EpmCaS_ctErrSig[numCaS] = 0;
            EpmCaS_ctNoSig[numCaS] = 0;
#if ((CAS_DIAG_SY >= 2)&&(ECU_GENR_SY ==6 || ECU_GENR_SY == 3 || ECU_GENR_SY == 2 ))
            EpmCaS_cntrNoSigLvl[numCaS] = 0;
#endif
            EpmCaS_stSegFault[numCaS] = FALSE;
            EpmCrS_StrtRevCnt(&EpmCaS_ctRevNoSig[numCaS]);
            retval = TRUE;
        }
        EpmCrS_StrtRevCnt(&EpmCaS_ctRevSig[numCaS]);
        EpmCaS_cntrEdgeLstCyc[numCaS] = EpmCaS_numCurrEdge[numCaS];
        EpmCaS_numCurrEdge[numCaS] = 0;
    }
    return(retval);
}

/**
***************************************************************************************************
* Handle transition between evaluation of pattern matching results to count edges mode
*
* /param numCaS: number of camshaft that is checked for edge failures
* /retval: TRUE if transition allowed
***************************************************************************************************
*/
LOCAL_INLINE bool EpmCaS_DiagChckErr2Stop(enum EpmHCaS_numCaS_t numCaS)
{
    bool retval = FALSE;
    if(EpmCaS_stDiagStopCondition &&
            ((EpmCaS_stDiagErr[numCaS] == EPMCAS_DIAG_ERRSIG) ||
             (EpmCaS_stDiagErr[numCaS] == EPMCAS_DIAG_NOSIG)))
    {
        retval = TRUE;
    }
    else
    {
        retval = FALSE;
    }
    return(retval);
}

/**
***************************************************************************************************
* State machine for error states
*
* /param numCaS: number of camshaft that is checked for edge failures
* /return:
* /retval:
***************************************************************************************************
*/
LOCAL_INLINE void EpmCaS_DiagSetErrState(enum EpmHCaS_numCaS_t numCaS)
{
    switch(EpmCaS_stDiagErr[numCaS])
    {
    case EPMCAS_DIAG_AMBI:
    {
        if(EpmCaS_ctSigOk[numCaS] >= EpmCaS_numErrSigOkInt)
        {
            EpmCaS_stDiagErr[numCaS] = EPMCAS_DIAG_OK;
            EpmCaS_stDiagErrChgd = TRUE;
        }
        else if(EpmCaS_ctErrSig[numCaS] >= EpmCaS_numErrSigDefInt)
        {
            EpmCaS_stDiagErr[numCaS] = EPMCAS_DIAG_ERRSIG;
            EpmCaS_stDiagErrChgd = TRUE;
        }
        else if(EpmCaS_ctNoSig[numCaS] >= EpmCaS_numNoSigDefInt)
        {
            EpmCaS_stDiagErr[numCaS] = EPMCAS_DIAG_NOSIG;
            EpmCaS_stDiagErrChgd = TRUE;
#if ((CAS_DIAG_SY >= 2)&&(ECU_GENR_SY ==6 || ECU_GENR_SY == 3 || ECU_GENR_SY == 2 ))
            if (EpmCaS_cntrNoSigLvl[numCaS]> 0)
            {
                EpmCaS_stCaSLvl[numCaS] = TRUE;
            }
            else
            {
                EpmCaS_stCaSLvl[numCaS] = FALSE;
            }
#elif (CAS_DIAG_SY == 2 || CAS_DIAG_SY == 3)
            EpmCaS_stCaSLvl[numCaS] = EpmHCaS_GetCurLev(numCaS);
#endif


        }
        else
        {
            /* Nothing to be done */
        }
        break;
    }

    case EPMCAS_DIAG_OK:
    {
        if(EpmCaS_ctSigOk[numCaS] < EpmCaS_numErrSigOkInt)
        {
            EpmCaS_stDiagErr[numCaS] = EPMCAS_DIAG_AMBI;
        }
        break;
    }
    case EPMCAS_DIAG_ERRSIG:
    {
        if(EpmCaS_ctErrSig[numCaS] < EpmCaS_numErrSigDefInt)
        {
            EpmCaS_stDiagErr[numCaS] = EPMCAS_DIAG_AMBI;
        }
        if(EpmCaS_ctNoSig[numCaS] >= EpmCaS_numNoSigDefInt)
        {
            EpmCaS_stDiagErr[numCaS] = EPMCAS_DIAG_NOSIG;
            EpmCaS_stDiagErrChgd = TRUE;
#if ((CAS_DIAG_SY >= 2)&&(ECU_GENR_SY ==6 || ECU_GENR_SY == 3 || ECU_GENR_SY == 2 ))
            if (EpmCaS_cntrNoSigLvl[numCaS]> 0)
            {
                EpmCaS_stCaSLvl[numCaS] = TRUE;
            }
            else
            {
                EpmCaS_stCaSLvl[numCaS] = FALSE;
            }
#elif (CAS_DIAG_SY == 2 || CAS_DIAG_SY == 3)
            EpmCaS_stCaSLvl[numCaS] = EpmHCaS_GetCurLev(numCaS);
#endif

        }
        break;
    }
    case EPMCAS_DIAG_NOSIG:
    {
        if(EpmCaS_ctNoSig[numCaS] < EpmCaS_numNoSigDefInt)
        {
            EpmCaS_stDiagErr[numCaS] = EPMCAS_DIAG_AMBI;
        }
        break;
    }
    default:
    {
        EpmCaS_stDiagErr[numCaS] = EPMCAS_DIAG_AMBI;
        break;
    }
    }
}


/**
***************************************************************************************************
* Report computed results to the DSM
*
*
* /return:
* /retval:
***************************************************************************************************
*/
LOCAL_INLINE void EpmCaS_DiagDSMReport(void)
{
#if (CAS_I1_SY == 1)
#if (CAS_DIAG_SY == 0 || CAS_DIAG_SY == 1)
    if(EpmCaS_stDiagErr[CAS_I1] == EPMCAS_DIAG_NOSIG)
    {
        DSM_RepCheck(   DFC_EpmCaSI1NoSig,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    else
    {
        DSM_RepCheck(   DFC_EpmCaSI1NoSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif //(CAS_DIAG_SY == 0 || CAS_DIAG_SY == 1)

#if (CAS_DIAG_SY == 2 || CAS_DIAG_SY == 3)
    if(EpmCaS_stDiagErr[CAS_I1] == EPMCAS_DIAG_NOSIG)
    {
        if(EpmCaS_stCaSLvl[CAS_I1] == 1)
        {
            DSM_RepCheck(   DFC_EpmCaSI1NoSigMax,
                            DSM_FAULT_PERCENT_100,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_100,
                            0                           );
            DSM_RepCheck(   DFC_EpmCaSI1NoSigMin,
                            DSM_FAULT_PERCENT_00,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_00,
                            0                           );
        }
        else
        {
            DSM_RepCheck(   DFC_EpmCaSI1NoSigMax,
                            DSM_FAULT_PERCENT_00,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_00,
                            0                           );
            DSM_RepCheck(   DFC_EpmCaSI1NoSigMin,
                            DSM_FAULT_PERCENT_100,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_100,
                            0                           );
        }
    }
    else
    {
        DSM_RepCheck(   DFC_EpmCaSI1NoSigMax,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
        DSM_RepCheck(   DFC_EpmCaSI1NoSigMin,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif //(CAS_DIAG_SY == 2 || CAS_DIAG_SY == 3)

    if(EpmCaS_stDiagErr[CAS_I1] == EPMCAS_DIAG_ERRSIG)
    {
        DSM_RepCheck(   DFC_EpmCaSI1ErrSig,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    else
    {
        DSM_RepCheck(   DFC_EpmCaSI1ErrSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif //(CAS_I1_SY == 1)

#if (CAS_O1_SY == 1)
#if (CAS_DIAG_SY == 0 || CAS_DIAG_SY == 1)
    if(EpmCaS_stDiagErr[CAS_O1] == EPMCAS_DIAG_NOSIG)
    {
        DSM_RepCheck(   DFC_EpmCaSO1NoSig,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    else
    {
        DSM_RepCheck(   DFC_EpmCaSO1NoSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif //(CAS_DIAG_SY == 0 || CAS_DIAG_SY == 1)

#if (CAS_DIAG_SY == 2 || CAS_DIAG_SY == 3)
    if(EpmCaS_stDiagErr[CAS_O1] == EPMCAS_DIAG_NOSIG)
    {
        if(EpmCaS_stCaSLvl[CAS_O1] == 1)
        {
            DSM_RepCheck(   DFC_EpmCaSO1NoSigMax,
                            DSM_FAULT_PERCENT_100,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_100,
                            0                           );
            DSM_RepCheck(   DFC_EpmCaSO1NoSigMin,
                            DSM_FAULT_PERCENT_00,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_00,
                            0                           );
        }
        else
        {
            DSM_RepCheck(   DFC_EpmCaSO1NoSigMax,
                            DSM_FAULT_PERCENT_00,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_00,
                            0                           );
            DSM_RepCheck(   DFC_EpmCaSO1NoSigMin,
                            DSM_FAULT_PERCENT_100,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_100,
                            0                           );
        }
    }
    else
    {
        DSM_RepCheck(   DFC_EpmCaSO1NoSigMax,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
        DSM_RepCheck(   DFC_EpmCaSO1NoSigMin,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif //(CAS_DIAG_SY == 2 || CAS_DIAG_SY == 3)

    if(EpmCaS_stDiagErr[CAS_O1] == EPMCAS_DIAG_ERRSIG)
    {
        DSM_RepCheck(   DFC_EpmCaSO1ErrSig,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    else
    {
        DSM_RepCheck(   DFC_EpmCaSO1ErrSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif //(CAS_O1_SY == 1)

#if (CAS_I2_SY == 1)
#if (CAS_DIAG_SY == 0 || CAS_DIAG_SY == 1)
    if(EpmCaS_stDiagErr[CAS_I2] == EPMCAS_DIAG_NOSIG)
    {
        DSM_RepCheck(   DFC_EpmCaSI2NoSig,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    else
    {
        DSM_RepCheck(   DFC_EpmCaSI2NoSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif //(CAS_DIAG_SY == 0 || CAS_DIAG_SY == 1)

#if (CAS_DIAG_SY == 2 || CAS_DIAG_SY == 3)
    if(EpmCaS_stDiagErr[CAS_I2] == EPMCAS_DIAG_NOSIG)
    {
        if(EpmCaS_stCaSLvl[CAS_I2] == 1)
        {
            DSM_RepCheck(   DFC_EpmCaSI2NoSigMax,
                            DSM_FAULT_PERCENT_100,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_100,
                            0                           );
            DSM_RepCheck(   DFC_EpmCaSI2NoSigMin,
                            DSM_FAULT_PERCENT_00,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_00,
                            0                           );
        }
        else
        {
            DSM_RepCheck(   DFC_EpmCaSI2NoSigMax,
                            DSM_FAULT_PERCENT_00,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_00,
                            0                           );
            DSM_RepCheck(   DFC_EpmCaSI2NoSigMin,
                            DSM_FAULT_PERCENT_100,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_100,
                            0                           );
        }
    }
    else
    {
        DSM_RepCheck(   DFC_EpmCaSI2NoSigMax,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
        DSM_RepCheck(   DFC_EpmCaSI2NoSigMin,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif //(CAS_DIAG_SY == 2 || CAS_DIAG_SY == 3)

    if(EpmCaS_stDiagErr[CAS_I2] == EPMCAS_DIAG_ERRSIG)
    {
        DSM_RepCheck(   DFC_EpmCaSI2ErrSig,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    else
    {
        DSM_RepCheck(   DFC_EpmCaSI2ErrSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif //(CAS_I2_SY == 1)

#if (CAS_O2_SY == 1)
#if (CAS_DIAG_SY == 0 || CAS_DIAG_SY == 1)
    if(EpmCaS_stDiagErr[CAS_O2] == EPMCAS_DIAG_NOSIG)
    {
        DSM_RepCheck(   DFC_EpmCaSO2NoSig,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    else
    {
        DSM_RepCheck(   DFC_EpmCaSO2NoSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif //(CAS_DIAG_SY == 0 || CAS_DIAG_SY == 1)

#if (CAS_DIAG_SY == 2 || CAS_DIAG_SY == 3)
    if(EpmCaS_stDiagErr[CAS_O2] == EPMCAS_DIAG_NOSIG)
    {
        if(EpmCaS_stCaSLvl[CAS_O2] == 1)
        {
            DSM_RepCheck(   DFC_EpmCaSO2NoSigMax,
                            DSM_FAULT_PERCENT_100,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_100,
                            0                           );
            DSM_RepCheck(   DFC_EpmCaSO2NoSigMin,
                            DSM_FAULT_PERCENT_00,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_00,
                            0                           );
        }
        else
        {
            DSM_RepCheck(   DFC_EpmCaSO2NoSigMax,
                            DSM_FAULT_PERCENT_00,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_00,
                            0                           );
            DSM_RepCheck(   DFC_EpmCaSO2NoSigMin,
                            DSM_FAULT_PERCENT_100,
                            DSM_TST_READY,
                            DSM_DEBOUNCE_PERCENT_100,
                            0                           );
        }
    }
    else
    {
        DSM_RepCheck(   DFC_EpmCaSO2NoSigMax,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
        DSM_RepCheck(   DFC_EpmCaSO2NoSigMin,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif //(CAS_DIAG_SY == 2 || CAS_DIAG_SY == 3)

    if(EpmCaS_stDiagErr[CAS_O2] == EPMCAS_DIAG_ERRSIG)
    {
        DSM_RepCheck(   DFC_EpmCaSO2ErrSig,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    else
    {
        DSM_RepCheck(   DFC_EpmCaSO2ErrSig,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif //(CAS_O2_SY == 1)
}


#if ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3))
/**
 ***************************************************************************************************
 * function initializes the SPC functionality
 *
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCaS_SPCInit(enum EpmHCaS_numCaS_t ctCaS)
{
    EpmCaS_ctDiagSPC[ctCaS] = 0;
    EpmCaS_tiWaitSPC[ctCaS] = 0;
    EpmCaS_stDiagSPC[ctCaS] = EPMCAS_DIAG_PENDING;
    EpmCaS_stSPC[ctCaS] = SPC_DIAG_OFF;
}
#endif


#if ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3))
/**
 ***************************************************************************************************
 * function does DSM entry for polarity error
 *
 * \param void
 ***************************************************************************************************
 */
LOCAL_INLINE void EpmCaS_DSMSPC(void)
{
    /*--------------------------------------------------------------------------------------------*/
    /* fault path handling of error "Sensor Polatrity Check"  DFC_EpmCrSSPC                       */
    /*--------------------------------------------------------------------------------------------*/
#if (CAS_I1_SY == 1)
    if(EpmCaS_stDiagSPC[CAS_I1] == EPMCAS_DIAG_SET)
    {
        DSM_RepCheck(   DFC_EpmCaSI1SPC,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if(EpmCaS_stDiagSPC[CAS_I1] == EPMCAS_DIAG_HEAL)
    {
        DSM_RepCheck(   DFC_EpmCaSI1SPC,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if (CAS_O1_SY == 1)
    if(EpmCaS_stDiagSPC[CAS_O1] == EPMCAS_DIAG_SET)
    {
        DSM_RepCheck(   DFC_EpmCaSO1SPC,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if(EpmCaS_stDiagSPC[CAS_O1] == EPMCAS_DIAG_HEAL)
    {
        DSM_RepCheck(   DFC_EpmCaSO1SPC,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if (CAS_I2_SY == 1)
    if(EpmCaS_stDiagSPC[CAS_I2] == EPMCAS_DIAG_SET)
    {
        DSM_RepCheck(   DFC_EpmCaSI2SPC,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if(EpmCaS_stDiagSPC[CAS_I2] == EPMCAS_DIAG_HEAL)
    {
        DSM_RepCheck(   DFC_EpmCaSI2SPC,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
#if (CAS_O2_SY == 1)
    if(EpmCaS_stDiagSPC[CAS_O2] == EPMCAS_DIAG_SET)
    {
        DSM_RepCheck(   DFC_EpmCaSO2SPC,
                        DSM_FAULT_PERCENT_100,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_100,
                        0                           );
    }
    if(EpmCaS_stDiagSPC[CAS_O2] == EPMCAS_DIAG_HEAL)
    {
        DSM_RepCheck(   DFC_EpmCaSO2SPC,
                        DSM_FAULT_PERCENT_00,
                        DSM_TST_READY,
                        DSM_DEBOUNCE_PERCENT_00,
                        0                           );
    }
#endif
}
#endif


#if ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3))
/**
 ***************************************************************************************************
 * function calculates the enable condition for sensor polarity check
 *
 ***************************************************************************************************
 */
bool EpmCaS_SPCEnableCond(enum EpmHCaS_numCaS_t ctCaS)
{
    bool retval = FALSE;
    bool FIdPermission;

    switch(ctCaS)
    {
#if (CAS_I1_SY == 1)
    case CAS_I1:
    {
        FIdPermission = DSM_GetDscPermission(FId_EpmCaSDiagI1);
        break;
    }
#endif
#if (CAS_O1_SY == 1)
    case CAS_O1:
    {
        FIdPermission = DSM_GetDscPermission(FId_EpmCaSDiagO1);
        break;
    }
#endif
#if (CAS_I2_SY == 1)
    case CAS_I2:
    {
        FIdPermission = DSM_GetDscPermission(FId_EpmCaSDiagI2);
        break;
    }
#endif
#if (CAS_O2_SY == 1)
    case CAS_O2:
    {
        FIdPermission = DSM_GetDscPermission(FId_EpmCaSDiagO2);
        break;
    }
#endif
    default:
    {
        FIdPermission = FALSE;
        break;
    }
    }

    if((FIdPermission) &&                                                       // CrS fault conditions
            ((Epm_nEng > EpmCaS_nMinSPC_C) && (Epm_nEng < EpmCaS_nMaxSPC_C)) &&      // nEng condition
            ((EngDa_tEng > EpmCaS_tMinSPC_C) && (EngDa_tEng < EpmCaS_tMaxSPC_C)) &&   // tEng condition
            (EpmCaS_stSnsrDeActvn[ctCaS] == FALSE))
    {
        retval = TRUE;
    }

    return(retval);
}
#endif


#if ((EPM_DIAGSPC_SY == 2) || (EPM_DIAGSPC_SY == 3))
/**
 ***************************************************************************************************
 * function does sensor polarity check
 *
 ***************************************************************************************************
 */
void EpmCaS_SPC(enum EpmHCaS_numCaS_t ctCaS)
{
    EpmHSPC_Check_Status_t stSPC = 255;
    EpmHSPC_Check_SensorIds_t numSpcSensor = EPMHSPC_CHECK_SENSORS_LAST_E;

    switch(ctCaS)
    {
#if (CAS_I1_SY == 1)
    case CAS_I1:
        numSpcSensor = EPMHSPC_CAS_I1;
        break;
#endif
#if (CAS_O1_SY == 1)
    case CAS_O1:
        numSpcSensor = EPMHSPC_CAS_O1;
        break;
#endif
#if (CAS_I2_SY == 1)
    case CAS_I2:
        numSpcSensor = EPMHSPC_CAS_I2;
        break;
#endif
#if (CAS_O2_SY == 1)
    case CAS_O2:
        numSpcSensor = EPMHSPC_CAS_O2;
        break;
#endif
    default:
        numSpcSensor = EPMHSPC_CHECK_SENSORS_LAST_E;
        break;
    }

    switch(EpmCaS_stSPC[ctCaS])
    {
    case SPC_DIAG_OFF:
    {
        if(EpmCaS_SPCEnableCond(ctCaS))
        {
            EpmHSPC_Check_Start(numSpcSensor);
            EpmCaS_stSPC[ctCaS] = SPC_DIAG_RUNNING;
        }
    }
    break;

    case SPC_DIAG_RUNNING:
    {
        if(EpmCaS_SPCEnableCond(ctCaS))
        {
            stSPC = EpmHSPC_Check_GetStatus(numSpcSensor);

            switch(stSPC)
            {
            case EPMHSPC_CHECK_STATUS_RUNNING_E:
                break;

            case EPMHSPC_CHECK_STATUS_POLARITY_OK_E:
            {
                if(EpmCaS_ctDiagSPC[ctCaS] < EpmCaS_numHealSPC_C)
                {
                    EpmCaS_ctDiagSPC[ctCaS] = 0;
                    EpmCaS_stDiagSPC[ctCaS] = EPMCAS_DIAG_HEAL;
                }
                else
                {
                    EpmCaS_ctDiagSPC[ctCaS] -= EpmCaS_numHealSPC_C;
                    EpmCaS_stDiagSPC[ctCaS] = EPMCAS_DIAG_DEBHEAL;
                }

                EpmCaS_stSPC[ctCaS] = SPC_DIAG_WAIT;
            }
            break;

            case EPMHSPC_CHECK_STATUS_POLARITY_INVERTED_E:
            {
                if(EpmCaS_ctDiagSPC[ctCaS] < EpmCaS_numMaxSPC_C)
                {
                    EpmCaS_ctDiagSPC[ctCaS] += EpmCaS_numSetSPC_C;

                    if(EpmCaS_ctDiagSPC[ctCaS] >= EpmCaS_numMaxSPC_C)
                    {
                        EpmCaS_ctDiagSPC[ctCaS] = EpmCaS_numMaxSPC_C;
                        EpmCaS_stDiagSPC[ctCaS] = EPMCAS_DIAG_SET;
                    }
                    else
                    {
                        EpmCaS_stDiagSPC[ctCaS] = EPMCAS_DIAG_DEBSET;
                    }
                }
                EpmCaS_stSPC[ctCaS] = SPC_DIAG_WAIT;
            }
            break;

            case EPMHSPC_CHECK_STATUS_IDLE_E:
            case EPMHSPC_CHECK_STATUS_ABORTED_E:
            default:
            {
                EpmCaS_SPCInit(ctCaS);
            }
            break;
            }
        }
        else
        {
            // Environmental conditions have changed, abort diagnosis
            EpmHSPC_Check_Abort(numSpcSensor);
            EpmCaS_stSPC[ctCaS] = SPC_DIAG_WAIT;
        }
    }
    break;

    case SPC_DIAG_WAIT:
    {
        if(EpmCaS_tiWaitSPC[ctCaS] < EpmCaS_tiWaitSPC_C)
        {
            EpmCaS_tiWaitSPC[ctCaS]++;
        }
        else
        {
            EpmCaS_tiWaitSPC[ctCaS] = 0;
            EpmCaS_stSPC[ctCaS] = SPC_DIAG_OFF;
        }
    }
    break;

    default:
    {
        EpmCaS_SPCInit(ctCaS);
    }
    break;
    }

    EpmCaS_retValSPC_mp[ctCaS] = stSPC;
}
#endif

/**
 ***************************************************************************************************
 * function activates an additional transition from CTEDGE->PATMAT
 *
 ***************************************************************************************************
 */
void EpmCaS_ActivatePatmat(enum EpmHCaS_numCaS_t numCaS)
{
    EpmCaS_bActivatePatmat[numCaS] = TRUE;
}
#if ((CAS_DIAG_SY >= 2)&&((ECU_GENR_SY == 3) || (ECU_GENR_SY == 2) || (ECU_GENR_SY == 6)))
void EpmCaS_ReadPortLvl(enum EpmHCaS_numCaS_t numCaS)
{
#if (ECU_GENR_SY == 6)
    rba_IoSigDio_idSignal_tu16 Signal_I_D;
    rba_IoSigDio_stSignal_tu8 ReadportLvl; /*  Read the port pin level */
#endif
#if ((ECU_GENR_SY == 2) ||(ECU_GENR_SY == 3))
    Dio_Signal_t	Signal_I_D;
#endif
#if (ECU_GENR_SY == 6)
    ReadportLvl = rba_IoSigDio_stIdle_e;   /* Initialize to zero */
#endif

#if (ECU_GENR_SY == 6)
    switch(numCaS)
    {
#if (CAS_I1_SY == 1)
    case CAS_I1:
    {
        /* Get the signal ID for First Inlet Camshaft */
        Signal_I_D = rba_IoSigDioConf_rba_IoSigDio_Signal_EpmCaSI1_I_D;
        break;
    }
#endif
#if (CAS_O1_SY == 1)
    case CAS_O1:
    {

        Signal_I_D = rba_IoSigDioConf_rba_IoSigDio_Signal_EpmCaSO1_I_D;

        break;
    }
#endif
#if (CAS_I2_SY==1)
    case CAS_I2:
    {
        /* Get the signal ID for second Inlet Camshaft */

        Signal_I_D = rba_IoSigDioConf_rba_IoSigDio_Signal_EpmCaSI2_I_D;

        break;
    }
#endif
#if (CAS_O2_SY == 1)
    case CAS_O2:
    {
        /* Get the signal ID for second Outlet Camshaft */

        Signal_I_D = rba_IoSigDioConf_rba_IoSigDio_Signal_EpmCaSO2_I_D;
        break;
    }
#endif
    default:
    {

        /* this code should never be reached for any cam shaft configuration during run time*/
        Signal_I_D = rba_IoSigDioConf_rba_IoSigDio_Signal_EpmCaSI1_I_D;

        break;
    }
    }

    if(E_OK == rba_IoSigDio_Get( Signal_I_D, &ReadportLvl))
    {
        /*
        Read the signal level and store in variable ReadportLvl
        ReadportLvl ==> 1 ==> Signal Pin level is high
        ReadportLvl ==> 0 ==> Signal Pin level is Low
         */
        if (rba_IoSigDio_stActive_e == ReadportLvl)
        {
            EpmCaS_cntrNoSigLvl[numCaS] = EpmCaS_cntrNoSigLvl[numCaS] + 1 ;
        }
        else
        {
            EpmCaS_cntrNoSigLvl[numCaS] = EpmCaS_cntrNoSigLvl[numCaS] - 1 ;
        }
    }
    else /* Index is not valid so retain the previous value of the counter */
    {

    }

#else
    /*
    Read the Port Pin Level
    Dio_Get() returns True ==> Port Pin level is High
    Dio_Get() returns False ==> Port Pin level is Low
    */
    switch(numCaS)
    {
#if (CAS_I1_SY == 1)
    case CAS_I1:
    {
        /* Get the signal ID for First Inlet Camshaft */
        if (Dio_Get(EpmCaSI1_I_D))
        {
            EpmCaS_cntrNoSigLvl[numCaS] = EpmCaS_cntrNoSigLvl[numCaS] + 1 ;
        }
        else
        {
            EpmCaS_cntrNoSigLvl[numCaS] = EpmCaS_cntrNoSigLvl[numCaS] - 1 ;
        }
        break;
    }
#endif
#if (CAS_O1_SY == 1)
    case CAS_O1:
    {
        /* Get the signal ID for First Outlet Camshaft */
        if (Dio_Get(EpmCaSO1_I_D))
        {
            EpmCaS_cntrNoSigLvl[numCaS] = EpmCaS_cntrNoSigLvl[numCaS] + 1 ;
        }
        else
        {
            EpmCaS_cntrNoSigLvl[numCaS] = EpmCaS_cntrNoSigLvl[numCaS] - 1 ;
        }
        break;

    }
#endif
#if (CAS_I2_SY==1)
    case CAS_I2:
    {
        /* Get the signal ID for First Outlet Camshaft */
        if (Dio_Get(EpmCaSI2_I_D))
        {
            EpmCaS_cntrNoSigLvl[numCaS] = EpmCaS_cntrNoSigLvl[numCaS] + 1 ;
        }
        else
        {
            EpmCaS_cntrNoSigLvl[numCaS] = EpmCaS_cntrNoSigLvl[numCaS] - 1 ;
        }
        break;
    }
#endif
#if (CAS_O2_SY == 1)
    case CAS_O2:
    {
        /* Get the signal ID for First Outlet Camshaft */
        if (Dio_Get(EpmCaSO2_I_D))
        {
            EpmCaS_cntrNoSigLvl[numCaS] = EpmCaS_cntrNoSigLvl[numCaS] + 1 ;
        }
        else
        {
            EpmCaS_cntrNoSigLvl[numCaS] = EpmCaS_cntrNoSigLvl[numCaS] - 1 ;
        }
        break;
    }
#endif
    default:
    {

        /* Nothing to be done */

        break;
    }

    }

#endif

}

#endif

