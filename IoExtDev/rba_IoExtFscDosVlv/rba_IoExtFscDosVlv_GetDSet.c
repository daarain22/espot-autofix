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
 * \rba_comp rba_IoExtFscDosVlv
 *  @{
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

#include "rba_IoExtFscDosVlv.h"
#if (!defined(RBA_IOEXTFSCDOSVLV_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCDOSVLV_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCDOSVLV_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCDOSVLV_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#ifdef RBA_IOEXTFSCDOSVLV_CFG_MODULE_ACTIVE /* include rba_IoExtFscDosVlv.h before! */

#include "rba_IoExtFscDosVlv_Cfg_SchM.h"
#include "rba_IoExtFscDosVlv_Prv.h"

/*
 ***************************************************************************************************
 * Local type definitions
 ***************************************************************************************************
 */

/* Struct for control data of interface */
typedef struct
{
    rba_IoExtFscDosVlv_xDatasetPhys_tst*  datasetPhys_pst; /* Pointer to where to write the fetched param */
    rba_IoExtFscDosVlv_xMethodStatus_ten  stState_en;      /* Control word to control the control data    */
    uint8                                 idxPara_u8;      /* Index of dataset in parameter array         */
} rba_IoExtFscDosVlv_xGetDSetStatus_tst;

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCDOSVLV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDosVlv_MemMap.h"
rba_IoExtFscDosVlv_xDatasetHex_tst rba_IoExtFscDosVlv_xComBufGetSignalDSet_ast[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
static rba_IoExtFscDosVlv_xGetDSetStatus_tst rba_IoExtFscDosVlv_xGetDSetStatus_ast[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDosVlv_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCDOSVLV_START_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"
static Std_ReturnType rba_IoExtFscDosVlv_GetDatasetActvMethod(uint8 idxSig_u8);

/*!
 ***************************************************************************************************
 * \brief Read a dataset and convert it to physical values
 *
 * Calling this function triggers the reading of the given dataset.
 * After the SPI method has finished, the configured callback function (if any) is triggered.
 * When an error occurs, common error bit will be set.
 * Only one dataset per signal can be written at the same time.
 * Further requests to this function will be rejected until the first one is completed.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          idxSig_cu8 index of signal
 * \param [in]          idxPara_cu8 index of dataset in parameter array
 * \param [out]         xDSetPhys_cpv address of destination to write the physical dataset to
 *
 * \retval E_OK         Configured callback is triggered on error or success
 * \retval E_NOT_OK     Error while reading dataset, configured callback will not be called
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscDosVlv_GetDataset ( const uint8 idxSig_cu8, const uint8 idxPara_cu8, void * const xDSetPhys_cpv )
{
    Std_ReturnType retValue_u8;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscDosVlv_IsStateReady();

    /* Check that parameters of this function call are in valid range */
    if (   (RBA_IOEXTFSCDOSVLV_NUM_SIGNALS <= idxSig_cu8)
        || (RBA_IOEXTFSCDOSVLV_NUM_PARA <= idxPara_cu8) )
    {
        retValue_u8 = E_NOT_OK;
    }

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        if (    RBA_IOEXTFSCDOSVLV_PARA_TYPE_VARGRP_INTF_DSET
             == rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_cu8].xParaInfo_pcast[idxPara_cu8].xType_en )
        {
            /* be reentrant, use lock as short as possible */
            SchM_Enter_rba_IoExtFscDosVlv_SpiRequest();
            if ( RBA_IOEXTFSCDOSVLV_SPIMETH_FREE == rba_IoExtFscDosVlv_xGetDSetStatus_ast[idxSig_cu8].stState_en )
            {
                /* it is free, thus block it and locally store that this instance is allowed */
                /*  to use the method */
                rba_IoExtFscDosVlv_xGetDSetStatus_ast[idxSig_cu8].stState_en = RBA_IOEXTFSCDOSVLV_SPIMETH_BUSY;
                retValue_u8 = E_OK;
            }
            SchM_Exit_rba_IoExtFscDosVlv_SpiRequest();

            if ( E_OK == retValue_u8 )
            {
                /* MR12 RULE 11.5 VIOLATION: Dataset pointer is given by interface, therefore it is necessary to cast to own implementation type */
                rba_IoExtFscDosVlv_xGetDSetStatus_ast[idxSig_cu8].datasetPhys_pst = (rba_IoExtFscDosVlv_xDatasetPhys_tst * const) xDSetPhys_cpv;
                rba_IoExtFscDosVlv_xGetDSetStatus_ast[idxSig_cu8].idxPara_u8      = idxPara_cu8;
                retValue_u8 = rba_IoExtFscDosVlv_GetDatasetActvMethod( idxSig_cu8 );
            }
        }
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Activate SPI method to read one dataset.
 *
 * Start SPI method via rba_IoExtFscSrv.
 *
 * \param [in]          idxSig_u8 the signal index
 *
 * \retval E_OK         SPI Method is started without error
 * \retval E_NOT_OK     SPI Method returned error, there will be no SPI callback
 ***************************************************************************************************
 */
static Std_ReturnType rba_IoExtFscDosVlv_GetDatasetActvMethod ( uint8 idxSig_u8 )
{
    rba_IoExtFscSrv_MethodId_ten  idxSpiMeth_en;
    uint16                        xDatasetDRamAddr_u16;
    uint8                         idxDev_u8;
    uint8                         xValueIdx_u8;
    uint8                         idxPara_u8;
    Std_ReturnType                retValue_u8 = E_OK;

    /* Get the SPI method which is assigned to get the Dataset for this signal */
    idxSpiMeth_en         = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxSpiMethGetDSet_en;

    /* Calculate the DRAM address of the dataset */
    idxPara_u8            = rba_IoExtFscDosVlv_xGetDSetStatus_ast[idxSig_u8].idxPara_u8;
    xValueIdx_u8          = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xParaInfo_pcast[idxPara_u8].xValueIdx_u8;
    xDatasetDRamAddr_u16  = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xDRamBaseAddr_u16;
    xDatasetDRamAddr_u16 += rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xParaVarGrpAddr_pcau8[xValueIdx_u8];

    /* Request to fetch the dataset content */
    if ( E_OK != rba_IoExtFscSrv_ActvMethod(idxSpiMeth_en, xDatasetDRamAddr_u16, 
            rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].adrCbkSpiMethGetDSet_tpfct) )
    {
        idxDev_u8 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxDev_u8;
        /* store error and release method */
        rba_IoExtFscDosVlv_SetCommonError(idxDev_u8, RBA_IOEXTFSCDOSVLV_POS_CE_SPIREQ);
#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                               RBA_IOEXTFSCDOSVLV_SERVICE_ID_GETDATASET, RBA_IOEXTFSCDOSVLV_DET_ID_SPIREQ);
#endif
        rba_IoExtFscDosVlv_xGetDSetStatus_ast[idxSig_u8].stState_en = RBA_IOEXTFSCDOSVLV_SPIMETH_FREE;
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
void rba_IoExtFscDosVlv_GetSignalDSetCbk ( uint8 idxSig_u8 )
{
    /* rba_IoExtFscDosVlv_IsStateReady() not needed because we are only called internally */

    rba_IoExtFscDosVlv_xDatasetPhys_tst* xDSetPhys_pv;
    void                                 (*xCallback_pfct)(void);
    uint32                               methodError_u32;
    uint8                                xCallbackIdx_u8;
    uint8                                idxDev_u8;
    uint8                                idxPara_u8;

    if ( RBA_IOEXTFSCDOSVLV_SPIMETH_BUSY == rba_IoExtFscDosVlv_xGetDSetStatus_ast[idxSig_u8].stState_en )
    {
        /* Get parameter index */
        idxPara_u8 = rba_IoExtFscDosVlv_xGetDSetStatus_ast[idxSig_u8].idxPara_u8;

        /* Get parameter callback index */
        xCallbackIdx_u8 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xParaInfo_pcast[idxPara_u8].xCallbackIdx_u8;

        /* Store user callback pointer on stack, because it may be overwritten as soon as we set RBA_IOEXTFSCDOSVLV_SPIMETH_FREE */
        xCallback_pfct = rba_IoExtFscDosVlv_xParaCbk_catpfct [xCallbackIdx_u8];

        /* Check if SPI transmission was successful */
        if(   ( E_OK != rba_IoExtFscSrv_GetMethodError ( rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxSpiMethGetDSet_en,
                                                         &methodError_u32 ) )
           || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
          )
        {
            /* Store the error in device specific common error status */
            idxDev_u8 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxDev_u8;
            rba_IoExtFscDosVlv_SetCommonError(idxDev_u8, RBA_IOEXTFSCDOSVLV_POS_CE_SPITX);
#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                                   RBA_IOEXTFSCDOSVLV_SERVICE_ID_GETDATASET, RBA_IOEXTFSCDOSVLV_DET_ID_SPITX);
#endif

            /* Release */
            rba_IoExtFscDosVlv_xGetDSetStatus_ast[idxSig_u8].stState_en = RBA_IOEXTFSCDOSVLV_SPIMETH_FREE;

            /* Call the Higher SW callback */
            if ( NULL_PTR != xCallback_pfct )
            {
                xCallback_pfct();
            }
        }
        else
        {
            /* SPI communication has been completed! */
            /* xDSetPhys_pv => Address where to write the dataset to */
            xDSetPhys_pv = rba_IoExtFscDosVlv_xGetDSetStatus_ast[idxSig_u8].datasetPhys_pst;

            if ( NULL_PTR != xDSetPhys_pv )
            {
                rba_IoExtFscDosVlv_DSetHex2Phys( idxSig_u8, &rba_IoExtFscDosVlv_xComBufGetSignalDSet_ast[idxSig_u8], xDSetPhys_pv );
            }
            /* Release */
            rba_IoExtFscDosVlv_xGetDSetStatus_ast[idxSig_u8].stState_en = RBA_IOEXTFSCDOSVLV_SPIMETH_FREE;

            /* Call the Higher SW callback */
            if ( NULL_PTR != xCallback_pfct )
            {
                xCallback_pfct();
            }
        }
    }
}
/**************************************************************************************************/

#define RBA_IOEXTFSCDOSVLV_STOP_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

#endif /* RBA_IOEXTFSCDOSVLV_CFG_MODULE_ACTIVE */

/*! @} */
