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
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Change the init values of a global parameter (all DRAM instances)
 *
 * Overwrites the first initialisation value for the provided global parameter.
 * The parameter shall be provided in physical representation.
 * It will be automatically transformed into a machine coded value.
 * After rba_IoExtFscInjS_ProcIniEnd has been completed, this interface becomes useless.
 *
 * \note                This function is only called indirectly with generated Macros which are
 *                      accessible via rba_IoSigFsc.
 *
 * \param [in]          idxParameter_cu8 index in parameter array
 * \param [in]          xPhysval_cs32 physical value
 *
 * \retval E_OK         Init value was written
 * \retval E_NOT_OK     Init value was not written
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_InitGlobalParameter ( const uint8 idxParameter_cu8, const sint32 xPhysval_cs32 )
{
    uint8                           xDramInst_u8;
    uint16                          xCodeValue_u16;
    Std_ReturnType                  retValue_u8;
    rba_IoExtFscInjS_xUnit_ten      xUnit_en;
    uint16                          xAddr_u16;
    sint16                          xRTOffset_s16;
    uint8                           xValueIdx_u8;

    /* Make sure we are between post build _Init and _ProcIniEnd */
    retValue_u8 = rba_IoExtFscInjS_IsStateInitDone();

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        /* Only variable parameters can be changed */
        if ( RBA_IOEXTFSCINJS_PARA_TYPE_VAR_INTF_VAR
          == rba_IoExtFscInjS_xParaInfo_cast[idxParameter_cu8].xType_en )
        {
            /* Convert value */
            xUnit_en       = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_cu8].xUnit_en;
            xCodeValue_u16 = rba_IoExtFscInjS_Phys2Hex( xUnit_en, xPhysval_cs32 );

            /* compensation of the code runtime offset */
            xRTOffset_s16  = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_cu8].xRTOffset_s16;
            if ( 0 != xRTOffset_s16 )
            {
                xCodeValue_u16 = Mfx_Sub_u16s16_u16( xCodeValue_u16, xRTOffset_s16 );
            }

            /* For variable parameters, xValueIdx_u8 is the index for xParaVarAddr_pcau8 */
            xValueIdx_u8   = rba_IoExtFscInjS_xParaInfo_cast[idxParameter_cu8].xValueIdx_u8;

            SchM_Enter_rba_IoExtFscInjS_InitDram();
            /* For a global parameters I need to write the new value to all DRAM Instances */
            for (xDramInst_u8 = RBA_IOEXTFSCINJS_DRAMINST0; xDramInst_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_DRAMINSTS); xDramInst_u8++ )
            {
                /* Get the start address in init buffer for this DRAM instance */
                xAddr_u16 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxDRamInstInitBufStart_u16;

                /* Add the relative dram address for this parameter */
                xAddr_u16 += rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].xParaVarAddr_pcau8[xValueIdx_u8];

                /* And finally store the value */
                rba_IoExtFscInjS_xComBufDRamInit_au16[xAddr_u16] = xCodeValue_u16;
            }
            SchM_Exit_rba_IoExtFscInjS_InitDram();

            retValue_u8 = E_OK;
        }
    }
    return retValue_u8;
}

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */

/*! @} */
