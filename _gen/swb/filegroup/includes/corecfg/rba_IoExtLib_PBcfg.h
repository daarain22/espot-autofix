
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


#ifndef RBA_IOEXTLIB_PBCFG_H
#define RBA_IOEXTLIB_PBCFG_H

/*
**********************************************************************************************************************
* index mapping for duplicate config-sets
**********************************************************************************************************************
*/
/* --> no identical config-sets */

/*
**********************************************************************************************************************
* Postbuild selection index according to AUTOSAR V 4.2.1
**********************************************************************************************************************
*/
#define rba_IoExtLib_Config                                                    rba_IoExtLib_ConfigSet_4Cyl


/*
**********************************************************************************************************************
* PBS config set, useb by ECUM
**********************************************************************************************************************
*/

typedef enum
{
    rba_IoExtLib_ConfigSet_4Cyl_en = 0
} rba_IoExtLib_ConfigType;

#define RBA_IOEXTLIB_CONFIGSETS                            1


#define  RBA_IOEXTLIB_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H
extern const rba_IoExtLib_ConfigType rba_IoExtLib_ConfigSet_4Cyl;

#define  RBA_IOEXTLIB_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H


/*
**********************************************************************************************************************
* Signal defines
**********************************************************************************************************************
*/
#define rba_IoExtLibConf_rba_IoExtLibTimer_CJ950                               0
#define rba_IoExtLibConf_rba_IoExtLibTimer_L9959                               1
#define rba_IoExtLibConf_rba_IoExtLibTimer_L9959_OL                            2


#define RBA_IOEXTLIB_TIMER_MAXSIGNALID                                         2


/*
**********************************************************************************************************************
* Timer
**********************************************************************************************************************
*/

#define RBA_IOEXTLIB_TIMER_MAXSIGNALCNT                                        3
#define RBA_IOEXTLIB_TIMERCNT                                                  1
#define RBA_IOEXTLIB_0_SIGNALCNT                                               3


#define  RBA_IOEXTLIB_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H
extern const rba_IoExtLib_Pb_tst rba_IoExtLib_Pb_cas[RBA_IOEXTLIB_CONFIGSETS];
#define  RBA_IOEXTLIB_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

#define  RBA_IOEXTLIB_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H
extern rba_IoExtLib_Timer_tst rba_IoExtLib_Timer_s[1];

#define  RBA_IOEXTLIB_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

#define  RBA_IOEXTLIB_START_SEC_VAR_32BIT
#include RBA_IOEXTLIB_MEMMAP_H
extern uint32 rba_IoExtLib_TimerPrio_au32[4];
#define  RBA_IOEXTLIB_STOP_SEC_VAR_32BIT
#include RBA_IOEXTLIB_MEMMAP_H

#define  RBA_IOEXTLIB_START_SEC_CONST_32BIT
#include RBA_IOEXTLIB_MEMMAP_H
extern const uint32 rba_IoExtLib_0_Signal_s[3];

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

extern uint8 rba_IoExtLib_IniFunc_Dummy(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_CJ135_0(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_CJ950_0(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_CJ950_1(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_CJ950_2(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_CY327_0(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_L9959_rba_IoExtL9959_1_1_4Cyl(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_L9959_rba_IoExtL9959_2_1_4Cyl(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_RBA_IOEXTFSCSRV_0(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_IniFunc_4Cyl_SMP480_RBA_IOEXTSMP480_CFG_SMP480_01(boolean *stKeepAlive_pb);

extern uint8 rba_IoExtLib_DrvFunc_Dummy(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_CJ135_0(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_CJ950_0(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_CJ950_1(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_CJ950_2(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_CY327_0(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_L9959_rba_IoExtL9959_1_1_4Cyl(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_L9959_rba_IoExtL9959_2_1_4Cyl(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_RBA_IOEXTFSCSRV_0(boolean *stKeepAlive_pb);
extern Std_ReturnType rba_IoExtLib_DrvFunc_4Cyl_SMP480_RBA_IOEXTSMP480_CFG_SMP480_01(boolean *stKeepAlive_pb);

#define  RBA_IOEXTLIB_STOP_SEC_CODE
#include RBA_IOEXTLIB_MEMMAP_H

#define  RBA_IOEXTLIB_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H
extern const rba_IoExtLib_KeepAliveFunc_tst rba_IoExtLib_iniFuncSet_cs[RBA_IOEXTLIB_CONFIGSETS][RBA_IOEXTLIB_KEEPALIVE_DEVICES];
extern const rba_IoExtLib_KeepAliveFunc_tst rba_IoExtLib_drvFuncSet_cs[RBA_IOEXTLIB_CONFIGSETS][RBA_IOEXTLIB_KEEPALIVE_DEVICES];
#define  RBA_IOEXTLIB_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

#endif /*RBA_IOEXTLIB_KEEPALIVE_ACTIVE == STD_ON*/


/*
**********************************************************************************************************************
* TestedFlags
**********************************************************************************************************************
*/
#ifdef RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE

/*====================================================================================================================*/
/*....................................................................................................................*/
/* device-types */
/*....................................................................................................................*/
#define  rba_IoExtLib_Dev_Cj950                                                         0
/* devices */
#define  rba_IoExtLib_Cj950__DEV_01                                                     0
#define  rba_IoExtLib_Cj950__DEV_02                                                     1
#define  rba_IoExtLib_Cj950__DEV_03                                                     2
#define  RBA_IOEXTLIB_TSTDFLG__NUM_CJ950_DEVICES                                        3

#define  rba_IoExtLib_Dev_L9959                                                         1
/* devices */
#define  rba_IoExtLib_L9959__DEV_01                                                     0
#define  rba_IoExtLib_L9959__DEV_02                                                     1
#define  RBA_IOEXTLIB_TSTDFLG__NUM_L9959_DEVICES                                        2

#define  RBA_IOEXTLIB_TSTDFLG__NUM_DEV_TYPES                                            2

/*....................................................................................................................*/
/* signal-ids */
/*....................................................................................................................*/
/* signals of Cj950 */
#define  rba_IoExtLib_Sig_Cj950__A_S_EKPR                                               0
#define  rba_IoExtLib_Sig_Cj950__A_S_LDP                                                1
#define  rba_IoExtLib_Sig_Cj950__EMDmp0_O_D                                             2
#define  rba_IoExtLib_Sig_Cj950__EMDmp1_O_D                                             3
#define  rba_IoExtLib_Sig_Cj950__EngSpd_O_P                                             4
#define  rba_IoExtLib_Sig_Cj950__Fan0_O_P                                               5
#define  rba_IoExtLib_Sig_Cj950__HEGO_adS2B1HtrPs                                       6
#define  rba_IoExtLib_Sig_Cj950__KPE_O_P                                                7
#define  rba_IoExtLib_Sig_Cj950__OILPCTL_O_D                                            8
#define  rba_IoExtLib_Sig_Cj950__P_LBK                                                  9
#define  rba_IoExtLib_Sig_Cj950__P_SUV                                                 10
#define  rba_IoExtLib_Sig_Cj950__P_TEV                                                 11
#define  rba_IoExtLib_Sig_Cj950__PortPhaIntkB1                                         12
#define  rba_IoExtLib_Sig_Cj950__SCtPmp2_O_D                                           13
#define  rba_IoExtLib_Sig_Cj950__Stm_PwrStg1                                           14
#define  rba_IoExtLib_Sig_Cj950__Stm_PwrStg2                                           15
#define  RBA_IOEXTLIB_TSTDFLG__NUM_SIG_IDS_CJ950                                       16

/* signals of L9959 */
#define  rba_IoExtLib_Sig_L9959__ThrVlv_O_T_B1                                          0
#define  rba_IoExtLib_Sig_L9959__TrbCh_O_T_B1                                           1
#define  RBA_IOEXTLIB_TSTDFLG__NUM_SIG_IDS_L9959                                        2

/*....................................................................................................................*/
#define  RBA_IOEXTLIB_TSTDFLG__NUM_CFG_SETS                                             1

/*....................................................................................................................*/
#define  RBA_IOEXTLIB_0_TSTDFLG__NUM_DEVICE_TYPES                                       2

/*....................................................................................................................*/
#define  RBA_IOEXTLIB_0_TSTDFLG__NUM_DEVICES_CJ950                                      3
#define  RBA_IOEXTLIB_0_TSTDFLG__NUM_DEVICES_L9959                                      2

/*....................................................................................................................*/
#define  RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_CJ950_0                                    9
#define  RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_CJ950_1                                    5
#define  RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_CJ950_2                                    2
#define  RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_L9959_0                                    1
#define  RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_L9959_1                                    1


/*====================================================================================================================*/
/* variable declarations */
#define  RBA_IOEXTLIB_START_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

/*....................................................................................................................*/
extern const rba_IoExtLib_TstdFlg_Pb_tst  rba_IoExtLib_TstdFlg_Pb_cast[RBA_IOEXTLIB_TSTDFLG__NUM_CFG_SETS];

/*....................................................................................................................*/
extern const rba_IoExtLib_TstdFlg_DeviceType_tst  rba_IoExtLib_0_TstdFlg_deviceTypes_cast[RBA_IOEXTLIB_0_TSTDFLG__NUM_DEVICE_TYPES];

/*....................................................................................................................*/
extern const rba_IoExtLib_TstdFlg_DevTypeMap_tst  rba_IoExtLib_0_TstdFlg_DevTypeMap_cast[RBA_IOEXTLIB_TSTDFLG__NUM_DEV_TYPES];

/*....................................................................................................................*/
extern const rba_IoExtLib_TstdFlg_DevIdMap_tst  rba_IoExtLib_0_TstdFlg_DevIdMap_Cj950_cast[RBA_IOEXTLIB_TSTDFLG__NUM_CJ950_DEVICES];
extern const rba_IoExtLib_TstdFlg_DevIdMap_tst  rba_IoExtLib_0_TstdFlg_DevIdMap_L9959_cast[RBA_IOEXTLIB_TSTDFLG__NUM_L9959_DEVICES];

/*....................................................................................................................*/
extern const rba_IoExtLib_TstdFlg_SigIdMap_tst  rba_IoExtLib_0_TstdFlg_Cj950_SigIdMap_cast[RBA_IOEXTLIB_TSTDFLG__NUM_SIG_IDS_CJ950];
extern const rba_IoExtLib_TstdFlg_SigIdMap_tst  rba_IoExtLib_0_TstdFlg_L9959_SigIdMap_cast[RBA_IOEXTLIB_TSTDFLG__NUM_SIG_IDS_L9959];

#define  RBA_IOEXTLIB_STOP_SEC_CONST_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

#define  RBA_IOEXTLIB_START_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

/*....................................................................................................................*/
extern rba_IoExtLib_TstdFlg_Device_tst  rba_IoExtLib_0_TstdFlg_Cj950_devices_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_DEVICES_CJ950];
extern rba_IoExtLib_TstdFlg_Device_tst  rba_IoExtLib_0_TstdFlg_L9959_devices_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_DEVICES_L9959];

/*....................................................................................................................*/
extern rba_IoExtLib_TstdFlg_Signal_tst  rba_IoExtLib_0_TstdFlg_Cj950_0_signals_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_CJ950_0];
extern rba_IoExtLib_TstdFlg_Signal_tst  rba_IoExtLib_0_TstdFlg_Cj950_1_signals_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_CJ950_1];
extern rba_IoExtLib_TstdFlg_Signal_tst  rba_IoExtLib_0_TstdFlg_Cj950_2_signals_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_CJ950_2];
extern rba_IoExtLib_TstdFlg_Signal_tst  rba_IoExtLib_0_TstdFlg_L9959_0_signals_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_L9959_0];
extern rba_IoExtLib_TstdFlg_Signal_tst  rba_IoExtLib_0_TstdFlg_L9959_1_signals_ast[RBA_IOEXTLIB_0_TSTDFLG__NUM_SIGNALS_L9959_1];

#define  RBA_IOEXTLIB_STOP_SEC_VAR_INIT_UNSPECIFIED
#include RBA_IOEXTLIB_MEMMAP_H

#endif /* RBA_IOEXTLIB_TESTEDFLAGS_ACTIVE */



#endif /*RBA_IOEXTLIB_PBCFG_H*/

