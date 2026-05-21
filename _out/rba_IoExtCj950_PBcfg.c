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
//---------------------------------------------------------------------------------------------------------------------
// Includes
//---------------------------------------------------------------------------------------------------------------------
#include "rba_IoExtCj950_Prv.h"

#if (RBA_IOEXTCJ950_CFG_MODULE_ACTIVE == STD_ON)

//---------------------------------------------------------------------------------------------------------------------
// Configuration data
//---------------------------------------------------------------------------------------------------------------------

#define  RBA_IOEXTCJ950_START_SEC_CONST_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

// The Configuration values for the rba_IoExtCj950_ConfigSet_4Cyl set 
static const rba_IoExtCj950_ConfigReg_tst rba_IoExtCj950_ConfigSet_4Cyl_Config_cast[RBA_IOEXTCJ950_4CYL_NUM_DEV] = 
{
    {
        255,           //Initialization values for configreg1
        255,           //Initialization values for configreg2
        127,           //Initialization values for configreg3
        246,           //Initialization values for configreg4
        221,         //Initialization values for OUT1516
        221          //Keep state values for OUT1516
    },
    {
        255,           //Initialization values for configreg1
        255,           //Initialization values for configreg2
        127,           //Initialization values for configreg3
        246,           //Initialization values for configreg4
        205,         //Initialization values for OUT1516
        205          //Keep state values for OUT1516
    },
    {
        255,           //Initialization values for configreg1
        255,           //Initialization values for configreg2
        127,           //Initialization values for configreg3
        246,           //Initialization values for configreg4
        221,         //Initialization values for OUT1516
        221          //Keep state values for OUT1516
    },
};

// The signal Configuration values for the rba_IoExtCj950_ConfigSet_4Cyl set 
static const rba_IoExtCj950_SignalConfig_tst rba_IoExtCj950_ConfigSet_4Cyl_SignalCfg_cast[RBA_IOEXTCJ950_MAX_SIGNALS]=
{
/* ---------------------- A_S_EKPR -------------------*/
    {
        32768,
        800,
        800,
        0xFFFF,
        rba_IoExtLib_Sig_Cj950__A_S_EKPR,
        2,
        16,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- A_S_LDP -------------------*/
    {
        16,
        800,
        800,
        rba_MscConf_rba_Msc_Sig_A_S_LDP,
        rba_IoExtLib_Sig_Cj950__A_S_LDP,
        1,
        5,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- DUMMY_A_P_AVSA_1A -------------------*/
    {
        16,
        0x00,
        0x00,
        rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_1A,
        RBA_IOEXTLIB_UNDEFINED_SIGNAL,
        3,
        5,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- DUMMY_A_P_AVSA_1B -------------------*/
    {
        64,
        0x00,
        0x00,
        rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_1B,
        RBA_IOEXTLIB_UNDEFINED_SIGNAL,
        3,
        7,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- DUMMY_A_P_AVSA_2A -------------------*/
    {
        256,
        0x00,
        0x00,
        rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_2A,
        RBA_IOEXTLIB_UNDEFINED_SIGNAL,
        3,
        9,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- DUMMY_A_P_AVSA_2B -------------------*/
    {
        1024,
        0x00,
        0x00,
        rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_2B,
        RBA_IOEXTLIB_UNDEFINED_SIGNAL,
        3,
        11,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- DUMMY_A_P_AVSA_3A -------------------*/
    {
        32,
        0x00,
        0x00,
        rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_3A,
        RBA_IOEXTLIB_UNDEFINED_SIGNAL,
        3,
        6,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- DUMMY_A_P_AVSA_3B -------------------*/
    {
        128,
        0x00,
        0x00,
        rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_3B,
        RBA_IOEXTLIB_UNDEFINED_SIGNAL,
        3,
        8,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- DUMMY_A_P_AVSA_4A -------------------*/
    {
        512,
        0x00,
        0x00,
        rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_4A,
        RBA_IOEXTLIB_UNDEFINED_SIGNAL,
        3,
        10,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- DUMMY_A_P_AVSA_4B -------------------*/
    {
        2048,
        0x00,
        0x00,
        rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_4B,
        RBA_IOEXTLIB_UNDEFINED_SIGNAL,
        3,
        12,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- DUMMY_ColdStartValve_PS -------------------*/
    {
        512,
        0x00,
        0x00,
        rba_MscConf_rba_Msc_Sig_DUMMY_ColdStartValve_PS,
        RBA_IOEXTLIB_UNDEFINED_SIGNAL,
        1,
        10,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- DUMMY_HFM_PS -------------------*/
    {
        131072,
        0x00,
        0x00,
        rba_MscConf_rba_Msc_Sig_DUMMY_HFM_PS,
        RBA_IOEXTLIB_UNDEFINED_SIGNAL,
        2,
        18,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- DUMMY_P_WGV -------------------*/
    {
        128,
        0x00,
        0x00,
        rba_MscConf_rba_Msc_Sig_DUMMY_P_WGV,
        RBA_IOEXTLIB_UNDEFINED_SIGNAL,
        1,
        8,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- EMDmp0_O_D -------------------*/
    {
        2,
        800,
        800,
        rba_MscConf_rba_Msc_Sig_EMDmp0_O_D,
        rba_IoExtLib_Sig_Cj950__EMDmp0_O_D,
        1,
        2,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- EMDmp1_O_D -------------------*/
    {
        8,
        800,
        800,
        rba_MscConf_rba_Msc_Sig_EMDmp1_O_D,
        rba_IoExtLib_Sig_Cj950__EMDmp1_O_D,
        1,
        4,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- HEGO_adS2B1HtrPs -------------------*/
    {
        1,
        800,
        800,
        rba_MscConf_rba_Msc_Sig_HEGO_adS2B1HtrPs,
        rba_IoExtLib_Sig_Cj950__HEGO_adS2B1HtrPs,
        2,
        1,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- OILPCTL_O_D -------------------*/
    {
        2,
        800,
        800,
        rba_MscConf_rba_Msc_Sig_OILPCTL_O_D,
        rba_IoExtLib_Sig_Cj950__OILPCTL_O_D,
        2,
        2,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- P_LBK -------------------*/
    {
        4096,
        390,
        390,
        rba_MscConf_rba_Msc_Sig_P_LBK,
        rba_IoExtLib_Sig_Cj950__P_LBK,
        1,
        13,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- P_SUV -------------------*/
    {
        512,
        800,
        800,
        rba_MscConf_rba_Msc_Sig_P_SUV,
        rba_IoExtLib_Sig_Cj950__P_SUV,
        2,
        10,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- SCtPmp2_O_D -------------------*/
    {
        32768,
        390,
        390,
        0xFFFF,
        rba_IoExtLib_Sig_Cj950__SCtPmp2_O_D,
        1,
        16,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- Stm_PwrStg1 -------------------*/
    {
        16384,
        10,
        10,
        0xFFFF,
        rba_IoExtLib_Sig_Cj950__Stm_PwrStg1,
        3,
        15,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- Stm_PwrStg2 -------------------*/
    {
        32768,
        10,
        10,
        0xFFFF,
        rba_IoExtLib_Sig_Cj950__Stm_PwrStg2,
        3,
        16,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE        /* Ol diagnosis current is enabled */
    },
/* ---------------------- EngSpd_O_P -------------------*/
    {
        65536,
        10,
        10,
        rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_EngSpd_O_P,
        rba_IoExtLib_Sig_Cj950__EngSpd_O_P,
        1,
        17,
        RBA_IOEXTCJ950_PWM_LOW,
        FALSE      /* Ol diagnosis current is enabled */ 
    },
/* ---------------------- Fan0_O_P -------------------*/
    {
        131072,
        10,
        10,
        rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_Fan0_O_P,
        rba_IoExtLib_Sig_Cj950__Fan0_O_P,
        1,
        18,
        RBA_IOEXTCJ950_PWM_LOW,
        FALSE      /* Ol diagnosis current is enabled */ 
    },
/* ---------------------- KPE_O_P -------------------*/
    {
        65536,
        10,
        10,
        rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_KPE_O_P,
        rba_IoExtLib_Sig_Cj950__KPE_O_P,
        2,
        17,
        RBA_IOEXTCJ950_PWM_LOW,
        FALSE      /* Ol diagnosis current is enabled */ 
    },
/* ---------------------- P_TEV -------------------*/
    {
        256,
        10,
        10,
        rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_P_TEV,
        rba_IoExtLib_Sig_Cj950__P_TEV,
        1,
        9,
        RBA_IOEXTCJ950_PWM_HIGH,
        FALSE      /* Ol diagnosis current is enabled */ 
    },
/* ---------------------- PortPhaIntkB1 -------------------*/
    {
        1,
        10,
        10,
        rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_PortPhaIntkB1,
        rba_IoExtLib_Sig_Cj950__PortPhaIntkB1,
        1,
        1,
        RBA_IOEXTCJ950_PWM_HIGH,
        FALSE      /* Ol diagnosis current is enabled */ 
    },
/* ---------------------- rba_IoExtCj135_HtrCtrl0 -------------------*/
    {
        4,
        0x00,
        0x00,
        0xFFFF, /*dummy signal id for cdrv signal    */ 
        RBA_IOEXTLIB_UNDEFINED_SIGNAL,
        1,
        3,
        RBA_IOEXTCJ950_NO_PWM,   /*Not Pwm Signal*/
        FALSE      /* Ol diagnosis current is enabled */
    },

};



static const rba_IoExtCj950_CdrvPpty_tst rba_IoExtCj950_ConfigSet_4Cyl_CdrvPpty_ast[RBA_IOEXTCJ950_MAXCDRV_SIGNALS] = 
{
    {
        &rba_IoExtCj135_DiagCallback_Dev0 
    },

};
// Ext Lib device index for the rba_IoExtCj950_ConfigSet_4Cyl set 
static const rba_IoExtCj950_ExtLibDevId_tst rba_IoExtCj950_CfgSet_4Cyl_ExtLibDevIdx_cast[RBA_IOEXTCJ950_4CYL_NUM_DEV] = 
{
    {
        rba_IoExtLib_Cj950__DEV_01
    },
    {
        rba_IoExtLib_Cj950__DEV_02
    },
    {
        rba_IoExtLib_Cj950__DEV_03
    },
};


#define  RBA_IOEXTCJ950_STOP_SEC_CONST_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

#define  RBA_IOEXTCJ950_START_SEC_CONFIG_DATA_POSTBUILD_INIT_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H


static rba_IoExtCj950_PwmPpty_tst rba_IoExtCj950_ConfigSet_4Cyl_PwmPpty_ast[RBA_IOEXTCJ950_MAXPWM_SIGNALS]=
{
    {
        1800,
        16384,
        FALSE
    },
    {
        40000,
        0,
        FALSE
    },
    {
        50000,
        0,
        FALSE
    },
    {
        20000,
        0,
        FALSE
    },
    {
        4000,
        0,
        FALSE
    },

};

static rba_IoExtCj950_DioPpty_tst rba_IoExtCj950_ConfigSet_4Cyl_DioPpty_ast[RBA_IOEXTCJ950_MAXDIO_SIGNALS]=
{
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stIdle_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stIdle_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stIdle_e 
    },
    {
        rba_IoSigDio_stActive_e 
    },
    {
        rba_IoSigDio_stIdle_e 
    },
    {
        rba_IoSigDio_stIdle_e 
    },
    {
        rba_IoSigDio_stIdle_e 
    },

};

#define  RBA_IOEXTCJ950_STOP_SEC_CONFIG_DATA_POSTBUILD_INIT_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

#define  RBA_IOEXTCJ950_START_SEC_CONST_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

const rba_IoExtCj950_PbConfig_tst rba_IoExtCj950_ConfigSets_acst[RBA_IOEXTCJ950_NUM_DATASETS] = 
{
    {
        rba_IoExtCj950_ConfigSet_4Cyl_Config_cast,
        rba_IoExtCj950_ConfigSet_4Cyl_SignalCfg_cast,
        rba_IoExtCj950_ConfigSet_4Cyl_DioPpty_ast,
        rba_IoExtCj950_ConfigSet_4Cyl_PwmPpty_ast,
        rba_IoExtCj950_ConfigSet_4Cyl_CdrvPpty_ast,
        NULL_PTR,
        rba_IoExtCj950_CfgSet_4Cyl_ExtLibDevIdx_cast,
        rba_IoExtLibConf_rba_IoExtLibTimer_CJ950,
        3
    },

};


#define  RBA_IOEXTCJ950_STOP_SEC_CONST_CONFIG_DATA_POSTBUILD_UNSPECIFIED
#include RBA_IOEXTCJ950_MEMMAP_H

#define  RBA_IOEXTCJ950_START_SEC_CONST_32
#include RBA_IOEXTCJ950_MEMMAP_H

// Post-build data set index
const uint32 rba_IoExtCj950_ConfigSet_4Cyl = 0;


#define  RBA_IOEXTCJ950_STOP_SEC_CONST_32
#include RBA_IOEXTCJ950_MEMMAP_H

#endif

