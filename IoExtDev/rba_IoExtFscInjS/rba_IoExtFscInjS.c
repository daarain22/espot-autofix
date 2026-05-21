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
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_32
#include "rba_IoExtFscInjS_MemMap.h"
uint32 rba_IoExtFscInjS_stCommErrDev_au32[RBA_IOEXTFSCINJS_MAX_DEVS];
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_32
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_32
#include "rba_IoExtFscInjS_MemMap.h"
uint32 rba_IoExtFscInjS_xErrorfield_u32 = 0;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_32
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"
rba_IoExtFscInjS_xInitStatus_ten rba_IoExtFscInjS_xInitStatus_en = RBA_IOEXTFSCINJS_STATE_POWER_ON;
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_PBS_CLEARED_8
#include "rba_IoExtFscInjS_MemMap.h"
uint8 rba_IoExtFscInjS_nrCfgSet_u8;
#define RBA_IOEXTFSCINJS_STOP_SEC_PBS_CLEARED_8
#include "rba_IoExtFscInjS_MemMap.h"

#define RBA_IOEXTFSCINJS_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"
uint16 rba_IoExtFscInjS_xComBufDRamInit_au16[RBA_IOEXTFSCINJS_MAX_DRAMINITWORDS];
#define RBA_IOEXTFSCINJS_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscInjS_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCINJS_START_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Select post build config set
 *
 *        The following order is mandatory:
 *        1 ) rba_IoExtFscInjS_Init                 : select post build config set
 *        2 ) rba_IoExtFscInjS_Init* methods        : to init the DRAM buffer
 *        3 ) rba_IoExtFscInjS_ProcIniEnd           : upload DRAM init values
 *        4a) rba_IoExtFscInjS_Get* /               : to get runtime values
 *            rba_IoExtFscInjS_Set*                 : to set runtime values
 *        4b) rba_IoExtFscInjS_DiagProc (1ms task)  : to evaluate diagnosis result
 *
 * \ingroup grp_Proc_Init
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_IniEnd.c
 *
 * \param [in] xCfg_cpcen pointer to rba_IoExtFscInjS_ConfigType object to select config set
 ***************************************************************************************************
 */
void rba_IoExtFscInjS_Init (const rba_IoExtFscInjS_ConfigType * const xCfg_cpcen)
{
    uint8 dramInst_u8;
    uint16 addr_u16;
    uint16 dramInstStart_u16;
    uint16 dramInstSize_u16;
    const uint16 * dramInstInit_pcau16;

    if (   ( RBA_IOEXTFSCINJS_STATE_POWER_ON == rba_IoExtFscInjS_xInitStatus_en )
        && ( NULL_PTR != xCfg_cpcen )
        && ( (*(xCfg_cpcen)) < rba_IoExtFscInjS_nrPbCfg_en ) )
    {
        rba_IoExtFscInjS_nrCfgSet_u8 = (uint8) *xCfg_cpcen;

        /* Behind rba_IoExtFscInjS_ConfigType there is just an index. Each config set has a seperate index.
         * There might be config sets with rba_IoExtFscInjS configuration, and there might be configs sets without
         * rba_IoExtFscInjS configuration. The perl processor has sorted these indexes, so that config sets
         * with rba_IoExtFscInjS configuration are first, then there are configs sets without rba_IoExtFscInjS
         * configuration. RBA_IOEXTFSCINJS_MAX_CONFIGSET_INJS is the count of config sets with valid
         * rba_IoExtFscInjS config.
         * E.g. RBA_IOEXTFSCINJS_MAX_CONFIGSET_INJS = 1 -> only index 0 is a config set with rba_IoExtFscInjS config.
         */
        if (rba_IoExtFscInjS_nrCfgSet_u8 >= RBA_IOEXTFSCINJS_MAX_CONFIGSET_INJS)
        {
            rba_IoExtFscInjS_xInitStatus_en = RBA_IOEXTFSCINJS_STATE_DEACTIVATED;
            /* set error bitfield */
            rba_IoExtFscInjS_SetInternalError ( RBA_IOEXTFSCINJS_ERRFIELD_MODULE_DEACTIVATED );
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                   RBA_IOEXTFSCINJS_SERVICE_ID_INIT, RBA_IOEXTFSCINJS_DET_ID_MODULE_DEACTIVATED);
#endif
        }
        else
        {
            rba_IoExtFscInjS_InitArrays (rba_IoExtFscInjS_nrCfgSet_u8);

            SchM_Enter_rba_IoExtFscInjS_InitDram();
            /* we need an SPI method buffer to init the DRAM in the device. */
            /* to save memory, we only have one RAM buffer for all config sets */
            /* the init values for the different config sets will be copied from flash during runtime */
            for (dramInst_u8 = RBA_IOEXTFSCINJS_DRAMINST0; dramInst_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_DRAMINSTS); dramInst_u8++)
            {
                /* Get the start address in init buffer for this DRAM instance */
                dramInstStart_u16   = rba_IoExtFscInjS_xDRamInstInfo_cast[dramInst_u8].idxDRamInstInitBufStart_u16;
                /* Get the size for this DRAM instance */
                dramInstSize_u16    = rba_IoExtFscInjS_xDRamInstInfo_cast[dramInst_u8].xDramInstSize_u16;
                /* Get the pointer for init-values for this DRAM instance */
                dramInstInit_pcau16 = rba_IoExtFscInjS_xDRamInstInfo_cast[dramInst_u8].xDramInstInitContent_pcau16;
                /* Initialise the buffer for this DRAM instance */
                for (addr_u16 = 0; addr_u16 < dramInstSize_u16; addr_u16++)
                {
                    rba_IoExtFscInjS_xComBufDRamInit_au16[addr_u16 + dramInstStart_u16] = dramInstInit_pcau16[addr_u16];
                }
            }
            SchM_Exit_rba_IoExtFscInjS_InitDram();

            rba_IoExtFscInjS_stDiagAct_u32 = ((1uL << ((uint8) RBA_IOEXTFSCINJS_NUM_INJECTORS)) - 1u);

            /* post build configuration known -> set state */
            rba_IoExtFscInjS_xInitStatus_en = RBA_IOEXTFSCINJS_STATE_INIT_DONE;
        }
    }
    else
    {
        /* set error bitfield */
        rba_IoExtFscInjS_SetInternalError ( RBA_IOEXTFSCINJS_ERRFIELD_INIT_FAILED );
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                               RBA_IOEXTFSCINJS_SERVICE_ID_INIT, RBA_IOEXTFSCINJS_DET_ID_INIT_FAILED);
#endif
    }
}

/*!
 **********************************************************************************************************************
 * \brief   rba_IoExtFscInjS_MoInitCheck - check if given pointer is currently active post build set
 *
 * \param   idxPB_cpcu8     Pointer referring to a post-build config set.
 *
 * \return  E_OK            Post-build config set identified by the input pointer is identical to the active config set.
 *          E_NOT_OK        Post-build config set identified by the input pointer is not identical to the active config set
 *                              or is a NULL_PTR.
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_MoInitCheck( const rba_IoExtFscInjS_ConfigType* idxPB_cpcu8 )
{
    Std_ReturnType xExec_b = E_NOT_OK;

    if (NULL_PTR == idxPB_cpcu8)
    {
        /* Parameter is NULL_PTR */
        xExec_b = E_NOT_OK;
    }
    else if ( rba_IoExtFscInjS_nrCfgSet_u8 != ((uint8)(*idxPB_cpcu8)) )
    {
        /* Post-build config set identified by the input pointer is not identical to the active config set */
        xExec_b = E_NOT_OK;
    }
    else
    {
        /* Post-build config set identified by the input pointer is identical to the active config set */
        xExec_b = E_OK;
    }

    return xExec_b;
}

/*!
 ***************************************************************************************************
 * \brief Initialisation for rba_IoExtFscInjS: Upload DRAM init values
 *
 *        The following order is mandatory:
 *        1 ) rba_IoExtFscInjS_Init                 : select post build config set
 *        2 ) rba_IoExtFscInjS_Init* methods        : to init the DRAM buffer
 *        3 ) rba_IoExtFscInjS_ProcIniEnd           : upload DRAM init values
 *        4a) rba_IoExtFscInjS_Get* /               : to get runtime values
 *            rba_IoExtFscInjS_Set*                 : to set runtime values
 *        4b) rba_IoExtFscInjS_DiagProc (1ms task)  : to evaluate diagnosis result
 *
 * \ingroup grp_Proc_Init
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_IniEnd.c
 ***************************************************************************************************
 */
void rba_IoExtFscInjS_ProcIniEnd(void)
{
    Std_ReturnType                  retValue_u8 = E_OK;
    uint8                           xDramInst_u8;
    rba_IoExtFscSrv_MethodId_ten    idxSpiMethInit_en;
    uint16                          xBaseDRamAddr_u16;
    uint8                           idxInstOnDev_u8;

    if ( RBA_IOEXTFSCINJS_STATE_INIT_DONE == rba_IoExtFscInjS_xInitStatus_en  )
    {
        /* Init all DRamInstances */
        for ( xDramInst_u8 = RBA_IOEXTFSCINJS_DRAMINST0; xDramInst_u8 < ((uint8) RBA_IOEXTFSCINJS_NUM_DRAMINSTS); xDramInst_u8++ )
        {
            /* Get the SPI method which is assigned to init this particular DRam Inst */
            idxSpiMethInit_en = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxSpiMethInit_en;
            /* Get the base address of this particular DRam Inst */
            xBaseDRamAddr_u16 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].xDRamInstBaseAddr_u16;

            /* Fire in the hole! */
            if ( E_OK == retValue_u8 )
            {
                retValue_u8 = rba_IoExtFscSrv_ActvMethod(idxSpiMethInit_en, xBaseDRamAddr_u16, NULL_PTR);
                if ( E_OK != retValue_u8 )
                {
                    /* Get the device number */
                    idxInstOnDev_u8 = rba_IoExtFscInjS_xDRamInstInfo_cast[xDramInst_u8].idxDev_u8;
                    /* store error */
                    rba_IoExtFscInjS_SetCommonError(idxInstOnDev_u8, RBA_IOEXTFSCINJS_POS_CE_SPIINIT);
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                           RBA_IOEXTFSCINJS_SERVICE_ID_PROCINIEND, RBA_IOEXTFSCINJS_DET_ID_SPIINIT);
#endif
                }
            }
        }

        if ( E_OK == retValue_u8 )
        {
            /* dram is initialized -> set state */
            rba_IoExtFscInjS_xInitStatus_en = RBA_IOEXTFSCINJS_STATE_READY;
        }
    }
    else
    {
        /* set error bitfield */
        rba_IoExtFscInjS_SetInternalError ( RBA_IOEXTFSCINJS_ERRFIELD_INI_TIMING );
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                               RBA_IOEXTFSCINJS_SERVICE_ID_PROCINIEND, RBA_IOEXTFSCINJS_DET_ID_INI_TIMING);
#endif
    }
}

/*!
 ***************************************************************************************************
 * \brief rba_ioExtFscInjS Diagnosis process: evaluate diagnosis results
 *
 *        The following order is mandatory:
 *        1 ) rba_IoExtFscInjS_Init                 : select post build config set
 *        2 ) rba_IoExtFscInjS_Init* methods        : to init the DRAM buffer
 *        3 ) rba_IoExtFscInjS_ProcIniEnd           : upload DRAM init values
 *        4a) rba_IoExtFscInjS_Get* /               : to get runtime values
 *            rba_IoExtFscInjS_Set*                 : to set runtime values
 *        4b) rba_IoExtFscInjS_DiagProc (1ms task)  : to evaluate diagnosis result
 *
 * \ingroup grp_Proc_Cycl
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_IniEnd.c
 ***************************************************************************************************
 */
void rba_IoExtFscInjS_DiagProc(void)
{
    static uint8 idxBank_u8;

    /* Make sure we are initialized */
    if ( RBA_IOEXTFSCINJS_STATE_READY == rba_IoExtFscInjS_xInitStatus_en  )
    {
        /* Update diagnostic information of current bank */
        if(E_OK == rba_IoExtFscInjS_UpdateDiagnosis(idxBank_u8))
        {
            /* Request accepted => proceed with next bank */
            idxBank_u8++;
            if(idxBank_u8 >= ((uint8) RBA_IOEXTFSCINJS_NUM_BANKS))
            {
                idxBank_u8 = 0;
            }
        }
    }
    else
    {
        /* set error bitfield */
        rba_IoExtFscInjS_SetInternalError ( RBA_IOEXTFSCINJS_ERRFIELD_SYNC_TASK_TOO_EARLY );
#if (RBA_IOEXTFSCINJS_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCINJS_MODULE_ID, RBA_IOEXTFSCINJS_INSTANCE_ID,
                                   RBA_IOEXTFSCINJS_SERVICE_ID_DIAGPROC, RBA_IOEXTFSCINJS_DET_ID_SYNC_TASK_TOO_EARLY);
#endif
    }
}

/*!
 ***************************************************************************************************
 * \brief Convert a physical value into a machine coded value
 *
 * \note  Only for internal use
 *
 * \param [in] unit_en physical unit of the variable
 * \param [in] physVal_s32 physical value
 *
 * \return  machine encoded value
 ***************************************************************************************************
 */
uint16 rba_IoExtFscInjS_Phys2Hex(rba_IoExtFscInjS_xUnit_ten unit_en, sint32 physVal_s32)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we do not use pbs data */

    uint16 codeval_u16;
    /* Convert physical unit into hex code value */
    switch(unit_en)
    {
        case RBA_IOEXTFSCINJS_UNIT_NONE:
        {
            codeval_u16 = (uint16)physVal_s32;
        }
        break;
        case RBA_IOEXTFSCINJS_UNIT_NS:
        {
            codeval_u16 = rba_IoExtFscSrv_NanoSeconds2TimerVal(physVal_s32, 1);
        }
        break;
        case RBA_IOEXTFSCINJS_UNIT_MA_BOOST:
        {
            codeval_u16 = rba_IoExtFscSrv_MilliAmpere2Dac8Val ( physVal_s32,
                                                                RBA_IOEXTFSCINJS_RSHUNT_C_FACTOR,
                                                                RBA_IOEXTFSCINJS_GAINBOOST_C_FACTOR );
        }
        break;
        case RBA_IOEXTFSCINJS_UNIT_MA_PULL:
        {
            codeval_u16 = rba_IoExtFscSrv_MilliAmpere2Dac8Val ( physVal_s32,
                                                                RBA_IOEXTFSCINJS_RSHUNT_C_FACTOR,
                                                                RBA_IOEXTFSCINJS_GAINPULL_C_FACTOR );
        }
        break;
        case RBA_IOEXTFSCINJS_UNIT_MA_HOLD:
        {
            codeval_u16 = rba_IoExtFscSrv_MilliAmpere2Dac8Val ( physVal_s32,
                                                                RBA_IOEXTFSCINJS_RSHUNT_C_FACTOR,
                                                                RBA_IOEXTFSCINJS_GAINHOLD_C_FACTOR );
        }
        break;

        default:
            codeval_u16 = 0;
        break;

    }
    return(codeval_u16);
}

/*!
 ***************************************************************************************************
 * \brief Convert a machine coded value into a physical value
 *
 * \note  Only for internal use
 *
 * \param [in] unit_en physical unit of the variable
 * \param [in] codeval_u16 machine encoded value
 *
 * \return  physical value
 ***************************************************************************************************
 */
sint32 rba_IoExtFscInjS_Hex2Phys(rba_IoExtFscInjS_xUnit_ten unit_en, uint16 codeval_u16)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we do not use pbs data */

    sint32 physVal_s32;
    /* Convert physical unit into hex code value */
    switch(unit_en)
    {
        case RBA_IOEXTFSCINJS_UNIT_NONE:
        {
            physVal_s32 = (sint32)codeval_u16;
        }
        break;
        case RBA_IOEXTFSCINJS_UNIT_NS:
        {
            physVal_s32 = rba_IoExtFscSrv_TimerVal2NanoSeconds(codeval_u16, 1);
        }
        break;
        case RBA_IOEXTFSCINJS_UNIT_MA_BOOST:
        {
            physVal_s32 = rba_IoExtFscSrv_Dac8Val2MilliAmpere( (uint8)codeval_u16,
                                                                RBA_IOEXTFSCINJS_RSHUNT_C_FACTOR,
                                                                RBA_IOEXTFSCINJS_GAINBOOST_C_FACTOR );
        }
        break;
        case RBA_IOEXTFSCINJS_UNIT_MA_PULL:
        {
            physVal_s32 = rba_IoExtFscSrv_Dac8Val2MilliAmpere( (uint8)codeval_u16,
                                                                RBA_IOEXTFSCINJS_RSHUNT_C_FACTOR,
                                                                RBA_IOEXTFSCINJS_GAINPULL_C_FACTOR );
        }
        break;
        case RBA_IOEXTFSCINJS_UNIT_MA_HOLD:
        {
            physVal_s32 = rba_IoExtFscSrv_Dac8Val2MilliAmpere( (uint8)codeval_u16,
                                                                RBA_IOEXTFSCINJS_RSHUNT_C_FACTOR,
                                                                RBA_IOEXTFSCINJS_GAINHOLD_C_FACTOR );
        }
        break;

        default:
            physVal_s32 = 0;
        break;
    }
    return(physVal_s32);
}

/*!
 ***************************************************************************************************
 * \brief Convert a machine coded dataset into a physical dataset
 *
 * \note  Only for internal use
 *
 * \param [in]  dsethex_pstr  address of machine encoded dataset
 * \param [out] dsetphys_pstr address of physcial encoded dataset
 ***************************************************************************************************
 */
void rba_IoExtFscInjS_DSetHex2Phys(const rba_IoExtFscInjS_xDatasetHex_tst*  dsethex_pstr,
                                                   rba_IoExtFscInjS_xDatasetPhys_tst* dsetphys_pstr)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we do not use pbs data */
    sint32  temp_s32;
    uint16  temp_u16;

    temp_s32 = rba_IoExtFscInjS_Hex2Phys(RBA_IOEXTFSCINJS_UNIT_MA_BOOST, (dsethex_pstr -> iBoostMaxMin_u16    ) & 0x00FFu);
    dsetphys_pstr -> iBoostMin_s32 = temp_s32;

    temp_s32 = rba_IoExtFscInjS_Hex2Phys(RBA_IOEXTFSCINJS_UNIT_MA_BOOST, (dsethex_pstr -> iBoostMaxMin_u16 >> 8u) & 0x00FFu);
    dsetphys_pstr -> iBoostMax_s32 = temp_s32;

    temp_s32 = rba_IoExtFscInjS_Hex2Phys(RBA_IOEXTFSCINJS_UNIT_MA_PULL,  (dsethex_pstr -> iPullMaxMin_u16     ) & 0x00FFu);
    dsetphys_pstr -> iPullMin_s32  = temp_s32;

    temp_s32 = rba_IoExtFscInjS_Hex2Phys(RBA_IOEXTFSCINJS_UNIT_MA_PULL,  (dsethex_pstr -> iPullMaxMin_u16  >> 8u) & 0x00FFu);
    dsetphys_pstr -> iPullMax_s32  = temp_s32;

    temp_s32 = rba_IoExtFscInjS_Hex2Phys(RBA_IOEXTFSCINJS_UNIT_MA_HOLD,  (dsethex_pstr -> iHoldMaxMin_u16     ) & 0x00FFu);
    dsetphys_pstr -> iHoldMin_s32  = temp_s32;

    temp_s32 = rba_IoExtFscInjS_Hex2Phys(RBA_IOEXTFSCINJS_UNIT_MA_HOLD,  (dsethex_pstr -> iHoldMaxMin_u16  >> 8u) & 0x00FFu);
    dsetphys_pstr -> iHoldMax_s32  = temp_s32;

    /* Do runtime compensation for timing value: boost timeout */
    temp_u16 = dsethex_pstr -> tiBoost_u16;
    temp_u16 = Mfx_Add_u16s16_u16( temp_u16, RBA_IOEXTFSCINJS_BLNGTH_C_OFFSET );
    temp_s32 = rba_IoExtFscInjS_Hex2Phys(RBA_IOEXTFSCINJS_UNIT_NS, temp_u16);
    dsetphys_pstr -> tiBoost_u32 = (uint32)temp_s32;

    /* Do runtime compensation for timing value: pull timeout */
    temp_u16 = dsethex_pstr -> tiPull_u16;
    temp_u16 = Mfx_Add_u16s16_u16( temp_u16, RBA_IOEXTFSCINJS_PLNGTH_C_OFFSET );
    temp_s32 = rba_IoExtFscInjS_Hex2Phys(RBA_IOEXTFSCINJS_UNIT_NS, temp_u16);
    dsetphys_pstr -> tiPull_u32 = (uint32)temp_s32;

    dsetphys_pstr -> numBoost_u8 = (uint8)dsethex_pstr -> numBoost_u16;
}

/*!
 ***************************************************************************************************
 * \brief Convert a physical coded dataset into a machine dataset
 *
 * \note  Only for internal use
 *
 * \param [in]  dsetphys_pstr address of physcial encoded dataset
 * \param [out] dsethex_pstr  address of machine encoded dataset
 ***************************************************************************************************
 */
void rba_IoExtFscInjS_DSetPhys2Hex(const rba_IoExtFscInjS_xDatasetPhys_tst* dsetphys_pstr,
                                                   rba_IoExtFscInjS_xDatasetHex_tst*  dsethex_pstr)
{
    /* rba_IoExtFscInjS_IsStateReady() not needed because we do not use pbs data */

    uint16 temp_u16;

    /* Convert physical values to hex values                                                  */
    temp_u16  = (rba_IoExtFscInjS_Phys2Hex(RBA_IOEXTFSCINJS_UNIT_MA_BOOST, dsetphys_pstr -> iBoostMin_s32) & 0x00FFu);
    temp_u16 |= (uint16) ((rba_IoExtFscInjS_Phys2Hex(RBA_IOEXTFSCINJS_UNIT_MA_BOOST, dsetphys_pstr -> iBoostMax_s32) & 0x00FFu) << 8u);
    dsethex_pstr -> iBoostMaxMin_u16    = temp_u16;

    temp_u16  = (rba_IoExtFscInjS_Phys2Hex(RBA_IOEXTFSCINJS_UNIT_MA_PULL,  dsetphys_pstr -> iPullMin_s32  ) & 0x00FFu);
    temp_u16 |= (uint16) ((rba_IoExtFscInjS_Phys2Hex(RBA_IOEXTFSCINJS_UNIT_MA_PULL,  dsetphys_pstr -> iPullMax_s32  ) & 0x00FFu) << 8u);
    dsethex_pstr -> iPullMaxMin_u16     = temp_u16;

    temp_u16  = (rba_IoExtFscInjS_Phys2Hex(RBA_IOEXTFSCINJS_UNIT_MA_HOLD,  dsetphys_pstr -> iHoldMin_s32  ) & 0x00FFu);
    temp_u16 |= (uint16) ((rba_IoExtFscInjS_Phys2Hex(RBA_IOEXTFSCINJS_UNIT_MA_HOLD,  dsetphys_pstr -> iHoldMax_s32  ) & 0x00FFu) << 8u);
    dsethex_pstr -> iHoldMaxMin_u16     = temp_u16;

    /* Do runtime compensation for timing value: boost timeout */
    temp_u16 = rba_IoExtFscInjS_Phys2Hex(RBA_IOEXTFSCINJS_UNIT_NS,(sint32)dsetphys_pstr -> tiBoost_u32);
    temp_u16 = Mfx_Sub_u16s16_u16( temp_u16, RBA_IOEXTFSCINJS_BLNGTH_C_OFFSET );
    dsethex_pstr -> tiBoost_u16 = temp_u16;

    /* Do runtime compensation for timing value: pull timeout */
    temp_u16 = rba_IoExtFscInjS_Phys2Hex(RBA_IOEXTFSCINJS_UNIT_NS,(sint32)dsetphys_pstr -> tiPull_u32);
    temp_u16 = Mfx_Sub_u16s16_u16( temp_u16, RBA_IOEXTFSCINJS_PLNGTH_C_OFFSET );
    dsethex_pstr -> tiPull_u16 = temp_u16;

    dsethex_pstr -> numBoost_u16 = dsetphys_pstr -> numBoost_u8;
}

/*!
 ***************************************************************************************************
 * \brief Compare two machine coded datasets
 *
 * \note  Only for internal use
 *
 * \param [in] dsethex1_pstr address of machine encoded dataset 1
 * \param [in] dsethex2_pstr address of machine encoded dataset 2
 *
 * \return  result of comparasion (TRUE = equal; FALSE = unequal)
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscInjS_CompDSetHex(const rba_IoExtFscInjS_xDatasetHex_tst* dsethex1_pstr,
                                            const rba_IoExtFscInjS_xDatasetHex_tst* dsethex2_pstr)
{
    /* rba_IoExtFscInjS_CheckInit() not needed because we do not use pbs data */

    Std_ReturnType result_u8 = E_OK;
    if (   ( dsethex1_pstr->iBoostMaxMin_u16 != dsethex2_pstr->iBoostMaxMin_u16   )
        || ( dsethex1_pstr->iHoldMaxMin_u16  != dsethex2_pstr->iHoldMaxMin_u16    )
        || ( dsethex1_pstr->iPullMaxMin_u16  != dsethex2_pstr->iPullMaxMin_u16    )
        || ( dsethex1_pstr->tiBoost_u16      != dsethex2_pstr->tiBoost_u16 )
        || ( dsethex1_pstr->tiPull_u16       != dsethex2_pstr->tiPull_u16 )
        || ( dsethex1_pstr->numBoost_u16     != dsethex2_pstr->numBoost_u16 ) )
    {
        result_u8 = E_NOT_OK;
    }
    return(result_u8);
}

#define RBA_IOEXTFSCINJS_STOP_SEC_CODE
#include "rba_IoExtFscInjS_MemMap.h"

#endif /* RBA_IOEXTFSCINJS_CFG_MODULE_ACTIVE */

/*! @} */
