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
    uint8                               ctDramInstCbk_u8;
    uint8                               idxParaDataset_u8;
} rba_IoExtFscInjS_xSetGlobDSetStatus_tst;

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
/* Communication buffers for global data */
/* For the SET interfaces I require only one buffer (for all DRam Instances) because the data */
/* is equal in all DRam Instances. */
rba_IoExtFscInjS_xDatasetHex_tst rba_IoExtFscInjS_xComBufSetGlobDSet_st;

static rba_IoExtFscInjS_xSetGlobDSetStatus_tst rba_IoExtFscInjS_xSetGlobDSetStatus_st;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"
static void rba_IoExtFscInjS_SetDSetCbk(void);
static Std_ReturnType rba_IoExtFscInjS_SetDSetActvMethod(uint8 xDramInst_u8);

/*!
 ***************************************************************************************************
 * \brief Convert a dataset from physical values to hex values and write the hex values to all DRAM instances
 *
 * Calling this function triggers updating the given dataset in the first DRAM instance (= channel).
 * After the SPI method has finished, the next DRAM instance will be updated.
 * When update of all DRAM instances is finished, the configured callback function (if any) is triggered.
 * When an error occurs, common error bit is set.
 * The dataset shall be provided in physical representation.
 * It will be automatically transformed into a machine coded value.
 * Only one global dataset can be set at the same time.
 * Further requests will be rejected until the first one is completed.
 *
 * \note                This function is only called indirectly with generated Macros which
 *                      are accessible via rba_IoSigFsc.
 *
 * \param [in]          idxParaDataset_cu8 number of dataset (dset0..3) in parameter array
 * \param [in]          xDSetPhys_cpcv address of source dataset with physical values
 *
 * \retval E_OK         First DRAM instance will be updated, configured callback is triggered on error or success
 * \retval E_NOT_OK     Error while updating first DRAM instance, configured callback will not be called
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_SetGlobalDataset ( const uint8 idxParaDataset_cu8, const void * const xDSetPhys_cpcv )
{
    Std_ReturnType       retValue_u8;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscInjS_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        if (    RBA_IOEXTFSCINJS_PARA_TYPE_VARGRP_INTF_DSET
             == rba_IoExtFscInjS_xParaInfo_cast[idxParaDataset_cu8].xType_en )
        {
            /* be reentrant, use lock as short as possible */
            SchM_Enter_rba_IoExtFscInjS_SpiRequest();
            if ( RBA_IOEXTFSCINJS_SPIGETREQ_FREE == rba_IoExtFscInjS_xSetGlobDSetStatus_st.stState_en )
            {
                /* it is free, thus block it and locally store that this instance is allowed */
                /*  to use the method */
                rba_IoExtFscInjS_xSetGlobDSetStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_BUSY;
                retValue_u8 = E_OK;
            }
            SchM_Exit_rba_IoExtFscInjS_SpiRequest();

            /* now the method is reserved for this instance, processing can start */
            if ( E_OK == retValue_u8 )
            {
                rba_IoExtFscInjS_xSetGlobDSetStatus_st.ctDramInstCbk_u8 = (uint8) RBA_IOEXTFSCINJS_DRAMINST0;
                rba_IoExtFscInjS_xSetGlobDSetStatus_st.idxParaDataset_u8 = idxParaDataset_cu8;

                /* Convert physical values to hex values                                                  */
                /* MR12 RULE 11.5 VIOLATION: Dataset pointer is given by interface, therefore it is necessary to cast to own implementation type */
                rba_IoExtFscInjS_DSetPhys2Hex( (const rba_IoExtFscInjS_xDatasetPhys_tst *) xDSetPhys_cpcv,
                                                               &rba_IoExtFscInjS_xComBufSetGlobDSet_st );

                /* The datasets must be equal in the DRAMs of all DRAM instances                          */
                /* => I need to download the Dataset to all channels                                      */
                retValue_u8 = rba_IoExtFscInjS_SetDSetActvMethod (RBA_IOEXTFSCINJS_DRAMINST0);
            }
        }
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Activate SPI method to update one dataset of one DRAM instance.
 *
 * Start SPI method via rba_IoExtFscSrv.
 *
 * \param [in]          xDramInst_u8 the DRAM instance to update
 *
 * \retval E_OK         SPI Method is started without error
 * \retval E_NOT_OK     SPI Method returned error, there will be no SPI callback
 ***************************************************************************************************
 */
static Std_ReturnType rba_IoExtFscInjS_SetDSetActvMethod(uint8 xDramInst_u8)
{
    Std_ReturnType               retValue_u8 = E_OK;
    uint8                        idxInstOnDev_u8;
    uint16                       xDatasetDRamAddr_u16;
    uint8                        idxParaDataset_u8;
    rba_IoExtFscSrv_MethodId_ten idxSpiMeth_en;
    uint8                        xValueIdx_u8;

    idxParaDataset_u8 = rba_IoExtFscInjS_xSetGlobDSetStatus_st.idxParaDataset_u8;

    /* Get the "dataset" SpiMethod and the dataset address in eMGS DRAM for this channel  */
    idxSpiMeth_en         = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxSpiMethGlobSetDSet_en;
    xValueIdx_u8          = rba_IoExtFscInjS_xParaInfo_cast[idxParaDataset_u8].xValueIdx_u8;
    xDatasetDRamAddr_u16  = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].xDRamInstBaseAddr_u16;
    xDatasetDRamAddr_u16 += rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].xParaVarGrpAddr_pcau8[xValueIdx_u8];

    /* Request a dataset update */
    if ( E_OK != rba_IoExtFscSrv_ActvMethod(idxSpiMeth_en, xDatasetDRamAddr_u16, &rba_IoExtFscInjS_SetDSetCbk) )
    {
        idxInstOnDev_u8 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxDev_u8;
        /* store error and release method */
        rba_IoExtFscInjS_SetCommonError(idxInstOnDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPIREQ);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                   RBA_IOEXTFSCINJS_SERVICE_ID_SETGLOBALDATASET, RBA_IOEXTFSCINJS_DET_ID_SPIREQ);
#endif
        rba_IoExtFscInjS_xSetGlobDSetStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;
        retValue_u8 = E_NOT_OK;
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
static void rba_IoExtFscInjS_SetDSetCbk (void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint8   idxInstOnDev_u8;
    uint8   ctDramInstCbk_u8;
    uint32  methodError_u32;
    void    (*xCallback_pfct)(void);
    uint8   idxParameter_u8;
    uint8   idxCallback_u8;

    if ( RBA_IOEXTFSCINJS_SPIGETREQ_BUSY == rba_IoExtFscInjS_xSetGlobDSetStatus_st.stState_en )
    {
        /* be reentrant, use lock as short as possible */
        SchM_Enter_rba_IoExtFscInjS_SpiRequest();
        ctDramInstCbk_u8 = rba_IoExtFscInjS_xSetGlobDSetStatus_st.ctDramInstCbk_u8;
        rba_IoExtFscInjS_xSetGlobDSetStatus_st.ctDramInstCbk_u8 ++;
        SchM_Exit_rba_IoExtFscInjS_SpiRequest();

        /* Get parameter index */
        idxParameter_u8 = rba_IoExtFscInjS_xSetGlobDSetStatus_st.idxParaDataset_u8;

        /* Get parameter callback index */
        idxCallback_u8 = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_u8].xCallbackIdx_u8;

        /* Store user callback pointer on stack, because it may be overwritten as soon as we set RBA_IOEXTFSCINJS_SPIGETREQ_FREE */
        xCallback_pfct = rba_IoExtFscInjS_xParaCbk_catpfct [idxCallback_u8];

        /* check the communication errors */
        if(   ( E_OK != rba_IoExtFscSrv_GetMethodError( rba_IoExtFscInjS_xDRamInstInfo_cast[ctDramInstCbk_u8].idxSpiMethGlobSetDSet_en,
                                                        &methodError_u32 ) )
           || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
          )
        {
            /* store the error in device specific common error status */
            idxInstOnDev_u8 = rba_IoExtFscInjS_xDRamInstInfo_cast[ctDramInstCbk_u8].idxDev_u8;
            rba_IoExtFscInjS_SetCommonError(idxInstOnDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPITX);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                   RBA_IOEXTFSCINJS_SERVICE_ID_SETGLOBALDATASET, RBA_IOEXTFSCINJS_DET_ID_SPITX);
#endif
            /* release the method */
            rba_IoExtFscInjS_xSetGlobDSetStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

            /* if existing call the user callback */
            if ( NULL_PTR != xCallback_pfct )
            {
                xCallback_pfct();
            }
        }
        else
        {
            ctDramInstCbk_u8++;

            if ( ctDramInstCbk_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_DRAMINSTS) )
            {
                /* Continue with next DRAM instance */
                if ( E_OK != rba_IoExtFscInjS_SetDSetActvMethod(ctDramInstCbk_u8) )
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
                rba_IoExtFscInjS_xSetGlobDSetStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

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
