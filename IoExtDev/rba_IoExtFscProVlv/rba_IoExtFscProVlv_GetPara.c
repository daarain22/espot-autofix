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
    sint32 *                                xDestPtr_ps32;  /* Destination pointer              */
    rba_IoExtFscProVlv_xMethodStatus_ten    stState_en;     /* State of data transmission       */
} rba_IoExtFscProVlv_xGetParaStatus_tst;

/*
 **********************************************************************************************************************
 * Global / Static variables
 **********************************************************************************************************************
 */
#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscProVlv_MemMap.h"
/* Communication buffers for signal specific data */
uint16 rba_IoExtFscProVlv_xComBufGetPara_au16[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscProVlv_MemMap.h"

#if (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0)
#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"
/* Control data of interface */
static rba_IoExtFscProVlv_xGetParaStatus_tst rba_IoExtFscProVlv_xGetParaStatus_ast[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"
#endif /* (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0) */

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
 */

#define RBA_IOEXTFSCPROVLV_START_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

#if (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0)
static Std_ReturnType rba_IoExtFscProVlv_GetParameterActvMethod(uint8 idxSig_u8,
                                                                const rba_IoExtFscProVlv_ParaInfo_tst * ParaInfo_pctst);
#endif /* (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0) */

/*!
 **********************************************************************************************************************
 * \brief Get a signal specific parameter and convert it to its physical value
 *
 * This function triggers reading the given parameter for the given signal. The configured callback function will be
 * called, when the transmission of the requested parameter has finished.
 * If an error occurs, a common error bit will be set.
 * Only one parameter can be read per signal at the same time. Further requests to this function will be rejected
 * until the first one is completed.
 *
 * \note                This function is only called indirectly via generated macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          idxSigAlias_u8  Index of signal alias
 * \param [in]          idxPara_u8      Index of parameter in parameter array
 * \param [out]         xDest_ps32      Destination pointer for physical value
 *
 * \retval E_OK         Request accepted; configured callback is triggered on error or success
 * \retval E_NOT_OK     Request denied; configured callback will not be called
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscProVlv_GetParameter(uint8 idxSigAlias_u8, uint8 idxPara_u8, sint32 * xDest_ps32)
{
    const rba_IoExtFscProVlv_ParaInfo_tst * ParaInfo_pctst; /* Pointer to parameter information */
    rba_IoExtFscProVlv_ParaType_ten         xParaType_en;   /* Interface type of parameter */
    rba_IoExtFscProVlv_ParaCbk_tpfct        xCallback_pfct; /* Pointer to user callback function */
    sint32                                  xPhysVal_s32;   /* Physical value */
    uint16                                  xIntValue_u16;  /* Internal value */
    Std_ReturnType                          retValue_u8;    /* Return value */
    uint8                                   idxValue_u8;    /* Value index */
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
            (xDest_ps32 == NULL_PTR))
        {
            retValue_u8 = E_NOT_OK;
        }
    }

    if(retValue_u8 == E_OK)
    {
        /* Init done and parameters valid */
        retValue_u8 = E_NOT_OK;

        /* Get pointer to the parameter info */
        ParaInfo_pctst = rba_IoExtFscProVlv_GetParaInfo(idxSig_u8, idxPara_u8);

        /* Get parameter type */
        xParaType_en = ParaInfo_pctst->xParaType_en;

#if (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0)
        /* DRAM parameters */
        if(xParaType_en == RBA_IOEXTFSCPROVLV_PARA_TYPE_DRAM_INTF_VAR)
        {
            /* Be re-entrant, use lock as short as possible */
            rba_IoExtFscProVlv_xMethodStatus_ten * stState_pen =
                &(rba_IoExtFscProVlv_xGetParaStatus_ast[idxSig_u8].stState_en);
            SchM_Enter_rba_IoExtFscProVlv_SpiRequest();
            if (*stState_pen == RBA_IOEXTFSCPROVLV_SPIMETH_FREE)
            {
                *stState_pen = RBA_IOEXTFSCPROVLV_SPIMETH_BUSY;
                retValue_u8 = E_OK;
            }
            SchM_Exit_rba_IoExtFscProVlv_SpiRequest();

            if(retValue_u8 == E_OK)
            {
                /* Store destination pointer and para info pointer for callback */
                rba_IoExtFscProVlv_xGetParaStatus_ast[idxSig_u8].xDestPtr_ps32 = xDest_ps32;
                rba_IoExtFscProVlv_xGetParaStatus_ast[idxSig_u8].ParaInfo_pctst = ParaInfo_pctst;

                /* Trigger SPI transmission */
                retValue_u8 = rba_IoExtFscProVlv_GetParameterActvMethod(idxSig_u8, ParaInfo_pctst);
            }
        }
#endif /* (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0) */

        /* Other parameters */
        if( (xParaType_en == RBA_IOEXTFSCPROVLV_PARA_TYPE_CONST_INTF_CONFIG) ||
            (xParaType_en == RBA_IOEXTFSCPROVLV_PARA_TYPE_CONST_INTF_VAR)    ||
            (xParaType_en == RBA_IOEXTFSCPROVLV_PARA_TYPE_CVAR_INTF_VAR))
        {
            retValue_u8 = E_OK;

            /* Get index of parameter value */
            idxValue_u8 = ParaInfo_pctst->idxValue_u8;

            /* Get the parameter value */
            if(xParaType_en == RBA_IOEXTFSCPROVLV_PARA_TYPE_CVAR_INTF_VAR)
            {
                /* Get variable value */
                xIntValue_u16 = rba_IoExtFscProVlv_xParaVar_au16[idxValue_u8];
            }
            else
            {
                /* Get constant value */
                xIntValue_u16 = rba_IoExtFscProVlv_xParaConst_cau16[idxValue_u8];
            }

            /* Convert the internal value into a physical value */
            xPhysVal_s32 = rba_IoExtFscProVlv_Int2Phys(
                xIntValue_u16,
                &(rba_IoExtFscProVlv_CnvnRule_cast[ParaInfo_pctst->xCnvnIdx_u8]));

            /* Store the value at the destination address */
            *xDest_ps32 = xPhysVal_s32;

            /* Get parameter callback function */
            xCallback_pfct = rba_IoExtFscProVlv_ParaCbk_capfct[ParaInfo_pctst->xCallbackIdx_u8];

            /* Call the user callback */
            if(xCallback_pfct != NULL_PTR)
            {
                (*xCallback_pfct)();
            }
        }
    }
    return retValue_u8;
}

#if (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0)
/*!
 **********************************************************************************************************************
 * \brief Activate SPI method to read a parameter of one signal.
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
static Std_ReturnType rba_IoExtFscProVlv_GetParameterActvMethod(uint8 idxSig_u8,
                                                                const rba_IoExtFscProVlv_ParaInfo_tst * ParaInfo_pctst)
{
    uint16         xAddr_u16;           /* DRAM address of parameter */
    Std_ReturnType retValue_u8 = E_OK;  /* Return value */

    /* Get the relative DRAM address of this parameter (value = relative DRAM address) */
    xAddr_u16 = rba_IoExtFscProVlv_xParaConst_cau16[ParaInfo_pctst->idxValue_u8];

    /* Add the base address to get the absolute DRAM address */
    xAddr_u16 += rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].xDRamBaseAddr_u16;

    /* Request to read the parameter value */
    if( rba_IoExtFscSrv_ActvMethod(rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].idxSpiMethGetPara_en,
                                   xAddr_u16,
                                   rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].adrCbkSpiMethGetPara_pfct)
        != E_OK)
    {
        /* Request rejected => Store error and release method */
        rba_IoExtFscProVlv_SetCommonError(idxSig_u8, RBA_IOEXTFSCPROVLV_POS_CE_SPIREQ);
#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                               RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                               RBA_IOEXTFSCPROVLV_SERVICE_ID_GETPARAMETER,
                               RBA_IOEXTFSCPROVLV_DET_ID_SPIREQ);
#endif
        rba_IoExtFscProVlv_xGetParaStatus_ast[idxSig_u8].stState_en = RBA_IOEXTFSCPROVLV_SPIMETH_FREE;
        retValue_u8 = E_NOT_OK;
    }
    return retValue_u8;
}
#endif /* (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0) */

/*!
 **********************************************************************************************************************
 * \brief SPI method callback, called by rba_IoExtFscSrv
 *
 * This function will be called when the SPI communication is finished.
 * It handles possible errors, stores the received value in physical representation at the destination address and
 * calls the configured callback function.
 *
 * \param [in]  idxSig_u8   Signal index
 *
 * \return      void
 **********************************************************************************************************************
 */
void rba_IoExtFscProVlv_GetParaCbk(uint8 idxSig_u8)
{
#if (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0)
    const rba_IoExtFscProVlv_ParaInfo_tst * ParaInfo_pctst;     /* Pointer to parameter information */
    rba_IoExtFscProVlv_ParaCbk_tpfct        xCallback_pfct;     /* Pointer to user callback function */
    sint32 *                                xDest_ps32;         /* Destination pointer */
    sint32                                  xPhysVal_s32;       /* Physical value */
    uint32                                  methodError_u32;    /* SPI method error */
    uint16                                  xIntValue_u16;      /* Internal value */

    if(rba_IoExtFscProVlv_xGetParaStatus_ast[idxSig_u8].stState_en == RBA_IOEXTFSCPROVLV_SPIMETH_BUSY)
    {
        /* Get parameter info */
        ParaInfo_pctst = rba_IoExtFscProVlv_xGetParaStatus_ast[idxSig_u8].ParaInfo_pctst;

        /* Check if SPI transmission was successful */
        if( (rba_IoExtFscSrv_GetMethodError(
                rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].idxSpiMethGetPara_en,
                &methodError_u32)
                != E_OK)
            ||
            (methodError_u32 != RBA_IOEXTFSCSRV_METHOD_ERROR_OK))
        {
            /* Store the error in the device specific common error status */
            rba_IoExtFscProVlv_SetCommonError(idxSig_u8, RBA_IOEXTFSCPROVLV_POS_CE_SPITX);
#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                                   RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                                   RBA_IOEXTFSCPROVLV_SERVICE_ID_GETPARAMETER,
                                   RBA_IOEXTFSCPROVLV_DET_ID_SPITX);
#endif
        }
        else
        {
            /* SPI communications completed, read the parameter */
            xIntValue_u16 = rba_IoExtFscProVlv_xComBufGetPara_au16[idxSig_u8];

            /* Convert the internal value into a physical value */
            xPhysVal_s32 = rba_IoExtFscProVlv_Int2Phys(
                xIntValue_u16,
                &(rba_IoExtFscProVlv_CnvnRule_cast[ParaInfo_pctst->xCnvnIdx_u8]));

            /* Write physical value to destination */
            xDest_ps32 = rba_IoExtFscProVlv_xGetParaStatus_ast[idxSig_u8].xDestPtr_ps32;
            *xDest_ps32 = xPhysVal_s32;
        }

        /* Save user callback pointer, as it may be overwritten as soon as the method is released */
        xCallback_pfct = rba_IoExtFscProVlv_ParaCbk_capfct[ParaInfo_pctst->xCallbackIdx_u8];

        /* Release method */
        rba_IoExtFscProVlv_xGetParaStatus_ast[idxSig_u8].stState_en = RBA_IOEXTFSCPROVLV_SPIMETH_FREE;

        /* Call user callback */
        if(xCallback_pfct != NULL_PTR)
        {
            (*xCallback_pfct)();
        }
    }
#else /* (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0) */
    (void) idxSig_u8;
#endif /* (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0) */
}

#define RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

#endif /* RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE */
