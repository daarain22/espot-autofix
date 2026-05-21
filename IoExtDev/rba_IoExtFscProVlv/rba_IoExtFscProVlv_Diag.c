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
 *  Bit masks for diagnostic status
 **********************************************************************************************************************
 */
#define RBA_IOEXTFSCPROVLV_SRB_HSON_OK (\
    (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDHS   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATLS   |\
    (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCHSLS    | (uint32)RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG  |\
    (uint32)RBA_IOSIGFSC_DIAG_TSTD_HSONTOUT)

#define RBA_IOEXTFSCPROVLV_SRB_HSOFF_OK (\
    (uint32)RBA_IOSIGFSC_DIAG_TSTD_OL        | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATLS   |\
    (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATHS   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG  |\
    (uint32)RBA_IOSIGFSC_DIAG_TSTD_HSOFFTOUT)

#define RBA_IOEXTFSCPROVLV_SRB_LSOFF_OK (\
    (uint32)RBA_IOSIGFSC_DIAG_TSTD_OL        | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDLS   |\
    (uint32)RBA_IOSIGFSC_DIAG_TSTD_LSOFFDIAG)

#define RBA_IOEXTFSCPROVLV_SRB_IDLEDIAG_OK (\
    (uint32)RBA_IOSIGFSC_DIAG_TSTD_BIASDIAG  | (uint32)RBA_IOSIGFSC_DIAG_TSTD_OL        |\
    (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGND     | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDLS   |\
    (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDHS   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBAT     |\
    (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATLS   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATHS)

#define RBA_IOEXTFSCPROVLV_SRB_IDLEDIAG_SCG (\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_SCGND      | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGND     |\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_BIASDIAG   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_BIASDIAG)

#define RBA_IOEXTFSCPROVLV_SRB_IDLEDIAG_SCB (\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_SCBAT      | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBAT     |\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_BIASDIAG   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_BIASDIAG)

#define RBA_IOEXTFSCPROVLV_SRB_IDLEDIAG_OL (\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_OL         | (uint32)RBA_IOSIGFSC_DIAG_TSTD_OL        |\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_BIASDIAG   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_BIASDIAG)

#define RBA_IOEXTFSCPROVLV_SRB_LSOFFDIAG_SCGLS (\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_SCGNDLS    | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDLS   |\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_LSOFFDIAG  | (uint32)RBA_IOSIGFSC_DIAG_TSTD_LSOFFDIAG)

#define RBA_IOEXTFSCPROVLV_SRB_AUTODIAG_SCGHS (\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_SCGNDHS    | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCGNDHS   |\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_AUTODIAG   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG)

#define RBA_IOEXTFSCPROVLV_SRB_AUTODIAG_SCBLS (\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_SCBATLS    | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATLS   |\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_AUTODIAG   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG)

#define RBA_IOEXTFSCPROVLV_SRB_AUTODIAG_SCBHS (\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_SCBATHS    | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCBATHS   |\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_AUTODIAG   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG)

#define RBA_IOEXTFSCPROVLV_SRB_AUTODIAG_OL (\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_OL         | (uint32)RBA_IOSIGFSC_DIAG_TSTD_OL        |\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_AUTODIAG   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG)

#define RBA_IOEXTFSCPROVLV_SRB_AUTODIAG_SCHSLS (\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_SCHSLS     | (uint32)RBA_IOSIGFSC_DIAG_TSTD_SCHSLS    |\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_AUTODIAG   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_AUTODIAG)

#define RBA_IOEXTFSCPROVLV_SRB_HSONTO (\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_HSONTOUT   | (uint32)RBA_IOSIGFSC_DIAG_TSTD_HSONTOUT)

#define RBA_IOEXTFSCPROVLV_SRB_HSOFFTO (\
    (uint32)RBA_IOSIGFSC_DIAG_FLT_HSOFFTOUT  | (uint32)RBA_IOSIGFSC_DIAG_TSTD_HSOFFTOUT)

#define RBA_IOEXTFSCPROVLV_SRB_MEASMTDONE 0


#define RBA_IOEXTFSCPROVLV_START_SEC_CONST_32
#include "rba_IoExtFscProVlv_MemMap.h"
/* Diagnostic bits to be set for each status register bit */
/* Array index = bit position in status register */
static const uint32 rba_IoExtFscProVlv_xDiagBits_cau32[16] =
{
    RBA_IOEXTFSCPROVLV_SRB_HSON_OK,         // 0x0001
    RBA_IOEXTFSCPROVLV_SRB_HSOFF_OK,        // 0x0002
    RBA_IOEXTFSCPROVLV_SRB_LSOFF_OK,        // 0x0004
    RBA_IOEXTFSCPROVLV_SRB_IDLEDIAG_OK,     // 0x0008
    RBA_IOEXTFSCPROVLV_SRB_IDLEDIAG_SCG,    // 0x0010
    RBA_IOEXTFSCPROVLV_SRB_IDLEDIAG_SCB,    // 0x0020
    RBA_IOEXTFSCPROVLV_SRB_IDLEDIAG_OL,     // 0x0040
    RBA_IOEXTFSCPROVLV_SRB_LSOFFDIAG_SCGLS, // 0x0080
    RBA_IOEXTFSCPROVLV_SRB_AUTODIAG_SCGHS,  // 0x0100
    RBA_IOEXTFSCPROVLV_SRB_AUTODIAG_SCBLS,  // 0x0200
    RBA_IOEXTFSCPROVLV_SRB_AUTODIAG_SCBHS,  // 0x0400
    RBA_IOEXTFSCPROVLV_SRB_AUTODIAG_OL,     // 0x0800
    RBA_IOEXTFSCPROVLV_SRB_AUTODIAG_SCHSLS, // 0x1000
    RBA_IOEXTFSCPROVLV_SRB_HSONTO,          // 0x2000
    RBA_IOEXTFSCPROVLV_SRB_HSOFFTO,         // 0x4000
    RBA_IOEXTFSCPROVLV_SRB_MEASMTDONE       // 0x8000
};
#define RBA_IOEXTFSCPROVLV_STOP_SEC_CONST_32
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
 * \brief   Read and clear the tested and fault flags for a specific signal
 *
 * \param [in]   idxSigAlias_u8 Index of signal alias
 * \param [out]  xDest_pu32     Destination pointer for diagnostic flags
 *
 * \retval  E_NOT_OK            Diagnostic flags could not be provided
 * \retval  E_OK                Diagnostic flags available
 **********************************************************************************************************************
*/
Std_ReturnType rba_IoExtFscProVlv_GetDiagFlags(uint8 idxSigAlias_u8, uint32 * xDest_pu32)
{
    uint8 idxSig_u8;                        /* Internal signal index */
    Std_ReturnType  retValue_u8 = E_NOT_OK; /* Return value */

    if(xDest_pu32 != NULL_PTR)
    {
        /* Make sure we are initialized */
        retValue_u8 = rba_IoExtFscProVlv_IsStateReady();

        if(retValue_u8 == E_OK)
        {
            /* Get internal signal index */
            idxSig_u8 = rba_IoExtFscProVlv_GetSigIdx(idxSigAlias_u8);
            if(idxSig_u8 < rba_IoExtFscProVlv_numSig_u8)
            {
                uint8_least  xBitPos_qu8 = 0;   /* Bit position in status register */
                uint16_least xStatusReg_qu16;   /* Content of status register */
                uint32       stDiagTst_u32;     /* Diagnostic bits */

                /* Read and reset status register bits and the diagnosis flags of the signal atomically */
                uint16 * xStatusReg_pu16 = &rba_IoExtFscProVlv_xStatusReg_au16[idxSig_u8];
                uint32 * stDiagTst_pu32  = &rba_IoExtFscProVlv_stDiagTst_u32[idxSig_u8];
                SchM_Enter_rba_IoExtFscProVlv_Diag();
                xStatusReg_qu16 = *xStatusReg_pu16;
                stDiagTst_u32  = *stDiagTst_pu32;
                *xStatusReg_pu16 = 0;
                *stDiagTst_pu32  = 0;
                SchM_Exit_rba_IoExtFscProVlv_Diag();

                /* Loop through set status register bits */
                while(xStatusReg_qu16 != 0u)
                {
                    /* Check if status register is set */
                    if((xStatusReg_qu16 & 1u) != 0u)
                    {
                        /* Set related diagnostic flags */
                        stDiagTst_u32 |= rba_IoExtFscProVlv_xDiagBits_cau32[xBitPos_qu8];
                    }
                    /* Continue with next status register bit */
                    xBitPos_qu8++;
                    xStatusReg_qu16 >>= 1u;
                }

                /* Write diagnostic flags to destination */
                *xDest_pu32 = stDiagTst_u32;
            }
            else
            {
                retValue_u8 = E_NOT_OK;
            }
        }
    }
    return retValue_u8;
}

/*!
 **********************************************************************************************************************
 * \brief This function is used to read and clear the common errors for the given signal.
 *
 * \param [in]  idxSigAlias_u8  Index of signal alias
 * \param [out] xDest_pu32      Destination pointer for common error bis:
 *                              Bit  0 to bit 15: 16 bit common errors from rba_IoExtFscSrv
 *                              Bit 16 to bit 32: ProVlv specific errors
 *
 * \retval  E_NOT_OK            Error bits could not be provided
 * \retval  E_OK                Error bits available
 **********************************************************************************************************************
*/
Std_ReturnType rba_IoExtFscProVlv_GetCErr(uint8 idxSigAlias_u8, uint32 * xDest_pu32)
{
    uint32 *        stCommErr_pu32;         /* Pointer to component specific common error bits */
    uint32          stCommErr_u32;          /* Component specific common error bits */
    uint32          stCerrDev_u32;          /* Device specific common error bits */
    uint8           idxSig_u8;              /* Internal signal index */
    Std_ReturnType  retValue_u8 = E_NOT_OK; /* Return value */

    if(xDest_pu32 != NULL_PTR)
    {
        /* Make sure we are initialized */
        retValue_u8 = rba_IoExtFscProVlv_IsStateReady();
        if(retValue_u8 == E_OK)
        {
            /* Get internal signal index */
            idxSig_u8 = rba_IoExtFscProVlv_GetSigIdx(idxSigAlias_u8);

            /* Fetch device specific error bits from FscSrv */
            switch(idxSig_u8)
            {
                case 0u:
                {
                    retValue_u8 = rba_IoExtFscSrv_GetDiag(PROVLV_0_CERR, &stCerrDev_u32);
                    break;
                }
#ifdef RBA_IOEXTFSCSRV_GETDIAG_PROVLV_1_CERR
                case 1u:
                {
                    retValue_u8 = rba_IoExtFscSrv_GetDiag(PROVLV_1_CERR, &stCerrDev_u32);
                    break;
                }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_PROVLV_2_CERR
                case 2u:
                {
                    retValue_u8 = rba_IoExtFscSrv_GetDiag(PROVLV_2_CERR, &stCerrDev_u32);
                    break;
                }
#endif
#ifdef RBA_IOEXTFSCSRV_GETDIAG_PROVLV_3_CERR
                case 3u:
                {
                    retValue_u8 = rba_IoExtFscSrv_GetDiag(PROVLV_3_CERR, &stCerrDev_u32);
                    break;
                }
#endif
                default:
                {
                    retValue_u8 = E_NOT_OK;
                    break;
                }
            }

            if(retValue_u8 == E_OK)
            {
                /* Read and reset component specific common error bits atomically */
                stCommErr_pu32 = &(rba_IoExtFscProVlv_stCommErrSig_au32[idxSig_u8]);
                SchM_Enter_rba_IoExtFscProVlv_CommonError();
                stCommErr_u32 = *stCommErr_pu32;
                *stCommErr_pu32 = 0;
                SchM_Exit_rba_IoExtFscProVlv_CommonError();

                /* Output device specific and component specific common error bits */
                *xDest_pu32 = stCerrDev_u32 | stCommErr_u32;
            }
        }
    }

    return retValue_u8;
}

#define RBA_IOEXTFSCPROVLV_STOP_SEC_CODE
#include "rba_IoExtFscProVlv_MemMap.h"

#endif /* RBA_IOEXTFSCPROVLV_CFG_MODULE_ACTIVE */
