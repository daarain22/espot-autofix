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

/**
 ***************************************************************************************************
 * \brief Resolves TIM channel ID to TIM module and channel number
 *
 * Resolves TIM channel ID to TIM module and channel number.
 *
 * \param[in]       idChan_cen   TIM channel ID
 *
 * \param[out]      ptrUnitVal_cpu8   pointer to storage location of TIM module number
 * \param[out]      ptrChVal_cpu8     pointer to storage location of TIM channel number
 *
 * \return Std_ReturnType  E_OK if resolving was successful
 *                         E_NOT_OK if channel ID is not configured in currently selected post build variant
 *
 * Long function description can be added here. So the parameter description above will stay close
 * to the function header
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void any_function(void)
 * {
 *     Std_ReturnType xRet = E_NOT_OK;
 *     uint8          numTimMod_u8;
       uint8          numTimChan_u8;
 *     xRet |= rba_Gtm_GetTimIdx(<Channel_ID>, &numTimMod_u8, &numTimChan_u8);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
Std_ReturnType rba_Gtm_GetTimIdx (rba_Gtm_TimId_ten const idChan_cen,
                                  uint8*            const ptrUnitVal_cpu8,
                                  uint8*            const ptrChVal_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
    uint8_least    idxUnit_qu8;
    uint8_least    idxCh_qu8;
    if ( idChan_cen < RBA_GTM_NUM_TIMIDS_E )
    {
        idxUnit_qu8 = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTim_u8;
        idxCh_qu8   = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid channel index (< 0xFF!)
        if ( (idxUnit_qu8 < RBA_GTM_NUM_TIM_MODULES) && (idxCh_qu8 < RBA_GTM_NUM_TIM_CHANS) )
        {
            *ptrUnitVal_cpu8 = (uint8)idxUnit_qu8;      // write unit value
            *ptrChVal_cpu8   = (uint8)idxCh_qu8;        // write channel value
            xRet             = E_OK;                    // set status
        }
    }
    return xRet;
}

Std_ReturnType rba_Gtm_GetTimModNum (rba_Gtm_TimId_ten const idChan_cen,
                                     uint8*            const ptrIdxVal_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
    uint8_least    idxVal_qu8;
    if ( idChan_cen < RBA_GTM_NUM_TIMIDS_E )
    {
        idxVal_qu8 = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTim_u8;
        // check for valid channel index, e.g. if TIM 0 .. 3 RBA_GTM_NUM_TIM_MODULES = 4
        if ( idxVal_qu8 < RBA_GTM_NUM_TIM_MODULES )
        {
            *ptrIdxVal_cpu8 = (uint8)idxVal_qu8;       // write value
            xRet            = E_OK;                    // set status
        }
    }
    return xRet;
}

Std_ReturnType rba_Gtm_GetTimChanNum (rba_Gtm_TimId_ten const idChan_cen,
                                      uint8*            const ptrIdxVal_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
    uint8_least    idxVal_qu8;
    if ( idChan_cen < RBA_GTM_NUM_TIMIDS_E )
    {
        idxVal_qu8 = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid channel index, e.g. if TIM 0 .. 3 RBA_GTM_NUM_TIM_MODULES = 4
        if ( idxVal_qu8 < RBA_GTM_NUM_TIM_CHANS )
        {
            *ptrIdxVal_cpu8 = (uint8)idxVal_qu8;       // write value
            xRet            = E_OK;                    // set status
        }
    }
    return xRet;
}

/**
 ***************************************************************************************************
 * \brief Function to get TIM channel register base address
 *
 * This function returns the pointer to the TIM channel register set.
 *
 * \param[in]       idCh_cen   TIM channel identifier
 * \param[out]      xReg_pst   pointer to the variable which should be initialised with
 *                             the pointer to the TIM channel register structure.
 *
 * \return Std_ReturnType E_OK or E_NOT_OK
 *
 * The return value of this function will be E_OK if resolving of the channel identifier was
 * successful, if not the return value is E_NOT_OK and the base pointer is not initialised.
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void main(void)
 * {
 *     rba_Reg_GTM_Tim_Channel_tst* myTimChPointer_pst;
 *     Std_ReturnType xRet;
 *     static uint32 regCtrl_u32;
 *     // init TIM pointer
 *     xRet = rba_Gtm_GetTimChBaseAdr (rba_Gtm_Tim_MyTimChannel, &myTimChPointer_pst);
 *     // check for errors
 *     if (xRet != E_NOT_OK)
 *     {
 *         regCtrl_u32 = myTimChPointer_pst->CTRL;
 *         ...
 *     }
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Gtm_GetTimChBaseAdr(rba_Gtm_TimId_ten             const idCh_cen,
                                       rba_Reg_GTM_Tim_Channel_tst** const xReg_cppst)
{
    Std_ReturnType xRet = E_NOT_OK;
    // check for valid TIM shortname
    if ( idCh_cen < RBA_GTM_NUM_TIMIDS_E )
    {
        uint8 idxTim_u8 = rba_Gtm_TimRslvr_acst[idCh_cen][rba_Gtm_idxPbVar].idxTim_u8;
        uint8 idxCh_u8  = rba_Gtm_TimRslvr_acst[idCh_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxTim_u8 < RBA_GTM_NUM_TIM_MODULES) && (idxCh_u8 < RBA_GTM_NUM_TIM_CHANS) )
        {
            *xReg_cppst = &GTM.TIM[idxTim_u8].CH[idxCh_u8];
            xRet        = E_OK;
        }
    }
    return xRet;
}


/**
 ***************************************************************************************************
 * \brief Tim register write function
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
Std_ReturnType rba_Gtm_SetTimReg(rba_Gtm_TimId_ten   const idChan_cen,
                                 rba_Gtm_TimRegs_ten const idReg_cen,
                                 uint32              const regVal_cu32)
{
    uint32 volatile *adTimReg_pvu32;
    Std_ReturnType   xRet = E_NOT_OK;
    // check for valid TIM shortname
    if ( idChan_cen < RBA_GTM_NUM_TIMIDS_E )
    {
        uint8 idxTim_u8  = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTim_u8;
        uint8 idxChan_u8 = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxTim_u8 < RBA_GTM_NUM_TIM_MODULES) && (idxChan_u8 < RBA_GTM_NUM_TIM_CHANS) )
        {
            // get base (i.e. first) address of a TIM channel block
            adTimReg_pvu32 = &GTM.TIM[idxTim_u8].CH[idxChan_u8].GPR0;
            adTimReg_pvu32[idReg_cen] = regVal_cu32;
            xRet                      = E_OK;
        }
    }
    return xRet;
}

/**
 ***************************************************************************************************
 * \brief Tim register read function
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
Std_ReturnType rba_Gtm_GetTimReg(rba_Gtm_TimId_ten   const idChan_cen,
                                 rba_Gtm_TimRegs_ten const idReg_cen,
                                 uint32*             const ptrRegValue_cpu32)
{
    volatile uint32* adTimReg_pvu32;
    Std_ReturnType   xRet = E_NOT_OK;
    // check for valid TIM shortname
    if ( idChan_cen < RBA_GTM_NUM_TIMIDS_E )
    {
        uint8 idxTim_u8  = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTim_u8;
        uint8 idxChan_u8 = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxTim_u8 < RBA_GTM_NUM_TIM_MODULES) &&  (idxChan_u8 < RBA_GTM_NUM_TIM_CHANS) )
        {
            // get base (i.e. first) address of a TIM channel block
            adTimReg_pvu32 = &GTM.TIM[idxTim_u8].CH[idxChan_u8].GPR0;
            *ptrRegValue_cpu32 = adTimReg_pvu32[idReg_cen];
            xRet              = E_OK;
        }
    }
    return xRet;
}

/**
 ***************************************************************************************************
 * \brief Tim channel reset function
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
Std_ReturnType rba_Gtm_ResetTimChan(rba_Gtm_TimId_ten const idChan_cen)
{
    Std_ReturnType xRet = E_NOT_OK;
    // check for valid TIM shortname
    if ( idChan_cen < RBA_GTM_NUM_TIMIDS_E )
    {
        uint8 idxTim_u8  = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTim_u8;
        uint8 idxChan_u8 = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxTim_u8 < RBA_GTM_NUM_TIM_MODULES) &&  (idxChan_u8 < RBA_GTM_NUM_TIM_CHANS) )
        {
            GTM.TIM[idxTim_u8].GC.RST = 1uL << idxChan_u8;
            xRet                      = E_OK;
            // re-configure IRQ mode
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
            GTM.TIM[idxTim_u8].CH[idxChan_u8].IRQ_MODE = 0x2;
#endif
        }
    }
    return xRet;
}

Std_ReturnType rba_Gtm_GetTimAruAdr(rba_Gtm_TimId_ten const idChan_cen,
                                    uint16*           const ptrVar_cpu16)
{
    Std_ReturnType xRet          = E_NOT_OK;
    uint16         adrTimAru_u16 = 0x1;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_TIMIDS_E )
    {
        uint8 idxTim_u8  = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTim_u8;
        uint8 idxChan_u8 = rba_Gtm_TimRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxTim_u8 < RBA_GTM_NUM_TIM_MODULES) &&  (idxChan_u8 < RBA_GTM_NUM_TIM_CHANS) )
        {
            adrTimAru_u16 += (uint16)((idxTim_u8 * 8) + idxChan_u8);
            *ptrVar_cpu16 = adrTimAru_u16;
            xRet = E_OK;
        }
    }
    return xRet;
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
