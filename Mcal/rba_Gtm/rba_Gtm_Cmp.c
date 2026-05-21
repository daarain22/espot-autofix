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
 * \addtogroup rba_Gtm
 *  @{
 */


/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_BswSrv.h"
#include "rba_Gtm.h"
#include "rba_Gtm_Cfg_Prv.h"

#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"

Std_ReturnType rba_Gtm_ClearCmpIrq(rba_Gtm_CmpId_ten xCmpId_en)
{
#if (RBA_GTM_NUM_CMPIDS > 0)
    Std_ReturnType stRet = E_NOT_OK;
    uint8 idxCmpCh_u8;
    // check for valid CMP ID
    if ( xCmpId_en < RBA_GTM_NUM_CMPIDS_E )
    {
        idxCmpCh_u8 = rba_Gtm_CmpRslvr_acu8[xCmpId_en][rba_Gtm_idxPbVar];
        // check if output channel is configured in currently active Pb variant
        if (idxCmpCh_u8 < 255)
        {
            stRet = E_OK;
            // directly write '1' to the desired location (no R-M-W allowed!)
            GTM.CMP_IRQ_NOTIFY = 1uL << idxCmpCh_u8;
        }
    }
    return stRet;
#else
    (void) xCmpId_en;
    return E_NOT_OK;
#endif
}

Std_ReturnType rba_Gtm_EnableCmpIrq(rba_Gtm_CmpId_ten xCmpId_en)
{
#if (RBA_GTM_NUM_CMPIDS > 0)
    Std_ReturnType stRet = E_NOT_OK;
    uint8 idxCmpCh_u8;
    // check for valid CMP ID
    if ( xCmpId_en < RBA_GTM_NUM_CMPIDS_E )
    {
        idxCmpCh_u8 = rba_Gtm_CmpRslvr_acu8[xCmpId_en][rba_Gtm_idxPbVar];
        // check if output channel is configured in currently active Pb variant
        if (idxCmpCh_u8 < 255)
        {
            stRet = E_OK;
            // set the appropriate bit in CMP_IRQ_EN register
            // use atomic register access to avoid a common lock
            rba_BswSrv_AtomicSetBit32(&(GTM.CMP_IRQ_EN), idxCmpCh_u8);
        }
    }
    return stRet;
#else
    (void) xCmpId_en;
    return E_NOT_OK;
#endif
}

Std_ReturnType rba_Gtm_DisableCmpIrq(rba_Gtm_CmpId_ten xCmpId_en)
{
#if (RBA_GTM_NUM_CMPIDS > 0)
    Std_ReturnType stRet = E_NOT_OK;
    uint8 idxCmpCh_u8;
    // check for valid CMP ID
    if ( xCmpId_en < RBA_GTM_NUM_CMPIDS_E )
    {
        idxCmpCh_u8 = rba_Gtm_CmpRslvr_acu8[xCmpId_en][rba_Gtm_idxPbVar];
        // check if output channel is configured in currently active Pb variant
        if (idxCmpCh_u8 < 255)
        {
            stRet = E_OK;
            // clear the appropriate bit in CMP_IRQ_EN register
            // use atomic register access to avoid a common lock
            rba_BswSrv_AtomicClearBit32(&(GTM.CMP_IRQ_EN), idxCmpCh_u8);
        }
    }
    return stRet;
#else
    (void) xCmpId_en;
    return E_NOT_OK;
#endif
}


/**
 ***************************************************************************************************
 * \brief Interface to enable a CMP channel
 *
 * This function enables a configured CMP channel. If resolving was successful the function returns
 * E_OK, else E_NOT_OK.
 *
 * \param[in]    rba_Gtm_CmpId_ten xCmpId_en: CMP channel ID
 *
 * \return       Std_ReturnType  returns E_OK or E_NOT_OK as described
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Gtm_EnableCmpCh (rba_Gtm_CmpId_ten xCmpId_en)
{
#if (RBA_GTM_NUM_CMPIDS > 0)
    Std_ReturnType stRet = E_NOT_OK;
    uint8 idxCmpCh_u8;
    // check parameter xCmpId_en
    if (xCmpId_en < RBA_GTM_NUM_CMPIDS_E)
    {
        idxCmpCh_u8 = rba_Gtm_CmpRslvr_acu8[xCmpId_en][rba_Gtm_idxPbVar];
        // check if output channel is configured in currently active Pb variant
        if (idxCmpCh_u8 < 255)
        {
            stRet = E_OK;
            // use atomic register access to avoid a common lock
            rba_BswSrv_AtomicSetBit32(&(GTM.CMP_EN), idxCmpCh_u8);
        }
    }
    return stRet;
#else
    (void) xCmpId_en;
    return E_NOT_OK;
#endif
}

/**
 ***************************************************************************************************
 * \brief Interface to disable a CMP channel
 *
 * This function disables a configured CMP channel. If resolving was successful the function returns
 * E_OK, else E_NOT_OK.
 *
 * \param[in]    rba_Gtm_CmpId_ten xCmpId_en: CMP channel ID
 *
 * \return       Std_ReturnType  returns E_OK or E_NOT_OK as described
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 *
 ***************************************************************************************************
 */
Std_ReturnType rba_Gtm_DisableCmpCh (rba_Gtm_CmpId_ten xCmpId_en)
{
#if (RBA_GTM_NUM_CMPIDS > 0)
    Std_ReturnType stRet = E_NOT_OK;
    uint8 idxCmpCh_u8;
    // check parameter xCmpId_en
    if (xCmpId_en < RBA_GTM_NUM_CMPIDS_E)
    {
        idxCmpCh_u8 = rba_Gtm_CmpRslvr_acu8[xCmpId_en][rba_Gtm_idxPbVar];
        // check if output channel is configured in currently active Pb variant
        if (idxCmpCh_u8 < 255)
        {
            stRet = E_OK;
            // use atomic register access to avoid a common lock
            rba_BswSrv_AtomicClearBit32(&(GTM.CMP_EN), idxCmpCh_u8);
        }
    }
    return stRet;
#else
    (void) xCmpId_en;
    return E_NOT_OK;
#endif
}

Std_ReturnType rba_Gtm_CheckCmpCh (rba_Gtm_CmpId_ten xCmpId_en,
                                   boolean* const    ptrRslt_cpb)
{
#if (RBA_GTM_NUM_CMPIDS > 0)
    Std_ReturnType stRet = E_NOT_OK;
    uint8 idxCmpCh_u8;
    uint32 regCmpIrqNotify_u32;
    // check parameter xCmpId_en
    if (xCmpId_en < RBA_GTM_NUM_CMPIDS_E)
    {
        // get index of CMP channel
        // ATOM indices range from 0 .. 11
        // TOM indices range from 12 .. 23
        idxCmpCh_u8 = rba_Gtm_CmpRslvr_acu8[xCmpId_en][rba_Gtm_idxPbVar];
        // check if output channel is configured in currently active Pb variant
        if (idxCmpCh_u8 < 255)
        {
            stRet = E_OK;
            // get CMP_IRQ_NOTIFY register
            regCmpIrqNotify_u32 = GTM.CMP_IRQ_NOTIFY;
            // mask appropriate bit
            regCmpIrqNotify_u32 &= (1uL << idxCmpCh_u8);
            if (regCmpIrqNotify_u32 == 0u)
            {
                *ptrRslt_cpb = FALSE;
            }
            else
            {
                *ptrRslt_cpb = TRUE;
            }
        }
    }
    return stRet;
#else
    (void) xCmpId_en;
    *ptrRslt_cpb = FALSE;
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
