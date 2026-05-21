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

typedef struct
{
    sint32                              xPhysval_s32;    /* Set value                                           */
    rba_IoExtFscInjS_xMethodStatus_ten  stState_en;      /* Control word to control the control data            */
    uint8                               xDramInst_u8;    /* Counter for multiple callback calls for one Set     */
    uint8                               idxParameter_u8; /* Index of parameter in parameter array               */
} rba_IoExtFscInjS_xSetGlobParaStatus_tst;

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"
/* Communication buffers for global data */
/* For the SET interfaces I require only one buffer (for all DRam Instances)  */
/* because the data is equal in all DRam Instances. */
uint16 rba_IoExtFscInjS_xComBufSetGlobPara_u16;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
static rba_IoExtFscInjS_xSetGlobParaStatus_tst rba_IoExtFscInjS_xSetGlobParaStatus_st;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"
static void rba_IoExtFscInjS_SetGlobalParameterCbk(void);
static Std_ReturnType rba_IoExtFscInjS_SetGlobalParameterActvMethod (uint8 xDramInst_u8);

/*!
 ***************************************************************************************************
 * \brief Set a global parameter in all dram instances.
 *
 * Calling this function triggers updating the given parameter in the first DRAM instance (= channel).
 * After the SPI method has finished, the next DRAM instance will be updated.
 * When update of all DRAM instances is finished, the configured callback function (if any) is triggered.
 * When an error occurs, common error bit is set.
 * The parameter shall be provided in physical representation.
 * It will be automatically transformed into a machine coded value.
 * Only one global parameter can be set at the same time.
 * Further requests will be rejected until the first one is completed.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          idxParameter_cu8 index of parameter in parameter array
 * \param [in]          xPhysval_cs32 physical value
 *
 * \retval E_OK         First DRAM instance will be updated, configured callback is triggered on error or success
 * \retval E_NOT_OK     Error while updating first DRAM instance, configured callback will not be called
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_SetGlobalParameter ( const uint8 idxParameter_cu8, const sint32 xPhysval_cs32 )
{
    Std_ReturnType                  retValue_u8;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscInjS_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        /* Only variable parameters can be changed */
        if ( RBA_IOEXTFSCINJS_PARA_TYPE_VAR_INTF_VAR
          == rba_IoExtFscInjS_xParaInfo_cast[idxParameter_cu8].xType_en )
        {
            /* be reentrant, use lock as short as possible */
            SchM_Enter_rba_IoExtFscInjS_SpiRequest();
            if ( RBA_IOEXTFSCINJS_SPIGETREQ_FREE == rba_IoExtFscInjS_xSetGlobParaStatus_st.stState_en )
            {
                rba_IoExtFscInjS_xSetGlobParaStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_BUSY;
                retValue_u8 = E_OK;
            }
            SchM_Exit_rba_IoExtFscInjS_SpiRequest();

            if ( E_OK == retValue_u8 )
            {
                /* The parameter must be equal in the DRAMs of all DRAM instances */
                /* => I need to download the parameter to all channels            */
                rba_IoExtFscInjS_xSetGlobParaStatus_st.xDramInst_u8 = RBA_IOEXTFSCINJS_DRAMINST0;
                rba_IoExtFscInjS_xSetGlobParaStatus_st.xPhysval_s32 = xPhysval_cs32;
                rba_IoExtFscInjS_xSetGlobParaStatus_st.idxParameter_u8 = idxParameter_cu8;
                retValue_u8 = rba_IoExtFscInjS_SetGlobalParameterActvMethod(RBA_IOEXTFSCINJS_DRAMINST0);
            }
        }
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Activate SPI method to update a parameter of one DRAM instance.
 *
 * Start SPI method via rba_IoExtFscSrv.
 *
 * \param [in]          xDramInst_u8 the DRAM instance to update
 *
 * \retval E_OK         SPI Method is started without error
 * \retval E_NOT_OK     SPI Method returned error, there will be no SPI callback
 ***************************************************************************************************
 */
static Std_ReturnType rba_IoExtFscInjS_SetGlobalParameterActvMethod (uint8 xDramInst_u8)
{
    Std_ReturnType                  retValue_u8 = E_OK;
    rba_IoExtFscInjS_xUnit_ten      xUnit_en;
    rba_IoExtFscSrv_MethodId_ten    idxSpiMeth_en;
    uint16                          xAddr_u16;
    uint16                          xCodeValue_u16;
    uint8                           idxInstOnDev_u8;
    uint8                           idxParameter_u8;
    sint16                          xRTOffset_s16;
    uint8                           xValueIdx_u8;

    /* Get parameter index */
    idxParameter_u8 = rba_IoExtFscInjS_xSetGlobParaStatus_st.idxParameter_u8;

    /* Get parameter unit */
    xUnit_en = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_u8].xUnit_en;

    /* Convert physical unit into hex code value */
    xCodeValue_u16 = rba_IoExtFscInjS_Phys2Hex ( xUnit_en, rba_IoExtFscInjS_xSetGlobParaStatus_st.xPhysval_s32 );

    /* For variable parameters, xValueIdx_u8 is the index for xParaVarAddr_pcau8 */
    xValueIdx_u8 = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_u8].xValueIdx_u8;

    /* Get the base address of this DRam Instance */
    xAddr_u16 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].xDRamInstBaseAddr_u16;

    /* Calculate the absolute dram address for this parameter by adding the relative address to the base address */
    xAddr_u16 += rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].xParaVarAddr_pcau8[xValueIdx_u8];

    /* Compensation of the code runtime offset */
    xRTOffset_s16 = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_u8].xRTOffset_s16;
    if ( 0 != xRTOffset_s16 )
    {
        xCodeValue_u16 = Mfx_Sub_u16s16_u16( xCodeValue_u16, xRTOffset_s16 );
    }

    rba_IoExtFscInjS_xComBufSetGlobPara_u16 = xCodeValue_u16;

    /* Get the "parameter" SpiMethod and the parameter address in eMGS DRAM for this channel */
    idxSpiMeth_en = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxSpiMethGlobSetPara_en;

    /* Request a parameter update */
    if ( E_OK != rba_IoExtFscSrv_ActvMethod(idxSpiMeth_en, xAddr_u16, &rba_IoExtFscInjS_SetGlobalParameterCbk) )
    {
        idxInstOnDev_u8 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxDev_u8;
        /* store error and release method */
        rba_IoExtFscInjS_SetCommonError(idxInstOnDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPIREQ);

#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                   RBA_IOEXTFSCINJS_SERVICE_ID_SETGLOBALPARAMETER, RBA_IOEXTFSCINJS_DET_ID_SPIREQ);
#endif

        rba_IoExtFscInjS_xSetGlobParaStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;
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
static void rba_IoExtFscInjS_SetGlobalParameterCbk (void)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we are only called internally */
    uint8  idxInstOnDev_u8;
    uint8  xDramInst_u8;
    uint32 methodError_u32;
    void   (*xCallback_pfct)(void);
    uint8  idxParameter_u8;
    uint8  idxCallback_u8;

    if ( RBA_IOEXTFSCINJS_SPIGETREQ_BUSY == rba_IoExtFscInjS_xSetGlobParaStatus_st.stState_en )
    {
        /* be reentrant, use lock as short as possible */
        SchM_Enter_rba_IoExtFscInjS_SpiRequest();
        xDramInst_u8 = rba_IoExtFscInjS_xSetGlobParaStatus_st.xDramInst_u8;
        rba_IoExtFscInjS_xSetGlobParaStatus_st.xDramInst_u8 ++;
        SchM_Exit_rba_IoExtFscInjS_SpiRequest();

        /* Get parameter index */
        idxParameter_u8 = rba_IoExtFscInjS_xSetGlobParaStatus_st.idxParameter_u8;

        /* Get parameter callback index */
        idxCallback_u8 = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_u8].xCallbackIdx_u8;

        /* Store user callback pointer on stack, because it may be overwritten as soon as we set RBA_IOEXTFSCINJS_SPIGETREQ_FREE */
        xCallback_pfct = rba_IoExtFscInjS_xParaCbk_catpfct [idxCallback_u8];

        /* check the communication errors */
        if(   ( E_OK != rba_IoExtFscSrv_GetMethodError(rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxSpiMethGlobSetPara_en,
                                                       &methodError_u32 ) )
           || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
          )
        {
            /* store the error in device specific common error status */
            idxInstOnDev_u8 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxDev_u8;
            rba_IoExtFscInjS_SetCommonError(idxInstOnDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPITX);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                   RBA_IOEXTFSCINJS_SERVICE_ID_SETGLOBALPARAMETER, RBA_IOEXTFSCINJS_DET_ID_SPITX);
#endif
            /* release the method */
            rba_IoExtFscInjS_xSetGlobParaStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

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
                if ( E_OK != rba_IoExtFscInjS_SetGlobalParameterActvMethod (xDramInst_u8) )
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
                rba_IoExtFscInjS_xSetGlobParaStatus_st.stState_en = RBA_IOEXTFSCINJS_SPIGETREQ_FREE;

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
