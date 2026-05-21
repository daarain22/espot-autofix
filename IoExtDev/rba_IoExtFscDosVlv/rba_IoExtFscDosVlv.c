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
 * Global / Static variables
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCDOSVLV_START_SEC_VAR_CLEARED_32
#include "rba_IoExtFscDosVlv_MemMap.h"
uint32 rba_IoExtFscDosVlv_stCommErrDev_au32[RBA_IOEXTFSCDOSVLV_MAX_DEVS];
uint32 rba_IoExtFscDosVlv_xErrorfield_u32 = 0;
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_CLEARED_32
#include "rba_IoExtFscDosVlv_MemMap.h"

#define RBA_IOEXTFSCDOSVLV_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscDosVlv_MemMap.h"
rba_IoExtFscDosVlv_xInitStatus_ten rba_IoExtFscDosVlv_xInitStatus_en = RBA_IOEXTFSCDOSVLV_STATE_POWER_ON;
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscDosVlv_MemMap.h"

#define RBA_IOEXTFSCDOSVLV_START_SEC_PBS_CLEARED_8
#include "rba_IoExtFscDosVlv_MemMap.h"
uint8 rba_IoExtFscDosVlv_nrCfgSet_u8;
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_PBS_CLEARED_8
#include "rba_IoExtFscDosVlv_MemMap.h"

#define RBA_IOEXTFSCDOSVLV_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscDosVlv_MemMap.h"
uint16 rba_IoExtFscDosVlv_xComBufDRamInit_au16[RBA_IOEXTFSCDOSVLV_MAX_DRAMINITWORDS];
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscDosVlv_MemMap.h"

/*
 ***************************************************************************************************
 * Code
 ***************************************************************************************************
 */

#define RBA_IOEXTFSCDOSVLV_START_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

/*!
 ***************************************************************************************************
 * \brief Select post build config set
 *
 *        The following order is mandatory:
 *        1 ) rba_IoExtFscDosVlv_Init                 : select post build config set
 *        2 ) rba_IoExtFscDosVlv_Init* methods        : to init the DRAM buffer
 *        3 ) rba_IoExtFscDosVlv_ProcIniEnd           : upload DRAM init values
 *        4a) rba_IoExtFscDosVlv_Get* /               : to get runtime values
 *            rba_IoExtFscDosVlv_Set*                 : to set runtime values
 *        4b) rba_IoExtFscDosVlv_Proc (10ms task)     : to evaluate diagnosis result
 *
 * \ingroup grp_Proc_Init
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_IniEnd.c
 *
 * \param [in] xCfg_cpcen pointer to rba_IoExtFscDosVlv_ConfigType object to select config set
 ***************************************************************************************************
 */
void rba_IoExtFscDosVlv_Init (const rba_IoExtFscDosVlv_ConfigType * const xCfg_cpcen)
{
    uint8 idxSig_u8;
    uint16 addr_u16;
    uint16 dramStart_u16;
    uint16 dramSize_u16;
    const uint16 * dramInit_pcau16;

    if (   ( RBA_IOEXTFSCDOSVLV_STATE_POWER_ON == rba_IoExtFscDosVlv_xInitStatus_en )
        && ( NULL_PTR != xCfg_cpcen )
        && ( (*(xCfg_cpcen)) < rba_IoExtFscDosVlv_nrPbCfg_en ) )
    {
        rba_IoExtFscDosVlv_nrCfgSet_u8 = (uint8) *xCfg_cpcen;

        /* Behind rba_IoExtFscDosVlv_ConfigType there is just an index. Each config set has a seperate index.
         * There might be config sets with rba_IoExtFscDosVlv configuration, and there might be configs sets without
         * rba_IoExtFscDosVlv configuration. The perl processor has sorted these indexes, so that config sets
         * with rba_IoExtFscDosVlv configuration are first, then there are configs sets without rba_IoExtFscDosVlv
         * configuration. RBA_IOEXTFSCDOSVLV_MAX_CONFIGSET_DOSVLV is the count of config sets with valid
         * rba_IoExtFscDosVlv config.
         * E.g. RBA_IOEXTFSCDOSVLV_MAX_CONFIGSET_DOSVLV = 1 -> only index 0 is a config set with rba_IoExtFscDosVlv config.
         */
        if (rba_IoExtFscDosVlv_nrCfgSet_u8 >= RBA_IOEXTFSCDOSVLV_MAX_CONFIGSET_DOSVLV)
        {
            rba_IoExtFscDosVlv_xInitStatus_en = RBA_IOEXTFSCDOSVLV_STATE_DEACTIVATED;
            /* set error bitfield */
            rba_IoExtFscDosVlv_SetInternalError ( RBA_IOEXTFSCDOSVLV_ERRFIELD_MODULE_DEACTIVATED );
#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                                   RBA_IOEXTFSCDOSVLV_SERVICE_ID_INIT, RBA_IOEXTFSCDOSVLV_DET_ID_MODULE_DEACTIVATED);
#endif
        }
        else
        {
            rba_IoExtFscDosVlv_InitArrays (rba_IoExtFscDosVlv_nrCfgSet_u8);

            SchM_Enter_rba_IoExtFscDosVlv_InitDram();
            /* we need an SPI method buffer to init the DRAM in the device. */
            /* to save memory, we only have one RAM buffer for all config sets */
            /* all signals share one buffer, start index and dram size is stored in rba_IoExtFscDosVlv_xSignalInfo_cast */
            /* the init values for the different config sets will be copied from flash during runtime */
            for (idxSig_u8 = RBA_IOEXTFSCDOSVLV_SIGNAL_0; idxSig_u8 < RBA_IOEXTFSCDOSVLV_NUM_SIGNALS; idxSig_u8++)
            {
                /* Get the start address in init buffer for this DRAM instance */
                dramStart_u16   = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxDRamInitBufStart_u16;
                /* Get the size for this DRAM instance */
                dramSize_u16    = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xDramSize_u16;
                /* Get the pointer for init-values for this DRAM instance */
                dramInit_pcau16 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xDramInitContent_pcau16;
                /* Initialise the buffer for this DRAM instance */
                for (addr_u16 = 0; addr_u16 < dramSize_u16; addr_u16++)
                {
                    rba_IoExtFscDosVlv_xComBufDRamInit_au16[addr_u16 + dramStart_u16] = dramInit_pcau16[addr_u16];
                }
            }
            SchM_Exit_rba_IoExtFscDosVlv_InitDram();

            /* post build configuration known -> set state */
            rba_IoExtFscDosVlv_xInitStatus_en = RBA_IOEXTFSCDOSVLV_STATE_INIT_DONE;
        }
    }
    else
    {
        /* set error bitfield */
        rba_IoExtFscDosVlv_SetInternalError ( RBA_IOEXTFSCDOSVLV_ERRFIELD_INIT_FAILED );
#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                               RBA_IOEXTFSCDOSVLV_SERVICE_ID_INIT, RBA_IOEXTFSCDOSVLV_DET_ID_INIT_FAILED);
#endif
    }
}

/*!
 **********************************************************************************************************************
 * \brief   rba_IoExtFscDosVlv_MoInitCheck - check if given pointer is currently active post build set
 *
 * \param   idxPB_cpcu8     Pointer referring to a post-build config set.
 *
 * \return  E_OK            Post-build config set identified by the input pointer is identical to the active config set.
 *          E_NOT_OK        Post-build config set identified by the input pointer is not identical to the active config set
 *                              or is a NULL_PTR.
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscDosVlv_MoInitCheck( const rba_IoExtFscDosVlv_ConfigType* idxPB_cpcu8 )
{
    Std_ReturnType xExec_b = E_NOT_OK;

    if (NULL_PTR == idxPB_cpcu8)
    {
        /* Parameter is NULL_PTR */
        xExec_b = E_NOT_OK;
    }
    else if ( rba_IoExtFscDosVlv_nrCfgSet_u8 != ((uint8)(*idxPB_cpcu8)) )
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
 * \brief Initialisation for rba_IoExtFscDosVlv: Upload DRAM init values
 *
 *        The following order is mandatory:
 *        1 ) rba_IoExtFscDosVlv_Init                 : select post build config set
 *        2 ) rba_IoExtFscDosVlv_Init* methods        : to init the DRAM buffer
 *        3 ) rba_IoExtFscDosVlv_ProcIniEnd           : upload DRAM init values
 *        4a) rba_IoExtFscDosVlv_Get* /               : to get runtime values
 *            rba_IoExtFscDosVlv_Set*                 : to set runtime values
 *        4b) rba_IoExtFscDosVlv_Proc (10ms task)     : to evaluate diagnosis result
 *
 * \ingroup grp_Proc_Init
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_IniEnd.c
 ***************************************************************************************************
 */
void rba_IoExtFscDosVlv_ProcIniEnd(void)
{
    rba_IoExtFscSrv_MethodId_ten    idxSpiMethInit_en;
    uint16                          xBaseDRamAddr_u16;
    uint8                           idxDev_u8;
    uint8                           idxSig_u8;
    Std_ReturnType                  retValue_u8 = E_OK;

    if ( RBA_IOEXTFSCDOSVLV_STATE_INIT_DONE == rba_IoExtFscDosVlv_xInitStatus_en  )
    {
        /* Init DRAM for all signals */
        for (idxSig_u8 = RBA_IOEXTFSCDOSVLV_SIGNAL_0; idxSig_u8 < RBA_IOEXTFSCDOSVLV_NUM_SIGNALS; idxSig_u8++)
        {
            /* Get the SPI method which is assigned to init this particular DRam Inst */
            idxSpiMethInit_en   = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxSpiMethInit_en;
            /* Get the base address of this particular DRam Inst */
            xBaseDRamAddr_u16   = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xDRamBaseAddr_u16;

            if ( E_OK == retValue_u8 ) 
            {
                retValue_u8 = rba_IoExtFscSrv_ActvMethod(idxSpiMethInit_en, xBaseDRamAddr_u16, NULL_PTR);
                if ( E_OK != retValue_u8 )
                {
                    /* Get the device number */
                    idxDev_u8 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxDev_u8;
                    /* store error */
                    rba_IoExtFscDosVlv_SetCommonError(idxDev_u8, RBA_IOEXTFSCDOSVLV_POS_CE_SPIINIT);
#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                                           RBA_IOEXTFSCDOSVLV_SERVICE_ID_PROCINIEND, RBA_IOEXTFSCDOSVLV_DET_ID_SPIINIT);
#endif
                }
            }
        }

        if ( E_OK == retValue_u8 ) 
        {
            /* dram is initialized -> set state */
            rba_IoExtFscDosVlv_xInitStatus_en = RBA_IOEXTFSCDOSVLV_STATE_READY;
        }
    }
    else
    {
        /* set error bitfield */
        rba_IoExtFscDosVlv_SetInternalError ( RBA_IOEXTFSCDOSVLV_ERRFIELD_INI_TIMING );
#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                               RBA_IOEXTFSCDOSVLV_SERVICE_ID_PROCINIEND, RBA_IOEXTFSCDOSVLV_DET_ID_INI_TIMING);
#endif
    }
}

/*!
 ***************************************************************************************************
 * \brief rba_ioExtFscDosVlv Diagnosis process: evaluate diagnosis results
 *
 *        The following order is mandatory:
 *        1 ) rba_IoExtFscDosVlv_Init                 : select post build config set
 *        2 ) rba_IoExtFscDosVlv_Init* methods        : to init the DRAM buffer
 *        3 ) rba_IoExtFscDosVlv_ProcIniEnd           : upload DRAM init values
 *        4a) rba_IoExtFscDosVlv_Get* /               : to get runtime values
 *            rba_IoExtFscDosVlv_Set*                 : to set runtime values
 *        4b) rba_IoExtFscDosVlv_Proc (10ms task)     : to evaluate diagnosis result
 *
 * \ingroup grp_Proc_Cycl
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_IniEnd.c
 ***************************************************************************************************
 */
void rba_IoExtFscDosVlv_Proc(void)
{
    static uint8 idxSig_u8;

    /* Make sure we are initialized */
    if ( RBA_IOEXTFSCDOSVLV_STATE_READY == rba_IoExtFscDosVlv_xInitStatus_en  )
    {
        /* Update diagnostic information of current signal */
        if (E_OK == rba_IoExtFscDosVlv_UpdateDiagnosis(idxSig_u8))
        {
            /* Signal update completed => proceed with next signal */
            idxSig_u8++;
            if (RBA_IOEXTFSCDOSVLV_NUM_SIGNALS <= idxSig_u8)
            {
                idxSig_u8 = RBA_IOEXTFSCDOSVLV_SIGNAL_0;
            }
        }
    }
    else
    {
        /* set error bitfield */
        rba_IoExtFscDosVlv_SetInternalError ( RBA_IOEXTFSCDOSVLV_ERRFIELD_SYNC_TASK_TOO_EARLY );
#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID, RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                            RBA_IOEXTFSCDOSVLV_SERVICE_ID_DIAGPROC, RBA_IOEXTFSCDOSVLV_DET_ID_SYNC_TASK_TOO_EARLY);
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
 * \param [in] physVal_cs32 physical value
 *
 * \return  machine encoded value
 ***************************************************************************************************
 */
uint16 rba_IoExtFscDosVlv_Phys2Hex(rba_IoExtFscDosVlv_xUnit_ten unit_en, const sint32 physVal_cs32)
{
    /* rba_IoExtFscDosVlv_IsStateReady() not needed because we do not use pbs data */

    uint16 codeval_u16;
    /* Convert physical unit into hex code value */
    switch(unit_en)
    {
        case RBA_IOEXTFSCDOSVLV_UNIT_NONE:
        {
            codeval_u16 = (uint16)physVal_cs32;
        }
        break;
        case RBA_IOEXTFSCDOSVLV_UNIT_NS:
        {
            codeval_u16 = rba_IoExtFscSrv_NanoSeconds2TimerVal(physVal_cs32, 1);
        }
        break;

        default:
            codeval_u16 = 0;
            rba_IoExtFscDosVlv_SetInternalError ( RBA_IOEXTFSCDOSVLV_ERRFIELD_CONV_NOT_SUPPORTED );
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
 * \param [in] codeval_cu16 machine encoded value
 *
 * \return  physical value
 ***************************************************************************************************
 */
sint32 rba_IoExtFscDosVlv_Hex2Phys(rba_IoExtFscDosVlv_xUnit_ten unit_en, const uint16 codeval_cu16)
{
    /* rba_IoExtFscDosVlv_IsStateReady() not needed because we do not use pbs data */

    sint32 physVal_s32;
    /* Convert physical unit into hex code value */
    switch(unit_en)
    {
        case RBA_IOEXTFSCDOSVLV_UNIT_NONE:
        {
            physVal_s32 = (sint32)codeval_cu16;
        }
        break;
        case RBA_IOEXTFSCDOSVLV_UNIT_NS:
        {
            physVal_s32 = rba_IoExtFscSrv_TimerVal2NanoSeconds(codeval_cu16, 1);
        }
        break;
        default:
            physVal_s32 = 0;
            rba_IoExtFscDosVlv_SetInternalError ( RBA_IOEXTFSCDOSVLV_ERRFIELD_CONV_NOT_SUPPORTED );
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
 * \param [in]  xDSetHex_pst  address of machine encoded dataset
 * \param [out] xDSetPhys_pst address of physical encoded dataset
 ***************************************************************************************************
 */
void rba_IoExtFscDosVlv_DSetHex2Phys( uint8 idxSig_u8,
                                      const rba_IoExtFscDosVlv_xDatasetHex_tst*  xDSetHex_pst,
                                            rba_IoExtFscDosVlv_xDatasetPhys_tst* xDSetPhys_pst )
{
    sint32 temp_s32 = 0;
    uint16 milliGain_u16;
    uint16 milliOhm_u16;

    /* Log invalid usage */
    (void) rba_IoExtFscDosVlv_IsStateInitDoneOrReady();

    /* Copy gain selection */
    xDSetPhys_pst -> xGainSel_u16 = xDSetHex_pst -> xGainSel_u16;

    /* Time conversions */
    xDSetPhys_pst -> tiOpening_u32      = (uint32) rba_IoExtFscDosVlv_Hex2Phys(RBA_IOEXTFSCDOSVLV_UNIT_NS, xDSetHex_pst -> tiOpening_u16);
    xDSetPhys_pst -> tiFastDecay_u32    = (uint32) rba_IoExtFscDosVlv_Hex2Phys(RBA_IOEXTFSCDOSVLV_UNIT_NS, xDSetHex_pst -> tiFastDecay_u16);
    xDSetPhys_pst -> tiFreeWheeling_u32 = (uint32) rba_IoExtFscDosVlv_Hex2Phys(RBA_IOEXTFSCDOSVLV_UNIT_NS, xDSetHex_pst -> tiFreeWheeling_u16);

    /* PWM duty cycle conversion */
    xDSetPhys_pst -> ratOpening_u8 = 
            Mfx_RDiv_u32u32_u8(((xDSetHex_pst -> ratOpeningOn_u16) * 100), ((xDSetHex_pst -> ratOpeningOn_u16) + (xDSetHex_pst -> ratOpeningOff_u16)));

    /* Hold current conversions: get gain and shunt depending on signal index and gain selection bit */
    if ( 0 == (xDSetPhys_pst -> xGainSel_u16) ) 
    {
        (void) rba_IoExtFscDosVlv_GetParameter(idxSig_u8, (uint8)RBA_IOEXTFSCDOSVLV_PARA_IDX_HGAIN0_C_FACTOR, &temp_s32);
    }
    else
    {
        (void) rba_IoExtFscDosVlv_GetParameter(idxSig_u8, (uint8)RBA_IOEXTFSCDOSVLV_PARA_IDX_HGAIN1_C_FACTOR, &temp_s32);
    }
    milliGain_u16 = (uint16) temp_s32;
    (void) rba_IoExtFscDosVlv_GetParameter(idxSig_u8, (uint8)RBA_IOEXTFSCDOSVLV_PARA_IDX_RSHUNT_C_FACTOR, &temp_s32);
    milliOhm_u16 = (uint16) temp_s32;

    /* Hold current conversions */
    xDSetPhys_pst -> iHoldMin_s32 = rba_IoExtFscSrv_Dac8Val2MilliAmpere( (uint8)((xDSetHex_pst -> iHoldMaxMin_u16     ) & 0x00FFu), milliOhm_u16, milliGain_u16 );
    xDSetPhys_pst -> iHoldMax_s32 = rba_IoExtFscSrv_Dac8Val2MilliAmpere( (uint8)((xDSetHex_pst -> iHoldMaxMin_u16 >> 8u ) & 0x00FFu), milliOhm_u16, milliGain_u16 );
}

/*!
 ***************************************************************************************************
 * \brief Convert a physical coded dataset into a machine dataset
 *
 * \note  Only for internal use
 *
 * \param [in]  xDSetPhys_pst address of physical encoded dataset
 * \param [out] xDSetHex_pst  address of machine encoded dataset
 ***************************************************************************************************
 */
void rba_IoExtFscDosVlv_DSetPhys2Hex( uint8 idxSig_u8,
                                      const rba_IoExtFscDosVlv_xDatasetPhys_tst* xDSetPhys_pst,
                                            rba_IoExtFscDosVlv_xDatasetHex_tst*  xDSetHex_pst  )
{
    sint32 temp_s32 = 0;
    uint16 milliGain_u16;
    uint16 milliOhm_u16;
    uint8  ratOpening_u8;

    /* Log invalid usage */
    (void) rba_IoExtFscDosVlv_IsStateInitDoneOrReady();

    /* Copy gain selection */
    xDSetHex_pst -> xGainSel_u16 = xDSetPhys_pst -> xGainSel_u16;

    /* Time conversions */
    xDSetHex_pst -> tiOpening_u16      = rba_IoExtFscDosVlv_Phys2Hex(RBA_IOEXTFSCDOSVLV_UNIT_NS,(sint32)xDSetPhys_pst -> tiOpening_u32);
    xDSetHex_pst -> tiFastDecay_u16    = rba_IoExtFscDosVlv_Phys2Hex(RBA_IOEXTFSCDOSVLV_UNIT_NS,(sint32)xDSetPhys_pst -> tiFastDecay_u32);
    xDSetHex_pst -> tiFreeWheeling_u16 = rba_IoExtFscDosVlv_Phys2Hex(RBA_IOEXTFSCDOSVLV_UNIT_NS,(sint32)xDSetPhys_pst -> tiFreeWheeling_u32);

    /* PWM conversion: Get the total end of count value (=On+Off times added) */
    (void) rba_IoExtFscDosVlv_GetParameter(idxSig_u8, (uint8)RBA_IOEXTFSCDOSVLV_PARA_IDX_OPERIOD_EOC, &temp_s32);

    /* PWM conversion: Limit duty cycle to 100 percent */
    ratOpening_u8 = xDSetPhys_pst -> ratOpening_u8;
    if ( ratOpening_u8 > 100 ) 
    {
        ratOpening_u8 = 100;
    }

    /* PWM conversion: Create On and Off timer EOC values; note: temp_s32 holds uint16 value */
    xDSetHex_pst -> ratOpeningOn_u16 = Mfx_RDiv_u32u32_u16((((uint16) temp_s32) * ratOpening_u8),100);
    xDSetHex_pst -> ratOpeningOff_u16 = ((uint16) temp_s32) - (xDSetHex_pst -> ratOpeningOn_u16);

    /* Hold current conversions: get gain and shunt depending on signal index and gain selection bit */
    if ( 0 == (xDSetHex_pst -> xGainSel_u16) ) 
    {
        (void) rba_IoExtFscDosVlv_GetParameter(idxSig_u8, (uint8)RBA_IOEXTFSCDOSVLV_PARA_IDX_HGAIN0_C_FACTOR, &temp_s32);
    }
    else
    {
        (void) rba_IoExtFscDosVlv_GetParameter(idxSig_u8, (uint8)RBA_IOEXTFSCDOSVLV_PARA_IDX_HGAIN1_C_FACTOR, &temp_s32);
    }
    milliGain_u16 = (uint16) temp_s32;
    (void) rba_IoExtFscDosVlv_GetParameter(idxSig_u8, (uint8)RBA_IOEXTFSCDOSVLV_PARA_IDX_RSHUNT_C_FACTOR, &temp_s32);
    milliOhm_u16 = (uint16) temp_s32;

    /* Hold current conversions */
    xDSetHex_pst -> iHoldMaxMin_u16  =  rba_IoExtFscSrv_MilliAmpere2Dac8Val ( xDSetPhys_pst -> iHoldMin_s32, milliOhm_u16, milliGain_u16 );
    xDSetHex_pst -> iHoldMaxMin_u16 |= (uint16) ((((uint16) rba_IoExtFscSrv_MilliAmpere2Dac8Val ( xDSetPhys_pst -> iHoldMax_s32, milliOhm_u16, milliGain_u16 )) & 0x00FFu) << 8u);
}

/*!
 ***************************************************************************************************
 * \brief Compare two machine coded datasets
 *
 * \note  Only for internal use
 *
 * \param [in] xDSetHex1_pst address of machine encoded dataset 1
 * \param [in] xDSetHex2_pst address of machine encoded dataset 2
 *
 * \return  result of comparison (E_OK = equal; E_NOT_OK = unequal)
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscDosVlv_CompDSetHex( const rba_IoExtFscDosVlv_xDatasetHex_tst* xDSetHex1_pst,
                                               const rba_IoExtFscDosVlv_xDatasetHex_tst* xDSetHex2_pst )
{
    /* rba_IoExtFscDosVlv_CheckInit() not needed because we do not use pbs data */
    Std_ReturnType result_u8 = E_OK;
    if  (  ( xDSetHex1_pst->tiFastDecay_u16    != xDSetHex2_pst->tiFastDecay_u16 )
        || ( xDSetHex1_pst->tiFreeWheeling_u16 != xDSetHex2_pst->tiFreeWheeling_u16 )
        || ( xDSetHex1_pst->xGainSel_u16       != xDSetHex2_pst->xGainSel_u16 )
        || ( xDSetHex1_pst->iHoldMaxMin_u16    != xDSetHex2_pst->iHoldMaxMin_u16 )
        || ( xDSetHex1_pst->tiOpening_u16      != xDSetHex2_pst->tiOpening_u16 )
        || ( xDSetHex1_pst->ratOpeningOff_u16  != xDSetHex2_pst->ratOpeningOff_u16 )
        || ( xDSetHex1_pst->ratOpeningOn_u16   != xDSetHex2_pst->ratOpeningOn_u16 )  )
    {
        result_u8 = E_NOT_OK;
    }
    return(result_u8);
}

#define RBA_IOEXTFSCDOSVLV_STOP_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

#endif /* RBA_IOEXTFSCDOSVLV_CFG_MODULE_ACTIVE */

/*! @} */
