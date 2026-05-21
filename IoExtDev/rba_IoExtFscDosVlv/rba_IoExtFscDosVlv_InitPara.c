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
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCDOSVLV_START_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Change the init values of a signal specific parameter
 *
 * Overwrites the first initialisation value for the provided parameter.
 * The parameter shall be provided in physical representation.
 * It will be automatically transformed into a machine coded value.
 * After rba_IoExtFscDosVlv_ProcIniEnd has been completed, this interface becomes useless.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          idxSig_cu8 index of signal
 * \param [in]          idxPara_cu8 index in parameter array
 * \param [in]          xPhysVal_cs32 physical value
 *
 * \retval E_OK         Init value was written
 * \retval E_NOT_OK     Init value was not written
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscDosVlv_InitParameter ( const uint8 idxSig_cu8, const uint8 idxPara_cu8, const sint32 xPhysVal_cs32 )
{
#if (RBA_IOEXTFSCDOSVLV_MAX_PARA_VAR_ALLSIG > 0)
    uint16                          xCodeValue_u16;
    Std_ReturnType                  retValue_u8;
    rba_IoExtFscDosVlv_xUnit_ten    xUnit_en;
    uint16                          xAddr_u16;
    sint16                          xRTOffset_s16;
    uint8                           xValueIdx_u8;

    /* Make sure we are between post build _Init and _ProcIniEnd */
    retValue_u8 = rba_IoExtFscDosVlv_IsStateInitDone();

    /* Check that parameters of this function call are in valid range */
    if (   RBA_IOEXTFSCDOSVLV_NUM_SIGNALS <= idxSig_cu8
        || RBA_IOEXTFSCDOSVLV_NUM_PARA <= idxPara_cu8 )
    {
        retValue_u8 = E_NOT_OK;
    }

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        /* Only variable parameters can be changed */
        if ( RBA_IOEXTFSCDOSVLV_PARA_TYPE_VAR_INTF_VAR
             == rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_cu8].xParaInfo_pcast[idxPara_cu8].xType_en )
        {
            /* Convert value */
            xUnit_en       = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_cu8].xParaInfo_pcast[idxPara_cu8].xUnit_en;
            xCodeValue_u16 = rba_IoExtFscDosVlv_Phys2Hex( xUnit_en, xPhysVal_cs32 );

            /* Compensation of the code runtime offset */
            xRTOffset_s16  = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_cu8].xParaInfo_pcast[idxPara_cu8].xRTOffset_s16;
            if ( 0 != xRTOffset_s16 )
            {
                xCodeValue_u16 = Mfx_Sub_u16s16_u16( xCodeValue_u16, xRTOffset_s16 );
            }

            /* For variable parameters, xValueIdx_u8 is the index for xParaVarAddr_pcau8 */
            xValueIdx_u8 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_cu8].xParaInfo_pcast[idxPara_cu8].xValueIdx_u8;

            /* Get the start address in init buffer for this DRAM instance */
            xAddr_u16 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_cu8].idxDRamInitBufStart_u16;

            /* Add the relative dram address for this parameter */
            xAddr_u16 += rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_cu8].xParaVarAddr_pcau8[xValueIdx_u8];

            /* And finally store the value */
            SchM_Enter_rba_IoExtFscDosVlv_InitDram();
            rba_IoExtFscDosVlv_xComBufDRamInit_au16[xAddr_u16] = xCodeValue_u16;
            SchM_Exit_rba_IoExtFscDosVlv_InitDram();

            retValue_u8 = E_OK;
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

#define RBA_IOEXTFSCDOSVLV_STOP_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

#endif /* RBA_IOEXTFSCDOSVLV_CFG_MODULE_ACTIVE */

/*! @} */
