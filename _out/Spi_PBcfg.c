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


/*
 ***********************************************************************************************************************
 * Includes
 ***********************************************************************************************************************
*/

#include "Spi.h"
#include "Spi_Prv.h"

#include "Os.h"


/*
 ***********************************************************************************************************************
 * Constant configuration (HW independent)
 ***********************************************************************************************************************
*/

// channel configuration
//----------------------------------------------------------------------------------------------------------------------
#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
const Spi_NumberOfDataType Spi_Prv_xChCfg_aacou[Spi_Cfg_nrPbCfg_e][SPI_ABS_MAX_CHANNEL] =
{
    // channel configuration for post build variant SpiDriver_4Cyl
    {
        1u,     // channel IgnClPs_IC0_Seq0_Ch0_RdId (ID 0)
        1u,     // channel IgnClPs_IC0_Seq1_Ch0_RdDiag (ID 1)
        2u,     // channel L9959_1_1_MonReadDia_Ch (ID 2)
        5u,     // channel L9959_1_1_MonWrStatconBug_Ch (ID 3)
        1u,     // channel L9959_1_1_MonWrStatcon_Ch (ID 4)
        1u,     // channel L9959_1_1_ReadConf_Ch (ID 5)
        3u,     // channel L9959_1_1_ReadDia_Ch (ID 6)
        1u,     // channel L9959_1_1_ReadId_Ch (ID 7)
        1u,     // channel L9959_1_1_ReadRev_Ch (ID 8)
        1u,     // channel L9959_1_1_ReadSpec_Ch (ID 9)
        8u,     // channel L9959_1_1_TogConfBug_Ch (ID 10)
        2u,     // channel L9959_1_1_TogConf_Ch (ID 11)
        4u,     // channel L9959_1_1_WriteConfBug_Ch (ID 12)
        1u,     // channel L9959_1_1_WriteConf_Ch (ID 13)
        8u,     // channel L9959_1_1_WriteDiaBug_Ch (ID 14)
        2u,     // channel L9959_1_1_WriteDia_Ch (ID 15)
        4u,     // channel L9959_1_1_WriteSpecBug_Ch (ID 16)
        1u,     // channel L9959_1_1_WriteSpec_Ch (ID 17)
        2u,     // channel L9959_2_1_MonReadDia_Ch (ID 18)
        5u,     // channel L9959_2_1_MonWrStatconBug_Ch (ID 19)
        1u,     // channel L9959_2_1_MonWrStatcon_Ch (ID 20)
        1u,     // channel L9959_2_1_ReadConf_Ch (ID 21)
        3u,     // channel L9959_2_1_ReadDia_Ch (ID 22)
        1u,     // channel L9959_2_1_ReadId_Ch (ID 23)
        1u,     // channel L9959_2_1_ReadRev_Ch (ID 24)
        1u,     // channel L9959_2_1_ReadSpec_Ch (ID 25)
        8u,     // channel L9959_2_1_TogConfBug_Ch (ID 26)
        2u,     // channel L9959_2_1_TogConf_Ch (ID 27)
        4u,     // channel L9959_2_1_WriteConfBug_Ch (ID 28)
        1u,     // channel L9959_2_1_WriteConf_Ch (ID 29)
        8u,     // channel L9959_2_1_WriteDiaBug_Ch (ID 30)
        2u,     // channel L9959_2_1_WriteDia_Ch (ID 31)
        4u,     // channel L9959_2_1_WriteSpecBug_Ch (ID 32)
        1u,     // channel L9959_2_1_WriteSpec_Ch (ID 33)
        2u,     // channel SMP480_01_ReadDevId_cha (ID 34)
        2u,     // channel SMP480_01_ReadPresDataPre_cha (ID 35)
        2u,     // channel SMP480_01_ReadPresData_cha (ID 36)
        2u,     // channel SMP480_01_ReadStatReg_cha (ID 37)
        2u,     // channel SMP480_01_ReadTempDataPre_cha (ID 38)
        2u,     // channel SMP480_01_ReadTempData_cha (ID 39)
        2u,     // channel SMP480_01_ResetCmd1_cha (ID 40)
        2u,     // channel SMP480_01_ResetCmd2_cha (ID 41)
        2u,     // channel SMP480_01_ResetCmd3_cha (ID 42)
        2u,     // channel SMP480_01_SupIntBusErrCmd1_cha (ID 43)
        2u,     // channel SMP480_01_SupIntBusErrCmd2_cha (ID 44)
        2u,     // channel SMP480_01_WriteStatReg_cha (ID 45)
        4u,     // channel rba_IoExtCj135_Dev0_ConfDsp_Cha (ID 46)
        8u,     // channel rba_IoExtCj135_Dev0_Diag_Cha (ID 47)
        11u,    // channel rba_IoExtCj135_Dev0_Ini_Cha (ID 48)
        4u,     // channel rba_IoExtCj135_Dev0_IpOff_Cha (ID 49)
        4u,     // channel rba_IoExtCj135_Dev0_Mode_Cha (ID 50)
        17u,    // channel rba_IoExtCj135_Dev0_RdRam1_Cha (ID 51)
        17u,    // channel rba_IoExtCj135_Dev0_RdRam2_Cha (ID 52)
        17u,    // channel rba_IoExtCj135_Dev0_RdRam3_Cha (ID 53)
        17u,    // channel rba_IoExtCj135_Dev0_RdRam4_Cha (ID 54)
        4u,     // channel rba_IoExtCj135_Dev0_RefPat_Cha (ID 55)
        3u,     // channel rba_IoExtCj135_Dev0_Softrst_Cha (ID 56)
        4u,     // channel rba_IoExtCj135_Dev0_SteerPat_Cha (ID 57)
        4u,     // channel rba_IoExtCj135_Dev0_Trim_Cha (ID 58)
        4u,     // channel rba_IoExtCj135_Dev0_UnSet_Cha (ID 59)
        3u,     // channel rba_IoExtCj135_Dev0_Unb0_Cha (ID 60)
        3u,     // channel rba_IoExtCj135_Dev0_Unb1_Cha (ID 61)
        4u,     // channel rba_IoExtCj135_Dev0_Unb2_Cha (ID 62)
        3u,     // channel rba_IoExtCj135_Dev0_Up0Ln_Cha (ID 63)
        4u,     // channel rba_IoExtCj135_Dev0_Up0Rch_Cha (ID 64)
        3u,     // channel rba_IoExtCj135_Dev0_Upb0_Cha (ID 65)
        3u,     // channel rba_IoExtCj135_Dev0_Upb1_Cha (ID 66)
        4u,     // channel rba_IoExtCj135_Dev0_Upb2_Cha (ID 67)
        7u,     // channel rba_IoExtCy327_0_ASWSet_Seq_00_Cha (ID 68)
        2u,     // channel rba_IoExtCy327_0_DIAGet_Seq_00_Cha (ID 69)
        8u,     // channel rba_IoExtCy327_0_INISet_Seq_00_Cha (ID 70)
        7u,     // channel rba_IoExtCy327_0_MRSet_Seq_00_Cha (ID 71)
        2u,     // channel rba_IoExtCy327_0_NVRrd_Seq_00_Cha (ID 72)
        4u,     // channel rba_IoExtCy327_0_NVRwr_Seq_00_Cha (ID 73)
        8u,     // channel rba_IoExtCy327_0_PSOFSet_Seq_00_Cha (ID 74)
        15u,    // channel rba_IoExtCy327_0_PWRGet_Seq_00_Cha (ID 75)
        3u,     // channel rba_IoExtCy327_0_PWRSetInitReg_Seq_00_Cha (ID 76)
        7u,     // channel rba_IoExtCy327_0_PWRSet_Seq_00_Cha (ID 77)
        3u,     // channel rba_IoExtCy327_0_QERGet_Seq_00_Cha (ID 78)
        1u,     // channel rba_IoExtCy327_0_RdInit_Seq_00_Cha (ID 79)
        4u,     // channel rba_IoExtCy327_0_STCGet_Seq_00_Cha (ID 80)
        4u,     // channel rba_IoExtCy327_0_STCRegSet_Seq_00_Cha (ID 81)
        15u,    // channel rba_IoExtCy327_0_STCSet_Seq_00_Cha (ID 82)
        3u,     // channel rba_IoExtCy327_0_SWRst_Seq_00_Cha (ID 83)
        3u,     // channel rba_IoExtCy327_0_StcConSet_Seq_00_Cha (ID 84)
        11u,    // channel rba_IoExtCy327_0_TI0Set_Seq_00_Cha (ID 85)
        10u,    // channel rba_IoExtCy327_0_TI1Set_Seq_00_Cha (ID 86)
        10u,    // channel rba_IoExtCy327_0_TI2Set_Seq_00_Cha (ID 87)
        4u,     // channel rba_IoExtCy327_0_TIMSet_Seq_00_Cha (ID 88)
        1u,     // channel rba_IoExtCy327_0_WDAGet_Seq_00_Cha (ID 89)
        4u,     // channel rba_IoExtFscSrv_D0_Clk_00 (ID 90)
        677u,   // channel rba_IoExtFscSrv_D0_Co1_00 (ID 91)
        436u,   // channel rba_IoExtFscSrv_D0_Co2_00 (ID 92)
        2u,     // channel rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00 (ID 93)
        2u,     // channel rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00 (ID 94)
        2u,     // channel rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00 (ID 95)
        2u,     // channel rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00 (ID 96)
        2u,     // channel rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00 (ID 97)
        2u,     // channel rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00 (ID 98)
        2u,     // channel rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00 (ID 99)
        2u,     // channel rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00 (ID 100)
        2u,     // channel rba_IoExtFscSrv_D0_Dve_00 (ID 101)
        2u,     // channel rba_IoExtFscSrv_D0_Exe_00 (ID 102)
        2u,     // channel rba_IoExtFscSrv_D0_Exe_01 (ID 103)
        2u,     // channel rba_IoExtFscSrv_D0_Exe_02 (ID 104)
        2u,     // channel rba_IoExtFscSrv_D0_Exe_03 (ID 105)
        2u,     // channel rba_IoExtFscSrv_D0_Exe_04 (ID 106)
        2u,     // channel rba_IoExtFscSrv_D0_Exe_05 (ID 107)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00 (ID 108)
        5u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00 (ID 109)
        7u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00 (ID 110)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00 (ID 111)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00 (ID 112)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00 (ID 113)
        32u,    // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00 (ID 114)
        17u,    // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01 (ID 115)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00 (ID 116)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00 (ID 117)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00 (ID 118)
        7u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00 (ID 119)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00 (ID 120)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00 (ID 121)
        5u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00 (ID 122)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00 (ID 123)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00 (ID 124)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00 (ID 125)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00 (ID 126)
        2u,     // channel rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00 (ID 127)
        2u,     // channel rba_IoExtFscSrv_D0_Isr_00 (ID 128)
        2u,     // channel rba_IoExtFscSrv_D0_Isr_01 (ID 129)
        6u,     // channel rba_IoExtFscSrv_D0_Isr_02 (ID 130)
        4u,     // channel rba_IoExtFscSrv_D0_Isr_03 (ID 131)
        16u,    // channel rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00 (ID 132)
        5u,     // channel rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00 (ID 133)
        3u,     // channel rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00 (ID 134)
        5u,     // channel rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00 (ID 135)
        2u,     // channel rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00 (ID 136)
        16u,    // channel rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00 (ID 137)
        2u,     // channel rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00 (ID 138)
        5u,     // channel rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00 (ID 139)
        3u,     // channel rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00 (ID 140)
        5u,     // channel rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00 (ID 141)
        2u,     // channel rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00 (ID 142)
        2u,     // channel rba_IoExtFscSrv_D0_RegMon_00 (ID 143)
        10u,    // channel rba_IoExtFscSrv_D0_Reg_00 (ID 144)
        8u,     // channel rba_IoExtFscSrv_D0_Reg_01 (ID 145)
        6u,     // channel rba_IoExtFscSrv_D0_Reg_02 (ID 146)
        3u,     // channel rba_IoExtFscSrv_D0_Reg_03 (ID 147)
        138u,   // channel rba_IoExtFscSrv_D0_Reg_04 (ID 148)
        2u,     // channel rba_IoExtFscSrv_D0_St1_00 (ID 149)
        2u,     // channel rba_IoExtFscSrv_D0_St1_01 (ID 150)
        2u,     // channel rba_IoExtFscSrv_D0_St1_02 (ID 151)
        2u,     // channel rba_IoExtFscSrv_D0_St2_00 (ID 152)
        2u,     // channel rba_IoExtFscSrv_D0_St2_01 (ID 153)
        2u,     // channel rba_IoExtFscSrv_D0_St2_02 (ID 154)
        2u,     // channel rba_IoExtFscSrv_D0_Sta_00 (ID 155)
        2u,     // channel rba_IoExtFscSrv_D0_Sta_01 (ID 156)
        2u,     // channel rba_IoExtFscSrv_D0_Sta_02 (ID 157)
        2u,     // channel rba_IoExtFscSrv_D0_Sta_03 (ID 158)
        2u,     // channel rba_IoExtFscSrv_D0_Sta_04 (ID 159)
        2u,     // channel rba_IoExtFscSrv_D0_Ver_00 (ID 160)
        2u,     // channel rba_IoExtFscSrv_D0_Ver_01 (ID 161)
        2u,     // channel rba_IoExtFscSrv_D0_Ver_02 (ID 162)
        2u,     // channel rba_IoExtFscSrv_D0_Ver_03 (ID 163)
        2u,     // channel rba_IoExtFscSrv_D0_Ver_04 (ID 164)
        2u,     // channel rba_IoExtFscSrv_D0_Ver_05 (ID 165)
    },
};
#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


// channel list configuration array, referenced by jobs
//----------------------------------------------------------------------------------------------------------------------
#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
const Spi_ChannelType Spi_Prv_xChList_acuo[166u] =
{
    0u,
    1u,
    2u,
    3u,
    4u,
    5u,
    6u,
    7u,
    8u,
    9u,
    10u,
    11u,
    12u,
    13u,
    14u,
    15u,
    16u,
    17u,
    18u,
    19u,
    20u,
    21u,
    22u,
    23u,
    24u,
    25u,
    26u,
    27u,
    28u,
    29u,
    30u,
    31u,
    32u,
    33u,
    34u,
    35u,
    36u,
    37u,
    38u,
    39u,
    40u,
    41u,
    42u,
    43u,
    44u,
    45u,
    46u,
    47u,
    48u,
    49u,
    50u,
    51u,
    52u,
    53u,
    54u,
    55u,
    56u,
    57u,
    58u,
    59u,
    60u,
    61u,
    62u,
    63u,
    64u,
    65u,
    66u,
    67u,
    68u,
    69u,
    70u,
    71u,
    72u,
    73u,
    74u,
    75u,
    76u,
    77u,
    78u,
    79u,
    80u,
    81u,
    82u,
    83u,
    84u,
    85u,
    86u,
    87u,
    88u,
    89u,
    90u,
    91u,
    92u,
    93u,
    94u,
    95u,
    96u,
    97u,
    98u,
    99u,
    100u,
    101u,
    102u,
    103u,
    104u,
    105u,
    106u,
    107u,
    108u,
    109u,
    110u,
    111u,
    112u,
    113u,
    114u,
    115u,
    116u,
    117u,
    118u,
    119u,
    120u,
    121u,
    122u,
    123u,
    124u,
    125u,
    126u,
    127u,
    128u,
    129u,
    130u,
    131u,
    132u,
    133u,
    134u,
    135u,
    136u,
    137u,
    138u,
    139u,
    140u,
    141u,
    142u,
    143u,
    144u,
    145u,
    146u,
    147u,
    148u,
    149u,
    150u,
    151u,
    152u,
    153u,
    154u,
    155u,
    156u,
    157u,
    158u,
    159u,
    160u,
    161u,
    162u,
    163u,
    164u,
    165u,
};
#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


// job configuration
//----------------------------------------------------------------------------------------------------------------------
#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
const Spi_Prv_xJobCfg_tst Spi_Prv_xJobCfg_aacst[Spi_Cfg_nrPbCfg_e][SPI_ABS_MAX_JOB] =
{
    // void (* xJobEndNotif_pfct)(void);
    // Spi_DftDataType             xDftData_uo;
    // uint16                      idxChList_u16;
    // uint8                       nrChs_u8;
    // uint8                       idxPrio_u8;
    // Spi_HWUnitType              idxHwUnit_u8;
    // uint8                       idxDevCfg_u8;

    // job configuration for post build variant SpiDriver_4Cyl
    {
        // job IgnClPs_IC0_Seq0_Job0_RdId (ID 0)
        {
            NULL_PTR,
            0x00000000u,
            0u,
            1u,
            0u,
            0u,
            0u,
        },
        // job IgnClPs_IC0_Seq1_Job0_RdDiag (ID 1)
        {
            NULL_PTR,
            0x00000000u,
            1u,
            1u,
            0u,
            0u,
            0u,
        },
        // job L9959_1_1_MonReadDia_Job (ID 2)
        {
            NULL_PTR,
            0x0000FFFFu,
            2u,
            1u,
            1u,
            0u,
            1u,
        },
        // job L9959_1_1_MonWrStatconBug_Job (ID 3)
        {
            NULL_PTR,
            0x0000FFFFu,
            3u,
            1u,
            1u,
            0u,
            1u,
        },
        // job L9959_1_1_MonWrStatcon_Job (ID 4)
        {
            NULL_PTR,
            0x0000FFFFu,
            4u,
            1u,
            1u,
            0u,
            1u,
        },
        // job L9959_1_1_ReadConf_Job (ID 5)
        {
            NULL_PTR,
            0x0000FFFFu,
            5u,
            1u,
            0u,
            0u,
            1u,
        },
        // job L9959_1_1_ReadDia_Job (ID 6)
        {
            NULL_PTR,
            0x0000FFFFu,
            6u,
            1u,
            0u,
            0u,
            1u,
        },
        // job L9959_1_1_ReadId_Job (ID 7)
        {
            NULL_PTR,
            0x0000FFFFu,
            7u,
            1u,
            0u,
            0u,
            1u,
        },
        // job L9959_1_1_ReadRev_Job (ID 8)
        {
            NULL_PTR,
            0x0000FFFFu,
            8u,
            1u,
            0u,
            0u,
            1u,
        },
        // job L9959_1_1_ReadSpec_Job (ID 9)
        {
            NULL_PTR,
            0x0000FFFFu,
            9u,
            1u,
            0u,
            0u,
            1u,
        },
        // job L9959_1_1_TogConfBug_Job (ID 10)
        {
            NULL_PTR,
            0x0000FFFFu,
            10u,
            1u,
            1u,
            0u,
            1u,
        },
        // job L9959_1_1_TogConf_Job (ID 11)
        {
            NULL_PTR,
            0x0000FFFFu,
            11u,
            1u,
            1u,
            0u,
            1u,
        },
        // job L9959_1_1_WriteConfBug_Job (ID 12)
        {
            NULL_PTR,
            0x0000FFFFu,
            12u,
            1u,
            0u,
            0u,
            1u,
        },
        // job L9959_1_1_WriteConf_Job (ID 13)
        {
            NULL_PTR,
            0x0000FFFFu,
            13u,
            1u,
            0u,
            0u,
            1u,
        },
        // job L9959_1_1_WriteDiaBug_Job (ID 14)
        {
            NULL_PTR,
            0x0000FFFFu,
            14u,
            1u,
            0u,
            0u,
            1u,
        },
        // job L9959_1_1_WriteDia_Job (ID 15)
        {
            NULL_PTR,
            0x0000FFFFu,
            15u,
            1u,
            0u,
            0u,
            1u,
        },
        // job L9959_1_1_WriteSpecBug_Job (ID 16)
        {
            NULL_PTR,
            0x0000FFFFu,
            16u,
            1u,
            0u,
            0u,
            1u,
        },
        // job L9959_1_1_WriteSpec_Job (ID 17)
        {
            NULL_PTR,
            0x0000FFFFu,
            17u,
            1u,
            0u,
            0u,
            1u,
        },
        // job L9959_2_1_MonReadDia_Job (ID 18)
        {
            NULL_PTR,
            0x0000FFFFu,
            18u,
            1u,
            1u,
            0u,
            2u,
        },
        // job L9959_2_1_MonWrStatconBug_Job (ID 19)
        {
            NULL_PTR,
            0x0000FFFFu,
            19u,
            1u,
            1u,
            0u,
            2u,
        },
        // job L9959_2_1_MonWrStatcon_Job (ID 20)
        {
            NULL_PTR,
            0x0000FFFFu,
            20u,
            1u,
            1u,
            0u,
            2u,
        },
        // job L9959_2_1_ReadConf_Job (ID 21)
        {
            NULL_PTR,
            0x0000FFFFu,
            21u,
            1u,
            0u,
            0u,
            2u,
        },
        // job L9959_2_1_ReadDia_Job (ID 22)
        {
            NULL_PTR,
            0x0000FFFFu,
            22u,
            1u,
            0u,
            0u,
            2u,
        },
        // job L9959_2_1_ReadId_Job (ID 23)
        {
            NULL_PTR,
            0x0000FFFFu,
            23u,
            1u,
            0u,
            0u,
            2u,
        },
        // job L9959_2_1_ReadRev_Job (ID 24)
        {
            NULL_PTR,
            0x0000FFFFu,
            24u,
            1u,
            0u,
            0u,
            2u,
        },
        // job L9959_2_1_ReadSpec_Job (ID 25)
        {
            NULL_PTR,
            0x0000FFFFu,
            25u,
            1u,
            0u,
            0u,
            2u,
        },
        // job L9959_2_1_TogConfBug_Job (ID 26)
        {
            NULL_PTR,
            0x0000FFFFu,
            26u,
            1u,
            1u,
            0u,
            2u,
        },
        // job L9959_2_1_TogConf_Job (ID 27)
        {
            NULL_PTR,
            0x0000FFFFu,
            27u,
            1u,
            1u,
            0u,
            2u,
        },
        // job L9959_2_1_WriteConfBug_Job (ID 28)
        {
            NULL_PTR,
            0x0000FFFFu,
            28u,
            1u,
            0u,
            0u,
            2u,
        },
        // job L9959_2_1_WriteConf_Job (ID 29)
        {
            NULL_PTR,
            0x0000FFFFu,
            29u,
            1u,
            0u,
            0u,
            2u,
        },
        // job L9959_2_1_WriteDiaBug_Job (ID 30)
        {
            NULL_PTR,
            0x0000FFFFu,
            30u,
            1u,
            0u,
            0u,
            2u,
        },
        // job L9959_2_1_WriteDia_Job (ID 31)
        {
            NULL_PTR,
            0x0000FFFFu,
            31u,
            1u,
            0u,
            0u,
            2u,
        },
        // job L9959_2_1_WriteSpecBug_Job (ID 32)
        {
            NULL_PTR,
            0x0000FFFFu,
            32u,
            1u,
            0u,
            0u,
            2u,
        },
        // job L9959_2_1_WriteSpec_Job (ID 33)
        {
            NULL_PTR,
            0x0000FFFFu,
            33u,
            1u,
            0u,
            0u,
            2u,
        },
        // job SMP480_01_ReadDevId_job (ID 34)
        {
            NULL_PTR,
            0x0000FFFFu,
            34u,
            1u,
            0u,
            0u,
            3u,
        },
        // job SMP480_01_ReadPresDataPre_job (ID 35)
        {
            NULL_PTR,
            0x0000FFFFu,
            35u,
            1u,
            0u,
            0u,
            3u,
        },
        // job SMP480_01_ReadPresData_job (ID 36)
        {
            NULL_PTR,
            0x0000FFFFu,
            36u,
            1u,
            0u,
            0u,
            3u,
        },
        // job SMP480_01_ReadStatReg_job (ID 37)
        {
            NULL_PTR,
            0x0000FFFFu,
            37u,
            1u,
            0u,
            0u,
            3u,
        },
        // job SMP480_01_ReadTempDataPre_job (ID 38)
        {
            NULL_PTR,
            0x0000FFFFu,
            38u,
            1u,
            0u,
            0u,
            3u,
        },
        // job SMP480_01_ReadTempData_job (ID 39)
        {
            NULL_PTR,
            0x0000FFFFu,
            39u,
            1u,
            0u,
            0u,
            3u,
        },
        // job SMP480_01_Reset1_job (ID 40)
        {
            NULL_PTR,
            0x0000FFFFu,
            40u,
            1u,
            0u,
            0u,
            3u,
        },
        // job SMP480_01_Reset2_job (ID 41)
        {
            NULL_PTR,
            0x0000FFFFu,
            41u,
            1u,
            0u,
            0u,
            3u,
        },
        // job SMP480_01_ResetDummy_job (ID 42)
        {
            NULL_PTR,
            0x0000FFFFu,
            42u,
            1u,
            0u,
            0u,
            4u,
        },
        // job SMP480_01_SupIntBusErr1_job (ID 43)
        {
            NULL_PTR,
            0x0000FFFFu,
            43u,
            1u,
            0u,
            0u,
            3u,
        },
        // job SMP480_01_SupIntBusErr2_job (ID 44)
        {
            NULL_PTR,
            0x0000FFFFu,
            44u,
            1u,
            0u,
            0u,
            3u,
        },
        // job SMP480_01_WriteStatReg_job (ID 45)
        {
            NULL_PTR,
            0x0000FFFFu,
            45u,
            1u,
            0u,
            0u,
            3u,
        },
        // job rba_IoExtCj135_Dev0_ConfDsp_Job (ID 46)
        {
            NULL_PTR,
            0x0000FFFFu,
            46u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_Diag_Job (ID 47)
        {
            NULL_PTR,
            0x0000FFFFu,
            47u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_Ini_Job (ID 48)
        {
            NULL_PTR,
            0x0000FFFFu,
            48u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_IpOff_Job (ID 49)
        {
            NULL_PTR,
            0x0000FFFFu,
            49u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_Mode_Job (ID 50)
        {
            NULL_PTR,
            0x0000FFFFu,
            50u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_RdRam1_Job (ID 51)
        {
            NULL_PTR,
            0x0000FFFFu,
            51u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_RdRam2_Job (ID 52)
        {
            NULL_PTR,
            0x0000FFFFu,
            52u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_RdRam3_Job (ID 53)
        {
            NULL_PTR,
            0x0000FFFFu,
            53u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_RdRam4_Job (ID 54)
        {
            NULL_PTR,
            0x0000FFFFu,
            54u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_RefPat_Job (ID 55)
        {
            NULL_PTR,
            0x0000FFFFu,
            55u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_Softrst_Job (ID 56)
        {
            NULL_PTR,
            0x0000FFFFu,
            56u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_SteerPat_Job (ID 57)
        {
            NULL_PTR,
            0x0000FFFFu,
            57u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_Trim_Job (ID 58)
        {
            NULL_PTR,
            0x0000FFFFu,
            58u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_UnSet_Job (ID 59)
        {
            NULL_PTR,
            0x0000FFFFu,
            59u,
            1u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_Unbx_Job (ID 60)
        {
            NULL_PTR,
            0x0000FFFFu,
            60u,
            3u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_Up0_Job (ID 61)
        {
            NULL_PTR,
            0x0000FFFFu,
            63u,
            2u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCj135_Dev0_Upbx_Job (ID 62)
        {
            NULL_PTR,
            0x0000FFFFu,
            65u,
            3u,
            0u,
            0u,
            5u,
        },
        // job rba_IoExtCy327_0_ASWSet_Seq_00_Job (ID 63)
        {
            NULL_PTR,
            0x0000FFFFu,
            68u,
            1u,
            1u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_DIAGet_Seq_00_Job (ID 64)
        {
            NULL_PTR,
            0x0000FFFFu,
            69u,
            1u,
            1u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_INISet_Seq_00_Job (ID 65)
        {
            NULL_PTR,
            0x0000FFFFu,
            70u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_MRSet_Seq_00_Job (ID 66)
        {
            NULL_PTR,
            0x0000FFFFu,
            71u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_NVRrd_Seq_00_Job (ID 67)
        {
            NULL_PTR,
            0x0000FFFFu,
            72u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_NVRwr_Seq_00_Job (ID 68)
        {
            NULL_PTR,
            0x0000FFFFu,
            73u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_PSOFSet_Seq_00_Job (ID 69)
        {
            NULL_PTR,
            0x0000FFFFu,
            74u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_PWRGet_Seq_00_Job (ID 70)
        {
            NULL_PTR,
            0x0000FFFFu,
            75u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_PWRSetInitReg_Seq_00_Job (ID 71)
        {
            NULL_PTR,
            0x0000FFFFu,
            76u,
            1u,
            1u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_PWRSet_Seq_00_Job (ID 72)
        {
            NULL_PTR,
            0x0000FFFFu,
            77u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_QERGet_Seq_00_Job (ID 73)
        {
            NULL_PTR,
            0x0000FFFFu,
            78u,
            1u,
            1u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_RdInit_Seq_00_Job (ID 74)
        {
            NULL_PTR,
            0x0000FFFFu,
            79u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_STCGet_Seq_00_Job (ID 75)
        {
            NULL_PTR,
            0x0000FFFFu,
            80u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_STCRegSet_Seq_00_Job (ID 76)
        {
            NULL_PTR,
            0x0000FFFFu,
            81u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_STCSet_Seq_00_Job (ID 77)
        {
            NULL_PTR,
            0x0000FFFFu,
            82u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_SWRst_Seq_00_Job (ID 78)
        {
            NULL_PTR,
            0x0000FFFFu,
            83u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_StcConSet_Seq_00_Job (ID 79)
        {
            NULL_PTR,
            0x0000FFFFu,
            84u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_TI0Set_Seq_00_Job (ID 80)
        {
            NULL_PTR,
            0x0000FFFFu,
            85u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_TI1Set_Seq_00_Job (ID 81)
        {
            NULL_PTR,
            0x0000FFFFu,
            86u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_TI2Set_Seq_00_Job (ID 82)
        {
            NULL_PTR,
            0x0000FFFFu,
            87u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_TIMSet_Seq_00_Job (ID 83)
        {
            NULL_PTR,
            0x0000FFFFu,
            88u,
            1u,
            1u,
            0u,
            6u,
        },
        // job rba_IoExtCy327_0_WDAGet_Seq_00_Job (ID 84)
        {
            NULL_PTR,
            0x0000FFFFu,
            89u,
            1u,
            0u,
            0u,
            6u,
        },
        // job rba_IoExtFscSrv_D0_Clk_00_job (ID 85)
        {
            NULL_PTR,
            0x0000FFFFu,
            90u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Co1_00_job (ID 86)
        {
            NULL_PTR,
            0x0000FFFFu,
            91u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Co2_00_job (ID 87)
        {
            NULL_PTR,
            0x0000FFFFu,
            92u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_job (ID 88)
        {
            NULL_PTR,
            0x0000FFFFu,
            93u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_job (ID 89)
        {
            NULL_PTR,
            0x0000FFFFu,
            94u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_job (ID 90)
        {
            NULL_PTR,
            0x0000FFFFu,
            95u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_job (ID 91)
        {
            NULL_PTR,
            0x0000FFFFu,
            96u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_job (ID 92)
        {
            NULL_PTR,
            0x0000FFFFu,
            97u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_job (ID 93)
        {
            NULL_PTR,
            0x0000FFFFu,
            98u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_job (ID 94)
        {
            NULL_PTR,
            0x0000FFFFu,
            99u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_job (ID 95)
        {
            NULL_PTR,
            0x0000FFFFu,
            100u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Dve_00_job (ID 96)
        {
            NULL_PTR,
            0x0000FFFFu,
            101u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Exe_00_job (ID 97)
        {
            NULL_PTR,
            0x0000FFFFu,
            102u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Exe_01_job (ID 98)
        {
            NULL_PTR,
            0x0000FFFFu,
            103u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Exe_02_job (ID 99)
        {
            NULL_PTR,
            0x0000FFFFu,
            104u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Exe_03_job (ID 100)
        {
            NULL_PTR,
            0x0000FFFFu,
            105u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Exe_04_job (ID 101)
        {
            NULL_PTR,
            0x0000FFFFu,
            106u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Exe_05_job (ID 102)
        {
            NULL_PTR,
            0x0000FFFFu,
            107u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_job (ID 103)
        {
            NULL_PTR,
            0x0000FFFFu,
            108u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_job (ID 104)
        {
            NULL_PTR,
            0x0000FFFFu,
            109u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_job (ID 105)
        {
            NULL_PTR,
            0x0000FFFFu,
            110u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_job (ID 106)
        {
            NULL_PTR,
            0x0000FFFFu,
            111u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_job (ID 107)
        {
            NULL_PTR,
            0x0000FFFFu,
            112u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_job (ID 108)
        {
            NULL_PTR,
            0x0000FFFFu,
            113u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_job (ID 109)
        {
            NULL_PTR,
            0x0000FFFFu,
            114u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_job (ID 110)
        {
            NULL_PTR,
            0x0000FFFFu,
            115u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_job (ID 111)
        {
            NULL_PTR,
            0x0000FFFFu,
            116u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_job (ID 112)
        {
            NULL_PTR,
            0x0000FFFFu,
            117u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_job (ID 113)
        {
            NULL_PTR,
            0x0000FFFFu,
            118u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_job (ID 114)
        {
            NULL_PTR,
            0x0000FFFFu,
            119u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_job (ID 115)
        {
            NULL_PTR,
            0x0000FFFFu,
            120u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_job (ID 116)
        {
            NULL_PTR,
            0x0000FFFFu,
            121u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_job (ID 117)
        {
            NULL_PTR,
            0x0000FFFFu,
            122u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_job (ID 118)
        {
            NULL_PTR,
            0x0000FFFFu,
            123u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_job (ID 119)
        {
            NULL_PTR,
            0x0000FFFFu,
            124u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_job (ID 120)
        {
            NULL_PTR,
            0x0000FFFFu,
            125u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_job (ID 121)
        {
            NULL_PTR,
            0x0000FFFFu,
            126u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_job (ID 122)
        {
            NULL_PTR,
            0x0000FFFFu,
            127u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Isr_00_job (ID 123)
        {
            NULL_PTR,
            0x0000FFFFu,
            128u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Isr_01_job (ID 124)
        {
            NULL_PTR,
            0x0000FFFFu,
            129u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Isr_02_job (ID 125)
        {
            NULL_PTR,
            0x0000FFFFu,
            130u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Isr_03_job (ID 126)
        {
            NULL_PTR,
            0x0000FFFFu,
            131u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_job (ID 127)
        {
            NULL_PTR,
            0x0000FFFFu,
            132u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_job (ID 128)
        {
            NULL_PTR,
            0x0000FFFFu,
            133u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_job (ID 129)
        {
            NULL_PTR,
            0x0000FFFFu,
            134u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_job (ID 130)
        {
            NULL_PTR,
            0x0000FFFFu,
            135u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_job (ID 131)
        {
            NULL_PTR,
            0x0000FFFFu,
            136u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_job (ID 132)
        {
            NULL_PTR,
            0x0000FFFFu,
            137u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_job (ID 133)
        {
            NULL_PTR,
            0x0000FFFFu,
            138u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_job (ID 134)
        {
            NULL_PTR,
            0x0000FFFFu,
            139u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_job (ID 135)
        {
            NULL_PTR,
            0x0000FFFFu,
            140u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_job (ID 136)
        {
            NULL_PTR,
            0x0000FFFFu,
            141u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_job (ID 137)
        {
            NULL_PTR,
            0x0000FFFFu,
            142u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_RegMon_00_job (ID 138)
        {
            NULL_PTR,
            0x0000FFFFu,
            143u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Reg_00_job (ID 139)
        {
            NULL_PTR,
            0x0000FFFFu,
            144u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Reg_01_job (ID 140)
        {
            NULL_PTR,
            0x0000FFFFu,
            145u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Reg_02_job (ID 141)
        {
            NULL_PTR,
            0x0000FFFFu,
            146u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Reg_03_job (ID 142)
        {
            NULL_PTR,
            0x0000FFFFu,
            147u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Reg_04_job (ID 143)
        {
            NULL_PTR,
            0x0000FFFFu,
            148u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_St1_00_job (ID 144)
        {
            NULL_PTR,
            0x0000FFFFu,
            149u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_St1_01_job (ID 145)
        {
            NULL_PTR,
            0x0000FFFFu,
            150u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_St1_02_job (ID 146)
        {
            NULL_PTR,
            0x0000FFFFu,
            151u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_St2_00_job (ID 147)
        {
            NULL_PTR,
            0x0000FFFFu,
            152u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_St2_01_job (ID 148)
        {
            NULL_PTR,
            0x0000FFFFu,
            153u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_St2_02_job (ID 149)
        {
            NULL_PTR,
            0x0000FFFFu,
            154u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Sta_00_job (ID 150)
        {
            NULL_PTR,
            0x0000FFFFu,
            155u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Sta_01_job (ID 151)
        {
            NULL_PTR,
            0x0000FFFFu,
            156u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Sta_02_job (ID 152)
        {
            NULL_PTR,
            0x0000FFFFu,
            157u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Sta_03_job (ID 153)
        {
            NULL_PTR,
            0x0000FFFFu,
            158u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Sta_04_job (ID 154)
        {
            NULL_PTR,
            0x0000FFFFu,
            159u,
            1u,
            0u,
            1u,
            8u,
        },
        // job rba_IoExtFscSrv_D0_Ver_00_job (ID 155)
        {
            NULL_PTR,
            0x0000FFFFu,
            160u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Ver_01_job (ID 156)
        {
            NULL_PTR,
            0x0000FFFFu,
            161u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Ver_02_job (ID 157)
        {
            NULL_PTR,
            0x0000FFFFu,
            162u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Ver_03_job (ID 158)
        {
            NULL_PTR,
            0x0000FFFFu,
            163u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Ver_04_job (ID 159)
        {
            NULL_PTR,
            0x0000FFFFu,
            164u,
            1u,
            0u,
            1u,
            7u,
        },
        // job rba_IoExtFscSrv_D0_Ver_05_job (ID 160)
        {
            NULL_PTR,
            0x0000FFFFu,
            165u,
            1u,
            0u,
            1u,
            7u,
        },
    },
};
#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


// job list configuration array, referenced by sequences
//----------------------------------------------------------------------------------------------------------------------
#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
const Spi_JobType Spi_Prv_xJobList_acuo[161u] =
{
    0u,
    1u,
    2u,
    3u,
    4u,
    5u,
    6u,
    7u,
    8u,
    9u,
    10u,
    11u,
    12u,
    13u,
    14u,
    15u,
    16u,
    17u,
    18u,
    19u,
    20u,
    21u,
    22u,
    23u,
    24u,
    25u,
    26u,
    27u,
    28u,
    29u,
    30u,
    31u,
    32u,
    33u,
    34u,
    35u,
    36u,
    38u,
    39u,
    37u,
    40u,
    41u,
    42u,
    43u,
    44u,
    45u,
    46u,
    47u,
    48u,
    49u,
    50u,
    51u,
    52u,
    53u,
    54u,
    55u,
    56u,
    57u,
    58u,
    59u,
    60u,
    61u,
    62u,
    63u,
    64u,
    65u,
    66u,
    67u,
    68u,
    69u,
    70u,
    71u,
    72u,
    73u,
    74u,
    75u,
    76u,
    77u,
    78u,
    79u,
    80u,
    81u,
    82u,
    83u,
    84u,
    85u,
    86u,
    87u,
    88u,
    89u,
    90u,
    91u,
    92u,
    93u,
    94u,
    95u,
    96u,
    97u,
    98u,
    99u,
    100u,
    101u,
    102u,
    103u,
    104u,
    105u,
    106u,
    107u,
    108u,
    109u,
    110u,
    111u,
    112u,
    113u,
    114u,
    115u,
    116u,
    117u,
    118u,
    119u,
    120u,
    121u,
    122u,
    123u,
    124u,
    125u,
    126u,
    127u,
    128u,
    129u,
    130u,
    131u,
    132u,
    133u,
    134u,
    135u,
    136u,
    137u,
    139u,
    140u,
    141u,
    142u,
    143u,
    138u,
    144u,
    145u,
    146u,
    147u,
    148u,
    149u,
    150u,
    151u,
    152u,
    153u,
    154u,
    155u,
    156u,
    157u,
    158u,
    159u,
    160u,
};
#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


// dependent sequence list configuration array, referenced by sequences
//----------------------------------------------------------------------------------------------------------------------
#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
const Spi_SequenceType Spi_Prv_xDpdtSeqList_acuo[1u] =
{
    SPI_ABS_MAX_SEQUENCE,
};
#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


// sequence configuration
//----------------------------------------------------------------------------------------------------------------------
#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
const Spi_Prv_xSeqCfg_tst Spi_Prv_xSeqCfg_aacst[Spi_Cfg_nrPbCfg_e][SPI_ABS_MAX_SEQUENCE] =
{
    // void (* xSeqEndNotif_pfct)(void);
    // uint16                      idxDpdtSeqList_u16;
    // uint16                      idxJobList_u16;
    // uint8                       nrJobs_u8;
    // boolean                     stIntrptSeq_b;

    // sequence configuration for post build variant SpiDriver_4Cyl
    {
        // sequence IgnClPs_IC0_Seq0_RdId (ID 0)
        {
            NULL_PTR,
            0u,
            0u,
            1u,
            TRUE
        },
        // sequence IgnClPs_IC0_Seq1_RdDiag (ID 1)
        {
            NULL_PTR,
            0u,
            1u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_MonReadDia_Seq (ID 2)
        {
            NULL_PTR,
            0u,
            2u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_MonWrStatconBug_Seq (ID 3)
        {
            &rba_IoExtL9959_1_1_MonWrStatconBug_Seq_SpiCallBack,
            0u,
            3u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_MonWrStatcon_Seq (ID 4)
        {
            NULL_PTR,
            0u,
            4u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_ReadConf_Seq (ID 5)
        {
            NULL_PTR,
            0u,
            5u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_ReadDia_Seq (ID 6)
        {
            &rba_IoExtL9959_1_1_ReadDia_Seq_SpiCallBack,
            0u,
            6u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_ReadId_Seq (ID 7)
        {
            NULL_PTR,
            0u,
            7u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_ReadRev_Seq (ID 8)
        {
            NULL_PTR,
            0u,
            8u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_ReadSpec_Seq (ID 9)
        {
            NULL_PTR,
            0u,
            9u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_TogConfBug_Seq (ID 10)
        {
            NULL_PTR,
            0u,
            10u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_TogConf_Seq (ID 11)
        {
            NULL_PTR,
            0u,
            11u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_WriteConfBug_Seq (ID 12)
        {
            NULL_PTR,
            0u,
            12u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_WriteConf_Seq (ID 13)
        {
            NULL_PTR,
            0u,
            13u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_WriteDiaBug_Seq (ID 14)
        {
            NULL_PTR,
            0u,
            14u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_WriteDia_Seq (ID 15)
        {
            NULL_PTR,
            0u,
            15u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_WriteSpecBug_Seq (ID 16)
        {
            NULL_PTR,
            0u,
            16u,
            1u,
            TRUE
        },
        // sequence L9959_1_1_WriteSpec_Seq (ID 17)
        {
            NULL_PTR,
            0u,
            17u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_MonReadDia_Seq (ID 18)
        {
            NULL_PTR,
            0u,
            18u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_MonWrStatconBug_Seq (ID 19)
        {
            &rba_IoExtL9959_2_1_MonWrStatconBug_Seq_SpiCallBack,
            0u,
            19u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_MonWrStatcon_Seq (ID 20)
        {
            NULL_PTR,
            0u,
            20u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_ReadConf_Seq (ID 21)
        {
            NULL_PTR,
            0u,
            21u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_ReadDia_Seq (ID 22)
        {
            &rba_IoExtL9959_2_1_ReadDia_Seq_SpiCallBack,
            0u,
            22u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_ReadId_Seq (ID 23)
        {
            NULL_PTR,
            0u,
            23u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_ReadRev_Seq (ID 24)
        {
            NULL_PTR,
            0u,
            24u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_ReadSpec_Seq (ID 25)
        {
            NULL_PTR,
            0u,
            25u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_TogConfBug_Seq (ID 26)
        {
            NULL_PTR,
            0u,
            26u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_TogConf_Seq (ID 27)
        {
            NULL_PTR,
            0u,
            27u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_WriteConfBug_Seq (ID 28)
        {
            NULL_PTR,
            0u,
            28u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_WriteConf_Seq (ID 29)
        {
            NULL_PTR,
            0u,
            29u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_WriteDiaBug_Seq (ID 30)
        {
            NULL_PTR,
            0u,
            30u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_WriteDia_Seq (ID 31)
        {
            NULL_PTR,
            0u,
            31u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_WriteSpecBug_Seq (ID 32)
        {
            NULL_PTR,
            0u,
            32u,
            1u,
            TRUE
        },
        // sequence L9959_2_1_WriteSpec_Seq (ID 33)
        {
            NULL_PTR,
            0u,
            33u,
            1u,
            TRUE
        },
        // sequence SMP480_01_ReadDevId (ID 34)
        {
            NULL_PTR,
            0u,
            34u,
            1u,
            TRUE
        },
        // sequence SMP480_01_ReadSensorData (ID 35)
        {
            NULL_PTR,
            0u,
            35u,
            4u,
            FALSE
        },
        // sequence SMP480_01_ReadStatReg (ID 36)
        {
            NULL_PTR,
            0u,
            39u,
            1u,
            TRUE
        },
        // sequence SMP480_01_Reset (ID 37)
        {
            NULL_PTR,
            0u,
            40u,
            3u,
            FALSE
        },
        // sequence SMP480_01_SupIntBusErr (ID 38)
        {
            NULL_PTR,
            0u,
            43u,
            2u,
            FALSE
        },
        // sequence SMP480_01_WriteStatReg (ID 39)
        {
            NULL_PTR,
            0u,
            45u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_ConfDsp_Seq (ID 40)
        {
            NULL_PTR,
            0u,
            46u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_Diag_Seq (ID 41)
        {
            NULL_PTR,
            0u,
            47u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_Ini_Seq (ID 42)
        {
            NULL_PTR,
            0u,
            48u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_IpOff_Seq (ID 43)
        {
            NULL_PTR,
            0u,
            49u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_Mode_Seq (ID 44)
        {
            NULL_PTR,
            0u,
            50u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_RdRam_Seq (ID 45)
        {
            NULL_PTR,
            0u,
            51u,
            4u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_RefPat_Seq (ID 46)
        {
            NULL_PTR,
            0u,
            55u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_Softrst_Seq (ID 47)
        {
            NULL_PTR,
            0u,
            56u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_SteerPat_Seq (ID 48)
        {
            NULL_PTR,
            0u,
            57u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_Trim_Seq (ID 49)
        {
            NULL_PTR,
            0u,
            58u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_UnSet_Seq (ID 50)
        {
            NULL_PTR,
            0u,
            59u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_Unbx_Seq (ID 51)
        {
            NULL_PTR,
            0u,
            60u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_Up0_Seq (ID 52)
        {
            NULL_PTR,
            0u,
            61u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCj135_Dev0_Upbx_Seq (ID 53)
        {
            NULL_PTR,
            0u,
            62u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_ASWSet_Seq (ID 54)
        {
            &rba_IoExtCy327_0_ASWSet_Seq_Callback_wrapper,
            0u,
            63u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_DIAGet_Seq (ID 55)
        {
            NULL_PTR,
            0u,
            64u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_INISet_Seq (ID 56)
        {
            NULL_PTR,
            0u,
            65u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_MRSet_Seq (ID 57)
        {
            NULL_PTR,
            0u,
            66u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_NVRrd_Seq (ID 58)
        {
            NULL_PTR,
            0u,
            67u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_NVRwr_Seq (ID 59)
        {
            NULL_PTR,
            0u,
            68u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_PSOFSet_Seq (ID 60)
        {
            NULL_PTR,
            0u,
            69u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_PWRGet_Seq (ID 61)
        {
            NULL_PTR,
            0u,
            70u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_PWRSetInitReg_Seq (ID 62)
        {
            NULL_PTR,
            0u,
            71u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_PWRSet_Seq (ID 63)
        {
            NULL_PTR,
            0u,
            72u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_QERGet_Seq (ID 64)
        {
            &rba_IoExtCy327_0_QERGet_Seq_Callback_wrapper,
            0u,
            73u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_RdInit_Seq (ID 65)
        {
            NULL_PTR,
            0u,
            74u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_STCGet_Seq (ID 66)
        {
            NULL_PTR,
            0u,
            75u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_STCRegSet_Seq (ID 67)
        {
            NULL_PTR,
            0u,
            76u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_STCSet_Seq (ID 68)
        {
            NULL_PTR,
            0u,
            77u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_SWRst_Seq (ID 69)
        {
            NULL_PTR,
            0u,
            78u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_StcConSet_Seq (ID 70)
        {
            NULL_PTR,
            0u,
            79u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_TI0Set_Seq (ID 71)
        {
            NULL_PTR,
            0u,
            80u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_TI1Set_Seq (ID 72)
        {
            NULL_PTR,
            0u,
            81u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_TI2Set_Seq (ID 73)
        {
            NULL_PTR,
            0u,
            82u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_TIMSet_Seq (ID 74)
        {
            &rba_IoExtCy327_0_TIMSet_Seq_Callback_wrapper,
            0u,
            83u,
            1u,
            TRUE
        },
        // sequence rba_IoExtCy327_0_WDAGet_Seq (ID 75)
        {
            NULL_PTR,
            0u,
            84u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_Clk (ID 76)
        {
            NULL_PTR,
            0u,
            85u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_Co1 (ID 77)
        {
            NULL_PTR,
            0u,
            86u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_Co2 (ID 78)
        {
            NULL_PTR,
            0u,
            87u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG (ID 79)
        {
            &rba_IoExtFscSrv_Clb0_wrapper,
            0u,
            88u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_DCDC_D0_READ_GET (ID 80)
        {
            &rba_IoExtFscSrv_Clb1_wrapper,
            0u,
            89u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT (ID 81)
        {
            &rba_IoExtFscSrv_Clb2_wrapper,
            0u,
            90u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR (ID 82)
        {
            &rba_IoExtFscSrv_Clb3_wrapper,
            0u,
            91u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT (ID 83)
        {
            &rba_IoExtFscSrv_Clb4_wrapper,
            0u,
            92u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT (ID 84)
        {
            &rba_IoExtFscSrv_Clb5_wrapper,
            0u,
            93u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT (ID 85)
        {
            &rba_IoExtFscSrv_Clb6_wrapper,
            0u,
            94u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET (ID 86)
        {
            &rba_IoExtFscSrv_Clb7_wrapper,
            0u,
            95u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_Dve (ID 87)
        {
            &rba_IoExtFscSrv_Clb8_wrapper,
            0u,
            96u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_Exe (ID 88)
        {
            NULL_PTR,
            0u,
            97u,
            6u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA (ID 89)
        {
            &rba_IoExtFscSrv_Clb9_wrapper,
            0u,
            103u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA (ID 90)
        {
            &rba_IoExtFscSrv_Clb10_wrapper,
            0u,
            104u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0 (ID 91)
        {
            &rba_IoExtFscSrv_Clb11_wrapper,
            0u,
            105u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0 (ID 92)
        {
            &rba_IoExtFscSrv_Clb12_wrapper,
            0u,
            106u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG (ID 93)
        {
            &rba_IoExtFscSrv_Clb13_wrapper,
            0u,
            107u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER (ID 94)
        {
            &rba_IoExtFscSrv_Clb14_wrapper,
            0u,
            108u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0 (ID 95)
        {
            &rba_IoExtFscSrv_Clb15_wrapper,
            0u,
            109u,
            2u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA (ID 96)
        {
            &rba_IoExtFscSrv_Clb16_wrapper,
            0u,
            111u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG (ID 97)
        {
            &rba_IoExtFscSrv_Clb17_wrapper,
            0u,
            112u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA (ID 98)
        {
            &rba_IoExtFscSrv_Clb18_wrapper,
            0u,
            113u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0 (ID 99)
        {
            &rba_IoExtFscSrv_Clb19_wrapper,
            0u,
            114u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0 (ID 100)
        {
            &rba_IoExtFscSrv_Clb20_wrapper,
            0u,
            115u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA (ID 101)
        {
            &rba_IoExtFscSrv_Clb21_wrapper,
            0u,
            116u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA (ID 102)
        {
            &rba_IoExtFscSrv_Clb22_wrapper,
            0u,
            117u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG (ID 103)
        {
            &rba_IoExtFscSrv_Clb23_wrapper,
            0u,
            118u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER (ID 104)
        {
            &rba_IoExtFscSrv_Clb24_wrapper,
            0u,
            119u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA (ID 105)
        {
            &rba_IoExtFscSrv_Clb25_wrapper,
            0u,
            120u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG (ID 106)
        {
            &rba_IoExtFscSrv_Clb26_wrapper,
            0u,
            121u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA (ID 107)
        {
            &rba_IoExtFscSrv_Clb27_wrapper,
            0u,
            122u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_Isr (ID 108)
        {
            &rba_IoExtFscSrv_Clb28_wrapper,
            0u,
            123u,
            4u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_QCV0_SPIINITHEX (ID 109)
        {
            &rba_IoExtFscSrv_Clb29_wrapper,
            0u,
            127u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG (ID 110)
        {
            &rba_IoExtFscSrv_Clb30_wrapper,
            0u,
            128u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN (ID 111)
        {
            &rba_IoExtFscSrv_Clb31_wrapper,
            0u,
            129u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR (ID 112)
        {
            &rba_IoExtFscSrv_Clb32_wrapper,
            0u,
            130u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_QCV0_SPIRDPARA (ID 113)
        {
            &rba_IoExtFscSrv_Clb33_wrapper,
            0u,
            131u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_QCV0_SPIRDRAM (ID 114)
        {
            &rba_IoExtFscSrv_Clb34_wrapper,
            0u,
            132u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG (ID 115)
        {
            &rba_IoExtFscSrv_Clb35_wrapper,
            0u,
            133u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG (ID 116)
        {
            &rba_IoExtFscSrv_Clb36_wrapper,
            0u,
            134u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN (ID 117)
        {
            &rba_IoExtFscSrv_Clb37_wrapper,
            0u,
            135u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR (ID 118)
        {
            &rba_IoExtFscSrv_Clb38_wrapper,
            0u,
            136u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_QCV0_SPIWRPARA (ID 119)
        {
            &rba_IoExtFscSrv_Clb39_wrapper,
            0u,
            137u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_Reg (ID 120)
        {
            NULL_PTR,
            0u,
            138u,
            5u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_RegMon (ID 121)
        {
            NULL_PTR,
            0u,
            143u,
            1u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_St1 (ID 122)
        {
            &rba_IoExtFscSrv_Clb40_wrapper,
            0u,
            144u,
            3u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_St2 (ID 123)
        {
            &rba_IoExtFscSrv_Clb41_wrapper,
            0u,
            147u,
            3u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_Sta (ID 124)
        {
            NULL_PTR,
            0u,
            150u,
            5u,
            TRUE
        },
        // sequence rba_IoExtFscSrv_D0_Ver (ID 125)
        {
            NULL_PTR,
            0u,
            155u,
            6u,
            TRUE
        },
    },
};
#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


// post build configuration
//----------------------------------------------------------------------------------------------------------------------
#define  SPI_START_SEC_CONST_SLOW_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
const Spi_ConfigType SpiDriver_4Cyl = Spi_Cfg_SpiDriver_4Cyl_e;
#define  SPI_STOP_SEC_CONST_SLOW_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"



/*
 ***********************************************************************************************************************
 * Constant configuration (HW dependent)
 ***********************************************************************************************************************
*/

// HW unit configuration
//----------------------------------------------------------------------------------------------------------------------
#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
const Spi_Prv_xHwUnitCfg_tst Spi_Prv_xHwUnitCfg_aacst[Spi_Cfg_nrPbCfg_e][SPI_ABS_MAX_HWUNIT] =
{
    // uint32      regGlobalcon_u32;
    // uint32      regSsoc_u32;
    // uint8       regPiselMris_u8;
    // uint8       idxPhyHwUnit_u8;

    // HW unit configuration for post build variant SpiDriver_4Cyl
    {
        // HW unit SPI3
        {
            0x01200000uL,
            0x00E50000uL,
            0x02u,
            3u,
        },
        // HW unit SPI4
        {
            0x01200000uL,
            0x00010000uL,
            0x00u,
            4u,
        },
    },
};
#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


// device specific configuration
//----------------------------------------------------------------------------------------------------------------------
#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
const Spi_Prv_xDevCfg_tst Spi_Prv_xDevCfg_acst[SPI_CFG_NUM_DEV_CFG] =
{
    // uint32          regBacon_u32;
    // uint16          regEcon_u16;
    // uint8           xTrfTyp_u8;

    // device configuration index 0 used by IgnClPs_IC0_CK240
    {
        0x67B25173uL,
        0x1431u,
        SPI_PRV_TRF_TYP_UINT16,
    },
    // device configuration index 1 used by L9959_1_1
    {
        0x57B24D53uL,
        0x1431u,
        SPI_PRV_TRF_TYP_UINT16,
    },
    // device configuration index 2 used by L9959_2_1
    {
        0x77B24D53uL,
        0x1431u,
        SPI_PRV_TRF_TYP_UINT16,
    },
    // device configuration index 3 used by SMP480_01
    {
        0x07B258C2uL,
        0x1431u,
        SPI_PRV_TRF_TYP_UINT16,
    },
    // device configuration index 4 used by SMP480_01_Dummy
    {
        0xF7B630D0uL,
        0x1871u,
        SPI_PRV_TRF_TYP_UINT16,
    },
    // device configuration index 5 used by rba_IoExtCj135_Dev0
    {
        0x57B258C3uL,
        0x1431u,
        SPI_PRV_TRF_TYP_UINT16,
    },
    // device configuration index 6 used by Cy327_0
    {
        0x27B258C3uL,
        0x1431u,
        SPI_PRV_TRF_TYP_UINT16,
    },
    // device configuration index 7 used by Fsc_0_Ini
    {
        0x07B45172uL,
        0x1413u,
        SPI_PRV_TRF_TYP_UINT16,
    },
    // device configuration index 8 used by Fsc_0
    {
        0x07B45172uL,
        0x1431u,
        SPI_PRV_TRF_TYP_UINT16,
    },
};
#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


// HW unit configuration independent of PB configuration
//----------------------------------------------------------------------------------------------------------------------
#define  SPI_START_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
const Spi_Prv_xGlbHwUnitCfg_tst Spi_Prv_xGlbHwUnitCfg_acst[SPI_ABS_MAX_HWUNIT] =
{
    // HW unit SPI3
    {
        rba_Dma_Spi_RbHwUnit3_Rx,
        rba_Dma_Spi_RbHwUnit3_Tx,
        rba_Dma_Spi_RbHwUnit3_Tx2,
    },
    // HW unit SPI4
    {
        rba_Dma_Spi_RbHwUnit4_Rx,
        rba_Dma_Spi_RbHwUnit4_Tx,
        rba_Dma_Spi_RbHwUnit4_Tx2,
    },
};
#define  SPI_STOP_SEC_CONST_FAST_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


// ISR wrappers needed to call the same ISR code with a parameter for each HW unit
//----------------------------------------------------------------------------------------------------------------------
#define  SPI_START_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"

// ISR wrappers for SPI3
void Spi_RbHwUnit3Hndlr_Isr_Proc(void)
{
    Spi_PrvHndlr(SpiConf_SpiHwUnit_SPI3);
}

// ISR wrappers for SPI4
void Spi_RbHwUnit4Hndlr_Isr_Proc(void)
{
    Spi_PrvHndlr(SpiConf_SpiHwUnit_SPI4);
}

#define  SPI_STOP_SEC_CODE_FAST
#include "Spi_Cfg_MemMap.h"



/*<RBHead>
 ***********************************************************************************************************************
 * List of changes
 *
 * $History$
 *
 ***********************************************************************************************************************
</RBHead>*/
