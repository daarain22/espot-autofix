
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
#include "rba_IoExtLib.h"
#include "rba_IoExtLib_Prv.h"

/*
**********************************************************************************************************************
* Include ext devices for KeepAlive
**********************************************************************************************************************
*/
#include "rba_IoExtCj135.h"
#include "rba_IoExtCj950.h"
#include "rba_IoExtCy327.h"
#include "rba_IoExtFscSrv.h"
#include "rba_IoExtL9959.h"
#include "rba_IoExtSmp480.h"


/*
**********************************************************************************************************************
* Include ext devices for TestedFlags
**********************************************************************************************************************
*/
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE
#include "rba_IoMcuPwm.h"  /* needed for all devices */

#include "rba_IoExtCj950.h"
#include "rba_IoExtL9959.h"

#endif /* RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE */

/*
**********************************************************************************************************************
* PBS config set, used by EcuM
**********************************************************************************************************************
*/

#define  RBA_IOEXTLIB_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H
const rba_IoExtLib_ConfigType rba_IoExtLib_ConfigSet_4Cyl = rba_IoExtLib_ConfigSet_4Cyl_en;

#define  RBA_IOEXTLIB_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

/*
**********************************************************************************************************************
* Timer
**********************************************************************************************************************
*/
#define  RBA_IOEXTLIB_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H
const rba_IoExtLib_Pb_tst rba_IoExtLib_Pb_cas[RBA_IOEXTLIB_CONFIGSETS] =
{
    { /* [0] _4Cyl */
        &rba_IoExtLib_Timer_s[0],
        &rba_IoExtLib_0_Signal_s[0],
        &rba_IoExtLib_TimerPrio_au32[0],
        RBA_IOEXTLIB_TIMERCNT,
        RBA_IOEXTLIB_0_SIGNALCNT
    }
};
#define  RBA_IOEXTLIB_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

#define  RBA_IOEXTLIB_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H
rba_IoExtLib_Timer_tst rba_IoExtLib_Timer_s[1] =
{
    {
        0,
        0,
        0,
        NULL_PTR,
    }

};
#define  RBA_IOEXTLIB_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

#define  RBA_IOEXTLIB_START_SEC_VAR_32BIT
#include RBA_IOEXTLIB_MEMMAP_H
uint32 rba_IoExtLib_TimerPrio_au32[4];
#define  RBA_IOEXTLIB_STOP_SEC_VAR_32BIT
#include RBA_IOEXTLIB_MEMMAP_H

#define  RBA_IOEXTLIB_START_SEC_CONST_32BIT
#include RBA_IOEXTLIB_MEMMAP_H
/* Config_0 Priority list _4Cyl */
const uint32 rba_IoExtLib_0_Signal_s[3] =
{
    /* index prio list, _4Cyl */
    1,        /* CJ950 */
    2,        /* L9959 */
    3,        /* L9959_OL */
};

#define  RBA_IOEXTLIB_STOP_SEC_CONST_32BIT
#include RBA_IOEXTLIB_MEMMAP_H


/*
**********************************************************************************************************************
* KeepAlive
**********************************************************************************************************************
*/
#if RBA_IOEXTLIB_KEEPALIVE_ACTIVE == STD_ON

#define  RBA_IOEXTLIB_START_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H
/* Function definitions for the Ini Function */

uint8 rba_IoExtLib_IniFunc_Dummy(boolean *stKeepAlive_pb)
{
    *stKeepAlive_pb = FALSE;
    return(E_OK);
}

Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_CJ135_0(boolean *stKeepAlive_pb)
{
    return(rba_IoExtCj135_KeepAliveErrorIni(0, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_CJ950_0(boolean *stKeepAlive_pb)
{
    return(rba_IoExtCj950_KeepAliveErrorIni(0, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_CJ950_1(boolean *stKeepAlive_pb)
{
    return(rba_IoExtCj950_KeepAliveErrorIni(1, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_CJ950_2(boolean *stKeepAlive_pb)
{
    return(rba_IoExtCj950_KeepAliveErrorIni(2, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_CY327_0(boolean *stKeepAlive_pb)
{
    return(rba_IoExtCy327_KeepAliveErrorIni(0, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_L9959_rba_IoExtL9959_1_1_4Cyl(boolean *stKeepAlive_pb)
{
    return(rba_IoExtL9959_KeepAliveErrorIni(rba_IoExtL9959_1_1_4Cyl, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_L9959_rba_IoExtL9959_2_1_4Cyl(boolean *stKeepAlive_pb)
{
    return(rba_IoExtL9959_KeepAliveErrorIni(rba_IoExtL9959_2_1_4Cyl, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_RBA_IOEXTFSCSRV_0(boolean *stKeepAlive_pb)
{
    return(rba_IoExtFscSrv_CheckPmErrorIni(0, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_SMP480_RBA_IOEXTSMP480_CFG_SMP480_01(boolean *stKeepAlive_pb)
{
    return(rba_IoExtSmp480_KeepAliveErrorIni(RBA_IOEXTSMP480_CFG_SMP480_01, stKeepAlive_pb));
}

/* Function definitions for the Drive Function */

uint8 rba_IoExtLib_DrvFunc_Dummy(boolean *stKeepAlive_pb)
{
    *stKeepAlive_pb = FALSE;
    return(E_OK);
}

Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_CJ135_0(boolean *stKeepAlive_pb)
{
    return(rba_IoExtCj135_KeepAliveErrorRun(0, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_CJ950_0(boolean *stKeepAlive_pb)
{
    return(rba_IoExtCj950_KeepAliveErrorDrv(0, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_CJ950_1(boolean *stKeepAlive_pb)
{
    return(rba_IoExtCj950_KeepAliveErrorDrv(1, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_CJ950_2(boolean *stKeepAlive_pb)
{
    return(rba_IoExtCj950_KeepAliveErrorDrv(2, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_CY327_0(boolean *stKeepAlive_pb)
{
    return(rba_IoExtCy327_KeepAliveError(0, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_L9959_rba_IoExtL9959_1_1_4Cyl(boolean *stKeepAlive_pb)
{
    return(rba_IoExtL9959_KeepAliveError(rba_IoExtL9959_1_1_4Cyl, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_L9959_rba_IoExtL9959_2_1_4Cyl(boolean *stKeepAlive_pb)
{
    return(rba_IoExtL9959_KeepAliveError(rba_IoExtL9959_2_1_4Cyl, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_RBA_IOEXTFSCSRV_0(boolean *stKeepAlive_pb)
{
    return(rba_IoExtFscSrv_CheckPmErrorRun(0, stKeepAlive_pb));
}

Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_SMP480_RBA_IOEXTSMP480_CFG_SMP480_01(boolean *stKeepAlive_pb)
{
    return(rba_IoExtSmp480_KeepAliveErrorRun(RBA_IOEXTSMP480_CFG_SMP480_01, stKeepAlive_pb));
}
#define  RBA_IOEXTLIB_STOP_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

#define  RBA_IOEXTLIB_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H
/* Collection of all Ini Functions of all Config Sets */
const rba_IoExtLib_KeepAliveFunc_tst rba_IoExtLib_iniFuncSet_cs[RBA_IOEXTLIB_CONFIGSETS][RBA_IOEXTLIB_KEEPALIVE_DEVICES]=
{
    { /* [0] _4Cyl */
        {
            &rba_IoExtLib_IniFunc_4Cyl_CJ135_0        /* Device CJ135 Number 0 */
        },
        {
            &rba_IoExtLib_IniFunc_4Cyl_CJ950_0        /* Device CJ950 Number 0 */
        },
        {
            &rba_IoExtLib_IniFunc_4Cyl_CJ950_1        /* Device CJ950 Number 1 */
        },
        {
            &rba_IoExtLib_IniFunc_4Cyl_CJ950_2        /* Device CJ950 Number 2 */
        },
        {
            &rba_IoExtLib_IniFunc_4Cyl_CY327_0        /* Device CY327 Number 0 */
        },
        {
            &rba_IoExtLib_IniFunc_4Cyl_L9959_rba_IoExtL9959_1_1_4Cyl        /* Device L9959 Number rba_IoExtL9959_1_1_4Cyl */
        },
        {
            &rba_IoExtLib_IniFunc_4Cyl_L9959_rba_IoExtL9959_2_1_4Cyl        /* Device L9959 Number rba_IoExtL9959_2_1_4Cyl */
        },
        {
            &rba_IoExtLib_IniFunc_4Cyl_RBA_IOEXTFSCSRV_0        /* Device RBA_IOEXTFSCSRV Number 0 */
        },
        {
            &rba_IoExtLib_IniFunc_4Cyl_SMP480_RBA_IOEXTSMP480_CFG_SMP480_01        /* Device SMP480 Number RBA_IOEXTSMP480_CFG_SMP480_01 */
        }
    }
};

/* Collection of all Drive Functions of all Config Sets */
const rba_IoExtLib_KeepAliveFunc_tst rba_IoExtLib_drvFuncSet_cs[RBA_IOEXTLIB_CONFIGSETS][RBA_IOEXTLIB_KEEPALIVE_DEVICES]=
{
    { /* [0] _4Cyl */
        {
            &rba_IoExtLib_DrvFunc_4Cyl_CJ135_0        /* Device CJ135 Number 0 */
        },
        {
            &rba_IoExtLib_DrvFunc_4Cyl_CJ950_0        /* Device CJ950 Number 0 */
        },
        {
            &rba_IoExtLib_DrvFunc_4Cyl_CJ950_1        /* Device CJ950 Number 1 */
        },
        {
            &rba_IoExtLib_DrvFunc_4Cyl_CJ950_2        /* Device CJ950 Number 2 */
        },
        {
            &rba_IoExtLib_DrvFunc_4Cyl_CY327_0        /* Device CY327 Number 0 */
        },
        {
            &rba_IoExtLib_DrvFunc_4Cyl_L9959_rba_IoExtL9959_1_1_4Cyl        /* Device L9959 Number rba_IoExtL9959_1_1_4Cyl */
        },
        {
            &rba_IoExtLib_DrvFunc_4Cyl_L9959_rba_IoExtL9959_2_1_4Cyl        /* Device L9959 Number rba_IoExtL9959_2_1_4Cyl */
        },
        {
            &rba_IoExtLib_DrvFunc_4Cyl_RBA_IOEXTFSCSRV_0        /* Device RBA_IOEXTFSCSRV Number 0 */
        },
        {
            &rba_IoExtLib_DrvFunc_4Cyl_SMP480_RBA_IOEXTSMP480_CFG_SMP480_01        /* Device SMP480 Number RBA_IOEXTSMP480_CFG_SMP480_01 */
        }
    }
};
#define  RBA_IOEXTLIB_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

#endif


/*
**********************************************************************************************************************
* TestedFlags
**********************************************************************************************************************
*/
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE

#define  RBA_IOEXTLIB_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H
/*....................................................................................................................*/
/* PCFG root data for testedFlags-Handling */
/*....................................................................................................................*/
const rba_IoExtLib_TstdFlg_Pb_tst  rba_IoExtLib_TstdFlg_Pb_cast[RBA_IOEXTLIB_TSTDFLG__NUM_CFG_SETS] = 
{
    {/* [0] rba_IoExtLib_ConfigSet_4Cyl */
        RBA_IOEXTLIB_0_TSTDFLG__NUM_DEVICE_TYPES,     /* number of device types */ 
        &rba_IoExtLib_0_TstdFlg_deviceTypes_cast[0],  /* ptr to device type array */
        &rba_IoExtLib_0_TstdFlg_DevTypeMap_cast[0]    /* ptr to array with device-id mapping */
    }
};


/*....................................................................................................................*/
/* device-type data */
/*....................................................................................................................*/
const rba_IoExtLib_TstdFlg_DeviceType_tst  rba_IoExtLib_0_TstdFlg_deviceTypes_cast[RBA_IOEXTLIB_0_TSTDFLG__NUM_DEVICE_TYPES] = 
{
    { /*[0] Cj950 */
        RBA_IOEXTLIB_TSTDFLG__NUM_CJ950_DEVICES,        /* number of device ids */
        RBA_IOEXTLIB_TSTDFLG__NUM_SIG_IDS_CJ950,        /* number of signal ids */
        &rba_IoExtLib_0_TstdFlg_Cj950_devices_ast[0],   /* ptr to device array */
        &rba_IoExtLib_0_TstdFlg_DevIdMap_Cj950_cast[0], /* ptr to array with device-id mapping */
        &rba_IoExtLib_0_TstdFlg_Cj950_SigIdMap_cast[0]  /* ptr to array with signal-id mapping */
    }
,
    { /*[1] L9959 */
        RBA_IOEXTLIB_TSTDFLG__NUM_L9959_DEVICES,        /* number of device ids */
        RBA_IOEXTLIB_TSTDFLG__NUM_SIG_IDS_L9959,        /* number of signal ids */
        &rba_IoExtLib_0_TstdFlg_L9959_devices_ast[0],   /* ptr to device array */
        &rba_IoExtLib_0_TstdFlg_DevIdMap_L9959_cast[0], /* ptr to array with device-id mapping */
        &rba_IoExtLib_0_TstdFlg_L9959_SigIdMap_cast[0]  /* ptr to array with signal-id mapping */
    }

};


/*....................................................................................................................*/
/* device-type-map (one per config-set) */
/*....................................................................................................................*/
const rba_IoExtLib_TstdFlg_DevTypeMap_tst  rba_IoExtLib_0_TstdFlg_DevTypeMap_cast[RBA_IOEXTLIB_TSTDFLG__NUM_DEV_TYPES] = 
{
    { /* [0] Cj950 */
        0
    },
    { /* [1] L9959 */
        1
    }
};


/*....................................................................................................................*/
/* device-id-map for device (one per config-set) */
/*....................................................................................................................*/
const rba_IoExtLib_TstdFlg_DevIdMap_tst  rba_IoExtLib_0_TstdFlg_DevIdMap_Cj950_cast[RBA_IOEXTLIB_TSTDFLG__NUM_CJ950_DEVICES] = 
{
    { /* [0] DEV_01 */
        0
    },
    { /* [1] DEV_02 */
        1
    },
    { /* [2] DEV_03 */
        2
    }
};

const rba_IoExtLib_TstdFlg_DevIdMap_tst  rba_IoExtLib_0_TstdFlg_DevIdMap_L9959_cast[RBA_IOEXTLIB_TSTDFLG__NUM_L9959_DEVICES] = 
{
    { /* [0] DEV_01 */
        0
    },
    { /* [1] DEV_02 */
        1
    }
};


/*....................................................................................................................*/
/* signal-id-map (one per device and config-set) */
/*....................................................................................................................*/
const rba_IoExtLib_TstdFlg_SigIdMap_tst  rba_IoExtLib_0_TstdFlg_Cj950_SigIdMap_cast[RBA_IOEXTLIB_TSTDFLG__NUM_SIG_IDS_CJ950] = 
{
    { /* [0] A_S_EKPR */
         1, /* device id */
         0  /* signal id (device based) */
    },
    { /* [1] A_S_LDP */
         0, /* device id */
         0  /* signal id (device based) */
    },
    { /* [2] EMDmp0_O_D */
         0, /* device id */
         1  /* signal id (device based) */
    },
    { /* [3] EMDmp1_O_D */
         0, /* device id */
         2  /* signal id (device based) */
    },
    { /* [4] EngSpd_O_P */
         0, /* device id */
         3  /* signal id (device based) */
    },
    { /* [5] Fan0_O_P */
         0, /* device id */
         4  /* signal id (device based) */
    },
    { /* [6] HEGO_adS2B1HtrPs */
         1, /* device id */
         1  /* signal id (device based) */
    },
    { /* [7] KPE_O_P */
         1, /* device id */
         2  /* signal id (device based) */
    },
    { /* [8] OILPCTL_O_D */
         1, /* device id */
         3  /* signal id (device based) */
    },
    { /* [9] P_LBK */
         0, /* device id */
         5  /* signal id (device based) */
    },
    { /* [10] P_SUV */
         1, /* device id */
         4  /* signal id (device based) */
    },
    { /* [11] P_TEV */
         0, /* device id */
         6  /* signal id (device based) */
    },
    { /* [12] PortPhaIntkB1 */
         0, /* device id */
         7  /* signal id (device based) */
    },
    { /* [13] SCtPmp2_O_D */
         0, /* device id */
         8  /* signal id (device based) */
    },
    { /* [14] Stm_PwrStg1 */
         2, /* device id */
         0  /* signal id (device based) */
    },
    { /* [15] Stm_PwrStg2 */
         2, /* device id */
         1  /* signal id (device based) */
    }
};

const rba_IoExtLib_TstdFlg_SigIdMap_tst  rba_IoExtLib_0_TstdFlg_L9959_SigIdMap_cast[RBA_IOEXTLIB_TSTDFLG__NUM_SIG_IDS_L9959] = 
{
    { /* [0] ThrVlv_O_T_B1 */
         0, /* device id */
         0  /* signal id (device based) */
    },
    { /* [1] TrbCh_O_T_B1 */
         1, /* device id */
         0  /* signal id (device based) */
    }
};


#define  RBA_IOEXTLIB_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

#define  RBA_IOEXTLIB_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H
/*....................................................................................................................*/
/* device data */
/*....................................................................................................................*/
rba_IoExtLib_TstdFlg_Device_tst  rba_IoExtLib_0_TstdFlg_Cj950_devices_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_DEVICES_CJ950] = 
{
    { /*[0] */
        RBA_IOEXTLIB_TSTDFLG_MEAS_INIT_E,                                      /* state of measurement */
        RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_CJ950_0,                           /* number of signals */
        &rba_IoExtLib_0_TstdFlg_Cj950_0_signals_ast[0]                         /* ptr to signal array */
    }
,
    { /*[1] */
        RBA_IOEXTLIB_TSTDFLG_MEAS_INIT_E,                                      /* state of measurement */
        RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_CJ950_1,                           /* number of signals */
        &rba_IoExtLib_0_TstdFlg_Cj950_1_signals_ast[0]                         /* ptr to signal array */
    }
,
    { /*[2] */
        RBA_IOEXTLIB_TSTDFLG_MEAS_INIT_E,                                      /* state of measurement */
        RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_CJ950_2,                           /* number of signals */
        &rba_IoExtLib_0_TstdFlg_Cj950_2_signals_ast[0]                         /* ptr to signal array */
    }

};

rba_IoExtLib_TstdFlg_Device_tst  rba_IoExtLib_0_TstdFlg_L9959_devices_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_DEVICES_L9959] = 
{
    { /*[0] */
        RBA_IOEXTLIB_TSTDFLG_MEAS_INIT_E,                                      /* state of measurement */
        RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_L9959_0,                           /* number of signals */
        &rba_IoExtLib_0_TstdFlg_L9959_0_signals_ast[0]                         /* ptr to signal array */
    }
,
    { /*[1] */
        RBA_IOEXTLIB_TSTDFLG_MEAS_INIT_E,                                      /* state of measurement */
        RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_L9959_1,                           /* number of signals */
        &rba_IoExtLib_0_TstdFlg_L9959_1_signals_ast[0]                         /* ptr to signal array */
    }

};


/*....................................................................................................................*/
/* signal data */
/*....................................................................................................................*/
rba_IoExtLib_TstdFlg_Signal_tst  rba_IoExtLib_0_TstdFlg_Cj950_0_signals_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_CJ950_0] = 
{
    { /*[0] A_S_LDP */
        rba_IoExtLib_Sig_Cj950__A_S_LDP,                                       /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_A_S_LDP,                   /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.dio_st=
        {
            &rba_IoExtCj950_DioInterface_cst,                                  /* Dio interface functions (usage of DioGet) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Idle Signal */
            rba_IoSigDio_stIdle_e                                              /* previous Signal-State (Dio-Sgnals) */
        }
    },
    { /*[1] EMDmp0_O_D */
        rba_IoExtLib_Sig_Cj950__EMDmp0_O_D,                                    /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_EMDmp0_O_D,                /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.dio_st=
        {
            &rba_IoExtCj950_DioInterface_cst,                                  /* Dio interface functions (usage of DioGet) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Idle Signal */
            rba_IoSigDio_stIdle_e                                              /* previous Signal-State (Dio-Sgnals) */
        }
    },
    { /*[2] EMDmp1_O_D */
        rba_IoExtLib_Sig_Cj950__EMDmp1_O_D,                                    /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_EMDmp1_O_D,                /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.dio_st=
        {
            &rba_IoExtCj950_DioInterface_cst,                                  /* Dio interface functions (usage of DioGet) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Idle Signal */
            rba_IoSigDio_stIdle_e                                              /* previous Signal-State (Dio-Sgnals) */
        }
    },
    { /*[3] EngSpd_O_P */
        rba_IoExtLib_Sig_Cj950__EngSpd_O_P,                                    /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_EngSpd_O_P,                /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_PWM_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.pwm_st=
        {
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            0,                                                                 /* Level for Active Signal (only for PWM)*/
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Idle Signal */
            rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_EngSpd_O_P                 /* IoMcuPwm signal-id  */
        }
    },
    { /*[4] Fan0_O_P */
        rba_IoExtLib_Sig_Cj950__Fan0_O_P,                                      /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_Fan0_O_P,                  /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_PWM_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.pwm_st=
        {
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            0,                                                                 /* Level for Active Signal (only for PWM)*/
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Idle Signal */
            rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_Fan0_O_P                   /* IoMcuPwm signal-id  */
        }
    },
    { /*[5] P_LBK */
        rba_IoExtLib_Sig_Cj950__P_LBK,                                         /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_P_LBK,                     /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.dio_st=
        {
            &rba_IoExtCj950_DioInterface_cst,                                  /* Dio interface functions (usage of DioGet) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            MCU_RB_US_TO_TICKS(  390 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(  390 ),                                        /* minimum time for diag Idle Signal */
            rba_IoSigDio_stIdle_e                                              /* previous Signal-State (Dio-Sgnals) */
        }
    },
    { /*[6] P_TEV */
        rba_IoExtLib_Sig_Cj950__P_TEV,                                         /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_P_TEV,                     /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_PWM_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.pwm_st=
        {
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            0,                                                                 /* Level for Active Signal (only for PWM)*/
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Idle Signal */
            rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_P_TEV                      /* IoMcuPwm signal-id  */
        }
    },
    { /*[7] PortPhaIntkB1 */
        rba_IoExtLib_Sig_Cj950__PortPhaIntkB1,                                 /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_PortPhaIntkB1,             /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_PWM_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.pwm_st=
        {
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            0,                                                                 /* Level for Active Signal (only for PWM)*/
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Idle Signal */
            rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_PortPhaIntkB1              /* IoMcuPwm signal-id  */
        }
    },
    { /*[8] SCtPmp2_O_D */
        rba_IoExtLib_Sig_Cj950__SCtPmp2_O_D,                                   /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_SCtPmp2_O_D,               /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.dio_st=
        {
            &rba_IoExtCj950_DioInterface_cst,                                  /* Dio interface functions (usage of DioGet) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            MCU_RB_US_TO_TICKS(  390 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(  390 ),                                        /* minimum time for diag Idle Signal */
            rba_IoSigDio_stIdle_e                                              /* previous Signal-State (Dio-Sgnals) */
        }
    }
};

rba_IoExtLib_TstdFlg_Signal_tst  rba_IoExtLib_0_TstdFlg_Cj950_1_signals_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_CJ950_1] = 
{
    { /*[0] A_S_EKPR */
        rba_IoExtLib_Sig_Cj950__A_S_EKPR,                                      /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_A_S_EKPR,                  /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.dio_st=
        {
            &rba_IoExtCj950_DioInterface_cst,                                  /* Dio interface functions (usage of DioGet) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Idle Signal */
            rba_IoSigDio_stIdle_e                                              /* previous Signal-State (Dio-Sgnals) */
        }
    },
    { /*[1] HEGO_adS2B1HtrPs */
        rba_IoExtLib_Sig_Cj950__HEGO_adS2B1HtrPs,                              /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_HEGO_adS2B1HtrPs,          /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.dio_st=
        {
            &rba_IoExtCj950_DioInterface_cst,                                  /* Dio interface functions (usage of DioGet) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Idle Signal */
            rba_IoSigDio_stIdle_e                                              /* previous Signal-State (Dio-Sgnals) */
        }
    },
    { /*[2] KPE_O_P */
        rba_IoExtLib_Sig_Cj950__KPE_O_P,                                       /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalPwm_KPE_O_P,                   /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_PWM_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.pwm_st=
        {
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            0,                                                                 /* Level for Active Signal (only for PWM)*/
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Idle Signal */
            rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_KPE_O_P                    /* IoMcuPwm signal-id  */
        }
    },
    { /*[3] OILPCTL_O_D */
        rba_IoExtLib_Sig_Cj950__OILPCTL_O_D,                                   /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_OILPCTL_O_D,               /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.dio_st=
        {
            &rba_IoExtCj950_DioInterface_cst,                                  /* Dio interface functions (usage of DioGet) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Idle Signal */
            rba_IoSigDio_stIdle_e                                              /* previous Signal-State (Dio-Sgnals) */
        }
    },
    { /*[4] P_SUV */
        rba_IoExtLib_Sig_Cj950__P_SUV,                                         /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_P_SUV,                     /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.dio_st=
        {
            &rba_IoExtCj950_DioInterface_cst,                                  /* Dio interface functions (usage of DioGet) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(  800 ),                                        /* minimum time for diag Idle Signal */
            rba_IoSigDio_stIdle_e                                              /* previous Signal-State (Dio-Sgnals) */
        }
    }
};

rba_IoExtLib_TstdFlg_Signal_tst  rba_IoExtLib_0_TstdFlg_Cj950_2_signals_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_CJ950_2] = 
{
    { /*[0] Stm_PwrStg1 */
        rba_IoExtLib_Sig_Cj950__Stm_PwrStg1,                                   /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_Stm_PwrStg1,               /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.dio_st=
        {
            &rba_IoExtCj950_DioInterface_cst,                                  /* Dio interface functions (usage of DioGet) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Idle Signal */
            rba_IoSigDio_stIdle_e                                              /* previous Signal-State (Dio-Sgnals) */
        }
    },
    { /*[1] Stm_PwrStg2 */
        rba_IoExtLib_Sig_Cj950__Stm_PwrStg2,                                   /* device unique extLib signal-id */
        rba_IoExtCj950Conf_rba_IoExtCj950_SignalDio_Stm_PwrStg2,               /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_DIO_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.dio_st=
        {
            &rba_IoExtCj950_DioInterface_cst,                                  /* Dio interface functions (usage of DioGet) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x05,                                                              /* TestedFalgs for Active Signal */
            0x0A,                                                              /* TestedFalgs for Idle Signal */
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Active Signal */
            MCU_RB_US_TO_TICKS(   10 ),                                        /* minimum time for diag Idle Signal */
            rba_IoSigDio_stIdle_e                                              /* previous Signal-State (Dio-Sgnals) */
        }
    }
};

rba_IoExtLib_TstdFlg_Signal_tst  rba_IoExtLib_0_TstdFlg_L9959_0_signals_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_L9959_0] = 
{
    { /*[0] ThrVlv_O_T_B1 */
        rba_IoExtLib_Sig_L9959__ThrVlv_O_T_B1,                                 /* device unique extLib signal-id */
        rba_IoExtL9959Conf_rba_IoExtL9959_SignalHbr_ThrVlv_O_T_B1,             /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_HBR_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.hbr_st=
        {
            &rba_IoExtL9959_HbrInterface_cst,                                  /* Hbr interface functions (usage of GetHbrDisDirStatus) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x16,                                                              /* TestedFalgs for forward Active Signal */
            0x05,                                                              /* TestedFalgs for forward Idle Signal */
            0x19,                                                              /* TestedFalgs for reverse Active Signal */
            0x05,                                                              /* TestedFalgs for reverse Idle Signal */
            MCU_RB_US_TO_TICKS(  135 ),                                        /* minimum time for diag fwd. Active Signal */
            MCU_RB_US_TO_TICKS(   50 ),                                        /* minimum time for diag fwd. Idle Signal */
            MCU_RB_US_TO_TICKS(  135 ),                                        /* minimum time for diag rev. Active Signal */
            MCU_RB_US_TO_TICKS(   50 ),                                        /* minimum time for diag rev. Idle Signal */
            rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_ThrVlv_O_T_B1,             /* IoMcuPwm signal-id  */
            rba_IoSigHbr_stHbrSigDirForward_e,                                 /* previous state of Hbr-Signal-Direction */
            rba_IoSigHbr_stHbrEnabled_e                                        /* previous state of Hbr-Disable */
        }
    }
};

rba_IoExtLib_TstdFlg_Signal_tst  rba_IoExtLib_0_TstdFlg_L9959_1_signals_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_L9959_1] = 
{
    { /*[0] TrbCh_O_T_B1 */
        rba_IoExtLib_Sig_L9959__TrbCh_O_T_B1,                                  /* device unique extLib signal-id */
        rba_IoExtL9959Conf_rba_IoExtL9959_SignalHbr_TrbCh_O_T_B1,              /* dio/pwm/hbr signal-id  */
        RBA_IOEXTLIB_TSTDFLG_SIGTYPE_HBR_E,                                    /* signal type  */
        0,                                                                     /* current status of testedFlags */
        0,                                                                     /* accumulated status of testedFlags since last reading */
        0,                                                                     /* time stamp of measurement start */
        /* MISRA RULE 1.1 VIOLATION: initialization of union is required and well established. */
        .sigType_un.hbr_st=
        {
            &rba_IoExtL9959_HbrInterface_cst,                                  /* Hbr interface functions (usage of GetHbrDisDirStatus) */
            /* MISRA RULE 9.2 VIOLATION: Ignore error, checker doesn't work correctly in the union context. At this point no optional '{' is missing.*/
            0x16,                                                              /* TestedFalgs for forward Active Signal */
            0x05,                                                              /* TestedFalgs for forward Idle Signal */
            0x19,                                                              /* TestedFalgs for reverse Active Signal */
            0x05,                                                              /* TestedFalgs for reverse Idle Signal */
            MCU_RB_US_TO_TICKS(  135 ),                                        /* minimum time for diag fwd. Active Signal */
            MCU_RB_US_TO_TICKS(   50 ),                                        /* minimum time for diag fwd. Idle Signal */
            MCU_RB_US_TO_TICKS(  135 ),                                        /* minimum time for diag rev. Active Signal */
            MCU_RB_US_TO_TICKS(   50 ),                                        /* minimum time for diag rev. Idle Signal */
            rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_TrbCh_O_T_B1,              /* IoMcuPwm signal-id  */
            rba_IoSigHbr_stHbrSigDirForward_e,                                 /* previous state of Hbr-Signal-Direction */
            rba_IoSigHbr_stHbrEnabled_e                                        /* previous state of Hbr-Disable */
        }
    }
};


#define  RBA_IOEXTLIB_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

#endif /* RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE */

