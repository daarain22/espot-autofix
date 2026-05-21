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
 *! \rba_comp rba_IoDiagPwr
 *! @{
 **********************************************************************************************************************
*/
#ifndef RBA_IODIAGPWR_TYPES_H
#define RBA_IODIAGPWR_TYPES_H

/*
 **********************************************************************************************************************
 * Includes
 **********************************************************************************************************************
*/
#include "Dem.h"
#if (!defined(DEM_AR_RELEASE_MAJOR_VERSION) || \
    (DEM_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPWR_AR_RELEASE_MAJOR_VERSION))
# error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(DEM_AR_RELEASE_MINOR_VERSION) || \
    (DEM_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPWR_AR_RELEASE_MINOR_VERSION))
# error "AUTOSAR minor version undefined or mismatched"
#endif

/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/
/** Device descriptor for Mrly device drivers */
typedef struct
{
    /** function ptr to GetDiagInfo */
    P2FUNC(Std_ReturnType, RBA_IODIAGPWR_APPL_CODE, GetDiagInfo_cpfct) (uint16 idSignal_u16, uint32 *stDiagInfo_pu32);
    /** function ptr to TestImpulse start */
    P2FUNC(Std_ReturnType, RBA_IODIAGPWR_APPL_CODE, TstImp_cpfct) (uint16 idSignal_u16);
} rba_IoDiagPwr_DeviceInterfaceMrly_tst;

/** Device descriptor for VltSply device drivers */
typedef struct
{
    /** function ptr to GetDiagInfo */
    P2FUNC(Std_ReturnType, RBA_IODIAGPWR_APPL_CODE, GetDiagInfo_cpfct) (uint16 idSignal_u16, uint32 *stDiagInfo_pu32);
} rba_IoDiagPwr_DeviceInterfaceVltSply_tst;


/** Diagnostic Mrly signal configuration class */
typedef struct
{
    /** Device interface Mrly to the functions GetErrorInfo and Test pulse request */
    CONSTP2CONST(rba_IoDiagPwr_DeviceInterfaceMrly_tst, AUTOMATIC, RBA_IODIAGPWR_APPL_CONST) adrDevIf_cpcst;

    const uint16 idIoExtSig_cu16; /**< Signal identification for lower level SW IoExt */

    const Dem_EventIdType idxDemEventIdSCG_cu16; /**< DEM event id for SCG */
    const Dem_EventIdType idxDemEventIdSCB_cu16; /**< DEM event id for SCB */
    const Dem_EventIdType idxDemEventIdOL_cu16;  /**< DEM event id for OL */

    const uint8 stCfgStFlgs_cu8; /**< Configuration flags */
} rba_IoDiagPwr_SigCfgMrly_tst;

/** Diagnostic VltSply signal configuration class */
typedef struct
{
    /** Device interface VltSply to the functions GetErrorInfo */
    CONSTP2CONST(rba_IoDiagPwr_DeviceInterfaceVltSply_tst, AUTOMATIC, RBA_IODIAGPWR_APPL_CONST) adrDevIf_cpcst;

    const uint16 idIoExtSig_cu16; /**< Signal identification for lower level SW IoExt */

    const Dem_EventIdType idxDemEventIdSCG_cu16;     /**< DEM event id for SCG */
    const Dem_EventIdType idxDemEventIdOV_cu16;      /**< DEM event id for OV */
    const Dem_EventIdType idxDemEventIdOT_cu16;      /**< DEM event id for OT */
    const Dem_EventIdType idxDemEventIdUV_cu16;      /**< DEM event id for UV */
    const Dem_EventIdType idxDemEventIdCollErr_cu16; /**< DEM event id for CollErr (summary alarm) */

    const uint8 stCfgStFlgs_cu8; /**< Configuration flags */
} rba_IoDiagPwr_SigCfgVltSply_tst;

/** Type for defining one complete data set of post-build configuration */
typedef struct
{
    /** pointer to array with MRLY signals  */
    CONSTP2CONST(uint16, AUTOMATIC, RBA_IODIAGPWR_APPL_CONST) mrlySignalConfig_cpcau16;
    /** pointer to array with VLTSPLY signals  */
    CONSTP2CONST(uint16, AUTOMATIC, RBA_IODIAGPWR_APPL_CONST) vltSplySignalConfig_cpcau16;
} rba_IoDiagPwr_xPbConfig_tst;

/** ExeElecDiag signal states
 * :CAUTION: Sequence matters!! DON'T CHANGE SEQUENCE - used for fault priority
 * Fault priority for signal state
 *
 * Priority low
 * |
 * |        No Fault
 * |        Preliminary fault
 * |        Healing fault
 * |        Permanent fault
 * V
 * Priority high
 */
typedef enum
{
    RBA_IODIAGPWR_SIGSTATE_NOTEST_E = 0, /**< Signal is not tested */
    RBA_IODIAGPWR_SIGSTATE_WAITSTATE_E,  /**< Signal wait state */
    RBA_IODIAGPWR_SIGSTATE_NOFAULT_E,    /**< All faults are tested and no fault detected */
    RBA_IODIAGPWR_SIGSTATE_PREFAULT_E,   /**< Signal has one preleminary specific fault */
    RBA_IODIAGPWR_SIGSTATE_HEALFAULT_E,  /**< Signal has one healing specific fault */
    RBA_IODIAGPWR_SIGSTATE_FAULT_E       /**< Signal has one specific fault */
} rba_IoDiagPwr_stSigState_ten;

/** Test pulse states */
typedef enum
{
    RBA_IODIAGPWR_TSTPLS_NO_E = 0,   /**< No test pulse */
    RBA_IODIAGPWR_TSTPLS_RQSTD_E,    /**< Test pulse is requested by diagnostic service */
    RBA_IODIAGPWR_TSTPLS_RUN_E,      /**< Test pulse running */
    RBA_IODIAGPWR_TSTPLS_FNSHD_E,    /**< Test pulse finished */
    RBA_IODIAGPWR_TSTPLS_TIMEOUT_E   /**< Test pulse not finished after 10 rasters */
} rba_IoDiagPwr_stTstPlsState_ten;

/** Workspace for rba_IoDiagPwr_ExeElecDiag Mrly */
typedef struct
{
    uint32   cstSumPwrInfo_u32;          /**< Accumulated diagnosis information */
    /* following elements are for debugging purposes */
    uint32   cstLstPwrInfo_u32;          /**< Last read error info from main relay device driver */
    uint16   cntrTstPlsExed_u16;         /**< Counter for executed testpulses (finished flag was set) */
    uint16   cntrTstPlsRqsted_u16;       /**< Counter for requested testpulses */
    uint8    cntrTstPlsNotFinished_u8;   /**< Counter for rasters a requested testpulse is not finished */
    uint8    cntrRprtScg_u8;             /**< Counter for SCG DEM report sent */
    uint8    cntrRprtScb_u8;             /**< Counter for SCB DEM report sent */
    uint8    cntrRprtOl_u8;              /**< Counter for OL DEM report sent */
    /* end of elements for debugging purposes */
    rba_IoDiagPwr_stSigState_ten    stMainState_u8;    /**< State of internal EvlDiag state machine */
    rba_IoDiagPwr_stTstPlsState_ten stTstPlsState_u8;  /**< State of internal EvlDiag test pulse state machine */
} rba_IoDiagPwr_SigValMrly_tst;

/** Workspace for rba_IoDiagPwr_ExeElecDiag VltSply */
typedef struct
{
    uint32   cstLstPwrInfo_u32;          /**< Last read error info from voltage supply device driver */
    /* following elements are for debugging purposes */
    uint8    cntrRprtScg_u8;             /**< Counter for SCG DEM report sent */
    uint8    cntrRprtOv_u8;              /**< Counter for OV DEM report sent */
    uint8    cntrRprtOt_u8;              /**< Counter for OT DEM report sent */
    uint8    cntrRprtUv_u8;              /**< Counter for UV DEM report sent */
    uint8    cntrRprtCollErr_u8;         /**< Counter for CollErr (summary alarm) DEM report sent */
    /* end of elements for debugging purposes */
    rba_IoDiagPwr_stSigState_ten stMainState_u8; /**< State of internal EvlDiag state machine */
} rba_IoDiagPwr_SigValVltSply_tst;


/** Type for ID of post-build configuration set */
typedef uint8 rba_IoDiagPwr_ConfigType;

#endif /* RBA_IODIAGPWR_TYPES_H */

/*
*! @}
*/
