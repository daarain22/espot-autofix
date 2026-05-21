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
 * \brief Change the initialization values of a signal specific data set
 *
 * Overwrites the configured value for the provided data set.
 * This interface can only be used between rba_IoExtFscProVlv_Init and rba_IoExtFscProVlv_ProcIniEnd.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          idxSigAlias_u8  Index of signal alias
 * \param [in]          idxPara_u8      Index of data set in parameter array
 * \param [in]          xDSetPhys_pcv   Pointer to data set with physical values
 *
 * \retval E_OK         Init values have been written
 * \retval E_NOT_OK     Init values have not been written
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscProVlv_InitDataset(uint8 idxSigAlias_u8, uint8 idxPara_u8, const void * xDSetPhys_pcv)
{
    const rba_IoExtFscProVlv_ParaInfo_tst * ParaInfo_pctst; /* Pointer to parameter information */
    const rba_IoExtFscProVlv_CnvnRule_tst * CnvnRule_pctst; /* Pointer to conversion rule */
    rba_IoExtFscProVlv_DSetInt_tst *        xDSetInt_pst;   /* Pointer to internal values in initialization buffer */
    uint16                                  idxIniBuf_u16;  /* Index in init buffer */
    Std_ReturnType                          retValue_u8;    /* Return value */
    uint8                                   idxSig_u8;      /* Internal signal index */

    /* Make sure post build init is done before getting signal index */
    retValue_u8 = rba_IoExtFscProVlv_IsStateInitDone();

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
        /* Post build init done and parameters valid */

        /* Get pointer to the parameter info */
        ParaInfo_pctst = rba_IoExtFscProVlv_GetParaInfo(idxSig_u8, idxPara_u8);

        /* Get conversion rule of the data set */
        CnvnRule_pctst = &(rba_IoExtFscProVlv_CnvnRule_cast[ParaInfo_pctst->xCnvnIdx_u8]);

        /* Check if the parameter type refers to a writable data set (measurement data are read-only) */
        if( (ParaInfo_pctst->xParaType_en == RBA_IOEXTFSCPROVLV_PARA_TYPE_DRAMGRP_INTF_DSET)
            &&
            (CnvnRule_pctst->xCnvn_en != RBA_IOEXTFSCPROVLV_CNVN_MEASMT))
        {
            /* Get the start index in init buffer for this signal */
            idxIniBuf_u16 = rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].idxDRamInitBufStart_u16;

            /* Add the relative DRAM address of this data set (value = relative DRAM address) */
            idxIniBuf_u16 += rba_IoExtFscProVlv_xParaConst_cau16[ParaInfo_pctst->idxValue_u8];

            /* Get pointer to initialization values of data set */
            /* MR12 RULE 11.3 VIOLATION: data in SPI buffer (uint16) shall be accessed via named elements of a structure
               => pointer cast needed */
            xDSetInt_pst = (rba_IoExtFscProVlv_DSetInt_tst*)(&rba_IoExtFscProVlv_xComBufDRamInit_au16[idxIniBuf_u16]);

            /* Convert physical values to internal values and store them in the initialization buffer */
            rba_IoExtFscProVlv_DSetPhys2Int(
                idxSig_u8,
                /* MR12 RULE 11.5 VIOLATION: interface uses void pointer to allow access to
                   different data sets => pointer cast needed */
                (const rba_IoExtFscProVlv_DSetPhys_tst*)xDSetPhys_pcv,
                xDSetInt_pst);
        }
        else
        {
            retValue_u8 = E_NOT_OK;
        }
    }
    return retValue_u8;
}
/**************************************************************************************************/

#define RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

#endif /* RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE */
