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

#include "Mfx.h"
#if (!defined(MFX_AR_RELEASE_MAJOR_VERSION) || (MFX_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCDOSVLV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(MFX_AR_RELEASE_MINOR_VERSION) || (MFX_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCDOSVLV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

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
    sint32                               xSource_s32;     /* Set value                                           */
    rba_IoExtFscDosVlv_xMethodStatus_ten stState_en;      /* Control word to control the control data            */
    uint8                                idxPara_u8;      /* Index of parameter in parameter array               */
} rba_IoExtFscDosVlv_xSetParaStatus_tst;

/*
 ***************************************************************************************************
 * Global / Static variables
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCDOSVLV_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscDosVlv_MemMap.h"
/* Communication buffers for signal specific data */
uint16 rba_IoExtFscDosVlv_xComBufSetSignalPara_au16[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscDosVlv_MemMap.h"

#if (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0)
#define RBA_IOEXTFSCDOSVLV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDosVlv_MemMap.h"
static rba_IoExtFscDosVlv_xSetParaStatus_tst rba_IoExtFscDosVlv_xSetParaStatus_ast[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDosVlv_MemMap.h"
#endif /* (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0) */


/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCDOSVLV_START_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

#if (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0)
static Std_ReturnType rba_IoExtFscDosVlv_SetParameterActvMethod(uint8 idxSig_u8);
#endif /* (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0) */

/*!
 ***************************************************************************************************
 * \brief Set a signal specific parameter
 *
 * Calling this function triggers updating the given parameter for the given signal.
 * After the SPI method has finished, the configured callback function (if any) is triggered.
 * When an error occurs, common error bit is set.
 * The parameter shall be provided in physical representation.
 * It will be automatically transformed into a machine coded value.
 * Per signal, only one parameter can be set at the same time.
 * Further requests to this function will be rejected until the first one is completed.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          idxSig_cu8 index of signal
 * \param [in]          idxPara_cu8 index of parameter in parameter array
 * \param [in]          xPhysVal_cs32 physical input value
 *
 * \retval E_OK         Configured callback is triggered on error or success
 * \retval E_NOT_OK     Error while sending SPI sequence, configured callback will not be called
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscDosVlv_SetParameter ( const uint8 idxSig_cu8, const uint8 idxPara_cu8, const sint32 xPhysVal_cs32 )
{
#if (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0)
    rba_IoExtFscDosVlv_ParaType_ten xType_en;
    Std_ReturnType                  retValue_u8;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscDosVlv_IsStateReady();

    /* Check that parameters of this function call are in valid range */
    if (   RBA_IOEXTFSCDOSVLV_NUM_SIGNALS <= idxSig_cu8
        || RBA_IOEXTFSCDOSVLV_NUM_PARA <= idxPara_cu8 )
    {
        retValue_u8 = E_NOT_OK;
    }

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        xType_en = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_cu8].xParaInfo_pcast[idxPara_cu8].xType_en;

        /* Only variable parameters can be changed */
        if ( RBA_IOEXTFSCDOSVLV_PARA_TYPE_VAR_INTF_VAR == xType_en )
        {
            /* be reentrant, use lock as short as possible */
            SchM_Enter_rba_IoExtFscDosVlv_SpiRequest();
            if ( RBA_IOEXTFSCDOSVLV_SPIMETH_FREE == rba_IoExtFscDosVlv_xSetParaStatus_ast[idxSig_cu8].stState_en )
            {
                rba_IoExtFscDosVlv_xSetParaStatus_ast[idxSig_cu8].stState_en = RBA_IOEXTFSCDOSVLV_SPIMETH_BUSY;
                retValue_u8 = E_OK;
            }
            SchM_Exit_rba_IoExtFscDosVlv_SpiRequest();

            if ( E_OK == retValue_u8 )
            {
                rba_IoExtFscDosVlv_xSetParaStatus_ast[idxSig_cu8].xSource_s32 = xPhysVal_cs32;
                rba_IoExtFscDosVlv_xSetParaStatus_ast[idxSig_cu8].idxPara_u8 = idxPara_cu8;
                retValue_u8 = rba_IoExtFscDosVlv_SetParameterActvMethod(idxSig_cu8);
            }
        }
    }
#else /* (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0) */
    Std_ReturnType retValue_u8 = E_NOT_OK;
    (void) idxSig_cu8;
    (void) idxPara_cu8;
    (void) xPhysVal_cs32;
#endif /* (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0) */
    return retValue_u8;
}

#if (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0)
/*!
 ***************************************************************************************************
 * \brief Activate SPI method to update a parameter of one signal.
 *
 * Start SPI method via rba_IoExtFscSrv.
 *
 * \param [in]          idxSig_u8 index of signal
 *
 * \retval E_OK         SPI Method is started without error
 * \retval E_NOT_OK     SPI Method returned error, there will be no SPI callback
 ***************************************************************************************************
 */
static Std_ReturnType rba_IoExtFscDosVlv_SetParameterActvMethod (uint8 idxSig_u8)
{
    Std_ReturnType                  retValue_u8 = E_OK;
    rba_IoExtFscDosVlv_xUnit_ten    xUnit_en;
    rba_IoExtFscSrv_MethodId_ten    idxSpiMeth_en;
    uint16                          xAddr_u16;
    uint16                          xCodeValue_u16;
    uint8                           idxDev_u8;
    uint8                           idxPara_u8;
    sint16                          xRTOffset_s16;
    uint8                           xValueIdx_u8;

    /* Get parameter index */
    idxPara_u8 = rba_IoExtFscDosVlv_xSetParaStatus_ast[idxSig_u8].idxPara_u8;

    /* Get parameter unit */
    xUnit_en = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xParaInfo_pcast[idxPara_u8].xUnit_en;

    /* Convert physical unit into hex code value */
    xCodeValue_u16 = rba_IoExtFscDosVlv_Phys2Hex ( xUnit_en, rba_IoExtFscDosVlv_xSetParaStatus_ast[idxSig_u8].xSource_s32 );

    /* For variable parameters, xValueIdx_u8 is the index for xParaVarAddr_pcau8 */
    xValueIdx_u8 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xParaInfo_pcast[idxPara_u8].xValueIdx_u8;

    /* Get the base address of this DRam Instance */
    xAddr_u16 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xDRamBaseAddr_u16;

    /* Calculate the absolute dram address for this parameter by adding the relative address to the base address */
    xAddr_u16 += rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xParaVarAddr_pcau8[xValueIdx_u8];

    /* Compensation of the code runtime offset */
    xRTOffset_s16 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xParaInfo_pcast[idxPara_u8].xRTOffset_s16;
    if ( 0 != xRTOffset_s16 )
    {
        xCodeValue_u16 = Mfx_Sub_u16s16_u16( xCodeValue_u16, xRTOffset_s16 );
    }

    rba_IoExtFscDosVlv_xComBufSetSignalPara_au16[idxSig_u8] = xCodeValue_u16;

    /* Get the "parameter" SpiMethod and the parameter address in eMGS DRAM for this channel */
    idxSpiMeth_en = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxSpiMethSetPara_en;

    /* Request a parameter update */
    if ( E_OK != rba_IoExtFscSrv_ActvMethod(idxSpiMeth_en, xAddr_u16, rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].adrCbkSpiMethSetPara_tpfct) )
    {
        idxDev_u8 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxDev_u8;
        /* store error and release method */
        rba_IoExtFscDosVlv_SetCommonError(idxDev_u8, RBA_IOEXTFSCDOSVLV_POS_CE_SPIREQ);

#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                                   RBA_IOEXTFSCDOSVLV_SERVICE_ID_SETPARAMETER, RBA_IOEXTFSCDOSVLV_DET_ID_SPIREQ);
#endif

        rba_IoExtFscDosVlv_xSetParaStatus_ast[idxSig_u8].stState_en = RBA_IOEXTFSCDOSVLV_SPIMETH_FREE;
        retValue_u8 = E_NOT_OK;
    }
    return retValue_u8;
}
#endif /* (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0) */

/*!
 ***************************************************************************************************
 * \brief SPI method callback, called by rba_IoExtFscSrv
 *
 * This function is called from the rba_IoExtFscSrv when the SPI communication is finished.
 * It will process possible errors and trigger the SPI method or call user callback function when finished.
 ***************************************************************************************************
 */
void rba_IoExtFscDosVlv_SetSignalParaCbk ( uint8 idxSig_u8 )
{
#if (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0)
    /* rba_IoExtFscDosVlv_IsStateReady() not needed because we are only called internally */
    rba_IoExtFscDosVlv_ParaCbk_tpfct xCallback_pfct;
    uint32                           methodError_u32;
    uint8                            idxDev_u8;
    uint8                            idxPara_u8;
    uint8                            idxCallback_u8;

    if ( RBA_IOEXTFSCDOSVLV_SPIMETH_BUSY == rba_IoExtFscDosVlv_xSetParaStatus_ast[idxSig_u8].stState_en )
    {
        /* Get parameter index */
        idxPara_u8 = rba_IoExtFscDosVlv_xSetParaStatus_ast[idxSig_u8].idxPara_u8;

        /* Get parameter callback index */
        idxCallback_u8 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xParaInfo_pcast[idxPara_u8].xCallbackIdx_u8;

        /* Store user callback pointer on stack, because it may be overwritten as soon as we set RBA_IOEXTFSCDOSVLV_SPIMETH_FREE */
        xCallback_pfct = rba_IoExtFscDosVlv_xParaCbk_catpfct [idxCallback_u8];

        /* check the communication errors */
        if(   ( E_OK != rba_IoExtFscSrv_GetMethodError(rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxSpiMethSetPara_en,
                                                       &methodError_u32 ) )
           || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
          )
        {
            /* store the error in device specific common error status */
            idxDev_u8 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxDev_u8;
            rba_IoExtFscDosVlv_SetCommonError(idxDev_u8, RBA_IOEXTFSCDOSVLV_POS_CE_SPITX);
#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                                   RBA_IOEXTFSCDOSVLV_SERVICE_ID_SETPARAMETER, RBA_IOEXTFSCDOSVLV_DET_ID_SPITX);
#endif
        }

        /* Release */
        rba_IoExtFscDosVlv_xSetParaStatus_ast[idxSig_u8].stState_en = RBA_IOEXTFSCDOSVLV_SPIMETH_FREE;

        /* Call the Higher SW callback */
        if ( NULL_PTR != xCallback_pfct )
        {
            xCallback_pfct();
        }
    }
#else /* (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0) */
    (void) idxSig_u8;
#endif /* (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0) */
}

#define RBA_IOEXTFSCDOSVLV_STOP_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

#endif /* RBA_IOEXTFSCDOSVLV_CFG_MODULE_ACTIVE */

/*! @} */
