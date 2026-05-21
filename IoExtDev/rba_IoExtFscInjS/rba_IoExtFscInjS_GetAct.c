/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************  
 *
 *    __   __   ___  ___
 *   /_ / /  / /__  /    /__/
 *  /__/ /__/ __ / /__  /  /
 *
 *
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
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *
 ***************************************************************************************************
</RBHead>*/

/*!
 * \rba_comp rba_IoExtFscInjS
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscInjS.h"
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#ifdef RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE /* include rba_IoExtFscInjS.h before! */

#include "rba_IoExtFscInjS_Cfg_SchM.h"
#include "rba_IoExtFscInjS_Prv.h"

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Get injector activation status
 *
 * This function returns the activation status for all cylinders.
 * If a cylinder is inactive, the device does not react to the start signal.
 * The provided 32-bit parameter (1 bits per injector) contains the activation status for the injector.
 * The configurated user callback function is called after all operations.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [out]         xGetActPtr_ps32 address to write the activation status for the injector
 *                                                              0 means inactive, 1 means active
 *
 * \retval E_OK         Value stored in xGetActPtr_ps32 is valid
 * \retval E_NOT_OK     Error, value in xGetActPtr_ps32 is unchanged
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_GetAct ( sint32 * const xGetActPtr_ps32 )
{
    uint32          xGetActTmp_u32;
    uint32          mskInjector_u32;
    uint16          xGetRegValCh_au16[RBA_IOEXTFSCINJS_MAX_USED_CHANNELS];
    uint16          mask_u16;
    uint8           idxDev_u8;
    uint8           idxCh_u8;
    uint8           idxUsedCh_u8;
    uint8           idxInjector_u8;
    Std_ReturnType  retValue_u8;
    uint16          startReg_u16;
    uint8           idxCallback_u8;
    void            (*xCallback_pfct)(void);

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscInjS_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        /* Get parameter callback index */
        idxCallback_u8 = rba_IoExtFscInjS_xParaInfo_cast[RBA_IOEXTFSCINJS_PARA_IDX_ACT].xCallbackIdx_u8;

        /* Store user callback pointer on stack, because it may be overwritten as soon as we set RBA_IOEXTFSCINJS_SPIGETREQ_FREE */
        xCallback_pfct = rba_IoExtFscInjS_xParaCbk_catpfct [idxCallback_u8];

        /* First read activation info for all channels, used by InjS */
        for ( idxUsedCh_u8 = 0; idxUsedCh_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_USED_CHANNELS) ; idxUsedCh_u8++ )
        {
            mask_u16  = rba_IoExtFscInjS_xUsedChannelInfo_cast[idxUsedCh_u8].startRegMask_u16;
            idxDev_u8 = rba_IoExtFscInjS_xUsedChannelInfo_cast[idxUsedCh_u8].idxDev_u8;
            idxCh_u8  = rba_IoExtFscInjS_xUsedChannelInfo_cast[idxUsedCh_u8].idxCh_u8;

            if ( E_OK == rba_IoExtFscSrv_RDStartReg (idxDev_u8, idxCh_u8, &startReg_u16 ) )
            {
                xGetRegValCh_au16[idxUsedCh_u8] = startReg_u16 & mask_u16;
            }
            else
            {
               retValue_u8 = E_NOT_OK;
            }
        }

        /* Rewrite this activation info in injector / signal order */
        if ( E_OK == retValue_u8 )
        {
            xGetActTmp_u32 = 0;
            mskInjector_u32 = 1;
            for( idxInjector_u8 = 0; idxInjector_u8  < ((uint8) RBA_IOEXTFSCINJS_NUM_INJECTORS); idxInjector_u8 ++ )
            {
                /* MISRA RULE 9.1 VIOLATION: xGetRegValCh_au16 is initialised in the first for-loop, on error we do not get here */
                if (  (( 1uL << rba_IoExtFscInjS_xInjectorInfo_cast[idxInjector_u8].idxStartRegBitPos_u16 )
                    & xGetRegValCh_au16[rba_IoExtFscInjS_xInjectorInfo_cast[idxInjector_u8].idxUsedCh_u8] ) != 0u)
                {
                    xGetActTmp_u32 |= mskInjector_u32;
                }
                mskInjector_u32 = mskInjector_u32 << 1u;
            }

            if ( NULL_PTR != xGetActPtr_ps32 )
            {
                *xGetActPtr_ps32 = (sint32)xGetActTmp_u32;
            }
            else
            {
                retValue_u8 = E_NOT_OK;
            }

            if ( ( E_OK == retValue_u8 ) && ( NULL_PTR != xCallback_pfct ) )
            {
                xCallback_pfct();
            }
        }
    }
    return retValue_u8;
}

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */

/*! @} */
