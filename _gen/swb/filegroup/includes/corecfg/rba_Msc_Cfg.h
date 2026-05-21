/*<RBHead>
 ***********************************************************************************************************************
 *                                                                                                                     *
 *                                                  ROBERT BOSCH GMBH                                                  *
 *                                                      STUTTGART                                                      *
 *                                                                                                                     *
 *                                    Alle Rechte vorbehalten - All rights reserved                                    *
 *                                                                                                                     *
 ***********************************************************************************************************************

 ***********************************************************************************************************************
 * Administrative information (automatically filled in by eASEE)
 ***********************************************************************************************************************
 *
 * $Filename__:$
 *
 * $Author____:$
 *
 * $Function__:$
 *
 ***********************************************************************************************************************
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
 ***********************************************************************************************************************
 *
 * $UniqueName:$
 * $Component_:$
 *
 ***********************************************************************************************************************
</RBHead>*/

#ifndef RBA_MSC_CFG_H
#define RBA_MSC_CFG_H

/*
 ***********************************************************************************************************************
 * Defines/Macros
 ***********************************************************************************************************************
*/

// general macros
#define RBA_MSC_CFG_MSC_IS_CONFIGURED
#define RBA_MSC_CFG_DEV_ERR_DET                                         STD_ON
#define RBA_MSC_CFG_ASYNC_MODE                                          STD_ON
#define RBA_MSC_CFG_MON_LVL                                             2u
#define RBA_MSC_CFG_NR_US_FRMS_ALL_MAX                                  45u
#define RBA_MSC_CFG_NR_PRIO_MAX                                         2u


// HW unit IDs
#define RBA_MSC_CFG_HWUNIT_MSC0                                         0u
#define RBA_MSC_CFG_HWUNIT_MSC2                                         1u
#define RBA_MSC_CFG_NR_HWUNIT_MAX                                       2u


// device IDs
#define rba_MscConf_rba_Msc_Dev_CJ950_01                                0u
#define rba_MscConf_rba_Msc_Dev_CJ950_02                                1u
#define rba_MscConf_rba_Msc_Dev_CJ950_03                                2u
#define RBA_MSC_CFG_NR_DEV_MAX                                          3u


// command IDs
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_RD_CONFIG4            0u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_RD_CONREGS            1u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_RD_DIAREG67           2u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_RD_DIAREGS            3u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_RD_PVMT               4u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_RD_PVMT_CONFIG        5u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG1            6u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG1516         7u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG1516_TSTPLS  8u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG2            9u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG3            10u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG4            11u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_CONREG4_ABE_IMPACT 12u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_RST                13u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_01_WR_START              14u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_RD_CONFIG4            15u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_RD_CONREGS            16u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_RD_DIAREG67           17u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_RD_DIAREGS            18u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_RD_PVMT               19u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_RD_PVMT_CONFIG        20u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG1            21u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG1516         22u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG1516_TSTPLS  23u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG2            24u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG3            25u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG4            26u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_CONREG4_ABE_IMPACT 27u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_RST                28u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_02_WR_START              29u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_RD_CONFIG4            30u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_RD_CONREGS            31u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_RD_DIAREG67           32u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_RD_DIAREGS            33u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_RD_PVMT               34u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_RD_PVMT_CONFIG        35u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG1            36u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG1516         37u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG1516_TSTPLS  38u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG2            39u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG3            40u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG4            41u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_CONREG4_ABE_IMPACT 42u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_RST                43u
#define rba_MscConf_rba_Msc_Cmd_rba_IoExtCJ950_03_WR_START              44u
#define RBA_MSC_CFG_NR_CMD_MAX                                          45u


// signal IDs
#define rba_MscConf_rba_Msc_Sig_A_S_LDP                                 0u
#define rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_1A                       1u
#define rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_1B                       2u
#define rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_2A                       3u
#define rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_2B                       4u
#define rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_3A                       5u
#define rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_3B                       6u
#define rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_4A                       7u
#define rba_MscConf_rba_Msc_Sig_DUMMY_A_P_AVSA_4B                       8u
#define rba_MscConf_rba_Msc_Sig_DUMMY_ColdStartValve_PS                 9u
#define rba_MscConf_rba_Msc_Sig_DUMMY_HFM_PS                            10u
#define rba_MscConf_rba_Msc_Sig_DUMMY_P_WGV                             11u
#define rba_MscConf_rba_Msc_Sig_EMDmp0_O_D                              12u
#define rba_MscConf_rba_Msc_Sig_EMDmp1_O_D                              13u
#define rba_MscConf_rba_Msc_Sig_EngSpd_O_P                              14u
#define rba_MscConf_rba_Msc_Sig_Fan0_O_P                                15u
#define rba_MscConf_rba_Msc_Sig_HEGO_adS2B1HtrPs                        16u
#define rba_MscConf_rba_Msc_Sig_KPE_O_P                                 17u
#define rba_MscConf_rba_Msc_Sig_OILPCTL_O_D                             18u
#define rba_MscConf_rba_Msc_Sig_P_LBK                                   19u
#define rba_MscConf_rba_Msc_Sig_P_SUV                                   20u
#define rba_MscConf_rba_Msc_Sig_P_TEV                                   21u
#define rba_MscConf_rba_Msc_Sig_PortPhaIntkB1                           22u
#define rba_MscConf_rba_Msc_Sig_rba_IoExtCj135_HtrCtrl0                 23u
#define RBA_MSC_CFG_NR_SIG_MAX                                          24u


// redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1
#define rba_Msc_Config                                                  rba_Msc_ConfigSet_4Cyl


/*
 ***********************************************************************************************************************
 * Type definitions
 ***********************************************************************************************************************
*/

// enum type for post build initialization
typedef enum
{
    rba_Msc_Cfg_rba_Msc_ConfigSet_4Cyl_e,
    rba_Msc_Cfg_nrPbCfg_e
} rba_Msc_ConfigType;

// type def for MSC command index
typedef uint8 rba_Msc_idxCmd_tuo;

// type def for MSC command value
typedef uint16 rba_Msc_xCmdVal_tuo;

// type def for MSC signal index
typedef uint8 rba_Msc_idxSig_tuo;



/*
 ***********************************************************************************************************************
 * Extern declarations
 ***********************************************************************************************************************
*/

#define  RBA_MSC_START_SEC_CONST_SLOW_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"
extern const rba_Msc_ConfigType rba_Msc_ConfigSet_4Cyl;
#define  RBA_MSC_STOP_SEC_CONST_SLOW_UNSPECIFIED
#include "rba_Msc_Cfg_MemMap.h"



#endif

/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/

/*<RBHead>
 ***********************************************************************************************************************
 * End of header file: $Name______:$
 ***********************************************************************************************************************
</RBHead>*/
