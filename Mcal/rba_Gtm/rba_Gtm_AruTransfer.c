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

Std_ReturnType rba_Gtm_SetUpAruTestTransfer(void)
{
    Std_ReturnType xRet = E_NOT_OK;
#if (  defined(RBA_GTM_BRC_ARUTESTTRANSFER1_CONF)              \
    && defined(RBA_GTM_BRC_ARUTESTTRANSFER2_CONF)              \
    && defined(RBA_GTM_BRCOUT_ARUTESTTRANSFER1OUT_CONF)        \
    )
    uint16 adrDest1_u16;
    // get BRC2 index, BRC1' source address is set by configuration (is 0x0)
    uint8  idxBrc2_u8 = rba_Gtm_BrcRslvr_acst[rba_Gtm_Brc_AruTestTransfer2][rba_Gtm_idxPbVar].idxBrcCh_u8;
    xRet = rba_Gtm_GetBrcOutDestAdr(rba_Gtm_BrcOut_AruTestTransfer1Out, &adrDest1_u16);
    // disable channel to allow write accesses
    GTM.BRC_SRC[idxBrc2_u8].DEST = 0;
    // write channel 2 source address
    GTM.BRC_SRC[idxBrc2_u8].ADDR = adrDest1_u16;
    // enable trash bin as destination for channel 2
    GTM.BRC_SRC[idxBrc2_u8].DEST = 1u << RBA_REG_GTM_BRC_SRCx_DEST_EN_TRASHBIN_POS;
    // set monitoring address
    GTM.ARU_DBG_ACCESS0 = adrDest1_u16;
    // set ARU_ACCESS address to 0 for a write request
    GTM.ARU_ACCESS = 0;
#endif
    return xRet;
}


/**
 ***************************************************************************************************
 * \brief Function to triggers an ARU test transfer
 *
 * This function is used to trigger an ARU test transfer on pre-configured BRC channels
 *
 * \param[in]       -
 *
 * \return       Std_ReturnType  returns E_OK or E_NOT_OK as described
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void MyFunction(void)
 * {
 *     if ( rba_Gtm_TriggerAruTransfer()) != E_OK )
 *     {
 *         // error case, do something
 *     }
 *     else
 *     {
 *         // fine, evaluate results
 *     }
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
void rba_Gtm_TriggerAruTestTransfer(uint32 dataDebugLow_u32, uint32 dataDebugHigh_u32)
{
#if ( defined(RBA_GTM_BRC_ARUTESTTRANSFER1_CONF) && defined (RBA_GTM_BRC_ARUTESTTRANSFER2_CONF) )
    // write data to ARU access registers
    GTM.ARU_DATA_L = dataDebugLow_u32;
    GTM.ARU_DATA_H = dataDebugHigh_u32;
    // clear DBG0 notify bit
    GTM.ARU_IRQ_NOTIFY = 1u << RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0_POS;
    // trigger data transfer
    GTM.ARU_ACCESS |= 1uL << RBA_REG_GTM_ARU_ACCESS_WREQ_POS;
#else
    (void)dataDebugLow_u32;
    (void)dataDebugHigh_u32;
#endif
}

/* MR12 RULE 13.4 VIOLATION: this assignment works as expected */
void rba_Gtm_GetTestTransferResult(uint32* dataDebugLow_pu32, uint32* dataDebugHigh_pu32)
{
#if ( defined(RBA_GTM_BRC_ARUTESTTRANSFER1_CONF) && defined (RBA_GTM_BRC_ARUTESTTRANSFER2_CONF) )
    // check if a write request is pending
    if ((GTM.ARU_ACCESS & (1uL << RBA_REG_GTM_ARU_ACCESS_WREQ_POS)) == 0u)
    {
        // now check if a transfer had happened
        if ( (GTM.ARU_IRQ_NOTIFY & (1uL << RBA_REG_GTM_ARU_IRQ_NOTIFY_NEW_DATA0_POS)) != 0u )
        {
            // get value from ARU debug registers, extract bits 0 .. 23 of DBG_DATA_L
            *dataDebugLow_pu32  = GTM.ARU_DBG_DATA0_L & 0x00FFFFFFu;
            *dataDebugHigh_pu32 = GTM.ARU_DBG_DATA0_H;
        }
        else
        {
            *dataDebugLow_pu32 = *dataDebugHigh_pu32 = 0x40000000u;
        }
    }
    else
    {
        *dataDebugLow_pu32 = *dataDebugHigh_pu32 = 0x20000000u;
    }
#else
    *dataDebugLow_pu32 = *dataDebugHigh_pu32 = 0x80000000u;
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
