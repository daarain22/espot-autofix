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

/*
 ***************************************************************************************************
 * Local type definitions
 ***************************************************************************************************
 */

typedef struct
{
    rba_IoExtFscInjS_xMethodStatus_ten  stState_en;
    uint8                               idxUsedCh_u8;
    uint16                              xStartRegVal_u16[RBA_IOEXTFSCINJS_MAX_USED_CHANNELS];
}rba_IoExtFscInjS_xSetActStatus_tst;

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static rba_IoExtFscInjS_xSetActStatus_tst rba_IoExtFscInjS_xSetActStatus_st;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"
static void rba_IoExtFscInjS_SetActCbk(void);
static Std_ReturnType rba_IoExtFscInjS_SetActWRStartReg (uint8 idxUsedCh_u8);

/*!
 ***************************************************************************************************
 * \brief Set injector activation status
 *
 * This function sets the activation status for all cylinders.
 * The 32-bit parameter (1 bits per injector) contains the activation status for the injector, 0 means inactive, 1 means active.
 * If a cylinder is inactive, the device does not react to the start signal.
 * The configurated user callback function is called after all operations.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          stAct_cs32 address to get the activation status for the injector
 *                                                              0 means inactive, 1 means active
 *
 * \retval E_OK         First start register write was successfull, others are pending, wait for callback
 * \retval E_NOT_OK     First start register write failed, no callback is pending
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_SetAct ( const sint32 stAct_cs32 )
{
    Std_ReturnType                  retValue_u8;
    uint32                          mskInjector_u32;
    uint8                           idxCh_u8;
    uint8                           idxInjector_u8;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscInjS_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        /* Check wheter ACT is configured CONST or VAR */
        if ( RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_ACT
          != rba_IoExtFscInjS_xParaInfo_cast[RBA_IOEXTFSCINJS_PARA_IDX_ACT].xType_en )
        {
            /* be reentrant, use lock as short as possible */
            SchM_Enter_rba_IoExtFscInjS_SpiRequest();
            if ( RBA_IOEXTFSCINJS_SPIGETREQ_FREE == rba_IoExtFscInjS_xSetActStatus_st.stState_en )
            {
                /* it is free, thus block it and locally store that this instance is allowed */
                /*  to use the method */
                rba_IoExtFscInjS_xSetActStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_BUSY;
                retValue_u8 = E_OK;
            }
            SchM_Exit_rba_IoExtFscInjS_SpiRequest();

            if ( E_OK == retValue_u8 )
            {
                rba_IoExtFscInjS_xSetActStatus_st.idxUsedCh_u8 = 0;

                for ( idxCh_u8 = 0; idxCh_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_USED_CHANNELS) ; idxCh_u8 ++ )
                {
                    rba_IoExtFscInjS_xSetActStatus_st.xStartRegVal_u16[idxCh_u8] = 0;
                }
                mskInjector_u32 = 1;

                for( idxInjector_u8 = 0; idxInjector_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_INJECTORS) ; idxInjector_u8 ++ )
                {
                    if( (((uint32)stAct_cs32) & mskInjector_u32) != 0u )
                    {
                        rba_IoExtFscInjS_xSetActStatus_st.xStartRegVal_u16
                            [rba_IoExtFscInjS_xInjectorInfo_cast[idxInjector_u8].idxUsedCh_u8]
                          |= ((uint16) ( 1uL << rba_IoExtFscInjS_xInjectorInfo_cast[idxInjector_u8].idxStartRegBitPos_u16 ));
                    }
                    mskInjector_u32 = mskInjector_u32 << 1u;
                }

                /* start with dev 0 channel 1 */
                retValue_u8 = rba_IoExtFscInjS_SetActWRStartReg(0);
            }
        }
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Activate method to update the start register of one channel
 *
 * Start method via rba_IoExtFscSrv.
 *
 * \param [in]          idxDev_u8 device to update
 * \param [in]          idxCh_u8 channel to update
 *
 * \retval E_OK         Start register is written without error
 * \retval E_NOT_OK     Start register write returned error, there will be no SPI callback
 ***************************************************************************************************
 */
static Std_ReturnType rba_IoExtFscInjS_SetActWRStartReg (uint8 idxUsedCh_u8)
{
    uint16 mask_u16;
    uint8 idxDev_u8;
    uint8 idxCh_u8;
    Std_ReturnType retValue_u8 = E_OK;

    if ( idxUsedCh_u8 >= ((uint8) RBA_IOEXTFSCINJS_NUM_USED_CHANNELS) )
    {
        retValue_u8 = E_NOT_OK;
    }

    if ( E_OK == retValue_u8 )
    {
        mask_u16 = rba_IoExtFscInjS_xUsedChannelInfo_cast[idxUsedCh_u8].startRegMask_u16;
        idxDev_u8 = rba_IoExtFscInjS_xUsedChannelInfo_cast[idxUsedCh_u8].idxDev_u8;
        idxCh_u8 = rba_IoExtFscInjS_xUsedChannelInfo_cast[idxUsedCh_u8].idxCh_u8;

        if ( mask_u16 == 0 )
        {
            /* nothing to do for this channel, continue */
            rba_IoExtFscInjS_SetActCbk();
        }
        else
        {
            if ( ( E_OK != rba_IoExtFscSrv_WRStartReg( idxDev_u8, idxCh_u8,
                                                        rba_IoExtFscInjS_xSetActStatus_st.xStartRegVal_u16[idxUsedCh_u8],
                                                        mask_u16,
                                                        &rba_IoExtFscInjS_SetActCbk ) )
                )
            {
                /* store error and release method */
                rba_IoExtFscInjS_SetCommonError(idxDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPIREQ);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
                (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                       RBA_IOEXTFSCINJS_SERVICE_ID_SETINJSACT, RBA_IOEXTFSCINJS_DET_ID_SPIREQ);
#endif
                rba_IoExtFscInjS_xSetActStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;
                retValue_u8 = E_NOT_OK;
            }
        }
    }

    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief SPI method callback, called by rba_IoExtFscSrv
 *
 * This function is called from the rba_IoExtFscSrv when the SPI communication is finished.
 * It will process possible errors and trigger the SPI method or call user callback function when finished.
 ***************************************************************************************************
 */
static void rba_IoExtFscInjS_SetActCbk (void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    void    (*xCallback_pfct)(void);
    uint8   idxCallback_u8;
    uint8   idxUsedCh_u8;
    uint8   idxDev_u8;
    uint8   idxCh_u8;
    uint32  error_u32;

    idxUsedCh_u8 = rba_IoExtFscInjS_xSetActStatus_st.idxUsedCh_u8;
    idxDev_u8 = rba_IoExtFscInjS_xUsedChannelInfo_cast[idxUsedCh_u8].idxDev_u8;
    idxCh_u8 = rba_IoExtFscInjS_xUsedChannelInfo_cast[idxUsedCh_u8].idxCh_u8;

    if ( RBA_IOEXTFSCINJS_SPIGETREQ_BUSY == rba_IoExtFscInjS_xSetActStatus_st.stState_en )
    {
        /* Get parameter callback index */
        idxCallback_u8 = rba_IoExtFscInjS_xParaInfo_cast[RBA_IOEXTFSCINJS_PARA_IDX_ACT].xCallbackIdx_u8;

        /* Store user callback pointer on stack, because it may be overwritten as soon as we set RBA_IOEXTFSCINJS_SPIGETREQ_FREE */
        xCallback_pfct = rba_IoExtFscInjS_xParaCbk_catpfct [idxCallback_u8];

        /* Check if SPI transmission was successful */
        if (   ( E_OK != rba_IoExtFscSrv_WRStartRegError( idxDev_u8, idxCh_u8 ,&error_u32) )
            || ( 0u != error_u32 )
           )
        {
            /* store the error in device specific common error status */
            rba_IoExtFscInjS_SetCommonError(idxDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPITX);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                   RBA_IOEXTFSCINJS_SERVICE_ID_SETINJSACT, RBA_IOEXTFSCINJS_DET_ID_SPITX);
#endif
            /* release the method */
            rba_IoExtFscInjS_xSetActStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

            /* if existing call the user callback */
            if ( NULL_PTR != xCallback_pfct )
            {
                xCallback_pfct();
            }
        }
        else
        {
            if ( (idxUsedCh_u8 + 1u) < ((uint8) RBA_IOEXTFSCINJS_NUM_USED_CHANNELS) )
            {
                /* increment idxUsedCh_u8 in status struct */
                rba_IoExtFscInjS_xSetActStatus_st.idxUsedCh_u8 = idxUsedCh_u8 + 1;

                /* Continue with next dev/ch */
                if ( E_OK != rba_IoExtFscInjS_SetActWRStartReg(idxUsedCh_u8 + 1) )
                {
                    /* When we get here, the error bit is already set */
                    /* since there is no SPI callback pending now, */
                    /* we have to call the Higher SW callback directly */
                    if ( NULL_PTR != xCallback_pfct )
                    {
                        xCallback_pfct();
                    }
                }
            }
            else
            {
                /* release the method */
                rba_IoExtFscInjS_xSetActStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

                /* if existing call the user callback */
                if ( NULL_PTR != xCallback_pfct )
                {
                    xCallback_pfct();
                }
            }
        }
    }
}

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */

/*! @} */
