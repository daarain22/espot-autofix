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

#include "lsm.h"

#ifndef RBA_IOEXTCJ135_ADAPT_OFF

#include "rba_IoExtCj135.h"
#include "rba_IoExtCj135_Prv.h"

#if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0)

#include "Std_Types.h"
#if (!defined(STD_TYPES_AR_RELEASE_MAJOR_VERSION) ||                                          \
             (STD_TYPES_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(STD_TYPES_AR_RELEASE_MINOR_VERSION) ||                                          \
             (STD_TYPES_AR_RELEASE_MINOR_VERSION != RBA_IOSIGIFADAPT_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

#define  RBA_IOSIGIFADAPT_START_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

/**
 **********************************************************************************************************************
 * rba_IoExtCj135_Set_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_Set.
 *
 **********************************************************************************************************************
 */
FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Set_Legacy( const uint32 regIdx_u32
                                                            ,const uint16 bitMsk_cu16
                                                            ,const uint16 val_cu16
                                                            ,const uint32 numChip_u32
                                                            ,const uint8  idxSpiCha_cu8
                                                           )
{
    uint32 retVal_u32 = 0;
    Std_ReturnType valUnused_uo = E_OK;

    switch(regIdx_u32)
    {
        case (uint32) RBA_IOEXTCJ135_CH_CONFDSP_E:
        case (uint32) RBA_IOEXTCJ135_CH_IPOFF_E:
        case (uint32) RBA_IOEXTCJ135_CH_MODE_E:
        case (uint32) RBA_IOEXTCJ135_CH_REFPAT_E:
        case (uint32) RBA_IOEXTCJ135_CH_STEERPAT_E:
        case (uint32) RBA_IOEXTCJ135_CH_TRIM_E:
        case (uint32) RBA_IOEXTCJ135_CH_UNSET_E:
        case (uint32) RBA_IOEXTCJ135_CH_UNB0_E:
        case (uint32) RBA_IOEXTCJ135_CH_UNB1_E:
        case (uint32) RBA_IOEXTCJ135_CH_UNB2_E:
        case (uint32) RBA_IOEXTCJ135_CH_UP0LN_E:
        case (uint32) RBA_IOEXTCJ135_CH_UP0RCH_E:
        case (uint32) RBA_IOEXTCJ135_CH_UPB0_E:
        case (uint32) RBA_IOEXTCJ135_CH_UPB1_E:
        case (uint32) RBA_IOEXTCJ135_CH_UPB2_E:
        case (uint32) RBA_IOEXTCJ135_REG_VIRTUAL1_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_MODE_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_TAKEDATA_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_OFF_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_LP_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_LN_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_REF_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_OPT_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_URIA_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_MK_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_FUSKS_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_FU0HYS_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_RESDSP_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_RESUP_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_RESUN_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_A1UP_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_A1UN_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_EN_SP_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_TRIMSQR_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_TRIMSQ_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_DSPDIAGDIS_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_IPSM_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_PATTERN_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_N3MEASACTV_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_V1BIT1_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_V1BIT2_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_V1BIT3_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_V1BIT4_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_V1BIT5_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_SWTONRCODMEASOFF_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_V1BF2_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_V1BF3_E:
        case (uint32) RBA_IOEXTCJ135_REGPART_V1BF4_E:
        {
           valUnused_uo = rba_IoExtCj135_Set( &retVal_u32
                                             ,bitMsk_cu16
                                             ,val_cu16
                                             ,idxSpiCha_cu8
                                             ,(uint8)regIdx_u32
                                             ,(uint8)numChip_u32
                                            );
        }
        break;
        default:
        {
        }
        break;
    }

    /* the valUnused_uo is ignored since there is not representative value in the MX17 software */
    (void)valUnused_uo; /* Avoid unused variable compiler warning */

    return (retVal_u32);
}


/**
 **********************************************************************************************************************
 * rba_IoExtCj135_Get_RegVal_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_Get_RegVal.
 *
 **********************************************************************************************************************
 */
FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Get_RegVal_Legacy( const uint32 regIdx_u32
                                                                   ,CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                   ,const uint32 numChip_u32
                                                                   ,const uint16 bitMsk_cu16
                                                                   ,const uint8  bitpos_u8
                                                                  )
{
    uint32 retVal_u32           = 0;
    Std_ReturnType valUnused_uo = E_OK;

    switch(regIdx_u32)
    {
        case (uint32) RBA_IOEXTCJ135_CH_CONFDSP_E:
        case (uint32) RBA_IOEXTCJ135_CH_IPOFF_E:
        case (uint32) RBA_IOEXTCJ135_CH_MODE_E:
        case (uint32) RBA_IOEXTCJ135_CH_REFPAT_E:
        case (uint32) RBA_IOEXTCJ135_CH_STEERPAT_E:
        case (uint32) RBA_IOEXTCJ135_CH_TRIM_E:
        case (uint32) RBA_IOEXTCJ135_CH_UNSET_E:
        case (uint32) RBA_IOEXTCJ135_CH_UNB0_E:
        case (uint32) RBA_IOEXTCJ135_CH_UNB1_E:
        case (uint32) RBA_IOEXTCJ135_CH_UNB2_E:
        case (uint32) RBA_IOEXTCJ135_CH_UP0LN_E:
        case (uint32) RBA_IOEXTCJ135_CH_UP0RCH_E:
        case (uint32) RBA_IOEXTCJ135_CH_UPB0_E:
        case (uint32) RBA_IOEXTCJ135_CH_UPB1_E:
        case (uint32) RBA_IOEXTCJ135_CH_UPB2_E:
        case (uint32) RBA_IOEXTCJ135_REG_ACTMODE_E:
        case (uint32) RBA_IOEXTCJ135_REG_VIRTUAL1_E:
        {
            valUnused_uo = rba_IoExtCj135_Get_RegVal( &retVal_u32
                                                     ,addr_cpu16
                                                     ,bitMsk_cu16
                                                     ,(uint16)bitpos_u8
                                                     ,(uint8)regIdx_u32
                                                     ,(uint8)numChip_u32
                                                    );
        }
        break;
        default:
        {
        }
        break;
    }

    /* the valUnused_uo is ignored since there is not representative value in the MX17 software */
    (void)valUnused_uo; /* Avoid unused variable compiler warning */

    return (retVal_u32);
}


/**
 **********************************************************************************************************************
 * rba_IoExtCj135_Get_RamMeas_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_Get_RamMeas.
 *
 **********************************************************************************************************************
 */
FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_Get_RamMeas_Legacy( const uint32 ramIdx_u32
                                                                    ,CONSTP2VAR(uint16, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA) addr_cpu16
                                                                    ,const uint32 numChip_u32
                                                                   )
{
    uint32 retVal_u32             = 0;
    Std_ReturnType valUnused_uo = E_OK;

    switch(ramIdx_u32)
    {
        case (uint32) RBA_IOEXTCJ135_MEAS_TIME_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_PHI_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_IP_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_IPOK_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UN0_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_URIE_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UGI_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UGA_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UG0_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_URIA_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UAPE_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UIPE_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UOFFIPE1_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UOFFIPE2_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UP_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UOFFVCCI1_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UOFFVCCI2_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UCAL_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UGUI_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UGUA_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UP0_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UG0A_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UG0I_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UG0IEI_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UG0IAI_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UG0E_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UOFFGND1_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UREF1_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UOFFGND2_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UREF21_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UREF22_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UOFFGND3_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UREF3_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UOFFVCC1_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UOFFVCC2_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UOFFVCC3_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UOFFMES_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UGK_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UGKAV_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UIPCAL_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UIPCALAV_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_MODE_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_STWRD1_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_STWRD2_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_STWRD3_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_NUMFAILPOS_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UI21_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UA2_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UA31_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UA32_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UA33_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UI22_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UI23_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UI24_E:
        case (uint32) RBA_IOEXTCJ135_MEAS_UI4_E:
        {
            valUnused_uo = rba_IoExtCj135_Get_RamMeas( &retVal_u32
                                                      ,addr_cpu16
                                                      /* MR12 RULE 10.5 VIOLATION: cast to enum value is a confirmed operation here since the interface expects a enum type */
                                                      ,(rba_IoExtCj135_MeasVal_ten)ramIdx_u32
                                                      ,(uint8)numChip_u32
                                                     );
        }
        break;
        default:
        {
        }
        break;
    }

    /* the valUnused_uo is ignored since there is not representative value in the MX17 software */
    (void)valUnused_uo; /* Avoid unused variable compiler warning */

    return (retVal_u32);
}


/**
 **********************************************************************************************************************
 * rba_IoExtCj135_SetHtrDty_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_SetHtrDty.
 *
 **********************************************************************************************************************
 */
FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_SetHtrDty_Legacy( const uint16 val_cu16
                                                                  ,const uint32 numChip_u32
                                                                 )
{
    Std_ReturnType valUnused_uo = E_OK;

    valUnused_uo = rba_IoExtCj135_SetHtrDty( val_cu16
                                            ,(uint8)numChip_u32
                                           );

    /* the valUnused_uo is ignored since there is not representative value in the MX17 software */
    (void)valUnused_uo; /* Avoid unused variable compiler warning */

    return (0);
}


/**
 **********************************************************************************************************************
 * rba_IoExtCj135_SetHtrPer_Legacy
 *
 * This is a dummy Legacy interface to get software compatibillity to old versions of MX17 Software only
 *
 **********************************************************************************************************************
 */
FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_SetHtrPer_Legacy( const uint16 val_cu16
                                                                  ,const uint32 numChip_u32
                                                                 )
{
    (void)val_cu16;    /* Avoid unused variable compiler warning */
    (void)numChip_u32; /* Avoid unused variable compiler warning */

    return (0);
}


/**
 **********************************************************************************************************************
 * rba_IoExtCj135_GetErrStat_Info_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_GetErrStat_Info.
 *
 **********************************************************************************************************************
 */
FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetErrStat_Info_Legacy( CONSTP2VAR(uint8, AUTOMATIC, RBA_IOEXTCJ135_APPL_DATA)  addr_cpu8
                                                                        ,const uint32 numChip_u32
                                                                       )
{
    uint32 retVal_u32 = 0;
    Std_ReturnType valUnused_uo = E_OK;

    /* call get error status info function */
    valUnused_uo = rba_IoExtCj135_GetErrStat_Info( &retVal_u32
                                                  ,addr_cpu8
                                                  ,(uint8)numChip_u32
                                                 );

    /* the valUnused_uo is ignored since there is not representative value in the MX17 software */
    (void)valUnused_uo; /* Avoid unused variable compiler warning */

    return (retVal_u32);
}


/**
 **********************************************************************************************************************
 * rba_IoExtCj135_GetRev_Legacy
 *
 * This is Legacy interface to call rba_IoExtCj135_GetRev.
 *
 **********************************************************************************************************************
 */
FUNC(uint32, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_GetRev_Legacy(const uint32 numChip_u32)
{
    uint32 retVal_u32 = 0;
    Std_ReturnType valUnused_uo = E_OK;

    /* call get rev function */
    valUnused_uo = rba_IoExtCj135_GetRev(&retVal_u32, (uint8)numChip_u32);

    /* the valUnused_uo is ignored since there is not representative value in the MX17 software */
    (void)valUnused_uo; /* Avoid unused variable compiler warning */

    return (retVal_u32);
}


#define  RBA_IOSIGIFADAPT_STOP_SEC_CODE
#include RBA_IOSIGIFADAPT_MEMMAP_H

/* #endif #if (RBA_IOEXTCJ135_MAX_NUM_DEV > 0) */
#endif

/* #endif #ifndef (RBA_IOEXTCJ135_ADAPT_OFF) */
#endif
