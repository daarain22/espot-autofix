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
 *************************************************************************
</RBHead>*/

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */
#include "rba_IoExtFscQcv.h"
#if (!defined(RBA_IOEXTFSCQCV_AR_RELEASE_MAJOR_VERSION) || (RBA_IOEXTFSCQCV_AR_RELEASE_MAJOR_VERSION != 4))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOEXTFSCQCV_AR_RELEASE_MINOR_VERSION) || (RBA_IOEXTFSCQCV_AR_RELEASE_MINOR_VERSION != 0))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

#if((defined RBA_IOEXTFSCQCV_DEF_MAXNOFSIG) && (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 0))

/* Uncomment RBA_IOEXTFSCQCV_DEBUG for additional debugging information in RAM */
#define RBA_IOEXTFSCQCV_DEBUG 1

/* central check, that not more than 2 QCV configured */
#if (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 2)
    #error "only 2 QCV supported!"
#endif

/*
 ***************************************************************************************************
 * local type definitions
 ***************************************************************************************************
 */
/* Fault counters */
typedef struct
{
    uint32 PD;
    uint32 AD;
    uint32 BoostGrad;
    uint32 SCGndBank;
    uint32 SCGndHS;
    uint32 SCGndLS;
    uint32 SCBatBank;
    uint32 SCBatHS;
    uint32 SCBatLS;
    uint32 SCHSLS;
    uint32 OL;
    uint32 OK;
} rba_IoExtFscQcv_ctQcvFault_tst;

/* SPI error counters */
typedef struct
{
    uint32 ctRetry_u32;
    uint32 ctStatusReg_u32;
    uint32 ctStatusRegDenied_u32;
    uint32 ctStatusRegCbk_u32;
    uint32 ctStatusRegCbkError_u32;
    uint32 ctDiagData_u32;
    uint32 ctDiagDataDenied_u32;
    uint32 ctDiagDataCbk_u32;
    uint32 ctDiagDataCbkError_u32;
    uint32 ctReset_u32;
    uint32 ctResetDenied_u32;
    uint32 ctResetCbk_u32;
    uint32 ctResetCbkError_u32;
} rba_IoExtFscQcv_ctQcvSPI_tst;

/*
 ***************************************************************************************************
 * Local Macros
 ***************************************************************************************************
 */
/* Bit masks for status register */
#define RBA_IOEXTFSCQCV_STREG_PDTSTDOK      0x0001u  /* Pre diagnosis tested and OK */
#define RBA_IOEXTFSCQCV_STREG_ACTUATED      0x0002u  /* Actuation completed         */
#define RBA_IOEXTFSCQCV_STREG_FAULT         0x0004u  /* Fault detected              */
#define RBA_IOEXTFSCQCV_STREG_CURRISEMAX    0x0008u  /* Actuation aborted, State signal to late */

/* Bit masks for diagnostic status */
/* Tested flags for a successful pre-diagnosis */
/* SCGND tested OK */
/* SCBAT tested OK */
/* OL    tested OK */
#define RBA_IOEXTFSCQCV_ST_TSTDOKPD        ((uint32) RBA_IOSIGFSC_DIAG_TSTD_PREDIAG    | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_SCGNDHS    | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_SCGNDLS    | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_SCBATHS    | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_SCBATLS    | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_OL)

/* Tested flags for completed actuation */
/* Auto diagnosis OK        => RBA_IOSIGFSC_ST_TSTDAUTODIAG tested  */
/* Auto diagnosis HS Vds OK => RBA_IOSIGFSC_ST_TSTDSCGNDHS tested   */
/* Auto diagnosis LS Vds OK => RBA_IOSIGFSC_ST_TSTDSCBATLS tested   */
/* Current gradient OK      => RBA_IOSIGFSC_ST_TSTDSCHSLS tested    */
/*                          => RBA_IOSIGFSC_ST_TSTDBOOSTGRAD tested */
#define RBA_IOEXTFSCQCV_ST_TSTOKACTUATION  ((uint32) RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG  | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_SCGNDHS   | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_SCBATLS   | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_SCHSLS    | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_BOOSTGRAD)

/* Tested flags for successful short-over-load test */
#define RBA_IOEXTFSCQCV_ST_TSTDOKSCHSLS    ((uint32) RBA_IOSIGFSC_DIAG_TSTD_SCGNDHS   | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_SCGNDLS   | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_SCBATHS   | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_SCBATLS   | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_SCHSLS    | \
                                            (uint32) RBA_IOSIGFSC_DIAG_TSTD_OL)

/* Macros for diagnostic status word */
/*--------------------------------------------------------------------------------------*/
/* | 15 | 14 | 13  | 12 | 11 | 10 |  9 |  8 ||  7 |  6 |  5 |  4 |  3 |  2 |  1 |  0 |  */
/*                                            \________________/  \__/                  */
/*                                             |                   |                    */
/*                                             Test-ID             PD                   */
/*--------------------------------------------------------------------------------------*/
#define RBA_IOEXTFSCQCV_MSK_PREDIAG         ((uint32)0x0008)  /* Mask for pre-diagnosis fault     */
#define RBA_IOEXTFSCQCV_POS_PREDIAG         ((uint8)3)        /* Bit position of pre-diagnosis    */

#define RBA_IOEXTFSCQCV_MSK_TESTID          ((uint32)0x00F0)  /* Mask for test-ID                 */
#define RBA_IOEXTFSCQCV_POS_TESTID          ((uint8)4)        /* Bit position of test-ID          */

/* Test-IDs */
#define RBA_IOEXTFSCQCV_TESTID_AUTODIAG     ((uint8)1)       /* Auto diagnosis                    */
#define RBA_IOEXTFSCQCV_TESTID_BOOSTGRAD    ((uint8)2)       /* Boost gradient too steep          */
#define RBA_IOEXTFSCQCV_TESTID_SCGND        ((uint8)4)       /* Test for short circuit to ground  */
#define RBA_IOEXTFSCQCV_TESTID_SCBAT        ((uint8)5)       /* Test for short circuit to battery */
#define RBA_IOEXTFSCQCV_TESTID_SCHSLS       ((uint8)6)       /* Test for short circuit over load  */
#define RBA_IOEXTFSCQCV_TESTID_OL           ((uint8)7)       /* Test for open load                */

/* Value of index if released for next signal */
#define RBA_IOEXTFSCQCV_IDX_SIGRLS          0xFFu

#ifdef RBA_IOEXTFSCQCV_DEBUG
    /* Take timing values from RAM if DEBUG is enabled */
    #define RBA_IOEXTFSCQCV_TI_UPDPEROK             rba_IoExtFscQcv_tiQcvUpdPerOK_u16
    #define RBA_IOEXTFSCQCV_TI_UPDPERFLT            rba_IoExtFscQcv_tiQcvUpdPerFlt_u16
    /* Enable counters for diagnostic faults and SPI errors */
    /* MISRA RULE 19.7,19.10 VIOLATION: macro can handle fault dynamically, macro is a struct access, brakets not possible */
    #define RBA_IOEXTFSCQCV_CT_FAULT(idx, fault)    (rba_IoExtFscQcv_ctQcvFault_ast[idx].fault++)
    /* MISRA RULE 19.7,19.10 VIOLATION: macro can handle fault dynamically, macro is a struct access, brakets not possible */
    #define RBA_IOEXTFSCQCV_CT_SPI(x)               (rba_IoExtFscQcv_ctQcvSPI_st.x++)
#else // RBA_IOEXTFSCQCV_DEBUG
    /* Use constant timing values */
    #define RBA_IOEXTFSCQCV_TI_UPDPEROK             (RBA_IOEXTFSCQCV_DIAG_UPDPEROK)
    #define RBA_IOEXTFSCQCV_TI_UPDPERFLT            (RBA_IOEXTFSCQCV_DIAG_UPDPERFLT)
    /* Disable counters */
    #define RBA_IOEXTFSCQCV_CT_FAULT(idx,fault)
    #define RBA_IOEXTFSCQCV_CT_SPI(x)
#endif

/*
 ***************************************************************************************************
 * Static Function Prototypes
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CODE_FAST
#include "rba_IoExtFscQcv_MemMap.h"
    static boolean rba_IoExtFscQcv_UpdateDiagnosis (uint8 idxSig_u8);
    static void rba_IoExtFscQcv_ReadStatusReg(void);
    static void rba_IoExtFscQcv_ReadStatusReg_cbk(void);
    static void rba_IoExtFscQcv_ReadDiagData(void);
    static void rba_IoExtFscQcv_ReadDiagData_cbk(void);
    static void rba_IoExtFscQcv_ResetDiagData(void);
    static void rba_IoExtFscQcv_ResetDiagData_cbk(void);
    static void rba_IoExtFscQcv_SetFlag(uint8 idxSig_u8, uint32 stFlags_u32);
    static void rba_IoExtFscQcv_ClrSetDiaFlags(uint32 stDiagTstClr_u32, uint32 stDiagTst_u32, uint8 idxSig_u8);
    static uint32 rba_IoExtFscQcv_CalcStRegFlags(uint16 xStatusReg_u16);
#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE_FAST
#include "rba_IoExtFscQcv_MemMap.h"

/*
 ***************************************************************************************************
 * Static Variables
 ***************************************************************************************************
 */
#ifdef RBA_IOEXTFSCQCV_DEBUG
    #define  RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "rba_IoExtFscQcv_MemMap.h"
        static rba_IoExtFscQcv_ctQcvFault_tst rba_IoExtFscQcv_ctQcvFault_ast[RBA_IOEXTFSCQCV_DEF_MAXNOFSIG];
        static rba_IoExtFscQcv_ctQcvSPI_tst rba_IoExtFscQcv_ctQcvSPI_st;
    #define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "rba_IoExtFscQcv_MemMap.h"

    #define  RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_16
    #include "rba_IoExtFscQcv_MemMap.h"
        /* Update period */
        static uint16 rba_IoExtFscQcv_tiQcvUpdPerOK_u16 = RBA_IOEXTFSCQCV_DIAG_UPDPEROK;
        static uint16 rba_IoExtFscQcv_tiQcvUpdPerFlt_u16 = RBA_IOEXTFSCQCV_DIAG_UPDPERFLT;
    #define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_16
    #include "rba_IoExtFscQcv_MemMap.h"

    #define  RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_16
    #include "rba_IoExtFscQcv_MemMap.h"
        /* Content of status register */
        static uint16 rba_IoExtFscQcv_xQcvStatReg_au16[RBA_IOEXTFSCQCV_DEF_MAXNOFSIG];
    #define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_16
    #include "rba_IoExtFscQcv_MemMap.h"

#endif

#define  RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"
    /* Pointer to next SPI request in case of failed SPI request/transmission */
    static void (*rba_IoExtFscQcv_SPIRequest_pfct)(void);
#define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"

#define  RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_16
#include "rba_IoExtFscQcv_MemMap.h"
    static uint16 rba_IoExtFscQcv_tiQcvUpdatePeriod_u16 = RBA_IOEXTFSCQCV_DIAG_UPDPEROK;
#define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_16
#include "rba_IoExtFscQcv_MemMap.h"

#define  RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscQcv_MemMap.h"
    /* Counter and period for update period */
    static uint16 rba_IoExtFscQcv_ctQcvPer_u16;
#define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_16
#include "rba_IoExtFscQcv_MemMap.h"

#define  RBA_IOEXTFSCQCV_START_SEC_VAR_INIT_8
#include "rba_IoExtFscQcv_MemMap.h"
    /* Current signal */
    static uint8 rba_IoExtFscQcv_idxQcv_u8 = RBA_IOEXTFSCQCV_IDX_SIGRLS;
#define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_INIT_8
#include "rba_IoExtFscQcv_MemMap.h"

/*
 ***************************************************************************************************
 * Global variables
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"
    /* common status word */
    rba_IoExtFscQcv_status_tst rba_IoExtFscQcv_status_ast[RBA_IOEXTFSCQCV_DEF_MAXNOFSIG];
    /* Diagnostic tested- and fault-flags */
    uint32 rba_IoExtFscQcv_stQcvDiagTst_au32[RBA_IOEXTFSCQCV_DEF_MAXNOFSIG];
    /* Clear request for tested- and fault-flags */
    boolean rba_IoExtFscQcv_stQcvClrFlags_ab[RBA_IOEXTFSCQCV_DEF_MAXNOFSIG];
#define  RBA_IOEXTFSCQCV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscQcv_MemMap.h"

#define  RBA_IOEXTFSCQCV_START_SEC_PBS_CLEARED_32
#include "rba_IoExtFscQcv_MemMap.h"
    /* const pointer to current postbuild dataset */
    const rba_IoExtFscQcv_Pb_tst * rba_IoExtFscQcv_Pb_pcst;
#define  RBA_IOEXTFSCQCV_STOP_SEC_PBS_CLEARED_32
#include "rba_IoExtFscQcv_MemMap.h"

/*
 **********************************************************************************************************************
 * \brief   rba_IoExtFscQcv_Init 
 *          Setup postbuild selectable pointer setup pointer to selected post build variant
 *
 * \param   PBidx_pcen index used to access rba_IoExtFscQcv_Pb_cast[]
 * \return  void
 **********************************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
void rba_IoExtFscQcv_Init (const rba_IoExtFscQcv_ConfigType * PBidx_pcen)
{
    uint8 idxSig_u8;

    /* check if the index is valid */
    if ((NULL_PTR != PBidx_pcen) &&
        (*PBidx_pcen < rba_IoExtFscQcv_ConfigSet_nrPbCfg_en) &&
        (NULL_PTR == rba_IoExtFscQcv_Pb_pcst))
    {
        /* store the post build pointer */
        rba_IoExtFscQcv_Pb_pcst = &rba_IoExtFscQcv_Pb_cast[*PBidx_pcen];

        /* initialize the buffer for all signals in current PBset */
        for (idxSig_u8 = 0; idxSig_u8 < rba_IoExtFscQcv_Pb_pcst->nofSignals_cu16; idxSig_u8++)
        {
            /* copy the init buffer from Flash to RAM */
            if (E_OK == rba_IoExtFscQcv_Pb_pcst->convertCopy_pfct(RBA_IOEXTFSCQCV_CONVMODE_INITSPIBUF_SPIINITHEX,
                                                                   &rba_IoExtFscQcv_InitSpiBufHex_caun[*PBidx_pcen],
                                                                   &rba_IoExtFscQcv_SpiInitHex_aun[idxSig_u8]))
            {
                /* store the init passed status */
                rba_IoExtFscQcv_status_ast[idxSig_u8].statusFlags_u32 |= (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT));
            }
            else
            {
                /* store errors */
                rba_IoExtFscQcv_SetCommonError(idxSig_u8, RBA_IOEXTFSCQCV_POS_CE_INIT);
            }
        }
    }
    else
    {
        /* store errors */
        rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_INIT);
    }
}
#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"

/*
 **********************************************************************************************************************
 * \brief   rba_IoExtFscQcv_MoInitCheck
 *          check if given pointer is currently active post build set
 *
 * \param   PBidx_pcen index used to access rba_IoExtFscQcv_Pb_cast[]
 * \return  Std_ReturnType E_OK or E_NOT_OK
 **********************************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
Std_ReturnType rba_IoExtFscQcv_MoInitCheck (const rba_IoExtFscQcv_ConfigType * PBidx_pcen)
{
    Std_ReturnType returnVal_u8 = E_NOT_OK;

    /* Parameter is NULL_PTR ||
    *  Index is higher than the number of PB sets (to avoid illegal access) ||
    *  Post-build config set identified by the input pointer is not identical to the active config set */    
    if ((NULL_PTR == PBidx_pcen) ||
        (*PBidx_pcen >= rba_IoExtFscQcv_ConfigSet_nrPbCfg_en) ||
        (rba_IoExtFscQcv_Pb_pcst != &rba_IoExtFscQcv_Pb_cast[*PBidx_pcen]))
    {
        /* store errors */
        rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_MOINIT);
        /* returnVal_u8 is already E_NOT_OK, but still... */
        returnVal_u8 = E_NOT_OK;
    }
    else
    {
        /* Post-build config set identified by the input pointer is identical to the active config set */
        returnVal_u8 = E_OK;
    }

    return returnVal_u8;
}
#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"


/*
 **********************************************************************************************************************
 * \brief   rba_IoExtFscQcv_Proc_IniEnd
 *          initialize the eMGS RAM
 *          initialize function structures
 *
 * \param   void
 * \return  void
 **********************************************************************************************************************
 */
#define  RBA_IOEXTFSCQCV_START_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"
void rba_IoExtFscQcv_ProcIniEnd (void)
{
    /* prevent this if the init is not called due to not used PBSet, the PB-pointer would be 0NULL_PTR in this case */
    /* request transmission of the RAM content if there is a signal */
    if (((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT))) != 0u) &&
        (rba_IoExtFscQcv_Pb_pcst->nofSignals_cu16 > 0u))
    {
        /* lock the init methodes */
        rba_IoExtFscQcv_status_ast[0].statusFlags_u32 |= (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND));

        /* start transmission */
        if (E_OK != rba_IoExtFscSrv_ActvMethod (RBA_IOEXTFSCSRV_METHODID_QCV0_SPIINITHEX,
                                                rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[0].adrBase_u16,
                                                NULL_PTR))
        {
            rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_SPIINIT);
        }


    }
    #if (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 1)
    if (((rba_IoExtFscQcv_status_ast[1].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT))) != 0u) &&
        (rba_IoExtFscQcv_Pb_pcst->nofSignals_cu16 > 1u))
    {
        /* lock the init methodes */
        rba_IoExtFscQcv_status_ast[1].statusFlags_u32 |= (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND));

        /* start transmission */
        if (E_OK != rba_IoExtFscSrv_ActvMethod (RBA_IOEXTFSCSRV_METHODID_QCV1_SPIINITHEX,
                                                rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[1].adrBase_u16,
                                                NULL_PTR))
        {
            rba_IoExtFscQcv_SetCommonError(1, RBA_IOEXTFSCQCV_POS_CE_SPIINIT);
        }
    }
    #endif

    /* enable the communication methodes */
    /* MR12 RULE 13.5 VIOLATION: no side effects, following function dont need to be called */
    if ((E_OK != rba_IoExtFscQcv_GetVarFuncInit())  ||
        (E_OK != rba_IoExtFscQcv_SetVarFuncInit())  ||
        (E_OK != rba_IoExtFscQcv_GetDSetFuncInit()) ||
        (E_OK != rba_IoExtFscQcv_SetDSetFuncInit()))
    {
        rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_INIT);
    }
}
#define  RBA_IOEXTFSCQCV_STOP_SEC_CODE
#include "rba_IoExtFscQcv_MemMap.h"


/*
 **********************************************************************************************************************
 * \brief   rba_IoExtFscQcv_Proc
 *
 * \param   void
 * \return  void
 **********************************************************************************************************************
 */
#define RBA_IOEXTFSCQCV_START_SEC_CODE_FAST
#include "rba_IoExtFscQcv_MemMap.h"
void rba_IoExtFscQcv_Proc (void)
{
    static uint8 idxSig_u8 = 0;

    #ifdef RBA_IOEXTFSCQCV_DEBUG
    static uint8 cntSpiRead_u8 = 0;

    /* check if there is any QCV in current config set */
    /* MR12 RULE 13.5 VIOLATION: no side effects, function call shall only be done when previous conditions are met */
    if (((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT))) != 0uL) &&
        ((rba_IoExtFscQcv_status_ast[0].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND))) != 0uL) &&
        (rba_IoExtFscQcv_Pb_pcst->nofSignals_cu16 > 0u) &&
        (cntSpiRead_u8 == 0) &&
        (E_OK != rba_IoExtFscSrv_ActvMethod (RBA_IOEXTFSCSRV_METHODID_QCV0_SPIRDRAM,
                                             rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[0].adrBase_u16,
                                             NULL_PTR)))
    {
        rba_IoExtFscQcv_SetCommonError(0, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
    }


    #if (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 1)
    /* check if there is a second QCV */
    /* MR12 RULE 13.5 VIOLATION: no side effects, function call shall only be done when previous conditions are met */
    if (((rba_IoExtFscQcv_status_ast[1].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT))) != 0uL) &&
        ((rba_IoExtFscQcv_status_ast[1].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND))) != 0uL) &&
        (rba_IoExtFscQcv_Pb_pcst->nofSignals_cu16 > 1u) &&
        (cntSpiRead_u8 == 0u) &&
        (E_OK != rba_IoExtFscSrv_ActvMethod (RBA_IOEXTFSCSRV_METHODID_QCV1_SPIRDRAM,
                                             rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[1].adrBase_u16,
                                             NULL_PTR)))
    {
        rba_IoExtFscQcv_SetCommonError(1, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
    }
    #endif

    cntSpiRead_u8++;
    if (cntSpiRead_u8 > 100)
    {
        cntSpiRead_u8 = 0;
    }

    #endif

    /* Update diagnostic information of current signal */
    /* MR12 RULE 13.5 VIOLATION: no side effects, function call shall only be done when previous conditions are met */
    if (((rba_IoExtFscQcv_status_ast[idxSig_u8].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIT))) != 0uL) &&
        ((rba_IoExtFscQcv_status_ast[idxSig_u8].statusFlags_u32 & (1uL << ((uint8) RBA_IOEXTFSCQCV_POS_S_INIEND))) != 0uL) &&
        (rba_IoExtFscQcv_UpdateDiagnosis(idxSig_u8)))
    {
        /* Request accepted => proceed with next signal */
        idxSig_u8++;
        if (idxSig_u8 >= rba_IoExtFscQcv_Pb_pcst->nofSignals_cu16)
        {
            idxSig_u8 = 0;
        }
    }
}


/*
 **********************************************************************************************************************
 * rba_IoExtFscQcv_UpdateDiagnosis
 *
 * Start a job to read and update the diagnostic information
 *
 * \param   idxSig_u8 signal index
 *
 * \return  boolean
 * \retval  TRUE: SPI-sequence requested successfully
 **********************************************************************************************************************
 */
static boolean rba_IoExtFscQcv_UpdateDiagnosis (uint8 idxSig_u8)
{
    boolean stRes_b = FALSE;                                      /* Return value */
    void (*SPIRequest_fp)(void) = rba_IoExtFscQcv_SPIRequest_pfct;    /* Pointer to pending SPI request */

    /* Check for update period */
    rba_IoExtFscQcv_ctQcvPer_u16++;
    if (rba_IoExtFscQcv_ctQcvPer_u16 >= rba_IoExtFscQcv_tiQcvUpdatePeriod_u16)
    {
        rba_IoExtFscQcv_ctQcvPer_u16 = 0;

        /* Check if an SPI request is pending */
        if (SPIRequest_fp != NULL_PTR)
        {
            /* Reset pending request */
            rba_IoExtFscQcv_SPIRequest_pfct = NULL_PTR;
            /* Request SPI transmission again */
            SPIRequest_fp();
            RBA_IOEXTFSCQCV_CT_SPI(ctRetry_u32);
        }
        else
        {
            /* Check if next signal can be processed */
            if(rba_IoExtFscQcv_idxQcv_u8 == RBA_IOEXTFSCQCV_IDX_SIGRLS)
            {
                /* Save current signal number */
                rba_IoExtFscQcv_idxQcv_u8 = idxSig_u8;
                /* Read status register of current signal */
                rba_IoExtFscQcv_ReadStatusReg();
                stRes_b = TRUE;
            }
        }
    }

    return(stRes_b);
}

/*
 **********************************************************************************************************************
 * rba_IoExtFscQcv_ReadStatusReg
 *
 * Start a job to read the requested status register
 *
 * \param   void
 *
 * \return  void
 * \retval  none
 **********************************************************************************************************************
 */
static void rba_IoExtFscQcv_ReadStatusReg (void)
{
    uint8 idxSig_u8 = rba_IoExtFscQcv_idxQcv_u8;  /* Signal index */

    RBA_IOEXTFSCQCV_CT_SPI(ctStatusReg_u32);

    /* Request to read status register of current signal */
    if (E_OK != rba_IoExtFscSrv_ActvMethod ((rba_IoExtFscSrv_MethodId_ten)rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[idxSig_u8].methodIdRdStatus_en,
                                            rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[idxSig_u8].adrStatusReg_u16,
                                            &rba_IoExtFscQcv_ReadStatusReg_cbk))
    {
        /* Request not accepted => Try again */
        rba_IoExtFscQcv_SPIRequest_pfct = &rba_IoExtFscQcv_ReadStatusReg;
        /* Set SPI error flag */
        rba_IoExtFscQcv_SetFlag(idxSig_u8, (uint32) RBA_IOSIGFSC_DIAG_FLT_SPIREQ);
        RBA_IOEXTFSCQCV_CT_SPI(ctStatusRegDenied_u32);

        /* store status that FscSrv did not accept the order */
        rba_IoExtFscQcv_SetCommonError(idxSig_u8, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
    }
}


/*
 **********************************************************************************************************************
 * rba_IoExtFscQcv_ReadStatusReg_cbk
 *
 * SPI callback when status register has been read
 *
 * \param   void
 *
 * \return  void
 * \retval  none
 **********************************************************************************************************************
 */
static void rba_IoExtFscQcv_ReadStatusReg_cbk (void)
{
    uint32  stSig_u32;          /* Tested- and fault-bits of signal */
    uint16  xStatusReg_u16;     /* Content of status register */
    uint8   idxSig_u8;          /* Current signal */
    uint32  xError_u32;

    RBA_IOEXTFSCQCV_CT_SPI(ctStatusRegCbk_u32);

    /* Get current signal */
    idxSig_u8 = rba_IoExtFscQcv_idxQcv_u8;

    /* Check if SPI transmission was successful */
    if ((E_OK != rba_IoExtFscSrv_GetMethodError((rba_IoExtFscSrv_MethodId_ten)rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[idxSig_u8].methodIdRdStatus_en, &xError_u32)) ||
        (xError_u32 != 0u))
    {
        /* There was an SPI error => Try again */
        rba_IoExtFscQcv_SPIRequest_pfct = &rba_IoExtFscQcv_ReadStatusReg;
        /* Set SPI error flag */
        rba_IoExtFscQcv_SetFlag(idxSig_u8, (uint32) RBA_IOSIGFSC_DIAG_FLT_SPITX);
        RBA_IOEXTFSCQCV_CT_SPI (ctStatusRegCbkError_u32);

        /* store status that SPI communication was failing */
        rba_IoExtFscQcv_SetCommonError(idxSig_u8, RBA_IOEXTFSCQCV_POS_CE_SPITX);
    }
    else
    {
        /* Get status register value */
        xStatusReg_u16 = rba_IoExtFscQcv_SpiRdStatusReg_ast[idxSig_u8].data_u16;

        #ifdef RBA_IOEXTFSCQCV_DEBUG
        rba_IoExtFscQcv_xQcvStatReg_au16[idxSig_u8] = xStatusReg_u16;
        (void) rba_IoExtFscQcv_xQcvStatReg_au16;        /* only for MISRA */
        #endif

        /* check if there was a CURRISEMAX error */
        if ((xStatusReg_u16 & RBA_IOEXTFSCQCV_STREG_CURRISEMAX) != 0u)
        {
            /* store status that actuation was aborted due to too long state signal */
            rba_IoExtFscQcv_SetCommonError(idxSig_u8, RBA_IOEXTFSCQCV_POS_CE_CURRISEMAX);
        }

        if ((xStatusReg_u16 & RBA_IOEXTFSCQCV_STREG_FAULT) != 0u)
        {
            /* There was a test actuation => Read diagnostic data (results of test actuation) */
            rba_IoExtFscQcv_ReadDiagData();

            /* Set update period for fault case */
            rba_IoExtFscQcv_tiQcvUpdatePeriod_u16 = RBA_IOEXTFSCQCV_TI_UPDPERFLT;
        }
        else
        {
            /* No test actuation */

            /* Set tested- and fault-flags based on status register bits */
            stSig_u32 = rba_IoExtFscQcv_CalcStRegFlags(xStatusReg_u16 & 
                                                       (RBA_IOEXTFSCQCV_STREG_PDTSTDOK |
                                                        RBA_IOEXTFSCQCV_STREG_ACTUATED |
                                                        RBA_IOEXTFSCQCV_STREG_FAULT));

            /* Store flags */
            rba_IoExtFscQcv_SetFlag(idxSig_u8, stSig_u32);

            /* Test actuation has not been executed => next signal */
            rba_IoExtFscQcv_idxQcv_u8 = RBA_IOEXTFSCQCV_IDX_SIGRLS;

            /* Set update period for OK case */
            rba_IoExtFscQcv_tiQcvUpdatePeriod_u16 = RBA_IOEXTFSCQCV_TI_UPDPEROK;
        }
    }
}

/*
 **********************************************************************************************************************
 * rba_IoExtFscQcv_ReadDiagData
 *
 * Start a job to read the the diagnostic raw data
 *
 * \param   void
 *
 * \return  void
 * \retval  none
 **********************************************************************************************************************
 */
static void rba_IoExtFscQcv_ReadDiagData(void)
{
    uint8 idxSig_u8 = rba_IoExtFscQcv_idxQcv_u8; /* Signal index */

    RBA_IOEXTFSCQCV_CT_SPI(ctDiagData_u32);

    /* Request to read results of diagnostic test of current signal */
    if (E_OK != rba_IoExtFscSrv_ActvMethod ((rba_IoExtFscSrv_MethodId_ten)rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[idxSig_u8].methodIdRdDiag_en,
                                            (rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[idxSig_u8].adrBase_u16 +
                                             rba_IoExtFscQcv_Pb_pcst->constData_cpcast->adrDiagBegin_u16),
                                            &rba_IoExtFscQcv_ReadDiagData_cbk))
    {
        /* Request not accepted => Try again */
        rba_IoExtFscQcv_SPIRequest_pfct = &rba_IoExtFscQcv_ReadDiagData;
        /* Set SPI error flag */
        rba_IoExtFscQcv_SetFlag(idxSig_u8, (uint32) RBA_IOSIGFSC_DIAG_FLT_SPIREQ);
        RBA_IOEXTFSCQCV_CT_SPI(ctDiagDataDenied_u32);

        /* store status that FscSrv did not accept the order */
        rba_IoExtFscQcv_SetCommonError(idxSig_u8, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
    }
}

/*
 **********************************************************************************************************************
 * rba_IoExtFscQcv_ReadDiagData_cbk
 *
 * SPI callback when diagnostic data has been read
 *
 * \param   void
 *
 * \return  void
 * \retval  none
 **********************************************************************************************************************
 */
static void rba_IoExtFscQcv_ReadDiagData_cbk(void)
{
    uint32  stSig_u32;              /* Tested- and fault-flags of signal */
    uint32  stSigNew_u32;           /* New tested- and fault-flags of signal */
    uint32  stClrTOK_u32;           /* Tested-OK status to be cleared */
    uint16  stTestAct_u16;          /* Status word of test actuation */
    uint8   numTestID_u8;           /* Test-ID */
    uint8   idxSig_u8;              /* Current signal */
    uint32  xError_u32;

    RBA_IOEXTFSCQCV_CT_SPI(ctDiagDataCbk_u32);

    /* Get current signal */
    idxSig_u8 = rba_IoExtFscQcv_idxQcv_u8;

    /* Check if SPI transmission was successful */
    if ((E_OK != rba_IoExtFscSrv_GetMethodError((rba_IoExtFscSrv_MethodId_ten)rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[idxSig_u8].methodIdRdDiag_en, &xError_u32)) ||
        (xError_u32 != 0u))
    {
        /* There was an SPI error => Try again */
        rba_IoExtFscQcv_SPIRequest_pfct = &rba_IoExtFscQcv_ReadDiagData;
        /* Set SPI error flag */
        rba_IoExtFscQcv_SetFlag(idxSig_u8, (uint32) RBA_IOSIGFSC_DIAG_FLT_SPITX);
        RBA_IOEXTFSCQCV_CT_SPI(ctDiagDataCbkError_u32);

        /* store status that SPI communication was failing */
        rba_IoExtFscQcv_SetCommonError(idxSig_u8, RBA_IOEXTFSCQCV_POS_CE_SPITX);
    }
    else
    {
        /* Get status word of test actuation */
        stTestAct_u16 = rba_IoExtFscQcv_SpiRdDiag_ast[idxSig_u8].diag_status_u16;

        /* Check if a test result is available */
        if(stTestAct_u16 != 0u)
        {
            /* Get test-ID */
            numTestID_u8 = (uint8)((stTestAct_u16 & RBA_IOEXTFSCQCV_MSK_TESTID) >> RBA_IOEXTFSCQCV_POS_TESTID);

            #ifdef RBA_IOEXTFSCQCV_DEBUG
            /* Save diagnostic test results */
            rba_IoExtFscQcv_SpiRdDiag_ast[idxSig_u8] = rba_IoExtFscQcv_SpiRdDiag_ast[idxSig_u8];
            (void) rba_IoExtFscQcv_SpiRdDiag_ast;        /* only for MISRA */
            #endif

            /* Initialize flags */
            stSig_u32 = 0;
            stClrTOK_u32 = 0;

            /* Evaluate executed test */
            switch(numTestID_u8)
            {
                case RBA_IOEXTFSCQCV_TESTID_AUTODIAG:
                {
                    /* Auto diagnosis reported an error */
                    stSig_u32 = (uint32)RBA_IOSIGFSC_DIAG_FLT_AUTODIAG | (uint32)RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG;
                    RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, AD);
                    break;
                }
                case RBA_IOEXTFSCQCV_TESTID_BOOSTGRAD:
                {
                    /* Boost gradient monitoring reported an error */
                    stSig_u32 = (uint32)RBA_IOSIGFSC_DIAG_FLT_BOOSTGRAD | (uint32)RBA_IOSIGFSC_DIAG_TSTD_BOOSTGRAD;
                    RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, BoostGrad);
                    break;
                }

                case RBA_IOEXTFSCQCV_TESTID_SCGND:
                {
                    /* Short circuit to ground */

                    /* Clear tested-OK status for HS and LS */
                    stClrTOK_u32 = (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDHS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDLS;

                    /* Test procedure:                                                            */
                    /* First the highside FET is switched on for the minimum actuation time.      */
                    /* Thereafter the feedback signals of the Vds thresholds of the HS and the LS */
                    /* FET are monitored.                                                         */
                    /* If there is no short circuit on HS the HS-Vds voltage should reach the     */
                    /* threshold voltage within the minimum actuation time and should not drop    */
                    /* under this voltage thereafter. If a HS-Vds voltage below the threshold is  */
                    /* detected after the minimum actuation time, the test is aborted and a time  */
                    /* stamp is stored in test result 1. A short circuit on HS is detected if the */
                    /* time stamp is different from the init value 0xFFFF.                        */
                    if (rba_IoExtFscQcv_SpiRdDiag_ast[idxSig_u8].diag_result1_u16 != 0xFFFFu)
                    {
                        /* SCGND-HS */
                        /* Set tested- and fault-flag for short circuit to GND on HS */
                        /* Set bank fault to tested-OK (pin pointing possible)      */
                        stSig_u32 = (uint32)RBA_IOSIGFSC_DIAG_FLT_SCGNDHS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDHS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDBANK;
                        RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, SCGndHS);
                    }
                    /* The LS-Vds voltage is expected to reach the threshold voltage within a     */
                    /* certain time (at least within the maximum actuation time), but only if     */
                    /* the test was not aborted due to a short circuit on HS.                     */
                    /* If the LS-Vds voltage reaches the threshold within the actuation time the  */
                    /* time stamp is stored in test result 2. Otherwise the result is 0xFFFF.     */
                    /* A short circuit on LS is detected if the test was not aborted and if the   */
                    /* LS-Vds needs more than a minimum time to reach the threshold.              */
                    else if (rba_IoExtFscQcv_SpiRdDiag_ast[idxSig_u8].diag_result2_u16 >
                             rba_IoExtFscQcv_Pb_pcst->constData_cpcast->tacScGnd1_voltRisTim_u16)
                    {
                        /* SCGND-LS */
                        /* Set tested- and fault-flag for short circuit to GND on LS */
                        /* Set bank fault to tested-OK (pin pointing possible)       */
                        stSig_u32 = (uint32)RBA_IOSIGFSC_DIAG_FLT_SCGNDLS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDLS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDBANK;
                        RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, SCGndLS);
                    }
                    else
                    {
                        /* SCGND: ambiguous test result */
                        /* Optionally the decay time of HS-Vsrc can be monitored after the HS FET */
                        /* has been switched off. If Hs-Vsrc drops below the threshold within the */
                        /* maximum monitoring time the time stamp is stored in test result 3. If  */
                        /* this happens within a maximum time a short circuit to HS is detected.  */
                        if (rba_IoExtFscQcv_SpiRdDiag_ast[idxSig_u8].diag_result3_u16 <=
                            rba_IoExtFscQcv_Pb_pcst->constData_cpcast->tacScGnd2_voltFallTim_u16)
                        {
                            /* SCGND-HS */
                            /* Set tested- and fault-flag for short circuit to GND on HS */
                            /* Set bank fault to tested-OK (pin pointing possible)       */
                            stSig_u32 = (uint32)RBA_IOSIGFSC_DIAG_FLT_SCGNDHS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDHS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDBANK;
                            RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, SCGndHS);
                        }
                        else
                        {
                            /* SCGND-Bank */
                            /* Set bank fault to tested-failed (pin pointing not possible) */
                            stSig_u32 = (uint32)RBA_IOSIGFSC_DIAG_FLT_SCGNDBANK | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDBANK;
                            RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, SCGndBank);
                        }
                    }
                    break;
                }

                case RBA_IOEXTFSCQCV_TESTID_SCBAT:
                {
                    /* Short circuit to battery */
                    uint16 xTestResult1_u16 = rba_IoExtFscQcv_SpiRdDiag_ast[idxSig_u8].diag_result1_u16;

                    /* Clear tested-OK status for HS and LS */
                    stClrTOK_u32 = (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATHS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATLS;

                    /* Test procedure:                                                            */
                    /* The LS is switched on and the time stamp is stored in test result 1 if     */
                    /* the current through the LS shunt exceeds the threshold:                    */
                    /* If the threshold is reached within a short time after LS-on a short cicuit */
                    /* on LS is detected.                                                         */
                    /* If the threshold is reached later within a defined timing window after     */
                    /* LS-on a short circuit on HS is detected.                                   */
                    /* If the current threshold is not reached within the maximum measurement     */
                    /* time the LS is switched off without storing a time stamp.                  */
                    if (xTestResult1_u16 <= rba_IoExtFscQcv_Pb_pcst->constData_cpcast->tacScBat1_curRiseTimMaxLS_u16)
                    {
                        /* SCBAT-LS */
                        /* Set tested- and fault-flag for short circuit to BAT on LS */
                        /* Set bank fault to tested-OK (pin pointing possible)       */
                        stSig_u32 = (uint32)RBA_IOSIGFSC_DIAG_FLT_SCBATLS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATLS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATBANK;
                        RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, SCBatLS);
                    }
                    else
                    {
                        if ((xTestResult1_u16 > rba_IoExtFscQcv_Pb_pcst->constData_cpcast->tacScBat1_curRiseTimMinHS_u16) &&
                            (xTestResult1_u16 <= rba_IoExtFscQcv_Pb_pcst->constData_cpcast->tacScBat1_curRiseTimMaxHS_u16))
                        {
                            /* SCBAT-HS */
                            /* Set tested- and fault-flag for short circuit to BAT on HS */
                            /* Set bank fault to tested-OK (pin pointing possible)       */
                            stSig_u32 = (uint32)RBA_IOSIGFSC_DIAG_FLT_SCBATHS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATHS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATBANK;
                            RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, SCBatHS);
                        }
                        else
                        {
                            /* SCBAT-Bank */
                            /* Set bank fault to tested-failed (pin pointing not possible) */
                            stSig_u32 = (uint32)RBA_IOSIGFSC_DIAG_FLT_SCBATBANK | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATBANK;
                            RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, SCBatBank);
                        }
                    }
                    break;
                }

                case RBA_IOEXTFSCQCV_TESTID_SCHSLS:
                {
                    /* Short circuit HSLS or OK */
                    /* Test procedure:                                                            */
                    /* Switch on HS and wait the minimum actuation time. Then switch on LS and    */
                    /* store the time stamp in test result 1 if the current reaches the           */
                    /* threshold. If the HS Vds feedback is high store the time stamp in test     */
                    /* result 2. Abort the test in both cases or if the maximum actuation time is */
                    /* reached.                                                                   */
                    /* A short circuit over load is detected if the HS Vds monitoring has stored  */
                    /* a time stamp in test result 2 or if the current monitoring has stored a    */
                    /* time stamp in test result 1.                                               */
                    /* Else the system is considered as error-free.                               */
                    if ((rba_IoExtFscQcv_SpiRdDiag_ast[idxSig_u8].diag_result1_u16 != 0xFFFFu) ||
                        (rba_IoExtFscQcv_SpiRdDiag_ast[idxSig_u8].diag_result2_u16 != 0xFFFFu))
                    {
                        /* Set tested- and fault-flag of short over load */
                        stSig_u32 = (uint32)RBA_IOSIGFSC_DIAG_FLT_SCHSLS | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCHSLS;
                        RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, SCHSLS);
                    }
                    else
                    {
                        /* No fault => Set tested-flags of all relevant faults */
                        stSig_u32 = RBA_IOEXTFSCQCV_ST_TSTDOKSCHSLS;
                        RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, OK);
                    }
                    break;
                }

                case RBA_IOEXTFSCQCV_TESTID_OL:
                {
                    /* Set tested- and fault-flag of open load */
                    stSig_u32 = (uint32)RBA_IOSIGFSC_DIAG_FLT_OL | (uint32)RBA_IOSIGFSC_DIAG_TSTD_OL;
                    RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, OL);
                    break;
                }

                default:
                {

                    break;
                }
            }

            if((stTestAct_u16 & RBA_IOEXTFSCQCV_MSK_PREDIAG) != 0u)
            {
                /* Fault was detected by pre-diagnosis */
                stSig_u32 |= (uint32)RBA_IOSIGFSC_DIAG_FLT_PREDIAG | (uint32)RBA_IOSIGFSC_DIAG_TSTD_PREDIAG;
                RBA_IOEXTFSCQCV_CT_FAULT(idxSig_u8, PD);
            }

            /* Get diagnostic flags from status register */
            stSig_u32 |= rba_IoExtFscQcv_CalcStRegFlags (rba_IoExtFscQcv_SpiRdStatusReg_ast[idxSig_u8].data_u16);

            /* If a tested flag is set in stClrTOK_u32 clear the tested-OK status, */
            /* i.e. copy the fault-flag to the tested-flag.                        */
            stSigNew_u32 = (stSig_u32 & ~stClrTOK_u32) | ((stSig_u32 << 16u) & stClrTOK_u32);

            /* Calculate flags if the old flags shall not be cleared */
            stSig_u32 |= rba_IoExtFscQcv_stQcvDiagTst_au32[idxSig_u8];

            /* If a tested flag is set in stClrTOK_u32 clear the tested-OK status, */
            /* i.e. copy the fault-flag to the tested-flag.                        */
            stSig_u32 = (stSig_u32 & ~stClrTOK_u32) | ((stSig_u32 << 16u) & stClrTOK_u32);

            /* Store flags */
            rba_IoExtFscQcv_ClrSetDiaFlags(stSigNew_u32, stSig_u32, idxSig_u8);

            rba_IoExtFscQcv_ResetDiagData();
        }
        else
        {
            /* No diagnostic data available (should never happen) */
            /* Release SPI sequence for next signal */
            rba_IoExtFscQcv_idxQcv_u8 = RBA_IOEXTFSCQCV_IDX_SIGRLS;
        }
    }
}

/*
 **********************************************************************************************************************
 * rba_IoExtFscQcv_ResetDiagData
 *
 * Start a job to reset the diagnostic data on the device
 *
 * \param   void
 *
 * \return  void
 * \retval  none
 **********************************************************************************************************************
 */
static void rba_IoExtFscQcv_ResetDiagData(void)
{
    uint8 idxSig_u8 = rba_IoExtFscQcv_idxQcv_u8; /* Signal index */

    RBA_IOEXTFSCQCV_CT_SPI(ctReset_u32);
    /* Request to write status word of current signal */
    if (E_OK != rba_IoExtFscSrv_ActvMethod ((rba_IoExtFscSrv_MethodId_ten)rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[idxSig_u8].methodIdWrDiag_en,
                                            (rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[idxSig_u8].adrBase_u16 +
                                             rba_IoExtFscQcv_Pb_pcst->constData_cpcast->adrDiagBegin_u16),
                                            &rba_IoExtFscQcv_ResetDiagData_cbk))
    {
        /* Request not accepted => Try again */
        rba_IoExtFscQcv_SPIRequest_pfct = &rba_IoExtFscQcv_ResetDiagData;
        /* Set SPI error flag */
        rba_IoExtFscQcv_SetFlag(idxSig_u8, (uint32) RBA_IOSIGFSC_DIAG_FLT_SPIREQ);
        RBA_IOEXTFSCQCV_CT_SPI(ctResetDenied_u32);

        /* store status that FscSrv did not accept the order */
        rba_IoExtFscQcv_SetCommonError(idxSig_u8, RBA_IOEXTFSCQCV_POS_CE_SPIREQ);
    }
}

/*
 **********************************************************************************************************************
 * rba_IoExtFscQcv_ResetDiagData_cbk
 *
 * SPI callback when diagnostic data has been written
 *
 * \param   void
 *
 * \return  void
 * \retval  none
 **********************************************************************************************************************
 */
static void rba_IoExtFscQcv_ResetDiagData_cbk(void)
{
    uint8 idxSig_u8 = rba_IoExtFscQcv_idxQcv_u8; /* Signal index */
    uint32 xError_u32;

    RBA_IOEXTFSCQCV_CT_SPI(ctResetCbk_u32);

    /* Check if SPI transmission was successful */
    if ((E_OK != rba_IoExtFscSrv_GetMethodError((rba_IoExtFscSrv_MethodId_ten)rba_IoExtFscQcv_Pb_pcst->foreignData_cpcast[idxSig_u8].methodIdWrDiag_en, &xError_u32)) ||
        (xError_u32 != 0u))
    {
        /* There was an SPI error => Try again */
        rba_IoExtFscQcv_SPIRequest_pfct = &rba_IoExtFscQcv_ResetDiagData;
        /* Set SPI error flag */
        rba_IoExtFscQcv_SetFlag(idxSig_u8, (uint32) RBA_IOSIGFSC_DIAG_FLT_SPITX);
        RBA_IOEXTFSCQCV_CT_SPI(ctResetCbkError_u32);

        /* store status that SPI communication was failing */
        rba_IoExtFscQcv_SetCommonError(idxSig_u8, RBA_IOEXTFSCQCV_POS_CE_SPITX);
    }
    else
    {
        /* Release SPI sequence for next signal */
        rba_IoExtFscQcv_idxQcv_u8 = RBA_IOEXTFSCQCV_IDX_SIGRLS;
    }
}

/*
 **********************************************************************************************************************
 * rba_IoExtFscQcv_SetFlag
 *
 * Set requested tested- and fault flags
 *
 * \param   idxSig_u8    signal index
 *          stFlags_u32  flags to be set
 * \return  void
 * \retval  none
 **********************************************************************************************************************
 */
static void rba_IoExtFscQcv_SetFlag(uint8 idxSig_u8, uint32 stFlags_u32)
{
    rba_IoExtFscQcv_ClrSetDiaFlags(stFlags_u32,
                                   rba_IoExtFscQcv_stQcvDiagTst_au32[idxSig_u8] | stFlags_u32,
                                   idxSig_u8);
}

/*
 **********************************************************************************************************************
 * rba_IoExtFscQcv_ClrSetDiaFlags
 *
 * Set or clear diagnostic flags atomically
 *
 * \param   stDiagTstClr_u32    diagnostic flags if the diagnostic status shall be cleared
 *          stDiagTst_u32       diagnostic flags if the diagnostic status shall not be cleared
 *          idxSig_u8           signal index
 * \return  void
 * \retval  none
 **********************************************************************************************************************
 */
static void rba_IoExtFscQcv_ClrSetDiaFlags (uint32 stDiagTstClr_u32, uint32 stDiagTst_u32, uint8 idxSig_u8)
{
    /* Use pointers to minimize interrupt lock */
    boolean *stClrFlags_pb = &(rba_IoExtFscQcv_stQcvClrFlags_ab[idxSig_u8]);
    uint32 *stDiagTst_pu32 = &(rba_IoExtFscQcv_stQcvDiagTst_au32[idxSig_u8]);

    SchM_Enter_rba_IoExtFscQcv_ClrSetDiaFlags();

    if (*stClrFlags_pb)
    {
        /* Store only new flags and reset clear request */
        *stClrFlags_pb  = FALSE;
        *stDiagTst_pu32 = stDiagTstClr_u32;
    }
    else
    {
        /* Set new flags */
        *stDiagTst_pu32 = stDiagTst_u32;
    }

    SchM_Exit_rba_IoExtFscQcv_ClrSetDiaFlags();
}

/*
 **********************************************************************************************************************
 * rba_IoExtFscQcv_CalcStRegFlags
 *
 * Calculate diagnostic flags dependend on the status register
 *
 * \param   xStatusReg_u16  content of status register
 * \return  diagnostic flags
 **********************************************************************************************************************
 */
static uint32 rba_IoExtFscQcv_CalcStRegFlags (uint16 xStatusReg_u16)
{
    uint32 stSig_u32;

    /*************************************************************/
    /* Set tested- and fault-flags based on status register bits */
    /*************************************************************/

    if ((xStatusReg_u16 & (uint16)RBA_IOEXTFSCQCV_STREG_PDTSTDOK) != 0u)
    {
        /* Pre diagnosis was successful => Set corresponding tested flags */
        stSig_u32 = RBA_IOEXTFSCQCV_ST_TSTDOKPD;
    }
    else
    {
        stSig_u32 = 0;
    }


    if ((xStatusReg_u16 & (uint16)RBA_IOEXTFSCQCV_STREG_ACTUATED) != 0u)
    {
        /* Actuation completed => Set corresponding tested flags */
        stSig_u32 |= RBA_IOEXTFSCQCV_ST_TSTOKACTUATION;
    }

    return(stSig_u32);
}
#define RBA_IOEXTFSCQCV_STOP_SEC_CODE_FAST
#include "rba_IoExtFscQcv_MemMap.h"

#endif // #if((defined RBA_IOEXTFSCQCV_DEF_MAXNOFSIG) && (RBA_IOEXTFSCQCV_DEF_MAXNOFSIG > 0))


