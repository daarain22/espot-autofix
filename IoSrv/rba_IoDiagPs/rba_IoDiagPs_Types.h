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
***********************************************************************************************************************
*! \rba_comp rba_IoDiagPs
*! @{
***********************************************************************************************************************
*/
#ifndef RBA_IODIAGPS_TYPES_H
#define RBA_IODIAGPS_TYPES_H


/*
 **********************************************************************************************************************
 * Type definitions
 **********************************************************************************************************************
*/

/** Device descriptor for signals types Dio and Pwm */
typedef struct
{
    /** function ptr to GetDiagInfo */
    P2FUNC(Std_ReturnType, RBA_IODIAGPS_APPL_CODE, GetDiagInfo_pfct) (uint16 idSignal_u16, uint32 *stDiagInfo_pu32);
    /** function ptr to TestImpulse start */
    P2FUNC(Std_ReturnType, RBA_IODIAGPS_APPL_CODE, TstImp_pfct) (uint16 idSignal_u16);
    /** function ptr to activate/deactivate diagnosis current*/
    P2FUNC(Std_ReturnType, RBA_IODIAGPS_APPL_CODE, CfgDiagCrnt_pfct) (uint16 idSignal_u16, uint8 stDiagCrnt_u8);

} rba_IoDiagPs_DeviceInterface_tst;

typedef rba_IoDiagPs_DeviceInterface_tst rba_IoDiagPs_DeviceInterfaceDio_tst;
typedef rba_IoDiagPs_DeviceInterface_tst rba_IoDiagPs_DeviceInterfacePwm_tst;


/** Type for identifying complex signals (Cdrv) on device level */
typedef uint16 rba_IoDiagPs_idCdrvSignal_tu16;

/** Device descriptor for Cdrv signals */
typedef struct
{
    /** function ptr to GetDiagInfo */
    P2FUNC(Std_ReturnType, RBA_IODIAGPS_APPL_CODE, GetDiagInfo_cfp) (rba_IoDiagPs_idCdrvSignal_tu16 idSignal_u16,
                                                                     uint32 *stDiagInfo_pu32);
    /** function ptr to TestImpulse start */
    P2FUNC(Std_ReturnType, RBA_IODIAGPS_APPL_CODE, TstImp_cfp) (rba_IoDiagPs_idCdrvSignal_tu16 idSignal_u16);
} rba_IoDiagPs_DeviceInterfaceCdrv_tst;


/*
 **********************************************************************************************************************
 * Type definitions - types used for configuration data storage and run time values
 **********************************************************************************************************************
*/

/** ExeElecDiag signal states
 * :CAUTION: Sequence matters!! DON'T CHANGE SEQUENCE - used for fault priority
 * Fault priority for signal state
 *
 * Priority high
 * |
 * |        Permanent fault
 * |        Healing fault
 * |        Preliminary fault
 * |        No Fault
 * +-----------------------
 * Priority low
 */
typedef enum
{
    RBA_IODIAGPS_SIGSTATE_NOTEST_E = 0, /**< Signal is not tested */
    RBA_IODIAGPS_SIGSTATE_WAITSTATE_E,  /**< Signal wait state */
    RBA_IODIAGPS_SIGSTATE_NOFAULT_E,    /**< All faults are tested and no fault detected */
    RBA_IODIAGPS_SIGSTATE_PREFAULT_E,   /**< Signal has one preleminary specific fault */
    RBA_IODIAGPS_SIGSTATE_HEALFAULT_E,  /**< Signal has one healing specific fault */
    RBA_IODIAGPS_SIGSTATE_FAULT_E       /**< Signal has one specific fault */
} rba_IoDiagPs_stSigState_ten;

/** Test pulse states */
typedef enum
{
    RBA_IODIAGPS_TSTPLS_NO_E = 0,       /**< No test pulse */
    RBA_IODIAGPS_TSTPLS_RQSTD_E,        /**< Test pulse is requested by diagnostic service */
    RBA_IODIAGPS_TSTPLS_RUN_E,          /**< Test pulse running */
    RBA_IODIAGPS_TSTPLS_FNSHD_E,        /**< Test pulse finished */
    RBA_IODIAGPS_TSTPLS_RETRGRD_E       /**< Test pulse is re-triggered */
} rba_IoDiagPs_stTstPlsState_ten;

/** Workspace for rba_IoDiagPs_ExeElecDiag */
typedef struct
{
    uint32 cstLstPsInfo_u32;           /**< Last read error info from power stage output */
    /* following elements are for debugging purposes */
    uint16 cntrTestImpExed_u16;        /**< Counter for executed testpulses (finished flag was set) */
    uint16 cntrTestImpRqsted_u16;      /**< Counter for requested testpulses */
    uint8  cntrTstPlsNotFinished_u8;   /**< Counter for rasters a requested testpulse is not finished */
    uint8  cntrRprtScg_u8;             /**< Counter for SCG DEM report sent */
    uint8  cntrRprtScb_u8;             /**< Counter for SCB DEM report sent */
    uint8  cntrRprtOl_u8;              /**< Counter for OL DEM report sent */
    uint8  cntrRprtOt_u8;              /**< Counter for OT DEM report sent */
    /* end of elements for debugging purposes */
    rba_IoDiagPs_stSigState_ten    stMainState_en;       /**< State of internal signal state machine */
    rba_IoDiagPs_stTstPlsState_ten stTestPulseState_en;  /**< State of internal testpulse state machine */
    uint8  stRtSigFctChg_u8;           /**< Signal configuration: diagnosis, DEM report, test pulse */
    uint8  stRtErrDemRprtDeactvn_u8;   /**< Dem report activation / deactivation for errors */
    uint8  stRtErrTestImpDeactvn_u8;   /**< Testpulse activation / deactivation for errors */
    uint8  stTimeBtwTstPls_u8;         /**< Time between testpulses */
} rba_IoDiagPs_SigVal_tst;


/** Diagnostic signal configuration class for Dio and Pwm signals */
typedef struct
{
    /** Device Interface to the functions GetErrorInfo, TestImpulse start and ClearErr */
    CONSTP2CONST(rba_IoDiagPs_DeviceInterface_tst, AUTOMATIC, RBA_IODIAGPS_APPL_CONST) adrDevIf_cpcst;

    const uint16 idIoExtSig_cu16; /**< Signal identification for lower level SW IoExt */

    const Dem_EventIdType idxDemEventIdSCG_cu16; /**< DEM event id for SCG */
    const Dem_EventIdType idxDemEventIdSCB_cu16; /**< DEM event id for SCB */
    const Dem_EventIdType idxDemEventIdOL_cu16;  /**< DEM event id for OL */
    const Dem_EventIdType idxDemEventIdOT_cu16;  /**< DEM event id for OT */

    const uint8 stCfgStFlgs_cu8; /**< Configuration flags */
} rba_IoDiagPs_SigCfg_tst;

/** Diagnostic signal configuration class for Cdrv signals */
typedef struct
{
    /** Device Interface to the functions GetErrorInfo, TestImpulse start and ClearErr */
    CONSTP2CONST(rba_IoDiagPs_DeviceInterfaceCdrv_tst, AUTOMATIC, RBA_IODIAGPS_APPL_CONST) adrDevIf_cpcst;

    const uint16 idIoExtSig_cu16; /**< Signal identification for lower level SW IoExt */

    const Dem_EventIdType idxDemEventIdSCG_cu16; /**< DEM event id for SCG */
    const Dem_EventIdType idxDemEventIdSCB_cu16; /**< DEM event id for SCB */
    const Dem_EventIdType idxDemEventIdOL_cu16;  /**< DEM event id for OL */
    const Dem_EventIdType idxDemEventIdOT_cu16;  /**< DEM event id for OT */

    const uint8 stCfgStFlgs_cu8; /**< Configuration flags */
} rba_IoDiagPs_SigCfgCdrv_tst;

/** Type for defining one complete data set of post-build configuration */
typedef struct
{
    /** pointer to array with DIO signals */
    CONSTP2CONST(uint16, AUTOMATIC, RBA_IODIAGPS_APPL_CONST) dioSignalConfig_cpcau16;
    /** pointer to array with PWM signals */
    CONSTP2CONST(uint16, AUTOMATIC, RBA_IODIAGPS_APPL_CONST) pwmSignalConfig_cpcau16;
    /** pointer to array with Cdrv signals */
    CONSTP2CONST(uint16, AUTOMATIC, RBA_IODIAGPS_APPL_CONST) cdrvSignalConfig_cpcau16;
} rba_IoDiagPs_xPbConfig_tst;

/** Type for ID of post-build configuration set */
typedef uint8 rba_IoDiagPs_ConfigType;


#endif /* RBA_IODIAGPS_TYPES_H */

/*
*! @}
*/
