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

#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
Std_ReturnType rba_Gtm_GetTomIdx (rba_Gtm_TomId_ten const idChan_cen,
                                  uint8*            const ptrUnitVal_cpu8,
                                  uint8*            const ptrChVal_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
    uint8_least    idxUnit_qu8;
    uint8_least    idxCh_qu8;
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        idxUnit_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTom_u8;
        idxCh_qu8   = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid channel index (< 0xFF!)
        if ( (idxUnit_qu8 < RBA_GTM_NUM_TOM_MODULES) && (idxCh_qu8 < RBA_GTM_NUM_TOM_CHANS) )
        {
            *ptrUnitVal_cpu8 = (uint8)idxUnit_qu8;      // write unit value
            *ptrChVal_cpu8   = (uint8)idxCh_qu8;        // write channel value
            xRet             = E_OK;                    // set status
        }
    }
    return xRet;
}

Std_ReturnType rba_Gtm_GetTomModNum (rba_Gtm_TomId_ten const idChan_cen,
                                     uint8*            const ptrIdxVal_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
    uint8_least    idxVal_qu8;
    // check if the ID is in valid range
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        idxVal_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTom_u8;
        // check for valid channel index, e.g. if TOM 0 .. 3 RBA_GTM_NUM_TOM_MODULES = 4
        if ( idxVal_qu8 < RBA_GTM_NUM_TOM_MODULES )
        {
            *ptrIdxVal_cpu8 = (uint8)idxVal_qu8;       // write value
            xRet            = E_OK;                    // set status
        }
    }
    return xRet;
}

Std_ReturnType rba_Gtm_GetTomChanNum (rba_Gtm_TomId_ten const idChan_cen,
                                      uint8*            const ptrIdxVal_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
    uint8_least    idxVal_qu8;
    // check if the ID is in valid range
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        idxVal_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid channel index, e.g. if TOM 0 .. 3 RBA_GTM_NUM_TOM_MODULES = 4
        if ( idxVal_qu8 < RBA_GTM_NUM_TOM_CHANS )
        {
            *ptrIdxVal_cpu8 = (uint8)idxVal_qu8;       // write value
            xRet            = E_OK;                    // set status
        }
    }
    return xRet;
}

Std_ReturnType rba_Gtm_GetTomTgcNum (rba_Gtm_TomId_ten const idChan_cen,
                                     uint8*            const ptrTgcIdx_cpu8)
{
    Std_ReturnType xRet        = E_NOT_OK;
    uint8_least    idxChan_qu8 = 0xFF;
    uint8_least    idxTgc_qu8  = 0xFF;
    // check if the ID is in valid range
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        idxChan_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        if ( idxChan_qu8 < RBA_GTM_NUM_TOM_CHANS )
        {
            idxTgc_qu8      = (0x1u & (idxChan_qu8 >> 3u));  // calculate index
            *ptrTgcIdx_cpu8 = (uint8)idxTgc_qu8;           // write value
            xRet            = E_OK;                        // set status
        }
    }
    return xRet;
}


/**
 ***************************************************************************************************
 * \brief Function to get TOM channel register base address
 *
 * This function returns the pointer to the TOM channel register set.
 *
 * \param[in]       idCh_cen   TOM channel identifier
 * \param[out]      xReg_pst   pointer to the variable which should be initialised with
 *                             the pointer to the TOM channel register structure.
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
 *     rba_Reg_GTM_Tom_Channel_tst* myTomChPointer_pst;
 *     Std_ReturnType xRet;
 *     static uint32 regCtrl_u32;
 *     // init TOM pointer
 *     xRet = rba_Gtm_GetTomChBaseAdr (rba_Gtm_Tom_MyTomChannel, &myTomChPointer_pst);
 *     // check for errors
 *     if (xRet != E_NOT_OK)
 *     {
 *         regCtrl_u32 = myTomChPointer_pst->CTRL;
 *         ...
 *     }
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Gtm_GetTomChBaseAdr(rba_Gtm_TomId_ten             const idCh_cen,
                                       rba_Reg_GTM_Tom_Channel_tst** const xReg_cppst)
{
    Std_ReturnType xRet = E_NOT_OK;
    // check for valid TOM shortname
    if ( idCh_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        uint8 idxTom_u8 = rba_Gtm_TomRslvr_acst[idCh_cen][rba_Gtm_idxPbVar].idxTom_u8;
        uint8 idxCh_u8  = rba_Gtm_TomRslvr_acst[idCh_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxTom_u8 < RBA_GTM_NUM_TOM_MODULES) && (idxCh_u8 < RBA_GTM_NUM_TOM_CHANS) )
        {
            *xReg_cppst = &GTM.TOM[idxTom_u8].CH[idxCh_u8];
            xRet        = E_OK;
        }
    }
    return xRet;
}


/**
 ***************************************************************************************************
 * \brief Tom OUTEN_CTRL register write function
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
Std_ReturnType rba_Gtm_SetTomOutenStat(rba_Gtm_TomId_ten const idChan_cen,
                                       uint8             const regVal_cu8)
{
    uint32 volatile * adTomReg_pvu32;
    Std_ReturnType    xRet = E_NOT_OK;
    // check for valid TOM short name
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        uint8_least idxTom_qu8  = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        uint8_least idxTgc_qu8  = (0x1u & (idxChan_qu8 >> 3u));
        // first, check if selected signal is configured in currently selected Pb Set
        if ( (idxTom_qu8 < RBA_GTM_NUM_TOM_MODULES) &&  (idxChan_qu8 < RBA_GTM_NUM_TOM_CHANS) )
        {
            adTomReg_pvu32  = &GTM.TOM[idxTom_qu8].TGC[idxTgc_qu8].OUTEN_STAT;
            *adTomReg_pvu32 = (regVal_cu8 & 0x3u) << ((idxChan_qu8 % 8u) << 1u);
            xRet            = E_OK;
        }
    }
    return xRet;
}


/**
 ***************************************************************************************************
 * \brief Tom OUTEN_STAT register read function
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
Std_ReturnType rba_Gtm_GetTomOutenStat(rba_Gtm_TomId_ten const idChan_cen,
                                       uint8*            const ptrRegVal_cpu8)
{
    uint32 volatile * adOuten_pvu32;
    Std_ReturnType    xRet = E_NOT_OK;
    // check for valid TOM short name
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        uint8_least idxTom_qu8  = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        uint8_least idxTgc_qu8  = (0x1u & (idxChan_qu8 >> 3u));
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxTom_qu8 < RBA_GTM_NUM_TOM_MODULES) &&  (idxChan_qu8 < RBA_GTM_NUM_TOM_CHANS) )
        {
            adOuten_pvu32   = &GTM.TOM[idxTom_qu8].TGC[idxTgc_qu8].OUTEN_STAT;
            *ptrRegVal_cpu8 = (uint8)(( (*adOuten_pvu32) >> ((idxChan_qu8 % 8u) << 1u) ) & 0x3u);
            xRet            = E_OK;
        }
    }
    return xRet;
}

/* Tg: ENDIS_STAT register */
Std_ReturnType rba_Gtm_SetTomEndisStat(rba_Gtm_TomId_ten const idChan_cen,
                                       uint8             const regVal_cu8)
{
    uint32 volatile * adTomReg_pvu32;
    Std_ReturnType    xRet = E_NOT_OK;
    // check for valid TOM short name
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        uint8_least idxTom_qu8  = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        uint8_least idxTgc_qu8  = (0x1u & (idxChan_qu8 >> 3u));
        // first, check if selected signal is configured in currently selected Pb Set
        if ( (idxTom_qu8 < RBA_GTM_NUM_TOM_MODULES) &&  (idxChan_qu8 < RBA_GTM_NUM_TOM_CHANS) )
        {
            adTomReg_pvu32  = &GTM.TOM[idxTom_qu8].TGC[idxTgc_qu8].ENDIS_STAT;
            *adTomReg_pvu32 = (regVal_cu8 & 0x3u) << ((idxChan_qu8 % 8u) << 1u);
            xRet            = E_OK;
        }
    }
    return xRet;
}

/* Tg: UPEN_CTRL register */
Std_ReturnType rba_Gtm_SetTomUpenCtrl(rba_Gtm_TomId_ten const idChan_cen,
                                      uint8             const regVal_cu8)
{
    uint32 volatile * adTomReg_pvu32;
    Std_ReturnType xRet        = E_NOT_OK;
    // check for valid TOM short name
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        uint8_least idxTom_qu8  = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        uint8_least idxTgc_qu8  = (0x1u & (idxChan_qu8 >> 3u));
        // first, check if selected signal is configured in currently selected Pb Set
        if ( (idxTom_qu8 < RBA_GTM_NUM_TOM_MODULES) &&  (idxChan_qu8 < RBA_GTM_NUM_TOM_CHANS) )
        {
            adTomReg_pvu32  = &GTM.TOM[idxTom_qu8].TGC[idxTgc_qu8].GLB_CTRL;
            *adTomReg_pvu32 = (regVal_cu8 & 0x3u) << (((idxChan_qu8 % 8u) << 1u) + 16u);
            //GTM.TOM[idxTom_qu8].TGC[idxTgc_qu8].GLB_CTRL = (regVal_cu8 & 0x3u) << (((idxChan_qu8 % 8u) << 1u) + 16u);
            xRet                                         = E_OK;
        }
    }
    return xRet;
}

/* Tg: FUPD_CTRL register */
Std_ReturnType rba_Gtm_SetTomFupdCtrl(rba_Gtm_TomId_ten const idChan_cen,
                                      uint8             const regVal_cu8)
{
    uint32 volatile * adTomReg_pvu32;
    Std_ReturnType    xRet = E_NOT_OK;
    // check for valid TOM short name
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        uint8_least idxTom_qu8  = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        uint8_least idxTgc_qu8  = (0x1u & (idxChan_qu8 >> 3u));
        // first, check if selected signal is configured in currently selected Pb Set
        if ( (idxTom_qu8 < RBA_GTM_NUM_TOM_MODULES) &&  (idxChan_qu8 < RBA_GTM_NUM_TOM_CHANS) )
        {
            adTomReg_pvu32  = &GTM.TOM[idxTom_qu8].TGC[idxTgc_qu8].FUPD_CTRL;
            *adTomReg_pvu32 = (regVal_cu8 & 0x3u) << ((idxChan_qu8 % 8u) << 1u);
            xRet            = E_OK;
        }
    }
    return xRet;
}


/**
 ***************************************************************************************************
 * \brief TOM register write function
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
Std_ReturnType rba_Gtm_SetTomReg(rba_Gtm_TomId_ten   const idChan_cen,
                                 rba_Gtm_TomRegs_ten const idReg_cen,
                                 uint32              const regVal_cu32)
{
    uint32 volatile * adTomReg_pvu32;
    Std_ReturnType    xRet = E_NOT_OK;
    // check for valid TOM short name
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        uint8_least idxTom_qu8  = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected Pb Set
        if ( (idxTom_qu8 < RBA_GTM_NUM_TOM_MODULES) &&  (idxChan_qu8 < RBA_GTM_NUM_TOM_CHANS) )
        {
            // get base address and write value to destination register
            adTomReg_pvu32            = &GTM.TOM[idxTom_qu8].CH[idxChan_qu8].CTRL;
            adTomReg_pvu32[idReg_cen] = regVal_cu32;
            xRet                      = E_OK;
        }
    }
    return xRet;
}


/**
 ***************************************************************************************************
 * \brief TOM register read function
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
Std_ReturnType rba_Gtm_GetTomReg(rba_Gtm_TomId_ten   const idChan_cen,
                                 rba_Gtm_TomRegs_ten const idReg_cen,
                                 uint32*             const ptrRegValue_cu32)
{
    volatile uint32* adTomReg_pvu32;
    Std_ReturnType   xRet = E_NOT_OK;
    // check for valid TOM short name
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        uint8_least idxTom_qu8  = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxTom_qu8 < RBA_GTM_NUM_TOM_MODULES) && (idxChan_qu8 < RBA_GTM_NUM_TOM_CHANS) )
        {
            // get base address and read value from desired register
            adTomReg_pvu32    = &GTM.TOM[idxTom_qu8].CH[idxChan_qu8].CTRL;
            *ptrRegValue_cu32 = adTomReg_pvu32[idReg_cen];
            xRet              = E_OK;
        }
    }
    return xRet;
}

/**
 ***************************************************************************************************
 * \brief single Tom channel reset function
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
Std_ReturnType rba_Gtm_ResetTomChan(rba_Gtm_TomId_ten const idChan_cen)
{
    Std_ReturnType xRet = E_NOT_OK;
    // check for valid TOM short name
    if ( idChan_cen < RBA_GTM_NUM_TOMIDS_E )
    {
        uint8_least idxTom_qu8  = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxTom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_TomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        uint8_least idxTgc_qu8  = (0x1u & (idxChan_qu8 >> 3u));
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxTom_qu8 < RBA_GTM_NUM_TOM_MODULES) &&  (idxChan_qu8 < RBA_GTM_NUM_TOM_CHANS) )
        {
            // set RST_CHx bit in GTM_TOMi_TGCj_GLB_CTRL register
            // in order not to affect other channels no r-m-w is used here
            // writing a '0' has no effect in other bitfields
            GTM.TOM[idxTom_qu8].TGC[idxTgc_qu8].GLB_CTRL = 1uL << ((idxChan_qu8 % 8u) + 8u);
            xRet                                         = E_OK;
            // re-configure IRQ mode
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
            GTM.TOM[idxTom_qu8].CH[idxChan_qu8].IRQ_MODE = 0x2;
#endif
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
