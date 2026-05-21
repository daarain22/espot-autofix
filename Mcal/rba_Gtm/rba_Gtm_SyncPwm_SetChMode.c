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
 * \brief function to set mode of a rba_Gtm SyncPwm output
 *
 * This function sets the mode of a single SyncPwm output without influencing other outputs
 *
 * \param[in]   idGroup_cen    SyncPwm group ID
 * \param[in]   idOut_cen      output ID within the given group
 * \param[in]   swtMode_cen    new mode of the selected output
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
Std_ReturnType rba_Gtm_SyncPwm_SetChMode(rba_Gtm_SyncPwm_Id_ten    const idGroup_cen,
                                         rba_Gtm_SyncPwm_OutId_ten const idOut_cen,
                                         rba_Gtm_SyncPwm_Mode_ten  const swtMode_cen)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    Std_ReturnType                 stRet = E_NOT_OK;
    rba_Gtm_SyncPwm_tst const*     dataCfg_pcst;
    rba_Gtm_TimId_ten              idTim_en;
    rba_Gtm_AtomId_ten             idAtom_en;
    rba_Gtm_McsId_ten              idMcsChan_en;
    rba_Gtm_SyncPwm_Mode_ten       stModeOut_en;
    uint8                          numTim_u8;
    uint8                          numTimCh_u8;
    uint8                          numMcs_u8;
    uint8                          numMcsCh_u8;
    uint8                          numAtom_u8;
    uint8                          numAtomCh_u8;
    rba_Gtm_SyncPwm_Lut_tst const* ptrOutLut_pcst = &rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_cen];

    // check for valid group and output ID
    if ( (idGroup_cen < RBA_GTM_NUM_SYNCPWMS_E) && (idOut_cen < RBA_GTM_NUM_SYNCPWMOUT_E) )
    {
        // get data pointer depending on group and Pb variant
        dataCfg_pcst = &rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][idGroup_cen];
        // check if group and/or output are configured in current Pb variant
        if ( (dataCfg_pcst->dataTim_pst != NULL_PTR) && (ptrOutLut_pcst->dataOut_pst != NULL_PTR) )
        {
            // get current group mode
            rba_Gtm_SyncPwm_Mode_ten swtGroupMode_en = dataCfg_pcst->dataTim_pst->swtModeCurr_en;
            // get TIM channel ID
            idTim_en = dataCfg_pcst->idxTim_en;
            // get TIM indices
            stRet = rba_Gtm_GetTimIdx(idTim_en, &numTim_u8, &numTimCh_u8);
            // switching a channel to SYNC (SYNCINT) while another is in SYNCINT (SYNC) is not possible
            // because conflicting TIM CTRL settings would be necessary
            if ( (  ((swtMode_cen == RBA_GTM_SYNCPWM_MODE_SYNC_E)    && (swtGroupMode_en == RBA_GTM_SYNCPWM_MODE_SYNCINT_E))
                 || ((swtMode_cen == RBA_GTM_SYNCPWM_MODE_SYNCINT_E) && (swtGroupMode_en == RBA_GTM_SYNCPWM_MODE_SYNC_E))
                 )
                 ||
                 (stRet == E_NOT_OK)
               )
            {
                return stRet;
            }

            // check for requested modes
            switch (swtMode_cen)
            {
                case RBA_GTM_SYNCPWM_MODE_DSBL_E:
                {
                    // disable the requested output, neither touch the TIM nor the other outputs
                    // get current mode of output
                    stModeOut_en = rba_Gtm_SyncPwm_Out_ast[idOut_cen].stModeOut_en;
                    stRet = E_OK;
                    // if mode is already RBA_GTM_SYNCPWM_MODE_DSBL_E do nothing
                    if ( stModeOut_en != RBA_GTM_SYNCPWM_MODE_DSBL_E )
                    {
                        // get MCS & ATOM ID
                        idMcsChan_en = ptrOutLut_pcst->idMcsChan_en;
                        idAtom_en    = ptrOutLut_pcst->idAtom_en;
                        // get MCS & ATOM indices, check return value
                        stRet |= rba_Gtm_GetMcsIdx(idMcsChan_en, &numMcs_u8, &numMcsCh_u8);
                        stRet |= rba_Gtm_GetAtomIdx(idAtom_en, &numAtom_u8, &numAtomCh_u8);
                        // break if resolving fails, returning E_NOT_OK
                        if (stRet != E_OK)
                        {
                            break;
                        }
                        // disable MCS channel (there is a channel reset before it is used again)
                        GTM.MCS[numMcs_u8].CH[numMcsCh_u8].CTRL &= ~0x1uL;
                        // disable & clear any possible notifications
                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].IRQ_EN     = 0x0;
                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].IRQ_NOTIFY = 0x3;
                        // clear notification status
                        rba_Gtm_SyncPwm_Out_ast[idOut_cen].stNotif_en = rba_Gtm_SyncPwm_ChNotif_None_e;
                        // set CTRL register to get the correct idle output level (bit SL)
                        // MODE       = 10b (SOMP)
                        // ARU_EN     = 0
                        // SL         = x    (according to 'Polarity' configuration)
                        // CLK_SRC_SR = 2    (for selection of clock 2 (2,5 MHz))
                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].CTRL =
                        0x2002uL | ((uint32)(ptrOutLut_pcst->stSl_u8) << RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS);
                        GTM.ATOM[numAtom_u8].AGC.ENDIS_STAT = 0x1uL << RBA_GTM_XOM_CALC_ENDIS_STAT_ENDIS_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                        // set new mode for this output
                        rba_Gtm_SyncPwm_Out_ast[idOut_cen].stModeOut_en = RBA_GTM_SYNCPWM_MODE_DSBL_E;
                    }
                    break;
                }
                case RBA_GTM_SYNCPWM_MODE_ASYNC_E:
                {
                    // desired mode is ASYNC:
                    // - do not change TIM configuration
                    // - switch output ATOM to SOMP mode
                    // get MCS & ATOM ID
                    idMcsChan_en = ptrOutLut_pcst->idMcsChan_en;
                    idAtom_en    = ptrOutLut_pcst->idAtom_en;
                    stModeOut_en = rba_Gtm_SyncPwm_Out_ast[idOut_cen].stModeOut_en;
                    stRet = E_OK;
                    // if mode is already RBA_GTM_SYNCPWM_MODE_ASYNC_E do nothing
                    if (stModeOut_en != RBA_GTM_SYNCPWM_MODE_ASYNC_E)
                    {
                        // resolve MCS & ATOM indices, check return value
                        stRet |= rba_Gtm_GetMcsIdx(idMcsChan_en, &numMcs_u8, &numMcsCh_u8);
                        stRet |= rba_Gtm_GetAtomIdx(idAtom_en, &numAtom_u8, &numAtomCh_u8);
                        // break if resolving fails, returning E_NOT_OK
                        if (stRet != E_OK)
                        {
                            break;
                        }
                        // disable MCS channel (there is a channel reset before it is used again)
                        GTM.MCS[numMcs_u8].CH[numMcsCh_u8].CTRL &= ~0x1uL;
                        // disable ATOM update & channel (not affected by channel reset!)
                        GTM.ATOM[numAtom_u8].AGC.ENDIS_STAT = 0x1uL << RBA_GTM_XOM_CALC_ENDIS_STAT_ENDIS_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                        // configure ATOM to SOMP mode for ASYN operation
                        // MODE       = 10b (SOMP)
                        // ARU_EN     = 0
                        // SL         = x    (according to 'Polarity' configuration)
                        // CLK_SRC_SR = 2    (for selection of clock 2 (2,5 MHz))
                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].CTRL =
                                              0x2002uL | ((uint32)(ptrOutLut_pcst->stSl_u8) << RBA_REG_GTM_ATOMx_CHy_CTRL_SL_POS);
                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].SR0 = rba_Gtm_Clk2Us2Ticks(ptrOutLut_pcst->dataOut_pst->tiPerUs_u32);
                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].SR1 = rba_Gtm_Clk2Us2Ticks(ptrOutLut_pcst->dataOut_pst->tiPlsUs_u32);
                        // don't need to restore RDADDR register which is cleared by reset because no ARU connection in async
//                            GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].RDADDR = dataMcs_pst->adrAruAtomWrite >> 5;
                        // restore IRQ mode settings which are also cleared by reset
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].IRQ_MODE = 0x2;
#endif
                        // enable channel & output
                        GTM.ATOM[numAtom_u8].AGC.GLB_CTRL   = 0x2uL << RBA_GTM_XOM_CALC_GLB_CTRL_UPEN_CTRL_POS(numAtomCh_u8,    RBA_GTM_SWT_ATOM);
                        GTM.ATOM[numAtom_u8].AGC.OUTEN_STAT = 0x2uL << RBA_GTM_XOM_CALC_OUTEN_STAT_OUTEN_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                        GTM.ATOM[numAtom_u8].AGC.ENDIS_STAT = 0x2uL << RBA_GTM_XOM_CALC_ENDIS_STAT_ENDIS_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                        // set new mode for this output
                        rba_Gtm_SyncPwm_Out_ast[idOut_cen].stModeOut_en = RBA_GTM_SYNCPWM_MODE_ASYNC_E;
                    }
                    break;
                }
                case RBA_GTM_SYNCPWM_MODE_SYNC_E:
                {
                    stRet = E_OK;
                    // desired mode is SYNC:
                    // - this requires the TIM to be active (ARU routing on)
                    // - switch output ATOM to SOMC mode
                    // - enable MCS channel
                    // get current mode of output
                    stModeOut_en = rba_Gtm_SyncPwm_Out_ast[idOut_cen].stModeOut_en;
                    // if mode is already RBA_GTM_SYNCPWM_MODE_SYNC_E do nothing
                    if ( stModeOut_en != RBA_GTM_SYNCPWM_MODE_SYNC_E )
                    {
                        uint8                   numSpan_u8;
                        rba_Gtm_SyncPwmMcs_tst* dataMcs_pst;
                        // get MCS & ATOM ID
                        idAtom_en    = ptrOutLut_pcst->idAtom_en;
                        idMcsChan_en = ptrOutLut_pcst->idMcsChan_en;
                        // resolve MCS & ATOM indices, check return value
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
                        // break if resolving fails, returning E_NOT_OK
                        if (stRet != E_OK)
                        {
                            break;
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
                        // shift right by 4 because the read address is located starting with bit 4
                        // The lower four bits are the MCS internal write address of the MCS write channel
                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].RDADDR = dataMcs_pst->adrAruAtomWrite >> 5u;
                        // restore IRQ mode settings which are also cleared by reset
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
                        GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].IRQ_MODE = 0x2;
#endif
                        // reset span counter in MCS RAM
                        numSpan_u8 = ptrOutLut_pcst->numSpan_u8;
                        dataMcs_pst->numSpan = ((uint32)numSpan_u8 << 24u) | (numSpan_u8 - 1u);
                        // copy current pulse width setting to MCS RAM to start with most recent value
                        dataMcs_pst->tiPlsTicks = rba_Gtm_Clk2Us2Ticks(ptrOutLut_pcst->dataOut_pst->tiPlsUs_u32);
                        // enable MCS channel
                        GTM.MCS[numMcs_u8].CH[numMcsCh_u8].CTRL = 0x1;
                        // enable channel & output
                        GTM.ATOM[numAtom_u8].AGC.OUTEN_STAT = 0x2uL << RBA_GTM_XOM_CALC_OUTEN_STAT_OUTEN_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                        GTM.ATOM[numAtom_u8].AGC.ENDIS_STAT = 0x2uL << RBA_GTM_XOM_CALC_ENDIS_STAT_ENDIS_STAT_POS(numAtomCh_u8, RBA_GTM_SWT_ATOM);
                        // clear notification status
                        rba_Gtm_SyncPwm_Out_ast[idOut_cen].stNotif_en = rba_Gtm_SyncPwm_ChNotif_None_e;
                        // set new mode for this output
                        rba_Gtm_SyncPwm_Out_ast[idOut_cen].stModeOut_en = RBA_GTM_SYNCPWM_MODE_SYNC_E;
                    }
                    // check TIM status, if this is the first channel to be switched to SYNC then enable TIM
                    if ( swtGroupMode_en != RBA_GTM_SYNCPWM_MODE_SYNC_E )
                    {
                        // connect the TIM input to PortPin
                        // set input to 'TIM_IN' (MODE = 0 = 01b, VAL = 0 = 01b)
                        GTM.TIM[numTim_u8].GC.IN_SRC = 0x5uL << (numTimCh_u8 * 4);
                        // configure TIM with enabled ARU routing
                        // take the CRTL value from rba_Gtm_SyncPwm_acst to cover both filter and non-filter configurations
                        // without runtime overhead here
                        GTM.TIM[numTim_u8].CH[numTimCh_u8].CTRL = rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][idGroup_cen].regTimCtrl_u32;
                        // set new mode in input structure
                        dataCfg_pcst->dataTim_pst->swtModeCurr_en = swtMode_cen;
                    }
                    break;
                }
                case RBA_GTM_SYNCPWM_MODE_SYNCINT_E:
                {
                    stRet = E_OK;
                    // desired mode is SYNCINT:
                    // - this requires the TIM to be active (ARU routing on)
                    // - switch output ATOM to SOMC mode
                    // - enable MCS channel
                    // get current mode of output
                    stModeOut_en = rba_Gtm_SyncPwm_Out_ast[idOut_cen].stModeOut_en;

                    // if channel mode is already RBA_GTM_SYNCPWM_MODE_SYNCINT_E do nothing
                    if ( stModeOut_en != RBA_GTM_SYNCPWM_MODE_SYNCINT_E )
                    {
                        uint8                   numSpan_u8;
                        rba_Gtm_SyncPwmMcs_tst* dataMcs_pst;
                        // when switching to SYNCINT from any other mode the TIM input has to be prepared before
                        // the ATOMs to prevent unintended events by input level changes
                        // if the group is already in SYNCINT (i.e. any other channel is so) then skip this
                        if ( swtGroupMode_en != RBA_GTM_SYNCPWM_MODE_SYNCINT_E )
                        {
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
                        }
                        // get MCS & ATOM ID
                        idAtom_en    = ptrOutLut_pcst->idAtom_en;
                        idMcsChan_en = ptrOutLut_pcst->idMcsChan_en;
                        // resolve MCS & ATOM indices, check return value
                        stRet |= rba_Gtm_GetMcsIdx(idMcsChan_en, &numMcs_u8, &numMcsCh_u8);
                        /* MR12 RULE 11.5 VIOLATION: void pointers are used as pointers to different structure types */
                        stRet |= rba_Gtm_GetPtrToMcsVars(idMcsChan_en, (void*)&dataMcs_pst);
                        stRet |= rba_Gtm_GetAtomIdx(idAtom_en, &numAtom_u8, &numAtomCh_u8);
                        // reset MCS channel to prepare restart
#if (MCU_RB_MACHINE_DEV == MCU_RB_ST_UC1_DEV3PLUS_ALL)
                        GTM.MCS[numMcs_u8].GC.RESET = 0x1uL << numMcsCh_u8;
#else
                        GTM.MCS[numMcs_u8].GC.RST = 0x1uL << numMcsCh_u8;
#endif
                        // after channel reset restore R5, do not restore
                        // - r7 because no stack is used
                        // - IRQ_MODE because no interrupt is triggered
                        stRet |= rba_Gtm_GetMcsChVarOffs(idMcsChan_en, &GTM.MCS[numMcs_u8].CH[numMcsCh_u8].R5);
                        // break if resolving fails, returning E_NOT_OK
                        if (stRet != E_OK)
                        {
                            break;
                        }
                        // disable ATOM update & channel (not affected by channel reset!)
                        GTM.ATOM[numAtom_u8].AGC.GLB_CTRL   = 0x1uL << RBA_GTM_XOM_CALC_GLB_CTRL_UPEN_CTRL_POS(numAtomCh_u8,    RBA_GTM_SWT_ATOM);
                        // disabling the ATOM will freeze its output level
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
                        rba_Gtm_SyncPwm_Out_ast[idOut_cen].stNotif_en = rba_Gtm_SyncPwm_ChNotif_None_e;
                        // set new mode for this output
                        rba_Gtm_SyncPwm_Out_ast[idOut_cen].stModeOut_en = swtMode_cen;
                    }
                    // check TIM status, if this is the first channel to be switched to SYNCINT then enable TIM
                    // if the group is already in SYNCINT (i.e. any other channel is so) then skip this
                    if ( swtGroupMode_en != RBA_GTM_SYNCPWM_MODE_SYNCINT_E )
                    {
                        // configure TIM with enabled ARU routing and enabled TDU
                        // filter can be left disabled as no external event is triggering an ISR here
                        // TIM_EN    = 1
                        // TIM_MODE  = 010b (TIEM)
                        // ARU_EN    = 1
                        // GPR0_SEL  = 0
                        // GPR1_SEL  = 0
                        // DSL       = 0
                        // TOCTRL    = 10b
                        GTM.TIM[numTim_u8].CH[numTimCh_u8].CTRL = 0x80000025uL;
                        // set new mode in input structure
                        dataCfg_pcst->dataTim_pst->swtModeCurr_en = swtMode_cen;
                    }
                    break;
                }
                default:
                {
                    // wrong mode selection, nothing to do
                    stRet = E_NOT_OK;
                    break;
                }
            // end: switch (swtMode_cen)
            }
            // when switching an output away from SYNC/SYNCINT check if the TIM can be disabled
            // therefore check if there is an(other) output left which is in SYNC mode
            // do this only if we did not just enable a SYNC output ...
            if (  (swtMode_cen != RBA_GTM_SYNCPWM_MODE_SYNC_E)
               && (swtMode_cen != RBA_GTM_SYNCPWM_MODE_SYNCINT_E)
               && (stRet == E_OK)
               )
            {
                uint8_least i;
                uint8_least Marker_qu8 = 0;
                // get number of outputs of this group
                uint8 numOutMax_u8 = dataCfg_pcst->numOuts_u8;
                // loop through all outputs
                for (i = 0; i < numOutMax_u8; i++)
                {
                    // check if output is active in current Pb variant
                    if (dataCfg_pcst->dataAtom_pacpst[i] != NULL_PTR)
                    {
                        // get OUT ID
                        rba_Gtm_SyncPwm_OutId_ten idOut_en = dataCfg_pcst->dataAtom_pacpst[i]->idOut_cen;
                        stModeOut_en                       = rba_Gtm_SyncPwm_Out_ast[idOut_en].stModeOut_en;
                        // check mode
                        if (  (stModeOut_en == RBA_GTM_SYNCPWM_MODE_SYNC_E)
                           || (stModeOut_en == RBA_GTM_SYNCPWM_MODE_SYNCINT_E)
                           )
                        {
                            // if a single SYNC/SYNXINT output is found the TIM shall not be touched
                            Marker_qu8 = 1;
                            break;
                        }
                    }
                }
                // if Marker_qu8 is != 0 there is nothing to do
                if (Marker_qu8 == 0u)
                {
                    // set new mode in input structure
                    dataCfg_pcst->dataTim_pst->swtModeCurr_en = RBA_GTM_SYNCPWM_MODE_DSBL_E;
                    // disable TIM channel
                    // TIM_EN    = 0
                    // TIM_MODE  = 010b (TIEM)
                    // ARU_EN    = 0
                    GTM.TIM[numTim_u8].CH[numTimCh_u8].CTRL = 0x0004;
                    // disable interrupts
                    GTM.TIM[numTim_u8].CH[numTimCh_u8].IRQ_EN = 0x0;
                    dataCfg_pcst->dataTim_pst->swtIrq_b       = FALSE;
                }
            }
        }
    }
    return stRet;
#else
    (void) idGroup_cen;
    (void) idOut_cen;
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
