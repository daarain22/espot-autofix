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
</RBHead>*/

/**
 ***************************************************************************************************
 * \file
 ***************************************************************************************************
 */

/**
 * \addtogroup rba_Gtm
 *  @{
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_Gtm.h"
#include "rba_Gtm_Cfg_Prv.h"
#include "rba_Gtm_Cfg_Prv_SyncPwm.h"

#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"

/**
 ***************************************************************************************************
 * \brief function to set mode of a rba_Gtm SyncPwm group
 *
 * From here on you can describe the details of the function. You can use more than one line
 *
 * \param[in,out]   xConfigPtr_ps   [Mandatory] Describe the parameters of the function this one is a input/output.
 *                                  Can be multi line leading spaces will be removed \n \\n will force a line break
 * \param[in]       ChannelId   standard configuration switch
 * \param[out]      ChannelId   [Mandatory] Describe the parameters of the function this one is a output only
 *
 * \return Std_ReturnType E_OK or E_NOT_OK
 *
 * Long function description can be added here. So the parameter description above will stay close
 * to the function header
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void main(void)
 * {
 *      DoxyGenExample_Bosch_internal1( Dio_ChannelType ChannelId )
 * }
 * \endcode
 *
 * \attention [Optional remove tag if not needed] Will be marked with a red marker in the output
 *
 * \note [Optional remove tag if not needed] Will be marked with a yellow marker in the output
 ***************************************************************************************************
 */
Std_ReturnType rba_Gtm_SyncPwm_SetGroupMode(rba_Gtm_SyncPwm_Id_ten   const idGroup_cen,
                                            rba_Gtm_SyncPwm_Mode_ten const swtMode_cen)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    uint8_least                    i;
    Std_ReturnType                 stRet = E_OK;
    rba_Gtm_TimId_ten              idTim_en;
    rba_Gtm_SyncPwm_OutId_ten      idOut_en;
    rba_Gtm_AtomId_ten             idAtom_en;
    rba_Gtm_SyncPwm_Mode_ten       stModeOut_en;
    rba_Gtm_McsId_ten              idMcsChan_en;
    rba_Gtm_SyncPwmMcs_tst*        dataMcs_pst;
    rba_Gtm_SyncPwm_tst const*     dataCfg_pcst;
    uint8                          numTim_u8;
    uint8                          numTimCh_u8;
    uint8                          numMcs_u8;
    uint8                          numMcsCh_u8;
    uint8                          numAtom_u8;
    uint8                          numAtomCh_u8;
    uint8                          numOutMax_u8;
    rba_Gtm_SyncPwm_Lut_tst const* ptrOutLut_pcst;

    // check for valid group name
    if (idGroup_cen < RBA_GTM_NUM_SYNCPWMS_E)
    {
        // get data pointer depending on group and Pb variant
        dataCfg_pcst = &rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][idGroup_cen];
        // check if block is configured in current Pb variant
        if (dataCfg_pcst->dataTim_pst != NULL_PTR)
        {
            // get number of outputs of this group
            numOutMax_u8 = dataCfg_pcst->numOuts_u8;
            // get TIM channel ID
            idTim_en = dataCfg_pcst->idxTim_en;
            // get TIM indices
            stRet |= rba_Gtm_GetTimIdx(idTim_en, &numTim_u8, &numTimCh_u8);
            // do nothing and return with error if resolving fails
            if (stRet == E_OK)
            {
                // check for requested mode
                switch (swtMode_cen)
                {
                    case RBA_GTM_SYNCPWM_MODE_DSBL_E:
                    {
                        // disable TIM channel & notification
                        // TIM_EN    = 0
                        // TIM_MODE  = 010b (TIEM)
                        // ARU_EN    = 0
                        // DSL       = 0 (falling edge)
                        GTM.TIM[numTim_u8].CH[numTimCh_u8].CTRL       = 0x0004;
                        GTM.TIM[numTim_u8].CH[numTimCh_u8].IRQ_EN     = 0x0;
                        GTM.TIM[numTim_u8].CH[numTimCh_u8].IRQ_NOTIFY = 0x3F;
                        dataCfg_pcst->dataTim_pst->swtIrq_b           = FALSE;
                        // loop through all outputs and disable them
                        for (i = 0; i < numOutMax_u8; i++)
                        {
                            // check if output is active in current Pb variant
                            // if not, skip it but do _not_ return E_NOT_OK!
                            if (dataCfg_pcst->dataAtom_pacpst[i] != NULL_PTR)
                            {
                                // get MCS & ATOM ID
                                idOut_en       = dataCfg_pcst->dataAtom_pacpst[i]->idOut_cen;
                                ptrOutLut_pcst = &rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_en];
                                idMcsChan_en   = ptrOutLut_pcst->idMcsChan_en;
                                idAtom_en      = ptrOutLut_pcst->idAtom_en;
                                stModeOut_en   = rba_Gtm_SyncPwm_Out_ast[idOut_en].stModeOut_en;
                                // if mode is already RBA_GTM_SYNCPWM_MODE_DSBL_E do nothing
                                if (stModeOut_en != RBA_GTM_SYNCPWM_MODE_DSBL_E)
                                {
                                    // get MCS & ATOM indices
                                    stRet |= rba_Gtm_GetMcsIdx(idMcsChan_en, &numMcs_u8, &numMcsCh_u8);
                                    stRet |= rba_Gtm_GetAtomIdx(idAtom_en, &numAtom_u8, &numAtomCh_u8);
                                    // continue with next output/ATOM if resolving fails (E_NOT_OK will be returned)
                                    /* MISRA RULE 14.5 VIOLATION: continue is used to keep maintainability */
                                    if (stRet != E_OK)
                                    {
                                        continue;
                                    }
                                    // disable MCS channel (there is a channel reset before it is used again)
                                    GTM.MCS[numMcs_u8].CH[numMcsCh_u8].CTRL &= ~0x1uL;
                                    // disable & clear any possible notifications
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].IRQ_EN     = 0x0;
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].IRQ_NOTIFY = 0x3;
                                    // set new notification status
                                    rba_Gtm_SyncPwm_Out_ast[idOut_en].stNotif_en = rba_Gtm_SyncPwm_ChNotif_None_e;
                                    // diasble ATOM, this will lead to a passive output level regardless the actual mode
                                    GTM.ATOM[numAtom_u8].AGC.ENDIS_STAT = 0x1uL << RBA_GTM_XOM_CALC_ENDIS_STAT_ENDIS_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                                    // set CTRL register to get the correct idle output level
                                    // MODE       = 10b (SOMP)
                                    // ARU_EN     = 0
                                    // SL         = x    (according to 'Polarity' configuration)
                                    // CLK_SRC_SR = 2    (for selection of clock 2 (2,5 MHz))
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].CTRL =
                                    0x2002uL | ((uint32)(ptrOutLut_pcst->stSl_u8) << RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS);
                                    // set new mode for this output
                                    dataCfg_pcst->dataAtom_pacpst[i]->stModeOut_en = RBA_GTM_SYNCPWM_MODE_DSBL_E;
                                }
                            }
                        // CONTIN:
                        }
                        // set new mode in input structure
                        dataCfg_pcst->dataTim_pst->swtModeCurr_en = swtMode_cen;
                        break;
                    }
                    case RBA_GTM_SYNCPWM_MODE_ASYNC_E:
                    {
                        // stop ARU routing in TIM (mode TIEM), leave TIM enabled
                        // TIM_EN    = 1
                        // TIM_MODE  = 010b (TIEM)
                        // ARU_EN    = 0
                        // GPR0_SEL  = 00b (capture TBU_TS0)
                        // GPR1_SEL  = 01b (capture TBU_TS1)
                        // DSL       = 0 (falling edge)
                        GTM.TIM[numTim_u8].CH[numTimCh_u8].CTRL       = 0x0405;
                        GTM.TIM[numTim_u8].CH[numTimCh_u8].IRQ_EN     = 0x0;
                        GTM.TIM[numTim_u8].CH[numTimCh_u8].IRQ_NOTIFY = 0x3F;
                        dataCfg_pcst->dataTim_pst->swtIrq_b           = FALSE;
                        // asynchronous mode: switch all ATOMS to SOMP mode
                        // loop through all outputs
                        for (i = 0; i < numOutMax_u8; i++)
                        {
                            // check if output is active in current Pb variant
                            // if not, do not return E_NOT_OK!
                            if (dataCfg_pcst->dataAtom_pacpst[i] != NULL_PTR)
                            {
                                // get MCS & ATOM ID
                                idOut_en       = dataCfg_pcst->dataAtom_pacpst[i]->idOut_cen;
                                ptrOutLut_pcst = &rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_en];
                                idMcsChan_en   = ptrOutLut_pcst->idMcsChan_en;
                                idAtom_en      = ptrOutLut_pcst->idAtom_en;
                                stModeOut_en   = rba_Gtm_SyncPwm_Out_ast[idOut_en].stModeOut_en;
                                // if mode is already RBA_GTM_SYNCPWM_MODE_ASYNC_E do nothing
                                if (stModeOut_en != RBA_GTM_SYNCPWM_MODE_ASYNC_E)
                                {
                                    uint32 tiPerUs_u32 = rba_Gtm_Clk2Us2Ticks(ptrOutLut_pcst->dataOut_pst->tiPerUs_u32);
                                    uint32 tiPlsUs_u32 = rba_Gtm_Clk2Us2Ticks(ptrOutLut_pcst->dataOut_pst->tiPlsUs_u32);
                                    // resolve MCS & ATOM indices
                                    stRet |= rba_Gtm_GetMcsIdx(idMcsChan_en, &numMcs_u8, &numMcsCh_u8);
                                    stRet |= rba_Gtm_GetAtomIdx(idAtom_en, &numAtom_u8, &numAtomCh_u8);
//                                    stRet |= rba_Gtm_GetPtrToMcsVars(idMcsChan_en, (void*)&dataMcs_pst);
                                    // continue with next output/ATOM if resolving fails (E_NOT_OK will be returned)
                                    /* MISRA RULE 14.5 VIOLATION: continue is used to keep maintainability */
                                    if (stRet != E_OK)
                                    {
                                        continue;
                                    }
                                    // disable MCS channel (there is a channel reset before it is used again)
                                    GTM.MCS[numMcs_u8].CH[numMcsCh_u8].CTRL &= ~0x1uL;
                                    GTM.ATOM[numAtom_u8].AGC.ENDIS_STAT = 0x1uL<< RBA_GTM_XOM_CALC_ENDIS_STAT_ENDIS_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                                    // configure ATOM to SOMP mode for ASYNC operation
                                    // MODE       = 10b (SOMP)
                                    // ARU_EN     = 0
                                    // SL         = x    (according to 'Polarity' configuration)
                                    // CLK_SRC_SR = 2    (for selection of clock 2 (2,5 MHz))
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].CTRL =
                                    0x2002uL | ((uint32)(ptrOutLut_pcst->stSl_u8) << RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS);
                                    // init compare register to start with passive level (CN0 = tiPlsUs_u32 - 1)
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].SR0 = tiPerUs_u32;
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].CM0 = tiPerUs_u32;
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].SR1 = tiPlsUs_u32;
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].CM1 = tiPlsUs_u32;
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].CN0 = tiPlsUs_u32 - 1u;
                                    // don't need to restore RDADDR register which is cleared by reset because no ARU connection in async
//                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].RDADDR = dataMcs_pst->adrAruAtomWrite >> 5;
                                    // restore IRQ mode settings which are also cleared by reset
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].IRQ_MODE = 0x2;
#endif
                                    // enable update, output & channel
                                    GTM.ATOM[numAtom_u8].AGC.GLB_CTRL   = 0x2uL << RBA_GTM_XOM_CALC_GLB_CTRL_UPEN_CTRL_POS(numAtomCh_u8,    RBA_GTM_SWT_ATOM);
                                    GTM.ATOM[numAtom_u8].AGC.OUTEN_STAT = 0x2uL << RBA_GTM_XOM_CALC_OUTEN_STAT_OUTEN_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                                    GTM.ATOM[numAtom_u8].AGC.ENDIS_STAT = 0x2uL << RBA_GTM_XOM_CALC_ENDIS_STAT_ENDIS_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                                    // set new mode for this output
                                    dataCfg_pcst->dataAtom_pacpst[i]->stModeOut_en = RBA_GTM_SYNCPWM_MODE_ASYNC_E;
                                }
                            }
                        // CONTIN:
                        }
                        // set new mode in input structure
                        dataCfg_pcst->dataTim_pst->swtModeCurr_en = swtMode_cen;
                        break;
                    }
                    case RBA_GTM_SYNCPWM_MODE_SYNC_E:
                    case RBA_GTM_SYNCPWM_MODE_SYNCINT_E:
                    {
                        // get current TIM (group) mode
                        rba_Gtm_SyncPwm_Mode_ten swtGroupMode_en = dataCfg_pcst->dataTim_pst->swtModeCurr_en;
                        // disable TIM interrupts when switching the whole group regardless the new group mode
                        GTM.TIM[numTim_u8].CH[numTimCh_u8].IRQ_EN     = 0x0;
                        GTM.TIM[numTim_u8].CH[numTimCh_u8].IRQ_NOTIFY = 0x3F;
                        dataCfg_pcst->dataTim_pst->swtIrq_b           = FALSE;
                        // switching between the two SYNC modes is done without ATOM modification
                        // check if current mode is either SYNC or SYNCINT. If so, this means that at least one channel
                        // is already synchronised but there might be other channels which are not.
                        if (  (swtGroupMode_en == RBA_GTM_SYNCPWM_MODE_SYNC_E)
                           || (swtGroupMode_en == RBA_GTM_SYNCPWM_MODE_SYNCINT_E)
                           )
                        {
                            // new mode is SYNCINT
                            if (swtMode_cen == RBA_GTM_SYNCPWM_MODE_SYNCINT_E)
                            {
                                // when switching to SYNCINT from any other mode the TIM input has to be prepared before
                                // the ATOMs to prevent unintended events by input level changes
                                // set TIM input passive input level
                                if (dataCfg_pcst->stDsl_u8 == RBA_GTM_SYNCPWM_FALLING_INPUT_TRIG)
                                {
                                    // set input to '1' (MODE = 1 = 10b, VAL = 1 = 10b)
                                    GTM.TIM[numTim_u8].GC.IN_SRC = 0xAuL << (numTimCh_u8 * 4);
                                }
                                else
                                {
                                    // set input to '0' (MODE = 1 = 10b, VAL = 0 = 01b
                                    GTM.TIM[numTim_u8].GC.IN_SRC = 0x9uL << (numTimCh_u8 * 4);
                                }
                                // clear TDU counter
                                GTM.TIM[numTim_u8].CH[numTimCh_u8].TDUC = 0x0;
                                // clear all events
                                GTM.TIM[numTim_u8].CH[numTimCh_u8].IRQ_NOTIFY = 0x3F;
                                // now the TIM can be configured with active TDU
                                // the selected edge (TOCTRL) is don't care there must at least be one edge enabled
                                // TIM_EN    = 1
                                // TIM_MODE  = 010b (TIEM)
                                // ARU_EN    = 1
                                // GPR0_SEL  = 0
                                // GPR1_SEL  = 0
                                // DSL       = 0
                                // TOCTRL    = 10b
                                GTM.TIM[numTim_u8].CH[numTimCh_u8].CTRL = 0x80000025uL;
                            }
                            // new mode is SYNC
                            else  // _if_ (swtMode_cen == RBA_GTM_SYNCPWM_MODE_SYNC_E)
                            {
                                // now configure TIM with enabled ARU routing and disabled TDU
                                // take the CRTL value from rba_Gtm_SyncPwm_acst to cover both filter and non-filter configurations
                                // without runtime overhead here
                                GTM.TIM[numTim_u8].CH[numTimCh_u8].CTRL = rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][idGroup_cen].regTimCtrl_u32;
                                // clear all events
                                GTM.TIM[numTim_u8].CH[numTimCh_u8].IRQ_NOTIFY = 0x3F;
                                // connect the TIM input to PortPin
                                // set input to 'TIM_IN' (MODE = 0 = 01b, VAL = 0 = 01b)
                                GTM.TIM[numTim_u8].GC.IN_SRC = 0x5uL << (numTimCh_u8 * 4);
                            }
                            // now loop through all outputs and check which one is not in the target mode
                            for (i = 0; i < numOutMax_u8; i++)
                            {
                                // check if output is active in current Pb variant
                                // if not, do not return E_NOT_OK!
                                if (dataCfg_pcst->dataAtom_pacpst[i] != NULL_PTR)
                                {
                                    uint8        numSpan_u8;
                                    // get current mode of output channel
                                    stModeOut_en = dataCfg_pcst->dataAtom_pacpst[i]->stModeOut_en;
                                    // no need to change the MCS-ATOM setup if mode is already SYNC or SYNCINT
                                    if (  (stModeOut_en == RBA_GTM_SYNCPWM_MODE_SYNC_E)
                                       || (stModeOut_en == RBA_GTM_SYNCPWM_MODE_SYNCINT_E)
                                       )
                                    {
                                        // set new mode (as it might change from SYNC to SYNCINT or vice versa),
                                        // then continue with next output
                                        dataCfg_pcst->dataAtom_pacpst[i]->stModeOut_en = swtMode_cen;
                                        /* MISRA RULE 14.5 VIOLATION: continue is used to keep maintainability */
                                        continue;
                                    }
                                    // this sequence is only executed if the output mode was not a synchronous mode
                                    // get MCS & ATOM ID
                                    idOut_en       = dataCfg_pcst->dataAtom_pacpst[i]->idOut_cen;
                                    ptrOutLut_pcst = &rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_en];
                                    idMcsChan_en   = ptrOutLut_pcst->idMcsChan_en;
                                    idAtom_en      = ptrOutLut_pcst->idAtom_en;
                                    // resolve MCS & ATOM indices
                                    stRet |= rba_Gtm_GetMcsIdx(idMcsChan_en, &numMcs_u8, &numMcsCh_u8);
                                    /* MR12 RULE 11.5 VIOLATION: void pointers are used as pointers to different structure types */
                                    stRet |= rba_Gtm_GetPtrToMcsVars(idMcsChan_en, (void*)&dataMcs_pst);
                                    stRet |= rba_Gtm_GetAtomIdx(idAtom_en, &numAtom_u8, &numAtomCh_u8);
                                    // reset MCS channel
#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
                                    GTM.MCS[numMcs_u8].GC.RESET = 0x1uL << numMcsCh_u8;
#else
                                    GTM.MCS[numMcs_u8].GC.RST = 0x1uL << numMcsCh_u8;
#endif
                                    // after channel reset restore R5, do not restore
                                    // - r7 because no stack is used
                                    // - IRQ_MODE because no interrupt is triggered
                                    stRet |= rba_Gtm_GetMcsChVarOffs(idMcsChan_en,
                                                                     &GTM.MCS[numMcs_u8].CH[numMcsCh_u8].R5);

                                    // continue with next output/ATOM if resolving fails (E_NOT_OK will be returned)
                                    /* MISRA RULE 14.5 VIOLATION: continue is used to keep maintainability */
                                    if (stRet != E_OK)
                                    {
                                        continue;
                                    }
                                    // disable ATOM update & channel (not affected by channel reset!)
                                    GTM.ATOM[numAtom_u8].AGC.GLB_CTRL   = 0x1uL << RBA_GTM_XOM_CALC_GLB_CTRL_UPEN_CTRL_POS(numAtomCh_u8,    RBA_GTM_SWT_ATOM);
                                    GTM.ATOM[numAtom_u8].AGC.ENDIS_STAT = 0x1uL << RBA_GTM_XOM_CALC_ENDIS_STAT_ENDIS_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                                    // configure CTRL register:
                                    // MODE   = 01b (SOMC)
                                    // ARU_EN = 1
                                    // ACB10  = xy   (10b for inverted, active low signal) | (01b for normal, active high signal)
                                    // ACB42  = 100b (Compare first in CCU0 and then in CCU1. Use TBU_TS0)
                                    // SL     = x    (defines the level after cell enable, must be 1 for inverted and 0 for normal signal)
                                    if (ptrOutLut_pcst->stSl_u8 == 0)
                                    {
                                        // inverted output: SL = 1, ACB10 = 10b
                                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].CTRL = 0x0929;
                                    }
                                    else
                                    {
                                        // normal, non inverted output: SL = 0, ACB10 = 01b
                                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].CTRL = 0x0119;
                                    }
                                    // get the read address (of the MCS write channel) from MCS channel data,
                                    // shift right by 4 because the read address is located starting with bit 4
                                    // The lower four bits are the MCS internal write address of the MCS write channel
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].RDADDR = dataMcs_pst->adrAruAtomWrite >> 5u;
                                    // restore IRQ mode settings which are also cleared by reset
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].IRQ_MODE = 0x2;
#endif
                                    // reset span counter in MCS RAM
                                    numSpan_u8 = ptrOutLut_pcst->numSpan_u8;
                                    dataMcs_pst->numSpan = ((uint32)numSpan_u8 << 24u) | (numSpan_u8 - 1);
                                    // copy current pulse width setting to MCS RAM to start with most recent value
                                    dataMcs_pst->tiPlsTicks = rba_Gtm_Clk2Us2Ticks(ptrOutLut_pcst->dataOut_pst->tiPlsUs_u32);
                                    // enable MCS channel
                                    GTM.MCS[numMcs_u8].CH[numMcsCh_u8].CTRL = 0x1;
                                    // enable channel & output
                                    GTM.ATOM[numAtom_u8].AGC.OUTEN_STAT = 0x2uL << RBA_GTM_XOM_CALC_OUTEN_STAT_OUTEN_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                                    GTM.ATOM[numAtom_u8].AGC.ENDIS_STAT = 0x2uL << RBA_GTM_XOM_CALC_ENDIS_STAT_ENDIS_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                                    // clear notification status
                                    rba_Gtm_SyncPwm_Out_ast[idOut_en].stNotif_en = rba_Gtm_SyncPwm_ChNotif_None_e;
                                    // set new mode for this output
                                    dataCfg_pcst->dataAtom_pacpst[i]->stModeOut_en = swtMode_cen;
                                }
                            }
                        }
                        else
                        {
                            // this else is taken if none of the outputs of the target group is in a synchronous mode
                            // (SYNC or SYNCINT). This means that all ATOMS and the TIM need to be changed
                            // loop through all outputs
                            for (i = 0; i < numOutMax_u8; i++)
                            {
                                // check if output is active in current Pb variant
                                // if not, do not return E_NOT_OK!
                                if (dataCfg_pcst->dataAtom_pacpst[i] != NULL_PTR)
                                {
                                    uint8        numSpan_u8;
                                    // get MCS & ATOM ID
                                    idOut_en       = dataCfg_pcst->dataAtom_pacpst[i]->idOut_cen;
                                    ptrOutLut_pcst = &rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_en];
                                    idMcsChan_en   = ptrOutLut_pcst->idMcsChan_en;
                                    idAtom_en      = ptrOutLut_pcst->idAtom_en;
                                    // resolve MCS & ATOM indices
                                    stRet |= rba_Gtm_GetMcsIdx(idMcsChan_en, &numMcs_u8, &numMcsCh_u8);
                                    /* MR12 RULE 11.5 VIOLATION: void pointers are used as pointers to different structure types */
                                    stRet |= rba_Gtm_GetPtrToMcsVars(idMcsChan_en, (void*)&dataMcs_pst);
                                    stRet |= rba_Gtm_GetAtomIdx(idAtom_en, &numAtom_u8, &numAtomCh_u8);
                                    // reset MCS channel
#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
                                    GTM.MCS[numMcs_u8].GC.RESET = 0x1uL << numMcsCh_u8;
#else
                                    GTM.MCS[numMcs_u8].GC.RST = 0x1uL << numMcsCh_u8;
#endif
                                    // after channel reset restore R5, do not restore
                                    // - r7 because no stack is used
                                    // - IRQ_MODE because no interrupt is triggered
                                    stRet |= rba_Gtm_GetMcsChVarOffs(idMcsChan_en,
                                                                     &GTM.MCS[numMcs_u8].CH[numMcsCh_u8].R5);

                                    // continue with next output/ATOM if resolving fails (E_NOT_OK will be returned)
                                    /* MISRA RULE 14.5 VIOLATION: continue is used to keep maintainability */
                                    if (stRet != E_OK)
                                    {
                                        continue;
                                    }
                                    // disable ATOM update, output & channel (not affected by channel reset!)
                                    GTM.ATOM[numAtom_u8].AGC.GLB_CTRL   = 0x1uL << RBA_GTM_XOM_CALC_GLB_CTRL_UPEN_CTRL_POS(numAtomCh_u8,    RBA_GTM_SWT_ATOM);
                                    GTM.ATOM[numAtom_u8].AGC.ENDIS_STAT = 0x1uL << RBA_GTM_XOM_CALC_ENDIS_STAT_ENDIS_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                                    // configure CTRL register:
                                    // MODE   = 01b (SOMC)
                                    // ARU_EN = 1
                                    // ACB10  = xy   (10b for inverted, active low signal) | (01b for normal, active high signal)
                                    // ACB42  = 100b (Compare first in CCU0 and then in CCU1. Use TBU_TS0)
                                    // SL     = x    (defines the level after cell enable, must be 1 for inverted and 0 for normal signal)
                                    if (ptrOutLut_pcst->stSl_u8 == 0)
                                    {
                                        // inverted output: SL = 1, ACB10 = 10b
                                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].CTRL = 0x0929;
                                    }
                                    else
                                    {
                                        // normal, non inverted output: SL = 0, ACB10 = 01b
                                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].CTRL = 0x0119;
                                    }
                                    // get the read address (of the MCS write channel) from MCS channel data,
                                    // shift right by 5 because the read address is located starting with bit 5
                                    // The lower five bits are the MCS internal write address of the MCS write channel
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].RDADDR = dataMcs_pst->adrAruAtomWrite >> 5u;
                                    // restore IRQ mode settings which are also cleared by reset
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
                                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].IRQ_MODE = 0x2;
#endif
                                    // reset span counter in MCS RAM
                                    numSpan_u8 = ptrOutLut_pcst->numSpan_u8;
                                    dataMcs_pst->numSpan = ((uint32)numSpan_u8 << 24u) | (numSpan_u8 - 1);
                                    // copy current pulse width setting to MCS RAM to start with most recent value
                                    dataMcs_pst->tiPlsTicks = rba_Gtm_Clk2Us2Ticks(ptrOutLut_pcst->dataOut_pst->tiPlsUs_u32);
                                    // enable MCS channel
                                    GTM.MCS[numMcs_u8].CH[numMcsCh_u8].CTRL = 0x1;
                                    // enable channel & output
                                    GTM.ATOM[numAtom_u8].AGC.OUTEN_STAT = 0x2uL << RBA_GTM_XOM_CALC_OUTEN_STAT_OUTEN_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                                    GTM.ATOM[numAtom_u8].AGC.ENDIS_STAT = 0x2uL << RBA_GTM_XOM_CALC_ENDIS_STAT_ENDIS_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                                    // clear notification status
                                    rba_Gtm_SyncPwm_Out_ast[idOut_en].stNotif_en = rba_Gtm_SyncPwm_ChNotif_None_e;
                                    // set new mode for this output
                                    dataCfg_pcst->dataAtom_pacpst[i]->stModeOut_en = swtMode_cen;
                                }
                            }
                            // configure TIM CTRL according to new mode
                            if (swtMode_cen == RBA_GTM_SYNCPWM_MODE_SYNC_E)
                            {
                                // now configure TIM with enabled ARU routing and disabled TDU
                                // take the CRTL value from rba_Gtm_SyncPwm_acst to cover both filter and non-filter configurations
                                // without runtime overhead here
                                GTM.TIM[numTim_u8].CH[numTimCh_u8].CTRL = rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][idGroup_cen].regTimCtrl_u32;
                                // connect the TIM input to PortPin
                                // set input to 'TIM_IN' (MODE = 0 = 01b, VAL = 0 = 01b)
                                GTM.TIM[numTim_u8].GC.IN_SRC = 0x5uL << (numTimCh_u8 * 4);
                            }
                            else
                            {
                                // when switching to SYNCINT from any other mode the TIM input has to be prepared before
                                // the ATOMs to prevent unintended events by input level changes
                                // set TIM input passive input level
                                if (dataCfg_pcst->stDsl_u8 == RBA_GTM_SYNCPWM_FALLING_INPUT_TRIG)
                                {
                                    // set input to '1' (MODE = 1 = 10b, VAL = 1 = 10b)
                                    GTM.TIM[numTim_u8].GC.IN_SRC = 0xAuL << (numTimCh_u8 * 4);
                                }
                                else
                                {
                                    // set input to '0' (MODE = 1 = 10b, VAL = 0 = 01b
                                    GTM.TIM[numTim_u8].GC.IN_SRC = 0x9uL << (numTimCh_u8 * 4);
                                }
                                // clear TDU counter
                                GTM.TIM[numTim_u8].CH[numTimCh_u8].TDUC = 0x0;
                                // now the TIM can be configured with active TDU
                                // filter can be left disabled as no external event is triggering an ISR here
                                // TIM_EN    = 1
                                // TIM_MODE  = 010b (TIEM)
                                // ARU_EN    = 1
                                // GPR0_SEL  = 0
                                // GPR1_SEL  = 0
                                // DSL       = 0
                                // TOCTRL    = 10b
                                GTM.TIM[numTim_u8].CH[numTimCh_u8].CTRL = 0x80000025uL;
                            }
                        }
                        // set new mode in input structure
                        dataCfg_pcst->dataTim_pst->swtModeCurr_en = swtMode_cen;
                        break;
                    }
                    default:
                    {
                        // wrong mode selection, nothing to do
                        stRet = E_NOT_OK;
                        break;
                    }
                }
            }
        }
        else
        {
            stRet = E_NOT_OK;
        }
    }
    else
    {
        stRet = E_NOT_OK;
    }
    return stRet;
#else
    (void) idGroup_cen;
    (void) swtMode_cen;
    return E_NOT_OK;
#endif
}
#define RBA_GTM_STOP_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"

/** @} */

/*<RBHead>
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
</RBHead>*/
