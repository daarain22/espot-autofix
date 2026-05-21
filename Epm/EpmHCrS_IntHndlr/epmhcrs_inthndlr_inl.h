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


#ifndef  _EPMHCRS_INTHNDLR_INL_H
#define  _EPMHCRS_INTHNDLR_INL_H                   /* module identifier */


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

#define TASI_IRQ_ENA_MASK                     (1<<RBA_REG_GTM_ICM_IRQG_1_DPLL_TAS_IRQ_POS)
#define TISI_IRQ_ENA_MASK                     (1<<RBA_REG_GTM_ICM_IRQG_1_DPLL_TIS_IRQ_POS)
#define PWI_IRQ_ENA_MASK                      (1<<RBA_REG_GTM_ICM_IRQG_1_DPLL_PWI_IRQ_POS)

/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */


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


LOCAL_INLINE void EpmHCrS_RstIntHndlr (void);
LOCAL_INLINE void EpmHCrS_RstCrSDrv (bool swtCntrPosRst, bool swtIntrptSetUp);
LOCAL_INLINE void EpmHCrS_EnaStrtIntrpts (void);


/*
 ***************************************************************************************************
 * The functionality sets up edge interrupts and initializes DMA for time/edge stamps.
 * For this aim the function EpmHCrS_EnaStrtIntrpts has to be call for activation of TISI and TASI
 * interrupts. At the related ISRs the DMA is activated, the DMA interrupt is enabled (dependend on
 * sensor type) and afterwards the TISI/TASI is deactivated if necessary.
 * The functionality is applicable at initial start up with two TISI interrupts in series (HW bug)
 * as well as for restoring the correct interrupt activation / DMA transfer sequence.
 * The functionality is independend on definition of active edge (falling or rising)
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 *  EpmHCrS_RstIntHndlr
 *
 *  This function enables the interrupts used for start up of interrupt system or for restoring
 *  correct DMA transfer sequence.
 * \param           none
 * \return          none
 ***************************************************************************************************
 */


LOCAL_INLINE void EpmHCrS_RstIntHndlr(void)
{
    // reinitialize edge counter to first edge
    EpmHCrS_ctEdgeStrt    = FIRST_EDGE;
    // set execution state of active edge ISR to inactive
    EpmHCrS_stEdgeISRActv = FALSE;
    // disable DMA interrupt
    EpmHwE_DMAIntrpt_Di();
    // enable start interrupts (TISI and TASI)
    EpmHCrS_EnaStrtIntrpts();
}



/*
 ***************************************************************************************************
 *  EpmHCrS_RstCrSDrv
 *
 *  This function resets the crankshaft driver. Dependend on reason for reset also the
 *  interrupt system and DMA transfer sequence can be reinitialized.
 *  In case of timeout a reinitialization should not be executed to avoid loss of crankshaft edges
 *
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_RstCrSDrv (bool swtCntrPosRst, bool swtIntrptSetUp)
{
    // reset plausibilisation (with deactivation of timeout interrupts)
    EpmHCrS_RstPlaus();
    // reset state machine
    EpmHCrS_RstStMac();
    // reset fill level of crankshaft signal buffer
    EpmHCrS_ResetFillLevel();
    // reset angle clock
    EpmHAgClk_Gen_AgClkRst();
    // initialization of TAA correction buffer after reset or resynchronization
    #if (CRS_TAA_SY > 0)
    // initialization of increment angle adaption
    EpmHAgClk_Gen_TAA_Ini();
    #endif
    // reset counters with start reference
    EpmHCrS_RstCntrInc();
    if (swtCntrPosRst)
    {
        // reset counters with absolute position reference
        EpmHCrS_RstCntrPos();
    }
    if (swtIntrptSetUp)
    {
        // reset interrupt system
        EpmHCrS_RstIntHndlr();
    }
}




/*
 ***************************************************************************************************
 *  EpmHCrS_EnaStrtIntrpts
 *
 *  This function enables the interrupts used for start up of interrupt system.
 * \param           none
 * \return          none
 ***************************************************************************************************
 */

LOCAL_INLINE void EpmHCrS_EnaStrtIntrpts (void)
{
    // Reset Notify Bit of TISI+TASI Interrupt
    GTM.DPLL_IRQ_NOTIFY = TISI_IRQ_ENA_MASK + TASI_IRQ_ENA_MASK;
    // Enable TISI+TASI Interrupt
    GTM.DPLL_IRQ_EN |= TISI_IRQ_ENA_MASK + TASI_IRQ_ENA_MASK;
}

#endif  // _EPMHCRS_INTHNDLR_INL_H
