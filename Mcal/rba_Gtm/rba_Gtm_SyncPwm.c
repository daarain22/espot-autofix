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
Std_ReturnType rba_Gtm_SyncPwm_ClrIrq(rba_Gtm_SyncPwm_Id_ten const idGroup_cen)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    Std_ReturnType stRet = E_OK;
    // check for valid group ID
    if ( idGroup_cen < RBA_GTM_NUM_SYNCPWMS_E )
    {
        rba_Gtm_SyncPwm_tst const* dataCfg_pcst = &rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][idGroup_cen];
        rba_Gtm_TimId_ten          idTim_en     = dataCfg_pcst->idxTim_en;
        // clear interrupt by setting NEWVAL and TODET bit
        stRet = rba_Gtm_SetTimReg(idTim_en,
                                  RBA_GTM_TIM_CH_IRQ_NOTIFY,
                                  (  (0x1uL << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_NEWVAL_POS)
                                  |  (0x1uL << RBA_REG_GTM_TIMx_CHy_IRQ_NOTIFY_TODET_POS)
                                  )
                                 );
    }
    else
    {
        stRet = E_NOT_OK;
    }
    return stRet;
#else
    (void) idGroup_cen;
    return E_NOT_OK;
#endif
}

Std_ReturnType rba_Gtm_SyncPwm_EnblIrq(rba_Gtm_SyncPwm_Id_ten const idGroup_cen)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    Std_ReturnType stRet = E_OK;
    // check for valid group ID
    if ( idGroup_cen < RBA_GTM_NUM_SYNCPWMS_E )
    {
        rba_Gtm_SyncPwm_tst const* dataCfg_pcst = &rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][idGroup_cen];
        rba_Gtm_TimId_ten          idTim_en     = dataCfg_pcst->idxTim_en;
        // set IRQ_EN bits according to operation mode
        if (dataCfg_pcst->dataTim_pst->swtModeCurr_en == RBA_GTM_SYNCPWM_MODE_SYNC_E)
        {
            // set NEWVAL bit to activate interrupt generation
            stRet = rba_Gtm_SetTimReg(idTim_en,
                                      RBA_GTM_TIM_CH_IRQ_EN,
                                      (0x1u << RBA_REG_GTM_TIMx_CHy_IRQ_EN_NEWVAL_IRQ_EN_POS)
                                     );
            // set IRQ state
            dataCfg_pcst->dataTim_pst->swtIrq_b = TRUE;
        }
        else if (dataCfg_pcst->dataTim_pst->swtModeCurr_en == RBA_GTM_SYNCPWM_MODE_SYNCINT_E)
        {
            // set TOUT bit to activate interrupt generation
            stRet = rba_Gtm_SetTimReg(idTim_en,
                                      RBA_GTM_TIM_CH_IRQ_EN,
                                      (0x1u << RBA_REG_GTM_TIMx_CHy_IRQ_EN_TODET_IRQ_EN_POS)
                                     );
            // set IRQ state
            dataCfg_pcst->dataTim_pst->swtIrq_b = TRUE;
        }
        else
        {
            // if none of the synchronous modes is currently enabled no IRQ_EN bit can be set
        }
    }
    else
    {
        stRet = E_NOT_OK;
    }
    return stRet;
#else
    (void) idGroup_cen;
    return E_NOT_OK;
#endif
}

Std_ReturnType rba_Gtm_SyncPwm_DsblIrq(rba_Gtm_SyncPwm_Id_ten const idGroup_cen)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    Std_ReturnType stRet = E_OK;
    // check for valid group ID
    if ( idGroup_cen < RBA_GTM_NUM_SYNCPWMS_E )
    {
        rba_Gtm_SyncPwm_tst const* dataCfg_pcst = &rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][idGroup_cen];
        rba_Gtm_TimId_ten          idTim_en     = dataCfg_pcst->idxTim_en;
        // set IRQ state
        dataCfg_pcst->dataTim_pst->swtIrq_b = FALSE;
        // clear NEWVAL or TOUT bit to disable interrupt generation
        stRet = rba_Gtm_SetTimReg(idTim_en, RBA_GTM_TIM_CH_IRQ_EN, 0x0);
    }
    else
    {
        stRet = E_NOT_OK;
    }
    return stRet;
#else
    (void) idGroup_cen;
    return E_NOT_OK;
#endif
}

Std_ReturnType rba_Gtm_SyncPwm_EnblChNotif(rba_Gtm_SyncPwm_Id_ten      const idGroup_cen,
                                           rba_Gtm_SyncPwm_OutId_ten   const idOut_cen,
                                           rba_Gtm_SyncPwm_ChNotif_ten const swtEdge_cen)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    Std_ReturnType stRet = E_NOT_OK;
    rba_Gtm_SyncPwm_Out_tst* dataOut_pst;
    // check for valid group and output ID
    if ( (idGroup_cen < RBA_GTM_NUM_SYNCPWMS_E) && (idOut_cen < RBA_GTM_NUM_SYNCPWMOUT_E) )
    {
        // get and check pointer to output runtime structure
        dataOut_pst = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_cen].dataOut_pst;
        if (dataOut_pst != NULL_PTR)
        {
            // get ATOM channel ID & indices
            rba_Gtm_AtomId_ten idAtom_en;
            uint8              idxMod_u8;
            uint8              idxCh_u8;
            idAtom_en = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_cen].idAtom_en;
            // resolve ATOM
            if ( E_OK == rba_Gtm_GetAtomIdx(idAtom_en, &idxMod_u8, &idxCh_u8) )
            {
                stRet = E_OK;
                // action sequence depends on swtEdge_cen
                if (swtEdge_cen == rba_Gtm_SyncPwm_ChNotif_None_e)
                {
                    // disable trigger
                    GTM.ATOM[idxMod_u8].CH[idxCh_u8].IRQ_EN     = (uint32)(swtEdge_cen);
                    // clear possibly pending requests
                    GTM.ATOM[idxMod_u8].CH[idxCh_u8].IRQ_NOTIFY = 3uL;
                }
                else
                {
                    // clear possibly pending requests
                    GTM.ATOM[idxMod_u8].CH[idxCh_u8].IRQ_NOTIFY = 3uL;
                    // enable trigger
                    GTM.ATOM[idxMod_u8].CH[idxCh_u8].IRQ_EN     = (uint32)(swtEdge_cen);
                }
                // store notification status
                dataOut_pst->stNotif_en = swtEdge_cen;
            }
        }
    }
    return stRet;
#else
    (void) idGroup_cen;
    (void) idOut_cen;
    (void) swtEdge_cen;
    return E_NOT_OK;
#endif
}



/**
 ***************************************************************************************************
 * \brief Function to set the delay of a SyncPwm output
 *
 * The delay can be set individually for each SyncPwm output. It has only effect in SYNC mode but
 * can be set at any time. When set in ASYNC mode it gets active after switching in SYNC mode.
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
Std_ReturnType rba_Gtm_SyncPwm_SetChDly(rba_Gtm_SyncPwm_Id_ten    const idGroup_cen,
                                        rba_Gtm_SyncPwm_OutId_ten const idOut_cen,
                                        uint32                          tiDlyUs_u32)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    Std_ReturnType           stRet = E_OK;
    rba_Gtm_McsId_ten        idMcsChan_en;
    rba_Gtm_SyncPwmMcs_tst*  dataMcs_pst;
    rba_Gtm_SyncPwm_Out_tst* dataOut_pst;
    (void) idGroup_cen;
    // check for valid group and output ID
    if ( idOut_cen < RBA_GTM_NUM_SYNCPWMOUT_E )
    {
        // get and check pointer to output runtime structure
        // take pointer from rba_Gtm_SyncPwm_Lut_acst to check Pb var configuration
        // rather than directly accessing rba_Gtm_SyncPwm_Out_ast[idOut_cen]
        dataOut_pst = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_cen].dataOut_pst;
        if (dataOut_pst != NULL_PTR)
        {
            // get MCS channel id
            idMcsChan_en = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_cen].idMcsChan_en;
            /* MR12 RULE 11.5 VIOLATION: void pointers are used as pointers to different structure types */
            // get pointer to MCS channel data RAM
            stRet = rba_Gtm_GetPtrToMcsVars(idMcsChan_en, (void*)&dataMcs_pst);
            // limit delay to 10us, lower values are not feasible due to MCS runtime
            if (tiDlyUs_u32 < 10uL)
            {
                tiDlyUs_u32 = 10uL;
            }
            // write delay in timer ticks
            dataMcs_pst->tiDlyTicks = rba_Gtm_Clk2Us2Ticks(tiDlyUs_u32);
            // store delay to output structure
            dataOut_pst->tiDlyUs_u32 = tiDlyUs_u32;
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
    (void) idOut_cen;
    (void) tiDlyUs_u32;
    return E_NOT_OK;
#endif
}


/**
 ***************************************************************************************************
 * \brief ATOM register read function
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
Std_ReturnType rba_Gtm_SyncPwm_SetChPls(rba_Gtm_SyncPwm_Id_ten    const idGroup_cen,
                                        rba_Gtm_SyncPwm_OutId_ten const idOut_cen,
                                        uint32                    const tiPlsUs_cu32)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    Std_ReturnType             stRet = E_OK;
    rba_Gtm_AtomId_ten         idAtom_en;
    uint8                      idxAtomMod_u8;
    uint8                      idxAtomCh_u8;
    rba_Gtm_McsId_ten          idMcsChan_en;
    rba_Gtm_SyncPwmMcs_tst*    dataMcs_pst;
    rba_Gtm_SyncPwm_Out_tst*   dataOut_pst;
    rba_Gtm_SyncPwm_Mode_ten   swtMode_en;
    uint32                     tiPlsTicks_u32;

    // check if 100% pulse is required
    if (tiPlsUs_cu32 == 0xFFFFFFFFu)
    {
        tiPlsTicks_u32 = 0x1000000;
    }
    else
    {
        tiPlsTicks_u32 = rba_Gtm_Clk2Us2Ticks(tiPlsUs_cu32);
        // avoid 24 bit overflow
        if (tiPlsTicks_u32 > 0xFFFFFFu)
        {
            tiPlsTicks_u32 = 0xFFFFFF;
        }
    }

    // check for valid group and output ID
    if ( (idGroup_cen < RBA_GTM_NUM_SYNCPWMS_E) && (idOut_cen < RBA_GTM_NUM_SYNCPWMOUT_E) )
    {
        // get and check pointer to output runtime structure
        // take pointer from rba_Gtm_SyncPwm_Lut_acst to check Pb var configuration (!= NULL_PTR)
        // rather than directly accessing rba_Gtm_SyncPwm_Out_ast[idOut_cen]
        dataOut_pst = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_cen].dataOut_pst;
        if (dataOut_pst != NULL_PTR)
        {
            // read current mode of the given output
            swtMode_en   = dataOut_pst->stModeOut_en;
            // get ATOM channel ID
            idAtom_en    = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_cen].idAtom_en;
            // get MCS channel ID
            idMcsChan_en = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_cen].idMcsChan_en;
            /* MR12 RULE 11.5 VIOLATION: void pointers are used as pointers to different structure types */
            // get pointer to MCS channel data RAM & ATOm indices
            stRet       |= rba_Gtm_GetPtrToMcsVars(idMcsChan_en, (void*)&dataMcs_pst);
            stRet       |= rba_Gtm_GetAtomIdx(idAtom_en, &idxAtomMod_u8, &idxAtomCh_u8);
            // do nothing is something went wrong
            if ( stRet == E_OK )
            {
                // write pulse duration to buffer
                dataOut_pst->tiPlsUs_u32 = tiPlsUs_cu32;
                // check current status, SYNC or ASYNC
                if (swtMode_en == RBA_GTM_SYNCPWM_MODE_ASYNC_E)
                {
                    // now set new value to SR1
                    GTM.ATOM[idxAtomMod_u8].AGC.GLB_CTRL         = 0x1uL << ((idxAtomCh_u8 * 2u) + 16u);
                    GTM.ATOM[idxAtomMod_u8].CH[idxAtomCh_u8].SR1 = tiPlsTicks_u32;
                    GTM.ATOM[idxAtomMod_u8].AGC.GLB_CTRL         = 0x2uL << ((idxAtomCh_u8 * 2u) + 16u);
                }
                else
                {
                    // write new values to MCS buffer (this is done to prepare switching to SYNC or SYNCINT)
                    dataMcs_pst->tiPlsTicks = tiPlsTicks_u32;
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
    (void) idOut_cen;
    (void) tiPlsUs_cu32;
    return E_NOT_OK;
#endif
}

/**
 ***************************************************************************************************
 * \brief Set period of a SyncPwm output for async operation mode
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
Std_ReturnType rba_Gtm_SyncPwm_SetChPer(rba_Gtm_SyncPwm_Id_ten    const idGroup_cen,
                                        rba_Gtm_SyncPwm_OutId_ten const idOut_cen,
                                        uint32                    const tiPerUs_cu32)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    Std_ReturnType             stRet = E_OK;
    rba_Gtm_AtomId_ten         idAtom_en;
    rba_Gtm_SyncPwm_Out_tst*   dataOut_pst;
    rba_Gtm_SyncPwm_Mode_ten   swtMode_en;
    uint8                      idxAtomMod_u8;
    uint8                      idxAtomCh_u8;
    // check for valid group and output ID
    if ( (idGroup_cen < RBA_GTM_NUM_SYNCPWMS_E) && (idOut_cen < RBA_GTM_NUM_SYNCPWMOUT_E) )
    {
        // get and check pointer to output runtime structure
        // take pointer from rba_Gtm_SyncPwm_Lut_acst to check Pb var configuration (!= NULL_PTR)
        // rather than directly accessing rba_Gtm_SyncPwm_Out_ast[idOut_cen]
        dataOut_pst = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_cen].dataOut_pst;
        if (dataOut_pst != NULL_PTR)
        {
            // read current mode of the given output
            swtMode_en  = dataOut_pst->stModeOut_en;
            // get ATOM ID
            idAtom_en = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_cen].idAtom_en;
            // resolve module and channel number
            stRet |= rba_Gtm_GetAtomIdx(idAtom_en, &idxAtomMod_u8, &idxAtomCh_u8);
            // do nothing if resolving failed
            if ( stRet == E_OK )
            {
                // write period to output structure (regardless the mode)
                dataOut_pst->tiPerUs_u32 = tiPerUs_cu32;
                // set period in GTM in ASYNC case
                if ( swtMode_en == RBA_GTM_SYNCPWM_MODE_ASYNC_E )
                {
                    // set new values directly to SR0 register
                    GTM.ATOM[idxAtomMod_u8].AGC.GLB_CTRL         = 0x1uL << ((idxAtomCh_u8 * 2u) + 16u);
                    GTM.ATOM[idxAtomMod_u8].CH[idxAtomCh_u8].SR0 = rba_Gtm_Clk2Us2Ticks(tiPerUs_cu32);
                    GTM.ATOM[idxAtomMod_u8].AGC.GLB_CTRL         = 0x2uL << ((idxAtomCh_u8 * 2u) + 16u);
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
    (void) idOut_cen;
    (void) tiPerUs_cu32;
    return E_NOT_OK;
#endif
}

Std_ReturnType rba_Gtm_SyncPwm_SetSyncIntPer(rba_Gtm_SyncPwm_Id_ten const idGroup_cen,
                                             uint32                       tiPerUs_u32)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    Std_ReturnType             stRet = E_OK;
    rba_Gtm_TimId_ten          idTim_en;
    uint8                      idxTimMod_u8;
    uint8                      idxTimCh_u8;
    // check for valid group and output ID
    if ( idGroup_cen < RBA_GTM_NUM_SYNCPWMS_E )
    {
        uint32 tiTo_u32;
        // get TIM channel ID
        idTim_en = rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][idGroup_cen].idxTim_en;
        // get TIM indices, check return value
        if (E_OK == rba_Gtm_GetTimIdx(idTim_en, &idxTimMod_u8, &idxTimCh_u8))
        {
            // limit time to 15937 us because timeout counter limitation (8 bit @ 16 kHz = 15937 us )
            if (tiPerUs_u32 > 15937u)
            {
                tiPerUs_u32 = 15937;
            }
            rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][idGroup_cen].dataTim_pst->tiSyncIntUs_u32 = tiPerUs_u32;
            // calculate timeout counter, limit to bitfield size
            tiTo_u32 = ((tiPerUs_u32 * RBA_GTM_GCLK_F_MHZ) + (RBA_GTM_CLK6_DIV/2u)) / RBA_GTM_CLK6_DIV;
            // subtract 1 (see manual!) but avoid values < 0
            if (tiTo_u32 > 0u)
            {
                tiTo_u32 -= 1u;
            }
            // limit to maximum bitfield value
            if (tiTo_u32 > 0xFFu)
            {
                tiTo_u32 = 0xFF;
            }
            // set TIM timeout counter to most recent period
            // when switching to SYNCINT the latest period serves as internal event period
            //
            //                     tiUs_u32 * RBA_GTM_GCLK_F_MHZ
            //     numTicks_u32 = -------------------------------
            //                           RBA_GTM_CLK6_DIV
            //
            GTM.TIM[idxTimMod_u8].CH[idxTimCh_u8].TDUV = (6uL << RBA_REG_GTM_TIMx_CHy_TDUV_TCS_POS) |
                                                         (tiTo_u32 << RBA_REG_GTM_TIMx_CHy_TDUV_TOV_POS);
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
    (void) tiPerUs_u32;
    return E_NOT_OK;
#endif
}




/**
 ***************************************************************************************************
 * \brief Read timestamp captured at configured input edge
 *
 * From here on you can describe the details of the function. You can use more than one line
 *
 * \param[in]       idGroup_cen    SyncPwm group identifier
 * \param[out]      tiStamp_pu32   pointer to the location where the timestamp shall be stored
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
Std_ReturnType rba_Gtm_SyncPwm_GetGroupTimeStamp(rba_Gtm_SyncPwm_Id_ten const idGroup_cen,
                                                 uint32 *               const tiStamp0_pu32,
                                                 uint32 *               const tiStamp1_pu32)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    Std_ReturnType             stRet = E_OK;
    rba_Gtm_SyncPwm_tst const* dataCfg_pcst;
    rba_Gtm_TimId_ten          idTim_en;
    uint32                     regGprX_u32;
    // check for valid group ID
    if ( idGroup_cen < RBA_GTM_NUM_SYNCPWMS_E )
    {
        // get data pointers depending on group and Pb variant
        dataCfg_pcst = &rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][idGroup_cen];
        // get TIM channel ID
        idTim_en = dataCfg_pcst->idxTim_en;
        // check for NULL_PTR
        if (tiStamp0_pu32 != NULL_PTR)
        {
            // read TIM GPR0 capture register
            stRet |= rba_Gtm_GetTimReg (idTim_en, RBA_GTM_TIM_CH_GPR0, &regGprX_u32);
            // mask lower 24 bit, write timestamp to desired location
            if (stRet == E_OK)
            {
                *tiStamp0_pu32 = (regGprX_u32 & RBA_GTM_MAX_TIM_TICKS);
            }
        }
        // check for NULL_PTR
        if (tiStamp1_pu32 != NULL_PTR)
        {
            // read TIM GPR1 capture register
            stRet |= rba_Gtm_GetTimReg (idTim_en, RBA_GTM_TIM_CH_GPR1, &regGprX_u32);
            // mask lower 24 bit, write timestamp to desired location
            if (stRet == E_OK)
            {
                *tiStamp1_pu32 = (regGprX_u32 & RBA_GTM_MAX_TIM_TICKS);
            }
        }
    }
    else
    {
        stRet = E_NOT_OK;
    }
    return stRet;
#else
    (void) idGroup_cen;
    *tiStamp0_pu32 = 0;
    *tiStamp1_pu32 = 0;
    return E_NOT_OK;
#endif
}


Std_ReturnType rba_Gtm_SyncPwm_GetChSpan(rba_Gtm_SyncPwm_Id_ten    const idGroup_cen,
                                         rba_Gtm_SyncPwm_OutId_ten const idOut_cen,
                                         uint8 *                   const numSpan_cpu8)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    Std_ReturnType             stRet = E_NOT_OK;
    rba_Gtm_McsId_ten          idMcsChan_en;
    rba_Gtm_SyncPwmMcs_tst*    dataMcs_pst;
    rba_Gtm_SyncPwm_Out_tst*   dataOut_pst;
    uint32                     regSpan_u32;
    uint8                      numSpanMax_u8;

    // check for valid group and output ID
    if ( (idGroup_cen < RBA_GTM_NUM_SYNCPWMS_E) && (idOut_cen < RBA_GTM_NUM_SYNCPWMOUT_E) )
    {
        // get and check pointer to output runtime structure
        // take pointer from rba_Gtm_SyncPwm_Lut_acst to check Pb var configuration (!= NULL_PTR)
        // rather than directly accessing rba_Gtm_SyncPwm_Out_ast[idOut_cen]
        dataOut_pst = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_cen].dataOut_pst;
        if (dataOut_pst != NULL_PTR)
        {
            // get MCS channel ID
            idMcsChan_en = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_cen].idMcsChan_en;
            /* MR12 RULE 11.5 VIOLATION: void pointers are used as pointers to different structure types */
            // get pointer to MCS channel data RAM & ATOM indices
            stRet        = rba_Gtm_GetPtrToMcsVars(idMcsChan_en, (void*)&dataMcs_pst);
            // do nothing is something went wrong
            if ( stRet == E_OK )
            {
                // get span info from MCS RAM
                regSpan_u32   = dataMcs_pst->numSpan;
                // mask span width
                numSpanMax_u8 = (uint8)((regSpan_u32 & 0xFF000000u) >> 24u);
                // mask current span count
                regSpan_u32   = regSpan_u32 & 0xFFu;
                regSpan_u32++;
                if (regSpan_u32 >= numSpanMax_u8)
                {
                    regSpan_u32 = 0;
                }
                // return value
                *numSpan_cpu8 = (uint8)regSpan_u32;
            }
        }
    }
    return stRet;
#else
    (void) idGroup_cen;
    (void) idOut_cen;
    *numSpan_cpu8 = 0;
    return E_NOT_OK;
#endif
}
#define RBA_GTM_STOP_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"

#define RBA_GTM_START_SEC_CODE_SLOW
#include "rba_Gtm_MemMap.h"
void rba_Gtm_SyncPwm_ProcIni(void)
{
#if (RBA_GTM_NUM_SYNCPWMS > 0)
    uint8_least                i;
    uint8_least                idGroup_qu8;
    rba_Gtm_SyncPwm_OutId_ten  idOut_en;
    rba_Gtm_TimId_ten          idTim_en;
    rba_Gtm_AtomId_ten         idAtom_en;
    rba_Gtm_McsId_ten          idMcs_en;
    rba_Gtm_SyncPwmMcs_tst*    dataMcs_pst;
    rba_Gtm_SyncPwm_tst const* dataCfg_pcst;
    uint8                      numTim_u8;
    uint8                      numTimCh_u8;
    uint8                      numAtom_u8;
    uint8                      numAtomCh_u8;
    uint8                      numOutMax_u8;

    // loop over all configured SyncPwms
    for (idGroup_qu8 = 0; idGroup_qu8 < (uint8_least)RBA_GTM_NUM_SYNCPWMS_E; idGroup_qu8++)
    {
        // get pointer to group config structure
        dataCfg_pcst = &rba_Gtm_SyncPwm_acst[rba_Gtm_idxPbVar][idGroup_qu8];
        // now check if config structure is not a dummy entry
        if (dataCfg_pcst->dataTim_pst != NULL_PTR )
        {
            // get number of outputs
            numOutMax_u8  = dataCfg_pcst->numOuts_u8;
            // get TIM channel ID
            idTim_en = dataCfg_pcst->idxTim_en;
            // get TIM indices, break loop in error case
            if (rba_Gtm_GetTimIdx(idTim_en, &numTim_u8, &numTimCh_u8) == E_NOT_OK)
            {
                /* MISRA RULE 14.5 VIOLATION: continue is used to keep maintainability */
                continue;
            }
            // configure all attached ATOM channels to generate 0 % DC
            for (i = 0; i < numOutMax_u8; i++)
            {
                Std_ReturnType stRet = E_OK;
                uint16         adrBrcOut_u16;
                // check if output is configured in this Pb variant
                if (dataCfg_pcst->dataAtom_pacpst[i] != NULL_PTR)
                {
                    // get ATOM and MCS channel IDs
                    idOut_en  = dataCfg_pcst->dataAtom_pacpst[i]->idOut_cen;
                    idMcs_en  = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_en].idMcsChan_en;
                    idAtom_en = rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_en].idAtom_en;
                    /* MR12 RULE 11.5 VIOLATION: void pointers are used as pointers to different structure types */
                    stRet    |= rba_Gtm_GetPtrToMcsVars(idMcs_en, (void*)&dataMcs_pst);
                    // get ATOM indices
                    stRet |= rba_Gtm_GetAtomIdx(idAtom_en, &numAtom_u8, &numAtomCh_u8);
                    // store status and break if resolving fails
                    dataCfg_pcst->dataAtom_pacpst[i]->stInit = stRet;
                    if (stRet != E_OK)
                    {
                        break;
                    }
                    // set frequency & DC, then trigger update
                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].SR0 = 0x100;
                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].SR1 = 0x0;
                    GTM.ATOM[numAtom_u8].AGC.FUPD_CTRL        = 0x2uL << ((uint32)numAtomCh_u8 << 1u);
                    // take ATOM RDADDR value from MCS RAM
//                    GTM.ATOM[numAtom_u8].CH[numAtomCh_u8].RDADDR = dataMcs_pst->adrAruAtomWrite >> 5;
#if ( RBA_GTM_NUM_BRC_MODULES > 0 )
                    // get BRC output ID to initialise ARU source address in MCS RAM
                    stRet = rba_Gtm_GetBrcOutDestAdr(rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idOut_en].idBrcOut_en, &adrBrcOut_u16);
                    // overwrite read address (which points to TIM) in MCS if BRC is valid
                    if (stRet == E_OK)
                    {
                        // write MCS channel read address (read from BRC, overwrite default TIM address)
                        dataMcs_pst->adrAruTim = adrBrcOut_u16;
                    }
#endif
                    // enable channel (but not the output)
                    GTM.ATOM[numAtom_u8].AGC.ENDIS_STAT = 0x2uL << (numAtomCh_u8 * 2u);
                    // enable output
                    GTM.ATOM[numAtom_u8].AGC.OUTEN_STAT = 0x2uL << (numAtomCh_u8 * 2u);
                }
            }
            // disable TIM channel (like switching the group mode to DSBL)
            // TIM_EN    = 0
            // TIM_MODE  = 010b (TIEM)
            // ARU_EN    = 0
            // DSL       = 0 (falling edge)
            GTM.TIM[numTim_u8].CH[numTimCh_u8].CTRL       = 0x0004;
            // clear possible request
            GTM.TIM[numTim_u8].CH[numTimCh_u8].IRQ_NOTIFY = 0x003F;
            // prepare SYNCINT period (159 equals 10000 us timeout period), select CLK6 input
            GTM.TIM[numTim_u8].CH[numTimCh_u8].TDUV =   (  6uL << RBA_REG_GTM_TIMx_CHy_TDUV_TCS_POS)
                                                      | (159uL << RBA_REG_GTM_TIMx_CHy_TDUV_TOV_POS);
        }
    }

    // visualise MCS RAM via structures
    {
        for (i = 0; i < (uint8_least)RBA_GTM_NUM_SYNCPWMOUT_E; i++ )
        {
            Std_ReturnType stRet;         //rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][idxSyncPwmOut_en].idMcsChan_en,
            // check if SyncPwm group is active in this Pb variant
            if (rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][i].dataOut_pst != NULL_PTR)
            {
                /* MR12 RULE 11.5 VIOLATION: void pointers are used as pointers to different structure types */
                stRet = rba_Gtm_GetPtrToMcsVars(rba_Gtm_SyncPwm_Lut_acst[rba_Gtm_idxPbVar][i].idMcsChan_en,
                                                (void*)&rba_Gtm_SyncPwm_McsStruct_apst[i]);
                (void)stRet; // don't care if resolving fails as no write operation is done
            }
        }
    }
#endif
}
#define RBA_GTM_STOP_SEC_CODE_SLOW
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
