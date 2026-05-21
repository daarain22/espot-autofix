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
#include "rba_IoSigFsc.h"
#include "rba_IoExtFscDosVlv_Prv.h"

/* Uncomment RBA_IOEXTFSCDOSVLV_DIAG_DEBUG for additional debugging information in RAM */
#define RBA_IOEXTFSCDOSVLV_DIAG_DEBUG 1

/*
 ***************************************************************************************************
 * Local type definitions
 ***************************************************************************************************
 */

/* Fault counters */
typedef struct
{
    uint32 AD;
    uint32 BD;
    uint32 SCGnd;
    uint32 SCBat;
    uint32 SCHSLS;
    uint32 OL;
} rba_IoExtFscDosVlv_ctFault_tst;

/* SPI error counters */
typedef struct
{
    uint32 ctRetry_u32;
    uint32 ctStatusReg_u32;
    uint32 ctStatusRegDenied_u32;
    uint32 ctStatusRegCbk_u32;
    uint32 ctStatusRegCbkError_u32;
} rba_IoExtFscDosVlv_ctSPI_tst;

#define RBA_IOEXTFSCDOSVLV_DIAG_FLT_AUTODIAG    ((uint32) RBA_IOSIGFSC_DIAG_FLT_AUTODIAG)
#define RBA_IOEXTFSCDOSVLV_DIAG_FLT_BIASDIAG    ((uint32) RBA_IOSIGFSC_DIAG_FLT_BIASDIAG)
#define RBA_IOEXTFSCDOSVLV_DIAG_FLT_SCGND       ((uint32) RBA_IOSIGFSC_DIAG_FLT_SCGND)
#define RBA_IOEXTFSCDOSVLV_DIAG_FLT_SCBAT       ((uint32) RBA_IOSIGFSC_DIAG_FLT_SCBAT)
#define RBA_IOEXTFSCDOSVLV_DIAG_FLT_SCHSLS      ((uint32) RBA_IOSIGFSC_DIAG_FLT_SCHSLS)
#define RBA_IOEXTFSCDOSVLV_DIAG_FLT_OL          ((uint32) RBA_IOSIGFSC_DIAG_FLT_OL)

#define RBA_IOEXTFSCDOSVLV_DIAG_TSTD_AUTODIAG   ((uint32) RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG)
#define RBA_IOEXTFSCDOSVLV_DIAG_TSTD_BIASDIAG   ((uint32) RBA_IOSIGFSC_DIAG_TSTD_BIASDIAG)
#define RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCGND      ((uint32) RBA_IOSIGFSC_DIAG_TSTD_SCGND)
#define RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCBAT      ((uint32) RBA_IOSIGFSC_DIAG_TSTD_SCBAT)
#define RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCHSLS     ((uint32) RBA_IOSIGFSC_DIAG_TSTD_SCHSLS)
#define RBA_IOEXTFSCDOSVLV_DIAG_TSTD_OL         ((uint32) RBA_IOSIGFSC_DIAG_TSTD_OL)

#define RBA_IOEXTFSCDOSVLV_DIAG_FLT_SPIREQ      ((uint32) RBA_IOSIGFSC_DIAG_FLT_SPIREQ)
#define RBA_IOEXTFSCDOSVLV_DIAG_FLT_SPITX       ((uint32) RBA_IOSIGFSC_DIAG_FLT_SPITX)

/*
 ***************************************************************************************************
 *
 *  Status register bit definitions for communication between asic and host controller
 *
 *  +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *  | 15  | 14  | 13  | 12  | 11  | 10  |  9  |  8  |  7  |  6  |  5  |  4  |  3  |  2  |  1  |  0  |
 *  +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *  |     |     |     |     |SCBAT|SCGND| OL  | HSLS|     |     | CG  | BD  | AD  | TA  | BD  | ACT |
 *  |  -  |  -  |  -  |  -  |fault|fault|fault|fault|  -  |  -  |fault|fault|fault| done| done| done|
 *  |     |     |     |     |     |     |     |     |     |     |     |     |     |     |     |     |
 *  +-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+-----+
 *
 ***************************************************************************************************
 */
#define RBA_IOEXTFSCDOSVLV_SRB_STACTDONE       (1uL << 0u)
#define RBA_IOEXTFSCDOSVLV_SRB_STBDDONE        (1uL << 1u)
#define RBA_IOEXTFSCDOSVLV_SRB_STTESTACTDONE   (1uL << 2u)
#define RBA_IOEXTFSCDOSVLV_SRB_STADFAULT       (1uL << 3u)
#define RBA_IOEXTFSCDOSVLV_SRB_STBDFAULT       (1uL << 4u)
#define RBA_IOEXTFSCDOSVLV_SRB_STSCHSLSFAULT   (1uL << 8u)
#define RBA_IOEXTFSCDOSVLV_SRB_STOLFAULT       (1uL << 9u)
#define RBA_IOEXTFSCDOSVLV_SRB_STSCGNDFAULT    (1uL << 10u)
#define RBA_IOEXTFSCDOSVLV_SRB_STSCBATFAULT    (1uL << 11u)

/* Bit masks for fault detection */
#define RBA_IOEXTFSCDOSVLV_SRB_MSKFAULT     (RBA_IOEXTFSCDOSVLV_SRB_STADFAULT     | \
                                             RBA_IOEXTFSCDOSVLV_SRB_STBDFAULT     | \
                                             RBA_IOEXTFSCDOSVLV_SRB_STSCHSLSFAULT | \
                                             RBA_IOEXTFSCDOSVLV_SRB_STOLFAULT     | \
                                             RBA_IOEXTFSCDOSVLV_SRB_STSCGNDFAULT  | \
                                             RBA_IOEXTFSCDOSVLV_SRB_STSCBATFAULT)

/* Bit masks for diagnostic status
   Tested flags for a successful pre-diagnosis */
#define RBA_IOEXTFSCDOSVLV_ST_TSTDOKBD      (RBA_IOEXTFSCDOSVLV_DIAG_TSTD_BIASDIAG   | \
                                             RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCGND      | \
                                             RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCBAT      | \
                                             RBA_IOEXTFSCDOSVLV_DIAG_TSTD_OL)

/* Tested flags for completed actuation
   Auto diagnosis OK    => AUTODIAG, SCGND, SCBAT tested
   Current governor OK  => SCHSLS, OL tested     */
#define RBA_IOEXTFSCDOSVLV_ST_TSTDOKACT     (RBA_IOEXTFSCDOSVLV_DIAG_TSTD_AUTODIAG  | \
                                             RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCGND     | \
                                             RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCBAT     | \
                                             RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCHSLS    | \
                                             RBA_IOEXTFSCDOSVLV_DIAG_TSTD_OL)

/* Tested flags for successful test actuation */
#define RBA_IOEXTFSCDOSVLV_ST_TSTDOKTESTACT (RBA_IOEXTFSCDOSVLV_DIAG_TSTD_AUTODIAG  | \
                                             RBA_IOEXTFSCDOSVLV_DIAG_TSTD_BIASDIAG  | \
                                             RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCGND     | \
                                             RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCBAT     | \
                                             RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCHSLS    | \
                                             RBA_IOEXTFSCDOSVLV_DIAG_TSTD_OL)

/* Value of index if released for next signal */
#define RBA_IOEXTFSCDOSVLV_IDX_SIGRLS 0xFF

#ifdef RBA_IOEXTFSCDOSVLV_DIAG_DEBUG
    /* Enable counters for diagnostic faults and SPI errors */
    /* MISRA RULE 19.10 VIOLATION: macro is a struct access, brackets not possible */
    #define RBA_IOEXTFSCDOSVLV_CT_FAULT(idx, fault)    (rba_IoExtFscDosVlv_ctDosVlvFault_ast[idx].fault++)
    /* MISRA RULE 19.10 VIOLATION: macro is a struct access, brackets not possible */
    #define RBA_IOEXTFSCDOSVLV_CT_SPI(x)               (rba_IoExtFscDosVlv_ctDosVlvSPI_st.x++)
#else // RBA_IOEXTFSCDOSVLV_DIAG_DEBUG
    /* Disable counters */
    #define RBA_IOEXTFSCDOSVLV_CT_FAULT(idx,fault)
    #define RBA_IOEXTFSCDOSVLV_CT_SPI(x)
#endif

/*
 ***************************************************************************************************
 * Static Function Prototypes
 ***************************************************************************************************
 */
#define  RBA_IOEXTFSCDOSVLV_START_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"
    static void rba_IoExtFscDosVlv_GetStatusReg(void);
    static void rba_IoExtFscDosVlv_SetFlag(uint8 idxSig_u8, uint32 stFlags_u32);
    static void rba_IoExtFscDosVlv_ClrSetDiaFlags(uint32 stDiagTstClr_u32, uint32 stDiagTst_u32, uint8 idxSig_u8);
#define  RBA_IOEXTFSCDOSVLV_STOP_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

/*
 ***************************************************************************************************
 * Static Variables
 ***************************************************************************************************
 */
#ifdef RBA_IOEXTFSCDOSVLV_DIAG_DEBUG
    #define  RBA_IOEXTFSCDOSVLV_START_SEC_VAR_CLEARED_UNSPECIFIED
    #include "rba_IoExtFscDosVlv_MemMap.h"
        static rba_IoExtFscDosVlv_ctFault_tst rba_IoExtFscDosVlv_ctDosVlvFault_ast[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
        static rba_IoExtFscDosVlv_ctSPI_tst rba_IoExtFscDosVlv_ctDosVlvSPI_st;
    #define  RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
    #include "rba_IoExtFscDosVlv_MemMap.h"

    #define  RBA_IOEXTFSCDOSVLV_START_SEC_VAR_CLEARED_16
    #include "rba_IoExtFscDosVlv_MemMap.h"
        /* Content of status register */
        static uint16 rba_IoExtFscDosVlv_xDosVlvStatReg_au16[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
    #define  RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_CLEARED_16
    #include "rba_IoExtFscDosVlv_MemMap.h"
#endif

#define  RBA_IOEXTFSCDOSVLV_START_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDosVlv_MemMap.h"
    /* Pointer to next SPI request in case of failed SPI request/transmission */
    static rba_IoExtFscDosVlv_SpiCbk_tpfct rba_IoExtFscDosVlv_xSpiCbk_pfct;
    /* Diagnostic tested- and fault-flags */
    static uint32 rba_IoExtFscDosVlv_stDiagTst_au32[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
    /* Clear request for tested- and fault-flags */
    static boolean rba_IoExtFscDosVlv_stDosVlvClrFlags_ab[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
#define  RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include "rba_IoExtFscDosVlv_MemMap.h"

#define  RBA_IOEXTFSCDOSVLV_START_SEC_VAR_INIT_8
#include "rba_IoExtFscDosVlv_MemMap.h"
    /* Current signal */
    static uint8 rba_IoExtFscDosVlv_idxSigDiag_u8 = RBA_IOEXTFSCDOSVLV_IDX_SIGRLS;
#define  RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_INIT_8
#include "rba_IoExtFscDosVlv_MemMap.h"

#define RBA_IOEXTFSCDOSVLV_START_SEC_VAR_FAST_CLEARED_16
#include "rba_IoExtFscDosVlv_MemMap.h"
    /* Status register communication buffer*/
    uint16 rba_IoExtFscDosVlv_xComBufGetStatusReg_au16[RBA_IOEXTFSCDOSVLV_MAX_SIGNALS];
#define RBA_IOEXTFSCDOSVLV_STOP_SEC_VAR_FAST_CLEARED_16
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
 * \brief   Read and clear the tested and fault flags for a specific injector
 *
 * \param [in]   idxSig_cu8      signal index of injector
 * \param [out]  xDest_cpu32     destination pointer for the flags
 *
 * \retval  E_NOT_OK            FAIL
 * \retval  E_OK                OK
 ***************************************************************************************************
*/
Std_ReturnType rba_IoExtFscDosVlv_GetSigDiag ( const uint8 idxSig_cu8, uint32 * const xDest_cpu32 )
{
    Std_ReturnType retValue_u8;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscDosVlv_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        if ( RBA_IOEXTFSCDOSVLV_NUM_SIGNALS > idxSig_cu8 )
        {
            /* Use pointers to minimize spin lock */
            boolean *stClrFlags_pb = &(rba_IoExtFscDosVlv_stDosVlvClrFlags_ab[idxSig_cu8]);
            uint32 *stDiagTst_pu32 = &(rba_IoExtFscDosVlv_stDiagTst_au32[idxSig_cu8]);

            if( ( NULL_PTR != xDest_cpu32 ) && !( *stClrFlags_pb ) )
            {
                SchM_Enter_rba_IoExtFscDosVlv_Diag();

                /* Read the diagnosis flags of the signal */
                *xDest_cpu32 = *stDiagTst_pu32;

                /* Remember that the flags of this signal shall be cleared */
                *stClrFlags_pb = TRUE;

                SchM_Exit_rba_IoExtFscDosVlv_Diag();

                retValue_u8 = E_OK;
            }
        }
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief This function is used to read and clear the common errors for the given injector.
 *
 * \param [in]  idxDev_cu8   signal index of device (Asic)
 * \param [out] xDest_cpu32  pointer where info is written to, content:
 *                          common error of this asic:
 *                          bit 0 to bit 15: 16 bit of SPI common error from rba_IoExtFscSrv
 *                          bit 16 to bit 32: DosVlv specific error
 *
 * \retval  E_NOT_OK        FAIL
 * \retval  E_OK            OK
 ***************************************************************************************************
*/
Std_ReturnType rba_IoExtFscDosVlv_GetCErr ( const uint8 idxDev_cu8, uint32 * const xDest_cpu32 )
{
    Std_ReturnType   retValue_u8;
    uint32           result_u32 = 0;

    /* Make sure we are initialized */
    retValue_u8 = rba_IoExtFscDosVlv_IsStateReady();

    if ( E_OK == retValue_u8 )
    {
        retValue_u8 = E_NOT_OK;

        if ( (RBA_IOEXTFSCDOSVLV_NUM_DEVS > idxDev_cu8) && (NULL_PTR != xDest_cpu32) )
        {
            /* store and clear the errors */
#ifdef RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_0_CERR
            if ( 0 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_0_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_1_CERR
            if ( 1 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_1_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_2_CERR
            if ( 2 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_2_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_3_CERR
            if ( 3 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_3_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_4_CERR
            if ( 4 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_4_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_5_CERR
            if ( 5 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_5_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_6_CERR
            if ( 6 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_6_CERR(&result_u32); }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_7_CERR
            if ( 7 == idxDev_cu8 ) { retValue_u8 = RBA_IOEXTFSCSRV_GETDIAG_DOSVLV_7_CERR(&result_u32); }
#endif

            SchM_Enter_rba_IoExtFscDosVlv_CommonError();
            result_u32 |= rba_IoExtFscDosVlv_stCommErrDev_au32[idxDev_cu8];
            rba_IoExtFscDosVlv_stCommErrDev_au32[idxDev_cu8] = 0;
            SchM_Exit_rba_IoExtFscDosVlv_CommonError();

            *xDest_cpu32 = result_u32;
        }
    }
    return retValue_u8;
}

/*!
 ***************************************************************************************************
 * \brief Start a job to read and update the diagnostic information
 *
 * \param [in]          idxSig_u8 signal index
 * \retval E_OK         signal update finished, proceed with next signal
 * \retval E_NOT_OK     signal update not finished, to be scheduled again
 ***************************************************************************************************
 */
Std_ReturnType rba_IoExtFscDosVlv_UpdateDiagnosis (uint8 idxSig_u8)
{
    /* Pointer to pending SPI request */
    rba_IoExtFscDosVlv_SpiCbk_tpfct xSpiCbk_pfct = rba_IoExtFscDosVlv_xSpiCbk_pfct;

    /* Return value */
    Std_ReturnType result_u8 = E_NOT_OK;

    /* Check if an SPI request is pending */
    if (NULL_PTR != xSpiCbk_pfct)
    {
        /* Reset pending request */
        rba_IoExtFscDosVlv_xSpiCbk_pfct = NULL_PTR;
        /* Request SPI transmission again */
        xSpiCbk_pfct();
        RBA_IOEXTFSCDOSVLV_CT_SPI(ctRetry_u32);
    }
    else
    {
        /* Check if next signal can be processed */
        if(RBA_IOEXTFSCDOSVLV_IDX_SIGRLS == rba_IoExtFscDosVlv_idxSigDiag_u8)
        {
            /* Save current signal number */
            rba_IoExtFscDosVlv_idxSigDiag_u8 = idxSig_u8;
            /* Read status register of current signal */
            rba_IoExtFscDosVlv_GetStatusReg();
            result_u8 = E_OK;
        }
    }

    return result_u8;
}

/*
 **********************************************************************************************************************
 * rba_IoExtFscDosVlv_GetStatusReg
 *
 * Start a job to read the requested status register
 *
 * \param   void
 *
 * \return  void
 * \retval  none
 **********************************************************************************************************************
 */
static void rba_IoExtFscDosVlv_GetStatusReg (void)
{
    uint8 idxDev_u8;

    /* Get signal index */
    uint8 idxSig_u8 = rba_IoExtFscDosVlv_idxSigDiag_u8;

    /* Count the request */
    RBA_IOEXTFSCDOSVLV_CT_SPI(ctStatusReg_u32);

    /* Read and reset the status register for this signal */
    if ( E_OK != rba_IoExtFscSrv_ActvMethod( rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxSpiMethGetStReg_en,
                                             rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].xAdrStatusReg_u16,
                                             rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].adrCbkSpiMethGetStReg_tpfct ) )
    {
        /* Request not accepted => Try again */
        rba_IoExtFscDosVlv_xSpiCbk_pfct = &rba_IoExtFscDosVlv_GetStatusReg;
        RBA_IOEXTFSCDOSVLV_CT_SPI(ctStatusRegDenied_u32);

        /* Set SPI error flag */
        rba_IoExtFscDosVlv_SetFlag(idxSig_u8, RBA_IOEXTFSCDOSVLV_DIAG_FLT_SPIREQ);

        /* Store common error */
        idxDev_u8 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxDev_u8;
        rba_IoExtFscDosVlv_SetCommonError(idxDev_u8, RBA_IOEXTFSCDOSVLV_POS_CE_SPIREQ);

        /* Set DET entry */
#if ( RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON )
            (void) Det_ReportError( RBA_IOEXTFSCDOSVLV_MODULE_ID,
                                    RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                                    RBA_IOEXTFSCDOSVLV_SERVICE_ID_DIAGPROC,
                                    RBA_IOEXTFSCDOSVLV_DET_ID_SPITX );
#endif
    }
}



/*!
 ***************************************************************************************************
 * \brief Callback for reading status register, the index specific code is auto-generated
 *
 * \param [in]          idxSig_u8 signal index
 ***************************************************************************************************
 */
void rba_IoExtFscDosVlv_GetStatusRegCbk ( uint8 idxSig_u8 )
{
    uint32 stSig_u32 = 0;
    uint32 methodError_u32;
    uint16 xStatusReg_u16;
    uint8 idxDev_u8;

    /* Count the callback */
    RBA_IOEXTFSCDOSVLV_CT_SPI(ctStatusRegCbk_u32);

    /* Check if SPI transmission was successful */
    if(   ( E_OK != rba_IoExtFscSrv_GetMethodError ( rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxSpiMethGetStReg_en,
                                                     &methodError_u32 ) )
       || ( RBA_IOEXTFSCSRV_METHOD_ERROR_OK != methodError_u32 )
      )
    {
        /* There was an SPI error => Try again */
        rba_IoExtFscDosVlv_xSpiCbk_pfct = &rba_IoExtFscDosVlv_GetStatusReg;
        RBA_IOEXTFSCDOSVLV_CT_SPI (ctStatusRegCbkError_u32);

        /* Set SPI error flag */
        rba_IoExtFscDosVlv_SetFlag(idxSig_u8, RBA_IOEXTFSCDOSVLV_DIAG_FLT_SPITX);

        /* Store the error in device specific common error status */
        idxDev_u8 = rba_IoExtFscDosVlv_xSignalInfo_cast[idxSig_u8].idxDev_u8;
        rba_IoExtFscDosVlv_SetCommonError(idxDev_u8, RBA_IOEXTFSCDOSVLV_POS_CE_SPITX);

        /* Set DET entry */
#if (RBA_IOEXTFSCDOSVLV_CFG_DEV_ERROR_DETECT == STD_ON)
        (void) Det_ReportError(RBA_IOEXTFSCDOSVLV_MODULE_ID,
                               RBA_IOEXTFSCDOSVLV_INSTANCE_ID,
                               RBA_IOEXTFSCDOSVLV_SERVICE_ID_DIAGPROC,
                               RBA_IOEXTFSCDOSVLV_DET_ID_SPITX);
#endif
    }
    else
    {
        /* Read status register content for this signal */
        xStatusReg_u16 = rba_IoExtFscDosVlv_xComBufGetStatusReg_au16[idxSig_u8];

        #ifdef RBA_IOEXTFSCDOSVLV_DIAG_DEBUG
        rba_IoExtFscDosVlv_xDosVlvStatReg_au16[idxSig_u8] = xStatusReg_u16;
        (void) rba_IoExtFscDosVlv_xDosVlvStatReg_au16; /* MISRA */
        #endif

        /* Set tested- and fault-flags based on status register bits */
        if ( (xStatusReg_u16 & RBA_IOEXTFSCDOSVLV_SRB_STADFAULT) != 0u )
        {
            /* Auto diagnosis reported an error */
            stSig_u32 |= (RBA_IOEXTFSCDOSVLV_DIAG_FLT_AUTODIAG | RBA_IOEXTFSCDOSVLV_DIAG_TSTD_AUTODIAG);
            RBA_IOEXTFSCDOSVLV_CT_FAULT(idxSig_u8, AD);
        }
        if ( (xStatusReg_u16 & RBA_IOEXTFSCDOSVLV_SRB_STBDFAULT) != 0u )
        {
            /* Bias diagnosis reported an error */
            stSig_u32 |= (RBA_IOEXTFSCDOSVLV_DIAG_FLT_BIASDIAG | RBA_IOEXTFSCDOSVLV_DIAG_TSTD_BIASDIAG);
            RBA_IOEXTFSCDOSVLV_CT_FAULT(idxSig_u8, BD);
        }
        if ( (xStatusReg_u16 & RBA_IOEXTFSCDOSVLV_SRB_STSCHSLSFAULT) != 0u )
        {
            /* Set tested- and fault-flag of short over load */
            stSig_u32 |= (RBA_IOEXTFSCDOSVLV_DIAG_FLT_SCHSLS | RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCHSLS);
            RBA_IOEXTFSCDOSVLV_CT_FAULT(idxSig_u8, SCHSLS);
        }
        if ( (xStatusReg_u16 & RBA_IOEXTFSCDOSVLV_SRB_STOLFAULT) != 0u )
        {
            /* Set tested- and fault-flag of open load */
            stSig_u32 |= (RBA_IOEXTFSCDOSVLV_DIAG_FLT_OL | RBA_IOEXTFSCDOSVLV_DIAG_TSTD_OL);
            RBA_IOEXTFSCDOSVLV_CT_FAULT(idxSig_u8, OL);
        }
        if ( (xStatusReg_u16 & RBA_IOEXTFSCDOSVLV_SRB_STSCGNDFAULT) != 0u )
        {
            /* Set tested- and fault-flag of SCGND */
            stSig_u32 |= RBA_IOEXTFSCDOSVLV_DIAG_FLT_SCGND | RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCGND;
            RBA_IOEXTFSCDOSVLV_CT_FAULT(idxSig_u8, SCGnd);
        }
        if ( (xStatusReg_u16 & RBA_IOEXTFSCDOSVLV_SRB_STSCBATFAULT) != 0u )
        {
            /* Set tested- and fault-flag of SCBAT */
            stSig_u32 |= RBA_IOEXTFSCDOSVLV_DIAG_FLT_SCBAT | RBA_IOEXTFSCDOSVLV_DIAG_TSTD_SCBAT;
            RBA_IOEXTFSCDOSVLV_CT_FAULT(idxSig_u8, SCBat);
        }
        if ( (xStatusReg_u16 & RBA_IOEXTFSCDOSVLV_SRB_STACTDONE) != 0u )
        {
            /* Actuation completed => Set corresponding tested flags */
            stSig_u32 |= RBA_IOEXTFSCDOSVLV_ST_TSTDOKACT;
        }
        if ( (xStatusReg_u16 & RBA_IOEXTFSCDOSVLV_SRB_STBDDONE) != 0u )
        {
            /* Pre diagnosis was successful => Set corresponding tested flags */
            stSig_u32 |= RBA_IOEXTFSCDOSVLV_ST_TSTDOKBD;
        }
        if ( (xStatusReg_u16 & RBA_IOEXTFSCDOSVLV_SRB_STTESTACTDONE) != 0u )
        {
            /* Test act done successful => Set corresponding tested flags */
            stSig_u32 |= RBA_IOEXTFSCDOSVLV_ST_TSTDOKTESTACT;
        }

        /* Store flags */
        rba_IoExtFscDosVlv_SetFlag(idxSig_u8, stSig_u32);

        /* Diagnosis info updated => next signal */
        rba_IoExtFscDosVlv_idxSigDiag_u8 = RBA_IOEXTFSCDOSVLV_IDX_SIGRLS;
    }
}

/*!
 **********************************************************************************************************************
 * rba_IoExtFscDosVlv_SetFlag
 *
 * Set requested tested- and fault flags
 *
 * \param [in]   idxSig_u8    signal index
 *               stFlags_u32  flags to be set
 **********************************************************************************************************************
 */
static void rba_IoExtFscDosVlv_SetFlag( uint8 idxSig_u8, uint32 stFlags_u32 )
{
    rba_IoExtFscDosVlv_ClrSetDiaFlags( stFlags_u32,
                                       rba_IoExtFscDosVlv_stDiagTst_au32[idxSig_u8] | stFlags_u32,
                                       idxSig_u8 );
}

/*!
 **********************************************************************************************************************
 * rba_IoExtFscDosVlv_ClrSetDiaFlags
 *
 * Set or clear diagnostic flags atomically
 *
 * \param [in]   stDiagTstClr_u32    diagnostic flags if the diagnostic status shall be cleared
 *               stDiagTst_u32       diagnostic flags if the diagnostic status shall not be cleared
 *               idxSig_u8           signal index
 **********************************************************************************************************************
 */
static void rba_IoExtFscDosVlv_ClrSetDiaFlags ( uint32 stDiagTstClr_u32, uint32 stDiagTst_u32, uint8 idxSig_u8 )
{
    /* Use pointers to minimize interrupt lock */
    boolean *stClrFlags_pb = &(rba_IoExtFscDosVlv_stDosVlvClrFlags_ab[idxSig_u8]);
    uint32 *stDiagTst_pu32 = &(rba_IoExtFscDosVlv_stDiagTst_au32[idxSig_u8]);

    SchM_Enter_rba_IoExtFscDosVlv_Diag();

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

    SchM_Exit_rba_IoExtFscDosVlv_Diag();
}

#define RBA_IOEXTFSCDOSVLV_STOP_SEC_CODE
#include "rba_IoExtFscDosVlv_MemMap.h"

#endif /* RBA_IOEXTFSCDOSVLV_CFG_MODULE_ACTIVE */

/*! @} */
