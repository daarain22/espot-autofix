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
  *    Administrative Information (automatically filled in by [N]estor)   *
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
  *
  * $FDEF______:$
  *
  *************************************************************************
  * Points to be taken into consideration when/if the C-module is modified:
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

#ifndef  _EPMHAGCLK_GEN_INL_H
#define  _EPMHAGCLK_GEN_INL_H                       /* module identifier */


 /* Include Headerfiles                                                  */
 /* ===================                                                  */

#include "common.h"


 /* Define-Constants                                                     */
 /* ================                                                     */

#define EPMHAGCLK_TIAGTICK_DEFAULT          1UL

/* Offset of RAM2 area for profile                                                                */
#define IDXADTOFFS                          0x200
#define MAXTICKS                            0xFFFFFFU
#define ADT_T_TINT_POS                      13UL
#define ADT_T_NT_POS                        16UL
#define ADT_T_NT1_MSK                       (1<<ADT_T_NT_POS)

#if (CRS_TAA_SY > 0)
#define TAACOR                              EpmHAgClk_TAACor_s
#if (TWCOR_HIRES_SC == 1)
#define FAC_TAA_RESO                       (1<<NRM_EXPO_AG_CRS_HI_RESO)
#define PHIINC                             (FAC_AG_CRS_HI_RESO * EPMSRV_CNVINC2AG(1L))
#else
#define FAC_TAA_RESO                        1
#define PHIINC                              EPMSRV_CNVINC2AG(1L)
#endif
#endif

#define TBU_CHEN_ENDIS_CH1_MSK             (0x2 << RBA_REG_GTM_TBU_CHEN_ENDIS_CH1_POS)
#define AGCLK_INIT                          0UL
#define FACT_RES_REV_DBL                   (1 << 14)
#define FACT_2                              5461

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 *  Prototypes
 ***************************************************************************************************
 */

LOCAL_INLINE void   EpmHAgClk_Gen_AgClkRst(void);
LOCAL_INLINE void   EpmHAgClk_Gen_DiDPLLCorIntrpt (void);
LOCAL_INLINE void   EpmHAgClk_Gen_DiDPLL (void);
LOCAL_INLINE void   EpmHAgClk_Gen_EnaDPLL (void);
LOCAL_INLINE void   EpmHAgClk_Gen_DiAgClk (void);
LOCAL_INLINE void   EpmHAgClk_Gen_EnaAgClk (void);
LOCAL_INLINE void   EpmHAgClk_Gen_AgClk2Zero (void);
LOCAL_INLINE sint32 EpmHAgClk_Gen_CalcIAP (sint32 ti);
LOCAL_INLINE void   EpmHAgClk_Gen_RstIAP (void);
LOCAL_INLINE void   EpmHAgClk_Gen_DPLLRst (void);
LOCAL_INLINE void   EpmHAgClk_Gen_InitAgClkFrq (void);
LOCAL_INLINE void   EpmHAgClk_Gen_UpdUTickTime (sint32 ti, uint8 numAgClkFrq);
LOCAL_INLINE void   EpmHAgClk_Gen_SetTiPerDLMode(void);
LOCAL_INLINE void   EpmHAgClk_Gen_SetIncPer (EpmSeq_EveId_t*  EventId);
LOCAL_INLINE uint8  EpmHAgClk_Gen_GetAddTick(uint16 idxReal);
LOCAL_INLINE void   EpmHAgClk_Gen_SetProfTrigger (void);

#if (CRS_TAA_SY > 0)

LOCAL_INLINE void   EpmHAgClk_Gen_TAA_Ini( void);
LOCAL_INLINE void   EpmHAgClk_Gen_WrTAACorADT(sint16 ctIncStrt, sint16 ctAPT);
LOCAL_INLINE void   EpmHAgClk_Gen_RstTAACor(void);
LOCAL_INLINE bool   EpmHAgClk_Gen_GetStateTAACor(sint16 ctInc, sint16* phiIncCor);
LOCAL_INLINE sint32 EpmHAgClk_Gen_GetSegTAA(sint64 tiSegUnCor, sint16 numInc, sint16 ctIncOld,
                                                                              sint16 ctIncNew);
#endif


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_AgClkRst
 * This function resets the angle clock
 * \param           none
 * \return          none
 ***************************************************************************************************
 */



LOCAL_INLINE void EpmHAgClk_Gen_AgClkRst(void)
{
    // Set normalized increment duration to zero
    EpmHAgClk_tiIncPerBas   = 0;
    // Disable DPLL
    EpmHAgClk_Gen_DiDPLL ();
    // Disable microtick generation for angle clock
    EpmHAgClk_Gen_DiAgClk ();
    // Disable interrupt of ATOM for angle clock correction
    EpmHAgClk_Gen_DiDPLLCorIntrpt();
    // Reset internal registers of DPLL
    EpmHAgClk_Gen_DPLLRst();
    /* Reset IAP informations */
    EpmHAgClk_Gen_RstIAP();
    // Enable DPLL
    EpmHAgClk_Gen_EnaDPLL ();
    // Set state for angle clock to not running
    EpmHAgClk_Gen_SetAgClkState(FALSE);
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_DiDPLLCorIntrpt
 * This function disables the DPLLCor ATOM-interrupt
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHAgClk_Gen_DiDPLLCorIntrpt (void)
{
    EpmHAgClk_dPllCor_PtrAtomChan->IRQ_EN = 0x0;
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_DiDPLL
 * This function disables DPLL
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_DiDPLL (void)
{
    GTM.DPLL_CTRL[1] &= (uint32)(~(1UL << RBA_REG_GTM_DPLL_CTRL_1_DEN_POS));
    // Synchronisation state of HW profile is reset by deactivation of DPLL
    EpmHAgClk_stAPTSyn = FALSE;
}

/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_EnaDPLL
 * This function enables DPLL
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_EnaDPLL (void)
{
    GTM.DPLL_CTRL[1] |= (uint32)(1UL << RBA_REG_GTM_DPLL_CTRL_1_DEN_POS);
}

/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_DiAgClk
 * This function disables angle ticks generation for angle clock
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_DiAgClk (void)
{
    /* Disable SUBIC generation */
    GTM.DPLL_CTRL[1] &= (uint32)(~(1UL << RBA_REG_GTM_DPLL_CTRL_1_SGE1_POS));
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_EnaAgClk
 * This function enables angle ticks generation for angle clock
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_EnaAgClk (void)
{
    // Reset angle clock base to zero
    EpmHAgClk_Gen_AgClk2Zero ();
    // Set angle clock to default speed
    GTM.ADD_IN_LD1   = EPMHAGCLK_TIAGTICK_DEFAULT;
    /* Enable SUBIC generation */
    GTM.DPLL_CTRL[1]|= (1UL << RBA_REG_GTM_DPLL_CTRL_1_SGE1_POS);
}

/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_AgClk2Zero
 * This function disables angle ticks generation
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_AgClk2Zero (void)
{
    // Disable TBU_CH1
    GTM.TBU_CHEN     &= ~TBU_CHEN_ENDIS_CH1_MSK;
    // reset the angel base
    GTM.TBU_CH1_BASE  =  AGCLK_INIT;
    // Enable TBU_CH1
    GTM.TBU_CHEN     |=  TBU_CHEN_ENDIS_CH1_MSK;
}

/**************************************************************************************************/
/* Function name        : EpmHAgClk_Gen_CalcIAP()                                                 */
/* Function description : This Function performs following actions                                */
/*                      - This function improves the prediction for the next increment duration   */
/*                        based on old increment information on signal buffer                     */
/* Input messages       : Name                  Description                                       */
/*                        ti                    duration of last increment                        */
/* Return value         : Name                  Description                                       */
/*                        tiIAP                 estimated duration of next increment              */
/**************************************************************************************************/
LOCAL_INLINE sint32 EpmHAgClk_Gen_CalcIAP(sint32 ti)
{
    /* local variables */
    sint32 tiIAP;
    sint32 fac0;
    sint32 fac1;
    sint32 fac;
    sint32 sqrfac;
    sint16 nrInct;
    sint16 idxBufRead;
    uint8  stRetVal;

    /* if extended IAP is released */
    if (EpmHAgClk_stIAPLoRls)
    {
        stRetVal  = 0;
        /* reference to one or more TDCs before actual position */
        if (EpmHAgClk_numTDCIAP != 0)
        {
            /* number of icrements at past of reference range */
            nrInct     = (sint16) ((EpmHAgClk_numTDCIAP * EpmCrS_numIncPerSeg) - 2);
            /* get actual buffer read index (still not updated at this edge ISR) */
            idxBufRead = EpmHCrS_GetRdIdx();
            if (EpmHAgClk_stIAPLoFrq)
            {
                /* EpmHAgClk_tiPerOld is EpmHAgClk_tiPer from last call (increment) */
                EpmHAgClk_tiPerOld = EpmHAgClk_tiPer;
                /* access to second increment duration at reference range */
                stRetVal = EpmHCrS_GetBufIncPer(nrInct, &EpmHAgClk_tiPer, TAA_MSK, idxBufRead);
            }
            else
            {
                /* access to first increment duration at reference range */
                stRetVal = EpmHCrS_GetBufIncPer(nrInct+1, &EpmHAgClk_tiPerOld, TAA_MSK, idxBufRead);
                /* if access is not possible second increment duration is no more necessary */
                if (stRetVal != EPMHCRS_ERROR)
                {
                    /* access to second increment duration at reference range */
                    (void) EpmHCrS_GetBufIncPer(nrInct, &EpmHAgClk_tiPer, TAA_MSK, idxBufRead);
                    EpmHAgClk_stIAPLoFrq = TRUE;
                }
            }
        }
        else
        {
            /* reference to directly preceeding increment ratio */
            EpmHAgClk_stIAPLoFrq  = TRUE;
            EpmHAgClk_tiPer       = ti;
        }
        if (stRetVal != EPMHCRS_ERROR)
        {
            if (EpmHAgClk_numIAPMode == 0)
            {
                /* IAP mode with simple dynamic rescaling */
                tiIAP = Mfx_MulDiv_s32s32s32_s32(ti, EpmHAgClk_tiPer, EpmHAgClk_tiPerOld);
            }
            else
            {
                /* IAP mode with improved dynamic rescaling */
                fac0   = Mfx_MulDiv_s32s32s32_s32(ti, FACT_RES_REV, EpmHAgClk_tiPer);
                fac1   = Mfx_MulDiv_s32s32s32_s32(ti, FACT_RES_REV, EpmHAgClk_tiPerOld);
                fac    = Mfx_Div_s32s32_s32(Mfx_Sub_s32s32_s32(Mfx_Mul_s32s32_s32(fac0, fac0),
                                                   Mfx_Mul_s32s32_s32(fac1, fac1)), FACT_RES_REV_DBL);
                sqrfac = Mfx_MulDiv_s32s32s32_s32(fac, fac, FACT_2);
                tiIAP  = Mfx_MulDiv_s32s32s32_s32(ti, Mfx_Add_s32s32_s32(Mfx_Sub_s32s32_s32
                                                   (FACT_RES_REV, fac),sqrfac), FACT_RES_REV);
            }
        }
        else
        {
            /* in case of access error to signal buffer use standard prediction mode */
            tiIAP                = ti;
            EpmHAgClk_stIAPLoFrq = FALSE;
        }
    }
    else
    {
        if (EpmHAgClk_stIAPHiFrq)
        {
            /*  at high engine speed use IAP with reference to directly preceeding increment ratio */
            tiIAP = Mfx_MulDiv_s32s32s32_s32(ti, ti, EpmHAgClk_tiPerOld);
        }
        else
        {
            /* if IAP nor released use standard prediction mode */
            tiIAP = ti;
        }
        EpmHAgClk_stIAPLoFrq = FALSE;
        EpmHAgClk_tiPer      = ti;
    }

    EpmHAgClk_tiPerOld = ti;
    return (tiIAP);
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_DPLLRst
 *
 * This function resets internal DPLL registers.
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_DPLLRst (void)
{
    GTM.DPLL_EDT_T      = 0;                                        // reset estimated deviation
    GTM.DPLL_MEDT_T     = 0;                                        // reset mean deviation
    GTM.DPLL_INC_CNT1   = 0;                                        // reset inc count of dpll

    GTM.DPLL_CTRL[1] &= ~(1 << RBA_REG_GTM_DPLL_CTRL_1_PCM1_POS);   // reset PCM1 bit
    GTM.DPLL_MPVAL1 = 0;                                            // reset MPVAL1 adaptation
}

/**************************************************************************************************/
/* Function name        : EpmHAgClk_Gen_RstIAP()                                                  */
/* Function description : This Function performs following actions                                */
/*                      - Resets all IAP informations                                             */
/* Input messages       : Name                  Description                                       */
/*                        none                                                                    */
/* Return value         : Name                  Description                                       */
/*                        none                                                                    */
/**************************************************************************************************/
LOCAL_INLINE void EpmHAgClk_Gen_RstIAP (void)
{
    EpmHAgClk_tiIAP          = 0;
    EpmHAgClk_tiPer          = 0;
    EpmHAgClk_tiPerOld       = 0;
    EpmHAgClk_stRngMin       = FALSE;
    EpmHAgClk_stRngMax       = FALSE;
    EpmHAgClk_stIAPLoFrq     = FALSE;
    EpmHAgClk_stIAPHiFrq     = FALSE;
    EpmHAgClk_stIAPLoRls     = FALSE;
    EpmHAgClk_stIAPActv_mp   = FALSE;
    #if (EPM_MEASURE_SY >= 2)
    EpmHAgClk_rIAP           = 0;
    EpmHAgClk_tiIAPOld       = 0;
    EpmHAgClk_stNrmAgClkActv = FALSE;
    #endif
    EpmHAgClk_numTDCIAP      = EpmHAgClk_numTDCIAP_C;
    EpmHAgClk_numIAPMode     = EpmHAgClk_numIAPMode_C;
}

/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_InitAgClkFrq
 *
 * This function initializes state variable for high frequency update of angle clock
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_InitAgClkFrq (void)
{
    EpmHAgClk_numAgClkFrq = AGCLK_FRQ_NORMAL;
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_UpdateUTickTime
 * This function updates the micro tick time
 * Check the deviation in microticks generation
 * Calculate the deviation in micro ticks generation
 * Update micro tick time accordingly
 * \param      ti        - Time to be used for the calculation of micro tick time
 * \return     none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_UpdUTickTime (sint32 ti, uint8 numAgClkFrq)
{
    uint32 tiAgTick;

    if (numAgClkFrq == AGCLK_FRQ_NORMAL)
    {
        #if (EPM_MEASURE_SY >= 2)
        if (EpmHAgClk_stNrmAgClkActv)
        {
            EpmHAgClk_rIAP     = Mfx_MulDiv_s32s32s32_s16(EpmHAgClk_tiIAP, FACT_RES_REV, ti);
            EpmHAgClk_tiIAPOld = EpmHAgClk_tiIAP;
        }
        else
        {
            EpmHAgClk_stNrmAgClkActv = TRUE;
        }
        #endif
        EpmHAgClk_tiIAP = EpmHAgClk_Gen_CalcIAP(ti);
        // Calculate the next DPLL frequency
        tiAgTick = (uint32) (((uint64) MAXTICKS * EPMHCRS_NUM_MICROTICK) / ((uint64) EpmHAgClk_tiIAP));
        // limit frequency to the maximum.value.
        if (tiAgTick > 0xFFFFFF)
        {
            tiAgTick = 0xFFFFFF;
        }
    }
    else if (numAgClkFrq == AGCLK_FRQ_HIGH)
    {
        // Update with maximum frequency requested
        tiAgTick = 0xFFFFFF;
        #if (EPM_MEASURE_SY >= 2)
        EpmHAgClk_stNrmAgClkActv = FALSE;
        #endif
    }
    else if(numAgClkFrq == AGCLK_FRQ_LOW)
    {
        // Update with minimum frequency requested
        tiAgTick = 1;
        #if (EPM_MEASURE_SY >= 2)
        EpmHAgClk_stNrmAgClkActv = FALSE;
        #endif
    }
    else // (numAgClkFrq == AGCLK_FRQ_ZERO)
    {
        tiAgTick = 0;  // selection allowed only in continuous mode !
        #if (EPM_MEASURE_SY >= 2)
        EpmHAgClk_stNrmAgClkActv = FALSE;
        #endif
    }
    GTM.ADD_IN_LD1 = tiAgTick;
}


/*
 ***************************************************************************************************
 * EpmHAgClk_SetTiPerDLMode
 *
 * This function sets the increment period duration for the diect load mode.
 * \param           tiPer    - increment time period in [us].
 * \return          none.
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_SetTiPerDLMode(void)
{
    // Calculate ADD_IN for ticks generation
    EpmHAgClk_Gen_UpdUTickTime (EpmHAgClk_tiIncPerBas, EpmHAgClk_numAgClkFrq);
}



/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_SetIncPer
 *
 * This function calculates the nominal increment period (with TAA correction)
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHAgClk_Gen_SetIncPer (EpmSeq_EveId_t*  EventId)
{
    EpmHAgClk_tiIncPerBas = (sint32)(EpmHCrS_tiActv2ActvEdge & 0x7FFFFFF);

    #if (CRS_TAA_SY > 0)
    if (EpmHCrS_stSigMode == GAPFOUND)
    {
        // calculate increment distance (at gap more than one)
        sint16 numInc = EpmHCrS_ctIncStrt - EpmHCrS_ctIncStrtOld;
        if (numInc < 0)
        {
            // correct overflow if necessary
            numInc += EpmHCrS_numIncWcy;
        }
        // use TAA correction information from signal buffer
        EpmHAgClk_tiIncPerBas = EpmHAgClk_Gen_GetSegTAA(EpmHAgClk_tiIncPerBas,
                                                        numInc,
                                                        EpmHCrS_ctIncStrtOld,
                                                        EpmHCrS_ctIncStrt);
    }
    #endif
    if (EpmHCrS_stOneAftGap)
    {
        EpmHAgClk_tiIncPerBas /= EpmHCrS_numIncGap_Var;
    }
    if (EpmHAgClk_Gen_GetAgClkState() == AGCLK_RUNNING)
    {
        // check upper engine speed threshold
        if (EpmHAgClk_tiIncPerBas <= EpmHAgClk_tiMinPer)
        {
            // generate SyncIni-interrupt and adapt driver state
            EpmHCrS_RstDrvSigErr(EPMHCRS_SHORTPER_POS, TRUE);
            // set event ID to CrS signal error
            *EventId = CRS_SIGERR;
        }
    }
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_GetAddTick
 *
 * This function returns the information about additional ticks (if MAXSINT16 is not divisible
 * by number of increments EpmHCrS_numIncWcy) without rest.
 *
 * \param           idxReal    The index of ADT_T array element
 * \retval                     0  No additional tick provided
 *                             1  An additional tick provided
 ***************************************************************************************************
 */

LOCAL_INLINE uint8 EpmHAgClk_Gen_GetAddTick(uint16 idxReal)
{
    uint8 BIT_POS = (uint8)(idxReal % BITPERBBYTE);
    uint8 NUM_BYT = (uint8)(idxReal / BITPERBBYTE);
    // Read information about additional ticks
    return((EpmHAgClk_AddTick[NUM_BYT] >> BIT_POS) & 1);
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_SetProfTrigger
 * This functions sets the profile of TRIGGER signal for DPLL in the RAM region.
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHAgClk_Gen_SetProfTrigger(void)
{
    uint32 numRR2Val;
    uint32 numNTMsk;
    sint16 ctAPTTwoBefGap;
    uint8  ctGap;
    uint8  ctAPT;

    for (ctAPT = 0; ctAPT < EpmHCrS_numIncRealWcy; ctAPT++)
    {
        // set additional ticks
        numRR2Val = (uint32)(EpmHAgClk_Gen_GetAddTick((uint16)(ctAPT % EpmHCrS_numIncReal)));
        // set NT value to 1 at normal increment
        GTM.DPLL_RR2[EpmHAgClk_idxAdtOffs + (uint32)ctAPT] = (numRR2Val | ADT_T_NT1_MSK);
    }
    numNTMsk = ((uint32)EpmHCrS_numIncGap_Var << ADT_T_NT_POS);
    for (ctGap = 0; ctGap < EpmHCrS_numGapWcy; ctGap++)
    {
        ctAPTTwoBefGap = EpmHCrS_ctRealGapPos[ctGap]-3;
        ctAPTTwoBefGap = (ctAPTTwoBefGap + EpmHCrS_numIncRealWcy) % EpmHCrS_numIncRealWcy;
        // set additional ticks
        numRR2Val = (uint32)(EpmHAgClk_Gen_GetAddTick((uint16)(ctAPTTwoBefGap % EpmHCrS_numIncReal)));
        // adjust NT value at gap
        GTM.DPLL_RR2[EpmHAgClk_idxAdtOffs + ctAPTTwoBefGap] = numRR2Val | numNTMsk;
    }
}


#if (CRS_TAA_SY > 0)

/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_TAA_Ini
 *
 * Initialize increment angle adaptation buffer.
 * Component: Engine position management.
 *
 * This delete the whol buffer with correction values for TAA (Increment Angle ADAPTION).
 *
 *
 * \param           none.
 * \return          none.
 * \seealso
 * \usedresources
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_TAA_Ini(void)
{
    /* MISRA RULE 86 VIOLATION: return value no important */
    SrvB_MemFill(&TAACOR[0], 0x0, sizeof(TAACOR));
    // Reset static variables for TAA correction and restore profile
    EpmHAgClk_Gen_RstTAACor();
    // Initialisation of profile for crankshaft signal
    EpmHAgClk_Gen_SetProfTrigger ();
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_WrTAACorADT
 *
 * This function calculates the ADT_T value for the referred position as well as for the position
 * shifted by 360 degrees and writes this information to according HW address.
 * The ADT_T value containes
 *      - the number of nominal increments (NT),
 *      - the number x of interrupt TEx (TINT),
 *      - the tick deviation (PD) consisting of additional ticks and TAA correction
 *
 * \param           none
 * \retval          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHAgClk_Gen_WrTAACorADT(sint16 ctIncStrt, sint16 ctAPT)
{
    volatile uint32* DPLL_RR2 = &GTM.DPLL_RR2[EpmHAgClk_idxAdtOffs];
    uint32  numRR2Val;              // value at actual element of array ADT_T[]
    uint32  numAddTick;             // contains additional tick if provided at this position
    uint32  phiTAADiff;
    sint16  idxReal;
    sint16  idxMod;
    sint16  phiTAACorAct;
    bool    swtTAACorUpd;
    // calculate tick correction because of TAA
    swtTAACorUpd = EpmHAgClk_Gen_GetStateTAACor(ctIncStrt, &phiTAACorAct);
    if (swtTAACorUpd || EpmHAgClk_swtTAACorUpdOld)
    {
        // calculate tick correction because of TAA
        phiTAADiff = (uint32)((phiTAACorAct - EpmHAgClk_phiTAACorLst) & PD_MSK);
        // determination of address counter
        idxReal = (ctAPT - 2);
        // map to first 360 degrees
        idxMod  = (idxReal + EpmHCrS_numIncReal) % EpmHCrS_numIncReal;
        // read out information about additional tick
        numAddTick = EpmHAgClk_Gen_GetAddTick(idxMod);
        // read NT value and interrupt information TINT from existing array element without PD info
        numRR2Val  = DPLL_RR2[idxMod] & ~PD_MSK;
        // build together NT, TINT and PD value
        numRR2Val |= ((phiTAADiff + numAddTick) & PD_MSK);
        // assign result to HW (ADT_T[idxReal])
        DPLL_RR2[idxMod] = numRR2Val;
        // assign same result at position shifted by 360 degrees
        idxMod += EpmHCrS_numIncReal;
        // assign same result to HW (ADT_T[idxReal])
        DPLL_RR2[idxMod] = numRR2Val;
    }
    // Update previous values
    EpmHAgClk_phiTAACorLst    = phiTAACorAct;
    EpmHAgClk_swtTAACorUpdOld = swtTAACorUpd;
}

/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_RstTAACor
 *
 * This function resets the static variables of TAA update logic of RAM2 (EpmHAgClk_Gen_WrTAACorADT)
 *
 * \param           none
 * \retval          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHAgClk_Gen_RstTAACor(void)
{
    EpmHAgClk_phiTAACorLst    = 0;
    EpmHAgClk_swtTAACorUpdOld = FALSE;
}



/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_GetStateTAACor
 *
 * This function reads the TAA correction phiCor and the update state swtCor of according ADT_T
 * value at GTM hardware. swtCor is set to FALSE afterwards to indicate phiCor is written to
 * GTM hardware.
 *
 * \param           ctInc       CrS position counter
 * \param           phiIncCor   TAA correction value
 * \retval                      TRUE   phiCor at position ctInc is not written to GTM hardware
 *                              FALSE  phiCor at position ctInc is already written to GTM hardware
 ***************************************************************************************************
 */


LOCAL_INLINE bool EpmHAgClk_Gen_GetStateTAACor(sint16 ctInc, sint16* phiIncCor)
{
    EpmHAgClk_TAACor_t TAACorTmp;
    sint16 ctIncMod = (sint16)(ctInc % EpmHCrS_numInc_Var);
    Epm_GetNoNestLock();
    // read TAA structure from signal buffer
    TAACorTmp = TAACOR[ctIncMod];
    // reset harware update state
    TAACOR[ctIncMod].swtCor = FALSE;
    Epm_ReleaseNoNestLock();
    // read TAA correction value from struct (normalize resolution to angle clock resolution)
    *phiIncCor = ((TAACorTmp.phiCor) / FAC_TAA_RESO);
    // return hardware update state about TAA correction from struct
    return(TAACorTmp.swtCor);
}


/*
 ***************************************************************************************************
 * EpmHAgClk_Gen_GetSegTAA
 *
 * Get segment duration from crankshaft signal buffer with TAA corrected edges.
 * Component: Engine position management.
 *
 * This function reads the increment period duration from crankshaft signal buffer, reads the
 * correction for the crankshaft increment and return the corrected increment Value.
 *
 *                                        (numInc) * phiInc
 *  T_cor = (t(ctIncNew) - t(ctIncOld)) * -----------------------------------------------
 *                                        (numInc) * phiInc + (phiCor(ctIncNew) - phiCor(ctIncOld))
 *
 *
 * \param           tiSegUnCor  (t(ctIncNew) - t(ctIncOld))
 * \param           numInc      number of crankshaft increment for period calculation.
 * \param           ctIncOld    old CrS position counter
 * \param           ctIncNew    new CrS position counter
 *
 * \return          Function return: TAA corrected increment period
 ***************************************************************************************************
 */


LOCAL_INLINE sint32 EpmHAgClk_Gen_GetSegTAA(sint64 tiSegUnCor, sint16 numInc, sint16 ctIncOld,
                                                                              sint16 ctIncNew)
{
    sint64  phiUnCor;                               // uncorrected segment angle
    sint64  phiCor;                                 // corrected   segment angle
    phiCor   = (sint64)PHIINC * numInc;
    // constrain counter values to half range
    if (ctIncNew >= EpmHCrS_numInc_Var)
    {
        ctIncNew -= EpmHCrS_numInc_Var;
    }
    if (ctIncOld >= EpmHCrS_numInc_Var)
    {
        ctIncOld -= EpmHCrS_numInc_Var;
    }
    // constrain position counters to allowed range
    phiUnCor = phiCor + (sint64)(TAACOR[ctIncNew].phiCor - TAACOR[ctIncOld].phiCor);
    // calculate corrected segment time
    return((sint32)((tiSegUnCor * phiCor)/phiUnCor));
}


#endif

#endif  // _EPMHAGCLK_GEN_INL_H
