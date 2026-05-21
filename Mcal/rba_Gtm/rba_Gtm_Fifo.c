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
 * \brief Resolves FIFO channel ID to FIFO module and channel number
 *
 * Resolves FIFO channel ID to FIFO module and channel number.
 *
 * \param[in]       idChan_cen   FIFO channel ID
 *
 * \param[out]      ptrFifo_cpu8   pointer to storage location of FIFO module number
 * \param[out]      ptrCh_cpu8     pointer to storage location of FIFO channel number
 *
 * \return Std_ReturnType  E_OK if resolving was successful
 *                         E_NOT_OK if channel ID is not configured in currently selected post build variant
 *
 * CSCRM00641933 [Mcal][rba_GTM] Reserve GTM FIFO Channels via Configuration
 *
 * \pre [Optional remove tag if not needed] Here you can describe the preconditions for the function
 *
 * \rb_example [Optional remove tag if not needed]
 * \code
 * void any_function(void)
 * {
 *     Std_ReturnType xRet = E_NOT_OK;
 *     uint8          numFifoMod_u8;
       uint8          numFifoChan_u8;
 *     xRet |= rba_Gtm_GetFifoIdx(<Channel_ID>, &numFifoMod_u8, &numFifoChan_u8);
 * }
 * \endcode
 *
 ***************************************************************************************************
 */
#define RBA_GTM_START_SEC_CODE_NORMAL
#include "rba_Gtm_MemMap.h"
Std_ReturnType rba_Gtm_GetFifoIdx (rba_Gtm_FifoId_ten const idChan_cen,
                                   uint8*             const ptrFifo_cpu8,
                                   uint8*             const ptrCh_cpu8)
{
    Std_ReturnType xRet = E_NOT_OK;
#if ( RBA_GTM_NUM_FIFOIDS > 0 )
    uint8_least    idxUnit_qu8;
    uint8_least    idxCh_qu8;
    if ( idChan_cen < RBA_GTM_NUM_FIFOIDS_E )
    {
        idxUnit_qu8 = rba_Gtm_FifoRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxFifo_u8;
        idxCh_qu8   = rba_Gtm_FifoRslvr_acst[idChan_cen][rba_Gtm_idxPbVar].idxFifoCh_u8;
        // check for valid channel index (< 0xFF!)
        if ( (idxUnit_qu8 < RBA_GTM_NUM_FIFO_MODULES) && (idxCh_qu8 < RBA_GTM_NUM_FIFO_CHANS) )
        {
            *ptrFifo_cpu8 = (uint8)idxUnit_qu8;      // write unit value
            *ptrCh_cpu8   = (uint8)idxCh_qu8;        // write channel value
            xRet          = E_OK;                    // set status
        }
    }
#else
    (void)idChan_cen;
    (void)ptrFifo_cpu8;
    (void)ptrCh_cpu8;
#endif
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
