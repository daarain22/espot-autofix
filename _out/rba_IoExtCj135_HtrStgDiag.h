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

/*!
 * \rba_comp rba_IoExtCj135
 *  @{
 */

#ifndef RBA_IOEXTCJ135_HTRSTGDIAG_H
#define RBA_IOEXTCJ135_HTRSTGDIAG_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
 */

#include "rba_IoExtCj135.h"

/*
 **********************************************************************************************************************
 * Generated Includes
 **********************************************************************************************************************
 */

#define RBA_IOEXTCJ135_CFG_STANDARD_DIAG        STD_ON

#include "rba_IoExtCj950.h"

#if (   (!defined(RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION))                                  \
     || (RBA_IOEXTCJ950_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MAJOR_VERSION) \
    )
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (   (!defined(RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION))                                  \
     || (RBA_IOEXTCJ950_AR_RELEASE_MINOR_VERSION != RBA_IOEXTCJ135_AR_RELEASE_MINOR_VERSION) \
    )
# error "AUTOSAR minor version undefined or mismatched"
#endif


/*
 **********************************************************************************************************************
 * Macros / Defines
 **********************************************************************************************************************
 */

/*
 **********************************************************************************************************************
 * Defines for Heater Diagnosis and Test pulse length
 **********************************************************************************************************************
 */

#define RBA_IOEXTCJ135_TEST_PULSE_REQUEST    0x10000000uL
#define RBA_IOEXTCJ135_TEST_PULSE_RUNNING    0x20000000uL
#define RBA_IOEXTCJ135_TEST_PULSE_FINISHED   0x40000000uL
#define RBA_IOEXTCJ135_DIAG_NEWDATA          0X80000000uL
#define RBA_IOEXTCJ135_SET_ALL_NULL_MSK      0x0000000FuL
#define RBA_IOEXTCJ135_SET_TEST_FLAGS_MSK    0x00000F00uL
#define RBA_IOEXTCJ135_MIN_HIGH              (uint32) 250
#define RBA_IOEXTCJ135_MIN_LOW               (uint32) 250
#define RBA_IOEXTCJ135_TEST_FLAGS_POS        (uint32) 8
#define RBA_IOEXTCJ135_DEBOUNCING            (uint8)  5


/* MR12 RULE 1.3,5.2 VIOLATION: String to long but is given by IoDiagPs rules */
#define rba_IoExtCj135Conf_rba_IoExtCj135_SignalCdrv_rba_IoExtCj135_HtrCtrl0 0

/*
 **********************************************************************************************************************
 * Typedefs (power stage diagnosis data)
 **********************************************************************************************************************
 */

typedef struct
{
    uint32  stgDiagDataStored_u32;    /* accumulated error information from the power stage                           */
    uint32  stgDiagDataTested_u32;    /* calculated tested flags                                                      */
    uint32  stgDiagDataLocal_u32;     /* diagnosis information to be passed to power stage diag functions             */
    boolean stgDiagDataRead_b;        /* diag data read indicator is set if data has been read                        */
    boolean stgDiagDataClear_b;       /* diag data internal clear request                                             */
    uint8   stgDiagDataCntDeb_u8;     /* debounce counter for debouncing set tested flags                             */
} rba_IoExtCj135_StgDiagData_tst;

/**
 **********************************************************************************************************************
 * Variable declarations
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

extern VAR(rba_IoExtCj135_StgDiagData_tst, RBA_IOEXTCJ135_VAR)   rba_IoExtCj135_StgDiagData_ast[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H


#define  RBA_IOEXTCJ135_START_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

extern VAR(uint32, RBA_IOEXTCJ135_VAR) rba_IoExtCj135_DiagInfo_au32[RBA_IOEXTCJ135_MAX_NUM_DEV];

#define  RBA_IOEXTCJ135_STOP_SEC_VAR_CLEARED_32
#include RBA_IOEXTCJ135_MEMMAP_H

/**
 **********************************************************************************************************************
 * Const declarations
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

extern CONST(rba_IoDiagPs_DeviceInterfaceCdrv_tst, RBA_IOEXTCJ135_CONST) rba_IoExtCj135_Cdrv_st;

#define  RBA_IOEXTCJ135_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTCJ135_MEMMAP_H

/*
 **********************************************************************************************************************
 * Generated Callback function declarations
 **********************************************************************************************************************
 */

#define  RBA_IOEXTCJ135_START_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

extern FUNC(void, RBA_IOEXTCJ135_CODE) rba_IoExtCj135_DiagCallback_Dev0(void);


#define  RBA_IOEXTCJ135_STOP_SEC_CODE
#include RBA_IOEXTCJ135_MEMMAP_H

/* RBA_IOEXTCJ135_HTRSTGDIAG_H */
#endif

/*! @} */

