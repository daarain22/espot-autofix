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
 * Code
 **********************************************************************************************************************
 */

#define RBA_IOEXTFSCPROVLV_START_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

/*!
 **********************************************************************************************************************
 * \brief Change the initialization value of a signal specific parameter
 *
 * Overwrites the configured value for the provided parameter.
 * This interface can only be used between rba_IoExtFscProVlv_Init and rba_IoExtFscProVlv_ProcIniEnd.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          idxSigAlias_u8  Index of signal alias
 * \param [in]          idxPara_u8      Index of parameter in parameter array
 * \param [in]          xPhysVal_s32    Physical input value
 *
 * \retval E_OK         Init value has been written
 * \retval E_NOT_OK     Init value has not been written
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscProVlv_InitParameter(uint8 idxSigAlias_u8, uint8 idxPara_u8, sint32 xPhysVal_s32)
{
    const rba_IoExtFscProVlv_ParaInfo_tst * ParaInfo_pctst; /* Pointer to parameter information */
    rba_IoExtFscProVlv_ParaType_ten         xParaType_en;   /* Interface type of parameter */
    uint16                                  xIntValue_u16;  /* Internal value */
    uint16                                  xAddr_u16;      /* DRAM address of parameter */
    Std_ReturnType                          retValue_u8;    /* Return value */
    uint8                                   idxValue_u8;    /* Value index */
    uint8                                   idxSig_u8;      /* Internal signal index */

    /* Make sure post build init is done before getting signal index */
    retValue_u8 = rba_IoExtFscProVlv_IsStateInitDone();

    if(retValue_u8 == E_OK)
    {
        /* Get internal signal index */
        idxSig_u8 = rba_IoExtFscProVlv_GetSigIdx(idxSigAlias_u8);

        /* Check if parameters of this function call are valid */
        if( (idxSig_u8  >= rba_IoExtFscProVlv_numSig_u8) ||
            (idxPara_u8 >= RBA_IOEXTFSCPROVLV_NUM_PARA_IDX))
        {
            retValue_u8 = E_NOT_OK;
        }
    }

    if(retValue_u8 == E_OK)
    {
        /* Post build init done and parameters valid */

        /* Get pointer to the parameter info */
        ParaInfo_pctst = rba_IoExtFscProVlv_GetParaInfo(idxSig_u8, idxPara_u8);

        /* Get parameter type */
        xParaType_en = ParaInfo_pctst->xParaType_en;

        /* Only variable parameters can be changed */
        if(  (xParaType_en == RBA_IOEXTFSCPROVLV_PARA_TYPE_DRAM_INTF_VAR) ||
             (xParaType_en == RBA_IOEXTFSCPROVLV_PARA_TYPE_CVAR_INTF_VAR))
        {
            /* Convert the physical value to an internal value */
            xIntValue_u16 = rba_IoExtFscProVlv_Phys2Int(
                xPhysVal_s32,
                &(rba_IoExtFscProVlv_CnvnRule_cast[ParaInfo_pctst->xCnvnIdx_u8]));

            /* Get index of parameter value */
            idxValue_u8 = ParaInfo_pctst->idxValue_u8;

#if (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0)
            if(xParaType_en == RBA_IOEXTFSCPROVLV_PARA_TYPE_DRAM_INTF_VAR)
            {
                /* Get the start index in init buffer for this signal */
                xAddr_u16 = rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].idxDRamInitBufStart_u16;

                /* Add the relative DRAM address of this parameter */
                xAddr_u16 += rba_IoExtFscProVlv_xParaConst_cau16[idxValue_u8];

                /* And finally store the value */
                rba_IoExtFscProVlv_xComBufDRamInit_au16[xAddr_u16] = xIntValue_u16;
            }
            else
#endif /* (RBA_IOEXTFSCPROVLV_MAX_PARA_DRAM_ALLSIG > 0) */
            {
                /* Set variable value */
                rba_IoExtFscProVlv_xParaVar_au16[idxValue_u8] = xIntValue_u16;
            }
        }
        else
        {
            retValue_u8 = E_NOT_OK;
        }
    }

    return retValue_u8;
}

#define RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

#endif /* RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE */
