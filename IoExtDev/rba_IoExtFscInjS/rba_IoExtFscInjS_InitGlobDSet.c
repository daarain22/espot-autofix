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
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Change the initial content of a Dataset in all DRAM instances
 *
 * Overwrites the first initialisation value for the provided global dataset.
 * The dataset shall be provided in physical representation.
 * It will be automatically transformed into a machine coded value.
 * After rba_IoExtFscInjS_ProcIniEnd has been completed, this interface becomes useless.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          idxParaDataset_cu8 parameter index of dataset(DSet0..DSet3) to be updated
 * \param [in]          xDSetPhys_cpcv address of source dataset with physical values
 *
 * \retval E_OK         Init value was written
 * \retval E_NOT_OK     Init value was not written
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_InitGlobalDataset ( const uint8 idxParaDataset_cu8, const void * const xDSetPhys_cpcv )
{
    uint8           xDramInst_u8;
    uint8           xValueIdx_u8;
    uint16          xAddr_u16;
    Std_ReturnType  retValue_u8;

    /* Make sure we are between post build _Init and _ProcIniEnd */
    retValue_u8 = rba_IoExtFscInjS_IsStateInitDone();

    if ( E_OK == retValue_u8 )
    {
        rba_IoExtFscInjS_xDatasetHex_tst*  dsethex_pstr;

        /* Make sure we have the right type of parameter */
        if (    RBA_IOEXTFSCINJS_PARA_TYPE_VARGRP_INTF_DSET
             != rba_IoExtFscInjS_xParaInfo_cast[idxParaDataset_cu8].xType_en )
        {
            retValue_u8 = E_NOT_OK;
        }

        if ( E_OK == retValue_u8 )
        {
            SchM_Enter_rba_IoExtFscInjS_InitDram();

            xValueIdx_u8 = rba_IoExtFscInjS_xParaInfo_cast[idxParaDataset_cu8].xValueIdx_u8;

            for (xDramInst_u8 = 0; xDramInst_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_DRAMINSTS); xDramInst_u8++ )
            {
                /* Get the relative dram address for this DRAM group */
                xAddr_u16 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].xParaVarGrpAddr_pcau8[xValueIdx_u8];

                /* Get the start address in init buffer for this DRAM instance */
                xAddr_u16 += rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxDRamInstInitBufStart_u16;

                /* MISRA RULE 11.4 VIOLATION: data coming from SPI as unsinged int stream, need to cast to structure somehow */
                dsethex_pstr = (rba_IoExtFscInjS_xDatasetHex_tst*)(&rba_IoExtFscInjS_xComBufDRamInit_au16[xAddr_u16]);

                /* Convert physical values to hex values and write them at the correct address! */
                /* MR12 RULE 11.5 VIOLATION: Dataset pointer is given by interface, therefore it is necessary to cast to own implementation type */
                rba_IoExtFscInjS_DSetPhys2Hex( (const rba_IoExtFscInjS_xDatasetPhys_tst *) xDSetPhys_cpcv, dsethex_pstr );
            }

            SchM_Exit_rba_IoExtFscInjS_InitDram();
        }
    }
    return retValue_u8;
}
/**************************************************************************************************/

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */

/*! @} */
