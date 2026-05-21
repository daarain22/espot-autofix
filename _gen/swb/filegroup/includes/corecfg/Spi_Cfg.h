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

#ifndef SPI_CFG_H
#define SPI_CFG_H


/*
 ***********************************************************************************************************************
 * Defines/Macros
 ***********************************************************************************************************************
*/

// general configuration macros
#define SPI_CFG_RB_SPI_IS_CONFIGURED
#define SPI_CFG_ENA_TRF_TYP_UINT16
#define SPI_CANCEL_API                  STD_ON
#define SPI_HW_STATUS_API               STD_ON
#define SPI_VERSION_INFO_API            STD_ON
#define SPI_DEV_ERROR_DETECT            STD_ON
#define SPI_INTERRUPTIBLE_SEQ_ALLOWED   STD_ON
#define SPI_CHANNEL_BUFFERS_ALLOWED     1u
#define SPI_LEVEL_DELIVERED             2u
#define SPI_CFG_ENA_ERLY_NOTIF          STD_OFF
#define SPI_CFG_ENA_32_BIT              STD_OFF
#define SPI_CFG_AR41_BUF_TYP            STD_ON


// sequence IDs
/* MR12 RULE 1.3, 5.2 VIOLATION:
   According to compiler team all our compilers distinguish at least 256 characters. */
#define SpiConf_SpiSequence_IgnClPs_IC0_Seq0_RdId                                                   0u
#define SpiConf_SpiSequence_IgnClPs_IC0_Seq1_RdDiag                                                 1u
#define SpiConf_SpiSequence_L9959_1_1_MonReadDia_Seq                                                2u
#define SpiConf_SpiSequence_L9959_1_1_MonWrStatconBug_Seq                                           3u
#define SpiConf_SpiSequence_L9959_1_1_MonWrStatcon_Seq                                              4u
#define SpiConf_SpiSequence_L9959_1_1_ReadConf_Seq                                                  5u
#define SpiConf_SpiSequence_L9959_1_1_ReadDia_Seq                                                   6u
#define SpiConf_SpiSequence_L9959_1_1_ReadId_Seq                                                    7u
#define SpiConf_SpiSequence_L9959_1_1_ReadRev_Seq                                                   8u
#define SpiConf_SpiSequence_L9959_1_1_ReadSpec_Seq                                                  9u
#define SpiConf_SpiSequence_L9959_1_1_TogConfBug_Seq                                                10u
#define SpiConf_SpiSequence_L9959_1_1_TogConf_Seq                                                   11u
#define SpiConf_SpiSequence_L9959_1_1_WriteConfBug_Seq                                              12u
#define SpiConf_SpiSequence_L9959_1_1_WriteConf_Seq                                                 13u
#define SpiConf_SpiSequence_L9959_1_1_WriteDiaBug_Seq                                               14u
#define SpiConf_SpiSequence_L9959_1_1_WriteDia_Seq                                                  15u
#define SpiConf_SpiSequence_L9959_1_1_WriteSpecBug_Seq                                              16u
#define SpiConf_SpiSequence_L9959_1_1_WriteSpec_Seq                                                 17u
#define SpiConf_SpiSequence_L9959_2_1_MonReadDia_Seq                                                18u
#define SpiConf_SpiSequence_L9959_2_1_MonWrStatconBug_Seq                                           19u
#define SpiConf_SpiSequence_L9959_2_1_MonWrStatcon_Seq                                              20u
#define SpiConf_SpiSequence_L9959_2_1_ReadConf_Seq                                                  21u
#define SpiConf_SpiSequence_L9959_2_1_ReadDia_Seq                                                   22u
#define SpiConf_SpiSequence_L9959_2_1_ReadId_Seq                                                    23u
#define SpiConf_SpiSequence_L9959_2_1_ReadRev_Seq                                                   24u
#define SpiConf_SpiSequence_L9959_2_1_ReadSpec_Seq                                                  25u
#define SpiConf_SpiSequence_L9959_2_1_TogConfBug_Seq                                                26u
#define SpiConf_SpiSequence_L9959_2_1_TogConf_Seq                                                   27u
#define SpiConf_SpiSequence_L9959_2_1_WriteConfBug_Seq                                              28u
#define SpiConf_SpiSequence_L9959_2_1_WriteConf_Seq                                                 29u
#define SpiConf_SpiSequence_L9959_2_1_WriteDiaBug_Seq                                               30u
#define SpiConf_SpiSequence_L9959_2_1_WriteDia_Seq                                                  31u
#define SpiConf_SpiSequence_L9959_2_1_WriteSpecBug_Seq                                              32u
#define SpiConf_SpiSequence_L9959_2_1_WriteSpec_Seq                                                 33u
#define SpiConf_SpiSequence_SMP480_01_ReadDevId                                                     34u
#define SpiConf_SpiSequence_SMP480_01_ReadSensorData                                                35u
#define SpiConf_SpiSequence_SMP480_01_ReadStatReg                                                   36u
#define SpiConf_SpiSequence_SMP480_01_Reset                                                         37u
#define SpiConf_SpiSequence_SMP480_01_SupIntBusErr                                                  38u
#define SpiConf_SpiSequence_SMP480_01_WriteStatReg                                                  39u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_ConfDsp_Seq                                         40u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Diag_Seq                                            41u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Ini_Seq                                             42u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_IpOff_Seq                                           43u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Mode_Seq                                            44u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_RdRam_Seq                                           45u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_RefPat_Seq                                          46u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Softrst_Seq                                         47u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_SteerPat_Seq                                        48u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Trim_Seq                                            49u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_UnSet_Seq                                           50u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Unbx_Seq                                            51u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Up0_Seq                                             52u
#define SpiConf_SpiSequence_rba_IoExtCj135_Dev0_Upbx_Seq                                            53u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_ASWSet_Seq                                             54u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_DIAGet_Seq                                             55u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_INISet_Seq                                             56u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_MRSet_Seq                                              57u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_NVRrd_Seq                                              58u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_NVRwr_Seq                                              59u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_PSOFSet_Seq                                            60u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_PWRGet_Seq                                             61u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_PWRSetInitReg_Seq                                      62u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_PWRSet_Seq                                             63u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_QERGet_Seq                                             64u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_RdInit_Seq                                             65u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_STCGet_Seq                                             66u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_STCRegSet_Seq                                          67u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_STCSet_Seq                                             68u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_SWRst_Seq                                              69u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_StcConSet_Seq                                          70u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_TI0Set_Seq                                             71u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_TI1Set_Seq                                             72u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_TI2Set_Seq                                             73u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_TIMSet_Seq                                             74u
#define SpiConf_SpiSequence_rba_IoExtCy327_0_WDAGet_Seq                                             75u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Clk                                                  76u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Co1                                                  77u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Co2                                                  78u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG                                    79u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_READ_GET                                     80u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT                               81u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR                          82u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT                      83u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT                    84u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT                        85u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET                                    86u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Dve                                                  87u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Exe                                                  88u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA                      89u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA                      90u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0            91u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0            92u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG                     93u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER                     94u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0                   95u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA                      96u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG                       97u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA                      98u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0            99u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0            100u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA                      101u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA                      102u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG                     103u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER                     104u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA                      105u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG                       106u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA                      107u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Isr                                                  108u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIINITHEX                                      109u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG                                       110u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN                                      111u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR                                      112u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIRDPARA                                       113u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIRDRAM                                        114u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG                                  115u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG                                       116u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN                                      117u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR                                      118u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_QCV0_SPIWRPARA                                       119u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Reg                                                  120u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_RegMon                                               121u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_St1                                                  122u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_St2                                                  123u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Sta                                                  124u
#define SpiConf_SpiSequence_rba_IoExtFscSrv_D0_Ver                                                  125u


// job IDs
/* MR12 RULE 1.3, 5.2 VIOLATION:
   According to compiler team all our compilers distinguish at least 256 characters. */
#define SpiConf_SpiJob_IgnClPs_IC0_Seq0_Job0_RdId                                                   0u
#define SpiConf_SpiJob_IgnClPs_IC0_Seq1_Job0_RdDiag                                                 1u
#define SpiConf_SpiJob_L9959_1_1_MonReadDia_Job                                                     2u
#define SpiConf_SpiJob_L9959_1_1_MonWrStatconBug_Job                                                3u
#define SpiConf_SpiJob_L9959_1_1_MonWrStatcon_Job                                                   4u
#define SpiConf_SpiJob_L9959_1_1_ReadConf_Job                                                       5u
#define SpiConf_SpiJob_L9959_1_1_ReadDia_Job                                                        6u
#define SpiConf_SpiJob_L9959_1_1_ReadId_Job                                                         7u
#define SpiConf_SpiJob_L9959_1_1_ReadRev_Job                                                        8u
#define SpiConf_SpiJob_L9959_1_1_ReadSpec_Job                                                       9u
#define SpiConf_SpiJob_L9959_1_1_TogConfBug_Job                                                     10u
#define SpiConf_SpiJob_L9959_1_1_TogConf_Job                                                        11u
#define SpiConf_SpiJob_L9959_1_1_WriteConfBug_Job                                                   12u
#define SpiConf_SpiJob_L9959_1_1_WriteConf_Job                                                      13u
#define SpiConf_SpiJob_L9959_1_1_WriteDiaBug_Job                                                    14u
#define SpiConf_SpiJob_L9959_1_1_WriteDia_Job                                                       15u
#define SpiConf_SpiJob_L9959_1_1_WriteSpecBug_Job                                                   16u
#define SpiConf_SpiJob_L9959_1_1_WriteSpec_Job                                                      17u
#define SpiConf_SpiJob_L9959_2_1_MonReadDia_Job                                                     18u
#define SpiConf_SpiJob_L9959_2_1_MonWrStatconBug_Job                                                19u
#define SpiConf_SpiJob_L9959_2_1_MonWrStatcon_Job                                                   20u
#define SpiConf_SpiJob_L9959_2_1_ReadConf_Job                                                       21u
#define SpiConf_SpiJob_L9959_2_1_ReadDia_Job                                                        22u
#define SpiConf_SpiJob_L9959_2_1_ReadId_Job                                                         23u
#define SpiConf_SpiJob_L9959_2_1_ReadRev_Job                                                        24u
#define SpiConf_SpiJob_L9959_2_1_ReadSpec_Job                                                       25u
#define SpiConf_SpiJob_L9959_2_1_TogConfBug_Job                                                     26u
#define SpiConf_SpiJob_L9959_2_1_TogConf_Job                                                        27u
#define SpiConf_SpiJob_L9959_2_1_WriteConfBug_Job                                                   28u
#define SpiConf_SpiJob_L9959_2_1_WriteConf_Job                                                      29u
#define SpiConf_SpiJob_L9959_2_1_WriteDiaBug_Job                                                    30u
#define SpiConf_SpiJob_L9959_2_1_WriteDia_Job                                                       31u
#define SpiConf_SpiJob_L9959_2_1_WriteSpecBug_Job                                                   32u
#define SpiConf_SpiJob_L9959_2_1_WriteSpec_Job                                                      33u
#define SpiConf_SpiJob_SMP480_01_ReadDevId_job                                                      34u
#define SpiConf_SpiJob_SMP480_01_ReadPresDataPre_job                                                35u
#define SpiConf_SpiJob_SMP480_01_ReadPresData_job                                                   36u
#define SpiConf_SpiJob_SMP480_01_ReadStatReg_job                                                    37u
#define SpiConf_SpiJob_SMP480_01_ReadTempDataPre_job                                                38u
#define SpiConf_SpiJob_SMP480_01_ReadTempData_job                                                   39u
#define SpiConf_SpiJob_SMP480_01_Reset1_job                                                         40u
#define SpiConf_SpiJob_SMP480_01_Reset2_job                                                         41u
#define SpiConf_SpiJob_SMP480_01_ResetDummy_job                                                     42u
#define SpiConf_SpiJob_SMP480_01_SupIntBusErr1_job                                                  43u
#define SpiConf_SpiJob_SMP480_01_SupIntBusErr2_job                                                  44u
#define SpiConf_SpiJob_SMP480_01_WriteStatReg_job                                                   45u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_ConfDsp_Job                                              46u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_Diag_Job                                                 47u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_Ini_Job                                                  48u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_IpOff_Job                                                49u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_Mode_Job                                                 50u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_RdRam1_Job                                               51u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_RdRam2_Job                                               52u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_RdRam3_Job                                               53u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_RdRam4_Job                                               54u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_RefPat_Job                                               55u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_Softrst_Job                                              56u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_SteerPat_Job                                             57u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_Trim_Job                                                 58u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_UnSet_Job                                                59u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_Unbx_Job                                                 60u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_Up0_Job                                                  61u
#define SpiConf_SpiJob_rba_IoExtCj135_Dev0_Upbx_Job                                                 62u
#define SpiConf_SpiJob_rba_IoExtCy327_0_ASWSet_Seq_00_Job                                           63u
#define SpiConf_SpiJob_rba_IoExtCy327_0_DIAGet_Seq_00_Job                                           64u
#define SpiConf_SpiJob_rba_IoExtCy327_0_INISet_Seq_00_Job                                           65u
#define SpiConf_SpiJob_rba_IoExtCy327_0_MRSet_Seq_00_Job                                            66u
#define SpiConf_SpiJob_rba_IoExtCy327_0_NVRrd_Seq_00_Job                                            67u
#define SpiConf_SpiJob_rba_IoExtCy327_0_NVRwr_Seq_00_Job                                            68u
#define SpiConf_SpiJob_rba_IoExtCy327_0_PSOFSet_Seq_00_Job                                          69u
#define SpiConf_SpiJob_rba_IoExtCy327_0_PWRGet_Seq_00_Job                                           70u
#define SpiConf_SpiJob_rba_IoExtCy327_0_PWRSetInitReg_Seq_00_Job                                    71u
#define SpiConf_SpiJob_rba_IoExtCy327_0_PWRSet_Seq_00_Job                                           72u
#define SpiConf_SpiJob_rba_IoExtCy327_0_QERGet_Seq_00_Job                                           73u
#define SpiConf_SpiJob_rba_IoExtCy327_0_RdInit_Seq_00_Job                                           74u
#define SpiConf_SpiJob_rba_IoExtCy327_0_STCGet_Seq_00_Job                                           75u
#define SpiConf_SpiJob_rba_IoExtCy327_0_STCRegSet_Seq_00_Job                                        76u
#define SpiConf_SpiJob_rba_IoExtCy327_0_STCSet_Seq_00_Job                                           77u
#define SpiConf_SpiJob_rba_IoExtCy327_0_SWRst_Seq_00_Job                                            78u
#define SpiConf_SpiJob_rba_IoExtCy327_0_StcConSet_Seq_00_Job                                        79u
#define SpiConf_SpiJob_rba_IoExtCy327_0_TI0Set_Seq_00_Job                                           80u
#define SpiConf_SpiJob_rba_IoExtCy327_0_TI1Set_Seq_00_Job                                           81u
#define SpiConf_SpiJob_rba_IoExtCy327_0_TI2Set_Seq_00_Job                                           82u
#define SpiConf_SpiJob_rba_IoExtCy327_0_TIMSet_Seq_00_Job                                           83u
#define SpiConf_SpiJob_rba_IoExtCy327_0_WDAGet_Seq_00_Job                                           84u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Clk_00_job                                                85u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Co1_00_job                                                86u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Co2_00_job                                                87u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00_job                                  88u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00_job                                   89u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00_job                             90u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00_job                        91u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00_job                    92u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00_job                  93u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00_job                      94u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00_job                                  95u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Dve_00_job                                                96u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Exe_00_job                                                97u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Exe_01_job                                                98u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Exe_02_job                                                99u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Exe_03_job                                                100u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Exe_04_job                                                101u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Exe_05_job                                                102u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00_job                    103u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00_job                    104u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00_job          105u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00_job          106u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00_job                   107u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00_job                   108u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00_job                 109u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01_job                 110u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00_job                    111u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00_job                     112u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00_job                    113u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00_job          114u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00_job          115u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00_job                    116u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00_job                    117u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00_job                   118u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00_job                   119u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00_job                    120u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00_job                     121u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00_job                    122u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Isr_00_job                                                123u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Isr_01_job                                                124u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Isr_02_job                                                125u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Isr_03_job                                                126u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00_job                                    127u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00_job                                     128u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00_job                                    129u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00_job                                    130u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00_job                                     131u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00_job                                      132u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00_job                                133u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00_job                                     134u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00_job                                    135u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00_job                                    136u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00_job                                     137u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_RegMon_00_job                                             138u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Reg_00_job                                                139u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Reg_01_job                                                140u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Reg_02_job                                                141u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Reg_03_job                                                142u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Reg_04_job                                                143u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_St1_00_job                                                144u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_St1_01_job                                                145u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_St1_02_job                                                146u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_St2_00_job                                                147u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_St2_01_job                                                148u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_St2_02_job                                                149u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Sta_00_job                                                150u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Sta_01_job                                                151u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Sta_02_job                                                152u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Sta_03_job                                                153u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Sta_04_job                                                154u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Ver_00_job                                                155u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Ver_01_job                                                156u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Ver_02_job                                                157u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Ver_03_job                                                158u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Ver_04_job                                                159u
#define SpiConf_SpiJob_rba_IoExtFscSrv_D0_Ver_05_job                                                160u


// channel IDs
/* MR12 RULE 1.3, 5.2 VIOLATION:
   According to compiler team all our compilers distinguish at least 256 characters. */
#define SpiConf_SpiChannel_IgnClPs_IC0_Seq0_Ch0_RdId                                                0u
#define SpiConf_SpiChannel_IgnClPs_IC0_Seq1_Ch0_RdDiag                                              1u
#define SpiConf_SpiChannel_L9959_1_1_MonReadDia_Ch                                                  2u
#define SpiConf_SpiChannel_L9959_1_1_MonWrStatconBug_Ch                                             3u
#define SpiConf_SpiChannel_L9959_1_1_MonWrStatcon_Ch                                                4u
#define SpiConf_SpiChannel_L9959_1_1_ReadConf_Ch                                                    5u
#define SpiConf_SpiChannel_L9959_1_1_ReadDia_Ch                                                     6u
#define SpiConf_SpiChannel_L9959_1_1_ReadId_Ch                                                      7u
#define SpiConf_SpiChannel_L9959_1_1_ReadRev_Ch                                                     8u
#define SpiConf_SpiChannel_L9959_1_1_ReadSpec_Ch                                                    9u
#define SpiConf_SpiChannel_L9959_1_1_TogConfBug_Ch                                                  10u
#define SpiConf_SpiChannel_L9959_1_1_TogConf_Ch                                                     11u
#define SpiConf_SpiChannel_L9959_1_1_WriteConfBug_Ch                                                12u
#define SpiConf_SpiChannel_L9959_1_1_WriteConf_Ch                                                   13u
#define SpiConf_SpiChannel_L9959_1_1_WriteDiaBug_Ch                                                 14u
#define SpiConf_SpiChannel_L9959_1_1_WriteDia_Ch                                                    15u
#define SpiConf_SpiChannel_L9959_1_1_WriteSpecBug_Ch                                                16u
#define SpiConf_SpiChannel_L9959_1_1_WriteSpec_Ch                                                   17u
#define SpiConf_SpiChannel_L9959_2_1_MonReadDia_Ch                                                  18u
#define SpiConf_SpiChannel_L9959_2_1_MonWrStatconBug_Ch                                             19u
#define SpiConf_SpiChannel_L9959_2_1_MonWrStatcon_Ch                                                20u
#define SpiConf_SpiChannel_L9959_2_1_ReadConf_Ch                                                    21u
#define SpiConf_SpiChannel_L9959_2_1_ReadDia_Ch                                                     22u
#define SpiConf_SpiChannel_L9959_2_1_ReadId_Ch                                                      23u
#define SpiConf_SpiChannel_L9959_2_1_ReadRev_Ch                                                     24u
#define SpiConf_SpiChannel_L9959_2_1_ReadSpec_Ch                                                    25u
#define SpiConf_SpiChannel_L9959_2_1_TogConfBug_Ch                                                  26u
#define SpiConf_SpiChannel_L9959_2_1_TogConf_Ch                                                     27u
#define SpiConf_SpiChannel_L9959_2_1_WriteConfBug_Ch                                                28u
#define SpiConf_SpiChannel_L9959_2_1_WriteConf_Ch                                                   29u
#define SpiConf_SpiChannel_L9959_2_1_WriteDiaBug_Ch                                                 30u
#define SpiConf_SpiChannel_L9959_2_1_WriteDia_Ch                                                    31u
#define SpiConf_SpiChannel_L9959_2_1_WriteSpecBug_Ch                                                32u
#define SpiConf_SpiChannel_L9959_2_1_WriteSpec_Ch                                                   33u
#define SpiConf_SpiChannel_SMP480_01_ReadDevId_cha                                                  34u
#define SpiConf_SpiChannel_SMP480_01_ReadPresDataPre_cha                                            35u
#define SpiConf_SpiChannel_SMP480_01_ReadPresData_cha                                               36u
#define SpiConf_SpiChannel_SMP480_01_ReadStatReg_cha                                                37u
#define SpiConf_SpiChannel_SMP480_01_ReadTempDataPre_cha                                            38u
#define SpiConf_SpiChannel_SMP480_01_ReadTempData_cha                                               39u
#define SpiConf_SpiChannel_SMP480_01_ResetCmd1_cha                                                  40u
#define SpiConf_SpiChannel_SMP480_01_ResetCmd2_cha                                                  41u
#define SpiConf_SpiChannel_SMP480_01_ResetCmd3_cha                                                  42u
#define SpiConf_SpiChannel_SMP480_01_SupIntBusErrCmd1_cha                                           43u
#define SpiConf_SpiChannel_SMP480_01_SupIntBusErrCmd2_cha                                           44u
#define SpiConf_SpiChannel_SMP480_01_WriteStatReg_cha                                               45u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_ConfDsp_Cha                                          46u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Diag_Cha                                             47u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Ini_Cha                                              48u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_IpOff_Cha                                            49u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Mode_Cha                                             50u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_RdRam1_Cha                                           51u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_RdRam2_Cha                                           52u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_RdRam3_Cha                                           53u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_RdRam4_Cha                                           54u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_RefPat_Cha                                           55u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Softrst_Cha                                          56u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_SteerPat_Cha                                         57u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Trim_Cha                                             58u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_UnSet_Cha                                            59u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Unb0_Cha                                             60u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Unb1_Cha                                             61u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Unb2_Cha                                             62u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Up0Ln_Cha                                            63u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Up0Rch_Cha                                           64u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Upb0_Cha                                             65u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Upb1_Cha                                             66u
#define SpiConf_SpiChannel_rba_IoExtCj135_Dev0_Upb2_Cha                                             67u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_ASWSet_Seq_00_Cha                                       68u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_DIAGet_Seq_00_Cha                                       69u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_INISet_Seq_00_Cha                                       70u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_MRSet_Seq_00_Cha                                        71u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_NVRrd_Seq_00_Cha                                        72u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_NVRwr_Seq_00_Cha                                        73u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_PSOFSet_Seq_00_Cha                                      74u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_PWRGet_Seq_00_Cha                                       75u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_PWRSetInitReg_Seq_00_Cha                                76u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_PWRSet_Seq_00_Cha                                       77u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_QERGet_Seq_00_Cha                                       78u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_RdInit_Seq_00_Cha                                       79u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_STCGet_Seq_00_Cha                                       80u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_STCRegSet_Seq_00_Cha                                    81u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_STCSet_Seq_00_Cha                                       82u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_SWRst_Seq_00_Cha                                        83u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_StcConSet_Seq_00_Cha                                    84u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_TI0Set_Seq_00_Cha                                       85u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_TI1Set_Seq_00_Cha                                       86u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_TI2Set_Seq_00_Cha                                       87u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_TIMSet_Seq_00_Cha                                       88u
#define SpiConf_SpiChannel_rba_IoExtCy327_0_WDAGet_Seq_00_Cha                                       89u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Clk_00                                                90u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Co1_00                                                91u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Co2_00                                                92u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_READ_DIAG_00                                  93u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_READ_GET_00                                   94u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_ACT_00                             95u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_CHRGCURR_00                        96u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMACT_00                    97u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_PWMCHRGTMDEACT_00                  98u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_INIT_SETPNTVOLT_00                      99u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_DCDC_D0_WRITE_SET_00                                  100u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Dve_00                                                101u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_00                                                102u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_01                                                103u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_02                                                104u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_03                                                105u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_04                                                106u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Exe_05                                                107u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETBANKPARA_00                    108u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETDIAGDATA_00                    109u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBDSET_DRAMINST0_00          110u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETGLOBPARA_DRAMINST0_00          111u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETSTATUSREG_00                   112u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_GETTICOUNTER_00                   113u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_00                 114u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_INIT_DRAMINST0_01                 115u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETBANKPARA_00                    116u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETCTRLREG_00                     117u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETDIAGDATA_00                    118u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBDSET_DRAMINST0_00          119u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ0_SETGLOBPARA_DRAMINST0_00          120u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETBANKPARA_00                    121u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETDIAGDATA_00                    122u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETSTATUSREG_00                   123u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_GETTICOUNTER_00                   124u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETBANKPARA_00                    125u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETCTRLREG_00                     126u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_FSCINJS_DEV0CH1SEQ1_SETDIAGDATA_00                    127u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Isr_00                                                128u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Isr_01                                                129u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Isr_02                                                130u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Isr_03                                                131u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIINITHEX_00                                    132u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDDIAG_00                                     133u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDDSETN_00                                    134u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDDSETR_00                                    135u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDPARA_00                                     136u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDRAM_00                                      137u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIRDSTATUSREG_00                                138u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIWRDIAG_00                                     139u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIWRDSETN_00                                    140u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIWRDSETR_00                                    141u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_QCV0_SPIWRPARA_00                                     142u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_RegMon_00                                             143u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_00                                                144u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_01                                                145u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_02                                                146u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_03                                                147u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Reg_04                                                148u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St1_00                                                149u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St1_01                                                150u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St1_02                                                151u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St2_00                                                152u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St2_01                                                153u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_St2_02                                                154u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_00                                                155u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_01                                                156u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_02                                                157u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_03                                                158u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Sta_04                                                159u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_00                                                160u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_01                                                161u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_02                                                162u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_03                                                163u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_04                                                164u
#define SpiConf_SpiChannel_rba_IoExtFscSrv_D0_Ver_05                                                165u


// HW unit IDs
#define SpiConf_SpiHwUnit_SPI3          0u
#define SpiConf_SpiHwUnit_SPI4          1u


#define SPI_ABS_MAX_SEQUENCE            126u        //!< Define the absolute maximum number of sequences.
#define SPI_ABS_MAX_JOB                 161u        //!< Define the absolute maximum number of jobs.
#define SPI_ABS_MAX_CHANNEL             166u        //!< Define the absolute maximum number of channels.
#define SPI_ABS_MAX_HWUNIT              2u          //!< Define the absolute maximum number of HW units.


// redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1
#define Spi_Config                      SpiDriver_4Cyl


/*
**********************************************************************************************************************
* Type definitions
**********************************************************************************************************************
*/

// ToDo Automatically assign the following data types according to the used number of channels/jobs/sequences

//! \brief Data type used for channel identifiers.
typedef uint16 Spi_ChannelType;

//! \brief Data type used for job identifiers.
typedef uint16 Spi_JobType;

//! \brief Data type used for sequence identifiers.
typedef uint16 Spi_SequenceType;

// data type definition for the SPI transmit/receive word to be used to define Tx and Rx buffers
typedef uint16 Spi_DataType;

// data type definition for the SPI transmit default data
typedef uint16 Spi_DftDataType;

// post build configuration type
typedef enum
{
    Spi_Cfg_SpiDriver_4Cyl_e,
    Spi_Cfg_nrPbCfg_e
} Spi_ConfigType;


/*
 ***********************************************************************************************************************
 * Extern declarations
 ***********************************************************************************************************************
*/

#define  SPI_START_SEC_CONST_SLOW_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"
extern const Spi_ConfigType SpiDriver_4Cyl;
#define  SPI_STOP_SEC_CONST_SLOW_UNSPECIFIED
#include "Spi_Cfg_MemMap.h"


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
