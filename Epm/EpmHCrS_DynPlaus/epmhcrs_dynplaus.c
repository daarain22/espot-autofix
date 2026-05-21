/*<RBHead>
 ***************************************************************************************************
 *                                                                                                 *
 *                      ROBERT BOSCH GMBH                                                          *
 *                          STUTTGART                                                              *
 *                                                                                                 *
 *          Alle Rechte vorbehalten - All rights reserved                                          *
 *                                                                                                 *
 ***************************************************************************************************
 </RBHead>*/

 /* Include Headerfiles                                                                           */
 /* ===================                                                                           */

#include "common.h"
#include "epmhcrs_dynplaus_inf.h"

/*
 ***************************************************************************************************
 *  Variables
 ***************************************************************************************************
 */

rba_Reg_GTM_Atom_Channel_tst* EpmHCrS_DynPlaus_AtomChan;


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */

void EpmHCrS_StatTout_Proc_Isr (void);
void EpmHCrS_DynTout_Proc_Isr (void);


/*
 ***************************************************************************************************
 * EpmHCrS_DynPlausInit
 *
 * This function initializes the GTM resources for dynamical plausibilisation
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

void EpmHCrS_DynPlausInin(void)
{
    uint32 ENABLE_MSK;
    uint32 GLB_CTRL_MSK;
    uint8  idxAtomNum;
    uint8  idxAtomChan;

    // Fetch ATOM unit and channel number used for timeout functionality
    if(E_OK == rba_Gtm_GetAtomIdx(rba_Gtm_Atom_EpmHCrS_TimeOut, &idxAtomNum, &idxAtomChan))
    {
        EpmHCrS_DynPlaus_AtomChan = &(GTM.ATOM[idxAtomNum].CH[idxAtomChan]);
        ENABLE_MSK                = (uint32)(SET_MSK << (2*idxAtomChan));
        GLB_CTRL_MSK              = (uint32)(ATOM_AGC_GLB_CTRL_HOST_TRIG_MSK |
                                            (ATOM_AGC_GLB_CTRL_UPEN_CTRL0_EN_MSK<<(2*idxAtomChan)));
        // ATOM_DynPlaus_CTRL_MSK replaced later by automatically generated define from script
        EpmHCrS_DynPlaus_AtomChan->CTRL = ATOM_TIMEOUT_CTRL_MSK;
        // Enable ATOM channel
        GTM.ATOM[idxAtomNum].AGC.ENDIS_CTRL = ENABLE_MSK;
        // Enable global control register for the channel
        GTM.ATOM[idxAtomNum].AGC.GLB_CTRL   = GLB_CTRL_MSK;
        #if (MCU_RB_MACHINE_FAM  == MCU_RB_IFX_UC1)
        EpmHCrS_DynPlaus_AtomChan->IRQ_MODE = 0x02; // IR: pulse-notify mode
        #endif
    }
    else
    {
        (void)EpmErr_TraceErrRprt (EPMHCRS_DYNPLAUS_ID, EPMERR_RPRT_E, NOT_INITIALISED_TOUT_ATOM,0);
    }

    // set definition of lower plausibility window as position related
    GTM.DPLL_CTRL[1] &= (~DPLL_CTRL_1_PIT_MSK);

    // disable higher plausibility window for gap
    GTM.DPLL_TLR = 0;
    // disable higher plausibility window for increment
    GTM.DPLL_TOV = 0;
    // assign timeout duration for engine stop detection
    EpmHCrS_tiToutEngStop = EpmHCrS_tiToutEngStop_C;
}


/*
 ***************************************************************************************************
 * EpmHCrS_SetStatToutIntrpt
 *
 * This function sets timeout interrupt for maximal timeout period
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


void EpmHCrS_SetStatToutIntrpt (void)
{
    uint32 tiTout;
    uint32 tiTBUBase;
    // if first activation of interrupt chain (EpmHCrS_swtToutActv == FALSE) the last preceding
    // edge might be to far away, hence refer to actual time base counter value
    uint32 tiToutRef = (EpmHCrS_swtToutActv) ? EpmHCrS_tiActvEdge : GTM.TBU_CH0_BASE;
    // Read shadow register
    tiTout = EpmHCrS_DynPlaus_AtomChan->SR0;
    // calculate timeout time
    tiTout = tiToutRef + EpmHCrS_tiToutEngStop;
    // Write comparison threshold to CM0 register
    EpmHCrS_DynPlaus_AtomChan->CM0 = (tiTout >> 3) & 0xFFFFFF;
    // Enable static timeout interrupt
    EpmHCrS_EnaStatToutIntrpt();
    // Check whether timeout threshold already exceeded
    tiTBUBase = GTM.TBU_CH0_BASE;
    if (((tiTout - tiTBUBase) & 0x7FFFFFF) > 0x3FFFFFF)
    {
        // Read shadow register
        tiTout = EpmHCrS_DynPlaus_AtomChan->SR0;
        tiTout = ((tiTBUBase + TIMAXLATENCY) >> 3) & 0xFFFFFF;
        // Write comparison threshold to CM0 register
        EpmHCrS_DynPlaus_AtomChan->CM0 = tiTout;
    }
    // Set edge detection state to FALSE
    EpmHCrS_swtEdgeOcc = FALSE;
}


/*
 ***************************************************************************************************
 * EpmHCrS_SetTiTout
 *
 * This function sets maximal timeout period
 * \param           tiOffsTout: Timeout offset relative to actual moment
 * \return          none
 ***************************************************************************************************
 */


void EpmHCrS_SetTiTout(uint32 tiOffsTout)
{
    EpmHCrS_tiToutEngStop = tiOffsTout;
}


/*
 ***************************************************************************************************
 * EpmHCrS_DynTout_Proc_Isr
 * This interrupt is triggered when specified timeout duration calculated from plausibility factor
 * of TOV register and last increment duration has been exceeded on CrS signal
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


void EpmHCrS_DynTout_Proc_Isr (void)
{   // interrupt from dynamical plausibilisation
    // set interrupt service as treated
    EpmHCrS_ClrPndPlausIntrpt();
    // if actually edge ISR is active, timeout can be ignored
    if (!EpmHCrS_stEdgeISRActv)
    {
        #if (EPMHCRS_DGIDIRCORRN)
        if (EpmHCrS_swtToutAcpt)
        #endif
        {
            // reset direction evaluation
            EpmHCrS_RstDirEvln();
            #if (CRS_BACKUP_SY > 0)
            if (FALSE == EpmBCr_stTmrModeStarted)
            #endif
            {
                // reset CrS driver without new setup of interrupt system
                EpmHCrS_RstDrvSigErr(EPMHCRS_TIMEOUT_POS, FALSE);
                // call event handler
                (void)EpmSeq_Activate(CRS_DYNTIMEOUT, 0);
            }
        }
    }
}




/*
 ***************************************************************************************************
 * EpmHCrS_StatTout_Proc_Isr
 * This interrupt is triggered when specified timeout duration has been exceeded on CrS signal
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

void EpmHCrS_StatTout_Proc_Isr (void)
{   // interrupt from exceeded maximum timeout duration
    if (((EpmHCrS_DynPlaus_AtomChan->IRQ_EN     & ATOMx_CHy_IRQ_EN_CCU0TC_MSK)     != 0) &&
        ((EpmHCrS_DynPlaus_AtomChan->IRQ_NOTIFY & ATOMx_CHy_IRQ_NOTIFY_CCU0TC_MSK) != 0))
    {
        // set interrupt service as treated
        EpmHCrS_ClrPndStatToutIntrpt();
        // if edge has been occurred in between
        if (EpmHCrS_swtEdgeOcc)
        {
            // setup timeout for engine stop detection
            EpmHCrS_SetStatToutIntrpt();
        }
        else
        {
            // disable dynamical timeout interrupt
            EpmHCrS_DiPlausHiIntrpt();
            // disable static timeout interrupt
            EpmHCrS_DiStatToutIntrpt();
            // reset direction evaluation
            EpmHCrS_RstDirEvln();
            // set engine rotation state to stopped
            EpmHCrS_SetEngStop();
            // set timeout flag in signal buffer for entry at next edge
            EpmHCrS_UpdToutCnt();
            #if (CRS_BACKUP_SY > 0)
            if(FALSE == EpmBCr_stTmrModeStarted)
            #endif
            {
                // reset CrS driver without new setup of interrupt system
                EpmHCrS_RstDrvSigErr(EPMHCRS_TIMEOUT_POS, FALSE);
                // call event handler
                (void)EpmSeq_Activate(CRS_TIMEOUT, 0);
            }
        }
    }
}
