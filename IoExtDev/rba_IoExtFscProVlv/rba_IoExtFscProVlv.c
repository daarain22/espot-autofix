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
 * Global / Static variables
 **********************************************************************************************************************
 */

#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_32
#include "rba_IoExtFscProVlv_MemMap.h"
uint32 rba_IoExtFscProVlv_stCommErrSig_au32[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
uint32 rba_IoExtFscProVlv_xErrorfield_u32;
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_32
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"
rba_IoExtFscProVlv_xInitStatus_ten rba_IoExtFscProVlv_xInitStatus_en = RBA_IOEXTFSCPROVLV_STATE_POWER_ON;
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_INIT_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_PBS_CLEARED_8
#include "rba_IoExtFscProVlv_MemMap.h"
uint8 rba_IoExtFscProVlv_numSig_u8;
#define RBA_IOEXTFSCPROVLV_STOP_SEC_PBS_CLEARED_8
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscProVlv_MemMap.h"
uint16 rba_IoExtFscProVlv_xComBufDRamInit_au16[RBA_IOEXTFSCPROVLV_MAX_DRAMINITWORDS];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"
const rba_IoExtFscProVlv_SignalInfo_tst * rba_IoExtFscProVlv_SignalInfo_pcast;
const uint8 * rba_IoExtFscProVlv_idxSignalAlias_pcau8;
#define RBA_IOEXTFSCPROVLV_STOP_SEC_PBS_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"

/*
 **********************************************************************************************************************
 * Code
 **********************************************************************************************************************
 */

#define RBA_IOEXTFSCPROVLV_START_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

/*!
 **********************************************************************************************************************
 * \brief Select post build config set
 *
 *        The following order is mandatory:
 *        1 ) rba_IoExtFscProVlv_Init                 : select post build config set
 *        2 ) rba_IoExtFscProVlv_Init* methods        : to init the DRAM buffer
 *        3 ) rba_IoExtFscProVlv_ProcIniEnd           : upload DRAM init values
 *        4a) rba_IoExtFscProVlv_Get* /               : to get runtime values
 *            rba_IoExtFscProVlv_Set*                 : to set runtime values
 *        4b) rba_IoExtFscProVlv_Proc (10ms task)     : to evaluate diagnosis result
 *
 * \ingroup grp_Proc_Init
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_IniEnd.c
 *
 * \param [in] xCfg_pcen pointer to rba_IoExtFscProVlv_ConfigType object to select config set
 **********************************************************************************************************************
 */
void rba_IoExtFscProVlv_Init(const rba_IoExtFscProVlv_ConfigType * xCfg_pcen)
{
    uint8 idxSig_u8;
    uint16 addr_u16;
    uint16 dramStart_u16;
    uint16 dramSize_u16;
    const uint16 * dramInit_pcau16;
    rba_IoExtFscProVlv_ConfigType xCfg_en;

    if ((rba_IoExtFscProVlv_xInitStatus_en == RBA_IOEXTFSCPROVLV_STATE_POWER_ON) &&
        (xCfg_pcen != NULL_PTR)                                                  &&
        (*xCfg_pcen < rba_IoExtFscProVlv_nrPbCfg_en))
    {
        xCfg_en = *xCfg_pcen;

        /* Behind rba_IoExtFscProVlv_ConfigType there is just an index. Each config set has a separate index.        */
        /* There might be config sets with rba_IoExtFscProVlv configuration, and there might be configs sets without */
        /* rba_IoExtFscProVlv configuration. The Perl processor has sorted these indices, so that config sets        */
        /* with rba_IoExtFscProVlv configuration are first, then there are configs sets without rba_IoExtFscProVlv   */
        /* configuration. RBA_IOEXTFSCPROVLV_NUM_CONFIGSET is the count of config sets with valid                    */
        /* rba_IoExtFscProVlv config.                                                                                */
        /* E.g. rba_IoExtFscProVlv_nrPbCfg_en = 1 -> only index 0 is a config set with rba_IoExtFscProVlv config.    */
        if ((uint8)xCfg_en >= RBA_IOEXTFSCPROVLV_NUM_CONFIGSET)
        {
            rba_IoExtFscProVlv_xInitStatus_en = RBA_IOEXTFSCPROVLV_STATE_DEACTIVATED;
            /* Set error bit field */
            rba_IoExtFscProVlv_SetInternalError(RBA_IOEXTFSCPROVLV_ERRFIELD_MODULE_DEACTIVATED);
#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                                   RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                                   RBA_IOEXTFSCPROVLV_SERVICE_ID_INIT,
                                   RBA_IOEXTFSCPROVLV_DET_ID_MODULE_DEACTIVATED);
#endif
        }
        else
        {
            rba_IoExtFscProVlv_idxSignalAlias_pcau8 = rba_IoExtFscProVlv_ConfigAry_cast[xCfg_en].idxSignalAlias_pcau8;
            rba_IoExtFscProVlv_SignalInfo_pcast     = rba_IoExtFscProVlv_ConfigAry_cast[xCfg_en].SignalInfo_pcast;
            rba_IoExtFscProVlv_numSig_u8            = rba_IoExtFscProVlv_ConfigAry_cast[xCfg_en].numSig_u8;

            /* We need an SPI method buffer to init the DRAM in the device. To save memory, we only have one        */
            /* RAM buffer for all config sets. All signals share one buffer, start index and DRAM size is stored in */
            /* rba_IoExtFscProVlv_SignalInfo_pcast. The init values for the different config sets will be copied    */
            /* from flash during runtime                                                                            */
            for (idxSig_u8 = 0; idxSig_u8 < rba_IoExtFscProVlv_numSig_u8; idxSig_u8++)
            {
                /* Get the start address in init buffer for this DRAM instance */
                dramStart_u16 = rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].idxDRamInitBufStart_u16;
                /* Get the size for this DRAM instance */
                dramSize_u16 = rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].xDramSize_u16;
                /* Get the pointer for init values for this DRAM instance */
                dramInit_pcau16 = rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].xDramInitContent_pcau16;
                /* Initialize the buffer for this DRAM instance */
                for (addr_u16 = 0; addr_u16 < dramSize_u16; addr_u16++)
                {
                    rba_IoExtFscProVlv_xComBufDRamInit_au16[addr_u16 + dramStart_u16] = dramInit_pcau16[addr_u16];
                }
            }

            /* Post build configuration known -> set state */
            rba_IoExtFscProVlv_xInitStatus_en = RBA_IOEXTFSCPROVLV_STATE_INIT_DONE;
        }
    }
    else
    {
        /* set error bitfield */
        rba_IoExtFscProVlv_SetInternalError (RBA_IOEXTFSCPROVLV_ERRFIELD_INIT_FAILED);

#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                               RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                               RBA_IOEXTFSCPROVLV_SERVICE_ID_INIT,
                               RBA_IOEXTFSCPROVLV_DET_ID_INIT_FAILED);
#endif
    }
}

/*!
 **********************************************************************************************************************
 * \brief   rba_IoExtFscProVlv_MoInitCheck - checks if the given pointer matches the currently active post build set
 *
 * \param   xCfg_pcen   Pointer referring to a post-build config set.
 *
 * \return  E_OK        Post-build config set identified by the input pointer is identical to the active config set.
 *          E_NOT_OK    Post-build config set identified by the input pointer is not identical to the active config set
 *                      or is a NULL_PTR.
 **********************************************************************************************************************
 */
Std_ReturnType rba_IoExtFscProVlv_MoInitCheck(const rba_IoExtFscProVlv_ConfigType * xCfg_pcen)
{
    Std_ReturnType retValue_u8 = E_NOT_OK;
    rba_IoExtFscProVlv_ConfigType xCfg_en;

    if(xCfg_pcen != NULL_PTR)
    {
        xCfg_en = *xCfg_pcen;

        if( (xCfg_en < rba_IoExtFscProVlv_nrPbCfg_en)
            &&
            (rba_IoExtFscProVlv_idxSignalAlias_pcau8 == rba_IoExtFscProVlv_ConfigAry_cast[xCfg_en].idxSignalAlias_pcau8)
            &&
            (rba_IoExtFscProVlv_SignalInfo_pcast     == rba_IoExtFscProVlv_ConfigAry_cast[xCfg_en].SignalInfo_pcast)
            &&
            (rba_IoExtFscProVlv_numSig_u8            == rba_IoExtFscProVlv_ConfigAry_cast[xCfg_en].numSig_u8))
        {
            /* Post-build config set identified by the input pointer is identical to the active config set */
            retValue_u8 = E_OK;
        }
    }
    return retValue_u8;
}

/*!
 **********************************************************************************************************************
 * \brief Initialization for rba_IoExtFscProVlv: Upload DRAM init values
 *
 *        The following order is mandatory:
 *        1 ) rba_IoExtFscProVlv_Init                 : select post build config set
 *        2 ) rba_IoExtFscProVlv_Init* methods        : to init the DRAM buffer
 *        3 ) rba_IoExtFscProVlv_ProcIniEnd           : upload DRAM init values
 *        4a) rba_IoExtFscProVlv_Get* /               : to get runtime values
 *            rba_IoExtFscProVlv_Set*                 : to set runtime values
 *        4b) rba_IoExtFscProVlv_Proc (10ms task)     : to evaluate diagnosis result
 *
 * \ingroup grp_Proc_Init
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_IniEnd.c
 **********************************************************************************************************************
 */
void rba_IoExtFscProVlv_ProcIniEnd(void)
{
    rba_IoExtFscSrv_MethodId_ten    idxSpiMethInit_en;  /* Signal specific index of SPI method for DRAM init */
    uint16                          xBaseDRamAddr_u16;  /* Signal specific DRAM base address                 */
    uint8                           idxSig_u8;          /* Signal index                                      */
    Std_ReturnType                  retValue_u8 = E_OK; /* Return value                                      */

    /* Check if config set has already been selected */
    if (rba_IoExtFscProVlv_xInitStatus_en == RBA_IOEXTFSCPROVLV_STATE_INIT_DONE)
    {
        /* Init DRAM for all signals */
        for (idxSig_u8 = 0; idxSig_u8 < rba_IoExtFscProVlv_numSig_u8; idxSig_u8++)
        {
            /* Get the SPI method which is assigned to initialize this particular DRAM instance */
            idxSpiMethInit_en = rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].idxSpiMethInit_en;
            /* Get the base address of this DRAM instance */
            xBaseDRamAddr_u16 = rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].xDRamBaseAddr_u16;

            if (E_OK == retValue_u8)
            {
                /* Request transmission of initialization values to DRAM */
                retValue_u8 = rba_IoExtFscSrv_ActvMethod(idxSpiMethInit_en, xBaseDRamAddr_u16, NULL_PTR);
                if (E_OK != retValue_u8)
                {
                    /* Request denied => store error */
                    rba_IoExtFscProVlv_SetCommonError(idxSig_u8, RBA_IOEXTFSCPROVLV_POS_CE_SPIINIT);
#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
                    (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                                           RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                                           RBA_IOEXTFSCPROVLV_SERVICE_ID_PROCINIEND,
                                           RBA_IOEXTFSCPROVLV_DET_ID_SPIINIT);
#endif
                }
            }
        }

        if (E_OK == retValue_u8)
        {
            /* DRAM is initialized -> set state */
            rba_IoExtFscProVlv_xInitStatus_en = RBA_IOEXTFSCPROVLV_STATE_READY;
        }
    }
    else
    {
        /* Sequence error => set error bit field */
        rba_IoExtFscProVlv_SetInternalError(RBA_IOEXTFSCPROVLV_ERRFIELD_INI_TIMING);
#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                               RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                               RBA_IOEXTFSCPROVLV_SERVICE_ID_PROCINIEND,
                               RBA_IOEXTFSCPROVLV_DET_ID_INI_TIMING);
#endif
    }
}

/*!
 **********************************************************************************************************************
 * \brief rba_ioExtFscProVlv Diagnosis process: evaluate diagnosis results and get measurement values
 *
 *        The following order is mandatory:
 *        1 ) rba_IoExtFscProVlv_Init                 : select post build config set
 *        2 ) rba_IoExtFscProVlv_Init* methods        : to init the DRAM buffer
 *        3 ) rba_IoExtFscProVlv_ProcIniEnd           : upload DRAM init values
 *        4a) rba_IoExtFscProVlv_Get* /               : to get runtime values
 *            rba_IoExtFscProVlv_Set*                 : to set runtime values
 *        4b) rba_IoExtFscProVlv_Proc (10ms task)     : evaluate diagnosis result
 *
 * \ingroup grp_Proc_Cycl
 *
 * \note  For required scheduling order, see rba_IoExtFscSrv_IniEnd.c
 **********************************************************************************************************************
 */
void rba_IoExtFscProVlv_Proc(void)
{
    static uint8 idxSig_u8;

    /* Make sure we are initialized */
    if(rba_IoExtFscProVlv_xInitStatus_en == RBA_IOEXTFSCPROVLV_STATE_READY)
    {
        /* Update measurement data */
        /* Reading of status register will be triggered after the successful transmission of the measurement data */
        for (idxSig_u8 = 0; idxSig_u8 < rba_IoExtFscProVlv_numSig_u8; idxSig_u8++)
        {
            rba_IoExtFscProVlv_GetMeasmt(idxSig_u8);
        }
    }
    else
    {
        /* Set error bit field */
        rba_IoExtFscProVlv_SetInternalError (RBA_IOEXTFSCPROVLV_ERRFIELD_SYNC_TASK_TOO_EARLY);
#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                                   RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                                   RBA_IOEXTFSCPROVLV_SERVICE_ID_PROC,
                                   RBA_IOEXTFSCPROVLV_DET_ID_SYNC_TASK_TOO_EARLY);
#endif
    }
}

#define RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

#endif /* RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE */
