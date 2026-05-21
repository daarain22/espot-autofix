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
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCDOSVLV_START_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Change the initial content of a Dataset
 *
 * Overwrites the first initialisation value for the provided dataset.
 * The dataset shall be provided in physical representation.
 * It will be automatically transformed into a machine coded value.
 * After rba_IoExtFscDosVlv_ProcIniEnd has been completed, this interface becomes useless.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          idxSig_cu8 index of the signal
 * \param [in]          idxPara_cu8 index of dataset in parameter array
 * \param [in]          xDSetPhys_cpcv address of source dataset with physical values
 *
 * \retval E_OK         Init value was written
 * \retval E_NOT_OK     Init value was not written
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscDosVlv_InitDataset ( const uint8 idxSig_cu8, const uint8 idxPara_cu8, const void * const xDSetPhys_cpcv )
{
    rba_IoExtFscDosVlv_xDatasetHex_tst* xDSetHex_pst;
    uint16                              xDatasetDRamAddr_u16;
    uint8                               xValueIdx_u8;
    Std_ReturnType                      retValue_u8;

    /* Make sure we are between post build _Init and _ProcIniEnd */
    retValue_u8 = rba_IoExtFscDosVlv_IsStateInitDone();

    /* Check that parameters of this function call are in valid range */
    if (   (RBA_IOEXTFSCDOSVLV_NUM_SIGNALS <= idxSig_cu8)
        || (RBA_IOEXTFSCDOSVLV_NUM_PARA <= idxPara_cu8) )
    {
        retValue_u8 = E_NOT_OK;
    }

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        /* Make sure we have the right type of parameter */
        if (    RBA_IOEXTFSCDOSVLV_PARA_TYPE_VARGRP_INTF_DSET
             == rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_cu8].xParaInfo_pcast[idxPara_cu8].xType_en )
        {
            /* Get the start address in init buffer for this DRAM instance */
            xValueIdx_u8          = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_cu8].xParaInfo_pcast[idxPara_cu8].xValueIdx_u8;
            xDatasetDRamAddr_u16  = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_cu8].xParaVarGrpAddr_pcau8[xValueIdx_u8];
            xDatasetDRamAddr_u16 += rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_cu8].idxDRamInitBufStart_u16;

            /* MISRA RULE 11.4 VIOLATION: data coming from SPI as unsinged int stream, need to cast to structure somehow */
            xDSetHex_pst = (rba_IoExtFscDosVlv_xDatasetHex_tst*)(&rba_IoExtFscDosVlv_xComBufDRamInit_au16[xDatasetDRamAddr_u16]);

            /* Convert physical values to hex values and write them at the correct address! */
            SchM_Enter_rba_IoExtFscDosVlv_InitDram();
            /* MR12 RULE 11.5 VIOLATION: Dataset pointer is given by interface, therefore it is necessary to cast to own implementation type */
            rba_IoExtFscDosVlv_DSetPhys2Hex( idxSig_cu8, (const rba_IoExtFscDosVlv_xDatasetPhys_tst *) xDSetPhys_cpcv, xDSetHex_pst );
            SchM_Exit_rba_IoExtFscDosVlv_InitDram();
        }
    }
    return retValue_u8;
}
/**************************************************************************************************/

#define RBA_IOEXTFSCDOSVLV_STOP_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

#endif /* RBA_IOEXTFSCDOSVLV_CFG_MODULE_ACTIVE */

/*! @} */
