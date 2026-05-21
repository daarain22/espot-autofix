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

/* Diagnostic bits */
#include "rba_IoSigFsc.h"
#if (!defined(RBA_IOSIGFSC_AR_RELEASE_MAJOR_VERSION) || \
             (RBA_IOSIGFSC_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTFSCPROVLV_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGFSC_AR_RELEASE_MINOR_VERSION) || \
             (RBA_IOSIGFSC_AR_RELEASE_MINOR_VERSION != RBA_IOEXTFSCPROVLV_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif

/* Private header files */
#include "rba_IoExtFscProVlv_Cfg_SchM.h"
#include "rba_IoExtFscProVlv_Prv.h"

/*
 **********************************************************************************************************************
 * Local Type Definitions
 **********************************************************************************************************************
 */

/* Transmission states */
typedef enum
{
    RBA_IOEXTFSCPROVLV_IDLE = 0,        /* Idle state */
    RBA_IOEXTFSCPROVLV_GETMEASMT,       /* Wait for reception of measurement data */
    RBA_IOEXTFSCPROVLV_GETSTATUSREG     /* Wait for reception of status register */
} rba_IoExtFscProVlv_StCycCom_ten;

/* Manager struct */
typedef struct
{
    uint16                          cntLast_u16;    /* Last value of counter for current regulation cycles */
    rba_IoExtFscProVlv_StCycCom_ten stCycCom_en;    /* State of cyclic communication */
} rba_IoExtFscProVlv_ManageCycCom_tst;

/*
 **********************************************************************************************************************
 * Static Function Prototypes
 **********************************************************************************************************************
 */
#define  RBA_IOEXTFSCPROVLV_START_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"
static void rba_IoExtFscProVlv_GetStatusReg(uint8 idxSig_u8);
#define  RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

/*
 **********************************************************************************************************************
 * Static Variables
 **********************************************************************************************************************
 */
#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"
/* Communication buffers for measurement data */
rba_IoExtFscProVlv_MeasmtInt_tst rba_IoExtFscProVlv_ComBufGetMeasmtInt_ast[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
/* Internal buffers for measurement data */
rba_IoExtFscProVlv_MeasmtHndlr_tst rba_IoExtFscProVlv_MeasmtHndlr_ast[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
/* Management data */
static rba_IoExtFscProVlv_ManageCycCom_tst rba_IoExtFscProVlv_ManageCycCom_st[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_32
#include "rba_IoExtFscProVlv_MemMap.h"
/* Diagnostic flags */
uint32 rba_IoExtFscProVlv_stDiagTst_u32[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_32
#include "rba_IoExtFscProVlv_MemMap.h"

#define RBA_IOEXTFSCPROVLV_START_SEC_VAR_CLEARED_16
#include "rba_IoExtFscProVlv_MemMap.h"
/* Communication buffers for status registers */
uint16 rba_IoExtFscProVlv_xComBufGetStatusReg_au16[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
/* Internal buffers for status registers */
uint16 rba_IoExtFscProVlv_xStatusReg_au16[RBA_IOEXTFSCPROVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCPROVLV_STOP_SEC_VAR_CLEARED_16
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
 * \brief Start SPI request for reading measurement data
 *
 * \param [in]  idxSig_u8   Signal index
 *
 * \return      void
 **********************************************************************************************************************
 */
void rba_IoExtFscProVlv_GetMeasmt(uint8 idxSig_u8)
{
    /* Start next SPI transmission only in idle phase */
    if(rba_IoExtFscProVlv_ManageCycCom_st[idxSig_u8].stCycCom_en == RBA_IOEXTFSCPROVLV_IDLE)
    {
        if( rba_IoExtFscSrv_ActvMethod(rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].idxSpiMethGetMeasmt_en,
                                       rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].xAdrMeasmt_u16,
                                       rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].adrCbkSpiMethGetMeasmt_pfct)
            == E_OK)
        {
            /* Next state: Wait for reception of measurement data */
            rba_IoExtFscProVlv_ManageCycCom_st[idxSig_u8].stCycCom_en = RBA_IOEXTFSCPROVLV_GETMEASMT;
        }
        else
        {
            /* Store the error in the device specific common error status */
            rba_IoExtFscProVlv_SetCommonError(idxSig_u8, RBA_IOEXTFSCPROVLV_POS_CE_SPIREQ);

            /* Transmission of status register can't be requested -> set error */
            SchM_Enter_rba_IoExtFscProVlv_Diag();
            rba_IoExtFscProVlv_stDiagTst_u32[idxSig_u8] |= (uint32)RBA_IOSIGFSC_DIAG_FLT_SPIREQ;
            SchM_Exit_rba_IoExtFscProVlv_Diag();

#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError( RBA_IOEXTFSCPROVLV_MODULE_ID,
                                    RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                                    RBA_IOEXTFSCPROVLV_SERVICE_ID_PROC,
                                    RBA_IOEXTFSCPROVLV_DET_ID_SPIREQ);
#endif
        }
    }
}

/*!
 **********************************************************************************************************************
 * \brief Callback for reading measurement data
 *
 * Copy SPI buffer to internal buffer and request to read status register
 *
 * \param [in]  idxSig_u8   Signal index
 *
 * \return      void
 **********************************************************************************************************************
 */
void rba_IoExtFscProVlv_GetMeasmtCbk(uint8 idxSig_u8)
{
    uint32 methodError_u32; /* SPI method error */

    /* Check if SPI transmission was successful */
    if( (rba_IoExtFscSrv_GetMethodError(
            rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].idxSpiMethGetMeasmt_en,
            &methodError_u32)
            != E_OK)
        ||
        (methodError_u32 != RBA_IOEXTFSCSRV_METHOD_ERROR_OK))
    {
        /* Store the error in the device specific common error status */
        rba_IoExtFscProVlv_SetCommonError(idxSig_u8, RBA_IOEXTFSCPROVLV_POS_CE_SPITX);

        /* Transmission of status register can't be requested -> set error */
        SchM_Enter_rba_IoExtFscProVlv_Diag();
        rba_IoExtFscProVlv_stDiagTst_u32[idxSig_u8] |= (uint32)RBA_IOSIGFSC_DIAG_FLT_SPIREQ;
        SchM_Exit_rba_IoExtFscProVlv_Diag();

#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
            (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                                   RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                                   RBA_IOEXTFSCPROVLV_SERVICE_ID_PROC,
                                   RBA_IOEXTFSCPROVLV_DET_ID_SPITX);
#endif
        /* Restart SPI transmission next time slice */
        rba_IoExtFscProVlv_ManageCycCom_st[idxSig_u8].stCycCom_en = RBA_IOEXTFSCPROVLV_IDLE;
    }
    else
    {
        /* SPI communications completed */

        /* Get cycle counter */
        uint16 dataCyc_u16 = rba_IoExtFscProVlv_ComBufGetMeasmtInt_ast[idxSig_u8].dataCyc_u16;

        /* Check if the data belong to a new current regulation cycle */
        if(dataCyc_u16 != rba_IoExtFscProVlv_ManageCycCom_st[idxSig_u8].cntLast_u16)
        {
            /* New data */

            /* Copy data atomically from SPI buffer into internal structure */
            rba_IoExtFscProVlv_MeasmtHndlr_tst * xDest_pst = &rba_IoExtFscProVlv_MeasmtHndlr_ast[idxSig_u8];
            rba_IoExtFscProVlv_MeasmtInt_tst *   xSrc_pst  = &rba_IoExtFscProVlv_ComBufGetMeasmtInt_ast[idxSig_u8];
            SchM_Enter_rba_IoExtFscProVlv_IntMeasmtBuf();
            xDest_pst->Data_st.dataCyc_u16            = xSrc_pst->dataCyc_u16;
            xDest_pst->Data_st.dataCurMaxFallRise_u16 = xSrc_pst->dataCurMaxFallRise_u16;
            xDest_pst->Data_st.dataTiFwEocCurMin_u16  = xSrc_pst->dataTiFwEocCurMin_u16;
            xDest_pst->Data_st.dataTiFall_u16         = xSrc_pst->dataTiFall_u16;
            xDest_pst->Data_st.dataTiRise_u16         = xSrc_pst->dataTiRise_u16;
            xDest_pst->stNewData_b                    = TRUE;
            SchM_Exit_rba_IoExtFscProVlv_IntMeasmtBuf();
        }

        /* Memorize current cycle counter */
        rba_IoExtFscProVlv_ManageCycCom_st[idxSig_u8].cntLast_u16 = dataCyc_u16;

        /* Request to read status register */
        rba_IoExtFscProVlv_GetStatusReg(idxSig_u8);
    }
}

/*!
 **********************************************************************************************************************
 * \brief Start SPI request for reading status register
 *
 * \param [in]  idxSig_u8   Signal index
 *
 * \return      void
 **********************************************************************************************************************
 */
static void rba_IoExtFscProVlv_GetStatusReg(uint8 idxSig_u8)
{
    /* Read and reset the status register for this signal */
    if (rba_IoExtFscSrv_ActvMethod(
            rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].idxSpiMethGetStReg_en,
            rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].xAdrStatusReg_u16,
            rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].adrCbkSpiMethGetStReg_pfct)
            != E_OK)
    {
        /* Set SPI error flag */
        SchM_Enter_rba_IoExtFscProVlv_Diag();
        rba_IoExtFscProVlv_stDiagTst_u32[idxSig_u8] |= (uint32)RBA_IOSIGFSC_DIAG_FLT_SPIREQ;
        SchM_Exit_rba_IoExtFscProVlv_Diag();

#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        /* Set DET entry */
        (void) Det_ReportError( RBA_IOEXTFSCPROVLV_MODULE_ID,
                                RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                                RBA_IOEXTFSCPROVLV_SERVICE_ID_PROC,
                                RBA_IOEXTFSCPROVLV_DET_ID_SPIREQ);
#endif
        /* Restart SPI transmission next time slice */
        rba_IoExtFscProVlv_ManageCycCom_st[idxSig_u8].stCycCom_en = RBA_IOEXTFSCPROVLV_IDLE;
    }
    else
    {
        /* Next state: Wait for reception of status register */
        rba_IoExtFscProVlv_ManageCycCom_st[idxSig_u8].stCycCom_en = RBA_IOEXTFSCPROVLV_GETSTATUSREG;
    }
}



/*!
 ***************************************************************************************************
 * \brief Callback for reading status register
 *
 * Copy content of status register to internal buffer
 *
 * \param [in]  idxSig_u8   Signal index
 *
 * \return      void
 ***************************************************************************************************
 */
void rba_IoExtFscProVlv_GetStatusRegCbk(uint8 idxSig_u8)
{
    uint32 methodError_u32;

    /* Check if SPI transmission was successful */
    if( (rba_IoExtFscSrv_GetMethodError(
            rba_IoExtFscProVlv_SignalInfo_pcast[idxSig_u8].idxSpiMethGetStReg_en,
            &methodError_u32)
            != E_OK)
        ||
        (methodError_u32 != RBA_IOEXTFSCSRV_METHOD_ERROR_OK))
    {
        /* Set SPI error flag */
        SchM_Enter_rba_IoExtFscProVlv_Diag();
        rba_IoExtFscProVlv_stDiagTst_u32[idxSig_u8] |= (uint32)RBA_IOSIGFSC_DIAG_FLT_SPITX;
        SchM_Exit_rba_IoExtFscProVlv_Diag();

#if (RBA_IOEXTFSCPROVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        /* Set DET entry */
        (void) Det_ReportError(RBA_IOEXTFSCPROVLV_MODULE_ID,
                               RBA_IOEXTFSCPROVLV_INSTANCE_ID,
                               RBA_IOEXTFSCPROVLV_SERVICE_ID_PROC,
                               RBA_IOEXTFSCPROVLV_DET_ID_SPITX);
#endif
    }
    else
    {
        /* Collect content of status register in internal buffer */
        /* Status register is cleared implicitly at read access */
        uint16 * xStatusReg_pu16 = &(rba_IoExtFscProVlv_xStatusReg_au16[idxSig_u8]);
        uint16 * xComnBuf_pu16 = &(rba_IoExtFscProVlv_xComBufGetStatusReg_au16[idxSig_u8]);
        SchM_Enter_rba_IoExtFscProVlv_Diag();
        *xStatusReg_pu16 |= *xComnBuf_pu16;
        SchM_Exit_rba_IoExtFscProVlv_Diag();
    }

    /* Next state: Idle */
    rba_IoExtFscProVlv_ManageCycCom_st[idxSig_u8].stCycCom_en = RBA_IOEXTFSCPROVLV_IDLE;
}

#define RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

#endif /* RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE */
