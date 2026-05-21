/*<RBHead>
 *************************************************************************
 *                                                                       *
 *                      ROBERT BOSCH GMBH                                *
 *                          STUTTGART                                    *
 *                                                                       *
 *          Alle Rechte vorbehalten - All rights reserved                *
 *                                                                       *
 *************************************************************************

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
 * $Generated_:$
 *************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 *
 *************************************************************************
 * List Of Changes
 *
 * $History$
 *
 *************************************************************************
 </RBHead>*/

#ifndef _EPM_INI_PROT_H
#define _EPM_INI_PROT_H

/**
 ***************************************************************************************************
 * \moduledescription
 *  public interface of EPM Hardware Encapsulation
 *
 * \scope
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Includes
 ***************************************************************************************************
 */

/*
 ***************************************************************************************************
 * Defines
 ***************************************************************************************************
 */


/*
 ***************************************************************************************************
 * Type definition
 ***************************************************************************************************
 */
typedef enum
{
    EMPTY_ID,                   // 0
    EPM_INI_ID,                 // 1
    EPM_OPMODE_ID,              // 2
    EPM_SPD_ID,                 // 3
    ENGDA_NENGREV_ID,           // 4
    EPM_AXISPOINTS_ID,          // 5
    EPM_HE_ID,                  // 6
    EPM_OUT_ID,                 // 7
    EPM_SPDGRD_ID,              // 8
    EPM_SPDOUT_ID,              // 9
    EPM_SPDPLAUS_ID,            // 10
    EPM_SWADP_ID,               // 11
    EPM_TRACE_ID,               // 12
    ENGSPD_DD_ID,               // 13
    HT2KTTD_ID,                 // 14
    EPMBCA_TSTINJ_ID,           // 15
    EPMBCR_DYN_ID,              // 16
    EPMBCR_INTRCO_ID,           // 17
    EPMBCR_PLAUS_ID,            // 18
    EPMBCR_POS_ID,              // 19
    EPMCAS_ADAP_ID,             // 20
    EPMCAS_DIAG_ID,             // 21
    EPMCAS_MEAS_ID,             // 22
    EPMCAS_MON_ID,              // 23
    EPMCAS_OFSDIAG_ID,          // 24
    EPMCAS_OUT_ID,              // 25
    EPMCAS_SEG_ID,              // 26
    EPMCRS_DIAG_ID,             // 27
    EPMCRS_DIAGSYNCLOST_ID,     // 28
    EPMCRS_DIAGSYNCINJLOST_ID,  // 29
    EPMCRS_MON_ID,              // 30
    EPMCRS_PLAUS_ID,            // 31
    EPMCRS_REVCNT_ID,           // 32
    EPMCRS_SEG_ID,              // 33
    EPM_CUSTADP_ID,             // 34
    EPMERR_TRACE_ID,            // 35
    EPMERT_SEG_ID,              // 36
    EPMRRS_AGDETECT_ID,         // 37
    EPMRRS_PREDICT_ID,          // 38
    EPMRRS_STALLDETECT_ID,      // 39
    EPMRRS_STOPDETECT_ID,       // 40
    EPMSEQ_EVEHNDLR_ID,         // 41
    EPMSEQ_STATEMN_ID,          // 42
    EPMSPC_DIAGCAS_ID,          // 43
    EPMSPC_DIAGCRS_ID,          // 44
    EPMSRV_LIB_ID,              // 45
    EPMSYN_CAMSFTPST_ID,        // 46
    EPMSYN_CASPOS_ID,           // 47
    EPMSYN_CO_ID,               // 48
    EPMSYN_CPP_ID,              // 49
    EPMSYN_CRKSFTPAT_ID,        // 50
    EPMSYN_CRKSFTTOOTHT_ID,     // 51
    EPMSYN_CRSPOS_ID,           // 52
    EPMSYN_DBLLGN_ID,           // 53
    EPMSYN_INJRLS_ID,           // 54
    EPMSYN_INTKMNFLDP_ID,       // 55
    EPMSYN_TESTINJ_ID,          // 56
    EPMTDC_ADAP_ID,             // 57
    EPMTDC_CTL_ID,              // 58
    EPMHWE_FIL_ID,              // 59
    EPMHWE_INI_ID,              // 60
    EPMHWE_SRV_ID,              // 61
    EPMHAGCLK_GEN_ID,           // 62
    EPMHAGCLK_TRIGEVE_ID,       // 63
    EPMHCAS_DELAY_ID,           // 64
    EPMHCAS_INTERFACE_ID,       // 65
    EPMHCAS_SIGBUF_ID,          // 66
    EPMHCAS_SIGEVAL_ID,         // 67
    EPMHCRS_DIREVLN_ID,         // 68
    EPMHCRS_DYNPLAUS_ID,        // 69
    EPMHCRS_INTERFACE_ID,       // 70
    EPMHCRS_SAMPLING_ID,        // 71
    EPMHCRS_SIGBUF_ID,          // 72
    EPMHCRS_SIGEVAL_ID,         // 73
    EPMHCRS_STMAC_ID,           // 74
    EPMHERT_SIGBUF_ID,          // 75
    EPMHERT_SIGEVAL_ID,         // 76
    EPMHINT_INTGEN_ID,          // 77
    EPMHSPC_CHECK_ID,           // 78
    EPMHAGCLK_TRIG_ID            // 79
}Epm_ModId_t;

enum Epm_SensTypCrS_t
{
    DGI,
    STD
};


typedef enum
{
    EPM_CAS1_ID,
    EPM_CAS2_ID,
    EPM_CAS3_ID,
    EPM_CAS4_ID,
    EPM_CRS_ID,
    EPM_CRS_ADD_ID,
    EPM_MAX_ID
}Epm_SigId_t;

/*
 ***************************************************************************************************
 * Variables
 ***************************************************************************************************
 */


__PRAGMA_USE__epm__nsync__RAM__x8__START
extern uint8 Epm_numCylInt;
__PRAGMA_USE__epm__nsync__RAM__x8__END


/*
 ***************************************************************************************************
 * Prototypes
 ***************************************************************************************************
 */



/* _EPM_INI_PROT_H */
#endif
