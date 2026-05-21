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

/* Struct for control data of Get Interfaces */
/* Since the Get of parameter/dataset from the device is split into Request and Callback, I need */
/* some control data to keep in Mind what I am supposed to do. */
typedef struct
{
    rba_IoExtFscInjS_xDatasetPhys_tst*  datasetPhys_pst;            /* Pointer to where to write the fetched param */
    rba_IoExtFscInjS_xMethodStatus_ten  stState_en;                 /* Control word to control the control data */
    uint8                               xDramInst_u8;               /* Counter for multiple callback calls for one Get */
    uint8                               idxParaDataset_u8;          /* Index of dataset in the parameter array */
} rba_IoExtFscInjS_xGetGlobDSetStatus_tst;



/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
/* Communication buffers for global data */
/* For The GET interfaces I need a separate buffer for every DRam Instance because I have to */
/* read the data from all separate DRam Instances and check if they are equal! */
rba_IoExtFscInjS_xDatasetHex_tst rba_IoExtFscInjS_xComBufGetGlobDSet_ast[RBA_IOEXTFSCINJS_MAX_DRAMINSTS];

static rba_IoExtFscInjS_xGetGlobDSetStatus_tst rba_IoExtFscInjS_xGetGlobDSetStatus_st;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"
static void rba_IoExtFscInjS_GetGlobalDatasetCbk(void);
static Std_ReturnType rba_IoExtFscInjS_GetGlobalDatasetActvMethod(uint8 xDramInst_u8);

/*!
 ***************************************************************************************************
 * \brief Read a dataset in all DRAM instances and convert it to physical values
 *
 * Calling this function triggers the reading of the given dataset in the first DRAM instance (= channel).
 * After the SPI method has finished, the next DRAM instance will be processed.
 * When reading of all DRAM instances is finished, the values are checked for consistency.
 * When consistency check is finished, the configured callback function (if any) is triggered.
 * When an error occurs, common error bit will be set.
 * Only one global parameter can be requested at the same time.
 *
 * Further requests to this function will be rejected until the first one is completed.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          idxParaDataset_u8 index of DatasetParameter (DSet0..3)
 * \param [out]         xDSetPhys_cpv address of destination to write the physical dataset to
 *
 * \retval E_OK         First DRAM instance will be read, configured callback is triggered on error or success
 * \retval E_NOT_OK     Error while reading first DRAM instance, configured callback will not be called
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_GetGlobalDataset ( const uint8 idxParaDataset_cu8, void * const xDSetPhys_cpv )
{
    Std_ReturnType retValue_u8;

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
            if ( RBA_IOEXTFSCINJS_SPIGETREQ_FREE == rba_IoExtFscInjS_xGetGlobDSetStatus_st.stState_en )
            {
                /* it is free, thus block it and locally store that this instance is allowed */
                /*  to use the method */
                rba_IoExtFscInjS_xGetGlobDSetStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_BUSY;
                retValue_u8 = E_OK;
            }
            SchM_Exit_rba_IoExtFscInjS_SpiRequest();

            if ( E_OK == retValue_u8 )
            {
                /* MR12 RULE 11.5 VIOLATION: Dataset pointer is given by interface, therefore it is necessary to cast to own implementation type */
                rba_IoExtFscInjS_xGetGlobDSetStatus_st.datasetPhys_pst   = (rba_IoExtFscInjS_xDatasetPhys_tst * const) xDSetPhys_cpv;
                rba_IoExtFscInjS_xGetGlobDSetStatus_st.xDramInst_u8      = RBA_IOEXTFSCINJS_DRAMINST0;
                rba_IoExtFscInjS_xGetGlobDSetStatus_st.idxParaDataset_u8 = idxParaDataset_cu8;

                /* we have to fetch the dataset from *ALL* DRam Instances and then check if they are all the same! */
                /* start with the first one */
                retValue_u8 = rba_IoExtFscInjS_GetGlobalDatasetActvMethod( RBA_IOEXTFSCINJS_DRAMINST0 );
            }
        }
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Activate SPI method to read one dataset of one DRAM instance.
 *
 * Start SPI method via rba_IoExtFscSrv.
 *
 * \param [in]          xDramInst_u8 the DRAM instance to update
 *
 * \retval E_OK         SPI Method is started without error
 * \retval E_NOT_OK     SPI Method returned error, there will be no SPI callback
 ***************************************************************************************************
 */
static Std_ReturnType rba_IoExtFscInjS_GetGlobalDatasetActvMethod(uint8 xDramInst_u8)
{
    Std_ReturnType                retValue_u8 = E_OK;
    rba_IoExtFscSrv_MethodId_ten  idxSpiMeth_en;
    uint16                        xDatasetDRamAddr_u16;
    uint8                         idxInstOnDev_u8;
    uint8                         idxParaDataset_u8;
    uint8                         xValueIdx_u8;

    /* Get the SPI method which is assigned to get the Dataset from this particular DRam Inst */
    idxSpiMeth_en         = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxSpiMethGlobGetDSet_en;

    /* Calculate the DRAM address of the dataset */
    idxParaDataset_u8     = rba_IoExtFscInjS_xGetGlobDSetStatus_st.idxParaDataset_u8;
    xValueIdx_u8          = rba_IoExtFscInjS_xParaInfo_cast[idxParaDataset_u8].xValueIdx_u8;
    xDatasetDRamAddr_u16  = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].xDRamInstBaseAddr_u16;
    xDatasetDRamAddr_u16 += rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].xParaVarGrpAddr_pcau8[xValueIdx_u8];

    /* Request to fetch the dataset content */
    if ( E_OK != rba_IoExtFscSrv_ActvMethod(idxSpiMeth_en, xDatasetDRamAddr_u16, &rba_IoExtFscInjS_GetGlobalDatasetCbk))
    {
        idxInstOnDev_u8 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxDev_u8;
        /* store error and release method */
        rba_IoExtFscInjS_SetCommonError(idxInstOnDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPIREQ);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                               RBA_IOEXTFSCINJS_SERVICE_ID_GETGLOBALDATASET, RBA_IOEXTFSCINJS_DET_ID_SPIREQ);
#endif
        rba_IoExtFscInjS_xGetGlobDSetStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;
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
static void rba_IoExtFscInjS_GetGlobalDatasetCbk(void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */

    Std_ReturnType                     result_u8;
    rba_IoExtFscInjS_xDatasetPhys_tst* xDSetPhys_pv;
    uint32                             methodError_u32;
    uint8                              ctDramInstCbk_u8;
    uint8                              xCallbackIdx_u8;
    uint8                              idxInstOnDev_u8 = 0;
    uint8                              idxParameter_u8;
    void                               (*xCallback_pfct)(void);
#if ( RBA_IOEXTFSCINJS_MAX_DRAMINSTS > 1 )
    uint8                              xDramInst_u8;
#endif

    if ( RBA_IOEXTFSCINJS_SPIGETREQ_BUSY == rba_IoExtFscInjS_xGetGlobDSetStatus_st.stState_en )
    {
        /* be reentrant, use lock as short as possible */
        SchM_Enter_rba_IoExtFscInjS_SpiRequest();
        ctDramInstCbk_u8 = rba_IoExtFscInjS_xGetGlobDSetStatus_st.xDramInst_u8;
        rba_IoExtFscInjS_xGetGlobDSetStatus_st.xDramInst_u8 ++;
        SchM_Exit_rba_IoExtFscInjS_SpiRequest();

        /* Get parameter index */
        idxParameter_u8 = rba_IoExtFscInjS_xGetGlobDSetStatus_st.idxParaDataset_u8;

        /* Get parameter callback index */
        xCallbackIdx_u8 = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_u8].xCallbackIdx_u8;

        /* Store user callback pointer on stack, because it may be overwritten as soon as we set RBA_IOEXTFSCINJS_SPIGETREQ_FREE */
        xCallback_pfct = rba_IoExtFscInjS_xParaCbk_catpfct [xCallbackIdx_u8];

        /* Check if SPI transmission was successful */
        if(   ( E_OK != rba_IoExtFscSrv_GetMethodError ( rba_IoExtFscInjS_xDRamInstInfo_cast[ctDramInstCbk_u8].idxSpiMethGlobGetDSet_en,
                                                         &methodError_u32 ) )
           || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
          )
        {
            /* store the error in device specific common error status */
            idxInstOnDev_u8 = rba_IoExtFscInjS_xDRamInstInfo_cast[ctDramInstCbk_u8].idxDev_u8;
            rba_IoExtFscInjS_SetCommonError(idxInstOnDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPITX);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                   RBA_IOEXTFSCINJS_SERVICE_ID_GETGLOBALDATASET, RBA_IOEXTFSCINJS_DET_ID_SPITX);
#endif

            /* Release */
            rba_IoExtFscInjS_xGetGlobDSetStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

            /* Call the Higher SW callback */
            if ( NULL_PTR != xCallback_pfct )
            {
                xCallback_pfct();
            }
        }
        else
        {
            ctDramInstCbk_u8 ++;

            if ( ctDramInstCbk_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_DRAMINSTS) )
            {
                /* Continue with next DRAM instance */
                if ( E_OK != rba_IoExtFscInjS_GetGlobalDatasetActvMethod( ctDramInstCbk_u8 ) )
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
                /* Now all SPI communications have been completed! */
                /* Load the control data for this physical value */
                /* xDSetPhys_pv => Address where to write the dataset to */
                xDSetPhys_pv    = rba_IoExtFscInjS_xGetGlobDSetStatus_st.datasetPhys_pst;
                result_u8       = E_OK;

                /* If we have more than 1 DRam Instance we need to check if all have the equal content */
#if ( RBA_IOEXTFSCINJS_MAX_DRAMINSTS > 1 )
                /* Check if all DRam instances contain the same dataset content */
                for ( xDramInst_u8 = (((uint8) RBA_IOEXTFSCINJS_DRAMINST0) + 1u); xDramInst_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_DRAMINSTS); xDramInst_u8++ )
                {
                    /* Compare datasets */
                    if ( E_OK != rba_IoExtFscInjS_CompDSetHex( &rba_IoExtFscInjS_xComBufGetGlobDSet_ast[RBA_IOEXTFSCINJS_DRAMINST0],
                                                               &rba_IoExtFscInjS_xComBufGetGlobDSet_ast[xDramInst_u8] ) )
                    {
                        /* ERROR! The actual DRam Instance does not contain the correct dataset content! */
                        result_u8 = E_NOT_OK;
                        rba_IoExtFscInjS_SetCommonError(idxInstOnDev_u8, RBA_IOEXTFSCINJS_POS_CE_VALDIFF);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
                        (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                               RBA_IOEXTFSCINJS_SERVICE_ID_GETGLOBALDATASET, RBA_IOEXTFSCINJS_DET_ID_VALDIFF);
#endif
                    }
                }
#endif
                if ( NULL_PTR != xDSetPhys_pv )
                {
                    if ( E_OK == result_u8 )
                    {
                        rba_IoExtFscInjS_DSetHex2Phys( &rba_IoExtFscInjS_xComBufGetGlobDSet_ast[RBA_IOEXTFSCINJS_DRAMINST0],
                                                              xDSetPhys_pv );
                    }
                    else
                    {
                        /* set default value, which could not damage the asic */
                        xDSetPhys_pv -> iBoostMin_s32 = 0x0;
                        xDSetPhys_pv -> iBoostMax_s32 = 0x0;
                        xDSetPhys_pv -> iPullMin_s32  = 0x0;
                        xDSetPhys_pv -> iPullMax_s32  = 0x0;
                        xDSetPhys_pv -> iHoldMin_s32  = 0x0;
                        xDSetPhys_pv -> iHoldMax_s32  = 0x0;
                        xDSetPhys_pv -> tiBoost_u32   = 0x0;
                        xDSetPhys_pv -> tiPull_u32    = 0x0;
                        xDSetPhys_pv -> numBoost_u8   = 0x1;
                    }
                }
                /* Release */
                rba_IoExtFscInjS_xGetGlobDSetStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

                /* Call the Higher SW callback */
                if ( NULL_PTR != xCallback_pfct )
                {
                    xCallback_pfct();
                }
            }
        }
    }
}
/**************************************************************************************************/

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */

/*! @} */
