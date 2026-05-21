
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

#ifndef RBA_IOEXTLIB_TYPES_H
#define RBA_IOEXTLIB_TYPES_H

/*
**********************************************************************************************************************
* Includes
**********************************************************************************************************************
*/
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_DIO
#include "rba_IoSigDio.h"
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION) || (RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION) || (RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

#ifdef RBA_IOEXTLIB_TESTEDFLAGS_HBR
#include "rba_IoSigHbr.h"
#if (!defined(RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION) || (RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MAJOR_VERSION))
    #error "AUTOSAR major version undefined or mismatched"
#endif
#if (!defined(RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION) || (RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION != RBA_IOEXTLIB_AR_RELEASE_MINOR_VERSION))
    #error "AUTOSAR minor version undefined or mismatched"
#endif
#endif

/*
**********************************************************************************************************************
* Timer
**********************************************************************************************************************
*/

typedef struct
{
    uint32                   timeRequest_u32;              /* requested timeout time                  */
    uint32                   timeFetch_u32;                /* time ticks when fetched                 */
    uint32                   actualUser_u32;               /* actual user of the timer                */
    void                     (*TimerCbkFunc_pfct)(void);   /* Callbackfunction of the Timer           */
} rba_IoExtLib_Timer_tst;

typedef struct
{
    rba_IoExtLib_Timer_tst  * Timer_past;               /* ptr to timer parameter                      */
    const uint32            * idxPrioLookUpTable_pcu32; /* LookUp Table with the index in the PrioTable*/
    uint32                  * PrioTable_pu32;           /* Priority Table                              */
    uint32                    nrMaxTimer_u32;           /* max used timer                              */
    uint32                    nrMaxSignals_u32;         /* max used signals                            */
} rba_IoExtLib_Pb_tst;

/*
**********************************************************************************************************************
* KeepAlive
**********************************************************************************************************************
*/

typedef struct
{
    Std_ReturnType (*rba_IoExtLib_IniFunc_pf)(boolean *stKeepAlive_pb);
} rba_IoExtLib_IniFunc_tst;

typedef struct
{
    Std_ReturnType (*rba_IoExtLib_DrvFunc_pf)(boolean *stKeepAlive_pb);
} rba_IoExtLib_DrvFunc_tst;

typedef struct
{
    Std_ReturnType (*KeepAliveFunction_pf)(boolean *stKeepAlive_pb);
} rba_IoExtLib_KeepAliveFunc_tst;

typedef enum
{
    RBA_IOEXTLIB_KEEPALIVE_READVALUE_E,
    RBA_IOEXTLIB_KEEPALIVE_INIT_E,
    RBA_IOEXTLIB_KEEPALIVE_DRIVE_E,
    RBA_IOEXTLIB_KEEPALIVE_WRITEINI_E,
    RBA_IOEXTLIB_KEEPALIVE_WRITEDRV_E
}rba_IoExtLib_KeepAliveState_ten;


typedef enum
{
    RBA_IOEXTLIB_KEEPALIVE_NVM_START_E,
    RBA_IOEXTLIB_KEEPALIVE_NVM_PENDING_E,
    RBA_IOEXTLIB_KEEPALIVE_NVM_DONE_E
}rba_IoExtLib_KeepAliveNvmState_ten;

typedef enum
{
    RBA_IOEXTLIB_KEEPALIVE_INI_E,
    RBA_IOEXTLIB_KEEPALIVE_DRV_E
}rba_IoExtLib_KeepAliveVariant_ten;

typedef struct
{
    uint32                    nrbDevFailure_u32;     /* Devices which have failure, each high bit represant a failure  */
    boolean                   flgNewDemFailure_b;    /* Flag indicate a device have a new failure                      */
} rba_IoExtLib_KeepAliveStatus_tst;



/*===================================================================================================================*/
/* tested flags*/
/*===================================================================================================================*/
/*-------------------------------------------------------------------------------------------------------------------*/
#define RBA_IOEXTLIB_UNDEFINED_DEVICETYPE 0xFFFFu
#define RBA_IOEXTLIB_UNDEFINED_DEVICE     0xFFFFu
#define RBA_IOEXTLIB_UNDEFINED_SIGNAL     0xFFFFu
#define RBA_IOEXTLIB_UNDEFINED_SIG_LEVEL  0xFFu
#define RBA_IOEXTLIB_UNUSED_SIG_LEVEL     RBA_IOEXTLIB_UNDEFINED_SIG_LEVEL
#define RBA_IOEXTLIB_INVALID_FLAGS        0xFFu

/*-------------------------------------------------------------------------------------------------------------------*/
/*...................................................................................................................*/
typedef enum
{
    RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E,
    RBA_IOEXTLIB_TSTDFLG_SIGTYPE_PWM_E,
    RBA_IOEXTLIB_TSTDFLG_SIGTYPE_HBR_E
}rba_IoExtLib_tstFlgSigType_ten;


/*...................................................................................................................*/
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_HBR
/* reuse of IoSigHbr-Types */
typedef rba_IoSigHbr_stHbrSigDir_ten   rba_IoExtLib_stHbrSigDir_ten;
typedef rba_IoSigHbr_stHbrDisable_ten  rba_IoExtLib_stHbrDisable_ten;
#endif




/*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
/* DIO */
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_DIO
typedef struct
{
    /* configured */
    const rba_IoSigDio_DeviceInterface_tst *dioInterface_pcst; /* for accessing DIO interfaces only          */
    uint8                          tstdFlgsSigActive_u8;       /* TestedFalgs for Active-Signal              */
    uint8                          tstdFlgsSigIdle_u8;         /* TestedFalgs for Idle-Signal                */
    uint32                         diagMinTimeSigActive_u32;   /* minimum time for diag High-Signal          */
    uint32                         diagMinTimeSigIdle_u32;     /* minimum time for diag Low-Signal           */
    /* runtime based */
    rba_IoSigDio_stSignal_ten      previousOutputState_en;     /* state of output from previous reading (DIO)*/
} rba_IoExtLib_TstdFlg_dio_st;
#endif
/*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
/* PWM */
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_PWM
typedef struct
{
    /* configured */
    uint8                          tstdFlgsSigActive_u8;       /* TestedFalgs for Active-Signal              */
    uint8                          tstdFlgsSigIdle_u8;         /* TestedFalgs for Idle-Signal                */
    uint8                          sigLevelActive_u8;          /* for PWM-Signals level of an active signal  */
    uint32                         diagMinTimeSigActive_u32;   /* minimum time for diag High-Signal          */
    uint32                         diagMinTimeSigIdle_u32;     /* minimum time for diag Low-Signal           */
    uint16                         mcuPwmSigId_u16;            /* IoMcuPwm-Signal-Id, used for snapShot-Fnct.*/
    /* runtime based */
    /* none */
} rba_IoExtLib_TstdFlg_pwm_st;
#endif
/*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
/* HBR */
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_HBR
typedef struct
{
    /* configured */
    const rba_IoSigHbr_DeviceInterface_tst *hbrInterface_pcst; /* for accessing HBR interfaces only          */
    uint8                          tstdFlgsSigFwdActive_u8;    /* TestedFalgs for Active-Signal Forward Dir. */
    uint8                          tstdFlgsSigFwdIdle_u8;      /* TestedFalgs for Idle-Signal   Forward Dir. */
    uint8                          tstdFlgsSigRevActive_u8;    /* TestedFalgs for Active-Signal Reverse Dir. */
    uint8                          tstdFlgsSigRevIdle_u8;      /* TestedFalgs for Idle-Signal   Reverse Dir. */
    uint32                         diagMinTimeSigFwdActive_u32;/* minimum time for diag High-Signal Fwd. Dir.*/
    uint32                         diagMinTimeSigFwdIdle_u32;  /* minimum time for diag Low-Signal  Fwd. Dir.*/
    uint32                         diagMinTimeSigRevActive_u32;/* minimum time for diag High-Signal Fwd. Dir.*/
    uint32                         diagMinTimeSigRevIdle_u32;  /* minimum time for diag Low-Signal  Fwd. Dir.*/
    uint16                         mcuPwmSigId_u16;            /* IoMcuPwm-Signal-Id, used for snapShot-Fnct.*/
    /* runtime based */
    rba_IoExtLib_stHbrSigDir_ten   previousHbrSigDirState_en;  /* previous state of Hbr-Signal-Direction     */
    rba_IoExtLib_stHbrDisable_ten  previousHbrDisableState_en; /* previous state of Hbr-Disable              */
} rba_IoExtLib_TstdFlg_hbr_st;
#endif


typedef union
{
    /*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
    /* DIO */
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_DIO
    rba_IoExtLib_TstdFlg_dio_st  dio_st;
#endif
/*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
/* PWM */
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_PWM
    rba_IoExtLib_TstdFlg_pwm_st  pwm_st;
#endif
/*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
/* HBR */
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_HBR
    rba_IoExtLib_TstdFlg_hbr_st  hbr_st;
#endif
}rba_IoExtLib_TstdFlg_data_un;



/*...................................................................................................................*/
/* MISRA RULE 18.4 VIOLATION: Usage of the union is required and well established. */
typedef struct
{
    /*. . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .*/
    /* general */
    /* configured */
    uint16                             extLibSigId_u16;                /* device unique extLib signal-id             */
    uint16                             ddrvSigId_u16;                  /* device driver signal-id                    */
    rba_IoExtLib_tstFlgSigType_ten     sigType_en;                     /* signal type DIO | PWM | HBR                */
    /* runtime based */
    uint8                              tstdFlgs_u8;                    /* tested flags of current measurement-window */
    uint8                              tstdFlgsAccumulated_u8;         /* tested flags since last ReadFlags-Call     */
    uint32                             timeStamp_u32;                  /* tick based time stamp of measurement-start */
    rba_IoExtLib_TstdFlg_data_un       sigType_un;
} rba_IoExtLib_TstdFlg_Signal_tst;

/*-------------------------------------------------------------------------------------------------------------------*/
typedef enum
{
    RBA_IOEXTLIB_TSTDFLG_MEAS_INIT_E,
    RBA_IOEXTLIB_TSTDFLG_MEAS_IDLE_E,
    RBA_IOEXTLIB_TSTDFLG_MEAS_ACTIVE_E
}rba_IoExtLib_tstFlgMeasuremState_ten;

typedef struct
{
    rba_IoExtLib_tstFlgMeasuremState_ten measurementState_en;  /* state of measurement INIT/IDLE/ACTIVE      */
    uint16                               numbOfSignals_u16;    /* number of signals                          */
    rba_IoExtLib_TstdFlg_Signal_tst      * signals_past;       /* ptr to array with signal data              */
} rba_IoExtLib_TstdFlg_Device_tst;


/*-------------------------------------------------------------------------------------------------------------------*/
typedef struct
{
    const uint16                   devId_cu16;    /* id of device to which it is mapped to (inside a config set) */
} rba_IoExtLib_TstdFlg_DevIdMap_tst;
#define RBA_IOEXTLIB_TSTDFLGDEVIDMAP_T_NULL     RBA_IOEXTLIB_UNDEFINED_DEVICE

/*-------------------------------------------------------------------------------------------------------------------*/
typedef struct
{
    const uint16                            devId_cu16;        /* id of device on which the signal is hosted */
    const uint16                            devSigId_cu16;     /* id of signal, name-space device            */
} rba_IoExtLib_TstdFlg_SigIdMap_tst;
#define RBA_IOEXTLIB_TSTDFLGSIGIDMAP_T_NULL     RBA_IOEXTLIB_UNDEFINED_DEVICE,RBA_IOEXTLIB_UNDEFINED_SIGNAL

/*-------------------------------------------------------------------------------------------------------------------*/
typedef struct
{
    const uint16                            numbOfDevices_cu16;        /* nuber of devices                      */
    const uint16                            numbOfSigIds_cu16;         /* number of signal ids                  */
          rba_IoExtLib_TstdFlg_Device_tst   * device_past;             /* ptr to array with devices             */
    const rba_IoExtLib_TstdFlg_DevIdMap_tst * deviceIdMapping_pcast;   /* ptr to array with device-id mapping   */
    const rba_IoExtLib_TstdFlg_SigIdMap_tst * signalIdMapping_pcast;   /* ptr to array with signal-id mapping   */
} rba_IoExtLib_TstdFlg_DeviceType_tst;

/*-------------------------------------------------------------------------------------------------------------------*/
typedef struct
{
    const uint16                   devTypeId_u16;    /* id of device to which it is mapped to (inside a config set) */
} rba_IoExtLib_TstdFlg_DevTypeMap_tst;
#define RBA_IOEXTLIB_TSTDFLGDEVTYPEMAP_T_NULL   RBA_IOEXTLIB_UNDEFINED_DEVICETYPE

/*-------------------------------------------------------------------------------------------------------------------*/
typedef struct
{
    const uint16                              numbOfDeviceTypes_cu16;    /* number of device types                */
    const rba_IoExtLib_TstdFlg_DeviceType_tst * deviceType_pcast;        /* ptr to array with device types        */
    const rba_IoExtLib_TstdFlg_DevTypeMap_tst * deviceTypeMapping_pcast; /* ptr to array with device-type mapping */
} rba_IoExtLib_TstdFlg_Pb_tst;




// #ifndef RBA_IOEXTLIB_TYPES_H
#endif

