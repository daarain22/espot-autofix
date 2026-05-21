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
#include "epmhcrs_inthndlr_inf.h"

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */

#define ECNT0_MSK      0x1000000UL
#define ECNT0_POS      24U

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */

typedef void (*EdgeFct)(void);



/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */

volatile uint32* EpmHCrS_tiGPR0Intrpr;
static   EdgeFct EpmHCrS_IntHndlr_TASI;
static   EdgeFct EpmHCrS_IntHndlr_TISI;



/*
 ***************************************************************************************************
 *  Prototypes
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_InitEventId (EpmSeq_EveId_t*  EventId);
LOCAL_INLINE void EpmHCrS_CheckEdgeType(EpmSeq_EveId_t*  EventId);
LOCAL_INLINE void EpmHCrS_IntHndlr_TASI_DGI(void);
LOCAL_INLINE void EpmHCrS_IntHndlr_TASI_DG(void);
LOCAL_INLINE void EpmHCrS_IntHndlr_TISI_DGI(void);
LOCAL_INLINE void EpmHCrS_IntHndlr_TISI_DG(void);
LOCAL_INLINE void EpmHCrS_IntHndlr_DGIMainFctCall (void);
LOCAL_INLINE void EpmHCrS_IntHndlr_DGMainFctCall (void);




/*
 ***************************************************************************************************
 * The functionality sets up edge interrupts and initializes DMA for time/edge stamps.
 * For this aim the function EpmHCrS_EnaStrtIntrpts has to be call for activation of TISI and TASI
 * interrupts. At the related ISRs the DMA is activated, the DMA interrupt is enabled (dependent on
 * sensor type) and afterwards the TISI/TASI is deactivated if necessary.
 * The functionality is applicable at initial start up with two TISI interrupts in series (HW bug)
 * as well as for restoring the correct interrupt activation / DMA transfer sequence.
 * The functionality is independent on definition of active edge (falling or rising)
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 *  EpmHCrS_IntHndlrIni
 *
 *  This function initializes state variables of interrupt handler
 *
 * \param           none.
 * \return          none.
 ***************************************************************************************************
 */


void EpmHCrS_IntHndlrIni (void)
{
    // status active edge is falling edge
    bool swtActvEdgeFal = (bool)(EpmHCrS_stActEdge == EPMHCRS_FALLING_EDGE);
    // do not reset counters with absolute position reference after restorage from EnvRam
    EpmHCrS_swtCntrPosRst  = FALSE;

    // initialize control switch for reinitialize interrupt system
    EpmHCrS_swtIntrptSetUp = TRUE;

    // set edge counter for start up interrupt activation to FIRST_EDGE
    EpmHCrS_ctEdgeStrt = FIRST_EDGE;

    // set execution state of active edge ISR to inactive
    EpmHCrS_stEdgeISRActv = FALSE;

#if (EPMHCRS_DGIDIRCORRN)
    // initialize control switch for accepting first pulse
    EpmHCrS_swtPlsAcpt  = TRUE;
    // initialize control switch for accepting timeout
    EpmHCrS_swtToutAcpt = TRUE;
#endif

    if (Epm_SensTypCrS == DGI)
    {
        // select actions of edges for DGI
        EpmHCrS_IntHndlr_TASI = &EpmHCrS_IntHndlr_TASI_DGI;
        EpmHCrS_IntHndlr_TISI = &EpmHCrS_IntHndlr_TISI_DGI;
        // Time stamp of edge with execution of DGI main function
        EpmHCrS_tiGPR0Intrpr  = EpmHCrS_tiGPR0InActv;
        // Prepare check of edge type for following main calculations
        EpmHCrS_stMainIntrptEdge = (uint32)((swtActvEdgeFal) ? ECNT0_MSK : 0x0);
    }
    else
    {
        // select actions of edges for DG
        EpmHCrS_IntHndlr_TASI = &EpmHCrS_IntHndlr_TASI_DG;
        EpmHCrS_IntHndlr_TISI = &EpmHCrS_IntHndlr_TISI_DG;
        // Time stamp of edge with execution of DG main function
        EpmHCrS_tiGPR0Intrpr  = EpmHCrS_tiGPR0Actv;
        // Prepare check of edge type for following main calculations
        EpmHCrS_stMainIntrptEdge = (uint32)((swtActvEdgeFal) ? 0x0 : ECNT0_MSK);
    }
}


/*
 ***************************************************************************************************
 * EpmHCrS_StrtSigMode
 *
 *  The crankshaft driver (state machine, angle clock, increment counter) is reset and afterwards
 *  angle clock is configured for normal mode.
 *
 * \param           none.
 * \return          none.
 ***************************************************************************************************
 */

void EpmHCrS_StrtSigMode (void)
{
    // reset crankshaft driver (state machine, angle clock, increment counter)
    EpmHCrS_RstCrSDrv(EpmHCrS_swtCntrPosRst, EpmHCrS_swtIntrptSetUp);
    // set angle clock for automatic end mode
    EpmHAgClk_Gen_SetAgClkMode(AUTOMATICEND_MODE);
}

#if (CRS_BACKUP_SY > 0)

/*
 ***************************************************************************************************
 *  EpmHCrS_StrtBkupMode
 *
 *  The crankshaft driver (state machine, angle clock, increment counter) is reset and afterwards
 *  angle clock is configured for crankshaft backup mode.
 *
 * \param           none.
 * \return          none.
 ***************************************************************************************************
 */

void EpmHCrS_StrtBkupMode (void)
{
    // Reset angle clock base to zero
    EpmHAgClk_Gen_AgClk2Zero();
    // reset crankshaft driver (state machine, angle clock, increment counter)
    EpmHCrS_RstCrSDrv(TRUE, FALSE);
    // set angle clock for backup mode
    EpmHAgClk_Gen_SetAgClkMode(EMERGENCY_MODE);
}


/*
 ***************************************************************************************************
 *  Stop signal mode.
 *
 *  This function stops the signal mode.
 *
 * \param           none.
 * \return          none.
 ***************************************************************************************************
 */


void EpmHCrS_StopSigMode (void)
{
    // disables angle based interrupts
    EpmHAgClk_DiTrigEveIntrpt();
    // activate syncIni interrupt
    (void)EpmSeq_Activate (CRS_STOPSIGMODE, (uint32) EpmHCrS_ctIncStrt);
}


/*
 ***************************************************************************************************
 *  Stop backup mode.
 *
 *  This function stops the backup mode and resets the system for normal mode. This function
 *  frame is kept for later adaptations of backup mode
 *
 * \param           none.
 * \return          none.
 ***************************************************************************************************
 */

void EpmHCrS_StopBkupMode (void)
{
    EpmHCrS_swtCntrPosRst  = TRUE;
    EpmHCrS_swtIntrptSetUp = TRUE;
    EpmHAgClk_Gen_UpdUTickTime(0,AGCLK_FRQ_ZERO);
    // activate syncIni interrupt
    (void)EpmSeq_Activate (CRS_STOPBACKUP, 0);
}

#endif


/*
 ***************************************************************************************************
 *  EpmHCrS_InitEventId       -> shift to event handler ???
 *
 *  This function initializes the EventId with standard event CRS_EDGE.
 * \param           EventId: Id of possible events occurred
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_InitEventId (EpmSeq_EveId_t*  EventId)
{
    // assign standard event CRS_EDGE
    *EventId = CRS_EDGE;
}


/*
 ***************************************************************************************************
 *  EpmHCrS_CheckEdgeType
 *
 *  This function checks, if the edge type (bit 24) visible from time stamp is consistent to
 *  expected type of this time stamp:
 *  EpmHCrS_tiGPR0Intrpr:     pointer to storage location of time stamp of active edge (DG)
 *                            resp. to inactive edge (DGI)
 *  EpmHCrS_stMainIntrptEdge: expected value of bit 24 in this time stamp, which indicates, if
 *                            it's a falling or rising edge.
 *  If check fails, the DMA transfer sequence is out of order and has to be reinitialized.
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_CheckEdgeType(EpmSeq_EveId_t*  EventId)
{
    if ((*EpmHCrS_tiGPR0Intrpr & ECNT0_MSK) != EpmHCrS_stMainIntrptEdge)
    {
        EpmHCrS_RstDrvSigErr (EPMHCRS_EDGETYPE_POS, TRUE);
        // assign event CRS_SIGERR to indicate a crankshaft signal error as reason most probable.
        *EventId = CRS_SIGERR;
    }
}



/*
 ***************************************************************************************************
 *  EpmHCrS_IntHndlr_TASI_Proc_Isr
 *
 *  This process is triggered at the active edge (TASI). Dependent on sensor type the
 *  function call of EpmHCrS_IntHndlr_TASI_DGI or EpmHCrS_IntHndlr_TASI_DG is executed.
 *  DGI:
 *  TASI interrupt is only used for reading time/angle stamps before DMA is initialized and
 *  is deactivated afterwards.
 *  DG:
 *  TASI interrupt is used for main calculations
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


void EpmHCrS_IntHndlr_TASI_Proc_Isr (void)
{
    // Reset Notify Bit of TASI Interrupt
    GTM.DPLL_IRQ_NOTIFY = TASI_IRQ_ENA_MASK;
    // Set edge detection state to TRUE
    EpmHCrS_EdgeDetn();
    #if (CRS_BACKUP_SY > 0)
    if(FALSE == EpmBCr_stTmrModeStarted)
    #endif
    {
        // indicate execution of edge ISR (prevent execution of edge timeout ISR)
        EpmHCrS_stEdgeISRActv = TRUE;
        // execute actions of active edge
        EpmHCrS_IntHndlr_TASI();
        // reset execution state for edge ISR
        EpmHCrS_stEdgeISRActv = FALSE;
    }
}

/*
 ***************************************************************************************************
 *  EpmHCrS_IntHndlr_TASI_DGI
 *
 *  This function contains the variant of active edge functionality for DGI.
 *  The time/angle stamp from TIM registers are read as long DMA is not initialized.
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_IntHndlr_TASI_DGI(void)
{
    if (EpmHCrS_ctEdgeStrt == FIRST_EDGE)
    {
        // Read active edge stamp
        EpmHCrS_RdLastStamp(FALSE);
        // Increase edge counter for start up
        EpmHCrS_ctEdgeStrt++;
    }
}


/*
 ***************************************************************************************************
 *  EpmHCrS_IntHndlr_TASI_DG
 *
 *  This function contains the variant of active edge functionality for DG.
 *  The time/angle stamp from TIM registers are read as long DMA is not initialized.
 *  The main edge functionality is calculated (function call EpmHCrS_IntHndlr_DGMainFctCall).
 *  The TISI interrupt is activated (for update of TOV register) if timeout factor has changed.
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_IntHndlr_TASI_DG(void)
{
    if (EpmHCrS_ctEdgeStrt == FIRST_EDGE)
    {
        // Read active edge stamp
        EpmHCrS_RdLastStamp(FALSE);
        // Increase edge counter for start up
        EpmHCrS_ctEdgeStrt++;
    }
    // Function Call sequence for DG
    EpmHCrS_IntHndlr_DGMainFctCall();
    // check if Timeout factor should be set
    if (EpmHCrS_ChkFacTout())
    {
        // Reset Notify Bit of TISI Interrupt
        GTM.DPLL_IRQ_NOTIFY = TISI_IRQ_ENA_MASK;
        // Enable TISI Interrupt
        GTM.DPLL_IRQ_EN |= TISI_IRQ_ENA_MASK;

        // check if last sampled time stamp at GPR0 was an inactive edge -> TISI just over
        if ((EpmHCrS_stActEdge ^ (((EpmHCrS_TimPtr->GPR0) & ECNT0_MSK) >> ECNT0_POS)) != 0)
        {
            // Set the time out factor directly
            EpmHCrS_SetFacTout();
        }
    }
}


/*
 ***************************************************************************************************
 *  EpmHCrS_IntHndlr_TISI_Proc_Isr
 *
 *  This process is triggered at the inactive edge (TISI). Dependent on sensor type the function
 *  call of EpmHCrS_IntHndlr_TISI_DGI or EpmHCrS_IntHndlr_TISI_DG is executed
 *  DGI:
 *  TISI interrupt is only used for reading time/angle stamps before DMA is initialized and
 *  is deactivated afterwards.
 *  DG:
 *  TISI interrupt is used for reading time/angle stamps before DMA is initialized and later
 *  for update of timeout factor (TOV register)
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


void EpmHCrS_IntHndlr_TISI_Proc_Isr (void)
{
    // Reset Notify Bit of TISI Interrupt
    GTM.DPLL_IRQ_NOTIFY = TISI_IRQ_ENA_MASK;
    // Set edge detection state to TRUE
    EpmHCrS_EdgeDetn();
    #if (CRS_BACKUP_SY > 0)
    if(FALSE == EpmBCr_stTmrModeStarted)
    #endif
    {
        // indicate execution of edge ISR (prevent execution of edge timeout ISR)
        EpmHCrS_stEdgeISRActv = TRUE;
        // execute actions of inactive edge
        EpmHCrS_IntHndlr_TISI();
        // reset execution state for edge ISR
        EpmHCrS_stEdgeISRActv = FALSE;
    }
}


/*
 ***************************************************************************************************
 *  EpmHCrS_IntHndlr_TISI_DGI
 *
 *  This function contains the variant of inactive edge functionality for DGI.
 *  The time/angle stamp from TIM registers are read as long DMA is not initialized.
 *  The DMA interrupt is activated at the first inactive edge.
 *  The main edge functionality is calculated as long as the DMA-interrupt is not activated.
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_IntHndlr_TISI_DGI (void)
{
    uint8 stRisEdge     = (uint8)(((EpmHCrS_TimPtr->GPR0) & ECNT0_MSK) >> ECNT0_POS);
    bool  stInActvEdge  = (bool) ((EpmHCrS_stActEdge ^ stRisEdge) != 0);
    if (EpmHCrS_ctEdgeStrt == FIRST_EDGE)
    {
        // First stamp not transferred by DMA
        EpmHCrS_RdLastStamp(stInActvEdge);
    }
    else
    {
        // Second stamp not transferred by DMA only if inactive edge
        EpmHCrS_RdLastStamp(TRUE);
        // Main function call sequence for DGI
        EpmHCrS_IntHndlr_DGIMainFctCall();
    }
    // Increase edge counter for start up
    EpmHCrS_ctEdgeStrt++;
    if (stInActvEdge)
    {
        // Disable TISI Interrupt
        GTM.DPLL_IRQ_EN &= ~(TISI_IRQ_ENA_MASK);
        // Disable TASI Interrupt
        GTM.DPLL_IRQ_EN &= ~(TASI_IRQ_ENA_MASK);
        // Activate DMA Transfer with DMA Interrupt
        EpmHwE_DMAActv(TRUE);
        // Indicate interrupt initialization finished
        EpmHCrS_ctEdgeStrt = INTRPTINITEND;
    }
}

/*
 ***************************************************************************************************
 *  EpmHCrS_IntHndlr_TISI_DG
 *
 *  This function contains the variant of inactive edge functionality for DG.
 *  The time/angle stamp from TIM registers are read as long DMA is not initialized.
 *  The timeout factor (TOV register is updated)
 *  The main edge functionality is calculated at the first edge, if this edge is an active edge
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_IntHndlr_TISI_DG (void)
{
    if (EpmHCrS_ctEdgeStrt <= SECND_EDGE)
    {
        uint8 stRisEdge     = (uint8)(((EpmHCrS_TimPtr->GPR0) & ECNT0_MSK) >> ECNT0_POS);
        bool  stInActvEdge  = (bool) (( EpmHCrS_stActEdge ^ stRisEdge) != 0);
        if (EpmHCrS_ctEdgeStrt == FIRST_EDGE)
        {
            // First stamp not transferred by DMA
            EpmHCrS_RdLastStamp(stInActvEdge);
            // if active edge
            if (!stInActvEdge)
            {
                // Main function call sequence for DG
                EpmHCrS_IntHndlr_DGMainFctCall();
            }
        }
        else
        {
            // Second stamp not transferred by DMA only if inactive edge
            EpmHCrS_RdLastStamp(TRUE);
        }
        // Increase edge counter for start up
        EpmHCrS_ctEdgeStrt++;
        if (stInActvEdge)
        {
            // Disable TISI Interrupt
            GTM.DPLL_IRQ_EN &= ~(TISI_IRQ_ENA_MASK);
            // Activate DMA Transfer without DMA Interrupt
            EpmHwE_DMAActv(FALSE);
            // Indicate interrupt initialization finished
            EpmHCrS_ctEdgeStrt = INTRPTINITEND;
        }
    }
    else
    {
        if (((GTM.DPLL_IRQ_NOTIFY & PWI_IRQ_ENA_MASK) == 0))
        {
            EpmHCrS_SetFacTout();
        }
        else
        {
            // update counter for violation of lower plausibility threshold
            EpmHCrS_cntrLowPlausVio++;
            // reset PWI notify bit
            GTM.DPLL_IRQ_NOTIFY = PWI_IRQ_ENA_MASK;
        }
        // Disable TISI Interrupt
        GTM.DPLL_IRQ_EN &= ~(TISI_IRQ_ENA_MASK);
    }
}


/*
 ***************************************************************************************************
 *  EpmHCrS_IntHndlr_DMAI_Proc_Isr
 *
 *  This process is triggered at the inactive edge by DMA interrupt.
 *  This process contains the main functionality in case of DGI sensor. The functionality is
 *  is only executed if the preceding active edge is after the lower plausibility threshold.
 *
 * \param           none
 * \return          none
 *
 ***************************************************************************************************
 */


void EpmHCrS_IntHndlr_DMAI_Proc_Isr (void)
{
    // reset the notify bit of DMA Interrupt
    EpmHwE_DMAIntrptReq_Clr ();
    // Set edge detection state to TRUE
    EpmHCrS_EdgeDetn();
    #if (CRS_BACKUP_SY > 0)
    if(FALSE == EpmBCr_stTmrModeStarted)
    #endif
    {
        // indicate execution of edge ISR (prevent execution of edge timeout ISR)
        EpmHCrS_stEdgeISRActv = TRUE;
        /* if no inplausible active edge occurred at PVT window.(when the active edge is filtered
           out, the inactive edge should be also filtered out) */
        if (((GTM.DPLL_IRQ_NOTIFY & PWI_IRQ_ENA_MASK) == 0))
        {
            // Function Call sequence for DGI
            EpmHCrS_IntHndlr_DGIMainFctCall ();
        }
        else
        {
            // update counter for violation of lower plausibility threshold
            EpmHCrS_cntrLowPlausVio++;
            // reset PWI notify bit
            GTM.DPLL_IRQ_NOTIFY = PWI_IRQ_ENA_MASK;
        }
        // reset execution state for edge ISR
        EpmHCrS_stEdgeISRActv = FALSE;
    }
}



/*
 ***************************************************************************************************
 *  EpmHCrS_IntHndlr_DGIMainFctCall
 *
 *  This function call contains the main functionality in case of DGI sensor
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_IntHndlr_DGIMainFctCall (void)
{
    EpmSeq_EveId_t  EventId;
    // Initialize event ID
    EpmHCrS_InitEventId(&EventId);
    // Check edge type of evaluated time stamp
    EpmHCrS_CheckEdgeType(&EventId);
    // Sampling function to read and calculate inactive stamps
    EpmHCrS_PutStampsDGI();

    // Update glitch counter
    if (EpmHwE_FilChkFailr (EPM_CRS_ID))
    {
        EpmHCrS_ctGlitch++;
    }

    // Function of Direction Evaluation
    if (EpmHCrS_DirEvlnDGI(&EventId))
    {
        #if (EPMHCRS_DGIDIRCORRN)
        if (!EpmHCrS_swtPlsAcpt)
        {
            // Reset COA Bit
            EpmHAgClk_Gen_SetAgClkMode(AUTOMATICEND_MODE);
        }
        // Control dynamical timeout
        EpmHCrS_swtToutAcpt = EpmHCrS_swtPlsAcpt;
        // Indicate accepted DGI pulse
        EpmHCrS_swtPlsAcpt = TRUE;
        #endif
        // Update write index of Sigbuf
        EpmHCrS_UpdWrIdx();
        // Update counter values dependent on rotation direction
        EpmHCrS_UpdateCntr ();
        // Set the low plausibility threshold for next increment
        EpmHCrS_SetPlausLo (EpmHCrS_facIncPlausLow);
        // Init state for high frequency update of angle clock
        EpmHAgClk_Gen_InitAgClkFrq();
        // State machine main function
        EpmHCrS_stMacMainFct(&EventId);
        // Calculate crankshaft period
        EpmHAgClk_Gen_SetIncPer(&EventId);
        // Copy data of active crankshaft edge to signal buffer
        EpmHCrS_CpyActvEdge2SigBuf();
        // Copy data of inactive crankshaft edge to signal buffer
        EpmHCrS_CpyInActvEdge2SigBuf();
        // start position counter and angle clock at transition to DEBEDGE
        if (EventId == CRS_DEBEDGE)
        {
            // start angle clock with next active edge
            EpmHAgClk_Gen_EnaAgClk ();
        }
        // Set angle clock speed
        EpmHAgClk_Gen_SetTiPerDLMode ();
        // Check if timeout factor should be set
        if (EpmHCrS_ChkFacTout())
        {
            // Set the timeout factor
            EpmHCrS_SetFacTout();
        }
        // Update interface information
        EpmHCrS_InctIf();
        // Update the read index of Sigbuf
        EpmHCrS_UpdRdIdx();
        // Activate CPU interrupt
        (void)EpmSeq_Activate (EventId, (uint32)EpmHCrS_ctIncStrt);
    }
    #if (EPMHCRS_DGIDIRCORRN)
    else
    {
        sint32 numTickOffs; // number of ticks to correct angle clock
        // Restore old values of edge time stamps and extension counter
        EpmHCrS_RestoreStampsDGI();
        // Set angle clock speed to zero
        EpmHAgClk_Gen_UpdUTickTime (0, AGCLK_FRQ_LOW);
        // Set low plausibility factor to zero
        EpmHCrS_SetPlausLo(0);
        // Set COA Bit
        EpmHAgClk_Gen_SetAgClkMode(MIXED_MODE);
        // Determine number of excess ticks (EpmHCrS_ctAPTPos has not been incremented)
        numTickOffs = EpmHAgClk_Gen_GetTicks(EpmHCrS_ctAPTPos);
        // Correct angle clock by this number of ticks
        EpmHAgClk_Gen_AddSubAgTicks (-numTickOffs);
        // Change APT2c pointer to previous value
        EpmHAgClk_Gen_SetProfPtr(EpmHCrS_ctAPTPos);
        // Prevent dynamical timeout
        EpmHCrS_swtToutAcpt = FALSE;
        // Indicate ignored DGI pulse
        EpmHCrS_swtPlsAcpt  = FALSE;
    }
    #endif
}


/*
 ***************************************************************************************************
 *  EpmHCrS_IntHndlr_DGMainFctCall
 *
 *  This function call contains the main functionality in case of DG sensor
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_IntHndlr_DGMainFctCall (void)
{
    EpmSeq_EveId_t  EventId;
    // Initialize event ID
    EpmHCrS_InitEventId(&EventId);
    // Check edge type of evaluated time stamp
    EpmHCrS_CheckEdgeType(&EventId);
    // Sampling function to read and calculate inactive stamps
    EpmHCrS_PutInactvStampDG();
    // Copy data of inactive crankshaft edge to signal buffer
    EpmHCrS_CpyInActvEdge2SigBuf();
    // Function of Direction Evaluation for DG signal returns always forward signal
    EpmHCrS_DirEvlnDG();
    // Update write index of Sigbuf
    EpmHCrS_UpdWrIdx();
    // Sampling function to read and calculate active stamps
    EpmHCrS_PutActvStampDG();
    // Update glitch counter
    if (EpmHwE_FilChkFailr (EPM_CRS_ID))
    {
        EpmHCrS_ctGlitch++;
    }
    // Update counter values dependent on rotation direction
    EpmHCrS_UpdateCntr ();
    // Set the low plausibility threshold for next increment
    EpmHCrS_SetPlausLo (EpmHCrS_facIncPlausLow);
    // Init state for high frequency update of angle clock
    EpmHAgClk_Gen_InitAgClkFrq();
    // State machine main function
    EpmHCrS_stMacMainFct(&EventId);
    // Calculate crankshaft period
    EpmHAgClk_Gen_SetIncPer(&EventId);
    // Copy data of active crankshaft edge to signal buffer
    EpmHCrS_CpyActvEdge2SigBuf();
    // start position counter and angle clock at transition to DEBEDGE
    if (EventId == CRS_DEBEDGE)
    {
        // start angle clock with next active edge
        EpmHAgClk_Gen_EnaAgClk ();
    }
    // Set angle clock speed
    EpmHAgClk_Gen_SetTiPerDLMode ();
    // Update interface information
    EpmHCrS_InctIf();
    // Update the read index of Sigbuf
    EpmHCrS_UpdRdIdx();
    // Activate CPU interrupt
    (void)EpmSeq_Activate (EventId, (uint32)EpmHCrS_ctIncStrt);
}
