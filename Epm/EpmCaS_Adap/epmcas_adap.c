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

#include "common.h"
#include "epmcas_adap_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#ifndef POSTDRV_SOFTRST_SY
    #error >>>> 'POSTDRV_SOFTRST_SY' not defined!
#endif

#ifndef CMBTYP_SY
    #error >>>> 'CMBTYP_SY' not defined!
#endif

#ifndef CMBTYP_GS
    #error >>>> 'CMBTYP_GS' not defined!
#endif

 #ifndef EPM_PHIMAX
    #error >>>> 'EPM_PHIMAX' not defined!
#endif

#ifndef EPM_PHIMAXMSK
    #error >>>> 'EPM_PHIMAXMSK' not defined!
#endif

#ifndef NUMCASMAX
    #error >>>> 'NUMCASMAX' not defined!
#endif

#ifndef EPM_SYNCSLV_SY
    #error >>>> 'EPM_SYNCSLV_SY' not defined!
#endif

#ifndef CAMSFT_VARIINTK_SC
    #error >>>> 'CAMSFT_VARIINTK_SC' not defined!
#endif
#ifndef CAMSFT_VARIOUTL_SC
    #error >>>> 'CAMSFT_VARIOUTL_SC' not defined!
#endif

#ifndef CAS_DIAG_SY
    #error >>>> 'CAS_DIAG_SY' not defined!
#endif

#ifndef CAMSFT_ADPNCLB_SC
    #error >>>> 'CAMSFT_ADPNCLB_SC' not defined!
#endif

#ifndef CAS_I1_SY
    #error >>>> 'CAS_I1_SY' not defined!
#endif
#ifndef CAS_I2_SY
    #error >>>> 'CAS_I2_SY' not defined!
#endif
#ifndef CAS_O1_SY
    #error >>>> 'CAS_O1_SY' not defined!
#endif
#ifndef CAS_O2_SY
     #error >>>> 'CAS_O2_SY' not defined!
#endif
#ifndef CAS_ADAP_SY
    #error >>>> 'CAS_ADAP_SY' not defined!
#elif ((CAS_ADAP_SY < 0) || (CAS_ADAP_SY > 3))
    #error >>>> 'CAS_ADAP_SY' is outside of range 0 .. 3!
#endif
#if (CAS_ADAP_SY == 0)
    #error >>>> 'CAS_ADAP_SY' must be set to >=1 or remove variant EpmCaS_Adap from make!
#endif

#if (CAS_ADAP_SY >= 2) && (CAS_DIAG_SY == 0)
    #error >>>> 'CAS_ADAP_SY' is set to >= 2, CAS_DIAG_SY must be set to > 0 to enable offset diagnosis
#endif

#ifndef HEM_SY
    #error >>>> 'HEM_SY' not defined!
#endif

#ifndef EPMCAS_REFADPNTSTR_SC
    #error >>>> 'EPMCAS_REFADPNTSTR_SC' not defined!
#endif

#ifndef ECU_GENR_SY
    #error >>>> 'ECU_GENR_SY' not defined!
#endif

#ifndef QCKSTRTSPCVERS_SC
    #error >>>> 'QCKSTRTSPCVERS_SC' not defined!
#endif

/** substate-machine for camshaft adaptation in state EPMCAS_STFULLADAP */
enum EpmCaS_stAdapChk_t
{
    EPMCAS_FULL_NOCHK,      //* No check of adaptation is done, e.g. camshaft position is moved */
    EPMCAS_FULL_CHK         //* check of adaptation (fine adaptation) is running */
};

/* defines for camshaft-adaptation */
#define EPMCAS_NUMADAPTRIES     10000   // maximum number of loops for adaptation cycles
#define EPMCAS_PHIADD           2       // deg CrS additional angle for fine adaptation
#define EPMCAS_NADAPMAX         2000    // maximum Speed for intenal adaptation condition
#define EPMCAS_PHIDIFFREFMAX    20      // deg CrS

/* defines for clibration label */
#define EPMCAS_REFADAPNOTUSED_POS  0       // switch off usage of reference adaptation
#define EPMCAS_PARTREFADAP_POS     1       // use part of reference adaptation result
#define EPMCAS_SEGLENADAP_POS      2       // activate/deactivate segment length adaptation

#define EPMCAS_NUMMAX_SUPPORTED_CAS  4     // maximal number of supported camshafts, for values unequal 4 the software has to be reworked

/* defines for the dicision of erasing or not erasing the old adaptation values of the camshaft*/

#define EPMCAS_CLEARADAP_AT_FCMCLR_POS      0    // Bit position of the dicision
 /*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

/* MISRA RULE 8.8 VIOLATION: may not be defined as static for compatibility with some older swb (problem with A2L generation) */
/** EpmCaS_phiAdapRefPos[][]: reference position, used only in epmcas_adap */
MEMLAY_USE_ENVRAM(sint16, EpmCaS_phiAdapRefPos [NUMCASMAX][EPMCAS_NUMSEG_SC]); // adapted ref. position
#if (CAS_ADAP_SY == 3)
//offset for the camshaft in the reference position
MEMLAY_USE_ENVRAM(sint16, EpmCaS_phiCaSOfsInt[NUMCASMAX]);

#if (HEM_SY > 0)
/* offset of camshaft edges in reference position in Half Engine Mode */
MEMLAY_USE_ENVRAM(sint16, EpmCaS_agOffsAdpnHem [NUMCASMAX][EPMCAS_NUMSEG_SC]);
/* Offset Accumulator */
sint16 EpmCaS_agOffsSumHem[NUMCASMAX][EPMCAS_NUMSEG_SC];
/* State machine: Hem Offset adaptation */
uint8 EpmCaS_stOffsAdpnHem[NUMCASMAX];
/* Internal copy of calibration label */
static uint8 EpmCaS_cntrDbOffsAdpnHemInt;
#endif


// temperature at the last successful adaptation
MEMLAY_USE_ENVRAM(sint16, EpmCaS_tPrevAdapCor[NUMCASMAX]);
/* MISRA RULE 8.8 VIOLATION: may not be defined as static for compatibility with some older swb (problem with A2L generation) */
// segment length adapted ref. position
sint16 EpmCaS_phiSegAdapRefPos [NUMCASMAX][EPMCAS_NUMSEG_SC];
/* MISRA RULE 8.8 VIOLATION: may not be defined as static for compatibility with some older swb (problem with A2L generation) */
sint16 EpmCaS_phiFirstAdapRefPos[NUMCASMAX][EPMCAS_NUMSEG_SC];//first reference positions
#endif
MEMLAY_USE_ENVRAM(uint8, EpmCaS_stAdap[NUMCASMAX]);               // state of adaptation
#if ((EPMCAS_REFADPNTSTR_SC == 1)&&(CAS_ADAP_SY >= 2))
MEMLAY_USE_ENVRAM(uint8, EpmCaS_cntrRstRefAdpnTstr);//Tester reset request count for reference adaptation
/* Internal copy of calibration label */
static uint8 EpmCaS_refAdpnTstr;
#endif /*((EPMCAS_REFADPNTSTR_SC == 1)&&(CAS_ADAP_SY >= 2))*/

__PRAGMA_USE__epm__50ms_1s__RAM__arr8__START
static uint8 EpmCaS_stAdapChk [NUMCASMAX];              // substate of adaptation
__PRAGMA_USE__epm__50ms_1s__RAM__arr8__END

/* MISRA RULE 8.8 VIOLATION: may not be defined as static for compatibility with some older swb (problem with A2L generation)  */
// difference of calibrated phiRefPos to adapted phiAdapRefPos:
sint16 EpmCaS_phiDiffCal2Adap [NUMCASMAX][EPMCAS_NUMSEG_SC];

#if (CAS_ADAP_SY >= 2)
uint8 EpmCaS_stRefAdap [NUMCASMAX];     // reference adaptation request
static Eep_EpmCaS_t EpmCaS_EEPData; //structure for reading and writing of EEP-stored values

__PRAGMA_USE__epm__10ms__RAM__x8__START
#if (CAS_ADAP_SY == 3)
static uint8 EpmCaS_swtAdapInt; //internal copy of calibration label
#endif
__PRAGMA_USE__epm__10ms__RAM__x8__END
#endif

/*
 ***************************************************************************************************
 * Functions
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__NormalSpeed__START
static void     EpmCaS_IniAdap(enum EpmHCaS_numCaS_t numCaS);
static bool     EpmCaS_AdapAlg(enum EpmHCaS_numCaS_t numCaS, sint16 phiDiffMax);
static void     EpmCaS_CalcAdpStrtCond(bool *stStrtAdapCond);
#if (CAS_ADAP_SY == 3)
static void EpmCaS_CalcSegLenAdp(enum EpmHCaS_numCaS_t numCaS);
static void EpmCaS_CalcAgCaSOfs(enum EpmHCaS_numCaS_t numCaS);
#if (HEM_SY > 0)
static bool EpmCaS_OfsAdapAlgHem(enum EpmHCaS_numCaS_t numCaS);
#endif
#endif
#if (CAS_ADAP_SY >= 2)
static void EpmCaS_CheckRefAdapStart(enum EpmHCaS_numCaS_t numCaS);
static void EpmCaS_EEPWrite(enum EpmHCaS_numCaS_t numCaS);
#endif
static sint16 EpmCaS_CalcAvgDiff_equiAg(const sint16 *phiRef, const sint16 *phiCur,enum EpmHCaS_numCaS_t ctCaS);
static bool EpmCaS_CheckResetCond(enum EpmHCaS_numCaS_t numCaS);

#if (EPMCAS_REFADPNTSTR_SC == 1)
#if(CAS_ADAP_SY >= 2)
#if(ECU_GENR_SY != 6)
uint8 EpmCaS_RefAdapRst(uint8 *buffer);

#if (CAS_I1_SY == 1)
uint8 EpmCaS_CaSI1_AvsGetValues(uint8 *buffer);
uint8 EpmCaS_CaSI1_AvsSetValues(uint8 *buffer);
#endif /*(CAS_I1_SY == 1)*/

#if (CAS_I2_SY == 1)
uint8 EpmCaS_CaSI2_AvsGetValues(uint8 *buffer);
uint8 EpmCaS_CaSI2_AvsSetValues(uint8 *buffer);
#endif /*(CAS_I2_SY == 1)*/

#if (CAS_O1_SY == 1)
uint8 EpmCaS_CaSO1_AvsGetValues(uint8 *buffer);
uint8 EpmCaS_CaSO1_AvsSetValues(uint8 *buffer);
#endif /*(CAS_O1_SY == 1)*/

#if (CAS_O2_SY == 1)
uint8 EpmCaS_CaSO2_AvsGetValues(uint8 *buffer);
uint8 EpmCaS_CaSO2_AvsSetValues(uint8 *buffer);
#endif /*(CAS_O2_SY == 1)*/
#endif /*(ECU_GENR_SY != 6)*/

static void EpmCaS_SetS16ToByteBuffer(uint8* myBufMSB, sint16 myData_s16);
static sint16 EpmCaS_GetS16FromByteBuffer(const uint8* myBufMSB);
#endif /*(CAS_ADAP_SY >= 2)*/

#if (CAS_ADAP_SY == 3)
static void EpmCaS_SetS16Array1DToByteBuffer(uint8* myBufMSB, const sint16* SrcArrAdd_ps16, uint8 NumColmns_u8);
static void EpmCaS_GetS16Array1DFromByteBuffer(const uint8* myBufMSB, sint16* DestArrAdd_ps16, uint8 NumColmns_u8);
#endif /*(CAS_ADAP_SY == 3)*/
#endif /*(EPMCAS_REFADPNTSTR_SC == 1)*/

__PRAGMA_USE__CODE__epm__NormalSpeed__END

/*
 ***************************************************************************************************
 * Implementation
 ***************************************************************************************************
 */
__PRAGMA_USE__CODE__epm__NormalSpeed__START
/***************************************************************************************************
 * initialize the adaptation of a single camshaft
 *
 * This function initializes the adaptation of the given camshaft. The state-machine is set to the
 * state EPMCAS_STNOADAP, the values of the array of the adapted reference positions are set to the
 * applicated values
 *
 * \param numCaS: number of camshaft for which the adaptation should be initialized
 ***************************************************************************************************
 */
static void EpmCaS_IniAdap(enum EpmHCaS_numCaS_t numCaS)
{
    // initialise camshaft, if envram is invalid or old or adaptation is externally requested
    //set state machine to state EPMCAS_STNOADAP
    EpmCaS_stAdap [ numCaS ]    = EPMCAS_STNOADAP;
    //reset all error bits
    EpmCaS_stAdapErr [ numCaS ] = 0;
    //set substate machine to EPMCAS_FULL_NOCHK
    EpmCaS_stAdapChk [ numCaS ] = EPMCAS_FULL_NOCHK;

    #if (CAS_ADAP_SY == 3)
    EpmCaS_phiCaSOfsInt[numCaS] = 0;
    //set adapted position to calibrated reference position
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemCopy(&EpmCaS_phiSegAdapRefPos [ numCaS ],
                 &EpmCaS_phiRefPos [ numCaS ],
                 sizeof(EpmCaS_phiSegAdapRefPos [ numCaS ]));
    #if (HEM_SY > 0)
    SrvB_MemFill(&EpmCaS_agOffsAdpnHem[numCaS], 0, sizeof(EpmCaS_agOffsAdpnHem[numCaS]));
    EpmCaS_flgStrtOffsAdpnHem[numCaS] = FALSE;
    EpmCaS_stOffsAdpnHem[numCaS] = EPMCAS_STNOADAPHEM;
    #endif
    #endif

    //set adapted position to calibrated reference position
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemCopy(&EpmCaS_phiAdapRefPos [ numCaS ],
                 &EpmCaS_phiRefPos [ numCaS ],
                 sizeof(EpmCaS_phiAdapRefPos [ numCaS ]));
    //reset difference between calibrated and adapted reference position
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemFill(&EpmCaS_phiDiffCal2Adap [numCaS], 0, sizeof(EpmCaS_phiDiffCal2Adap [numCaS]));
    EpmCaS_phiDiffCal2AdapEqAvg[numCaS] = 0;
    return;
}
__PRAGMA_USE__CODE__epm__NormalSpeed__END


#if (CAS_ADAP_SY >= 2)
/**
 **************************************************************************************************
 *
 * ECU Ini of EpmCaS_Adap System
 *
 * Typ: INI PROCESS
 *
 * read EEP stored values
 *
 **************************************************************************************************
 */
void EpmCaS_Adap_Proc_Ini(void)
{
    #if (EPMCAS_REFADPNTSTR_SC == 1)
    /* Internal copy of the calibration */
    EpmCaS_refAdpnTstr = EpmCaS_refAdpnTstr_C;
    #endif  /*(EPMCAS_REFADPNTSTR_SC == 1)*/
    
    if (Eep_ReadRam(EEP_EPMCAS, &EpmCaS_EEPData) == EEP_READRAM_I_SUCCEEDED )
    {
        EpmCaS_stEEPReadSuccesful = TRUE;
    }
    else
    {
        EpmCaS_stEEPReadSuccesful = FALSE;
    }
}
#endif


/**
 ***************************************************************************************************
 * init process for camshaft-adaptation
 *
 * This process is called after reset and initializes the adaptation of all CaS
 ***************************************************************************************************
 */
void EpmCaS_Adap_Proc_IniEnd(void)
{
    enum EpmHCaS_numCaS_t ctCaS;
    
    #if (CAS_ADAP_SY >= 2)
    EpmCaS_swtForceRefAdapOld = EpmCaS_swtForceRefAdap_C; //old value for detection of rising edge
    #endif
    
    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
    {
        if ((EpmCaS_stAdap [ctCaS] == EPMCAS_STERRADAP) || (Eep_EnvRamInvld != 0) || (EpmCaS_stSnsrDeActvn[ctCaS] == TRUE))
        {
            // Initialize ONLY THOSE CaSs who stopped adaptation with an EPMCAS_STERRADAP error
            // or initialise ALL CaS if EnvRam is invalid:
            EpmCaS_IniAdap (ctCaS);
        }
        
        EpmCaS_phiDiffCal2AdapEqAvg[ctCaS] =
                            EpmCaS_CalcAvgDiff_equiAg(EpmCaS_phiRefPos[ctCaS],EpmCaS_phiAdapRefPos[ctCaS],ctCaS);
        
        //store error status at start, the reset after error should be done once in the driving cycle. If the error is active during start no reset is intended
        EpmCaS_bResetAfterErr[ctCaS] = EpmCaS_CheckResetCond(ctCaS);

        EpmCaS_phiAdap[ctCaS] = 0;
        
        #if (CAS_ADAP_SY == 2)  //reference adaptation with storage of mean offset value in the EEP
        if(EpmCaS_stEEPReadSuccesful && (EpmCaS_stSnsrDeActvn[ctCaS] == FALSE))
        {
            #ifdef EEP_EPMCAS_PHIDIFFAVRG_S16//if only one value is stored in EEP
            EpmCaS_phiDiffAvrg[ctCaS] = EpmCaS_EEPData.phiDiffAvrg_s16;
            #else //if more than one value is stored in EEP
            EpmCaS_phiDiffAvrg[ctCaS] = EpmCaS_EEPData.phiDiffAvrg_as16[ctCaS];
            #endif

            //Check if there is a request for reference adaptation in EEPROM.
            EpmCaS_CheckRefAdapStart(ctCaS);
        }
        else
        {
            //if EEPROM cannot be read, do not start reference adaptation
            //otherwise valid values could be destroyed
            SrvB_ClrBit(EpmCaS_EEPData.stReqRefAdap_u8,ctCaS); //clear request bit
            SrvB_ClrBit(EpmCaS_EEPData.stReqRefAdap_u8,ctCaS+EPMCAS_NUMMAX_SUPPORTED_CAS);//clear bit for successful ref adap
            
            //reset request for reference adaptation
            EpmCaS_stRefAdap[ctCaS] = EPMCAS_NOREQREFADAP;            

            // The Eep_Read was not successful. To get the system running set the
            // zero-point for the camshaft offset diagnosis to zero
            EpmCaS_phiDiffAvrgLim[ctCaS] =  0;        
            EpmCaS_phiDiffAvrg[ctCaS] = 0;            
        }
        #endif
    }    
    
    #if ((EPMCAS_REFADPNTSTR_SC == 1) && (CAS_ADAP_SY >= 2))
    if((EpmCaS_stEEPReadSuccesful) && (EpmCaS_refAdpnTstr != 0))
    {
        //Check if there is a request for reference adaptation in EEPROM and set the DFC accordingly.
        #if (CAS_I1_SY == 1)
        if(SrvB_GetBit(EpmCaS_EEPData.stReqRefAdap_u8,CAS_I1))
        {
            DSM_RepCheck(DFC_EpmCaSI1MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
        }
        else
        {
            DSM_RepCheck(DFC_EpmCaSI1MntErrNoLrn, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
        }
        #endif /*(CAS_I1_SY == 1)*/
        #if (CAS_I2_SY == 1)
        if(SrvB_GetBit(EpmCaS_EEPData.stReqRefAdap_u8,CAS_I2)) 
        {
            DSM_RepCheck(DFC_EpmCaSI2MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
        }
        else
        {
            DSM_RepCheck(DFC_EpmCaSI2MntErrNoLrn, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
        }
        #endif /*(CAS_I2_SY == 1)*/
        #if (CAS_O1_SY == 1)
        if(SrvB_GetBit(EpmCaS_EEPData.stReqRefAdap_u8,CAS_O1)) 
        {
            DSM_RepCheck(DFC_EpmCaSO1MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
        }
        else
        {
            DSM_RepCheck(DFC_EpmCaSO1MntErrNoLrn, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
        }
        #endif /*(CAS_O1_SY == 1)*/
        #if (CAS_O2_SY == 1)
        if(SrvB_GetBit(EpmCaS_EEPData.stReqRefAdap_u8,CAS_O2)) 
        {
            DSM_RepCheck(DFC_EpmCaSO2MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
        }
        else
        {
            DSM_RepCheck(DFC_EpmCaSO2MntErrNoLrn, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
        }
        #endif /*(CAS_O2_SY == 1)*/
    }
    #endif /*(EPMCAS_REFADPNTSTR_SC == 1)*/    
        
}

#if (CAS_ADAP_SY == 3)//reference adaptation with storage of all edge positions in the EEP
 /**
 ***************************************************************************************************
 * init camshaft segment offset calculation
 *
 * Type: Ini-Process
 *
 * The process initializes the camshaft adaptation in case of system init.
 *
 ***************************************************************************************************
 */
void EpmCaS_Adap_Proc_SyncIni (void)
{
    sint16 phiTemp;          //temporary angle value
    uint8 ctEdge;            //edge counter
    enum EpmHCaS_numCaS_t ctCaS;

    EpmCaS_swtAdapInt = EpmCaS_swtAdap_C;// copy calibration switch

    //copy calibrated positions
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemCopy(   &EpmCaS_phiFirstAdapRefPos,
                    &EpmCaS_phiRefPos,
                    sizeof(EpmCaS_phiFirstAdapRefPos));

    #if (HEM_SY > 0)
    EpmCaS_flgReqOffsAdpnIntkHemOld = FALSE;
    EpmCaS_flgReqOffsAdpnOutlHemOld = FALSE;
    /* Internal copy of the calibration */
    EpmCaS_cntrDbOffsAdpnHemInt = EpmCaS_cntrDbOffsAdpnHem_C;
    #endif

    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
    {
        #if (HEM_SY > 0)
        EpmCaS_flgStrtOffsAdpnHem[ctCaS] = FALSE;
        /* HEM offset adaptation is disabled if adaptation debounce counter is set to 0 */
        if (EpmCaS_cntrDbOffsAdpnHemInt == 0)
        {
            /* MISRA RULE 86 VIOLATION: return value not needed */
            SrvB_MemFill(&EpmCaS_agOffsAdpnHem[ctCaS], 0, sizeof(EpmCaS_agOffsAdpnHem[ctCaS]));
            EpmCaS_stOffsAdpnHem[ctCaS] = EPMCAS_STDISBLADAPHEM;
        }
        else
        {
            EpmCaS_stOffsAdpnHem[ctCaS] = EPMCAS_STNOADAPHEM;
        }
        #endif


        if ( EpmCaS_stEEPReadSuccesful && (EpmCaS_stSnsrDeActvn[ctCaS] == FALSE)) // Eep_Read was successful and sensor is configured
        {
            for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[ctCaS]; ctEdge++)
            {
                switch (ctCaS)
                {
                    #if (CAS_I1_SY == 1)
                    case CAS_I1:
                    {
                        phiTemp = EpmCaS_EEPData.phiDiffCal2FirstAdapCaSI1_as16[ctEdge];
                        break;
                    }
                    #endif
                    #if (CAS_I2_SY == 1)
                    case CAS_I2:
                    {
                        phiTemp = EpmCaS_EEPData.phiDiffCal2FirstAdapCaSI2_as16[ctEdge];
                        break;
                    }
                    #endif
                    #if (CAS_O1_SY == 1)
                    case CAS_O1:
                    {
                        phiTemp = EpmCaS_EEPData.phiDiffCal2FirstAdapCaSO1_as16[ctEdge];
                        break;
                    }
                    #endif
                    #if (CAS_O2_SY == 1)
                    case CAS_O2:
                    {
                        phiTemp = EpmCaS_EEPData.phiDiffCal2FirstAdapCaSO2_as16[ctEdge];
                        break;
                    }
                    #endif
                    default:
                    {
                        phiTemp = 0;
                        break;
                    }
                }


                //calculate first reference positions of the edges
                /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
                EpmCaS_phiFirstAdapRefPos[ctCaS][ctEdge] = (EpmCaS_phiFirstAdapRefPos[ctCaS][ctEdge] - phiTemp)
                                                            & (sint16)EPM_PHIMAXMSK;

            }
            //calculate mount offset angle of the camshaft for the offset diagnosis
            EpmCaS_phiDiffAvrg [ctCaS] = EpmCaS_CalcAvgDiff_equiAg(EpmCaS_phiRefPos[ctCaS],EpmCaS_phiFirstAdapRefPos[ctCaS],ctCaS);

            EpmCaS_CheckRefAdapStart(ctCaS);
        }
        else
        {                    
            SrvB_ClrBit(EpmCaS_EEPData.stReqRefAdap_u8,ctCaS); //clear request bit
            SrvB_ClrBit(EpmCaS_EEPData.stReqRefAdap_u8,ctCaS+EPMCAS_NUMMAX_SUPPORTED_CAS);//clear bit for successful ref adap
            
            //reset request for reference adaptation
            EpmCaS_stRefAdap[ctCaS] = EPMCAS_NOREQREFADAP;            
            
            // The Eep_Read was not successful (FIFO full). To get the system running set the
            // zero-point for the camshaft offset diagnosis to zero
            //camshaft angle calculations must rely on the calibrated position
            EpmCaS_phiDiffAvrgLim [ctCaS] = 0;              // reset the mount offset angle
            EpmCaS_phiDiffAvrg[ctCaS] = 0;
            
            //camshaft angle calculations must rely on the calibrated position
            EpmCaS_IniAdap (ctCaS);
        }
        
        EpmCaS_CalcSegLenAdp(ctCaS);
        EpmCaS_CalcAgCaSOfs(ctCaS);
        EpmCaS_phiDiffCal2AdapEqAvg[ctCaS] =
                            EpmCaS_CalcAvgDiff_equiAg(EpmCaS_phiRefPos[ctCaS],EpmCaS_phiAdapRefPos[ctCaS],ctCaS);
        
    }
}
#endif


#if ((POSTDRV_SOFTRST_SY == 0) && (CAS_ADAP_SY >= 2) && (CMBTYP_SY == CMBTYP_GS))
/**
 ***************************************************************************************************
 * ReInit process for camshaft-adaptation
 *
 * This process is called after postdrive and initializes the reference adaptation of all CaS
 ***************************************************************************************************
 */
void EpmCaS_Adap_Proc_ReIni(void)
{
    enum EpmHCaS_numCaS_t ctCaS;
    EpmCaS_swtForceRefAdapOld = EpmCaS_swtForceRefAdap_C; //old value for detection of rising edge
    #if ( ((CAMSFT_VARIINTK_SC > 0) && (CAS_I1_SY > 0)) || ((CAMSFT_VARIOUTL_SC > 0) && (CAS_O1_SY > 0)) )
    EpmCaS_bCaSRefAdapOld = FALSE; //set old value of external request bit, if the request is there
                                //reference adaptation will start
    #endif
    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
    {
        //Check if the reference adaptation requested.
        if ( SrvB_GetBit(EpmCaS_EEPData.stReqRefAdap_u8,ctCaS) )
        {
            EpmCaS_phiDiffAvrgLim [ctCaS] = 0;              // reset the mount offset angle
            EpmCaS_stRefAdap [ctCaS] = EPMCAS_REQREFADAP;   // set reference adaptation request

            // Reset the adaptation to allow the mount check function to run in EPMCAS_STADAP
            EpmCaS_IniAdap (ctCaS);
        }
        #if (CAS_ADAP_SY ==3)
        EpmCaS_CalcSegLenAdp(ctCaS);
        EpmCaS_CalcAgCaSOfs(ctCaS);
        #endif
        
        //store error status at start, the reset after error should be done once in the driving cycle. If the error is active during start no reset is intended
        EpmCaS_bResetAfterErr[ctCaS] = EpmCaS_CheckResetCond(ctCaS);           
    }
}
#endif

/**
 ***************************************************************************************************
 * cyclic process for camshaft-adaptation
 *
 * This process is called every 100ms. The adaptation of the camshafts is done and the values are
 * observed in case of complete adaptation.
 ***************************************************************************************************
 */
void EpmCaS_Adap_100ms_Proc(void)
{
    enum EpmHCaS_numCaS_t ctCaS;                                  // counter for camshaft number

    #if (CAS_ADAP_SY >= 2)
    uint8                   ctEdge;
    bool                    bReChkMntErrFlg;                        // Flag if recheck of MntChk is required
    DSM_InfoDFCType         InfoDFCType_MntErr;                        // DFC Info for DFC fault code memory status
    sint16                    phiDiffAvrgReChk[NUMCASMAX];            // calc CaS offset from adaptation for
                                                                    // healing of MntChk error in Mode $0A
    #endif

    bool stStrtAdapCond[NUMCASMAX];  // state if start-/check-cond. is reached
    bool bTmpAdap;   //temp adap state

    if (EpmCaS_bCaSAdapflgClr) /* FCM-clear request */
    {
        for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
        {
            #if (CAS_ADAP_SY < 3)
            if (SrvB_GetBit(EpmCaS_swtAdapStgy_C,EPMCAS_CLEARADAP_AT_FCMCLR_POS))
            {
                EpmCaS_IniAdap (ctCaS);
            }
            #endif
            
            #if (CAS_ADAP_SY >= 2)
            if((EpmCaS_stRefAdap[ctCaS]!=EPMCAS_NOREQREFADAP)&&(EpmCaS_stRefAdap[ctCaS]!=EPMCAS_REFADAPSTOP))
            {
                EpmCaS_phiDiffAvrgLim [ctCaS] = 0;              // reset the mount offset angle
                EpmCaS_stRefAdap [ctCaS] = EPMCAS_REQREFADAP;   // set reference adaptation request
            }
            #endif
        }
        EpmCaS_bCaSAdapflgClr = FALSE; /* -> new clear request could be detected */
    }

    EpmCaS_CalcAdpStrtCond(&stStrtAdapCond[0]); //calculate start conditions for the adaptation

    // main loop for state machine for control of camshaft adaptation
    // within this loop the adaptation algorithm is called for each available camshaft
    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++ )
    {
        switch ( EpmCaS_stAdap[ctCaS] )
        {
            case EPMCAS_STNOADAP:
            {
                // in this case the adaptation is initialized but until now not requested
                if (stStrtAdapCond[ctCaS] != FALSE)
                {
                    // adaptation condition is ok - switch to state adaptation. The adaptation is done at
                    // next call of the process. This ensures that all edges which are adapted are
                    // detected inside this state.
                    EpmCaS_stAdap[ctCaS] = EPMCAS_STADAP;
                }

                break;
            }
            case EPMCAS_STADAP:
            {
                if (stStrtAdapCond[ctCaS] == FALSE)
                {
                    // adaptation condition is not ok - stop adaptation
                    EpmCaS_stAdap[ctCaS] = EPMCAS_STADAPSTOP;
                }
                else
                {
                    // do the adaptation algorithm now!
                #if (CAS_ADAP_SY >= 2)
                    if( EpmCaS_stRefAdap [ctCaS] == EPMCAS_REQREFADAP)
                    {
                        bTmpAdap = EpmCaS_AdapAlg(ctCaS, EpmCaS_phiDiffRefAdapMax_C);
                    }
                    else
                #endif
                    {
                        bTmpAdap =  EpmCaS_AdapAlg(ctCaS, EpmCaS_phiDiffAdapMax_C);

                    }
                    if ( bTmpAdap )
                    {
                        // adapted positions are within the applicated range - full adapted
                        EpmCaS_stAdap[ctCaS] = EPMCAS_STFULLADAP;

                    #if (CAS_ADAP_SY == 3)
                        EpmCaS_CalcSegLenAdp(ctCaS);
                        EpmCaS_CalcAgCaSOfs(ctCaS);
                    
                    #endif

                        EpmCaS_phiDiffCal2AdapEqAvg[ctCaS] =
                                        EpmCaS_CalcAvgDiff_equiAg(EpmCaS_phiRefPos[ctCaS],EpmCaS_phiAdapRefPos[ctCaS],ctCaS);

                    #if (CAS_ADAP_SY >= 2)   // SW with reference adaptation
                        // check if any reference adaptation is requested
                        if (EpmCaS_stRefAdap [ctCaS] == EPMCAS_REQREFADAP)
                        {
                            // /1/../3/ calc average deviation phiDiffAvrg with equdistant edges:
                            EpmCaS_phiDiffAvrg [ctCaS] = EpmCaS_CalcAvgDiff_equiAg(EpmCaS_phiRefPos[ctCaS],EpmCaS_phiAdapRefPos[ctCaS],ctCaS);
                            #if (CAS_DIAG_SY > 0)
                            // /5/ EpmCaS_OfsDiag service to check mounting error for current CaS:
                            if (EpmCaS_ChkMntErr ( EpmCaS_phiDiffAvrg [ctCaS], ctCaS)!= FALSE)
                            {
                                // /1/ limit average deviation with calibration parameter:
                                EpmCaS_phiDiffAvrgLim [ctCaS] =
                                    SrvB_RangeLimiter_S16 (EpmCaS_phiDiffAvrg [ctCaS],
                                                -EpmCaS_phiMntMax_C, EpmCaS_phiMntMax_C);
                                #if (CAS_ADAP_SY == 3)

                                /* MISRA RULE 86 VIOLATION: return value not needed */
                                SrvB_MemCopy(EpmCaS_phiFirstAdapRefPos[ctCaS],
                                             EpmCaS_phiAdapRefPos[ctCaS],
                                             sizeof(EpmCaS_phiFirstAdapRefPos[ctCaS]));
                                EpmCaS_CalcSegLenAdp (ctCaS);
                                EpmCaS_CalcAgCaSOfs(ctCaS);
                                
                                #endif


                                // /2/ set reference adaptation to EEP write cycle
                                EpmCaS_stRefAdap [ctCaS]    = EPMCAS_REFADAPWRITE;

                            }
                            else
                            {
                                // /1/ the mount offset is outside the tolerance, set error bit
                                SrvB_SetBit (EpmCaS_stAdapErr [ctCaS], EPMCAS_MNTERR_POS);
                                // /3/ set reference adaptation to error state
                                EpmCaS_stRefAdap [ctCaS]    = EPMCAS_REFADAPERR;
                            }
                            #endif
                        }
                        #if (CAS_ADAP_SY == 3)
                        else
                        {
                            EpmCaS_CalcSegLenAdp (ctCaS);
                            EpmCaS_CalcAgCaSOfs(ctCaS);
                        }
                        #endif

                    #endif
                    }
                    else // if adaptation algorithm is not ready
                    {
                        // angle of (at least) one edge still exceeds EpmCaS_phiDiffAdapMax_C,
                        // no error at this position. No check has to be done
                        /* MISRA RULE 43 VIOLATION: macro complement sign is interpreted by QAC */
                        SrvB_ClrBit(EpmCaS_stAdapErr[ctCaS], EPMCAS_ADAPCHECKFAIL_POS);
                        // positions are not inside the applicated range, keep the state and
                        // increment the number of tries.
                        EpmCaS_ctTriesAdap[ctCaS]++;
                        if (EpmCaS_ctTriesAdap[ctCaS] >= EPMCAS_NUMADAPTRIES)
                        {
                            // after 10000 tries the adaptation  sets the error bit
                            SrvB_SetBit(EpmCaS_stAdapErr[ctCaS], EPMCAS_NUMTRIESMAX_POS);
                        }
                        if (EpmCaS_stAdapErr[ctCaS] != 0)
                        {
                            // if any error bit is set, the statemachine is set to error-state
                            EpmCaS_stAdap[ctCaS] = EPMCAS_STERRADAP;
                        }
                    }
                }
                break;
            }
            case EPMCAS_STFULLADAP:
            {
                if  (EpmCaS_CheckResetCond(ctCaS) && (!EpmCaS_bResetAfterErr[ctCaS]))
                {
                    //error occured first time in this driving cycle, reset adaptation
                    EpmCaS_stAdap[ctCaS] = EPMCAS_STERRADAP;
                    EpmCaS_bResetAfterErr[ctCaS] = TRUE;
                }
                else
                {
                    switch (EpmCaS_stAdapChk[ctCaS])
                    {
                        // substate in which no check / fine adaptation is done
                        case EPMCAS_FULL_NOCHK:
                        {
                            if (stStrtAdapCond[ctCaS] != FALSE)
                            {
                                // check / fineadaptation could be done, switch to check-substate
                                EpmCaS_stAdapChk[ctCaS] = EPMCAS_FULL_CHK;
                            }
                            break;
                        }
                        // substate for check / fine adaptation
                        case EPMCAS_FULL_CHK:
                        {
                            if (stStrtAdapCond[ctCaS] != FALSE)
                            {
                                // do check / fine adation
                                if (EpmCaS_AdapAlg(ctCaS,(EpmCaS_phiDiffAdapMax_C + (sint16)PHI(EPMCAS_PHIADD)))
                                     != FALSE)
                                {
                                    // check / fine adaptation was ok, switch back to EPMCAS_FULLNOCHK
                                    EpmCaS_stAdapChk[ctCaS] = EPMCAS_FULL_NOCHK;
                                    EpmCaS_phiDiffCal2AdapEqAvg[ctCaS] =
                                        EpmCaS_CalcAvgDiff_equiAg(EpmCaS_phiRefPos[ctCaS],EpmCaS_phiAdapRefPos[ctCaS],ctCaS);
                                    #if (CAS_ADAP_SY == 3)
                                    EpmCaS_CalcSegLenAdp(ctCaS);
                                    EpmCaS_CalcAgCaSOfs(ctCaS);
                                    
                                    #endif
                                    // if reference adaptation and mount check is configured
                                    #if (CAS_ADAP_SY >= 2)
                                    // If the reference adaptation is finished, but DFC_EpmCaSxxMntErr is registered
                                    // in Mode $0A permanent fault code memory, the mount check has to be continued until the
                                    // DFC is healed and removed from Mode $0A. This case can happen if a mounting
                                    // error was detected by the mount check due to a wrong mounting position and if the
                                    // mounting position is fixed and the fault code memory is deleted before the permanent
                                    // error in the Mode $0A is healed.

                                    bReChkMntErrFlg = FALSE;

                                    #if (CAS_I1_SY == 1)
                                        if (ctCaS == CAS_I1)
                                        {
                                            if ( DSM_GetInfoDFC(DFC_EpmCaSI1MntErr, &InfoDFCType_MntErr) )
                                            {
                                                if (DSM_GetInfoDFCPDTC(InfoDFCType_MntErr))
                                                {
                                                    bReChkMntErrFlg = TRUE;
                                                }

                                            }
                                        }
                                    #endif

                                    #if (CAS_I2_SY == 1)
                                        if (ctCaS == CAS_I2)
                                        {
                                            if ( DSM_GetInfoDFC(DFC_EpmCaSI2MntErr, &InfoDFCType_MntErr) )
                                            {
                                                if (DSM_GetInfoDFCPDTC(InfoDFCType_MntErr))
                                                {
                                                    bReChkMntErrFlg = TRUE;
                                                }

                                            }
                                        }
                                    #endif

                                    #if (CAS_O1_SY == 1)
                                        if (ctCaS == CAS_O1)
                                        {
                                            if ( DSM_GetInfoDFC(DFC_EpmCaSO1MntErr, &InfoDFCType_MntErr) )
                                            {
                                                if (DSM_GetInfoDFCPDTC(InfoDFCType_MntErr))
                                                {
                                                    bReChkMntErrFlg = TRUE;
                                                }

                                            }
                                        }
                                    #endif

                                    #if (CAS_O2_SY == 1)
                                        if (ctCaS == CAS_O2)
                                        {
                                            if ( DSM_GetInfoDFC(DFC_EpmCaSO2MntErr, &InfoDFCType_MntErr) )
                                            {
                                                if (DSM_GetInfoDFCPDTC(InfoDFCType_MntErr))
                                                {
                                                    bReChkMntErrFlg = TRUE;
                                                }

                                            }
                                        }
                                    #endif


                                    if (bReChkMntErrFlg)
                                    {
                                        // /1/../3/ calc average deviation phiDiffAvrgReChk with equdistant edges:
                                        phiDiffAvrgReChk [ctCaS] =  0;

                                        for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[ctCaS]; ctEdge++)
                                        {
                                            // accumulate differences of equidistant edges
                                            if (SrvB_GetBit(EpmCaS_dSegSeriesInt[ctCaS][ctEdge],EPMCAS_EQUIDEDGE_POS))
                                            {
                                                phiDiffAvrgReChk [ctCaS] += EpmCaS_phiDiffCal2Adap [ctCaS][ctEdge];
                                            }
                                        }
                                        // /4/ divide by number of edges in working cycle:

                                        phiDiffAvrgReChk [ctCaS] /= EpmCaS_numEquiEdge[ctCaS];

                                        // /5/ EpmCaS_OfsDiag service to check mounting error for current CaS:
                                        if ( !EpmCaS_ChkMntErr(phiDiffAvrgReChk[ctCaS], ctCaS) )
                                        {
                                            // the mount offset in recheck is outside the tolerance, set error bit
                                            SrvB_SetBit (EpmCaS_stAdapErr [ctCaS], EPMCAS_MNTERR_POS);
                                        }
                                    } // end if DFC is still visible in Mode $0A
                                    #endif
                                }
                                else
                                {
                                    // the error condition must be checked because the adaptation
                                    // algorithm returns FALSE if a buffer access wasn't possible
                                    if (EpmCaS_stAdapErr[ctCaS] != 0)
                                    {
                                        // if error bit is set, the statemachine is set to error-state
                                        EpmCaS_stAdap[ctCaS] = EPMCAS_STERRADAP;
                                    }
                                }
                            }
                            else
                            {
                                // outside operation mode of adaptation - switch back to mode there no
                                // check / fine adaptation is done
                                EpmCaS_stAdapChk[ctCaS] = EPMCAS_FULL_NOCHK;
                            }

                            break;
                        }
                        default:
                        {
                            break;
                        }
                    }
                }

                break;
            }
            case EPMCAS_STERRADAP:
            {
                // in this case the adaptation state shows an error.
                // this state present for 100ms. Then the adaptation for this
                // camshaft is initialized to avoid wrong camshaft angles:
                #if (CAS_ADAP_SY >= 2)                           // check if any reference adaptation is requested
                if (EpmCaS_stRefAdap [ctCaS] == EPMCAS_REQREFADAP)
                {

                    #if (CAS_DIAG_SY > 0)
                    //EpmCaS_OfsDiag service to check mounting error for current CaS should
                    //produce a fault path entry
                    /* MISRA RULE 86 VIOLATION: return value not needed */
                    EpmCaS_ChkMntErr ( (sint16) PHI(360), ctCaS);
                    #endif
                }
                #endif

                EpmCaS_IniAdap (ctCaS);

                break;
            }
            case EPMCAS_STADAPSTOP:
            {
                if (stStrtAdapCond[ctCaS] != FALSE)
                {
                    // restart adaptation
                    EpmCaS_stAdap[ctCaS] = EPMCAS_STADAP;
                }
                break;
            }
            default:
            {
                break;
            }
        }
        #if (CAS_ADAP_SY >= 2)
        EpmCaS_EEPWrite(ctCaS);
        #endif

        #if ((HEM_SY > 0) && (CAS_ADAP_SY == 3))
        /* Offset adaptation in HEM */
        if (EpmCaS_cntrDbOffsAdpnHemInt > 0)
        {
            if (EpmCaS_flgStrtOffsAdpnHem[ctCaS] != FALSE)
            {
                if (EpmCaS_stOffsAdpnHem[ctCaS] != EPMCAS_STADAPHEM)
                {
                    EpmCaS_stOffsAdpnHem[ctCaS] = EPMCAS_STADAPHEM;
                    EpmCaS_cntrDbOffsAdpnHem[ctCaS] = 0;
                    for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[ctCaS]; ctEdge++)
                    {
                        EpmCaS_agOffsSumHem[ctCaS][ctEdge] = 0;
                    }
                }
                else
                {
                    if (EpmCaS_OfsAdapAlgHem(ctCaS))
                    {
                        /* Offset calculation of all edges is successful. Increment debounce counter */
                        EpmCaS_cntrDbOffsAdpnHem[ctCaS]++;
                        /* debouncing is done by taking an average offset deviation for all edges */
                        if (EpmCaS_cntrDbOffsAdpnHem[ctCaS] >= EpmCaS_cntrDbOffsAdpnHemInt)
                        {
                            /* Debouncing finished. Store the average offset in HEM for all edges in NVRAM */
                            for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[ctCaS]; ctEdge++)
                            {
                                EpmCaS_agOffsAdpnHem[ctCaS][ctEdge] =
                                (sint16)SrvB_Div16((sint32)EpmCaS_agOffsSumHem[ctCaS][ctEdge], (sint32)EpmCaS_cntrDbOffsAdpnHem[ctCaS]);
                            }
                            EpmCaS_stOffsAdpnHem[ctCaS] = EPMCAS_STFULLADAPHEM;
                        }
                    }
                    else
                    {
                        /* adaptation algorithm return FALSE, restart */
                        EpmCaS_stOffsAdpnHem[ctCaS] = EPMCAS_STNOADAPHEM;
                    }
                }
            }
            else if (EpmCaS_stOffsAdpnHem[ctCaS] != EPMCAS_STFULLADAPHEM)
            {
                /* adaptation request is reset in between, stop adaptation */
                EpmCaS_stOffsAdpnHem[ctCaS] = EPMCAS_STNOADAPHEM;
            }
            else
            {
                /* Do nothing */
            }
        }
        else
        {
            /* HEM offset adaptation disabled */
            EpmCaS_stOffsAdpnHem[ctCaS] = EPMCAS_STDISBLADAPHEM;
        }
        #endif
    }
    // the following part is only for measuring in INCA the adapted ref-pos. At the moment it is not
    // possible to measure a array with more as one dimension in INCA (pavast-problem)
#if (CAS_I1_SY == 1)
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemCopy(EpmCaS_phiAdapRefPosI1_mp,
                EpmCaS_phiAdapRefPos[CAS_I1],
                sizeof(EpmCaS_phiAdapRefPosI1_mp));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemCopy(EpmCaS_phiAdapRefPosI1,
                EpmCaS_phiAdapRefPos[CAS_I1],
                (sizeof(EpmCaS_phiAdapRefPosI1[0]) * EPMCAS_NUMSEG_SC));
#endif

#if (CAS_O1_SY == 1)
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemCopy(EpmCaS_phiAdapRefPosO1_mp,
                EpmCaS_phiAdapRefPos[CAS_O1],
                sizeof(EpmCaS_phiAdapRefPosO1_mp));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemCopy(EpmCaS_phiAdapRefPosO1,
                EpmCaS_phiAdapRefPos[CAS_O1],
                (sizeof(EpmCaS_phiAdapRefPosO1[0]) * EPMCAS_NUMSEG_SC));
#endif

#if (CAS_I2_SY == 1)
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemCopy(EpmCaS_phiAdapRefPosI2_mp,
                 EpmCaS_phiAdapRefPos[CAS_I2],
                 sizeof(EpmCaS_phiAdapRefPosI2_mp));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemCopy(EpmCaS_phiAdapRefPosI2,
                 EpmCaS_phiAdapRefPos[CAS_I2],
                 (sizeof(EpmCaS_phiAdapRefPosI2[0]) * EPMCAS_NUMSEG_SC));
#endif

#if (CAS_O2_SY == 1)
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemCopy(EpmCaS_phiAdapRefPosO2_mp,
                EpmCaS_phiAdapRefPos[CAS_O2],
                sizeof(EpmCaS_phiAdapRefPosO2_mp));
    /* MISRA RULE 86 VIOLATION: return value not needed */
    SrvB_MemCopy(EpmCaS_phiAdapRefPosO2,
                EpmCaS_phiAdapRefPos[CAS_O2],
                (sizeof(EpmCaS_phiAdapRefPosO2[0]) * EPMCAS_NUMSEG_SC));
#endif

}

/***************************************************************************************************
 * clear adaptation
 * initialise again
 ***************************************************************************************************
 */
void EpmCaS_Adap_fcmclr(void)
{
    #if ((EPMCAS_REFADPNTSTR_SC == 1)&&(CAS_ADAP_SY >= 2))
    if(
       FALSE
       #if (CAS_I1_SY == 1)
       || DFES_DFCClrRequest(DFC_EpmCaSI1MntErrNoLrn)
       #endif
       #if (CAS_I2_SY == 1)
       || DFES_DFCClrRequest(DFC_EpmCaSI2MntErrNoLrn)
       #endif
       #if (CAS_O1_SY == 1)
       || DFES_DFCClrRequest(DFC_EpmCaSO1MntErrNoLrn)
       #endif
       #if (CAS_O2_SY == 1)
       || DFES_DFCClrRequest(DFC_EpmCaSO2MntErrNoLrn)
       #endif
       || (EpmCaS_refAdpnTstr == 0)
       )/* clear request for DFC_EpmCaSXXMntErrNoLrn is present */
    #endif
    {
        EpmCaS_bCaSAdapflgClr = TRUE;    /* internal states must be reset */
    }
}


/**
 ***************************************************************************************************
 * camshaft adaptation algorithm
 *
 * This function includes the adaptation and check algorithm of the camshaft adaptation.
 *
 * /param numCaS: number of camshaft for which the adaptation should be done
 * /param phiDiffMax: maximum allowed angle difference between real and adapted edges. Is the
 *        difference of all edges below this value the function returns TRUE.
 * /return: Algorithm was successful or not
 * /retval: TRUE: difference of all edges is below phiDiffMax
 * /retval: FALSE: difference of all edges is over phiDiffMax or error occured
 ***************************************************************************************************
 */
static bool EpmCaS_AdapAlg(enum EpmHCaS_numCaS_t numCaS, sint16 phiDiffMax)
{
    EpmHCaS_stBufCtr_t  stBufCtr;   // control structure for camshaft buffer accesses
    sint32              ctEdge;     // edge-counter
    sint16              phiEdge;    // angle of edges
    sint16              phiDiff;    // difference between adapted position and real angle
    sint8               ctEdgeWcy;  // counter of CaS edge in working cycle (e.g.: 0..7)
    bool                stAdapAlg;  // return value of function
    sint16              phiTempCorEng; // temperature correction factor
    //Message is copied to a local in order to avoid message copies
    phiTempCorEng = EpmCaS_phiTempCorEng[numCaS];
    // Variable EpmCaS_phiDiffCal2Adap[][] is used from adaptation state machine to get differences
    // of all edges for average deviation calculation.

    // camshaft buffer must be prepared for access
    if ( EpmHCaS_PrepBuf(numCaS, &stBufCtr) != FALSE )
    {
        // access to camshaft buffer is possible,
        // stAdapAlg is used as return condition of the adaptation - if an error occurs during the
        // algorithm the value is set to FALSE
        stAdapAlg = TRUE;

        // calculate ctEdgeWcy, this value is needed for the accesses to the arrays
        // EpmCaS_phiRefPos and EpmCaS_phiAdapRefPos
        ctEdgeWcy = stBufCtr.ctEdgeWcy + EpmSyn_ctEdgeWcyOfs[stBufCtr.numCaS];
        if (ctEdgeWcy > EpmCaS_numSegSerLst[numCaS])
        {
            // check for overflow
            ctEdgeWcy = ctEdgeWcy - (sint8) EpmCaS_numSegSerLst[numCaS] - 1;
        }

        //  read angle values of every edge and adapt this values
        for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[numCaS]; ctEdge++)
        {
            
            if ( EpmHCaS_GetBufAngAbs(&stBufCtr, &phiEdge, ctEdge) != FALSE )
            {
                // angle value is valid
                // The edge values are brought to reference temperature by subtracting edge values
                //with temperature correction factor
                phiEdge = ((phiEdge - phiTempCorEng) & (sint16)EPM_PHIMAXMSK);
                // calculate difference between old adapted position and measured angle
                phiDiff = phiEdge - EpmCaS_phiAdapRefPos [ numCaS ] [ ctEdgeWcy ];
                // check for overflow at subtraction
                if ( phiDiff >  PHI(360) )
                {
                    // phiDiff > 360 deg-> subtract maximum angle of system
                    // difference must be between -360 deg and +360 deg
                    phiDiff = (sint16)(phiDiff - EPM_PHIMAX);
                }
                else if ( phiDiff <  ( - (PHI(360) ) ) )
                {
                    // phiDiff < -360 deg -> add maximum angle of system
                    // difference must be between -360 deg and +360 deg
                    phiDiff = (sint16)(phiDiff + EPM_PHIMAX);
                }
                else
                {
                    // do nothing
                }

                EpmCaS_phiAdap[numCaS] = phiDiff;

                // limit phiDiff to the applicated values
                phiDiff = SrvB_RangeLimiter_S16 (phiDiff, -EpmCaS_phiDiffLim_C, EpmCaS_phiDiffLim_C);

                // check difference to given (phiDiffMax) maximum tolerance for one tooth
                if ( SrvB_Abs16(phiDiff) >= phiDiffMax)
                {
                    // phiDiff is too big for stop condition
                    stAdapAlg = FALSE;
                    // set error bit in this variable - this bit is only evaluated if system was
                    // full adapted
                    SrvB_SetBit(EpmCaS_stAdapErr[numCaS], EPMCAS_ADAPCHECKFAIL_POS);
                }

                // multiplicate phiDiff with factor for adaptation - result is EpmCaS_phiAdapLimFil_mp
                phiDiff = (sint16)  ((phiDiff * EpmCaS_facAdapFil_C) / (sint16) CAS_FAC_ADAP_SY);
                // copy phiDiff to measurement point
                EpmCaS_phiAdapLimFil_mp[numCaS] = phiDiff;

                // calculate new adapted reference position
                /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
                EpmCaS_phiAdapRefPos[numCaS][ctEdgeWcy] = (EpmCaS_phiAdapRefPos[numCaS][ctEdgeWcy] +
                                                           phiDiff                               ) &
                                                           (sint16)EPM_PHIMAXMSK ;

                // limit adapted angle to a maximum difference of the applicated value
                EpmCaS_phiDiffCal2Adap[numCaS][ctEdgeWcy] = EpmCaS_phiRefPos[numCaS][ctEdgeWcy] -
                          EpmCaS_phiAdapRefPos[numCaS][ctEdgeWcy];

                // check for overflow at subtraction
                if ( EpmCaS_phiDiffCal2Adap[numCaS][ctEdgeWcy] > PHI(360) )
                {
                    // EpmCaS_phiDiffCal2Adap > 360 deg -> subtract maximum angle of system
                    // difference must be between -360 deg and +360 deg
                    EpmCaS_phiDiffCal2Adap[numCaS][ctEdgeWcy] =
                        (sint16)(EpmCaS_phiDiffCal2Adap[numCaS][ctEdgeWcy] - EPM_PHIMAX);
                }
                else if ( EpmCaS_phiDiffCal2Adap[numCaS][ctEdgeWcy] <  ( - (PHI(360) ) ) )
                {
                    // EpmCaS_phiDiffCal2Adap < -360 deg -> add maximum angle of system
                    // difference must be between -360 deg and +360 deg
                    EpmCaS_phiDiffCal2Adap[numCaS][ctEdgeWcy] =
                        (sint16)(EpmCaS_phiDiffCal2Adap[numCaS][ctEdgeWcy] + EPM_PHIMAX);
                }
                else
                {
                    // do nothing
                }

                if (EpmCaS_phiDiffCal2Adap[numCaS][ctEdgeWcy] > PHI(EPMCAS_PHIDIFFREFMAX))
                {
                    // max angle between reference-pos and adapted-pos exceeded
                    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant EPM_PHIMAXMSK */
                    EpmCaS_phiAdapRefPos[numCaS][ctEdgeWcy] = (EpmCaS_phiRefPos[numCaS][ctEdgeWcy] -
                                                               (sint16)PHI(EPMCAS_PHIDIFFREFMAX) ) &
                                                               (sint16)EPM_PHIMAXMSK;
                    stAdapAlg = FALSE;
                    SrvB_SetBit(EpmCaS_stAdapErr[numCaS], EPMCAS_PHIDIFFREFADAPMAX_POS);
                }
                else if (EpmCaS_phiDiffCal2Adap[numCaS][ctEdgeWcy] < (PHI(-EPMCAS_PHIDIFFREFMAX)) )
                {
                    /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant   EPM_PHIMAXMSK */
                    EpmCaS_phiAdapRefPos[numCaS][ctEdgeWcy] = (EpmCaS_phiRefPos[numCaS][ctEdgeWcy] +
                                                               (sint16)PHI(EPMCAS_PHIDIFFREFMAX) ) &
                                                               (sint16)EPM_PHIMAXMSK;
                    // return FALSE - adaptation must be aborted. The abort must be tested with the
                    // error code
                    stAdapAlg = FALSE;
                    SrvB_SetBit(EpmCaS_stAdapErr[numCaS], EPMCAS_PHIDIFFREFADAPMAX_POS);
                }
                else
                {
                    // do nothing
                }

                // decrement ctEdgeWcy, at the next step of the loop the next value in
                // the array must be adapted
                ctEdgeWcy--;
                if (ctEdgeWcy < 0)
                {
                    // set ctEdgeWcy to the last valid entry in the array
                    ctEdgeWcy = (sint8) EpmCaS_numSegSerLst[numCaS];
                }
            }
            else
            {
                // read angle-value is invalid - no adaptation
                // end condition must be FALSE, all edges must be adapted
                stAdapAlg = FALSE;
            }
        }
    }
    else
    {
        // access to camshaft buffer is not possible - adaptation is not done completly
        stAdapAlg = FALSE;
    }

    return(stAdapAlg);
}

__PRAGMA_USE__CODE__epm__NormalSpeed__END

#if ((HEM_SY > 0) && (CAS_ADAP_SY == 3))
__PRAGMA_USE__CODE__epm__NormalSpeed__START
/**
 ***************************************************************************************************
 * HEM Offset adaptation algorithm
 * /param numCaS: number of camshaft for which the adaptation should be done
 * /return: Offset calculation of all edges was successful (TRUE) or not (FALSE)
 ***************************************************************************************************
 */
static bool EpmCaS_OfsAdapAlgHem(enum EpmHCaS_numCaS_t numCaS)
{
    EpmHCaS_stBufCtr_t  stBufCtr;   /* control structure for camshaft buffer accesses */
    sint32              ctEdge;     /* edge-counter */
    sint16              phiEdge;    /* angle of edges */
    sint16              phiEdgeOfs; /* Offset between reference position and real angle */
    sint8               ctEdgeWcy;  /* counter of CaS edge in working cycle (e.g.: 0..7) */
    bool                stAdapAlg;  /* return value of function */
    sint16              phiTempCorEng; // temperature correction factor
    //Message is copied to a local in order to avoid message copies
    phiTempCorEng = EpmCaS_phiTempCorEng[numCaS]; 
        
    /* camshaft buffer must be prepared for access */
    if ( EpmHCaS_PrepBuf(numCaS, &stBufCtr) != FALSE )
    {
        /* access to camshaft buffer is possible */
        stAdapAlg = TRUE;
        ctEdgeWcy = stBufCtr.ctEdgeWcy + EpmSyn_ctEdgeWcyOfs[stBufCtr.numCaS];
        if (ctEdgeWcy > EpmCaS_numSegSerLst[numCaS])
        {
            /* check for overflow */
            ctEdgeWcy = ctEdgeWcy - (sint8) EpmCaS_numSegSerLst[numCaS] - 1;
        }

        /*  read angle values of every edge and calculate offset from reference position */
        for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[numCaS]; ctEdge++)
        {
            
            
            if ( EpmHCaS_GetBufAngAbs(&stBufCtr, &phiEdge, ctEdge) != FALSE )
            {
                /* angle value is valid */
                /* The edge values are brought to reference temperature by subtracting edge values
                with temperature correction factor*/
                phiEdge = ((phiEdge - phiTempCorEng) & (sint16)EPM_PHIMAXMSK);
                /* calculate deviation of current edge from its last adapted position */
                phiEdgeOfs = phiEdge - EpmCaS_phiAdapRefPos[numCaS][ctEdgeWcy];
                /* check for overflow at subtraction */
                if ( phiEdgeOfs >  (EPM_PHIMAX / 2) )
                {
                    /* phiEdgeOfs > 360° -> subtract maximum angle of system
                       difference must be between -360° and +360° */
                    phiEdgeOfs = (sint16)(phiEdgeOfs - EPM_PHIMAX);
                }
                else if ( phiEdgeOfs <  (-EPM_PHIMAX / 2) )
                {
                    // phiEdge < -360 deg -> add maximum angle of system
                    //  values must be between 0 deg and 720 deg
                    phiEdgeOfs = (sint16)(phiEdgeOfs + EPM_PHIMAX);
                }
                else
                {
                    /* do nothing */
                }

                /* Check for Maximum possible offset in HEM, for eg: 25 deg CRS. If the offset
                of an edge is more tha this threshold, it might be a wrong edge!!! */
                if ( SrvB_Abs16(phiEdgeOfs) >= EpmCaS_agOffsMaxHem_C)
                {
                    /* Offset is too large...restart */
                    stAdapAlg = FALSE;
                }
                else
                {
                    EpmCaS_agOffsSumHem[numCaS][ctEdgeWcy] += phiEdgeOfs;
                }

                /* decrement ctEdgeWcy, the next edge must be adapted in the next loop execution */
                ctEdgeWcy--;
                if (ctEdgeWcy < 0)
                {
                    /* set ctEdgeWcy to the last valid entry in the array */
                    ctEdgeWcy = (sint8) EpmCaS_numSegSerLst[numCaS];
                }
            }
            else
            {
                stAdapAlg = FALSE;
            }
        }
    }
    else
    {
        /* Buffer access unsuccessful, restart */
        stAdapAlg = FALSE;
    }
    return (stAdapAlg);
}
__PRAGMA_USE__CODE__epm__NormalSpeed__END
#endif

#if (CAS_ADAP_SY == 3)
__PRAGMA_USE__CODE__epm__NormalSpeed__START
/**
 ***************************************************************************************************

 ***************************************************************************************************
 */
static void EpmCaS_CalcSegLenAdp(enum EpmHCaS_numCaS_t numCaS)
{
    uint8 ctEdge;
    if (SrvB_GetBit(EpmCaS_swtAdapInt, EPMCAS_REFADAPNOTUSED_POS))
    {
        EpmCaS_phiSegAdapRefPos[numCaS][0] = EpmCaS_phiRefPos[numCaS][0];
    }
    else
    {
        if (!SrvB_GetBit(EpmCaS_swtAdapInt, EPMCAS_PARTREFADAP_POS))
        {
            EpmCaS_phiSegAdapRefPos[numCaS][0] = EpmCaS_phiFirstAdapRefPos[numCaS][0];
        }
        else
        {
            /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant   EPM_PHIMAXMSK */
            EpmCaS_phiSegAdapRefPos[numCaS][0] =
                            (EpmCaS_phiRefPos[numCaS][0] -
                             SrvB_MulDiv16((sint32) EpmCaS_phiDiffAvrg[numCaS], EpmCaS_refAdapFac_C, CAS_FAC_ADAP_SY))
                                                     & (sint16)EPM_PHIMAXMSK;
        }
    }
    if (SrvB_GetBit(EpmCaS_swtAdapInt, EPMCAS_SEGLENADAP_POS))
    {
        for (ctEdge = 1; ctEdge <= EpmCaS_numSegSerLst[numCaS]; ctEdge++)
        {
            /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant   EPM_PHIMAXMSK */
            EpmCaS_phiSegAdapRefPos[numCaS][ctEdge] =
                (EpmCaS_phiSegAdapRefPos[numCaS][ctEdge - 1] +
                 (
                  (EpmCaS_phiAdapRefPos[numCaS][ctEdge ] - EpmCaS_phiAdapRefPos[numCaS][ctEdge - 1])
                  & (sint16)EPM_PHIMAXMSK
                 )
                ) & (sint16)EPM_PHIMAXMSK;
        }
    }
    else
    {
        for (ctEdge = 1; ctEdge <= EpmCaS_numSegSerLst[numCaS]; ctEdge++)
        {
            /* MISRA RULE 37 VIOLATION: overflow is avoided by system constant   EPM_PHIMAXMSK */
            EpmCaS_phiSegAdapRefPos[numCaS][ctEdge] =
                (EpmCaS_phiSegAdapRefPos[numCaS][ctEdge - 1] +
                 (
                  (EpmCaS_phiRefPos[numCaS][ctEdge ] - EpmCaS_phiRefPos[numCaS][ctEdge - 1])
                  & (sint16)EPM_PHIMAXMSK
                 )
                ) & (sint16)EPM_PHIMAXMSK;
        }
    }

}
__PRAGMA_USE__CODE__epm__NormalSpeed__END
#endif

#if (CAS_ADAP_SY == 3)
__PRAGMA_USE__CODE__epm__NormalSpeed__START
/**
 ***************************************************************************************************

 ***************************************************************************************************
 */
static void EpmCaS_CalcAgCaSOfs(enum EpmHCaS_numCaS_t numCaS)
{
    
    uint8 ctEdge;
    sint16 phiRefPos[EPMCAS_NUMSEG_SC];
    sint16 phiTempCorEng; // temperature correction factor
    //Message is copied to a local in order to avoid message copies
    phiTempCorEng = EpmCaS_phiTempCorEng[numCaS];
     	
    //calculate offset to the reference adaptation
    for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[numCaS]; ctEdge++)
    {
       // phiRefPos is at the current temperature
       phiRefPos[ctEdge] = EpmCaS_GetAgAdapRefPos(numCaS, ctEdge);
	   // phiRefPos is brought to reference temperature by subtracting it with temperature correction factor
        phiRefPos[ctEdge]= ((phiRefPos[ctEdge] - phiTempCorEng) & (sint16)EPM_PHIMAXMSK ) ;   
    }
	 
    EpmCaS_phiCaSOfsInt[numCaS] = EpmCaS_CalcAvgDiff_equiAg(EpmCaS_phiAdapRefPos[numCaS],phiRefPos,numCaS);
    //offset for the camshaft
    EpmCaS_phiCaSOfs[numCaS] = EpmCaS_phiCaSOfsInt[numCaS];
}

__PRAGMA_USE__CODE__epm__NormalSpeed__END
#endif


__PRAGMA_USE__CODE__epm__HighSpeed__START
/**
 ***************************************************************************************************
 * function to calculate start condition for adaptation
 *
 * This function returns the adapted reference position of the wished camshaft and the wished edge.
 *
 * \param numCaS: number of camshaft for which the edge should be read
 * \param numEdge: number of edge to be read
 ***************************************************************************************************
 */

static void EpmCaS_CalcAdpStrtCond(bool *stStrtAdapCond)
{
    #if ((CAS_ADAP_SY >= 2) || ((CAMSFT_VARIINTK_SC == 0) && (CAMSFT_VARIOUTL_SC == 0)))
    enum EpmHCaS_numCaS_t ctCaS;                                  // counter for camshaft number
    #endif
    bool bAdapPermission[NUMCASMAX]; // Fid Permission State

    #if ((EPMCAS_REFADPNTSTR_SC == 1) && (CAS_ADAP_SY >= 2))
    bool bRefAdapPermission[NUMCASMAX]; // Fid Permission State for reference adaptation
    #endif /*((EPMCAS_REFADPNTSTR_SC == 1) && (CAS_ADAP_SY >= 2))*/

    // /1/ read FId permission of all available CaSs into bAdapPermission
    #if (CAS_I1_SY == 1)
    // check for 1st intake camshaft
    if (DSM_GetDscPermission( FId_EpmCaSAdapCaSI1) &&
        (EpmCaS_stSnsrDeActvn[CAS_I1] == FALSE))
    {
        bAdapPermission[CAS_I1] = TRUE;
    }
    else
    {
        bAdapPermission[CAS_I1] = FALSE;
    }
    #endif

    #if (CAS_I2_SY == 1)
    // check for 2nd intake camhaft
    if (DSM_GetDscPermission( FId_EpmCaSAdapCaSI2 ) &&
        (EpmCaS_stSnsrDeActvn[CAS_I2] == FALSE))
    {
        bAdapPermission[CAS_I2] = TRUE;
    }
    else
    {
        bAdapPermission[CAS_I2] = FALSE;
    }
    #endif

    #if (CAS_O1_SY == 1)
    // check for 1st outlet camhaft
    if (DSM_GetDscPermission( FId_EpmCaSAdapCaSO1 ) &&
        (EpmCaS_stSnsrDeActvn[CAS_O1] == FALSE))
    {
        bAdapPermission[CAS_O1] = TRUE;
    }
    else
    {
        bAdapPermission[CAS_O1] = FALSE;
    }
    #endif

    #if (CAS_O2_SY == 1)
    // check for 2nd outlet camhaft
    if (DSM_GetDscPermission( FId_EpmCaSAdapCaSO2 ) &&
        (EpmCaS_stSnsrDeActvn[CAS_O2] == FALSE))
    {
        bAdapPermission[CAS_O2] = TRUE;
    }
    else
    {
        bAdapPermission[CAS_O2] = FALSE;
    }
    #endif

    #if ((EPMCAS_REFADPNTSTR_SC == 1) && (CAS_ADAP_SY >= 2))
    if (EpmCaS_refAdpnTstr!=0)
    {
        // /1/ read FId permission of all available CaSs into bRefAdapPermission
        #if (CAS_I1_SY == 1)
        // check for 1st intake camshaft
        if (DSM_GetDscPermission(FId_EpmCaSI1MntErrNoLrn))
        {
            bRefAdapPermission[CAS_I1] = FALSE;
        }
        else
        {
            bRefAdapPermission[CAS_I1] = TRUE;
        }
        #endif /*(CAS_I1_SY == 1)*/

        #if (CAS_I2_SY == 1)
        // check for 2nd intake camhaft
        if (DSM_GetDscPermission(FId_EpmCaSI2MntErrNoLrn))
        {
            bRefAdapPermission[CAS_I2] = FALSE;
        }
        else
        {
            bRefAdapPermission[CAS_I2] = TRUE;
        }
        #endif /*(CAS_I2_SY == 1)*/

        #if (CAS_O1_SY == 1)
        // check for 1st outlet camhaft
        if (DSM_GetDscPermission(FId_EpmCaSO1MntErrNoLrn))
        {
            bRefAdapPermission[CAS_O1] = FALSE;
        }
        else
        {
            bRefAdapPermission[CAS_O1] = TRUE;
        }
        #endif /*(CAS_O1_SY == 1)*/

        #if (CAS_O2_SY == 1)
        // check for 2nd outlet camhaft
        if (DSM_GetDscPermission(FId_EpmCaSO2MntErrNoLrn))
        {
            bRefAdapPermission[CAS_O2] = FALSE;
        }
        else
        {
            bRefAdapPermission[CAS_O2] = TRUE;
        }
        #endif /*(CAS_O2_SY == 1)*/
    }
    else
    {
        for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
        {
            bRefAdapPermission[ctCaS]=TRUE;
        }
    }
    #endif /*((EPMCAS_REFADPNTSTR_SC == 1) && (CAS_ADAP_SY >= 2))*/

    // /2/ calculate start and stop-conditions for adaptation.
#if ((CAMSFT_VARIINTK_SC == 0) && (CAMSFT_VARIOUTL_SC == 0))
    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
    {
        // adaptation is started automatically if CaS are fixed (system without camshaft control) and
        // no Error in FId:
        if ((Epm_stOpMode == EPM_MODE_OK)                   &&   // EPM is ok
            (Epm_nEng <= (EPMCAS_NADAPMAX * EPM_N_RES_REV)) &&   // Speed lower 2000 1/min
            #if (EPM_SYNCSLV_SY == 1)                            // Master/slave with sync via CAN:
            (Epm_stMSid != CPU_SLAVE_ECU)                   &&   // not a slave ECU
            #endif
            (bAdapPermission[ctCaS] != FALSE))                   // No Error on CaS, CrS
        {
            // set condition for all available CaS
            stStrtAdapCond[ctCaS] = TRUE;
        }
        else
        {
            stStrtAdapCond[ctCaS] = FALSE;
        }

        #if ((CAS_ADAP_SY == 3) && (HEM_SY > 0))
        /* No offset adaptation in HEM in case of no camshaft control */
        EpmCaS_flgStrtOffsAdpnHem[ctCaS] = FALSE;
        #endif
    }

    #if (CAS_ADAP_SY >= 2)
    // for systems without camshaft control reference adaptation is only possible by calibration
    if((EpmCaS_swtForceRefAdapOld == 0) && (EpmCaS_swtForceRefAdap_C == 1))
    {
        EpmCaS_bRefAdapExternReq = TRUE;
        #if (EPMCAS_REFADPNTSTR_SC == 1)
        if(EpmCaS_refAdpnTstr != 0)
        {
            //For external reference adaptation request set the DFC's to error state
            #if (CAS_I1_SY == 1)
            if (EpmCaS_stSnsrDeActvn[CAS_I1] == FALSE)
            {
                DSM_RepCheck(DFC_EpmCaSI1MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
            }
            #endif /*(CAS_I1_SY == 1)*/

            #if (CAS_I2_SY == 1)
            if (EpmCaS_stSnsrDeActvn[CAS_I2] == FALSE)
            {
                DSM_RepCheck(DFC_EpmCaSI2MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
            }
            #endif /*(CAS_I2_SY == 1)*/

            #if (CAS_O1_SY == 1)
            if (EpmCaS_stSnsrDeActvn[CAS_O1] == FALSE)
            {
                DSM_RepCheck(DFC_EpmCaSO1MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
            }
            #endif /*(CAS_O1_SY == 1)*/

            #if (CAS_O2_SY == 1)
            if (EpmCaS_stSnsrDeActvn[CAS_O2] == FALSE)
            {
                DSM_RepCheck(DFC_EpmCaSO2MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
            }
            #endif /*(CAS_O2_SY == 1)*/

            for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
            {
                bRefAdapPermission[ctCaS]=TRUE;
            }
        }
        #endif /*(EPMCAS_REFADPNTSTR_SC == 1)*/
    }
    EpmCaS_swtForceRefAdapOld = EpmCaS_swtForceRefAdap_C;
    #endif
#endif
///////////////////////////////////////////////////////////////////////////////////////////////////
//Block to handle start conditions for adaptation and reference adaptation for systems with camshaft control
///////////////////////////////////////////////////////////////////////////////////////////////////

    // adaptation is externally started (systems with camshaft control)
    #if ((CAS_I1_SY == 1) && (CAMSFT_VARIINTK_SC > 0))
    // check for 1st intake camshaft if adaptation is necessary
    if ((AirSys_bCaSEdgAdapIntk != FALSE) &&
        (bAdapPermission[CAS_I1]!= FALSE))
    {
        stStrtAdapCond[CAS_I1] = TRUE;
    }
    else
    {
        stStrtAdapCond[CAS_I1] = FALSE;
    }

        #if ((CAS_ADAP_SY == 3) && (HEM_SY > 0))
        /* Offset adaptation in HEM: 1st intake camshaft */
        /* Set "Start adaptation condition" if there is a request (rising edge) and no error */
        if ((bAdapPermission[CAS_I1]!= FALSE) &&
            (GEVCtl_flgReqOffsAdpnHemIntk != FALSE) && (EpmCaS_flgReqOffsAdpnIntkHemOld == FALSE))
        {
            EpmCaS_flgStrtOffsAdpnHem[CAS_I1] = TRUE;
        }
        else
        {
            /* Reset adaptation flag if there is 1)error 2)no request 3)finished adaptation */
            if ((bAdapPermission[CAS_I1]== FALSE) ||
                (GEVCtl_flgReqOffsAdpnHemIntk == FALSE) ||
                (EpmCaS_stOffsAdpnHem[CAS_I1] == EPMCAS_STFULLADAPHEM))
            {
                EpmCaS_flgStrtOffsAdpnHem[CAS_I1] = FALSE;
            }
        }
        #endif


    #endif

    #if ((CAS_I2_SY == 1) && (CAMSFT_VARIINTK_SC > 0))
    // check for 2nd intake camhaft if adaptation is necessary
    if ((AirSys_bCaSEdgAdapIntk != FALSE) &&
        (bAdapPermission[CAS_I2]!= FALSE))
    {
        stStrtAdapCond[CAS_I2] = TRUE;
    }
    else
    {
        stStrtAdapCond[CAS_I2] = FALSE;
    }

        #if ((CAS_ADAP_SY == 3) && (HEM_SY > 0))
        /* Offset adaptation in HEM: 2nd intake camshaft */
        /* Set "Start adaptation condition" if there is a request (rising edge) and no error */
        if ((bAdapPermission[CAS_I2]!= FALSE) &&
            (GEVCtl_flgReqOffsAdpnHemIntk != FALSE) && (EpmCaS_flgReqOffsAdpnIntkHemOld == FALSE))
        {
            EpmCaS_flgStrtOffsAdpnHem[CAS_I2] = TRUE;
        }
        else
        {
            /* Reset adaptation flag if there is 1)error 2)no request 3)finished adaptation */
            if ((bAdapPermission[CAS_I2]== FALSE) ||
                (GEVCtl_flgReqOffsAdpnHemIntk == FALSE) ||
                (EpmCaS_stOffsAdpnHem[CAS_I2] == EPMCAS_STFULLADAPHEM))
            {
                EpmCaS_flgStrtOffsAdpnHem[CAS_I2] = FALSE;
            }
        }
        #endif

    #endif

    #if ((CAS_O1_SY == 1) && (CAMSFT_VARIOUTL_SC > 0))
    // check for 1st outlet camhaft if adaptation is necessary
    if ((AirSys_bCaSEdgAdapExh  != FALSE) &&
        (bAdapPermission[CAS_O1]!= FALSE))
    {
        stStrtAdapCond[CAS_O1] = TRUE;
    }
    else
    {
        stStrtAdapCond[CAS_O1] = FALSE;
    }

        #if ((CAS_ADAP_SY == 3) && (HEM_SY > 0))
        /* Offset adaptation in HEM: 1st Outlet camshaft */
        /* Set "Start adaptation condition" if there is a request (rising edge) and no error */
        if ((bAdapPermission[CAS_O1]!= FALSE) &&
            (GEVCtl_flgReqOffsAdpnHemOutl != FALSE) && (EpmCaS_flgReqOffsAdpnOutlHemOld == FALSE))
        {
            EpmCaS_flgStrtOffsAdpnHem[CAS_O1] = TRUE;
        }
        else
        {
            /* Reset adaptation flag if there is 1)error 2)no request 3)finished adaptation */
            if ((bAdapPermission[CAS_O1]== FALSE) ||
                (GEVCtl_flgReqOffsAdpnHemOutl == FALSE) ||
                (EpmCaS_stOffsAdpnHem[CAS_O1] == EPMCAS_STFULLADAPHEM))
            {
                EpmCaS_flgStrtOffsAdpnHem[CAS_O1] = FALSE;
            }
        }
        #endif


    #endif

    #if ((CAS_O2_SY == 1) && (CAMSFT_VARIOUTL_SC > 0))
    // check for 2nd outlet camhaft if adaptation is necessary
    if ((AirSys_bCaSEdgAdapExh  != FALSE) &&
        (bAdapPermission[CAS_O2]!= FALSE))
    {
        stStrtAdapCond[CAS_O2] = TRUE;
    }
    else
    {
        stStrtAdapCond[CAS_O2] = FALSE;
    }

        #if ((CAS_ADAP_SY == 3) && (HEM_SY > 0))
        /* Offset adaptation in HEM: 2nd Outlet camshaft */
        /* Set "Start adaptation condition" if there is a request (rising edge) and no error */
        if ((bAdapPermission[CAS_O2]!= FALSE) &&
            (GEVCtl_flgReqOffsAdpnHemOutl != FALSE) && (EpmCaS_flgReqOffsAdpnOutlHemOld == FALSE))
        {
            EpmCaS_flgStrtOffsAdpnHem[CAS_O2] = TRUE;
        }
        else
        {
            /* Reset adaptation flag if there is 1)error 2)no request 3)finished adaptation */
            if ((bAdapPermission[CAS_O2]== FALSE) ||
                (GEVCtl_flgReqOffsAdpnHemOutl == FALSE) ||
                (EpmCaS_stOffsAdpnHem[CAS_O2] == EPMCAS_STFULLADAPHEM))
            {
                EpmCaS_flgStrtOffsAdpnHem[CAS_O2] = FALSE;
            }
        }
        #endif


    #endif

    #if ((CAS_ADAP_SY == 3) && (HEM_SY > 0))

    #if ((CAMSFT_VARIINTK_SC > 0)&& ((CAS_I1_SY == 1) || (CAS_I2_SY == 1)))
    EpmCaS_flgReqOffsAdpnIntkHemOld = GEVCtl_flgReqOffsAdpnHemIntk;
    #endif

    #if ((CAMSFT_VARIOUTL_SC > 0)&& ((CAS_O1_SY == 1) || (CAS_O2_SY == 1)))
    EpmCaS_flgReqOffsAdpnOutlHemOld = GEVCtl_flgReqOffsAdpnHemOutl;
    #endif

    #endif

    #if (CAS_ADAP_SY >= 2)          // start reference adaptation by calibration
    if((EpmCaS_swtForceRefAdapOld == 0) && (EpmCaS_swtForceRefAdap_C == 1))
    {
        EpmCaS_bRefAdapExternReq = TRUE;
        #if (EPMCAS_REFADPNTSTR_SC == 1)
        if(EpmCaS_refAdpnTstr != 0)
        {
            //For external reference adaptation request set the DFC's to error state
            #if (CAS_I1_SY == 1)
            if (EpmCaS_stSnsrDeActvn[CAS_I1] == FALSE)
            {
                DSM_RepCheck(DFC_EpmCaSI1MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
            }
            #endif /*(CAS_I1_SY == 1)*/

            #if (CAS_I2_SY == 1)
            if (EpmCaS_stSnsrDeActvn[CAS_I2] == FALSE)
            {
                DSM_RepCheck(DFC_EpmCaSI2MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
            }
            #endif /*(CAS_I2_SY == 1)*/

            #if (CAS_O1_SY == 1)
            if (EpmCaS_stSnsrDeActvn[CAS_O1] == FALSE)
            {
                DSM_RepCheck(DFC_EpmCaSO1MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
            }
            #endif /*(CAS_O1_SY == 1)*/

            #if (CAS_O2_SY == 1)
            if (EpmCaS_stSnsrDeActvn[CAS_O2] == FALSE)
            {
                DSM_RepCheck(DFC_EpmCaSO2MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
            }
            #endif /*(CAS_O2_SY == 1)*/

            for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
            {
                bRefAdapPermission[ctCaS]=TRUE;
            }
        }
        #endif /*(EPMCAS_REFADPNTSTR_SC == 1)*/
    }
    EpmCaS_swtForceRefAdapOld = EpmCaS_swtForceRefAdap_C;


    #if ( ((CAMSFT_VARIINTK_SC > 0) && ((CAS_I1_SY > 0)||(CAS_I2_SY > 0))) ||   \
          ((CAMSFT_VARIOUTL_SC > 0) && ((CAS_O1_SY > 0)||(CAS_O2_SY > 0))) )
    if ((EpmCaS_bCaSRefAdapOld == FALSE) && (AirSys_bCaSRefAdap != FALSE))
    {
        EpmCaS_bRefAdapExternReq = TRUE;
    }
    EpmCaS_bCaSRefAdapOld = AirSys_bCaSRefAdap;
    #endif
    #endif
///////////////////////////////////////////////////////////////////////////////////////////////////
//end of block to handle start conditions for adaptation and reference adaptation for systems with camshaft control
///////////////////////////////////////////////////////////////////////////////////////////////////

    #if ((EPMCAS_REFADPNTSTR_SC == 1) && (CAS_ADAP_SY >= 2))
    /* Set "Start reference adaptation condition" if there is a request (rising edge) */
    if(EpmCaS_refAdpnTstr != 0)
    {
        // start reference adaptation by tester request
        if((EpmCaS_flgStrtRefAdpnOld == FALSE) &&
        #if(QCKSTRTSPCVERS_SC==0)
        (GET_BasSvrAppl_bfaCamsftRefAdpn != FALSE)
        #elif(QCKSTRTSPCVERS_SC==2) /*QCKSTRTSPCVERS_SC==2*/
        (BasSvrAppl_St_Prm == EpmCaS_refAdpnShtrpPrm_C)
        #endif /*(QCKSTRTSPCVERS_SC==0)*/
        )
        {
            EpmCaS_bRefAdapExternReq = TRUE;
        }

        #if(QCKSTRTSPCVERS_SC==0)
        EpmCaS_flgStrtRefAdpnOld = GET_BasSvrAppl_bfaCamsftRefAdpn;
        #elif(QCKSTRTSPCVERS_SC==2) /*QCKSTRTSPCVERS_SC==2*/
        if(BasSvrAppl_St_Prm == EpmCaS_refAdpnShtrpPrm_C)
        {
            EpmCaS_flgStrtRefAdpnOld = TRUE;
        }
        else
        {
            EpmCaS_flgStrtRefAdpnOld = FALSE;
        }
        #endif /*(QCKSTRTSPCVERS_SC==0)*/
    }
    #endif /*((EPMCAS_REFADPNTSTR_SC == 1) && (CAS_ADAP_SY >= 2))*/


    #if (CAS_ADAP_SY >= 2)
    for (ctCaS = (enum EpmHCaS_numCaS_t)0; ctCaS < NUMCASMAX; ctCaS++)
    {
        // check for start request of reference adaptation
        if ((EpmCaS_bRefAdapExternReq) && (EpmCaS_stSnsrDeActvn[ctCaS] == FALSE))          
        {
            if ((EpmCaS_stRefAdap [ctCaS] == EPMCAS_NOREQREFADAP)
            #if (EPMCAS_REFADPNTSTR_SC == 1)
            && (bRefAdapPermission[ctCaS]==TRUE)
            #endif /*(EPMCAS_REFADPNTSTR_SC == 1)*/
            )
            {

                EpmCaS_phiDiffAvrgLim [ctCaS] = 0;              // reset the mount offset angle
                EpmCaS_stRefAdap [ctCaS] = EPMCAS_REQREFADAP;   // set reference adaptation request
                // Reset the adaptation to allow the mount check function to run in EPMCAS_STADAP
                EpmCaS_IniAdap (ctCaS);
            }
        }
        else
        {
            if (EpmCaS_stRefAdap [ctCaS] == EPMCAS_REFADAPSTOP)
            {
                EpmCaS_stRefAdap [ctCaS] = EPMCAS_NOREQREFADAP; // clear reference adaptation request
            }
        }
    }
    EpmCaS_bRefAdapExternReq = FALSE;    //reference adaptation must run only once
    #endif
}
__PRAGMA_USE__CODE__epm__NormalSpeed__END

/**
 ***************************************************************************************************
 * function to read the adapted reference position
 *
 * This function returns the adapted reference position of the wished camshaft and the wished edge.
 *
 * \param numCaS: number of camshaft for which the edge should be read
 * \param numEdge: number of edge to be read
 ***************************************************************************************************
 */
sint16 EpmCaS_GetAgAdapRefPos(enum EpmHCaS_numCaS_t numCaS, uint32 numEdge)
{
    sint16 phiRefPos = 0;
    sint16                  phiTempCorEng; // temperature correction factor
    //Message is copied to a local in order to avoid message copies
    phiTempCorEng = EpmCaS_phiTempCorEng[numCaS];
    #if (CAMSFT_ADPNCLB_SC == 1)

    if(EpmCaS_swtAdpClb_C == 1)
    {
        
        phiRefPos =
            (EpmCaS_phiAdapRefPos[numCaS][numEdge] +
            (EpmCaS_phiDiffCal2AdapEqAvg[numCaS] - EpmCaS_phiAdpClb_CA[numCaS])) & (sint16)EPM_PHIMAXMSK;
        /* phiRefPos is at reference temperature,this is brought to current temperature 
        by adding temperature correction factor*/
        phiRefPos = ((phiRefPos + phiTempCorEng) & (sint16)EPM_PHIMAXMSK);	
		
        return (phiRefPos);
    }
    else
    #endif
    {
        #if (CAS_ADAP_SY == 3)

        

        //reference adaptation values used for reference
        if (
             !SrvB_GetBit(EpmCaS_swtAdapInt, EPMCAS_REFADAPNOTUSED_POS) &&
             !SrvB_GetBit(EpmCaS_swtAdapInt, EPMCAS_PARTREFADAP_POS) &&
             !SrvB_GetBit(EpmCaS_swtAdapInt, EPMCAS_SEGLENADAP_POS)
           )
        {
        phiRefPos = EpmCaS_phiFirstAdapRefPos[numCaS][numEdge];

        }
        //calibration values used for reference
        else if( SrvB_GetBit(EpmCaS_swtAdapInt, EPMCAS_REFADAPNOTUSED_POS) &&
                !SrvB_GetBit(EpmCaS_swtAdapInt, EPMCAS_PARTREFADAP_POS) &&
                !SrvB_GetBit(EpmCaS_swtAdapInt, EPMCAS_SEGLENADAP_POS)
               )
        {
            phiRefPos = EpmCaS_phiRefPos[numCaS][numEdge];
        }
        //part reference adaptation or segment length corrected reference adaptation values used for reference
        else
        {
            phiRefPos = EpmCaS_phiSegAdapRefPos[numCaS][numEdge];
        }

        #if (HEM_SY > 0)
        if (AirSys_bHemAirSync != FALSE)
        {
        /* If HEM mode is activated, return offset corrected reference angles */
        phiRefPos = ( phiRefPos + EpmCaS_agOffsAdpnHem[numCaS][numEdge] )
                    & (sint16)EPM_PHIMAXMSK;
					
        }
        #endif
		/* phiRef is at reference temperature,this is brought to current temperature 
        by adding temperature correction factor*/
       phiRefPos = ((phiRefPos + phiTempCorEng) & (sint16)EPM_PHIMAXMSK);	

        return(phiRefPos);

        #else
        phiRefPos = EpmCaS_phiAdapRefPos[numCaS][numEdge];
        /* phiRef is at reference temperature,this is brought to current temperature 
        by adding temperature correction factor*/
        phiRefPos = ((phiRefPos + phiTempCorEng) & (sint16)EPM_PHIMAXMSK);	
        return(phiRefPos);
        #endif
    }
}

#if (CAS_ADAP_SY >= 2)  // SW with reference adaptation
__PRAGMA_USE__CODE__epm__NormalSpeed__START
/**
 ***************************************************************************************************
 * function to check the request for reference position stored in the EEPROM and to start
 * reference adaptation if necessary
 *
 * \param numCaS: number of camshaft for which the edge should be read
 ***************************************************************************************************
 */

static void EpmCaS_CheckRefAdapStart(enum EpmHCaS_numCaS_t numCaS)
{
    if(SrvB_GetBit(EpmCaS_EEPData.stReqRefAdap_u8, numCaS)
    #if(EPMCAS_REFADPNTSTR_SC == 1) // Condition to stop automatic trigger of reference adaptation
    && ((EpmCaS_refAdpnTstr == 0)||(EpmCaS_stRefAdap [numCaS] == EPMCAS_REQREFADAP))
    // using EEP data in case of EpmCaS_refAdpnTstr_C == 1
    #endif /*(EPMCAS_REFADPNTSTR_SC == 1)*/
    )
    {
        EpmCaS_phiDiffAvrgLim [numCaS] = 0;            // reset the mount offset angle
        EpmCaS_stRefAdap [numCaS] = EPMCAS_REQREFADAP; // set reference adaptation request

        // Reset the adaptation to allow the mount check function to run in EPMCAS_STADAP
        EpmCaS_IniAdap (numCaS);
    }
    else
    {
        EpmCaS_stRefAdap [numCaS] = EPMCAS_NOREQREFADAP; // reset reference adaptation request

        EpmCaS_phiDiffAvrgLim [numCaS] = SrvB_RangeLimiter_S16 (EpmCaS_phiDiffAvrg [numCaS],
                                                    -EpmCaS_phiMntMax_C, EpmCaS_phiMntMax_C);
    }
}
__PRAGMA_USE__CODE__epm__NormalSpeed__END

__PRAGMA_USE__CODE__epm__NormalSpeed__START
/**
 ***************************************************************************************************
 * function to store the adapted reference position to the EEPROM
 *
 * \param numCaS: number of camshaft for which the edge should be read
 ***************************************************************************************************
 */

static void EpmCaS_EEPWrite(enum EpmHCaS_numCaS_t numCaS)
{

    if( (EpmCaS_stRefAdap [numCaS] == EPMCAS_REQREFADAP)|| //condition for saving the request of the  reference adaptation
        (EpmCaS_stRefAdap [numCaS] == EPMCAS_REFADAPWRITE)||//condition for saving the results of the  reference adaptation and to withdraw the request
        (EpmCaS_stRefAdap [numCaS] == EPMCAS_REFADAPERR) )//condition for saving the request of the  reference adaptation in case of error
    {
        if(EpmCaS_stRefAdap [numCaS] == EPMCAS_REFADAPWRITE)
        {
            //in case of success do not start reference adaptation in the next driving
            //cycle and store status for completed reference adaptation
            SrvB_ClrBit(EpmCaS_EEPData.stReqRefAdap_u8,numCaS);//clear request bit
            SrvB_SetBit(EpmCaS_EEPData.stReqRefAdap_u8,numCaS+EPMCAS_NUMMAX_SUPPORTED_CAS);//set bit for successful ref adap
        }
        else
        {
            //either an error or pending request, start reference adaptation in the next driving
            //cycle and store status for not completed reference adaptation
            SrvB_SetBit(EpmCaS_EEPData.stReqRefAdap_u8,numCaS);//set request bit
            SrvB_ClrBit(EpmCaS_EEPData.stReqRefAdap_u8,numCaS+EPMCAS_NUMMAX_SUPPORTED_CAS);//clear bit for successful ref adap
        }
        #if (CAS_ADAP_SY == 2)
        #ifdef EEP_EPMCAS_PHIDIFFAVRG_S16//if only one value is stored in EEP
        EpmCaS_EEPData.phiDiffAvrg_s16 = EpmCaS_phiDiffAvrg  [numCaS];
        #else //if more than one value is stored in EEP
        EpmCaS_EEPData.phiDiffAvrg_as16[numCaS] = EpmCaS_phiDiffAvrg  [numCaS];
        #endif


        #elif (CAS_ADAP_SY == 3)
        switch (numCaS)
        {
            #if (CAS_I1_SY == 1)
            case CAS_I1:
            {
                /* MISRA RULE 86 VIOLATION: return value not needed */
                SrvB_MemCopy(   &EpmCaS_EEPData.phiDiffCal2FirstAdapCaSI1_as16,
                                &EpmCaS_phiDiffCal2Adap[numCaS],
                                sizeof(EpmCaS_EEPData.phiDiffCal2FirstAdapCaSI1_as16));
                break;
            }
            #endif
            #if (CAS_I2_SY == 1)
            case CAS_I2:
            {
                /* MISRA RULE 86 VIOLATION: return value not needed */
                SrvB_MemCopy(   &EpmCaS_EEPData.phiDiffCal2FirstAdapCaSI2_as16,
                                &EpmCaS_phiDiffCal2Adap[numCaS],
                                sizeof(EpmCaS_EEPData.phiDiffCal2FirstAdapCaSI2_as16));
                break;
            }
            #endif
            #if (CAS_O1_SY == 1)
            case CAS_O1:
            {
                /* MISRA RULE 86 VIOLATION: return value not needed */
                SrvB_MemCopy(   &EpmCaS_EEPData.phiDiffCal2FirstAdapCaSO1_as16,
                                &EpmCaS_phiDiffCal2Adap[numCaS],
                                sizeof(EpmCaS_EEPData.phiDiffCal2FirstAdapCaSO1_as16));
                break;
            }
            #endif
            #if (CAS_O2_SY == 1)
            case CAS_O2:
            {
                /* MISRA RULE 86 VIOLATION: return value not needed */
                SrvB_MemCopy(   &EpmCaS_EEPData.phiDiffCal2FirstAdapCaSO2_as16,
                                &EpmCaS_phiDiffCal2Adap[numCaS],
                                sizeof(EpmCaS_EEPData.phiDiffCal2FirstAdapCaSO2_as16));
                break;
            }
            #endif
            default:
            {
                //wrong camshaft number, do nothing
                break;
            }
        }
        #endif

        if (Eep_WriteRam(EEP_EPMCAS, &EpmCaS_EEPData) == EEP_WRITERAM_I_SUCCEEDED)
        {
            if( (EpmCaS_stRefAdap [numCaS] == EPMCAS_REFADAPWRITE)
                ||
                (EpmCaS_stRefAdap [numCaS] == EPMCAS_REFADAPERR) )
            {
                // mountcheck has successful finished  or has found an error
                // now it can stop
                // if the state is EPMCAS_REQREFADAP only mount check request was written

                #if (EPMCAS_REFADPNTSTR_SC == 1)
                if(EpmCaS_refAdpnTstr != 0)
                {
                    if (EpmCaS_stRefAdap [numCaS] == EPMCAS_REFADAPWRITE)
                    {
                        switch (numCaS)
                        {
                            #if (CAS_I1_SY == 1)
                            case CAS_I1:
                            {
                                DSM_RepCheck(DFC_EpmCaSI1MntErrNoLrn, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
                                break;
                            }
                            #endif /*(CAS_I1_SY == 1)*/

                            #if (CAS_I2_SY == 1)
                            case CAS_I2:
                            {
                                DSM_RepCheck(DFC_EpmCaSI2MntErrNoLrn, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
                                break;
                            }
                            #endif /*(CAS_I2_SY == 1)*/

                            #if (CAS_O1_SY == 1)
                            case CAS_O1:
                            {
                                DSM_RepCheck(DFC_EpmCaSO1MntErrNoLrn, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
                                break;
                            }
                            #endif /*(CAS_O1_SY == 1)*/

                            #if (CAS_O2_SY == 1)
                            case CAS_O2:
                            {
                                DSM_RepCheck(DFC_EpmCaSO2MntErrNoLrn, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
                                break;
                            }
                            #endif /*(CAS_O2_SY == 1)*/
                            default:
                            {
                                //wrong camshaft number, do nothing
                                break;
                            }
                        }
                    }
                }
                #endif /*(EPMCAS_REFADPNTSTR_SC == 1)*/

                EpmCaS_stRefAdap [numCaS]    = EPMCAS_REFADAPSTOP;
            }
        }
    }
}
__PRAGMA_USE__CODE__epm__NormalSpeed__END
#endif


/**
 ***************************************************************************************************
 * function returns the state of reference adaptation
 *
 * \param numCaS: number of camshaft
 ***************************************************************************************************
 */
uint8 EpmCaS_CheckRefAdapState(enum EpmHCaS_numCaS_t numCaS)
{
    uint8 retval;
    #if (CAS_ADAP_SY>=2)
    if(SrvB_GetBit(EpmCaS_EEPData.stReqRefAdap_u8,numCaS+4))
    {
        retval = EPMCAS_STFULLADAP;
    }
    else
    {
        if(SrvB_GetBit(EpmCaS_EEPData.stReqRefAdap_u8,numCaS))
        {
            retval = EpmCaS_stAdap[numCaS];
        }
        else
        {
            retval = EPMCAS_STNOADAP;
        }
    }
    #else
    PARAM_UNUSED(numCaS);
    retval = EPMCAS_STNOADAP;
    #endif
    return (retval);
}

static sint16 EpmCaS_CalcAvgDiff_equiAg(const sint16 *phiRef, const sint16 *phiCur,enum EpmHCaS_numCaS_t ctCaS)
{
    // calc average deviation phiDiffAvrg with equdistant edges:
    sint32 phiDiffAvrg = 0;
    sint16 phiDiff;
    uint8  ctEdge;

    for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[ctCaS]; ctEdge++)
    {
        // accumulate differences of equidistant edges
        if (SrvB_GetBit(EpmCaS_dSegSeriesInt[ctCaS][ctEdge],EPMCAS_EQUIDEDGE_POS))
        {
            phiDiff = phiRef[ctEdge] - phiCur[ctEdge];
            if ( phiDiff >  PHI(360) )
            {
                // phiDiff > 360 deg -> subtract maximum angle of system
                // difference must be between -360 deg and +360 deg
                phiDiff = (sint16)(phiDiff - EPM_PHIMAX);
            }
            else if ( phiDiff <  ( - (PHI(360) ) ) )
            {
                // phiDiff < -360 deg -> add maximum angle of system
                // difference must be between -360 deg and +360 deg
                phiDiff = (sint16)(phiDiff + EPM_PHIMAX);
            }
            else
            {
                // do nothing
            }
            phiDiffAvrg += phiDiff;
        }
    }
    // divide by number of edges in working cycle:
    phiDiffAvrg = SrvB_Div16( phiDiffAvrg, (sint32) EpmCaS_numEquiEdge[ctCaS]);
    return ((sint16) phiDiffAvrg);
}

static bool EpmCaS_CheckResetCond(enum EpmHCaS_numCaS_t numCaS)
{
    bool retval;
    retval = TRUE;
    switch(numCaS)
    {
    #if (CAS_I1_SY==1)
        case CAS_I1:
        {
            if(DSM_GetDscPermission (FId_EpmCaSAdapRstI1))
            {
                retval=FALSE;
            }
            break;
        }
    #endif
    #if (CAS_O1_SY==1)
        case CAS_O1:
        {
            if(DSM_GetDscPermission (FId_EpmCaSAdapRstO1))
            {
                retval=FALSE;
            }
            break;
        }
    #endif
    #if (CAS_I2_SY==1)
        case CAS_I2:
        {
            if(DSM_GetDscPermission (FId_EpmCaSAdapRstI2))
            {
                retval=FALSE;
            }
            break;
        }
    #endif
    #if (CAS_O2_SY==1)
        case CAS_O2:
        {
            if(DSM_GetDscPermission (FId_EpmCaSAdapRstO2))
            {
                retval=FALSE;
            }
            break;
        }
    #endif
        default:
        {
            retval=TRUE;
            break;
        }

    }
    return(retval);
}

#if ((EPMCAS_REFADPNTSTR_SC == 1)&&(CAS_ADAP_SY >= 2))
/**
 ***************************************************************************************************
 * Reset learned/saved reference adaptation status and values with diagnosis tester
 *
 * This function is called from avs to set the pre-conditions to start the reference adaptation
 * when there is reference adaptation learn request from comdia.
 *
 * Changes of set value is compatible for both MED17 and MDG.

 * \param    - buffer - pointer to AVS data (not used)
 * \return   -
 * \retval   - result of avs function always successfull EpmCaS_refAdpnTstr_C!=0
 *           - EpmCaS_refAdpnTstr_C==0 this function is disabled hence returns AVS_SET_E_NOTSUPP_E
 ***************************************************************************************************
 */
#if(ECU_GENR_SY != 6)
uint8 EpmCaS_RefAdapRst(uint8 *buffer)
#else
AVS_SetReturn_t EpmCaS_RefAdapRst(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason )
#endif /*(ECU_GENR_SY != 6)*/
{
    #if(ECU_GENR_SY != 6)
    uint8 retVal;
    #else
    AVS_GetReturn_t retVal;
    #endif /*(ECU_GENR_SY != 6)*/
    if(EpmCaS_refAdpnTstr != 0)
    {
        PARAM_UNUSED(buffer);        
                    
        /* MISRA RULE 86 VIOLATION: return value not needed */
        SrvB_MemFill(&EpmCaS_stRefAdap, EPMCAS_NOREQREFADAP, sizeof(EpmCaS_stRefAdap));
        /* MISRA RULE 86 VIOLATION: return value not needed */
        SrvB_MemFill(&EpmCaS_phiDiffAvrgLim, 0, sizeof(EpmCaS_phiDiffAvrgLim[0])*NUMCASMAX);

        #if (CAS_I1_SY == 1)
        if(EpmCaS_stSnsrDeActvn[CAS_I1] == FALSE)
        {
            SrvB_SetBit(EpmCaS_EEPData.stReqRefAdap_u8,CAS_I1);//set request bit
            SrvB_ClrBit(EpmCaS_EEPData.stReqRefAdap_u8,CAS_I1+EPMCAS_NUMMAX_SUPPORTED_CAS);//clear bit for successful ref adap
            DSM_RepCheck(DFC_EpmCaSI1MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
        }
        #endif /*(CAS_I1_SY == 1)*/

        #if (CAS_I2_SY == 1)
        if(EpmCaS_stSnsrDeActvn[CAS_I2] == FALSE)
        {
            SrvB_SetBit(EpmCaS_EEPData.stReqRefAdap_u8,CAS_I2);//set request bit
            SrvB_ClrBit(EpmCaS_EEPData.stReqRefAdap_u8,CAS_I2+EPMCAS_NUMMAX_SUPPORTED_CAS);//clear bit for successful ref adap
            DSM_RepCheck(DFC_EpmCaSI2MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
        }
        #endif /*(CAS_I2_SY == 1)*/

        #if (CAS_O1_SY == 1)
        if(EpmCaS_stSnsrDeActvn[CAS_O1] == FALSE)
        {
            SrvB_SetBit(EpmCaS_EEPData.stReqRefAdap_u8,CAS_O1);//set request bit
            SrvB_ClrBit(EpmCaS_EEPData.stReqRefAdap_u8,CAS_O1+EPMCAS_NUMMAX_SUPPORTED_CAS);//clear bit for successful ref adap
            DSM_RepCheck(DFC_EpmCaSO1MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
        }
        #endif /*(CAS_O1_SY == 1)*/

        #if (CAS_O2_SY == 1)
        if(EpmCaS_stSnsrDeActvn[CAS_O2] == FALSE)
        {
            SrvB_SetBit(EpmCaS_EEPData.stReqRefAdap_u8,CAS_O2);//set request bit
            SrvB_ClrBit(EpmCaS_EEPData.stReqRefAdap_u8,CAS_O2+EPMCAS_NUMMAX_SUPPORTED_CAS);//clear bit for successful ref adap
            DSM_RepCheck(DFC_EpmCaSO2MntErrNoLrn, DSM_FAULT_PERCENT_100, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_100, 0);
        }
        #endif /*(CAS_O2_SY == 1)*/

        EpmCaS_cntrRstRefAdpnTstr++;
        if(EpmCaS_cntrRstRefAdpnTstr == 255)
        {
            EpmCaS_cntrRstRefAdpnTstr = 100;
        }

        retVal = AVS_SET_I_SUCCEEDED_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    else
    {
        retVal = AVS_SET_E_NOTSUPP_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    return retVal;
}

#if (CAS_I1_SY == 1)
/**
 ***************************************************************************************************
 * Read learned/saved reference adaptation values
 *
 * This function is called from avs to read status and offset of equidistant camshaft edges values
 * via diagnosis tester for Intake camshaft bank 1 sensor.
 *
 * Changes of set value is compatible for both MED17 and MDG.

 * \param    - buffer - pointer to AVS data
 * \return   -
 * \retval   - result of avs function always successfull EpmCaS_refAdpnTstr_C!=0
 *           - EpmCaS_refAdpnTstr_C==0 this function is disabled hence returns AVS_GET_E_ERROR_E
 ***************************************************************************************************
 */
#if(ECU_GENR_SY != 6)
uint8 EpmCaS_CaSI1_AvsGetValues(uint8 *buffer)
#else
AVS_GetReturn_t EpmCaS_CaSI1_AvsGetValues(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason )
#endif /*(ECU_GENR_SY != 6)*/
{
    #if(ECU_GENR_SY != 6)
    uint8 retVal;
    #else
    AVS_GetReturn_t retVal;
    #endif /*(ECU_GENR_SY != 6)*/

    if((EpmCaS_refAdpnTstr != 0) && (EpmCaS_stEEPReadSuccesful) &&
       (EpmCaS_stSnsrDeActvn[CAS_I1] == FALSE))
    {
        buffer[0] = EpmCaS_EEPData.stReqRefAdap_u8;
        #if(CAS_ADAP_SY == 2)
        EpmCaS_SetS16ToByteBuffer(&buffer[1],EpmCaS_EEPData.phiDiffAvrg_as16[CAS_I1]);
        #endif /*(CAS_ADAP_SY == 2)*/
        #if(CAS_ADAP_SY == 3)
        EpmCaS_SetS16Array1DToByteBuffer(&buffer[1], EpmCaS_EEPData.phiDiffCal2FirstAdapCaSI1_as16, 10);
        #endif /*(CAS_ADAP_SY == 3)*/

        retVal = AVS_GET_I_SUCCEEDED_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    else
    {
        retVal = AVS_GET_E_ERROR_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    return retVal;
}

/**
 ***************************************************************************************************
 * Set learned reference adaptation values
 *
 * This function is called from avs to set status and offset of equidistant camshaft edges values
 * via diagnosis tester for Intake camshaft bank 1 sensor.
 *
 * Changes of set value is compatible for both MED17 and MDG.

 * \param    - buffer - pointer to AVS data
 * \return   -
 * \retval   - AVS_SET_I_SUCCEEDED_E - if the set was successfull
 *           - AVS_SET_E_OUTOFRANGE_E - if the values provided by tester are outofrange
 *           - AVS_SET_E_NOTSUPP_E - if EpmCaS_refAdpnTstr_C==0 this function is disabled
 ***************************************************************************************************
 */
#if(ECU_GENR_SY != 6)
uint8 EpmCaS_CaSI1_AvsSetValues(uint8 *buffer)
#else
AVS_SetReturn_t EpmCaS_CaSI1_AvsSetValues(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason )
#endif /*(ECU_GENR_SY != 6)*/
{
    bool flgOutOfRange;
    sint16  phiDiffAvrg_as16;
    #if(CAS_ADAP_SY == 3)
    int ctEdge;
    sint16  phiDiffCal2FirstAdap_as16[10];
    #endif

    #if(ECU_GENR_SY != 6)
    uint8 retVal;
    #else
    AVS_GetReturn_t retVal;
    #endif /*(ECU_GENR_SY != 6)*/

    if((EpmCaS_refAdpnTstr != 0)&&(DSM_GetDscPermission(FId_EpmCaSI1MntErrNoLrn) == FALSE) &&
       (EpmCaS_stSnsrDeActvn[CAS_I1] == FALSE))
    {
        retVal = AVS_SET_E_INVALIDDATA_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/

        #if(CAS_ADAP_SY == 2)
        phiDiffAvrg_as16 = EpmCaS_GetS16FromByteBuffer(&buffer[1]);
        #endif /*(CAS_ADAP_SY == 2)*/
        #if(CAS_ADAP_SY == 3)
        EpmCaS_GetS16Array1DFromByteBuffer(&buffer[1], phiDiffCal2FirstAdap_as16, 10);
        // /1/../3/ calc average deviation phiDiffAvrg_as16 with equdistant edges:
        phiDiffAvrg_as16 = 0;
        for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[CAS_I1]; ctEdge++)
        {
            // accumulate differences of equidistant edges
            if (SrvB_GetBit(EpmCaS_dSegSeriesInt[CAS_I1][ctEdge],EPMCAS_EQUIDEDGE_POS))
            {
                phiDiffAvrg_as16 += phiDiffCal2FirstAdap_as16 [ctEdge];
            }
        }
        // /4/ divide by number of edges in working cycle:
        phiDiffAvrg_as16 /= EpmCaS_numEquiEdge[CAS_I1];
        #endif /*(CAS_ADAP_SY == 3)*/

        if(SrvB_IntervalClosed_S32_B(EpmCaS_phiMntErrMin, phiDiffAvrg_as16, EpmCaS_phiMntErrMax))
        {
            flgOutOfRange = FALSE;
        }
        else
        {
            flgOutOfRange = TRUE;
        }

        if (flgOutOfRange == FALSE)
        {
            EpmCaS_EEPData.stReqRefAdap_u8 = buffer[0];
            #if(CAS_ADAP_SY == 2)
            EpmCaS_EEPData.phiDiffAvrg_as16[CAS_I1] = phiDiffAvrg_as16;
            #endif /*(CAS_ADAP_SY == 2)*/
            #if(CAS_ADAP_SY == 3)
            /* MISRA RULE 86 VIOLATION: return value not needed */
            SrvB_MemCopy(&EpmCaS_EEPData.phiDiffCal2FirstAdapCaSI1_as16,
                                            &phiDiffCal2FirstAdap_as16,
                                            sizeof(EpmCaS_EEPData.phiDiffCal2FirstAdapCaSI1_as16));
            #endif /*(CAS_ADAP_SY == 3)*/
            if (Eep_WriteRam(EEP_EPMCAS, &EpmCaS_EEPData) == EEP_WRITERAM_I_SUCCEEDED)
            {
                DSM_RepCheck(DFC_EpmCaSI1MntErrNoLrn, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
                retVal = AVS_SET_I_SUCCEEDED_E;
            }
        }
        else
        {
            retVal = AVS_SET_E_OUTOFRANGE_E;
        }
    }
    else
    {
        retVal = AVS_SET_E_NOTSUPP_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    return retVal;
}
#endif /*(CAS_I1_SY == 1)*/

#if (CAS_I2_SY == 1)
/**
 ***************************************************************************************************
 * Read learned/saved reference adaptation values
 *
 * This function is called from avs to read status and offset of equidistant camshaft edges values
 * via diagnosis tester for Intake camshaft bank 2 sensor.
 *
 * Changes of set value is compatible for both MED17 and MDG.

 * \param    - buffer - pointer to AVS data
 * \return   -
 * \retval   - result of avs function always successfull EpmCaS_refAdpnTstr_C!=0
 *           - EpmCaS_refAdpnTstr_C==0 this function is disabled hence returns AVS_GET_E_ERROR_E
 ***************************************************************************************************
 */
#if(ECU_GENR_SY != 6)
uint8 EpmCaS_CaSI2_AvsGetValues(uint8 *buffer)
#else
AVS_GetReturn_t EpmCaS_CaSI2_AvsGetValues(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason )
#endif /*(ECU_GENR_SY != 6)*/
{
    #if(ECU_GENR_SY != 6)
    uint8 retVal;
    #else
    AVS_GetReturn_t retVal;
    #endif /*(ECU_GENR_SY != 6)*/

    if((EpmCaS_refAdpnTstr != 0) && (EpmCaS_stEEPReadSuccesful) &&
       (EpmCaS_stSnsrDeActvn[CAS_I2] == FALSE))
    {
        buffer[0] = EpmCaS_EEPData.stReqRefAdap_u8;
        #if(CAS_ADAP_SY == 2)
        EpmCaS_SetS16ToByteBuffer(&buffer[1],EpmCaS_EEPData.phiDiffAvrg_as16[CAS_I2]);
        #endif /*(CAS_ADAP_SY == 2)*/
        #if(CAS_ADAP_SY == 3)
        EpmCaS_SetS16Array1DToByteBuffer(&buffer[1], EpmCaS_EEPData.phiDiffCal2FirstAdapCaSI2_as16, 10);
        #endif /*(CAS_ADAP_SY == 3)*/

        retVal = AVS_GET_I_SUCCEEDED_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    else
    {
        retVal = AVS_GET_E_ERROR_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }

    return retVal;
}

/**
 ***************************************************************************************************
 * Set learned reference adaptation values
 *
 * This function is called from avs to set status and offset of equidistant camshaft edges values
 * via diagnosis tester for Intake camshaft bank 2 sensor.
 *
 * Changes of set value is compatible for both MED17 and MDG.

 * \param    - buffer - pointer to AVS data
 * \return   -
 * \retval   - AVS_SET_I_SUCCEEDED_E - if the set was successfull
 *           - AVS_SET_E_OUTOFRANGE_E - if the values provided by tester are outofrange
 *           - AVS_SET_E_NOTSUPP_E - if EpmCaS_refAdpnTstr_C==0 this function is disabled
 ***************************************************************************************************
 */
#if(ECU_GENR_SY != 6)
uint8 EpmCaS_CaSI2_AvsSetValues(uint8 *buffer)
#else
AVS_SetReturn_t EpmCaS_CaSI2_AvsSetValues(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason )
#endif /*(ECU_GENR_SY != 6)*/
{
    bool flgOutOfRange;
    sint16  phiDiffAvrg_as16;
    #if(CAS_ADAP_SY == 3)
    int ctEdge;
    sint16  phiDiffCal2FirstAdap_as16[10];
    #endif /*(CAS_ADAP_SY == 3)*/

    #if(ECU_GENR_SY != 6)
    uint8 retVal;
    #else
    AVS_GetReturn_t retVal;
    #endif /*(ECU_GENR_SY != 6)*/

    if((EpmCaS_refAdpnTstr != 0)&&(DSM_GetDscPermission(FId_EpmCaSI2MntErrNoLrn) == FALSE) &&
       (EpmCaS_stSnsrDeActvn[CAS_I2] == FALSE))
    {
        retVal = AVS_SET_E_INVALIDDATA_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/

        #if(CAS_ADAP_SY == 2)
        phiDiffAvrg_as16 = EpmCaS_GetS16FromByteBuffer(&buffer[1]);
        #endif /*(CAS_ADAP_SY == 2)*/
        #if(CAS_ADAP_SY == 3)
        EpmCaS_GetS16Array1DFromByteBuffer(&buffer[1], phiDiffCal2FirstAdap_as16, 10);
        // /1/../3/ calc average deviation phiDiffAvrg_as16 with equdistant edges:
        phiDiffAvrg_as16 = 0;
        for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[CAS_I2]; ctEdge++)
        {
            // accumulate differences of equidistant edges
            if (SrvB_GetBit(EpmCaS_dSegSeriesInt[CAS_I2][ctEdge],EPMCAS_EQUIDEDGE_POS))
            {
                phiDiffAvrg_as16 += phiDiffCal2FirstAdap_as16 [ctEdge];
            }
        }
        // /4/ divide by number of edges in working cycle:
        phiDiffAvrg_as16 /= EpmCaS_numEquiEdge[CAS_I2];
        #endif /*(CAS_ADAP_SY == 3)*/

        if(SrvB_IntervalClosed_S32_B(EpmCaS_phiMntErrMin, phiDiffAvrg_as16, EpmCaS_phiMntErrMax))
        {
            flgOutOfRange = FALSE;
        }
        else
        {
            flgOutOfRange = TRUE;
        }

        if (flgOutOfRange == FALSE)
        {
            EpmCaS_EEPData.stReqRefAdap_u8 = buffer[0];
            #if(CAS_ADAP_SY == 2)
            EpmCaS_EEPData.phiDiffAvrg_as16[CAS_I2] = phiDiffAvrg_as16;
            #endif /*(CAS_ADAP_SY == 2)*/
            #if(CAS_ADAP_SY == 3)
            /* MISRA RULE 86 VIOLATION: return value not needed */
            SrvB_MemCopy(&EpmCaS_EEPData.phiDiffCal2FirstAdapCaSI2_as16,
                                            &phiDiffCal2FirstAdap_as16,
                                            sizeof(EpmCaS_EEPData.phiDiffCal2FirstAdapCaSI2_as16));
            #endif /*(CAS_ADAP_SY == 3)*/
            if (Eep_WriteRam(EEP_EPMCAS, &EpmCaS_EEPData) == EEP_WRITERAM_I_SUCCEEDED)
            {
                DSM_RepCheck(DFC_EpmCaSI2MntErrNoLrn, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
                retVal = AVS_SET_I_SUCCEEDED_E;
            }
        }
        else
        {
            retVal = AVS_SET_E_OUTOFRANGE_E;
        }
    }
    else
    {
        retVal = AVS_SET_E_NOTSUPP_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    return retVal;
}
#endif /*(CAS_I2_SY == 1)*/

#if (CAS_O1_SY == 1)
/**
 ***************************************************************************************************
 * Read learned/saved reference adaptation values
 *
 * This function is called from avs to read status and offset of equidistant camshaft edges values
 * via diagnosis tester for Outlet camshaft bank 1 sensor.
 *
 * Changes of set value is compatible for both MED17 and MDG.

 * \param    - buffer - pointer to AVS data
 * \return   -
 * \retval   - result of avs function always successfull EpmCaS_refAdpnTstr_C!=0
 *           - EpmCaS_refAdpnTstr_C==0 this function is disabled hence returns AVS_GET_E_ERROR_E
 ***************************************************************************************************
 */
#if(ECU_GENR_SY != 6)
uint8 EpmCaS_CaSO1_AvsGetValues(uint8 *buffer)
#else
AVS_GetReturn_t EpmCaS_CaSO1_AvsGetValues(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason )
#endif /*(ECU_GENR_SY != 6)*/
{
    #if(ECU_GENR_SY != 6)
    uint8 retVal;
    #else
    AVS_GetReturn_t retVal;
    #endif /*(ECU_GENR_SY != 6)*/

    if((EpmCaS_refAdpnTstr != 0) && (EpmCaS_stEEPReadSuccesful) &&
       (EpmCaS_stSnsrDeActvn[CAS_O1] == FALSE))
    {
        buffer[0] = EpmCaS_EEPData.stReqRefAdap_u8;
        #if(CAS_ADAP_SY == 2)
        EpmCaS_SetS16ToByteBuffer(&buffer[1],EpmCaS_EEPData.phiDiffAvrg_as16[CAS_O1]);
        #endif /*(CAS_ADAP_SY == 2)*/
        #if(CAS_ADAP_SY == 3)
        EpmCaS_SetS16Array1DToByteBuffer(&buffer[1], EpmCaS_EEPData.phiDiffCal2FirstAdapCaSO1_as16, 10);
        #endif /*(CAS_ADAP_SY == 3)*/

        retVal = AVS_GET_I_SUCCEEDED_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    else
    {
        retVal = AVS_GET_E_ERROR_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    return retVal;
}

/**
 ***************************************************************************************************
 * Set learned reference adaptation values
 *
 * This function is called from avs to set status and offset of equidistant camshaft edges values
 * via diagnosis tester for Outlet camshaft bank 1 sensor.
 *
 * Changes of set value is compatible for both MED17 and MDG.

 * \param    - buffer - pointer to AVS data
 * \return   -
 * \retval   - AVS_SET_I_SUCCEEDED_E - if the set was successfull
 *           - AVS_SET_E_OUTOFRANGE_E - if the values provided by tester are outofrange
 *           - AVS_SET_E_NOTSUPP_E - if EpmCaS_refAdpnTstr_C==0 this function is disabled
 ***************************************************************************************************
 */
#if(ECU_GENR_SY != 6)
uint8 EpmCaS_CaSO1_AvsSetValues(uint8 *buffer)
#else
AVS_SetReturn_t EpmCaS_CaSO1_AvsSetValues(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason )
#endif /*(ECU_GENR_SY != 6)*/
{
    bool flgOutOfRange;
    sint16  phiDiffAvrg_as16;
    #if(CAS_ADAP_SY == 3)
    int ctEdge;
    sint16  phiDiffCal2FirstAdap_as16[10];
    #endif /*(CAS_ADAP_SY == 3)*/

    #if(ECU_GENR_SY != 6)
    uint8 retVal;
    #else
    AVS_GetReturn_t retVal;
    #endif /*(ECU_GENR_SY != 6)*/

    if((EpmCaS_refAdpnTstr != 0)&&(DSM_GetDscPermission(FId_EpmCaSO1MntErrNoLrn) == FALSE) &&
       (EpmCaS_stSnsrDeActvn[CAS_O1] == FALSE))
    {
        retVal = AVS_SET_E_INVALIDDATA_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/

        #if(CAS_ADAP_SY == 2)
        phiDiffAvrg_as16 = EpmCaS_GetS16FromByteBuffer(&buffer[1]);
        #endif /*(CAS_ADAP_SY == 2)*/
        #if(CAS_ADAP_SY == 3)
        EpmCaS_GetS16Array1DFromByteBuffer(&buffer[1], phiDiffCal2FirstAdap_as16, 10);
        // /1/../3/ calc average deviation phiDiffAvrg_as16 with equdistant edges:
        phiDiffAvrg_as16 = 0;
        for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[CAS_O1]; ctEdge++)
        {
            // accumulate differences of equidistant edges
            if (SrvB_GetBit(EpmCaS_dSegSeriesInt[CAS_O1][ctEdge],EPMCAS_EQUIDEDGE_POS))
            {
                phiDiffAvrg_as16 += phiDiffCal2FirstAdap_as16 [ctEdge];
            }
        }
        // /4/ divide by number of edges in working cycle:
        phiDiffAvrg_as16 /= EpmCaS_numEquiEdge[CAS_O1];
        #endif /*(CAS_ADAP_SY == 3)*/

        if(SrvB_IntervalClosed_S32_B(EpmCaS_phiMntErrMin, phiDiffAvrg_as16, EpmCaS_phiMntErrMax))
        {
            flgOutOfRange = FALSE;
        }
        else
        {
            flgOutOfRange = TRUE;
        }

        if (flgOutOfRange == FALSE)
        {
            EpmCaS_EEPData.stReqRefAdap_u8 = buffer[0];
            #if(CAS_ADAP_SY == 2)
            EpmCaS_EEPData.phiDiffAvrg_as16[CAS_O1] = phiDiffAvrg_as16;
            #endif /*(CAS_ADAP_SY == 2)*/
            #if(CAS_ADAP_SY == 3)
            /* MISRA RULE 86 VIOLATION: return value not needed */
            SrvB_MemCopy(&EpmCaS_EEPData.phiDiffCal2FirstAdapCaSO1_as16,
                                            &phiDiffCal2FirstAdap_as16,
                                            sizeof(EpmCaS_EEPData.phiDiffCal2FirstAdapCaSO1_as16));
            #endif /*(CAS_ADAP_SY == 3)*/
            if (Eep_WriteRam(EEP_EPMCAS, &EpmCaS_EEPData) == EEP_WRITERAM_I_SUCCEEDED)
            {
                DSM_RepCheck(DFC_EpmCaSO1MntErrNoLrn, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
                retVal = AVS_SET_I_SUCCEEDED_E;
            }
        }
        else
        {
            retVal = AVS_SET_E_OUTOFRANGE_E;
        }
    }
    else
    {
        retVal = AVS_SET_E_NOTSUPP_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    return retVal;
}
#endif /*(CAS_O1_SY == 1)*/

#if (CAS_O2_SY == 1)
/**
 ***************************************************************************************************
 * Read learned/saved reference adaptation values
 *
 * This function is called from avs to read status and offset of equidistant camshaft edges values
 * via diagnosis tester for Outlet camshaft bank 2 sensor.
 *
 * Changes of set value is compatible for both MED17 and MDG.

 * \param    - buffer - pointer to AVS data
 * \return   -
 * \retval   - result of avs function always successfull EpmCaS_refAdpnTstr_C!=0
 *           - EpmCaS_refAdpnTstr_C==0 this function is disabled hence returns AVS_GET_E_ERROR_E
 ***************************************************************************************************
 */
#if(ECU_GENR_SY != 6)
uint8 EpmCaS_CaSO2_AvsGetValues(uint8 *buffer)
#else
AVS_GetReturn_t EpmCaS_CaSO2_AvsGetValues(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason)
#endif /*(ECU_GENR_SY != 6)*/
{
    #if(ECU_GENR_SY != 6)
    uint8 retVal;
    #else
    AVS_GetReturn_t retVal;
    #endif /*(ECU_GENR_SY != 6)*/

    if((EpmCaS_refAdpnTstr != 0) && (EpmCaS_stEEPReadSuccesful) &&
       (EpmCaS_stSnsrDeActvn[CAS_O2] == FALSE))
    {
        buffer[0] = EpmCaS_EEPData.stReqRefAdap_u8;
        #if(CAS_ADAP_SY == 2)
        EpmCaS_SetS16ToByteBuffer(&buffer[1],EpmCaS_EEPData.phiDiffAvrg_as16[CAS_O2]);
        #endif /*(CAS_ADAP_SY == 2)*/
        #if(CAS_ADAP_SY == 3)
        EpmCaS_SetS16Array1DToByteBuffer(&buffer[1], EpmCaS_EEPData.phiDiffCal2FirstAdapCaSO2_as16, 10);
        #endif /*(CAS_ADAP_SY == 3)*/

        retVal = AVS_GET_I_SUCCEEDED_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    else
    {
        retVal = AVS_GET_E_ERROR_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    return retVal;
}

/**
 ***************************************************************************************************
 * Set learned reference adaptation values
 *
 * This function is called from avs to set status and offset of equidistant camshaft edges values
 * via diagnosis tester for Outlet camshaft bank 2 sensor.
 *
 * Changes of set value is compatible for both MED17 and MDG.

 * \param    - buffer - pointer to AVS data
 * \return   -
 * \retval   - AVS_SET_I_SUCCEEDED_E - if the set was successfull
 *           - AVS_SET_E_OUTOFRANGE_E - if the values provided by tester are outofrange
 *           - AVS_SET_E_NOTSUPP_E - if EpmCaS_refAdpnTstr_C==0 this function is disabled
 ***************************************************************************************************
 */
#if(ECU_GENR_SY != 6)
uint8 EpmCaS_CaSO2_AvsSetValues(uint8 *buffer)
#else
AVS_SetReturn_t EpmCaS_CaSO2_AvsSetValues(AVS_BufMSB_t* buffer, AVS_errorReason_t* errorReason )
#endif /*(ECU_GENR_SY != 6)*/
{
    bool flgOutOfRange;
    sint16  phiDiffAvrg_as16;
    #if(CAS_ADAP_SY == 3)
    int ctEdge;
    sint16  phiDiffCal2FirstAdap_as16[10];
    #endif /*(CAS_ADAP_SY == 3)*/

    #if(ECU_GENR_SY != 6)
    uint8 retVal;
    #else
    AVS_GetReturn_t retVal;
    #endif /*(ECU_GENR_SY != 6)*/

    if((EpmCaS_refAdpnTstr != 0)&&(DSM_GetDscPermission(FId_EpmCaSO2MntErrNoLrn) == FALSE) &&
       (EpmCaS_stSnsrDeActvn[CAS_O2] == FALSE))
    {
        retVal = AVS_SET_E_INVALIDDATA_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/

        #if(CAS_ADAP_SY == 2)
        phiDiffAvrg_as16 = EpmCaS_GetS16FromByteBuffer(&buffer[1]);
        #endif /*(CAS_ADAP_SY == 2)*/
        #if(CAS_ADAP_SY == 3)
        EpmCaS_GetS16Array1DFromByteBuffer(&buffer[1], phiDiffCal2FirstAdap_as16, 10);
        // /1/../3/ calc average deviation phiDiffAvrg_as16 with equdistant edges:
        phiDiffAvrg_as16 = 0;
        for (ctEdge = 0; ctEdge <= EpmCaS_numSegSerLst[CAS_O2]; ctEdge++)
        {
            // accumulate differences of equidistant edges
            if (SrvB_GetBit(EpmCaS_dSegSeriesInt[CAS_O2][ctEdge],EPMCAS_EQUIDEDGE_POS))
            {
                phiDiffAvrg_as16 += phiDiffCal2FirstAdap_as16 [ctEdge];
            }
        }
        // /4/ divide by number of edges in working cycle:
        phiDiffAvrg_as16 /= EpmCaS_numEquiEdge[CAS_O2];
        #endif /*(CAS_ADAP_SY == 3)*/

        if(SrvB_IntervalClosed_S32_B(EpmCaS_phiMntErrMin, phiDiffAvrg_as16, EpmCaS_phiMntErrMax))
        {
            flgOutOfRange = FALSE;
        }
        else
        {
            flgOutOfRange = TRUE;
        }

        if (flgOutOfRange == FALSE)
        {
            EpmCaS_EEPData.stReqRefAdap_u8 = buffer[0];
            #if(CAS_ADAP_SY == 2)
            EpmCaS_EEPData.phiDiffAvrg_as16[CAS_O2] = phiDiffAvrg_as16;
            #endif /*(CAS_ADAP_SY == 2)*/
            #if(CAS_ADAP_SY == 3)
            /* MISRA RULE 86 VIOLATION: return value not needed */
            SrvB_MemCopy(&EpmCaS_EEPData.phiDiffCal2FirstAdapCaSO2_as16,
                                            &phiDiffCal2FirstAdap_as16,
                                            sizeof(EpmCaS_EEPData.phiDiffCal2FirstAdapCaSO2_as16));
            #endif /*(CAS_ADAP_SY == 3)*/
            if (Eep_WriteRam(EEP_EPMCAS, &EpmCaS_EEPData) == EEP_WRITERAM_I_SUCCEEDED)
            {
                DSM_RepCheck(DFC_EpmCaSO2MntErrNoLrn, DSM_FAULT_PERCENT_00, DSM_TST_READY, DSM_DEBOUNCE_PERCENT_00, 0);
                retVal = AVS_SET_I_SUCCEEDED_E;
            }
        }
        else
        {
            retVal = AVS_SET_E_OUTOFRANGE_E;
        }
    }
    else
    {
        retVal = AVS_SET_E_NOTSUPP_E;
        #if(ECU_GENR_SY == 6)
        *errorReason = AVS_E_CONDITIONSNOTCORRECT;
        #endif /*(ECU_GENR_SY != 6)*/
    }
    return retVal;
}
#endif /*(CAS_O2_SY == 1)*/

/**
 ***************************************************************************************************
 * EpmCaS_GetS16FromByteBuffer
 *
 * This function converts byte array to sint16 data
 ***************************************************************************************************
 */
static sint16 EpmCaS_GetS16FromByteBuffer(const uint8* myBufMSB)
{
    sint16 ResVal_s16 = 0;
    ResVal_s16 = (sint16)(((uint16)(*myBufMSB)) << 8);
    ResVal_s16 = (sint16)(((uint16)ResVal_s16) |((uint16)(*(myBufMSB+1))));
    return ResVal_s16;
}

/**
 ***************************************************************************************************
 * EpmCaS_GetS16FromByteBuffer
 *
 * This function converts sint16 data to byte array
 ***************************************************************************************************
 */
static void EpmCaS_SetS16ToByteBuffer(uint8* myBufMSB, sint16 myData_s16)
{
    myBufMSB[0] = (uint8)((((uint16)myData_s16) & 0xFF00) >> 8);
    myBufMSB[1] = (uint8)(((uint16)myData_s16) & 0x00FF);
}

#if(CAS_ADAP_SY == 3)
/**
 ***************************************************************************************************
 * EpmCaS_GetS16FromByteBuffer
 *
 * This function converts byte array to an array sint16 data
 ***************************************************************************************************
 */
static void EpmCaS_GetS16Array1DFromByteBuffer(const uint8* myBufMSB, sint16* DestArrAdd_ps16, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        (*DestArrAdd_ps16) = EpmCaS_GetS16FromByteBuffer(myBufMSB);
        myBufMSB +=2;
        DestArrAdd_ps16++;
    }
}

/**
 ***************************************************************************************************
 * EpmCaS_GetS16FromByteBuffer
 *
 * This function converts an array of sint16 data to byte array
 ***************************************************************************************************
 */
static void EpmCaS_SetS16Array1DToByteBuffer(uint8* myBufMSB, const sint16* SrcArrAdd_ps16, uint8 NumColmns_u8)
{
    uint8 idx_u8;
    for(idx_u8 = 0; idx_u8 < NumColmns_u8; idx_u8++)
    {
        EpmCaS_SetS16ToByteBuffer(myBufMSB, *SrcArrAdd_ps16);
        myBufMSB += 2;
        SrcArrAdd_ps16++;
    }
}
#endif /*(CAS_ADAP_SY == 3)*/

#endif /*((EPMCAS_REFADPNTSTR_SC == 1)&&(CAS_ADAP_SY >= 2))*/


