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

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

/* Own interface */
#include "rba_IoExtFscProVlv.h"
#if (!defined(RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/* Include rba_IoExtFscProVlv.h before */
#ifdef RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE

/* Private header files */
#include "rba_IoExtFscProVlv_Cfg_SchM.h"
#include "rba_IoExtFscProVlv_Prv.h"

/*
 **********************************************************************************************************************
 * Local type definitions
 **********************************************************************************************************************
 */

/* Struct for control data of interface */
typedef struct
{
    const rba_IoExtFscProVlv_ParaInfo_tst * ParaInfo_pctst; /* Pointer to parameter information */
    rba_IoExtFscProVlv_xMethodStatus_ten    stState_en;     /* State of data transmission       */
} rba_IoExtFscProVlv_SetDSetStatus_tst;

/*
 **********************************************************************************************************************
 * Global / Static variables
 **********************************************************************************************************************
 */

#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"
/* Communication buffers for signal specific data sets */
rba_IoExtFscProVlv_DSetInt_tst rba_IoExtFscProVlv_ComBufSetDSet_ast[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
/* Control data of interface */
static rba_IoExtFscProVlv_SetDSetStatus_tst rba_IoExtFscProVlv_SetDSetStatus_ast[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
 */

#define RBA_IOEXTFSCPROVLV_START_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"
static Std_ReturnType rba_IoExtFscProVlv_SetDSetActvMethod(uint8 idxSig_u8,
                                                           const rba_IoExtFscProVlv_ParaInfo_tst * ParaInfo_pctst);

/*!
 **********************************************************************************************************************
 * \brief Convert a data set from physical values to internal values and write them to the DRAM of the ASIC
 *
 * This function triggers writing the given data set for the given signal. The configured callback function will be
 * called, when the transmission of the requested data set has finished.
 * If an error occurs, a common error bit will be set.
 * Only one data set can be written per signal at the same time. Further requests to this function will be rejected
 * until the first one is completed.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          idxSigAlias_u8  Index of signal alias
 * \param [in]          idxPara_u8      Index of data set in parameter array
 * \param [in]          xDSetPhys_pcv   Pointer to data set with physical values
 *
 * \retval E_OK         Request accepted; configured callback is triggered on error or success
 * \retval E_NOT_OK     Request denied; configured callback will not be called
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscProVlv_SetDataset(uint8 idxSigAlias_u8, uint8 idxPara_u8, const void * xDSetPhys_pcv )
{
    const rba_IoExtFscProVlv_ParaInfo_tst * ParaInfo_pctst; /* Pointer to parameter information */
    const rba_IoExtFscProVlv_CnvnRule_tst * CnvnRule_pctst; /* Pointer to conversion rule */
    Std_ReturnType                          retValue_u8;    /* Return value */
    uint8                                   idxSig_u8;      /* Internal signal index */

    /* Make sure post build init is done before getting signal index */
    retValue_u8 = rba_IoExtFscProVlv_IsStateReady();

    if(retValue_u8 == E_OK)
    {
        /* Get internal signal index */
        idxSig_u8 = rba_IoExtFscProVlv_GetSigIdx(idxSigAlias_u8);

        /* Check if parameters of this function call are valid */
        if( (idxSig_u8  >= rba_IoExtFscProVlv_numSig_u8)    ||
            (idxPara_u8 >= RBA_IOEXTFSCPROVLV_NUM_PARA_IDX) ||
            (xDSetPhys_pcv == NULL_PTR))
        {
            retValue_u8 = E_NOT_OK;
        }
    }


    if(retValue_u8 == E_OK)
    {
        /* Init done and parameters valid */
        retValue_u8 = E_NOT_OK;

        /* Get pointer to the data set info */
        ParaInfo_pctst = rba_IoExtFscProVlv_GetParaInfo(idxSig_u8, idxPara_u8);

        /* Get conversion rule of the data set */
        CnvnRule_pctst = &(rba_IoExtFscProVlv_CnvnRule_cast[ParaInfo_pctst->xCnvnIdx_u8]);

        /* Check if the parameter type refers to a writable data set (measurement data are read-only) */
        if( (ParaInfo_pctst->xParaType_en == RBA_IOEXTFSCPROVLV_PARA_TYPE_DRAMGRP_INTF_DSET)
            &&
            (CnvnRule_pctst->xCnvn_en != RBA_IOEXTFSCPROVLV_CNVN_MEASMT))
        {
            /* Be re-entrant, use lock as short as possible */
            rba_IoExtFscProVlv_xMethodStatus_ten * stState_pen =
                &(rba_IoExtFscProVlv_SetDSetStatus_ast[idxSig_u8].stState_en);
            SchM_Enter_rba_IoExtFscProVlv_SpiRequest();
            if (*stState_pen == RBA_IOEXTFSCPROVLV_SPIMETH_FREE)
            {
                *stState_pen = RBA_IOEXTFSCPROVLV_SPIMETH_BUSY;
                retValue_u8 = E_OK;
            }
            SchM_Exit_rba_IoExtFscProVlv_SpiRequest();

            /* Now the method is reserved for this signal, processing can start */
            if(retValue_u8 == E_OK)
            {
                /* Store para info pointer for callback */
                rba_IoExtFscProVlv_SetDSetStatus_ast[idxSig_u8].ParaInfo_pctst = ParaInfo_pctst;

                /* Convert physical values to internal values */
                rba_IoExtFscProVlv_DSetPhys2Int(
                    idxSig_u8,
                    /* MR12 RULE 11.5 VIOLATION: interface uses void pointer to allow access to
                       different data sets => pointer cast needed                               */
                    (const rba_IoExtFscProVlv_DSetPhys_tst*)xDSetPhys_pcv,
                    &rba_IoExtFscProVlv_ComBufSetDSet_ast[idxSig_u8]);

                /* Trigger SPI transmission */
                retValue_u8 = rba_IoExtFscProVlv_SetDSetActvMethod(idxSig_u8, ParaInfo_pctst);
            }
        }
    }
    return retValue_u8;
}

/*!
 **********************************************************************************************************************
 * \brief Activate SPI method to update one data set of one signal.
 *
 * Start SPI method via rba_IoExtFscSrv.
 *
 * \param [in]          idxSig_u8       Signal index
 * \param [in]          ParaInfo_pctst  Pointer to parameter info
 *
 * \retval E_OK         SPI Method is started without error
 * \retval E_NOT_OK     SPI Method returned error, there will be no SPI callback
 **********************************************************************************************************************
 */
static Std_ReturnType rba_IoExtFscProVlv_SetDSetActvMethod(uint8 idxSig_u8,
                                                           const rba_IoExtFscProVlv_ParaInfo_tst * ParaInfo_pctst)
{
    Std_ReturnType retValue_u8 = E_OK;  /* Return value */
    uint16         xAddr_u16;           /* DRAM address of data set */

    /* Get the relative DRAM address of this data set (value = relative DRAM address) */
    xAddr_u16 = rba_IoExtFscProVlv_xParaConst_cau16[ParaInfo_pctst->idxValue_u8];

    /* Add the base address to get the absolute DRAM address */
    xAddr_u16 += rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].xDRamBaseAddr_u16;

    /* Request to write the data set */
    if( rba_IoExtFscSrv_ActvMethod(rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].idxSpiMethSetDSet_en,
                                   xAddr_u16,
                                   rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].adrCbkSpiMethSetDSet_pfct)
        != E_OK)
    {
        /* Store error and release method */
        rba_IoExtFscProVlv_SetCommonError(idxSig_u8, RBA_IOEXTFSCPROVLV_POS_CE_SPIREQ);
#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                                   RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                                   RBA_IOEXTFSCPROVLV_SERVICE_ID_SETDATASET,
                                   RBA_IOEXTFSCPROVLV_DET_ID_SPIREQ);
#endif
        rba_IoExtFscProVlv_SetDSetStatus_ast[idxSig_u8].stState_en = RBA_IOEXTFSCPROVLV_SPIMETH_FREE;
        retValue_u8 = E_NOT_OK;
    }

    return retValue_u8;
}

/*!
 **********************************************************************************************************************
 * \brief SPI method callback, called by rba_IoExtFscSrv
 *
 * This function will be called when the SPI communication is finished.
 * It handles possible errors and calls the configured callback function.
 *
 * \param [in]  idxSig_u8   Signal index
 *
 * \return      void
 **********************************************************************************************************************
 */
void rba_IoExtFscProVlv_SetDSetCbk(uint8 idxSig_u8)
{
    const rba_IoExtFscProVlv_ParaInfo_tst * ParaInfo_pctst;     /* Pointer to parameter information */
    rba_IoExtFscProVlv_ParaCbk_tpfct        xCallback_pfct;     /* Pointer to user callback function */
    uint32                                  methodError_u32;    /* SPI method error */

    /* Get parameter info */
    ParaInfo_pctst = rba_IoExtFscProVlv_SetDSetStatus_ast[idxSig_u8].ParaInfo_pctst;

    /* Check if SPI transmission was successful */
    if( (rba_IoExtFscSrv_GetMethodError(
            rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].idxSpiMethSetDSet_en,
            &methodError_u32)
            != E_OK)
       ||
       (methodError_u32 != RBA_IOEXTFSCSRV_METHOD_ERROR_OK))
    {
        /* Store the error in device specific common error status */
        rba_IoExtFscProVlv_SetCommonError(idxSig_u8, RBA_IOEXTFSCPROVLV_POS_CE_SPITX);
#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                               RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                               RBA_IOEXTFSCPROVLV_SERVICE_ID_SETDATASET,
                               RBA_IOEXTFSCPROVLV_DET_ID_SPITX);
#endif
    }

    /* Save user callback pointer, as it may be overwritten as soon as the method is released */
    xCallback_pfct = rba_IoExtFscProVlv_ParaCbk_capfct[ParaInfo_pctst->xCallbackIdx_u8];

    /* Release method */
    rba_IoExtFscProVlv_SetDSetStatus_ast[idxSig_u8].stState_en = RBA_IOEXTFSCPROVLV_SPIMETH_FREE;

    /* Call user callback */
    if(xCallback_pfct != NULL_PTR)
    {
        (*xCallback_pfct)();
    }
}

#define RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

#endif /* RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE */
