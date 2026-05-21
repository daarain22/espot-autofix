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

#include "Mfx.h"
#if (!defined(MFX_AR_RELEASE_MAJOR_VERSION) || (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCINJS_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MFX_AR_RELEASE_MINOR_VERSION) || (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCINJS_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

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
    sint32*                             xDestPtr_ps32;      /* Pointer to where to write the fetched param.        */
    rba_IoExtFscInjS_xMethodStatus_ten  stState_en;         /* Control word to control the control data            */
    uint8                               xDramInst_u8;       /* Counter for multiple callback calls for one Get     */
    uint8                               idxParameter_u8;    /* Index of parameter in parameter array               */
} rba_IoExtFscInjS_xGetGlobParaStatus_tst;

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"
/* Communication buffers for global data */
/* For The GET interfaces I need a separate buffer for every DRam Instance because I have to */
/* read the data from all separate DRam Instances and check if they are equal! */
uint16 rba_IoExtFscInjS_xComBufGetGlobPara_au16[RBA_IOEXTFSCINJS_MAX_DRAMINSTS];
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static rba_IoExtFscInjS_xGetGlobParaStatus_tst rba_IoExtFscInjS_xGetGlobParaStatus_st;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"
static void rba_IoExtFscInjS_GetGlobalParameterCbk(void);
static Std_ReturnType rba_IoExtFscInjS_GetGlobalParameterActvMethod(uint8 xDramInst_u8);


/*!
 ***************************************************************************************************
 * \brief Get a global parameter from all dram instances and verify consistency.
 *
 * Calling this function triggers reading the given parameter in the first DRAM instance (= channel).
 * After the SPI method has finished, the next DRAM instance will be read.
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
 * \param [in]          idxParameter_cu8 index of parameter in parameter array
 * \param [out]         xDest_cps32 address of destination to write the physical value to
 *
 * \retval E_OK         First DRAM instance will be updated, configured callback is triggered on error or success
 * \retval E_NOT_OK     Error while updating first DRAM instance, configured callback will not be called
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_GetGlobalParameter ( const uint8 idxParameter_cu8, sint32 * const xDest_cps32 )
{
    Std_ReturnType                  retValue_u8;
    rba_IoExtFscInjS_ParaType_ten   xType_en;
    uint8                           xValueIdx_u8;
    uint16                          xCodeValue_u16;
    sint16                          xRTOffset_s16;
    rba_IoExtFscInjS_xUnit_ten      xUnit_en;
    sint32                          physVal_s32;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscInjS_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        xType_en = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_cu8].xType_en;

        /* Variable parameters */
        if ( RBA_IOEXTFSCINJS_PARA_TYPE_VAR_INTF_VAR == xType_en )
        {
            /* be reentrant, use lock as short as possible */
            SchM_Enter_rba_IoExtFscInjS_SpiRequest();
            if ( RBA_IOEXTFSCINJS_SPIGETREQ_FREE == rba_IoExtFscInjS_xGetGlobParaStatus_st.stState_en )
            {
                rba_IoExtFscInjS_xGetGlobParaStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_BUSY;
                retValue_u8 = E_OK;
            }
            SchM_Exit_rba_IoExtFscInjS_SpiRequest();

            if ( E_OK == retValue_u8 )
            {
                rba_IoExtFscInjS_xGetGlobParaStatus_st.xDestPtr_ps32    = xDest_cps32;
                rba_IoExtFscInjS_xGetGlobParaStatus_st.xDramInst_u8     = RBA_IOEXTFSCINJS_DRAMINST0;
                rba_IoExtFscInjS_xGetGlobParaStatus_st.idxParameter_u8  = idxParameter_cu8;

                /* we have to fetch the dataset from *ALL* DRam Instances and then check if they are all the same! */
                /* start with the first one */
                retValue_u8 = rba_IoExtFscInjS_GetGlobalParameterActvMethod(RBA_IOEXTFSCINJS_DRAMINST0);
            }
        }
        /* Constant parameters */
        if (    ( RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_CONFIG == xType_en )
             || ( RBA_IOEXTFSCINJS_PARA_TYPE_CONST_INTF_VAR == xType_en )    )
        {
            /* Get index of constant value */
            xValueIdx_u8 = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_cu8].xValueIdx_u8;

            /* Get the constant value */
            xCodeValue_u16 = (uint16)rba_IoExtFscInjS_xParaConst_cas32[xValueIdx_u8];

            /* Compensation of the code runtime offset */
            xRTOffset_s16 = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_cu8].xRTOffset_s16;
            if ( 0 != xRTOffset_s16 )
            {
                xCodeValue_u16 = Mfx_Add_u16s16_u16( xCodeValue_u16, xRTOffset_s16 );
            }

            /* Get parameter unit */
            xUnit_en = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_cu8].xUnit_en;

            /* Convert the code value into physical value */
            physVal_s32 = rba_IoExtFscInjS_Hex2Phys( xUnit_en, xCodeValue_u16 );

            /* Store the value */
            *xDest_cps32 = physVal_s32;

            /* This is finnish but not the end */
            retValue_u8 = E_OK;
        }
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Activate SPI method to read a parameter of one DRAM instance.
 *
 * Start SPI method via rba_IoExtFscSrv.
 *
 * \param [in]          xDramInst_u8 the DRAM instance to update
 *
 * \retval E_OK         SPI Method is started without error
 * \retval E_NOT_OK     SPI Method returned error, there will be no SPI callback
 ***************************************************************************************************
 */
static Std_ReturnType rba_IoExtFscInjS_GetGlobalParameterActvMethod(uint8 xDramInst_u8)
{
    Std_ReturnType               retValue_u8 = E_OK;
    rba_IoExtFscSrv_MethodId_ten idxSpiMeth_en;
    uint16                       xAddr_u16;
    uint8                        idxInstOnDev_u8;
    uint8                        idxParameter_u8;
    uint8                        xValueIdx_u8;

    /* Get the SPI method which is assigned to get the Parameter from this particular DRamInst */
    idxSpiMeth_en = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxSpiMethGlobGetPara_en;

    /* Get parameter index */
    idxParameter_u8 = rba_IoExtFscInjS_xGetGlobParaStatus_st.idxParameter_u8;

    /* For variable parameters, xValueIdx_u8 is the index for xParaVarAddr_pcau8 */
    xValueIdx_u8 = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_u8].xValueIdx_u8;

    /* Get the base address of this DRam Instance */
    xAddr_u16 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].xDRamInstBaseAddr_u16;

    /* Calculate the absolute dram address for this parameter by adding the relative address to the base address */
    xAddr_u16 += rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].xParaVarAddr_pcau8[xValueIdx_u8];

    /* Request to fetch the parameter content       */
    if ( E_OK != rba_IoExtFscSrv_ActvMethod(idxSpiMeth_en, xAddr_u16, &rba_IoExtFscInjS_GetGlobalParameterCbk) )
    {
        idxInstOnDev_u8 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxDev_u8;
        /* store error and release method */
        rba_IoExtFscInjS_SetCommonError(idxInstOnDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPIREQ);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                               RBA_IOEXTFSCINJS_SERVICE_ID_GETGLOBALPARAMETER, RBA_IOEXTFSCINJS_DET_ID_SPIREQ);
#endif
        rba_IoExtFscInjS_xGetGlobParaStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;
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
static void rba_IoExtFscInjS_GetGlobalParameterCbk(void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    rba_IoExtFscInjS_xUnit_ten  xUnit_en;
    sint32*                     xDest_ps32;
    void                        (*xCallback_pfct)(void);
#if ( RBA_IOEXTFSCINJS_MAX_DRAMINSTS > 1 )
    uint8                       xDramInstCtr_u8;
#endif
    sint32                      physVal_s32;
    uint16                      xCodeValue_u16;
    uint8                       xDramInst_u8;
    uint8                       idxInstOnDev_u8;
    Std_ReturnType              result_u8;
    uint32                      methodError_u32;
    uint8                       idxParameter_u8;
    uint8                       idxCallback_u8;
    sint16                      xRTOffset_s16;

    if ( RBA_IOEXTFSCINJS_SPIGETREQ_BUSY == rba_IoExtFscInjS_xGetGlobParaStatus_st.stState_en )
    {
        /* be reentrant, use lock as short as possible */
        SchM_Enter_rba_IoExtFscInjS_SpiRequest();
        xDramInst_u8 = rba_IoExtFscInjS_xGetGlobParaStatus_st.xDramInst_u8;
        rba_IoExtFscInjS_xGetGlobParaStatus_st.xDramInst_u8 ++;
        SchM_Exit_rba_IoExtFscInjS_SpiRequest();

        /* Get parameter index */
        idxParameter_u8 = rba_IoExtFscInjS_xGetGlobParaStatus_st.idxParameter_u8;

        /* Get parameter callback index */
        idxCallback_u8 = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_u8].xCallbackIdx_u8;

        /* Store user callback pointer on stack, because it may be overwritten as soon as we set RBA_IOEXTFSCINJS_SPIGETREQ_FREE */
        xCallback_pfct = rba_IoExtFscInjS_xParaCbk_catpfct [idxCallback_u8];

        /* Get parameter unit */
        xUnit_en = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_u8].xUnit_en;

        /* Check if SPI transmission was successful */
        if(   ( E_OK != rba_IoExtFscSrv_GetMethodError( rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxSpiMethGlobGetPara_en,
                                                        &methodError_u32 ) )
           || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
          )
        {
            /* store the error in device specific common error status */
            idxInstOnDev_u8 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxDev_u8;
            rba_IoExtFscInjS_SetCommonError(idxInstOnDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPITX);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                   RBA_IOEXTFSCINJS_SERVICE_ID_GETGLOBALPARAMETER, RBA_IOEXTFSCINJS_DET_ID_SPITX);
#endif

            /* Release */
            rba_IoExtFscInjS_xGetGlobParaStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

            /* Call the Higher SW callback */
            if ( NULL_PTR != xCallback_pfct )
            {
                xCallback_pfct();
            }
        }
        else
        {
            xDramInst_u8 ++;

            if ( xDramInst_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_DRAMINSTS) )
            {
                /* Continue with next DRAM instance */
                if ( E_OK != rba_IoExtFscInjS_GetGlobalParameterActvMethod(xDramInst_u8) )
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

                /* xDest_ps32 => Address where to write that parameter to */
                xDest_ps32 = rba_IoExtFscInjS_xGetGlobParaStatus_st.xDestPtr_ps32;

                xCodeValue_u16 = rba_IoExtFscInjS_xComBufGetGlobPara_au16[RBA_IOEXTFSCINJS_DRAMINST0];
                result_u8 = E_OK;

                /* If we have more than 1 DRam Instance we need to check if all have the equal content */
        #if ( RBA_IOEXTFSCINJS_MAX_DRAMINSTS > 1 )
                /* Check if all DRam instances contain the same parameter content */
                for ( xDramInstCtr_u8 = (((uint8) RBA_IOEXTFSCINJS_DRAMINST0) + 1u);
                      xDramInstCtr_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_DRAMINSTS); xDramInstCtr_u8++ )
                {
                    if ( xCodeValue_u16 != rba_IoExtFscInjS_xComBufGetGlobPara_au16[xDramInstCtr_u8] )
                    {
                        /* ERROR! The DRam Instances contain different contents! */
                        result_u8 = E_NOT_OK;
                    }
                }
        #endif

                if ( E_OK == result_u8 )
                {
                    /* Compensation of the code runtime offset */
                    xRTOffset_s16 = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_u8].xRTOffset_s16;
                    if ( 0u != ((uint32) xRTOffset_s16) )
                    {
                        xCodeValue_u16 = Mfx_Add_u16s16_u16( xCodeValue_u16, xRTOffset_s16 );
                    }

                    /* Convert the code value into physical value */
                    physVal_s32 = rba_IoExtFscInjS_Hex2Phys( xUnit_en, xCodeValue_u16 );

                    /* Write physical value to destination */
                    if ( NULL_PTR != xDest_ps32 )
                    {
                        *xDest_ps32 = physVal_s32;
                    }
                }

                /* Release */
                rba_IoExtFscInjS_xGetGlobParaStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

                /* Call the Higher SW callback */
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
