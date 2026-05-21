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
Std_ReturnType rba_Gtm_GetAtomIdx (rba_Gtm_AtomId_ten const idChan_cen,
                                   uint8*             const ptrUnitVal_cpu8,
                                   uint8*             const ptrChVal_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
    uint8_least    idxUnit_qu8;
    uint8_least    idxCh_qu8;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        idxUnit_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxAtom_u8;
        idxCh_qu8   = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid channel index (< 0xFF!)
        if ( (idxUnit_qu8 < RBA_GTM_NUM_ATOM_MODULES) && (idxCh_qu8 < RBA_GTM_NUM_ATOM_CHANS) )
        {
            *ptrUnitVal_cpu8 = (uint8)idxUnit_qu8;      // write unit value
            *ptrChVal_cpu8   = (uint8)idxCh_qu8;        // write channel value
            xRet             = E_OK;                    // set status
        }
    }
    return xRet;
}

Std_ReturnType rba_Gtm_GetAtomModNum (rba_Gtm_AtomId_ten const idChan_cen,
                                      uint8*             const ptrIdxVal_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
    uint8_least    idxVal_qu8;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        idxVal_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxAtom_u8;
        // check for valid channel index, e.g. if ATOM 0 .. 3 RBA_GTM_NUM_ATOM_MODULES = 4
        if ( idxVal_qu8 < RBA_GTM_NUM_ATOM_MODULES )
        {
            *ptrIdxVal_cpu8 = (uint8)idxVal_qu8;       // write value
            xRet            = E_OK;                    // set status
        }
    }
    return xRet;
}

Std_ReturnType rba_Gtm_GetAtomChanNum (rba_Gtm_AtomId_ten const idChan_cen,
                                       uint8*             const ptrIdxVal_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
    uint8_least    idxVal_qu8;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        idxVal_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // check for valid channel index, e.g. if ATOM 0 .. 3 RBA_GTM_NUM_ATOM_MODULES = 4
        if ( idxVal_qu8 < RBA_GTM_NUM_ATOM_CHANS )
        {
            *ptrIdxVal_cpu8 = (uint8)idxVal_qu8;       // write value
            xRet            = E_OK;                    // set status
        }
    }
    return xRet;
}


/**
 ***************************************************************************************************
 * \brief Function to get ATOM channel register base address
 *
 * This function returns the pointer to the ATOM channel register set.
 *
 * \param[in]       idCh_cen   ATOM channel identifier
 * \param[out]      xReg_pst   pointer to the variable which should be initialised with
 *                             the pointer to the ATOM channel register structure.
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
 *     rba_Reg_GTM_Atom_Channel_tst* myAtomChPointer_pst;
 *     Std_ReturnType xRet;
 *     static uint32 regCtrl_u32;
 *     // init ATOM pointer
 *     xRet = rba_Gtm_GetAtomChBaseAdr (rba_Gtm_Atom_MyAtomChannel, &myAtomChPointer_pst);
 *     // check for errors
 *     if (xRet != E_NOT_OK)
 *     {
 *         regCtrl_u32 = myAtomChPointer_pst->CTRL;
 *         ...
 *     }
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Gtm_GetAtomChBaseAdr(rba_Gtm_AtomId_ten             const idCh_cen,
                                        rba_Reg_GTM_Atom_Channel_tst** const xReg_cppst)
{
    Std_ReturnType xRet = E_NOT_OK;
    // check for valid ATOM shortname
    if ( idCh_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        uint8 idxAtom_u8 = rba_Gtm_AtomRslvr_acst[idCh_cen][rba_Gtm_idxPbVar].idxAtom_u8;
        uint8 idxCh_u8   = rba_Gtm_AtomRslvr_acst[idCh_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxAtom_u8 < RBA_GTM_NUM_ATOM_MODULES) && (idxCh_u8 < RBA_GTM_NUM_ATOM_CHANS) )
        {
            *xReg_cppst = &GTM.ATOM[idxAtom_u8].CH[idxCh_u8];
            xRet        = E_OK;
        }
    }
    return xRet;
}

/**
 ***************************************************************************************************
 * \brief ATOM OUTEN_CTRL register write function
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
Std_ReturnType rba_Gtm_SetAtomOutenStat(rba_Gtm_AtomId_ten const idChan_cen,
                                        uint8              const regVal_cu8)
{
    uint32 volatile * adTomReg_pvu32;
    Std_ReturnType    xRet = E_NOT_OK;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        uint8_least idxAtom_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxAtom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected Pb Set
        if ( (idxAtom_qu8 < RBA_GTM_NUM_ATOM_MODULES) &&  (idxChan_qu8 < RBA_GTM_NUM_ATOM_CHANS) )
        {
            adTomReg_pvu32  = &GTM.ATOM[idxAtom_qu8].AGC.OUTEN_STAT;
            *adTomReg_pvu32 = (uint32)(regVal_cu8 & 0x3u) << (idxChan_qu8 << 1u);
            xRet            = E_OK;
        }
    }
    return xRet;
}


/**
 ***************************************************************************************************
 * \brief ATOM OUTEN_STAT register read function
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
Std_ReturnType rba_Gtm_GetAtomOutenStat(rba_Gtm_AtomId_ten const idChan_cen,
                                        uint8*             const ptrRegVal_cpu8)
{
    uint32 volatile * adOuten_pvu32;
    Std_ReturnType    xRet = E_NOT_OK;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        uint8_least idxAtom_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxAtom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxAtom_qu8 < RBA_GTM_NUM_ATOM_MODULES) && (idxChan_qu8 < RBA_GTM_NUM_ATOM_CHANS) )
        {
            adOuten_pvu32   = &GTM.ATOM[idxAtom_qu8].AGC.OUTEN_STAT;
            *ptrRegVal_cpu8 = (uint8)(((*adOuten_pvu32) >> ((idxChan_qu8 % 8u) << 1u)) & 0x3u);
            xRet            = E_OK;
        }
    }
    return xRet;
}

/* Tg: ENDIS_STAT register */
Std_ReturnType rba_Gtm_SetAtomEndisStat(rba_Gtm_AtomId_ten const idChan_cen,
                                        uint8              const regVal_cu8)
{
    uint32 volatile * adTomReg_pvu32;
    Std_ReturnType    xRet = E_NOT_OK;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        uint8_least idxAtom_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxAtom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected Pb Set
        if ( (idxAtom_qu8 < RBA_GTM_NUM_ATOM_MODULES) &&  (idxChan_qu8 < RBA_GTM_NUM_ATOM_CHANS) )
        {
            adTomReg_pvu32  = &GTM.ATOM[idxAtom_qu8].AGC.ENDIS_STAT;
            *adTomReg_pvu32 = (uint32)(regVal_cu8 & 0x3u) << (idxChan_qu8 << 1u);
            xRet            = E_OK;
        }
    }
    return xRet;
}


/* Tg: UPEN_CTRL register */
Std_ReturnType rba_Gtm_SetAtomUpenCtrl(rba_Gtm_AtomId_ten const idChan_cen,
                                       uint8              const regVal_cu8)
{
    uint32 volatile * adTomReg_pvu32;
    Std_ReturnType    xRet = E_NOT_OK;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        uint8_least idxAtom_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxAtom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected Pb Set
        if ( (idxAtom_qu8 < RBA_GTM_NUM_ATOM_MODULES) &&  (idxChan_qu8 < RBA_GTM_NUM_ATOM_CHANS) )
        {
            adTomReg_pvu32  = &GTM.ATOM[idxAtom_qu8].AGC.GLB_CTRL;
            *adTomReg_pvu32 = (uint32)(regVal_cu8 & 0x3u) << ((idxChan_qu8 << 1u) + 16u);
            xRet            = E_OK;
        }
    }
    return xRet;
}


/* Tg: FUPD_CTRL register */
Std_ReturnType rba_Gtm_SetAtomFupdCtrl(rba_Gtm_AtomId_ten const idChan_cen,
                                       uint8              const regVal_cu8)
{
    uint32 volatile * adTomReg_pvu32;
    Std_ReturnType    xRet = E_NOT_OK;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        uint8_least idxAtom_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxAtom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected Pb Set
        if ( (idxAtom_qu8 < RBA_GTM_NUM_ATOM_MODULES) &&  (idxChan_qu8 < RBA_GTM_NUM_ATOM_CHANS) )
        {
            adTomReg_pvu32  = &GTM.ATOM[idxAtom_qu8].AGC.FUPD_CTRL;
            *adTomReg_pvu32 = (uint32)(regVal_cu8 & 0x3u) << (idxChan_qu8 << 1u);
            xRet            = E_OK;
        }
    }
    return xRet;
}


/**
 ***************************************************************************************************
 * \brief ATOM register write function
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
Std_ReturnType rba_Gtm_SetAtomReg(rba_Gtm_AtomId_ten   const idChan_cen,
                                  rba_Gtm_AtomRegs_ten const idReg_cen,
                                  uint32               const regVal_cu32)
{
    uint32 volatile * adAtomReg_pvu32;
    Std_ReturnType    xRet = E_NOT_OK;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        uint8_least idxAtom_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxAtom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected Pb Set
        if ( (idxAtom_qu8 < RBA_GTM_NUM_ATOM_MODULES) &&  (idxChan_qu8 < RBA_GTM_NUM_ATOM_CHANS) )
        {
            // get base (i.e. first) address of an ATOM channel block
#if (    (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3)           \
      || (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3)           \
    )
            adAtomReg_pvu32 = &GTM.ATOM[idxAtom_qu8].CH[idxChan_qu8].CTRL;
#else
            adAtomReg_pvu32 = &GTM.ATOM[idxAtom_qu8].CH[idxChan_qu8].RDADDR;
#endif
            // write target register based on idReg_cen
            adAtomReg_pvu32[idReg_cen] = regVal_cu32;
            xRet                       = E_OK;
        }
    }
    return xRet;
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
Std_ReturnType rba_Gtm_GetAtomReg(rba_Gtm_AtomId_ten   const idChan_cen,
                                  rba_Gtm_AtomRegs_ten const idReg_cen,
                                  uint32*              const ptrRegValue_cu32)
{
    volatile uint32* adAtomReg_pvu32;
    Std_ReturnType   xRet = E_NOT_OK;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        uint8_least idxAtom_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxAtom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxAtom_qu8 < RBA_GTM_NUM_ATOM_MODULES) && (idxChan_qu8 < RBA_GTM_NUM_ATOM_CHANS) )
        {
            // get base (i.e. first) address of an ATOM channel block
#if (    (MCU_RB_MACHINE_TYPE == MCU_RB_IFX_UC1_DEV3)           \
      || (MCU_RB_MACHINE_TYPE == MCU_RB_JDP_UC1_DEV3)           \
    )
            adAtomReg_pvu32 = &GTM.ATOM[idxAtom_qu8].CH[idxChan_qu8].CTRL;
#else
            adAtomReg_pvu32 = &GTM.ATOM[idxAtom_qu8].CH[idxChan_qu8].RDADDR;
#endif
            // read requested register based on idReg_cen
            *ptrRegValue_cu32 = adAtomReg_pvu32[idReg_cen];
            xRet              = E_OK;
        }
    }
    return xRet;
}

/**
 ***************************************************************************************************
 * \brief single Atom channel reset function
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
Std_ReturnType rba_Gtm_ResetAtomChan(rba_Gtm_AtomId_ten const idChan_cen)
{
    Std_ReturnType xRet = E_NOT_OK;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        uint8_least idxAtom_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxAtom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxAtom_qu8 < RBA_GTM_NUM_ATOM_MODULES) && (idxChan_qu8 < RBA_GTM_NUM_ATOM_CHANS) )
        {
            // set RST_CHx bit in GTM_ATOMi_AGC_GLB_CTRL register
            // in order not to affect other channels no r-m-w is used here
            // writing a '0' has no effect in other bitfields
            GTM.ATOM[idxAtom_qu8].AGC.GLB_CTRL = 1uL << (idxChan_qu8 + 8u);
            xRet                               = E_OK;
            // re-configure IRQ mode
#if ( MCU_RB_MACHINE_FAM == MCU_RB_IFX_UC1 )
            GTM.ATOM[idxAtom_qu8].CH[idxChan_qu8].IRQ_MODE = 0x2;
#endif
        }
    }
    return xRet;
}

Std_ReturnType rba_Gtm_GetAtomAruAdr(rba_Gtm_AtomId_ten const idChan_cen,
                                     uint16*            const ptrVar_cu16)
{
    Std_ReturnType xRet           = E_NOT_OK;
    uint16         adrAtomAru_u16 = 0x11F;
    // check for valid ATOM short name
    if ( idChan_cen < RBA_GTM_NUM_ATOMIDS_E )
    {
        uint8_least idxAtom_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxAtom_u8;
        uint8_least idxChan_qu8 = rba_Gtm_AtomRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxChan_u8;
        // first, check if selected signal is configured in currently selected PB Set
        if ( (idxAtom_qu8 < RBA_GTM_NUM_ATOM_MODULES) && (idxChan_qu8 < RBA_GTM_NUM_ATOM_CHANS) )
        {
            adrAtomAru_u16 += (uint16)((idxAtom_qu8 * 8u) + idxChan_qu8);
            *ptrVar_cu16 = adrAtomAru_u16;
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
