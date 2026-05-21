#<RBHead>
#***********************************************************************************************************************
#*                                                                                                                     *
#*                                                  ROBERT BOSCH GMBH                                                  *
#*                                                      STUTTGART                                                      *
#*                                                                                                                     *
#*                                    Alle Rechte vorbehalten - All rights reserved                                    *
#*                                                                                                                     *
#***********************************************************************************************************************
#</RBHead>

package rba_Reset_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;


#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate {
    my $path_csources_s = $_[1][0];
    my $path_headers_s  = $_[1][1];
    my $path_scripts_s  = $_[2];

    conf_process::Log("Start " . WhoAmI() . " script");
    # Get current function name
    my $nameAction_s = (caller(0))[3];

    my $ecucReset_ph;
    my $callbackFct_s;
    my $legAdapt;
    my $legNames;
    my $usedInASW;
    my $comHWConf_h;
    my $comTrapConf_h;
    my $comSBConf_h;
    my @confData_a;
    my @confDataSoftRst_a;
    my @confDataRst_a;
    my @loopCond_a;
    my @loopCondIds_a;
    my @reconfig_a;
    my @reconfids_a;
    my @resetgrpids_a;
    my @orderConfig_a;
    my @grpOrderConfig_a;
    my @reconfNotExistResetId_a;
    my $softresetConfigured = 0;
    my $lengthExtHistBuf = 0;
    my $nvmBlkSize;
    my $constants_s;
    my $rba_Reset_CpuType;
    my $rba_Reset_CpuFam;
    my $rba_Reset_MachineType;
    my $rba_Reset_Dummy;
    my $hFileContent_s;
    my $cFileContent_s;
    my $txtFileContent_s;
    my $configOK;
    my $index1;
    my $index2;
    my $tmpVar1_s;
    my $result;
    my $i;
    my $j;
    my %resetArxmlStuff_h;
    my $replVal;
    my @arResetLoopCondOrder = ("RBA_RESET_DEFAULT_LOOPCOND");
    my $comTrapConfReconfigured = 0;



# **************************************************
# array initialisation
# **************************************************
    my @demEntry_a =     (
                        ["RBA_RESET_DEM_0", 0x00],
                        ["RBA_RESET_DEM_1", 0x01],
                        ["RBA_RESET_DEM_2", 0x02]
                        );

    my @resetRAMClrAreas_a = ("RBA_RESET_NOTHING", "RBA_RESET_PORST_AREA", "RBA_RESET_SWR_AREA", "RBA_RESET_TRAPHWR_AREA", "RBA_RESET_PORST_SIMU_AREA");

    my @resetIdOffset_a =     (
                            ["RBA_RESET_HWRIDOFFSET", 0x0000],
                            ["RBA_RESET_SBSWRIDOFFSET", 0x1000],
                            ["RBA_RESET_CBSWRIDOFFSET", 0x2000],
                            ["RBA_RESET_ASWSWRIDOFFSET", 0x3000],
                            ["RBA_RESET_ASWSFTRIDOFFSET", 0x4000],
                            ["RBA_RESET_CPU0_TRAPIDOFFSET", 0x5000],
                            ["RBA_RESET_CPU1_TRAPIDOFFSET", 0x6000],
                            ["RBA_RESET_CPU2_TRAPIDOFFSET", 0x7000]
                            );

    my %trapClassNumberOffset_h =     (
                            IFX =>
                            [
                            {"offset" => "RBA_RESET_TCN1_OFFSET", "value" => 0x0003},
                            {"offset" => "RBA_RESET_TCN2_OFFSET", "value" => 0x000C},
                            {"offset" => "RBA_RESET_TCN3_OFFSET", "value" => 0x0013},
                            {"offset" => "RBA_RESET_TCN4_OFFSET", "value" => 0x001C},
                            {"offset" => "RBA_RESET_TCN5_OFFSET", "value" => 0x0176},
                            {"offset" => "RBA_RESET_TCN6_OFFSET", "value" => 0x017A},
                            {"offset" => "RBA_RESET_TCN7_OFFSET", "value" => 0x017B}
                            ],
                            JDP =>
                            [
                            {"offset" => "RBA_RESET_EXCEPTION0_OFFSET", "value" => 0x0000},
                            {"offset" => "RBA_RESET_EXCEPTION1_OFFSET", "value" => 0x0001},
                            {"offset" => "RBA_RESET_EXCEPTION2_OFFSET", "value" => 0x0002},
                            {"offset" => "RBA_RESET_EXCEPTION3_OFFSET", "value" => 0x0003},
                            {"offset" => "RBA_RESET_EXCEPTION4_OFFSET", "value" => 0x0004},
                            {"offset" => "RBA_RESET_EXCEPTION5_OFFSET", "value" => 0x0005},
                            {"offset" => "RBA_RESET_EXCEPTION6_OFFSET", "value" => 0x0006},
                            {"offset" => "RBA_RESET_EXCEPTION7_OFFSET", "value" => 0x0007},
                            {"offset" => "RBA_RESET_EXCEPTION8_OFFSET", "value" => 0x0008},
                            {"offset" => "RBA_RESET_EXCEPTION9_OFFSET", "value" => 0x0009},
                            {"offset" => "RBA_RESET_EXCEPTION10_OFFSET", "value" => 0x000A},
                            {"offset" => "RBA_RESET_EXCEPTION11_OFFSET", "value" => 0x000B}
                            ]
                            );

# reset group ids
    my @groupIds_a = (
                ["RBA_RESET_GRP_POWERON_E", "PowerOn reset group id"],
                ["RBA_RESET_GRP_HWRESET_E", "hw reset group id"],
                ["RBA_RESET_GRP_TRAP_E", "trap group id"],
                ["RBA_RESET_GRP_DES_E", "trap group id"],
                ["RBA_RESET_GRP_FES_E", "trap group id"],
                ["RBA_RESET_GRP_SMU_E", "smu group id"],
                ["RBA_RESET_GRP_WDT_E", "wdt group id"],
                ["RBA_RESET_GRP_SB_E", "sb reset group id"],
                ["RBA_RESET_GRP_CB_E", "cb reset group id"],
                ["RBA_RESET_GRP_SOFTRESET_E", "softreset group id"],
                ["RBA_RESET_GRP_SYC_KL15RST_E", "reset group for syc T15 handling"]
                );

# reset ids
    my %hwResetConf_h =  (
                IFX =>
                [
                {"id" => "RBA_RESET_POWERON_E", "desc" => "PowerOn Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_POWERON_WARM_E", "desc" => "Warm PowerOn Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_POWERON_WDT_E", "desc" => "PowerOn Monitoring Modul Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_POWERON_KL15_E", "desc"    => "NOT USED: PowerOn T15 Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_ESR0_E", "desc"    => "ESR0 Line Reset", "loopcond" => "",    "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_ESR1_E", "desc" => "ESR1 Line Reset", "loopcond"    => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_WDT_E", "desc" => "NOT USED: Watchdog Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_SMU_E", "desc" => "SMU Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_STM012_E", "desc" => "Cerberus System Reset", "loopcond" => "", "demvis" => "",    "histbufvis" => ""},
                {"id" => "RBA_RESET_OCDS_E", "desc" => "OCDS Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CB013_E", "desc" => "Cerberus System Reset", "loopcond" => "", "demvis" => "",    "histbufvis" => ""},
                {"id" => "RBA_RESET_SWD_E", "desc" => "Cerberus System Reset", "loopcond" => "", "demvis" => "",    "histbufvis" => ""},
                {"id" => "RBA_RESET_HSM_E", "desc" => "Cerberus System Reset", "loopcond" => "", "demvis" => "",    "histbufvis" => ""},
                {"id" => "RBA_RESET_TP_E", "desc" => "TP Reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_CANWAK_E", "desc" => "CAN wakeup reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_PIN1WAK_E", "desc" => "PIN1 wakeup reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_PIN2WAK_E", "desc" => "PIN2 wakeup reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_PIN3WAK_E", "desc" => "PIN3 wakeup reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_STCWAK_E", "desc" => "StopCounter wakeup reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_HW_E", "desc" => "NOT USED: HW Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""}
                ],
                JDP =>
                [
                {"id" => "RBA_RESET_POWERON_E", "desc" => "PowerOn Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_POWERON_WARM_E", "desc" => "Warm PowerOn Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_POWERON_WDT_E", "desc" => "PowerOn Monitoring Modul Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_POWERON_KL15_E", "desc"    => "NOT USED: PowerOn T15 Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_ESR0_E", "desc"    => "ESR0 Line Reset", "loopcond" => "",    "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_ESR1_E", "desc" => "ESR1 Line Reset", "loopcond"    => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_WDT_E", "desc" => "NOT USED: Watchdog Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_OCDS", "desc" => "NOT USED: OCDS Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CB0_E", "desc" => "NOT USED: Cerberus System Reset", "loopcond" => "", "demvis" => "",    "histbufvis" => ""},
                {"id" => "RBA_RESET_CB1_E", "desc" => "NOT USED: Cerberus Debug Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CB3_E", "desc" => "NOT USED: Cerberus Application Reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_TP_E", "desc" => "NOT USED: TP Reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_CANWAK_E", "desc" => "CAN wakeup reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_PIN1WAK_E", "desc" => "PIN1 wakeup reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_PIN2WAK_E", "desc" => "PIN2 wakeup reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_PIN3WAK_E", "desc" => "PIN3 wakeup reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_STCWAK_E", "desc" => "StopCounter wakeup reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_HW_E", "desc" => "NOT USED: HW Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_SOFTDEST_E", "desc" => "SW destructive reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_JTAGDEST_E", "desc" => "JTAG destructive reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_HSMDEST_E", "desc" => "HSM destructive reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_TSRDEST_E", "desc" => "temperature sensor destructive reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_FCCUHARD_E", "desc" => "FCCU hard reaction reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_FCCUSOFT_E", "desc" => "FCCU soft reaction", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_JTAGFUNC_E", "desc" => "JTAG functional reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_HSMFUNC_E", "desc" => "HSM functional reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_TSRFUNC_E", "desc" => "temperature sensor functional reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_VORFUNC_E", "desc" => "voltage out of range functional reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_NOTDEFINED_E", "desc" => "not a known reset bit in RGM_FES", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_FFRRDEST_E", "desc" => "FOSU destructive reset - FCCU failure to react reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_SSCMDEST_E", "desc" => "SSCM destructive reset request", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_FLASH_E", "desc" => "Flash Fatal Error reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_PLL0_E", "desc" => "PLL0 Lock Failure reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CMU_FHL0_E", "desc" => "System Frequency Out of Range reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CMU_OLR_E", "desc" => "Oscillator Failure reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CORE_E", "desc" => "Core Debug reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CWD_E", "desc" => "Core Watchdog reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_SWT_E", "desc" => "System Watchdog reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""}
                ]

            );

    my %trapConf_h = (
                IFX =>
                [
                {"id" => "RBA_RESET_CPUx_TRAP_MMU_VAF_E", "desc" => "TCN = 0, TIN = 0: MMU: Virtual Address Fill", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_MMU_VAP_E", "desc" => "TCN = 0, TIN = 1: MMU: Virtual Address Protection", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_TCN0_UNKNOWN_E", "desc" => "TCN = 0, TIN = >1 ", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_TCN1_TIN0_E", "desc" =>    "TCN = 1, TIN = 0: Unknown ", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_INTPROT_PRIV_E", "desc" =>    "TCN = 1, TIN = 1: Privileged Instruction", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_INTPROT_MPR_E", "desc" => "TCN = 1, TIN = 2: Memory Protection: Read Access", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_INTPROT_MPW_E", "desc" => "TCN = 1, TIN = 3: Memory Protection: Write Access", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_INTPROT_MPX_E", "desc" => "TCN = 1, TIN = 4: Memory Protection: Execution Access", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_INTPROT_MPP_E", "desc" => "TCN = 1, TIN = 5: Memory Protection: Peripheral Access", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_INTPROT_MPN_E", "desc" => "TCN = 1, TIN = 6: Memory Protection: Null Address", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_INTPROT_GRWP_E", "desc" => "TCN = 1, TIN = 7: Global Register Write Protection", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_TCN1_UNKNOWN_E", "desc" =>  "TCN = 1, TIN = >7 ", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_TCN2_TIN0_E", "desc" => "TCN = 2, TIN = : Unknown", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_INSTRERR_IOPC_E", "desc" => "TCN = 2, TIN = 1: Illegal Opcode", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_INSTRERR_UOPC_E", "desc" => "TCN = 2, TIN = 2: Unimplemented Opcode", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_INSTRERR_OPD_E", "desc" => "TCN = 2, TIN = 3: Invalid Operand Specification", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_INSTRERR_ALN_E", "desc" => "TCN = 2, TIN = 4: Data Address Alignment Error", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_INSTRERR_MEM_E", "desc" =>    "TCN = 2, TIN = 5: Invalid Local Memory Address", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_TCN2_UNKNOWN_E", "desc" => "TCN = 2, TIN = >5 ", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_TCN3_TIN0_E", "desc" => "TCN = 3, TIN = 0: Unknown", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_CONTMANA_FCD_E", "desc" => "TCN = 3, TIN = 1: Free Context List Depleted", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_CONTMANA_CDO_E", "desc" => "TCN = 3, TIN = 2: Call Depth Overflow", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_CONTMANA_CDU_E", "desc" => "TCN = 3, TIN = 3: Call Depth Underflow", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_CONTMANA_FCU_E", "desc" => "TCN = 3, TIN = 4: Free Context List Underflow", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_CONTMANA_CSU_E", "desc" => "TCN = 3, TIN = 5: Context List Underflow", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_CONTMANA_CTYP_E", "desc" => "TCN = 3, TIN = 6: Context Type Error", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_CONTMANA_NEST_E", "desc" => "TCN = 3, TIN = 7: Nesting Error", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_TCN3_UNKNOWN_E", "desc" => "TCN = 3, TIN = >7 ", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_TCN4_TIN0_E", "desc" => "TCN = 4, TIN = 0: Unknown", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PSE_E", "desc" => "TCN = 4, TIN = 1: Program Fetch Synchronous Error", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DSE_E", "desc" => "TCN = 4, TIN = 2: Data Access Synchronous Error", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DAE_E", "desc" => "TCN = 4, TIN = 3: Data Access Asynchronous Error", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_CAE_E", "desc" => "TCN = 4, TIN = 4: Coprocessor TRAP_ Asynchronous Error", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_E", "desc" => "TCN = 4, TIN = 5: Program Memory Integrity Error - no bit set in PIETR", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_E", "desc" => "TCN = 4, TIN = 6: Data Memory Integrity Error - no bit set in DIETR", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_TCN4_UNKNOWN_E", "desc" => "TCN = 4, TIN = >6", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
# PIE
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_UNKNOWN_E", "desc" => "TCN = 4, TIN = 5: no bit is set in PIETR", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI NonSafe: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI NonSafe: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI NonSafe: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI NonSafe: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI NonSafe: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI NonSafe: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI NonSafe: Program Integrity Error Safety Pro-tection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI NonSafe: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI Safe: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI Safe: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI Safe: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI Safe: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI Safe: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI Safe: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI Safe: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU0, DMI Safe: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI NonSafe: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI NonSafe: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI NonSafe: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI NonSafe: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_DMI_CPU1_0NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI NonSafe: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI NonSafe: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI NonSafe: Program Integrity Error Safety Pro-tection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI NonSafe: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI Safe: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI Safe: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_DMI_CPU1_SAFE_E", "desc" =>    "TCN = 4, TIN = 5: CPU1, DMI Safe: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI Safe: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI Safe: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI Safe: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI Safe: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU1, DMI Safe: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI NonSafe: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI NonSafe: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI NonSafe: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI NonSafe: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_DMI_CPU2_0NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI NonSafe: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI NonSafe: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_DMI_CPU2_NONSAFE_E",  "desc" => "TCN = 4, TIN = 5: CPU2, DMI NonSafe: Program Integrity Error Safety Pro-tection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI NonSafe: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI Safe: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI Safe: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI Safe: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI Safe: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI Safe: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI Safe: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI Safe: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 5: CPU2, DMI Safe: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine0: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine0: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine0: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine0: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine0: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine0: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine0: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine0: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine1: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine1: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine1: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine1: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine1: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine1: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_SP_SP_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine1: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 5: SDMA MoveEngine1: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_CERBERUS_E", "desc" => "TCN = 4, TIN = 5: Cerberus: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_CERBERUS_E", "desc" => "TCN = 4, TIN = 5: Cerberus: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_CERBERUS_E", "desc" => "TCN = 4, TIN = 5: Cerberus: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_CERBERUS_E", "desc" => "TCN = 4, TIN = 5: Cerberus: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_CERBERUS_E", "desc" => "TCN = 4, TIN = 5: Cerberus: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_CERBERUS_E", "desc" => "TCN = 4, TIN = 5: Cerberus: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_CERBERUS_E", "desc" => "TCN = 4, TIN = 5: Cerberus: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_CERBERUS_E", "desc" => "TCN = 4, TIN = 5: Cerberus: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_DMA_ME0_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine0: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_DMA_ME0_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine0: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_DMA_ME0_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine0: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_DMA_ME0_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine0: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_DMA_ME0_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine0: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_DMA_ME0_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine0: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_DMA_ME0_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine0: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_DMA_ME0_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine0: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_DMA_ME1_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine1: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_DMA_ME1_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine1: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_DMA_ME1_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine1: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_DMA_ME1_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine1: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_DMA_ME1_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine1: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_DMA_ME1_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine1: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_DMA_ME1_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine1: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_DMA_ME1_E", "desc" => "TCN = 4, TIN = 5: DMA MoveEngine1: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_HSSL_E", "desc" => "TCN = 4, TIN = 5: HSSL: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_HSSL_E", "desc" => "TCN = 4, TIN = 5: HSSL: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_HSSL_E", "desc" => "TCN = 4, TIN = 5: HSSL: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_HSSL_E", "desc" => "TCN = 4, TIN = 5: HSSL: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_HSSL_E", "desc" => "TCN = 4, TIN = 5: HSSL: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_HSSL_E", "desc" => "TCN = 4, TIN = 5: HSSL: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_HSSL_E", "desc" => "TCN = 4, TIN = 5: HSSL: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_HSSL_E", "desc" => "TCN = 4, TIN = 5: HSSL: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_ETHERNET_E", "desc" => "TCN = 4, TIN = 5: Ethernet: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_ETHERNET_E", "desc" => "TCN = 4, TIN = 5: Ethernet: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_ETHERNET_E", "desc" => "TCN = 4, TIN = 5: Ethernet: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_ETHERNET_E", "desc" => "TCN = 4, TIN = 5: Ethernet: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_ETHERNET_E", "desc" => "TCN = 4, TIN = 5: Ethernet: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_ETHERNET_E", "desc" => "TCN = 4, TIN = 5: Ethernet: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_ETHERNET_E", "desc" => "TCN = 4, TIN = 5: Ethernet: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_ETHERNET_E", "desc" => "TCN = 4, TIN = 5: Ethernet: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_HSM_E", "desc" => "TCN = 4, TIN = 5: HSM: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_HSM_E", "desc" => "TCN = 4, TIN = 5: HSM: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_HSM_E", "desc" => "TCN = 4, TIN = 5: HSM: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_HSM_E", "desc" => "TCN = 4, TIN = 5: HSM: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_HSM_E", "desc" => "TCN = 4, TIN = 5: HSM: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_HSM_E", "desc" => "TCN = 4, TIN = 5: HSM: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_HSM_E", "desc" => "TCN = 4, TIN = 5: HSM: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_HSM_E", "desc" => "TCN = 4, TIN = 5: HSM: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU0 SRI PMI: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU0 SRI PMI: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU0 SRI PMI: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU0 SRI PMI: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU0 SRI PMI: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU0 SRI PMI: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU0 SRI PMI: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU0 SRI PMI: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU1 SRI PMI: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU1 SRI PMI: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU1 SRI PMI: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU1 SRI PMI: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU1 SRI PMI: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU1 SRI PMI: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU1 SRI PMI: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU1 SRI PMI: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU2 SRI PMI: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU2 SRI PMI: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU2 SRI PMI: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU2 SRI PMI: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU2 SRI PMI: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU2 SRI PMI: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU2 SRI PMI: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 5: CPU2 SRI PMI: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_SRI_DAM_E", "desc" => "TCN = 4, TIN = 5: SRI DAM: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_SRI_DAM_E", "desc" => "TCN = 4, TIN = 5: SRI DAM: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_SRI_DAM_E", "desc" => "TCN = 4, TIN = 5: SRI DAM: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_SRI_DAM_E", "desc" => "TCN = 4, TIN = 5: SRI DAM: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_SRI_DAM_E", "desc" => "TCN = 4, TIN = 5: SRI DAM: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_SRI_DAM_E", "desc" => "TCN = 4, TIN = 5: SRI DAM: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_SRI_DAM_E", "desc" => "TCN = 4, TIN = 5: SRI DAM: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_SRI_DAM_E", "desc" => "TCN = 4, TIN = 5: SRI DAM: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 5: Cerberus Back Bone Bus ED: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 5: Cerberus Back Bone Bus ED: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 5: Cerberus Back Bone Bus ED: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 5: Cerberus Back Bone Bus ED: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 5: Cerberus Back Bone Bus ED: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 5: Cerberus Back Bone Bus ED: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 5: Cerberus Back Bone Bus ED: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 5: Cerberus Back Bone Bus ED: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_CIF_ED_E", "desc" => "TCN = 4, TIN = 5: CIF Master on Back Bone Bus ED: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_CIF_ED_E", "desc" => "TCN = 4, TIN = 5: CIF Master on Back Bone Bus ED: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_CIF_ED_E", "desc" => "TCN = 4, TIN = 5: CIF Master on Back Bone Bus ED: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_CIF_ED_E", "desc" => "TCN = 4, TIN = 5: CIF Master on Back Bone Bus ED: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_CIF_ED_E", "desc" => "TCN = 4, TIN = 5: CIF Master on Back Bone Bus ED: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_CIF_ED_E", "desc" => "TCN = 4, TIN = 5: CIF Master on Back Bone Bus ED: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_CIF_ED_E", "desc" => "TCN = 4, TIN = 5: CIF Master on Back Bone Bus ED: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_CIF_ED_E", "desc" => "TCN = 4, TIN = 5: CIF Master on Back Bone Bus ED: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IED_LMU_ED_E", "desc" => "TCN = 4, TIN = 5: LMU Master on Back Bone Bus ED: Program Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_T_LMU_ED_E", "desc" => "TCN = 4, TIN = 5: LMU Master on Back Bone Bus ED: Program Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_C_LMU_ED_E", "desc" => "TCN = 4, TIN = 5: LMU Master on Back Bone Bus ED: Program Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_S_LMU_ED_E", "desc" => "TCN = 4, TIN = 5: LMU Master on Back Bone Bus ED: Program Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BI_LMU_ED_E", "desc" => "TCN = 4, TIN = 5: LMU Master on Back Bone Bus ED: Program Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_DUAL_LMU_ED_E", "desc" => "TCN = 4, TIN = 5: LMU Master on Back Bone Bus ED: Program Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_SP_LMU_ED_E", "desc" => "TCN = 4, TIN = 5: LMU Master on Back Bone Bus ED: Program Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_PIE_IE_BS_LMU_ED_E", "desc" => "TCN = 4, TIN = 5: LMU Master on Back Bone Bus ED: Program Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
# DIE
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_UNKNOWN_E", "desc" => "TCN = 4, TIN = 6: no bit is set in DIETR", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI NonSafe: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI NonSafe: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI NonSafe: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI NonSafe: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI NonSafe: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI NonSafe: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI NonSafe: Data Integrity Error Safety Pro-tection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_DMI_CPU0_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI NonSafe: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI Safe: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI Safe: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI Safe: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI Safe: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI Safe: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI Safe: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI Safe: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_DMI_CPU0_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU0, DMI Safe: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI NonSafe: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI NonSafe: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI NonSafe: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI NonSafe: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI NonSafe: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI NonSafe: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI NonSafe: Data Integrity Error Safety Pro-tection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_DMI_CPU1_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI NonSafe: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI Safe: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI Safe: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI Safe: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI Safe: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI Safe: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI Safe: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI Safe: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_DMI_CPU1_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU1, DMI Safe: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI NonSafe: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI NonSafe: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI NonSafe: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI NonSafe: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI NonSafe: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI NonSafe: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI NonSafe: Data Integrity Error Safety Pro-tection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_DMI_CPU2_NONSAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI NonSafe: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI Safe: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI Safe: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI Safe: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI Safe: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI Safe: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI Safe: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI Safe: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_DMI_CPU2_SAFE_E", "desc" => "TCN = 4, TIN = 6: CPU2, DMI Safe: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine0: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine0: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine0: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine0: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine0: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine0: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine0: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_SDMA_ME0_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine0: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine1: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine1: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine1: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine1: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine1: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine1: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_SP_SP_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine1: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_SDMA_ME1_E", "desc" => "TCN = 4, TIN = 6: SDMA MoveEngine1: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_CERBERUS_E", "desc" => "TCN = 4, TIN = 6: Cerberus: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_CERBERUS_E", "desc" => "TCN = 4, TIN = 6: Cerberus: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_CERBERUS_E", "desc" => "TCN = 4, TIN = 6: Cerberus: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_CERBERUS_E", "desc" => "TCN = 4, TIN = 6: Cerberus: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_CERBERUS_E", "desc" => "TCN = 4, TIN = 6: Cerberus: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_CERBERUS_E", "desc" => "TCN = 4, TIN = 6: Cerberus: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_CERBERUS_E", "desc" => "TCN = 4, TIN = 6: Cerberus: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_CERBERUS_E", "desc" => "TCN = 4, TIN = 6: Cerberus: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_DMA_ME0_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine0: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_DMA_ME0_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine0: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_DMA_ME0_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine0: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_DMA_ME0_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine0: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_DMA_ME0_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine0: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_DMA_ME0_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine0: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_DMA_ME0_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine0: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_DMA_ME0_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine0: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_DMA_ME1_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine1: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_DMA_ME1_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine1: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_DMA_ME1_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine1: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_DMA_ME1_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine1: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_DMA_ME1_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine1: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_DMA_ME1_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine1: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_DMA_ME1_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine1: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_DMA_ME1_E", "desc" => "TCN = 4, TIN = 6: DMA MoveEngine1: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_HSSL_E", "desc" => "TCN = 4, TIN = 6: HSSL: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_HSSL_E", "desc" => "TCN = 4, TIN = 6: HSSL: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_HSSL_E", "desc" => "TCN = 4, TIN = 6: HSSL: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_HSSL_E", "desc" => "TCN = 4, TIN = 6: HSSL: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_HSSL_E", "desc" => "TCN = 4, TIN = 6: HSSL: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_HSSL_E", "desc" => "TCN = 4, TIN = 6: HSSL: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_HSSL_E", "desc" => "TCN = 4, TIN = 6: HSSL: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_HSSL_E", "desc" => "TCN = 4, TIN = 6: HSSL: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_ETHERNET_E", "desc" => "TCN = 4, TIN = 6: Ethernet: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_ETHERNET_E", "desc" => "TCN = 4, TIN = 6: Ethernet: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_ETHERNET_E", "desc" => "TCN = 4, TIN = 6: Ethernet: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_ETHERNET_E", "desc" => "TCN = 4, TIN = 6: Ethernet: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_ETHERNET_E", "desc" => "TCN = 4, TIN = 6: Ethernet: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_ETHERNET_E", "desc" => "TCN = 4, TIN = 6: Ethernet: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_ETHERNET_E", "desc" => "TCN = 4, TIN = 6: Ethernet: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_ETHERNET_E", "desc" => "TCN = 4, TIN = 6: Ethernet: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_HSM_E", "desc" => "TCN = 4, TIN = 6: HSM: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_HSM_E", "desc" => "TCN = 4, TIN = 6: HSM: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_HSM_E", "desc" => "TCN = 4, TIN = 6: HSM: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_HSM_E", "desc" => "TCN = 4, TIN = 6: HSM: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_HSM_E", "desc" => "TCN = 4, TIN = 6: HSM: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_HSM_E", "desc" => "TCN = 4, TIN = 6: HSM: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_HSM_E", "desc" => "TCN = 4, TIN = 6: HSM: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_HSM_E", "desc" => "TCN = 4, TIN = 6: HSM: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU0 SRI PMI: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU0 SRI PMI: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU0 SRI PMI: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU0 SRI PMI: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU0 SRI PMI: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU0 SRI PMI: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU0 SRI PMI: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_SRI_CPU0_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU0 SRI PMI: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU1 SRI PMI: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU1 SRI PMI: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU1 SRI PMI: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU1 SRI PMI: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU1 SRI PMI: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU1 SRI PMI: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU1 SRI PMI: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_SRI_CPU1_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU1 SRI PMI: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU2 SRI PMI: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU2 SRI PMI: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU2 SRI PMI: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU2 SRI PMI: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU2 SRI PMI: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU2 SRI PMI: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU2 SRI PMI: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_SRI_CPU2_PMI_E", "desc" => "TCN = 4, TIN = 6: CPU2 SRI PMI: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_SRI_DAM_E", "desc" => "TCN = 4, TIN = 6: SRI DAM: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_SRI_DAM_E", "desc" => "TCN = 4, TIN = 6: SRI DAM: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_SRI_DAM_E", "desc" => "TCN = 4, TIN = 6: SRI DAM: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_SRI_DAM_E", "desc" => "TCN = 4, TIN = 6: SRI DAM: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_SRI_DAM_E", "desc" => "TCN = 4, TIN = 6: SRI DAM: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_SRI_DAM_E", "desc" => "TCN = 4, TIN = 6: SRI DAM: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_SRI_DAM_E", "desc" => "TCN = 4, TIN = 6: SRI DAM: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_SRI_DAM_E", "desc" => "TCN = 4, TIN = 6: SRI DAM: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 6: Cerberus Back Bone Bus ED: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 6: Cerberus Back Bone Bus ED: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 6: Cerberus Back Bone Bus ED: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 6: Cerberus Back Bone Bus ED: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 6: Cerberus Back Bone Bus ED: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 6: Cerberus Back Bone Bus ED: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 6: Cerberus Back Bone Bus ED: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_CERBERUS_ED_E", "desc" => "TCN = 4, TIN = 6: Cerberus Back Bone Bus ED: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_CIF_ED_E", "desc" => "TCN = 4, TIN = 6: CIF Master on Back Bone Bus ED: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_CIF_ED_E", "desc" => "TCN = 4, TIN = 6: CIF Master on Back Bone Bus ED: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_CIF_ED_E", "desc" => "TCN = 4, TIN = 6: CIF Master on Back Bone Bus ED: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_CIF_ED_E", "desc" => "TCN = 4, TIN = 6: CIF Master on Back Bone Bus ED: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_CIF_ED_E", "desc" => "TCN = 4, TIN = 6: CIF Master on Back Bone Bus ED: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_CIF_ED_E", "desc" => "TCN = 4, TIN = 6: CIF Master on Back Bone Bus ED: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_CIF_ED_E", "desc" => "TCN = 4, TIN = 6: CIF Master on Back Bone Bus ED: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_CIF_ED_E", "desc" => "TCN = 4, TIN = 6: CIF Master on Back Bone Bus ED: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IED_LMU_ED_E", "desc" => "TCN = 4, TIN = 6: LMU Master on Back Bone Bus ED: Data Integrity Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_T_LMU_ED_E", "desc" => "TCN = 4, TIN = 6: LMU Master on Back Bone Bus ED: Data Integrity Error Tag Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_C_LMU_ED_E", "desc" => "TCN = 4, TIN = 6: LMU Master on Back Bone Bus ED: Data Integrity Error Cache Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_S_LMU_ED_E", "desc" => "TCN = 4, TIN = 6: LMU Master on Back Bone Bus ED: Data Integrity Error Scratchpad Memory", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BI_LMU_ED_E", "desc" => "TCN = 4, TIN = 6: LMU Master on Back Bone Bus ED: Data Integrity Error Bus Interface", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_DUAL_LMU_ED_E", "desc" => "TCN = 4, TIN = 6: LMU Master on Back Bone Bus ED: Data Integrity Error Dual Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_SP_LMU_ED_E", "desc" => "TCN = 4, TIN = 6: LMU Master on Back Bone Bus ED: Data Integrity Error Safety Protection Error Detected", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSBUSERR_DIE_IE_BS_LMU_ED_E", "desc" => "TCN = 4, TIN = 6: LMU Master on Back Bone Bus ED: Data Integrity Error Bus Slave Access Indicator", "loopcond" => "", "demvis" => "", "histbufvis" => ""},

                {"id" => "RBA_RESET_CPUx_TRAP_TCN5_TIN0_E", "desc" => "TCN = 5, TIN = 0: Unknown", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_ASSTRAP_OVF_E", "desc" => "TCN = 5, TIN = 1: Arithmetic Overflow", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_ASSTRAP_SOVF_E", "desc" => "TCN = 5, TIN = 2: Sticky Arithmetic Overflow", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_TCN5_UNKNOWN_E", "desc" => "TCN = 5, TIN = >2 ", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_SYSCALL_SYS_E", "desc" => "TCN = 6, TIN = 0-255: System Call", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_UNKNOWN_E", "desc" => "TCN = 7, TIN = 0: no SMUT, no ESR1, no ESR0 bit", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_ESR0_E", "desc" => "TCN = 7, TIN = 0: NMI ESR0", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_ESR1_E", "desc" => "TCN = 7, TIN = 0: NMI ESR1", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMUT_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT additional information under", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_CPU0_MPU_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT CPU0: MPU error (registers, DSPR, PSPR)", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_CPU1_MPU_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT CPU1: MPU error (registers, DSPR, PSPR)", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_CPU2_MPU_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT CPU2: MPU error (registers, DSPR, PSPR)", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_IR_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT IR: Interrupt Monitor: EDC error", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_CGU_WDT_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT CGU WDT:  System PLL OSC_WDT: out of range input clock", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_CGU_PLLLOL_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT CGU PLL LossOfLock:  System PLL VCO Loss-of-Lock Event", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_CGU_PLLERAYLOL_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT CGU PLL ERAY LossOfLock:  PLL_ERAY VCO Loss-of-Lock Event", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_CGU_STM_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT CGU STM:  Clock monitoring: Out of range frequency STM", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_CGU_PLLERAY_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT CGU PLLERAY:  Clock monitoring: Out of range frequency PLL_ERAY", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_CGU_PLL_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT CGU PLL: Clock monitoring: Out of range frequency System PLL", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_CGU_SRI_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT CGU SRI:  Clock monitoring: Out of range frequency SRI", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_CGU_SPB_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT CGU SPB:  Clock monitoring: Out of range frequency SPB", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_CGU_CPU0_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT CGU CPU0: Clock monitoring: Out of range frequency CPU0", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_SCUEVR_12UV_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT: EVR 1.2V digital undervoltage", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_SCUEVR_12OV_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT: EVR 1.2V digital overvoltage", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_SCUEVR_33UV_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT: EVR 3.3V undervoltage", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_SCUEVR_33OV_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT: EVR 3.3V overvoltage", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_SCUEVR_5UV_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT: EVR 5V supply undervoltage", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_SCUEVR_5OV_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT: EVR 5V supply overvoltage", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_SWDT_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT: safety watchdog timeout", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_WDT0_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT: watchdog0 timeout", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_WDT1_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT: watchdog1 timeout", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_NMI_SMU_WDT2_E", "desc" => "TCN = 7, TIN = 0: NMI SMUT: watchdog2 timeout", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_TRAP_TCN7_UNKNOWN_E", "desc" => "TCN = 7, TIN = >0" , "loopcond" => "", "demvis" => "", "histbufvis" => ""}
                ],
                JDP =>
                [
                {"id" => "RBA_RESET_CPUx_EXC_SYSRST_E", "desc" => "System Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_CRITINP_E", "desc" => "Critical Input" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_UNKNOWN_E", "desc" => "Machine Check UNKNOWN" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_MCP_E", "desc" => "Machine Check Input Pin" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_IC_DPERR_E", "desc" => "Machine Check Instruction Cache data array parity error" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_RES2_E", "desc" => "Machine Check Reserved" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_DC_DPERR_E", "desc" => "Machine Check Data Cache data array parity error" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_EXCP_ERR_E", "desc" => "Machine Check ISI or Bus Error" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_IC_TPERR_E", "desc" => "Machine Check Instruction Cache Tag parity error" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_DC_TPERR_E", "desc" => "Machine Check Data Cache parity error" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_IC_LKERR_E", "desc" => "Machine Check Instruction Cache Lock error" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_DC_LKERR_E", "desc" => "Machine Check Data Cache Lock error" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_RES9_E", "desc" => "Machine Check Reserved" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_RES10_E", "desc" => "Machine Check Reserved" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_NMI_E", "desc" => "Machine Check NMI, depending on FCCU configuration the FCCU errors will lead to this exception" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_MAV_E", "desc" => "Machine Check MCAR Address Valid" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_MEA_E", "desc" => "Machine Check MCAR holds Effective Address" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_U_E", "desc" => "Machine Check User" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_IF_E", "desc" => "Machine Check Instruction Fetch Error Report" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_LD_E", "desc" => "Machine Check Load type instruction Error Report" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_ST_E", "desc" => "Machine Check Store type instruction Error Report" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_G_E", "desc" => "Machine Check Guarded instruction Error Report" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_RES19_E", "desc" => "Machine Check Reserved" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_RES20_E", "desc" => "Machine Check Reserved" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_STACK_ERR_E", "desc" => "Machine Check Stack Access Limit Check Error" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_IMEM_PERR_E", "desc" => "Machine Check Instruction Mem (IMEM) Parity Error" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_DMEM_RDPERR_E", "desc" => "Machine Check Data Mem (DMEM) Read Parity Error" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_DMEM_WRPERR_E", "desc" => "Machine Check Data Mem (DMEM) Write Parity Error" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_RES25_E", "desc" => "Machine Check Reserved" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_RES26_E", "desc" => "Machine Check Reserved" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_BUS_IRERR_E", "desc" => "Machine Check Read bus error on Instruction recovery linefill" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_BUS_DRERR_E", "desc" => "Machine Check Read bus error on data load" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_BUS_WRERR_E", "desc" => "Machine Check Write bus error on store to bus or DMEM imprecise write error " , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_BUS_WRDSI_E", "desc" => "Machine Check Write bus error on buffered store to bus ..." , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_MCHK_RES31_E", "desc" => "Machine Check Reserved" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_DATAST_E", "desc" => "Data Storage not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_DATAST_PIL_E", "desc" => "Data Storage PIL not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_DATAST_PPR_E", "desc" => "Data Storage PPR not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_DATAST_PTR_E", "desc" => "Data Storage PTR not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_DATAST_FP_E", "desc" => "Data Storage FP not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_DATAST_ST_E", "desc" => "Data Storage: Store operation" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_DATAST_BO_E", "desc" => "Data Storage BO not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_DATAST_SPV_E", "desc" => "Data Storage: LSP/EFPU APU operation" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_DATAST_VLEMI_E", "desc" => "Data Storage: VLE Mode Instruction" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_INSTRST_E", "desc" => "Instruction Storage not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_INSTRST_PIL_E", "desc" => "Instruction Storage PIL not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_INSTRST_PPR_E", "desc" => "Instruction Storage PPR not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_INSTRST_PTR_E", "desc" => "Instruction Storage PTR not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_INSTRST_FP_E", "desc" => "Instruction Storage FP not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_INSTRST_ST_E", "desc" => "Instruction Storage ST not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_INSTRST_BO_E", "desc" => "Instruction Storage BO" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_INSTRST_SPV_E", "desc" => "Instruction Storage SPV not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_INSTRST_VLEMI_E", "desc" => "Instruction Storage: VLE Mode Instruction" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EXTINT_E", "desc" => "Exernal Interrupt" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_ALIGN_E", "desc" => "Alignment not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_ALIGN_PIL_E", "desc" => "Alignment PIL not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_ALIGN_PPR_E", "desc" => "Alignment PPR not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_ALIGN_PTR_E", "desc" => "Alignment PTR not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_ALIGN_FP_E", "desc" => "Alignment FP not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_ALIGN_ST_E", "desc" => "Alignment: Store operation" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_ALIGN_BO_E", "desc" => "Alignment BO not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_ALIGN_SPV_E", "desc" => "Alignment: LSP/EFPU APU operation" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_ALIGN_VLEMI_E", "desc" => "Alignment: VLE Mode Instruction" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_PROGRAM_E", "desc" => "Program not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_PROGRAM_PIL_E", "desc" => "Program: Illegal Instruction exception" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_PROGRAM_PPR_E", "desc" => "Program: Privileged Instruction exception" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_PROGRAM_PTR_E", "desc" => "Program: Trap exception" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_PROGRAM_FP_E", "desc" => "Program: FP Floating point operation" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_PROGRAM_ST_E", "desc" => "Program: ST not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_PROGRAM_BO_E", "desc" => "Program: BO not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_PROGRAM_SPV_E", "desc" => "Program: SPV not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_PROGRAM_VLEMI_E", "desc" => "Program: VLEMI VLE Mode instruction" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_PERFMON_E", "desc" => "Performance Monitor" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_SYSCALL_E", "desc" => "System Call not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_SYSCALL_PIL_E", "desc" => "System Call PIL not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_SYSCALL_PPR_E", "desc" => "System Call PPR specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_SYSCALL_PTR_E", "desc" => "System Call PTR not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_SYSCALL_FP_E", "desc" => "System Call FP not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_SYSCALL_ST_E", "desc" => "System Call ST not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_SYSCALL_BO_E", "desc" => "System Call BO not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_SYSCALL_SPV_E", "desc" => "System Call SPV not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_SYSCALL_VLEMI_E", "desc" => "System Call: VLE Mode Instruction" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_DEBUG_E", "desc" => "Debug" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUDATAEXC_E", "desc" => "EFPU Data Exception not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUDATAEXC_PIL_E", "desc" => "EFPU Data Exception PIL not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUDATAEXC_PPR_E", "desc" => "EFPU Data Exception PPR not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUDATAEXC_PTR_E", "desc" => "EFPU Data Exception PTR not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUDATAEXC_FP_E", "desc" => "EFPU Data Exception FP not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUDATAEXC_ST_E", "desc" => "EFPU Data Exception ST not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUDATAEXC_BO_E", "desc" => "EFPU Data Exception BO not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUDATAEXC_SPV_E", "desc" => "EFPU Data Exception: LSP/EFPU APU operation" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUDATAEXC_VLEMI_E", "desc" => "EFPU Data Exception: VLE Mode Instruction" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUROUNDEXC_E", "desc" => "EFPU Round Exception not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUROUNDEXC_PIL_E", "desc" => "EFPU Round Exception PIL not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUROUNDEXC_PPR_E", "desc" => "EFPU Round Exception PPR not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUROUNDEXC_PTR_E", "desc" => "EFPU Round Exception PTR not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUROUNDEXC_FP_E", "desc" => "EFPU Round Exception FP not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUROUNDEXC_ST_E", "desc" => "EFPU Round Exception ST not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUROUNDEXC_BO_E", "desc" => "EFPU Round Exception BO not specified" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUROUNDEXC_SPV_E", "desc" => "EFPU Round Exception: LSP/EFPU APU operation" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_EFPUROUNDEXC_VLEMI_E", "desc" => "EFPU Round Exception: VLE Mode Instruction" , "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CPUx_EXC_TBD_E", "desc" => "TBD" , "loopcond" => "", "demvis" => "", "histbufvis" => ""}
                ]
                     );

    my @sbResetConf_a =  (
                {"id" => "RBA_RESET_POWERON_SIMU_E", "desc" => "PowerOn Reset Simu", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_HWRESET_SIMU_E", "desc" => "HW Reset Simu", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_RB_PROG_E", "desc"    => "Reprogramming Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CBPROG_E", "desc" => "Reprogramming CB Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_CBCPU_E", "desc" => "CB Cpu Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_RB_PROG_ILLEGAL_PATH_E", "desc" => "Illegal Path in RB Programming Reset", "loopcond" => "", "demvis" => "",    "histbufvis" => ""},
                {"id" => "RBA_RESET_TSW_EXIT_E", "desc" => "TSW Exit Reset", "loopcond" => "", "demvis" => "", "histbufvis" => ""},
                {"id" => "RBA_RESET_TSW_MAGICPATTERN_E", "desc" => "TSW Magic Pattern Reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_TRAP_IN_SB_E", "desc" => "Trap occured in SB", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_SWDESTRST_RAMVALID_E", "desc" => "Reset id which signalise a destructive reset with valid RAM content in case of FCCU failure", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_SWDESTRST_RAMINVALID_E", "desc" => "Reset id which signalise a destructive reset with invalid RAM content in case of FCCU_SOFT or FCCU_HARD reset", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_SWDESTRST_REQ_RAMVALID_E", "desc" => "Reset id which signalise the SB to trigger an additional destructive reset in case of FCCU NMI event", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_OBD_SVC11_RESET_E", "desc" => "This software reset is triggered by OBD/Service tester", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_DUMMY02_E", "desc" => "Dummy reset id for later usage, should not be used", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_DUMMY03_E", "desc" => "Dummy reset id for later usage, should not be used", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_DUMMY04_E", "desc" => "Dummy reset id for later usage, should not be used", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_DUMMY05_E", "desc" => "Dummy reset id for later usage, should not be used", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_DUMMY06_E", "desc" => "Dummy reset id for later usage, should not be used", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_DUMMY07_E", "desc" => "Dummy reset id for later usage, should not be used", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_DUMMY08_E", "desc" => "Dummy reset id for later usage, should not be used", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_DUMMY09_E", "desc" => "Dummy reset id for later usage, should not be used", "loopcond" => "", "demvis" => "", "histbufvis"     => ""},
                {"id" => "RBA_RESET_DUMMY10_E", "desc" => "Dummy reset id for later usage, should not be used", "loopcond" => "", "demvis" => "", "histbufvis"     => ""}
            );


# get the ECUC values for this module
    $ecucReset_ph = conf_process::Pop("rba_Reset");

    my $mcu_hr = conf_process::Pop("Mcu");
    $rba_Reset_CpuType = $mcu_hr->{'McuRbCpuInformation'}{'McuRbMachineType'}{'content'};

    $rba_Reset_CpuFam = $mcu_hr->{'McuRbCpuInformation'}{'McuRbMachineFam'}{'content'};

    if($rba_Reset_CpuFam eq "MCU_RB_IFX_UC1")
    {
        $rba_Reset_MachineType = "IFX";
    }
    else
    {
        $rba_Reset_MachineType = "JDP";
    }


    my $ecucConfig_ph   = $ecucReset_ph->{rba_Reset_Config};
    my $ecucComHW_ph    = $ecucReset_ph->{rba_Reset_Config}->{rba_Reset_ComHWConf};
    my $ecucComTrap_ph  = $ecucReset_ph->{rba_Reset_Config}->{rba_Reset_ComTrapConf};
    my $ecucComSB_ph    = $ecucReset_ph->{rba_Reset_Config}->{rba_Reset_ComSBConf};
    my @ecucConfData_pa = @{$ecucReset_ph->{rba_Reset_Config}->{rba_Reset_ConfData}};
    my @ecucLoopCond_pa = @{$ecucReset_ph->{rba_Reset_Config}->{rba_Reset_LoopCond}};



#print Dumper(\$ecucConfig_ph);
#print Dumper(\@{$ecucReset_ph->{rba_Reset_Config}->{rba_Reset_LoopCond}});

#**************************************************
# get ecuc values
# **************************************************
# callback function
# NULL should be default
    if( exists $ecucConfig_ph->{rba_Reset_Callback})
    {
        $callbackFct_s = $ecucConfig_ph->{rba_Reset_Callback}->{content};
        if(uc($callbackFct_s) eq "NULL")
        {
            $callbackFct_s = "NULL_PTR";
        }
    }
    else
    {
        $callbackFct_s = "NULL_PTR";
    }

# length of extended reset history buffer
    if( exists $ecucConfig_ph->{rba_Reset_LengthExtHistBuf})
    {
        $lengthExtHistBuf = $ecucConfig_ph->{rba_Reset_LengthExtHistBuf}->{content};
    }
    else
    {
        $lengthExtHistBuf = 10;
    }

# legacy support
    $legAdapt = 0;
    if( exists $ecucConfig_ph->{rba_Reset_LegAdaptUsed})
    {
        $legAdapt = conf_process::GetBoolean($ecucConfig_ph->{rba_Reset_LegAdaptUsed}->{content});
    }

# use legacy enum names (without RBA_RESET addon)
    $legNames = 0;
    if( exists $ecucConfig_ph->{rba_Reset_LegNamesUsed})
    {
        $legNames = conf_process::GetBoolean($ecucConfig_ph->{rba_Reset_LegNamesUsed}->{content});
    }

# use rba_Reset component in ASW or in SB/CB make environment
    $usedInASW = 1;
    if( exists $ecucConfig_ph->{rba_Reset_UsedInASW})
    {
        $usedInASW = conf_process::GetBoolean($ecucConfig_ph->{rba_Reset_UsedInASW}->{content});
    }

# common HW reset configuration
    if( exists $ecucConfig_ph->{rba_Reset_ComHWConf})
    {
        $comHWConf_h = $ecucConfig_ph->{rba_Reset_ComHWConf};
    }
    else
    {
        $comHWConf_h->{rba_Reset_LoopCond}->{content} = "RBA_RESET_DEFAULT_LOOPCOND";
        $comHWConf_h->{rba_Reset_DemVis}->{content} = "RBA_RESET_DEM_0";
        $comHWConf_h->{rba_Reset_HistBufVis}->{content} = "false";
    }


# common Trap configuration
    if( exists $ecucConfig_ph->{rba_Reset_ComTrapConf})
    {
        $comTrapConf_h = $ecucConfig_ph->{rba_Reset_ComTrapConf};
        $comTrapConf_h->{rba_Reset_HistBufVis}->{content} = $comTrapConf_h->{rba_Reset_HistBufVis}->{content};
    }
    else
    {
        $comTrapConf_h->{rba_Reset_LoopCond}->{content} = "RBA_RESET_DEFAULT_LOOPCOND";
        $comTrapConf_h->{rba_Reset_DemVis}->{content} = "RBA_RESET_DEM_0";
        $comTrapConf_h->{rba_Reset_HistBufVis}->{content} = "false";
    }

# common SB reset configuration
    if( exists $ecucConfig_ph->{rba_Reset_ComSBConf})
    {
        $comSBConf_h = $ecucConfig_ph->{rba_Reset_ComSBConf};
    }
    else
    {
        $comSBConf_h->{rba_Reset_LoopCond}->{content} = "RBA_RESET_DEFAULT_LOOPCOND";
        $comSBConf_h->{rba_Reset_DemVis}->{content} = "RBA_RESET_DEM_0";
        $comSBConf_h->{rba_Reset_HistBufVis}->{content} = "false";
    }

# reset confdata
    if( exists $ecucConfig_ph->{rba_Reset_ConfData})
    {
        @confData_a = @{$ecucConfig_ph->{rba_Reset_ConfData}};
    }


# loop condition
    if( exists $ecucConfig_ph->{rba_Reset_LoopCond})
    {
        @loopCond_a = @{$ecucConfig_ph->{rba_Reset_LoopCond}};
        push @loopCond_a, {
            (
                rba_Reset_LoopCond__KEY     => {content => "RBA_RESET_SOFTRST_NOLOOP"},
                rba_Reset_LoopCond_TimeRst  => {content => 0},
                rba_Reset_LoopCond_NumRst   => {content => 4},
            )
        }
    }
    # store different loop conditions in a special array
    $i = 0;
    foreach my $value (@loopCond_a)
    {
        $loopCondIds_a[$i++] = $value->{rba_Reset_LoopCond__KEY}->{content};
    }


# reconfiguration
    if( exists $ecucConfig_ph->{rba_Reset_Reconfig})
    {
        @reconfig_a = @{$ecucConfig_ph->{rba_Reset_Reconfig}};
        foreach my $tmp (@reconfig_a)
        {
            push(@reconfids_a, $tmp->{rba_Reset_Reconfig__KEY}->{content});
        }
    }

# order configuration
    if( exists $ecucConfig_ph->{rba_Reset_Order_Id})
    {
        @orderConfig_a = @{$ecucConfig_ph->{rba_Reset_Order_Id}};
    }

# group order configuration
    if( exists $ecucConfig_ph->{rba_Reset_GrpOrder_Id})
    {
        @grpOrderConfig_a = @{$ecucConfig_ph->{rba_Reset_GrpOrder_Id}};
    }



# **************************************************
# evaluate ecuc values
# main plausibility checks will be done by BCT
# **************************************************
# callback function
# only one callback function should be configured -> test should be done in BCT

# loop condition
# maximum number of configured loop condtion -> 32
# maximum number of resets    -> 8
# maximum time     -> 0x2625A00


# **************************************************
# enhanced evaluation of ecuc values
# **************************************************
# loop condition

# push common HW reset configuration to HW resets
    foreach my $element (@{$hwResetConf_h{$rba_Reset_MachineType}})
    {
        $element->{loopcond} = $comHWConf_h->{rba_Reset_LoopCond}->{content};
        $element->{demvis} = $comHWConf_h->{rba_Reset_DemVis}->{content};
        $element->{histbufvis} = $comHWConf_h->{rba_Reset_HistBufVis}->{content};
    }

# push common trap configuration to traps
    foreach my $element (@{$trapConf_h{$rba_Reset_MachineType}})
    {
        $element->{loopcond} = $comTrapConf_h->{rba_Reset_LoopCond}->{content};
        $element->{demvis} = $comTrapConf_h->{rba_Reset_DemVis}->{content};
        $element->{histbufvis} = $comTrapConf_h->{rba_Reset_HistBufVis}->{content};
    }


# push common SB configuration SB resets
    foreach my $element ( @sbResetConf_a)
    {
        $element->{loopcond} = $comSBConf_h->{rba_Reset_LoopCond}->{content};
        $element->{demvis} = $comSBConf_h->{rba_Reset_DemVis}->{content};
        $element->{histbufvis} = $comSBConf_h->{rba_Reset_HistBufVis}->{content};
    }

# evaluate confdata
    push @confData_a, {
        (
            rba_Reset_LoopCond         => {content => "RBA_RESET_DEFAULT_LOOPCOND"},
            rba_Reset_DemVis           => {content => "RBA_RESET_DEM_1"},
            rba_Reset_HistBufVis       => {content => "true"},
            rba_Reset_GrpId            => {content => "RBA_RESET_GRP_BSW_DEFAULT_E"},
            rba_Reset_Desc             => {content => "default reset id of reset trigger"},
            rba_Reset_ConfData__KEY    => {content => "RBA_RESET_BSW_DEFAULT_E"}
        )
    };
    push @confData_a, {
        (
            rba_Reset_LoopCond         => {content => "RBA_RESET_DEFAULT_LOOPCOND"},
            rba_Reset_DemVis           => {content => "RBA_RESET_DEM_1"},
            rba_Reset_HistBufVis       => {content => "true"},
            rba_Reset_GrpId            => {content => "RBA_RESET_GRP_BSW_DEFAULT_E"},
            rba_Reset_Desc             => {content => "Reset id created from rba_Reset comp. Used in case of infoblock handling fault."},
            rba_Reset_ConfData__KEY    => {content => "RBA_RESET_INFOBLK_FAULT"}
        )
    };


# DO CHECKS

# check reset group configurations
# evaluate reset group ids
    #Create Array with configured reset groups
    my $grpMultipleConf;
    foreach my $element (@confData_a)
    {   # reset groups
        $grpMultipleConf = 0;
        foreach my $element2 (@resetgrpids_a)
        {
            if($element2 eq $element->{rba_Reset_GrpId}->{content})
            {
                $grpMultipleConf = 1;
                last;
            }
        }
        if($grpMultipleConf == 0)
        {
            foreach my $tmp (@groupIds_a)
            {
                if(${$tmp}[0] eq $element->{rba_Reset_GrpId}->{content})
                {
                    $grpMultipleConf = 1;
                    last;
                }
            }
            if($grpMultipleConf == 0)
            {   # element not yet configured -> add to array
                push(@resetgrpids_a, $element->{rba_Reset_GrpId}->{content});
            }
        }
    }
    # alphabetical sort of reset group ids based on reset group id
    @resetgrpids_a = sort {$a cmp $b} @resetgrpids_a;


# check SW reset configuration
# split confdata to confdatasoftrst and confdatarst (ASW resets and softresets of ASW shold be handled in different arrays)
# create new array for softresets, check and replace softreset configuration
    $i=0;
    foreach my $element (@confData_a)
    {
        if(exists $element->{rba_Reset_SoftReset})
        {
             if(conf_process::GetBoolean($element->{rba_Reset_SoftReset}->{content}) == 1)
             {
                $softresetConfigured++;
                $element->{rba_Reset_LoopCond}->{content} = "RBA_RESET_SOFTRST_NOLOOP";
                push(@confDataSoftRst_a, $element);
             }
             else
             {
                 push(@confDataRst_a, $element);
             }
        }
        else
        {
            $element->{rba_Reset_SoftReset}->{content} = "false";
            push(@confDataRst_a, $element);
        }
        $i++;
    }

    # alphabetical sort of asw reset configurations based on reset id
    @confDataRst_a = sort {$a->{rba_Reset_ConfData__KEY}{content} cmp $b->{rba_Reset_ConfData__KEY}{content} } @confDataRst_a;
    # alphabetical sort of asw softreset configurations based on reset id
    @confDataSoftRst_a = sort {$a->{rba_Reset_ConfData__KEY}{content} cmp $b->{rba_Reset_ConfData__KEY}{content} } @confDataSoftRst_a;


# check order configurations
    # check SWReset order and reorder the confdata hash for asw resets
    if(@orderConfig_a > 0)
    {
        # check if elements of order list are also configured in reset confdata hash
        if(($result = &rba_Reset_TestOrderListInConfHash(\@orderConfig_a,
                                                       \@confData_a,
                                                       "rba_Reset_Order_Id__KEY",
                                                       "rba_Reset_ConfData__KEY")) != 0xFF)
        {
            conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset order configuration: $orderConfig_a[$result]->{rba_Reset_Order_Id__KEY}->{content} is not part of reset configuration ****");
        }
    }

    # check if values of order configurations are in a valid range
    rba_Reset_TestOrderNumberRange(\@orderConfig_a, \@confDataRst_a, \@confDataSoftRst_a, \"rba_Reset_Order_Value");

    # check for multiple value configuration
    if(&rba_Reset_TestForMultipleConf(\@orderConfig_a,
                                      \"rba_Reset_Order_Value",
                                      \$index1,
                                      \$index2) > 0)
    {
        conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset order configuration: values for reset ids $orderConfig_a[$index1]->{rba_Reset_Order_Id__KEY}->{content} and".
                                        " $orderConfig_a[$index2]->{rba_Reset_Order_Id__KEY}->{content} are identical ****");
    }

    # check for multiple id configuration
    if(&rba_Reset_TestForMultipleConf(\@orderConfig_a,
                                      \"rba_Reset_Order_Id__KEY",
                                      \$index1,
                                      \$index2) > 0)
    {
        conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset order configuration: ids for reset ids $orderConfig_a[$index1]->{rba_Reset_Order_Id__KEY}->{content} and".
                                      " $orderConfig_a[$index2]->{rba_Reset_Order_Id__KEY}->{content} are identical ****");
    }



    #Set configured order number for asw resets
    rba_Reset_SetOrderNumber(\@confDataRst_a, \@orderConfig_a, 0x3000);

    #Set configured order number for asw softresets
    rba_Reset_SetOrderNumber(\@confDataSoftRst_a, \@orderConfig_a, 0x4000);


# check group order configurations
    # check reset group order and reorder the hash
    if(@grpOrderConfig_a > 0)
    {
        # check if elements of order list are also configured in reset confdata hash
        if(($result = &rba_Reset_TestOrderListInConfHash(\@grpOrderConfig_a,
                                                       \@confData_a,
                                                       "rba_Reset_GrpOrder_Id__KEY",
                                                       "rba_Reset_GrpId")) != 0xFF)
        {
            conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset group order configuration: $grpOrderConfig_a[$result]->{rba_Reset_GrpOrder_Id__KEY}->{content} is not part of reset configuration ****");
        }
    }

    # check for multiple value configuration
    if(&rba_Reset_TestForMultipleConf(\@grpOrderConfig_a,
                                      \"rba_Reset_GrpOrder_Value",
                                      \$index1,
                                      \$index2) > 0)
    {
        conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset group order configuration: values for reset ids $grpOrderConfig_a[$index1]->{rba_Reset_GrpOrder_Id__KEY}->{content} and".
                                     " $grpOrderConfig_a[$index2]->{rba_Reset_GrpOrder_Id__KEY}->{content} are identical ****");
    }

    # check for multiple id configuration
    if(&rba_Reset_TestForMultipleConf(\@grpOrderConfig_a,
                                      \"rba_Reset_GrpOrder_Id__KEY",
                                      \$index1,
                                      \$index2) > 0)
    {
        conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset group order configuration: ids for reset ids $grpOrderConfig_a[$index1]->{rba_Reset_GrpOrder_Id__KEY}->{content} and".
                                      " $grpOrderConfig_a[$index2]->{rba_Reset_GrpOrder_Id__KEY}->{content} are identical ****");
    }

    # check if reset group id value is less than 0x0B
    if(($result = &rba_Reset_TestMinOrderNumber(\@grpOrderConfig_a,
                                                \"rba_Reset_GrpOrder_Value",
                                                0x0B)) != 0xFF)
    {
        conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset group order configuration: value for reset id $grpOrderConfig_a[$result]->{rba_Reset_GrpOrder_Id__KEY}->{content} is less than 0x0B ****");
    }
    # check if group reset id value is greater than the configured number of group ids
    if(($result = &rba_Reset_TestMaxGrpOrderNumber(\@groupIds_a,
                                                   \@resetgrpids_a,
                                                   \@grpOrderConfig_a,
                                                   \"rba_Reset_GrpOrder_Value",
                                                   0x00)) != 0xFF)
    {
        my $maxNumber;
        $maxNumber = @resetgrpids_a + @groupIds_a - 1;
        conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset group order configuration: value for reset id $grpOrderConfig_a[$result]->{rba_Reset_GrpOrder_Id__KEY}->{content} is greater than max number of configured group ids. Current max number: $maxNumber ****");
    }


    # sort hash
    rba_Reset_SortResetGrpIds(\@confDataRst_a, \@grpOrderConfig_a, \@resetgrpids_a);


#check reconfiguration
    #check all reconfigured values
    #reconfigured DEM entry
    foreach my $tmp (@reconfig_a)
    {
        $configOK = 0;
        if(defined $tmp->{rba_Reset_DemVis}->{content})
        {
            foreach my $tmp1 (@demEntry_a)
            {
                if($tmp->{rba_Reset_DemVis}->{content} eq ${$tmp1}[0])
                {
                    $configOK = 1;
                }
            }
            if($configOK == 0)
            {
                conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset configured classsification (DEM) does not exists. \n reset id: $tmp->{rba_Reset_Reconfig__KEY}->{content} \n reset dem class: $tmp->{rba_Reset_DemVis}->{content}****");
            }
        }
    }
    #reconfigured loopcond
    foreach my $tmp (@reconfig_a)
    {
        $configOK = 0;
        if(defined $tmp->{rba_Reset_LoopCond}->{content})
        {
            for($i=0; $i<@loopCondIds_a; $i++)
            {
                if($tmp->{rba_Reset_LoopCond}->{content} eq $loopCondIds_a[$i])
                {
                    $configOK = 1;
                }
            }
            if($configOK == 0)
            {
                conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset configured loopcond does not exists. \n reset id: $tmp->{rba_Reset_Reconfig__KEY}->{content} \n reset loopcond: $tmp->{rba_Reset_LoopCond}->{content}****");
            }
        }
    }
    #reconfigured visibility in reset history buffer
    foreach my $tmp (@reconfig_a)
    {
        $configOK = 0;
        if(defined $tmp->{rba_Reset_HistBufVis}->{content})
        {
            if((conf_process::GetBoolean($tmp->{rba_Reset_HistBufVis}->{content}) == 1)||(conf_process::GetBoolean($tmp->{rba_Reset_HistBufVis}->{content}) == 0))
            {
                $configOK = 1;
            }
            if($configOK == 0)
            {
                conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset configured visibility in reset history buffer does not exists. \n reset id: $tmp->{rba_Reset_Reconfig__KEY}->{content} \n reset history buffer visibility: $tmp->{rba_Reset_HistBufVis}->{content}****");
            }
        }
    }
    #overwrite existing configuration with reconfigured values
    foreach my $tmp ( @reconfig_a)
    {
        $configOK = 0;
        foreach my $tmp1 (@confData_a) #check for ASW SoftResets and SoftwareResets
        {
            if( ($tmp->{rba_Reset_Reconfig__KEY}->{content} eq $tmp1->{rba_Reset_ConfData__KEY}->{content}) ||
                ($tmp->{rba_Reset_Reconfig__KEY}->{content} eq $tmp1->{rba_Reset_ConfData__KEY}->{content}."_RECONFIG") )
            {
                $configOK = 1;
                #overwrite DEM classification
                if(defined $tmp->{rba_Reset_DemVis}->{content})
                {
                    $tmp1->{rba_Reset_DemVis}->{content} = $tmp->{rba_Reset_DemVis}->{content};
                }
                #overwrite loopcond
                if(defined $tmp->{rba_Reset_LoopCond}->{content})
                {
                    $tmp1->{rba_Reset_LoopCond}->{content} = $tmp->{rba_Reset_LoopCond}->{content};
                }
                #overwrite visibility in reset history buffer
                if(defined $tmp->{rba_Reset_HistBufVis}->{content})
                {
                    if(conf_process::GetBoolean($tmp->{rba_Reset_HistBufVis}->{content}) == 1)
                    {
                       $tmp1->{rba_Reset_HistBufVis}->{content} = "true";
                    }
                    else
                    {
                       $tmp1->{rba_Reset_HistBufVis}->{content} = "false";
                    }

                }
            }
        }
        if($configOK == 0)
        {   #reconfigured reset id is not part of configured ASW SoftwareResets and ASW SoftResets
            foreach my $tmp1 (@{$hwResetConf_h{$rba_Reset_MachineType}}) #check for HW-Resets
            {
                if( ($tmp->{rba_Reset_Reconfig__KEY}->{content} eq $tmp1->{id}) ||
                    ($tmp->{rba_Reset_Reconfig__KEY}->{content} eq $tmp1->{id}."_RECONFIG") )
                {
                    $configOK = 1;
                    #overwrite DEM classification
                    if(defined $tmp->{rba_Reset_DemVis}->{content})
                    {
                        $tmp1->{demvis} = $tmp->{rba_Reset_DemVis}->{content};
                    }
                    #overwrite loopcond
                    if(defined $tmp->{rba_Reset_LoopCond}->{content})
                    {
                        $tmp1->{loopcond} = $tmp->{rba_Reset_LoopCond}->{content};
                    }
                    #overwrite visibility in reset history buffer
                    if(defined $tmp->{rba_Reset_HistBufVis}->{content})
                    {
                        if(conf_process::GetBoolean($tmp->{rba_Reset_HistBufVis}->{content}) == 1)
                        {
                           $tmp1->{histbufvis} = "true";
                        }
                        else
                        {
                           $tmp1->{histbufvis} = "false";
                        }
                    }
                }
            }
            if($configOK == 0)
            {   #reconfigured reset id is not part of ASW SoftReset, ASW SoftwareReset, HW resets
                foreach my $tmp1 (@sbResetConf_a) #check for SB-Resets
                {
                    if( ($tmp->{rba_Reset_Reconfig__KEY}->{content} eq $tmp1->{id}) ||
                        ($tmp->{rba_Reset_Reconfig__KEY}->{content} eq $tmp1->{id}."_RECONFIG") )
                    {
                        $configOK = 1;
                        #overwrite DEM classification
                        if(defined $tmp->{rba_Reset_DemVis}->{content})
                        {
                            $tmp1->{demvis} = $tmp->{rba_Reset_DemVis}->{content};
                        }
                        #overwrite loopcond
                        if(defined $tmp->{rba_Reset_LoopCond}->{content})
                        {
                            $tmp1->{loopcond} = $tmp->{rba_Reset_LoopCond}->{content};
                        }
                        #overwrite visibility in reset history buffer
                        if(defined $tmp->{rba_Reset_HistBufVis}->{content})
                        {
                            if(conf_process::GetBoolean($tmp->{rba_Reset_HistBufVis}->{content}) == 1)
                            {
                               $tmp1->{histbufvis} = "true";
                            }
                            else
                            {
                               $tmp1->{histbufvis} = "false";
                            }
                        }
                    }
                }
                if($configOK == 0)
                {
                    $comTrapConfReconfigured = 0;
                    if($tmp->{rba_Reset_Reconfig__KEY}->{content} eq "RBA_RESET_COMMONTRAPCONF_E") #check for trap
                    {
                        $configOK = 1;
                        $comTrapConfReconfigured = 1;
                        foreach my $element (@{$trapConf_h{$rba_Reset_MachineType}})
                        {   #overwrite all trap configurations with reconfiguration
                            $element->{loopcond} = $tmp->{rba_Reset_LoopCond}->{content};
                            $element->{demvis} = $tmp->{rba_Reset_DemVis}->{content};
                            $element->{histbufvis} = $tmp->{rba_Reset_HistBufVis}->{content};
                        }
                    }
                    if($configOK == 0)
                    {
                        if(defined $tmp->{rba_Reset_Disable_IdValidation}->{content})
                        {   #validation tag exists
                            if(conf_process::GetBoolean($tmp->{rba_Reset_Disable_IdValidation}->{content}) == 0)
                            {   #id validation is disbled -> take id in special array for rba_Reset_Report.txt
                                push(@reconfNotExistResetId_a, $tmp->{rba_Reset_Reconfig__KEY}->{content});
                            }
                            else
                            {   #id validation is enabled -> break BCT
                                conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset reconfigured reset id does not exists. \n reset id: $tmp->{rba_Reset_Reconfig__KEY}->{content}****");
                            }
                        }
                        else
                        {   #validation tag does not exists -> break BCT
                            conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset reconfigured reset id does not exists. \n reset id: $tmp->{rba_Reset_Reconfig__KEY}->{content}****");
                        }
                    }
                }
            }
        }
    }

# check length of extended reset history buffer
    if(($lengthExtHistBuf == 0)||($lengthExtHistBuf > 50))
    {
        conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset configured value for length of extended reset history buffer is out of range: $lengthExtHistBuf\n valid range : 0 < x <= 50 id****");
    }

# check default loopcondition
    # check for default loopcondition (RBA_RESET_DEFAULT_LOOPCOND)
    $configOK = 0;
    foreach my $tmp1 (@loopCond_a)
    {
        if($tmp1->{rba_Reset_LoopCond__KEY}->{content} eq "RBA_RESET_DEFAULT_LOOPCOND")
        {
            $configOK = 1;
            last;
        }
    }
    if($configOK == 0)
    {
        conf_process::Exit(WhoAmI() .
                          ":\n# ***ERROR*** No loopcondition with ID: RBA_RESET_DEFAULT_LOOPCOND configured");
    }

    # check for range of number of configured resets
    # check for max time of configured reset timeout
    foreach my $tmp (@loopCond_a)
    {
        if( ($tmp->{rba_Reset_LoopCond_NumRst}->{content} == 0) ||
            ($tmp->{rba_Reset_LoopCond_NumRst}->{content} > 8)  ||
            (($tmp->{rba_Reset_LoopCond_NumRst}->{content} == 1) && ($tmp->{rba_Reset_LoopCond_TimeRst}->{content} != 0)) )
        {
            conf_process::Exit(WhoAmI() . ":\n# ***ERROR*** Valid range for number of resets: 2-8\n" .
                "LoopCond: " . $tmp->{rba_Reset_LoopCond__KEY}->{content} . "\nreset number value: " .
                $tmp->{rba_Reset_LoopCond_NumRst}->{content});
        }
        else
        {
            if($tmp->{rba_Reset_LoopCond_TimeRst}->{content} > 0x2625A00)
            {
                conf_process::Exit(WhoAmI() . ":\n# ***ERROR*** Maximum timeout is 40s\n" .
                    "LoopCond: " . $tmp->{rba_Reset_LoopCond__KEY}->{content} . "\nreset timeout value: " .
                    $tmp->{rba_Reset_LoopCond_TimeRst}->{content});
            }
        }
    }

    # alphabetical sort of loopcondition
    @loopCond_a = sort {$a->{rba_Reset_LoopCond__KEY}{content} cmp $b->{rba_Reset_LoopCond__KEY}{content} } @loopCond_a;

    # sort loopcondition as per order given (currently only default loopcondition is set to a fix position)
    rba_Reset_SortHashLoopCond(\@loopCond_a, \@arResetLoopCondOrder);



# **************************************************
# push NvM blocks (only in case of ASW make)
# **************************************************
# BE CAREFUL! for Ifx length of enumerators are calculated by compiler due to that 16bit values are used for reset id
#             for Jdp length of enumerators are fixed to 32bit
    if($usedInASW == 1)
    {
        if($rba_Reset_MachineType eq "IFX")
        {
            conf_process::Push("rba_Reset",["NvM"],
            {   NvM__KEY   => {content => "NvM"},
                NvMBlockDescriptor   => [( {NvMBlockDescriptor__KEY   => {content => "rba_Reset_HistBuf_Blk"},
                                            NvMBlockCrcType           => {content => "NVM_CRC16"   },
                                            NvMNvramDeviceId          => {content => "0"           },
                                            NvMBlockJobPriority       => {content => "1"           },
                                            NvMBlockManagementType    => {content => "NVM_BLOCK_NATIVE"},
                                            NvMBlockUseCrc            => {content => "true"        },
                                            NvMBlockUseSyncMechanism  => {content => "false"       },
                                            NvMBlockWriteProt         => {content => "false"       },
                                            NvMCalcRamBlockCrc        => {content => "false"       },
                                            NvMMaxNumOfReadRetries    => {content => "0"           },
                                            NvMMaxNumOfWriteRetries   => {content => "0"           },
                                            NvMNvBlockLength          => {content => "16"          }, # for Jdp 32 for Ifx 16
                                            NvMNvBlockNum             => {content => "1"           },
                                            NvMRbGenRteServicePort    => {content => "false"       },
                                            NvMResistantToChangedSw   => {content => "false"       },
                                            NvMRomBlockNum            => {content => "0"           },
                                            NvMSelectBlockForReadAll  => {content => "false"       },
                                            NvMSelectBlockForWriteAll => {content => "false"       },
                                            NvMStaticBlockIDCheck     => {content => "false"       },
                                            NvMWriteBlockOnce         => {content => "false"       },
                                            NvMWriteVerification      => {content => "false"       },
                                            NvMWriteVerificationDataSize  => {content => "0"       },
                                           }
                                         )]
            },
            "/AUTOSAR_NvM/EcucModuleDefs"
            );
        }
        else
        {
            conf_process::Push("rba_Reset",["NvM"],
            {   NvM__KEY   => {content => "NvM"},
                NvMBlockDescriptor   => [( {NvMBlockDescriptor__KEY   => {content => "rba_Reset_HistBuf_Blk"},
                                            NvMBlockCrcType           => {content => "NVM_CRC16"   },
                                            NvMNvramDeviceId          => {content => "0"           },
                                            NvMBlockJobPriority       => {content => "1"           },
                                            NvMBlockManagementType    => {content => "NVM_BLOCK_NATIVE"},
                                            NvMBlockUseCrc            => {content => "true"        },
                                            NvMBlockUseSyncMechanism  => {content => "false"       },
                                            NvMBlockWriteProt         => {content => "false"       },
                                            NvMCalcRamBlockCrc        => {content => "false"       },
                                            NvMMaxNumOfReadRetries    => {content => "0"           },
                                            NvMMaxNumOfWriteRetries   => {content => "0"           },
                                            NvMNvBlockLength          => {content => "32"          }, # for Jdp 32 for Ifx 16
                                            NvMNvBlockNum             => {content => "1"           },
                                            NvMRbGenRteServicePort    => {content => "false"       },
                                            NvMResistantToChangedSw   => {content => "false"       },
                                            NvMRomBlockNum            => {content => "0"           },
                                            NvMSelectBlockForReadAll  => {content => "false"       },
                                            NvMSelectBlockForWriteAll => {content => "false"       },
                                            NvMStaticBlockIDCheck     => {content => "false"       },
                                            NvMWriteBlockOnce         => {content => "false"       },
                                            NvMWriteVerification      => {content => "false"       },
                                            NvMWriteVerificationDataSize  => {content => "0"       },
                                           }
                                         )]
            },
            "/AUTOSAR_NvM/EcucModuleDefs"
            );
        }
    # extended reset history buffer
        if($rba_Reset_MachineType eq "IFX")
        {
            $nvmBlkSize = $lengthExtHistBuf * 8;
            conf_process::Push("rba_Reset",["NvM"],
            {   NvM__KEY   => {content => "NvM"},
                NvMBlockDescriptor   => [( {NvMBlockDescriptor__KEY   => {content => "rba_Reset_ExtHistBuf_Blk"},
                                            NvMBlockCrcType           => {content => "NVM_CRC16"   },
                                            NvMNvramDeviceId          => {content => "0"           },
                                            NvMBlockJobPriority       => {content => "1"           },
                                            NvMBlockManagementType    => {content => "NVM_BLOCK_NATIVE"},
                                            NvMBlockUseCrc            => {content => "true"        },
                                            NvMBlockUseSyncMechanism  => {content => "false"       },
                                            NvMBlockWriteProt         => {content => "false"       },
                                            NvMCalcRamBlockCrc        => {content => "false"       },
                                            NvMMaxNumOfReadRetries    => {content => "0"           },
                                            NvMMaxNumOfWriteRetries   => {content => "0"           },
                                            NvMNvBlockLength          => {content => "$nvmBlkSize" }, # Ifx: 80 due to 16bit enum
                                            NvMNvBlockNum             => {content => "1"           },
                                            NvMRbGenRteServicePort    => {content => "false"       },
                                            NvMResistantToChangedSw   => {content => "false"       },
                                            NvMRomBlockNum            => {content => "0"           },
                                            NvMSelectBlockForReadAll  => {content => "false"       },
                                            NvMSelectBlockForWriteAll => {content => "false"       },
                                            NvMStaticBlockIDCheck     => {content => "false"       },
                                            NvMWriteBlockOnce         => {content => "false"       },
                                            NvMWriteVerification      => {content => "false"       },
                                            NvMWriteVerificationDataSize  => {content => "0"       },
                                           }
                                         )]
            },
            "/AUTOSAR_NvM/EcucModuleDefs"
            );
        }
        else
        {
            $nvmBlkSize = $lengthExtHistBuf * 12;
            conf_process::Push("rba_Reset",["NvM"],
            {   NvM__KEY   => {content => "NvM"},
                NvMBlockDescriptor   => [( {NvMBlockDescriptor__KEY   => {content => "rba_Reset_ExtHistBuf_Blk"},
                                            NvMBlockCrcType           => {content => "NVM_CRC16"   },
                                            NvMNvramDeviceId          => {content => "0"           },
                                            NvMBlockJobPriority       => {content => "1"           },
                                            NvMBlockManagementType    => {content => "NVM_BLOCK_NATIVE"},
                                            NvMBlockUseCrc            => {content => "true"        },
                                            NvMBlockUseSyncMechanism  => {content => "false"       },
                                            NvMBlockWriteProt         => {content => "false"       },
                                            NvMCalcRamBlockCrc        => {content => "false"       },
                                            NvMMaxNumOfReadRetries    => {content => "0"           },
                                            NvMMaxNumOfWriteRetries   => {content => "0"           },
                                            NvMNvBlockLength          => {content => "$nvmBlkSize" }, # Jdp: 12 due to 32bit enum and 32bit cntr (element within structure-> alignment)
                                            NvMNvBlockNum             => {content => "1"           },
                                            NvMRbGenRteServicePort    => {content => "false"       },
                                            NvMResistantToChangedSw   => {content => "false"       },
                                            NvMRomBlockNum            => {content => "0"           },
                                            NvMSelectBlockForReadAll  => {content => "false"       },
                                            NvMSelectBlockForWriteAll => {content => "false"       },
                                            NvMStaticBlockIDCheck     => {content => "false"       },
                                            NvMWriteBlockOnce         => {content => "false"       },
                                            NvMWriteVerification      => {content => "false"       },
                                            NvMWriteVerificationDataSize  => {content => "0"       },
                                           }
                                         )]
            },
            "/AUTOSAR_NvM/EcucModuleDefs"
            );
        }
    }


# **************************************************
# create the c- and h- sources
# **************************************************

# generate h-file content
    $hFileContent_s = "\n";
    $hFileContent_s .= "\n\n/* defines and enums */";
#define for legacy support
    if($legAdapt == 1)
    {
        $hFileContent_s .= "\n\n/* define for legacy support */";
        $hFileContent_s .= "\n#define RBA_RESET_LEGADAPTUSED";
    }

#define for SB/CB or ASW make environment
    if($usedInASW == 1)
    {
        $hFileContent_s .= "\n\n/* define for using rba_Reset component in ASW environment or SB/CB environment */";
        $hFileContent_s .= "\n#define RBA_RESET_USED_IN_ASW_MAKE TRUE";
    }
    else
    {
        $hFileContent_s .= "\n\n/* define for using rba_Reset component in ASW environment or SB/CB environment */";
        $hFileContent_s .= "\n#define RBA_RESET_USED_IN_ASW_MAKE FALSE";
    }

# defines for reset id offsets
    $hFileContent_s .= "\n\n/* defines for reset id offsets */";
    foreach $tmpVar1_s (@resetIdOffset_a)
    {
        $hFileContent_s .= sprintf("\n#define %s 0x%04X", ${$tmpVar1_s}[0], ${$tmpVar1_s}[1]);
    }
# defines for trap class offsets
    $hFileContent_s .= "\n\n/* defines for trap class number offsets */";
    foreach my $element (@{$trapClassNumberOffset_h{$rba_Reset_MachineType}})
    {
        $hFileContent_s .= sprintf("\n#define %s 0x%04X", $element->{offset}, $element->{value});
    }

# defines for DEM
    $hFileContent_s .= "\n\n/* defines for DEM handling */";
    $hFileContent_s .= "\n#define RBA_RESET_DEM_MAX   0x03uL";
    $hFileContent_s .= "\n#define RBA_RESET_DEM_MSK   0x60uL";

# defines for reset history buffer
    $hFileContent_s .= "\n\n/* defines for history buffer */";
    $hFileContent_s .= "\n/* history buffer size */";
    $hFileContent_s .= "\n#define RBA_RESET_HISTBUF_SIZE 0x08";
    $hFileContent_s .= "\n/* extended history buffer size */";
    $hFileContent_s .= "\n#define RBA_RESET_EXTHISTBUF_SIZE $lengthExtHistBuf";
    $hFileContent_s .= "\n/* mask for visibility in resethistorybuffer */";
    $hFileContent_s .= "\n#define RBA_RESET_HISTBUFVIS_MSK 0x80";
    $hFileContent_s .= "\n/* Bitmask for visibility in ResetHistoryBuffer */";
    $hFileContent_s .= "\n#define RBA_RESET_HISTBUF_VISIBLE 0x01";

# enums for dem
    $hFileContent_s .= "\n\n/* enum dem events */\n";
    $hFileContent_s .= "typedef enum\n{";
    # enum for dem classes
    foreach $tmpVar1_s (@demEntry_a)
    {
        $hFileContent_s .= sprintf("\n    %s,", ${$tmpVar1_s}[0]);
    }
    $hFileContent_s =~ s/,$/ /g;  #delete last ,
    $hFileContent_s .= "\n}rba_Reset_DemEvent_ten;\n\n";

# enum for group ids
    $hFileContent_s .= "\n\n/* enum reset group ids */\n";
    $hFileContent_s .= "typedef enum\n{\n";
    # enum for fix reset group ids
    $hFileContent_s .= "/* enum for fix reset group ids */\n";
    foreach my $element (@groupIds_a)
    {
        $hFileContent_s .= sprintf("    %s,    /* %s */\n", ${$element}[0], ${$element}[1]);
    }
    # enum for ASW reset group ids
    $hFileContent_s .= "/* enum for ASW reset group ids */\n";

    foreach my $tmp (@resetgrpids_a)
    {
        if($legNames == 0)
        {
            if(!($tmp =~ /^RBA_RESET_/))
            {
                $tmp = "RBA_RESET_".$tmp;
            }
        }
        $hFileContent_s .= sprintf("    %s,\n", $tmp);
    }
    $hFileContent_s .= "    RBA_RESET_GRP_NUMASW_E\n";
    $hFileContent_s .= "}rba_Reset_Grp_ten;\n\n";


# enum for Reset ID's
    $hFileContent_s .= "\n\n/* enum for Reset Ids */\n";
    $hFileContent_s .= "typedef enum\n{\n";
    # enum for HWR-Reset ID's
    $hFileContent_s .= "/* enum for HWResets */\n";

    $i = 0;
    foreach my $element (@{$hwResetConf_h{$rba_Reset_MachineType}})
    {
        if($i == 0)
        {
            $hFileContent_s .= sprintf("    %s = RBA_RESET_HWRIDOFFSET,    /* %s */\n", $element->{id}, $element->{desc});
        }
        else
        {
            $hFileContent_s .= sprintf("    %s = RBA_RESET_HWRIDOFFSET + %d,    /* %s */\n", $element->{id}, $i, $element->{desc});
        }
        $i++;
    }

    # enum for Traps CPUx
    $hFileContent_s .= "/* enum for CPU0 traps */\n";
    $i = 0;
    foreach my $element (@{$trapConf_h{$rba_Reset_MachineType}})
    {
        if($i == 0)
        {
            $hFileContent_s .= sprintf("    %s = RBA_RESET_CPU0_TRAPIDOFFSET,    /* %s */\n", $element->{id}, $element->{desc});
        }
        else
        {
            $hFileContent_s .= sprintf("    %s = RBA_RESET_CPU0_TRAPIDOFFSET + %d,    /* %s */\n", $element->{id}, $i, $element->{desc});
        }
        $i++;
    }
    $hFileContent_s =~ s/CPUx/CPU0/g;

    $hFileContent_s .= "/* enum for CPU1 traps */\n";
    $i = 0;
    foreach my $element (@{$trapConf_h{$rba_Reset_MachineType}})
    {
        if($i == 0)
        {
            $hFileContent_s .= sprintf("    %s = RBA_RESET_CPU1_TRAPIDOFFSET,    /* %s */\n", $element->{id}, $element->{desc});
        }
        else
        {
            $hFileContent_s .= sprintf("    %s = RBA_RESET_CPU1_TRAPIDOFFSET + %d,    /* %s */\n", $element->{id}, $i, $element->{desc});
        }
        $i++;
    }
    $hFileContent_s =~ s/CPUx/CPU1/g;

    $hFileContent_s .= "/* enum for CPU2 traps */\n";
    $i = 0;
    foreach my $element (@{$trapConf_h{$rba_Reset_MachineType}})
    {
        if($i == 0)
        {
            $hFileContent_s .= sprintf("    %s = RBA_RESET_CPU2_TRAPIDOFFSET,    /* %s */\n", $element->{id}, $element->{desc});
        }
        else
        {
            $hFileContent_s .= sprintf("    %s = RBA_RESET_CPU2_TRAPIDOFFSET + %d,    /* %s */\n", $element->{id}, $i, $element->{desc});
        }
        $i++;
    }
    $hFileContent_s =~ s/CPUx/CPU2/g;

# enum for SB resets
    $hFileContent_s .= "/* enum for SB reset ids */\n";
    $i = 0;
    foreach my $element (@sbResetConf_a)
    {
        if($i == 0)
        {
            $hFileContent_s .= sprintf("    %s = RBA_RESET_SBSWRIDOFFSET,    /* %s */\n", $element->{id}, $element->{desc});
        }
        else
        {
            $hFileContent_s .= sprintf("    %s = RBA_RESET_SBSWRIDOFFSET + %d,    /* %s */\n", $element->{id}, $i, $element->{desc});
        }
        $i++;
    }

# enum for ASW resets
    $hFileContent_s .= "/* enum for ASW reset ids */\n";
    $i = 0;
    foreach my $tmp (@confDataRst_a)
    {
        if($legNames == 0)
        {
            if(!($tmp->{rba_Reset_ConfData__KEY}->{content} =~ /^RBA_RESET_/))
            {
                $tmp->{rba_Reset_ConfData__KEY}->{content} = "RBA_RESET_".$tmp->{rba_Reset_ConfData__KEY}->{content};
            }
        }
        if($i == 0)
        {
            $hFileContent_s .= sprintf("    %s = RBA_RESET_ASWSWRIDOFFSET,    /* %s */\n", $tmp->{rba_Reset_ConfData__KEY}->{content}, $tmp->{rba_Reset_Desc}->{content});
        }
        else
        {
            $hFileContent_s .= sprintf("    %s = RBA_RESET_ASWSWRIDOFFSET + %d,    /* %s */\n", $tmp->{rba_Reset_ConfData__KEY}->{content}, $i, $tmp->{rba_Reset_Desc}->{content});
        }
        $i++;
    }
    $hFileContent_s .= sprintf("    RBA_RESET_NUM_ASW = RBA_RESET_ASWSWRIDOFFSET + %d,    /* number of ASW resets */\n", $i);



# enum for ASW soft resets
    $hFileContent_s .= "/* enum for ASW soft reset ids */\n";
    $i = 0;
    if($softresetConfigured > 0)
    {
        foreach my $tmp (@confDataSoftRst_a)
        {
            if($legNames == 0)
            {
                if(!($tmp->{rba_Reset_ConfData__KEY}->{content} =~ /^RBA_RESET_/))
                {
                    $tmp->{rba_Reset_ConfData__KEY}->{content} = "RBA_RESET_".$tmp->{rba_Reset_ConfData__KEY}->{content};
                }
            }
            if($i == 0)
            {
                $hFileContent_s .= sprintf("    %s = RBA_RESET_ASWSFTRIDOFFSET,    /* %s */\n", $tmp->{rba_Reset_ConfData__KEY}->{content}, $tmp->{rba_Reset_Desc}->{content});
            }
            else
            {
                $hFileContent_s .= sprintf("    %s = RBA_RESET_ASWSFTRIDOFFSET + %d,    /* %s */\n", $tmp->{rba_Reset_ConfData__KEY}->{content}, $i, $tmp->{rba_Reset_Desc}->{content});
            }
            $i++;
        }
    }
    $hFileContent_s .= sprintf("    RBA_RESET_NUM_ASW_SOFTRST = RBA_RESET_ASWSFTRIDOFFSET + %d    /* number of ASW softresets */\n", $i);
    $hFileContent_s .= "}rba_Reset_Id_ten;\n\n";


# enum for loopcond
    $hFileContent_s .= "/* enum for different loopcond */\n";
    $hFileContent_s .= "enum\n{\n";
    foreach my $tmp (@loopCond_a)
    {
        if($legNames == 0)
        {
            if(!($tmp->{rba_Reset_LoopCond__KEY}->{content} =~ /^RBA_RESET_/))
            {
                $tmp->{rba_Reset_LoopCond__KEY}->{content} = "RBA_RESET_".$tmp->{rba_Reset_LoopCond__KEY}->{content};
            }
        }
        $hFileContent_s .= sprintf("    %s,\n", $tmp->{rba_Reset_LoopCond__KEY}->{content});
    }
    $hFileContent_s =~ s/,$/ /g;  #delete last ,
    $hFileContent_s .= "};\n\n";

# typedefs and declarations
    $hFileContent_s .= "\n/* typedefs und extern declarations */";
    $hFileContent_s .= "\n/* typedef for loop condition configuration */";
    $hFileContent_s .= "\ntypedef struct";
    $hFileContent_s .= "\n{";
    $hFileContent_s .= "\n    uint32 MinCyc_u32;                                            /* minimum SWReset cycle time */";
    $hFileContent_s .= "\n    uint8  Max_u8;              /* maximum number of SWReset that may occur within tiMinCyc_u32 */";
    $hFileContent_s .= "\n}rba_Reset_LoopCond_tst;";

    $hFileContent_s .= "\n\n/* typedef for reset configuration */";
    $hFileContent_s .= "\ntypedef struct";
    $hFileContent_s .= "\n{";
    $hFileContent_s .= "\n    void (* const *CallbackFctPtrTable_pacpfct)(void); /* callback function pointer table */";
    $hFileContent_s .= "\n    const uint8 * const *ConfTable_acpcu8;   /* table of bitmasks for loopcondition and visibility in DSM */";
    $hFileContent_s .= "\n    const rba_Reset_LoopCond_tst *LoopCondTable_pcst;     /* table of different loop conditions */";
    $hFileContent_s .= "\n}rba_Reset_Conf_tst;";

    $hFileContent_s .= "\n\n/* Reset configuration for ASW */";
    $hFileContent_s .= "\n\n#define RBA_RESET_START_SEC_CONST_UNSPECIFIED";
    $hFileContent_s .= "\n#include \"rba_Reset_MemMap.h\" ";
    $hFileContent_s .= "\nextern const rba_Reset_Conf_tst rba_Reset_Conf_cst;\n";
    $hFileContent_s .= sprintf("\nextern const uint8 rba_Reset_ConfHWRTable_acu8[%d];\n", ($#{$hwResetConf_h{$rba_Reset_MachineType}}+1));
    $hFileContent_s .= sprintf("\nextern const uint8 rba_Reset_ConfSBTable_acu8[%d];\n", ($#sbResetConf_a+1));
    $hFileContent_s .= "\nextern const uint8 rba_Reset_ConfCBTable_acu8[1];\n";
    $hFileContent_s .= sprintf("\nextern const uint8 rba_Reset_ConfASWTable_acu8[%d];\n", ($#confDataRst_a+1));
    if($softresetConfigured > 0)
    {
        $hFileContent_s .= sprintf("\nextern const uint8 rba_Reset_ConfASWSoftResetTable_acu8[%d];\n", ($#confDataSoftRst_a+1));
    }
    else
    {
        $hFileContent_s .= sprintf("\nextern const uint8 rba_Reset_ConfASWSoftResetTable_acu8[1];\n");
    }

    $hFileContent_s .= "\nextern const uint8 rba_Reset_ConfTrapTable_acu8[1];\n";
    $hFileContent_s .= "\nextern const uint8 *const rba_Reset_ConfTables_acpcu8[6];\n";
    $hFileContent_s .= "\nextern void (* const rba_Reset_CallbackFctPtrTable_acpfct[1])(void);\n";
    $hFileContent_s .= "\n\n#define RBA_RESET_STOP_SEC_CONST_UNSPECIFIED";
    $hFileContent_s .= "\n#include \"rba_Reset_MemMap.h\" ";


# typedef for RAM areas for clearing -> interface for memlay package
    $hFileContent_s .= "\n\n/* typedef for RAM areas for clearing after different resets */\n";
    $hFileContent_s .= "typedef enum\n{\n";
    foreach my $element (@resetRAMClrAreas_a)
    {
        $hFileContent_s .= sprintf("    %s,\n", $element);
    }
    $hFileContent_s =~ s/,$/ /g;  #delete last ,
    $hFileContent_s .= "}rba_Reset_RAMClrAreas_ten;";

# function prototype for callback function
    $hFileContent_s .= "\n\n/* \n";
     $hFileContent_s .= "***************************************************************************************************\n";
     $hFileContent_s .= "* Functions\n";
     $hFileContent_s .= "***************************************************************************************************\n";
     $hFileContent_s .= "*/\n";

    if($callbackFct_s ne "NULL_PTR")
    {
         $hFileContent_s .= "extern void $callbackFct_s(void);";
    }


# generate c-file content

# HW resets
    $cFileContent_s  = "\n/**\n tables for reset configurations \n*/";
    $cFileContent_s .= "\n\n#define RBA_RESET_START_SEC_CONST_UNSPECIFIED";
    $cFileContent_s .= "\n#include \"rba_Reset_MemMap.h\" ";
    $cFileContent_s .= "\n/**\n HW reset configuration \n*/\n";
    $cFileContent_s .= sprintf("const uint8 rba_Reset_ConfHWRTable_acu8[%d] =\n{\n", ($#{$hwResetConf_h{$rba_Reset_MachineType}}+1));
    foreach my $element (@{$hwResetConf_h{$rba_Reset_MachineType}})
    {
        if(conf_process::GetBoolean($element->{histbufvis}) == 1)
        {
            $rba_Reset_Dummy = "1u";
        }
        else
        {
            $rba_Reset_Dummy = "0u";
        }
        $cFileContent_s .= "    (uint8)((uint8)($rba_Reset_Dummy<<7u)|" .
                           "(uint8)(((uint8)$element->{demvis}<<5u))|" .
                           "(uint8)($element->{loopcond})),\n";
    }
       $cFileContent_s =~ s/,$/ /g;  #delete last ,
       $cFileContent_s .= "};\n";

# SB resets
    $cFileContent_s .= "\n/**\n SB reset configuration \n*/\n";
    $cFileContent_s .= sprintf("const uint8 rba_Reset_ConfSBTable_acu8[%d] =\n{\n", ($#sbResetConf_a+1));
    foreach my $element ( @sbResetConf_a)
    {
        if(conf_process::GetBoolean($element->{histbufvis}) == 1 )
        {
            $rba_Reset_Dummy = "1u";
        }
        else
        {
            $rba_Reset_Dummy = "0u";
        }
        $cFileContent_s .= "    (uint8)((uint8)($rba_Reset_Dummy<<7u)|" .
                           "(uint8)(((uint8)$element->{demvis}<<5u))|" .
                           "(uint8)($element->{loopcond})),\n";
    }
    $cFileContent_s =~ s/,$/ /g;  #delete last ,
    $cFileContent_s .= "};\n";

# CB resets
    $cFileContent_s .= "\n/**\n CB reset configuration \n*/\n";
    $cFileContent_s .= "const uint8 rba_Reset_ConfCBTable_acu8[1] =\n{\n";
    $cFileContent_s .= " (uint8)((uint8)(0u<<7u) | (uint8)(0u<<5u) | (uint8)(0u))\n";
    $cFileContent_s .= "};\n";

# ASW resets
    $cFileContent_s .= "\n/**\n ASW reset configuration \n*/\n";
    $cFileContent_s .= sprintf ("const uint8 rba_Reset_ConfASWTable_acu8[%d] =\n{\n", ($#confDataRst_a+1));
    foreach my $tmp (@confDataRst_a)
    {
        if(conf_process::GetBoolean($tmp->{rba_Reset_HistBufVis}->{content}) == 1)
        {
            $rba_Reset_Dummy = "1u";
        }
        else
        {
            $rba_Reset_Dummy = "0u";
        }
        $cFileContent_s .= "    (uint8)((uint8)($rba_Reset_Dummy<<7u)|".
                               "(uint8)(((uint8)$tmp->{rba_Reset_DemVis}->{content}<<5u))|".
                               "(uint8)($tmp->{rba_Reset_LoopCond}->{content})),\n";
    }
    $cFileContent_s =~ s/,$/ /g;  #delete last ,
    $cFileContent_s .= "};\n";

# ASW softresets
    $cFileContent_s .= "\n/**\n ASW softreset configuration \n*/\n";
    #check if softresets configured and count them
    if($softresetConfigured > 0)
    {
        $cFileContent_s .= sprintf ("const uint8 rba_Reset_ConfASWSoftResetTable_acu8[%d] =\n{\n", ($#confDataSoftRst_a+1));
        foreach my $tmp (@confDataSoftRst_a)
        {
            if(conf_process::GetBoolean($tmp->{rba_Reset_HistBufVis}->{content}) == 1)
            {
                $rba_Reset_Dummy = "1u";
            }
            else
            {
                $rba_Reset_Dummy = "0u";
            }
            $cFileContent_s .= "    (uint8)((uint8)($rba_Reset_Dummy<<7u)|".
                                   "(uint8)(((uint8)$tmp->{rba_Reset_DemVis}->{content}<<5u))|".
                                   "(uint8)($tmp->{rba_Reset_LoopCond}->{content})),\n";
        }
        $cFileContent_s =~ s/,$/ /g;  #delete last ,
    }
    else
    {
        $cFileContent_s .= "const uint8 rba_Reset_ConfASWSoftResetTable_acu8[1] =\n{\n";
        $cFileContent_s .= " (0u<<7u) | (0u<<5u) | (0u)\n";
    }
    $cFileContent_s .= "};\n";

# Traps
    $cFileContent_s .= "\n/**\n trap configuration \n*/\n";
    $cFileContent_s .= "const uint8 rba_Reset_ConfTrapTable_acu8[1] =\n{\n";
    if(conf_process::GetBoolean(@{$trapConf_h{$rba_Reset_MachineType}}[0]->{histbufvis}) == 1)
    {
        $rba_Reset_Dummy = "1u";
    }
    else
    {
        $rba_Reset_Dummy = "0u";
    }
    $cFileContent_s .= "    (uint8)((uint8)($rba_Reset_Dummy<<7u)|" .
                       "(uint8)(((uint8)@{$trapConf_h{$rba_Reset_MachineType}}[0]->{demvis}<<5u))|" .
                       "(uint8)(@{$trapConf_h{$rba_Reset_MachineType}}[0]->{loopcond}))\n";
    $cFileContent_s .= "};\n";



# loop conditions
    $cFileContent_s .= "\n/**\ntable of different loopconditions\n*/";
    $cFileContent_s .= sprintf ("\nconst rba_Reset_LoopCond_tst rba_Reset_LoopCondTable_cst[%d] =\n{\n", ($#loopCond_a+1));
    foreach my $element (@loopCond_a)
    {
        $cFileContent_s .= "    {$element->{rba_Reset_LoopCond_TimeRst}->{content}," .
                           "$element->{rba_Reset_LoopCond_NumRst}->{content}},\n";
    }
    $cFileContent_s =~ s/,$/ /g;  #delete last ,
    $cFileContent_s .= "};\n";

# callback function
    $cFileContent_s .= "\n/**\ntable of different callback functions\n*/";
    $cFileContent_s .= "\nvoid (* const rba_Reset_CallbackFctPtrTable_acpfct[1])(void) =\n{\n";
    if($callbackFct_s ne "NULL_PTR")
    {
        $cFileContent_s .= "    &$callbackFct_s\n};\n";
    }
    else
    {
        $cFileContent_s .= "    NULL_PTR\n};\n";
    }

# building summary of conf tables
    $cFileContent_s .= "\n/**\n configuration tables\n*/\n";
    $cFileContent_s .= "const uint8 *const rba_Reset_ConfTables_acpcu8[6] =\n{\n";
    $cFileContent_s .= "    rba_Reset_ConfHWRTable_acu8,\n";
    $cFileContent_s .= "    rba_Reset_ConfSBTable_acu8,\n";
    $cFileContent_s .= "    rba_Reset_ConfCBTable_acu8,\n";
    $cFileContent_s .= "    rba_Reset_ConfASWTable_acu8,\n";
    $cFileContent_s .= "    rba_Reset_ConfASWSoftResetTable_acu8,\n";
    $cFileContent_s .= "    rba_Reset_ConfTrapTable_acu8\n";
    $cFileContent_s .= "};\n\n\n";

# reset configuration of ASW
    $cFileContent_s .= "\n/**\n Reset configuration for ASW\n*/\n";
    $cFileContent_s .= "const rba_Reset_Conf_tst rba_Reset_Conf_cst =\n{\n";
    $cFileContent_s .= "    rba_Reset_CallbackFctPtrTable_acpfct,\n";
    $cFileContent_s .= "    rba_Reset_ConfTables_acpcu8,\n";
    $cFileContent_s .= "    rba_Reset_LoopCondTable_cst\n};\n";

    $cFileContent_s .= "\n\n#define RBA_RESET_STOP_SEC_CONST_UNSPECIFIED";
    $cFileContent_s .= "\n#include \"rba_Reset_MemMap.h\" ";



# generate txt file content
    # reconfigured resets
    $txtFileContent_s  =  "\n\n!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
    $txtFileContent_s  .= "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!! RESET REPORT FILE !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!\n";
    $txtFileContent_s  .= "!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!";
    $txtFileContent_s  .= "\n\n\n+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++\n";
    $txtFileContent_s  .= "+++++++++++++++++++++ ALL FLOATINGPOINT OPERATION EXCEPTIONS/TRAPS ARE DISBLED ++++++++++++++++++++\n";
    $txtFileContent_s  .= "+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++";
    $txtFileContent_s  .= "\n\n\n***************************************************************************************************\n";
    $txtFileContent_s  .= "************************* RECONFIGURED RESETS OVERULES BASE CONFIGURATION *************************\n";
    $txtFileContent_s  .= "***************************************************************************************************";
    foreach my $element (@reconfids_a)
    {
        $txtFileContent_s .= "\nReset Id (Short Name):  $element";
    }

    if($comTrapConfReconfigured == 1)
    {
        $txtFileContent_s  .= "\n\n\n***************************************************************************************************\n";
        $txtFileContent_s  .= "**********************WARNING:  RECONFIGURATION FOR TRAPS DETECTED *********************************\n";
        $txtFileContent_s  .= "**********************WARNING:  COMMON TRAP CONFIGURATION WILL BE OVERRULED ************************\n";
        $txtFileContent_s  .= "***************************************************************************************************";
    }

    $txtFileContent_s  .= "\n\n\n***************************************************************************************************\n";
    $txtFileContent_s  .= "********************* WARNING: RECONFIGURED RESETS WHICH ARE NOT PART OF PST **********************\n";
    $txtFileContent_s  .= "********************* WARNING: RECONFIGURATION WILL BE IGNORED ************************************\n";
    $txtFileContent_s  .= "***************************************************************************************************";
    for($i=0; $i < @reconfNotExistResetId_a; $i++)
    {
        $txtFileContent_s .= "\nReset Id (Short Name):  $reconfNotExistResetId_a[$i]";
    }

    # different loop conditions
    $txtFileContent_s  .= "\n\n\n***************************************************************************************************\n";
    $txtFileContent_s  .= "*********************************** DIFFERENT LOOPCONDITIONS **************************************\n";
    $txtFileContent_s  .= "***************************************************************************************************\n";
    $txtFileContent_s .= "LOOPCONDITION SHORTNAME                                          TIME             NUMBER\n";
    $txtFileContent_s .= "---------------------------------------------------------------------------------------------------";
    $i = 0;
    foreach my $value (@loopCond_a)
    {
        $txtFileContent_s .= sprintf("\n%-60s   %10dus      %2d", $value->{rba_Reset_LoopCond__KEY}->{content}, $value->{rba_Reset_LoopCond_TimeRst}->{content}, $value->{rba_Reset_LoopCond_NumRst}->{content});
    }

# enum for group ids
    $txtFileContent_s  .= "\n\n\n***************************************************************************************************\n";
    $txtFileContent_s  .= "******************************************* RESET GRP IDs *****************************************\n";
    $txtFileContent_s  .= "***************************************************************************************************\n\n";
    $i=0;
    foreach my $element (@groupIds_a)
    {
        $txtFileContent_s .= sprintf("%-60s: 0x%04X\n", ${$element}[0], $i);
        $i++;
    }
    foreach my $tmp (@resetgrpids_a)
    {
        $txtFileContent_s .= sprintf("%-60s: 0x%04X\n", $tmp, $i);
        $i++;
    }


    # enums
    $txtFileContent_s  .= "\n\n\n***************************************************************************************************\n";
    $txtFileContent_s  .= "******************************************** RESET IDs ********************************************\n";
    $txtFileContent_s  .= "***************************************************************************************************\n\n";
    # enums for ASW softresets
    $i = $resetIdOffset_a[4][1];
    $txtFileContent_s .= sprintf("%-60s: %-12s    %s\n", "RESET ID SHORTNAME", "RESET ID VALUE", "RESET ID DESCRIPTION");
    $txtFileContent_s .= "---------------------------------------------------------------------------------------------------\n";
    $txtFileContent_s  .= "\n***** ASW SOFTRESETS *****\n";
    foreach my $element (@confDataSoftRst_a)
    {
        $resetArxmlStuff_h{$i}{id} = $element->{rba_Reset_ConfData__KEY}->{content};
        $resetArxmlStuff_h{$i}{val} = $i;
        $resetArxmlStuff_h{$i}{desc} = $element->{rba_Reset_Desc}->{content};
        $txtFileContent_s .= sprintf("%-60s: 0x%04X            %s\n", $element->{rba_Reset_ConfData__KEY}->{content}, $i, $element->{rba_Reset_Desc}->{content});
        $i++;
    }
    # enums for ASW resets
    $i = $resetIdOffset_a[3][1];
    $txtFileContent_s  .= "\n***** ASW RESETS *****\n";
    foreach my $element (@confDataRst_a)
    {
        $resetArxmlStuff_h{$i}{id} = $element->{rba_Reset_ConfData__KEY}->{content};
        $resetArxmlStuff_h{$i}{val} = $i;
        $resetArxmlStuff_h{$i}{desc} = $element->{rba_Reset_Desc}->{content};
        $txtFileContent_s .= sprintf("%-60s: 0x%04X            %s\n", $element->{rba_Reset_ConfData__KEY}->{content}, $i, $element->{rba_Reset_Desc}->{content});
        $i++;
    }
    #enums for SB Resets
    $i = $resetIdOffset_a[1][1];
    $txtFileContent_s  .= "\n***** SB RESETS *****\n";

    foreach my $element ( @sbResetConf_a)
    {
        $resetArxmlStuff_h{$i}{id} = $element->{id};
        $resetArxmlStuff_h{$i}{val} = $i;
        $resetArxmlStuff_h{$i}{desc} = $element->{desc};
        $txtFileContent_s .= sprintf("%-60s: 0x%04X             %s\n", $element->{id}, $i, $element->{desc});
        $i++;
    }
    $i = $resetIdOffset_a[0][1];
    $txtFileContent_s  .= "\n***** HW RESETS *****\n";
    foreach my $element (@{$hwResetConf_h{$rba_Reset_MachineType}})
    {
        $resetArxmlStuff_h{$i}{id} = $element->{id};
        $resetArxmlStuff_h{$i}{val} = $i;
        $resetArxmlStuff_h{$i}{desc} = $element->{desc};
        $txtFileContent_s .= sprintf("%-60s: 0x%04X             %s\n", $element->{id}, $i, $element->{desc});
        $i++;
    }

    $i = $resetIdOffset_a[5][1];
    $txtFileContent_s  .= "\n***** TRAPS CPU0 *****\n";
    foreach my $element (@{$trapConf_h{$rba_Reset_MachineType}})
    {
        $replVal = $element->{id};
        $replVal =~ s/CPUx/CPU0/g;
        $resetArxmlStuff_h{$i}{id} = $replVal;
        $resetArxmlStuff_h{$i}{val} = $i;
        $resetArxmlStuff_h{$i}{desc} = $element->{desc};
        $txtFileContent_s .= sprintf("%-60s: 0x%04X             %s\n", $replVal, $i, $element->{desc});
        $i++;
    }

    $i = $resetIdOffset_a[6][1];
    $txtFileContent_s  .= "\n***** TRAPS CPU1 *****\n";
    foreach my $element (@{$trapConf_h{$rba_Reset_MachineType}})
    {
        $replVal = $element->{id};
        $replVal =~ s/CPUx/CPU1/g;
        $resetArxmlStuff_h{$i}{id} = $replVal;
        $resetArxmlStuff_h{$i}{val} = $i;
        $resetArxmlStuff_h{$i}{desc} = $element->{desc};
        $txtFileContent_s .= sprintf("%-60s: 0x%04X             %s\n", $replVal, $i, $element->{desc});
        $i++;
    }

    $i = $resetIdOffset_a[7][1];
    $txtFileContent_s  .= "\n***** TRAPS CPU2 *****\n";
    foreach my $element (@{$trapConf_h{$rba_Reset_MachineType}})
    {
        $replVal = $element->{id};
        $replVal =~ s/CPUx/CPU2/g;
        $resetArxmlStuff_h{$i}{id} = $replVal;
        $resetArxmlStuff_h{$i}{val} = $i;
        $resetArxmlStuff_h{$i}{desc} = $element->{desc};
        $txtFileContent_s .= sprintf("%-60s: 0x%04X             %s\n", $replVal, $i, $element->{desc});
        $i++;
    }
    rba_Reset_DoArxmlGen_Stuff(\%resetArxmlStuff_h, $rba_Reset_MachineType, $lengthExtHistBuf);

    # enums for ASW softresets
    $txtFileContent_s  .= "\n\n\n\n\n***************************************************************************************************\n";
    $txtFileContent_s  .= "*************************************** COMPLETE RESET CONFIG *************************************\n";
    $txtFileContent_s  .= "***************************************************************************************************\n\n";
    $i = $resetIdOffset_a[4][1];

    $txtFileContent_s .= <<EOT;

***************************************************************************************************
*************************************** ASW SOFTRESET         *************************************
***************************************************************************************************
EOT
    foreach my $element (@confDataSoftRst_a)
    {
        for($j=0; $j<@resetgrpids_a; $j++)
        {
            if($element->{rba_Reset_GrpId}->{content} eq $resetgrpids_a[$j])
            {
                last;
            }
        }
        $j = $j + @groupIds_a;
        $txtFileContent_s .= sprintf("Reset Id               : %-60s\n", $element->{rba_Reset_ConfData__KEY}->{content});
        $txtFileContent_s .= sprintf("Reset Id value         : 0x%04X\n", $i);
        $txtFileContent_s .= sprintf("Reset description      : %s\n", $element->{rba_Reset_Desc}->{content});
        $txtFileContent_s .= sprintf("Reset group Id         : %s\n", $element->{rba_Reset_GrpId}->{content});
        $txtFileContent_s .= sprintf("Reset group Id value   : 0x%04X\n", $j);
        $txtFileContent_s .= sprintf("Loop condition         : %s\n", $element->{rba_Reset_LoopCond}->{content});
        $txtFileContent_s .= sprintf("DEM-Visibility         : %s\n", $element->{rba_Reset_DemVis}->{content});
        $txtFileContent_s .= sprintf("Historbuffer visibility: %s\n", $element->{rba_Reset_HistBufVis}->{content});
        $txtFileContent_s .= "*****\n";
        $i++;
    }
    # enums for ASW resets
    $i = $resetIdOffset_a[3][1];
    $txtFileContent_s .= <<EOT;

***************************************************************************************************
*************************************** ASW RESET             *************************************
***************************************************************************************************
EOT
    foreach my $element (@confDataRst_a)
    {
        for($j=0; $j<@resetgrpids_a; $j++)
        {
            if($element->{rba_Reset_GrpId}->{content} eq $resetgrpids_a[$j])
            {
                last;
            }
        }
        $j = $j + @groupIds_a;
        $txtFileContent_s .= sprintf("Reset Id               : %-60s\n", $element->{rba_Reset_ConfData__KEY}->{content});
        $txtFileContent_s .= sprintf("Reset Id value         : 0x%04X\n", $i);
        $txtFileContent_s .= sprintf("Reset description      : %s\n", $element->{rba_Reset_Desc}->{content});
        $txtFileContent_s .= sprintf("Reset group Id         : %s\n", $element->{rba_Reset_GrpId}->{content});
        $txtFileContent_s .= sprintf("Reset group Id value   : 0x%04X\n", $j);
        $txtFileContent_s .= sprintf("Loop condition         : %s\n", $element->{rba_Reset_LoopCond}->{content});
        $txtFileContent_s .= sprintf("DEM-Visibility         : %s\n", $element->{rba_Reset_DemVis}->{content});
        $txtFileContent_s .= sprintf("Historbuffer visibility: %s\n", $element->{rba_Reset_HistBufVis}->{content});
        $txtFileContent_s .= "*****\n";
        $i++;
    }
    #enums for SB Resets
    $i = $resetIdOffset_a[1][1];
    $txtFileContent_s .= <<EOT;

***************************************************************************************************
*************************************** SB RESET              *************************************
***************************************************************************************************
EOT
    foreach my $element ( @sbResetConf_a)
    {
        $j=0;
        foreach my $tmp (@groupIds_a)
         {
            if(${$tmp}[0] eq "RBA_RESET_GRP_SB_E")
            {
                last;
            }
            $j++;
        }
        $txtFileContent_s .= sprintf("Reset Id               : %-60s\n", $element->{id});
        $txtFileContent_s .= sprintf("Reset Id value         : 0x%04X\n", $i);
        $txtFileContent_s .= sprintf("Reset description      : %s\n", $element->{desc});
        $txtFileContent_s .= "Reset group Id         : RBA_RESET_GRP_SB_E\n";
        $txtFileContent_s .= sprintf("Reset group Id value   : 0x%04X\n", $j);
        $txtFileContent_s .= sprintf("Loop condition         : %s\n", $element->{loopcond});
        $txtFileContent_s .= sprintf("DEM-Visibility         : %s\n", $element->{demvis});
        $txtFileContent_s .= sprintf("Historbuffer visibility: %s\n", $element->{histbufvis});
        $txtFileContent_s .= "*****\n";
        $i++;
    }
    $i = $resetIdOffset_a[0][1];
    $txtFileContent_s .= <<EOT;

***************************************************************************************************
*************************************** HW RESET              *************************************
***************************************************************************************************
EOT

    foreach my $element (@{$hwResetConf_h{$rba_Reset_MachineType}})
    {
        $j=0;
        foreach my $tmp (@groupIds_a)
         {
            if(${$tmp}[0] eq "RBA_RESET_GRP_HWRESET_E")
            {
                last;
            }
            $j++;
        }
        $txtFileContent_s .= sprintf("Reset Id               : %-60s\n", $element->{id});
        $txtFileContent_s .= sprintf("Reset Id value         : 0x%04X\n", $i);
        $txtFileContent_s .= sprintf("Reset description      : %s\n", $element->{desc});
        $txtFileContent_s .= "Reset group Id         : RBA_RESET_GRP_HWRESET_E\n";
        $txtFileContent_s .= sprintf("Reset group Id value   : 0x%04X\n", $j);
        $txtFileContent_s .= sprintf("Loop condition         : %s\n", $element->{loopcond});
        $txtFileContent_s .= sprintf("DEM-Visibility         : %s\n", $element->{demvis});
        $txtFileContent_s .= sprintf("Historbuffer visibility: %s\n", $element->{histbufvis});
        $txtFileContent_s .= "*****\n";
        $i++;
    }
    $i = $resetIdOffset_a[5][1];
    $txtFileContent_s .= <<EOT;

***************************************************************************************************
*************************************** TRAP CPU0             *************************************
***************************************************************************************************
EOT
    foreach my $element (@{$trapConf_h{$rba_Reset_MachineType}})
    {
        $j=0;
        foreach my $tmp (@groupIds_a)
         {
            if(${$tmp}[0] eq "RBA_RESET_GRP_TRAP_E")
            {
                last;
            }
            $j++;
        }
        $txtFileContent_s .= sprintf("Reset Id               : %-60s\n", $element->{id});
        $txtFileContent_s .= sprintf("Reset Id value         : 0x%04X\n", $i);
        $txtFileContent_s .= sprintf("Reset description      : %s\n", $element->{desc});
        $txtFileContent_s .= "Reset group Id         : RBA_RESET_GRP_TRAP_E\n";
        $txtFileContent_s .= sprintf("Reset group Id value   : 0x%04X\n", $j);
        $txtFileContent_s .= sprintf("Loop condition         : %s\n", $element->{loopcond});
        $txtFileContent_s .= sprintf("DEM-Visibility         : %s\n", $element->{demvis});
        $txtFileContent_s .= sprintf("Historbuffer visibility: %s\n", $element->{histbufvis});
        $txtFileContent_s .= "*****\n";
        $i++;
    }
    $txtFileContent_s =~ s/CPUx/CPU0/g;

    $i = $resetIdOffset_a[6][1];
    $txtFileContent_s .= <<EOT;

***************************************************************************************************
*************************************** TRAP CPU1             *************************************
***************************************************************************************************
EOT
    foreach my $element (@{$trapConf_h{$rba_Reset_MachineType}})
    {
        $j=0;
        foreach my $tmp (@groupIds_a)
         {
            if(${$tmp}[0] eq "RBA_RESET_GRP_TRAP_E")
            {
                last;
            }
            $j++;
        }
        $txtFileContent_s .= sprintf("Reset Id               : %-60s\n", $element->{id});
        $txtFileContent_s .= sprintf("Reset Id value         : 0x%04X\n", $i);
        $txtFileContent_s .= sprintf("Reset description      : %s\n", $element->{desc});
        $txtFileContent_s .= "Reset group Id         : RBA_RESET_GRP_TRAP_E\n";
        $txtFileContent_s .= sprintf("Reset group Id value   : 0x%04X\n", $j);
        $txtFileContent_s .= sprintf("Loop condition         : %s\n", $element->{loopcond});
        $txtFileContent_s .= sprintf("DEM-Visibility         : %s\n", $element->{demvis});
        $txtFileContent_s .= sprintf("Historbuffer visibility: %s\n", $element->{histbufvis});
        $txtFileContent_s .= "*****\n";
        $i++;
    }
    $txtFileContent_s =~ s/CPUx/CPU1/g;

    $i = $resetIdOffset_a[7][1];
    $txtFileContent_s .= <<EOT;

***************************************************************************************************
*************************************** TRAP CPU2             *************************************
***************************************************************************************************
EOT
    foreach my $element (@{$trapConf_h{$rba_Reset_MachineType}})
    {
        $j=0;
        foreach my $tmp (@groupIds_a)
         {
            if(${$tmp}[0] eq "RBA_RESET_GRP_TRAP_E")
            {
                last;
            }
            $j++;
        }
        $txtFileContent_s .= sprintf("Reset Id               : %-60s\n", $element->{id});
        $txtFileContent_s .= sprintf("Reset Id value         : 0x%04X\n", $i);
        $txtFileContent_s .= sprintf("Reset description      : %s\n", $element->{desc});
        $txtFileContent_s .= "Reset group Id         : RBA_RESET_GRP_TRAP_E\n";
        $txtFileContent_s .= sprintf("Reset group Id value   : 0x%04X\n", $j);
        $txtFileContent_s .= sprintf("Loop condition         : %s\n", $element->{loopcond});
        $txtFileContent_s .= sprintf("DEM-Visibility         : %s\n", $element->{demvis});
        $txtFileContent_s .= sprintf("Historbuffer visibility: %s\n", $element->{histbufvis});
        $txtFileContent_s .= "*****\n";
        $i++;
    }
    $txtFileContent_s =~ s/CPUx/CPU2/g;

    GenerateCfg($path_scripts_s, $path_csources_s, $hFileContent_s, $cFileContent_s);
    GenerateTxt($path_scripts_s, $path_csources_s, $txtFileContent_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfg: Generates the c- and h-file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated c-file [IN]
# $_[2]: Destination directory for the generated h-file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfg
{
    my $dirSource_s                      = $_[0];
    my $dirCFiles_s                      = $_[1];
    my $hfileContent_s                  = $_[2];
    my $cfileContent_s                    = $_[3];
    my $nameTemplateCFile_s             = 'rba_Reset_Cfg.ct';
    my $nameGenCFile_s                  = 'rba_Reset_Cfg.c';
    my $nameTemplateHFile_s             = 'rba_Reset_Cfg.ht';
    my $nameGenHFile_s                  = 'rba_Reset_Cfg.h';
    my $contentGenFile_s                = '';
    my $nameAction_s                    = (caller(1))[3] . "->" . (caller(0))[3];


    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateCFile_s\".");

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateCFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateCFile_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $contentGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Insert the generated configuration into template
    $contentGenFile_s =~ s/RBA_RESET_CONST_DECLARATIONS/$cfileContent_s/g;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenCFile_s\".");
    conf_process::GenerateFile($dirCFiles_s . $nameGenCFile_s, $contentGenFile_s);


    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateHFile_s\".");

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateHFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateHFile_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $contentGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Insert the generated configuration into template
    $contentGenFile_s =~ s/RBA_RESET_CONTENT/$hfileContent_s/g;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenHFile_s\".");
    conf_process::GenerateFile($dirCFiles_s . $nameGenHFile_s, $contentGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates the txt-file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated c-file [IN]
# $_[2]: Destination directory for the generated h-file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateTxt
{
    my $dirSource_s                      = $_[0];
    my $dirCFiles_s                      = $_[1];
    my $contentGenFile_s               = $_[2];
    my $nameGenTxtFile_s                = 'rba_Reset_Report.txt';
    my $nameAction_s                    = (caller(1))[3] . "->" . (caller(0))[3];

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenTxtFile_s\".");
    conf_process::GenerateFile($dirCFiles_s . $nameGenTxtFile_s, $contentGenFile_s);

}


#**************************************************************************************************
# Subroutine: SWReset_TestOrderListInConfHash
# Test if elements of order list are configured in configured SWReset hash
#
# param     $_[0] : configured order list
#           $_[1] : configured SWReset hash
#           $_[2] : element of hash
# return    0x00 - 0xFE : element of hash from order list which is not configured in
#                         SWResetConfData hash
#           0xFF        : all elements in order list are also in SWReset ConfData hash
#**************************************************************************************************
sub rba_Reset_TestOrderListInConfHash
{
    my $orderList = $_[0];
    my $confList  = $_[1];
    my $element1  = $_[2];
    my $element2  = $_[3];
    my $lengthOrderList;
    my $tmpVar1;
    my $defined;
    my $i;
    my $ret;

    $ret = 0xFF;
    $lengthOrderList = @$orderList;



    for($i = 0; $i < $lengthOrderList; $i++)
    {
        $defined = 0;
        foreach $tmpVar1 (@$confList)
        {
            if( ($tmpVar1->{$element2}->{content} eq $$orderList[$i]->{$element1}->{content}) ||
                ($tmpVar1->{$element2}->{content}."_ORDER" eq $$orderList[$i]->{$element1}->{content}) )
            {
                $defined = 1;
                last
            }
        }
        if($defined == 0)
        {
            $ret = $i;
            last;
        }
    }

    return($ret);
}

#**************************************************************************************************
# Subroutine: SWReset_TestMinOrderNumber
# Test if the configured values for the SWReset-ID's or SWReset-Grp-ID's are in a valid range.
# (min value).
#
# param     $_[0] : configured order list
#           $_[1] : element of hash
#           $_[2] : min value
# return    0x00 - 0xFE : element of hash which is out of valid range
#           0xFF        : elements are within valid range
#**************************************************************************************************
sub rba_Reset_TestMinOrderNumber
{
    my $orderList = $_[0];
    my $hashElement = $_[1];
    my $minValue = $_[2];
    my $lengthoList;
    my $tmpVar;
    my $i;
    my $ret;

    $ret = 0xFF;
    $lengthoList = @$orderList;

    for($i = 0; $i < $lengthoList; $i++)
    {
        $tmpVar = $$orderList[$i]->{$$hashElement}->{content};
        $tmpVar = oct $tmpVar if $tmpVar =~ /^0/;
        if($tmpVar < $minValue)
        {
            $ret = $i;
            last;
        }
    }
    return($ret);
}


#**************************************************************************************************
# Subroutine: SWReset_TestOrderNumberRange
# Test if the configured values for the SWReset-ID's are in a valid range (SoftwareReset, SoftReset)
#
# param     $_[0] : configured order list
#           $_[1] : configured asw reset list
#           $_[2] : configured asw softreset list
#           $_[3] : element which should be examined
# return    0xFF  : elements are within valid range
#**************************************************************************************************
sub rba_Reset_TestOrderNumberRange
{
    my $orderList = $_[0];
    my $rstList = $_[1];
    my $softrstList = $_[2];
    my $hashElement = $_[3];
    my $lengthOrderList;
    my $lengthRstList;
    my $lengthSoftRstList;
    my $idFound;
    my $tmpVar;
    my $i;
    my $ret;


    $ret = 0xFF;
    $lengthOrderList = @$orderList;
    $lengthRstList = @$rstList;
    $lengthSoftRstList = @$softrstList;

    for($i = 0; $i < $lengthOrderList; $i++)
    {
        $idFound = 0;
        $tmpVar = $$orderList[$i]->{$$hashElement}->{content};
        $tmpVar = oct $tmpVar if $tmpVar =~ /^0/;
        if($tmpVar < 0x3000)
        {   # value less than smallest softwarereset id
            conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset order configuration: Value for reset id ".
                                         " $$orderList[$i]->{rba_Reset_Order_Id__KEY}->{content}" .
                                         " is less than 0x3000 - current value: $tmpVar");
        }
        else
        {
            if( ($tmpVar >= ($lengthRstList + 0x3000)) && ($tmpVar < 0x4000) )
            {   # value between max number of softwarereset ids and less than smallest softreset id
                conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset order configuration: Value for reset id ".
                                     " $$orderList[$i]->{rba_Reset_Order_Id__KEY}->{content}".
                                     " is outside valid asw reset range - current value: $tmpVar");
            }
            else
            {
                if($tmpVar >= ($lengthSoftRstList + 0x4000))
                {   # value greater than max number of softreset ids
                    conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset order configuration: Value for reset id".
                                                 " $$orderList[$i]->{rba_Reset_Order_Id__KEY}->{content}".
                                                 " is outside valid asw reset and asw soft reset range".
                                                 " - current value: $tmpVar");
                }
                else
                {
                    if( ($tmpVar >=0x3000) && ($tmpVar < ($lengthRstList + 0x3000)) )
                    {
                        foreach (@$rstList)
                        {
                            if( ($_->{rba_Reset_ConfData__KEY}->{content} eq
                                 $$orderList[$i]->{rba_Reset_Order_Id__KEY}->{content}) ||
                                 ($_->{rba_Reset_ConfData__KEY}->{content}."_ORDER" eq
                                 $$orderList[$i]->{rba_Reset_Order_Id__KEY}->{content}) )

                            {
                                $idFound = 1;
                                last;
                            }
                        }
                        if($idFound == 0)
                        {
                            conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset order configuration: Value for ".
                                                      " reset id $$orderList[$i]->{rba_Reset_Order_Id__KEY}->{content}".
                                                      " is an asw reset id value, but it must be a value for asw".
                                                      " softresets within a range of 0x4000 and max number of asw".
                                                      " softresets - current value: $tmpVar");
                        }
                    }
                    else
                    {
                        if( ($tmpVar >=0x4000) && ($tmpVar < ($lengthSoftRstList + 0x4000)) )
                        {
                            foreach (@$softrstList)
                            {
                                if( ($_->{rba_Reset_ConfData__KEY}->{content} eq
                                     $$orderList[$i]->{rba_Reset_Order_Id__KEY}->{content}) ||
                                     ($_->{rba_Reset_ConfData__KEY}->{content}."_ORDER" eq
                                     $$orderList[$i]->{rba_Reset_Order_Id__KEY}->{content}) )
                                {
                                    $idFound = 1;
                                    last;
                                }
                            }
                            if($idFound == 0)
                            {
                                conf_process::Exit(WhoAmI(). ":\n\n# ***ERROR*** rba_Reset order configuration: value ".
                                                  " for reset id $$orderList[$i]->{rba_Reset_Order_Id__KEY}->{content}".
                                                  " is an asw softreset id value, but it must be a value for asw".
                                                  " resets within a range of 0x3000 and max number of asw".
                                                  " resets - current value: $tmpVar");
                            }
                        }
                    }
                }
            }
        }
    }
    return($ret);
}


#**************************************************************************************************
# Subroutine: rba_Reset_TestForMultipleConf
# Test if an element of an array is multiple configured.
#
# param     $_[0] : configured hash
#           $_[1] : element of hash to test
#           $_[2] : index of first found multiple declared element
#           $_[3] : index of second found multiple declared element
# return    0x00 - 0xFE : element of hash which is more than once configured (index in hash)
#           0xFF        : element one time configured
#**************************************************************************************************
sub rba_Reset_TestForMultipleConf
{
    my $configuredList = $_[0];
    my $testElement = $_[1];
    my $arIndex1 = $_[2];
    my $arIndex2 = $_[3];
    my $lengthcList;
    my $ret;
    my $i;
    my $j;
    my $tmpVar1;

    $lengthcList = @$configuredList;

    $ret = 0x00;

    for($i = 0; $i < ($lengthcList-1); $i++)
    {
        for($j = ($i+1); $j < $lengthcList; $j++)
        {
            if( (@$configuredList[$i]->{$$testElement}->{content} eq
                 @$configuredList[$j]->{$$testElement}->{content}) ||
                (@$configuredList[$i]->{$$testElement}->{content} eq
                 @$configuredList[$j]->{$$testElement}->{content}."_ORDER") )
            {
                # same element found -> exit
                $$arIndex1 = $i;
                $$arIndex2 = $j;
                $ret = 0x01;
                last;
            }
        }
        if($ret != 0x00)
        {
            last;
        }
    }
    return($ret);
}


#**************************************************************************************************
# Subroutine: rba_Reset_TestMaxOrderNumber
# Test if the configured values for the SWReset-ID's or SWReset-Grp-ID's are in a valid range.
# (max value).
#
# param     $_[0] : configured ConfData list
#           $_[1] : configured order list
#           $_[2] : element of hash
#           $_[3] : first free SWReset-id value
# return    0x00 - 0xFE : element of hash which is out of valid range
#           0xFF        : elements are within valid range
#**************************************************************************************************
sub rba_Reset_TestMaxOrderNumber
{
    my $confList = $_[0];
    my $orderList = $_[1];
    my $hashElement = $_[2];
    my $firstValue = $_[3];
    my $lengthoList;
    my $maxNumber;
    my $tmpVar;
    my $i;
    my $result;

    $result = 0xFF;
    $maxNumber = @$confList;
    $lengthoList = @$orderList;

    for($i = 0; $i < $lengthoList; $i++)
    {
        $tmpVar = $$orderList[$i]->{$$hashElement}->{content};
        $tmpVar = oct $tmpVar if $tmpVar =~ /^0/;
        $tmpVar -= $firstValue;
        if($tmpVar >= $maxNumber)
        {
            $result = $i;
            last;
        }
    }
    return($result);
}


#**************************************************************************************************
# Subroutine: rba_Reset_SortHashConfData
# Sort the ConfData-Hash. The ID's must be ordered like in reset_order_conf.xml configured. The rest
# of the ID's are only added like given in the hash.
#
# param     $_[0] : configured reset hash
#           $_[1] : hash with reset order
#           $_[2] : offset
# return    none
#**************************************************************************************************
sub rba_Reset_SetOrderNumber
{
    my $confDataHash = $_[0];
    my $orderHash = $_[1];
    my $offset = $_[2];
    my $lengthcdHash;
    my $lengthoHash;
    my $elementHash;
    my $tmpVar;
    my $i;
    my $j;

    $lengthcdHash = @$confDataHash;
    $lengthoHash = @$orderHash;

    #now set user defined order
    for($i = 0; $i < $lengthoHash; $i++)
    {
        for($j = 0; $j < $lengthcdHash; $j++)
        {
            if( ($$confDataHash[$j]->{rba_Reset_ConfData__KEY}->{content} eq $$orderHash[$i]->{rba_Reset_Order_Id__KEY}->{content}) ||
                ($$confDataHash[$j]->{rba_Reset_ConfData__KEY}->{content}."_ORDER" eq $$orderHash[$i]->{rba_Reset_Order_Id__KEY}->{content}) )
            {
                $tmpVar = $$orderHash[$i]->{rba_Reset_Order_Value}->{content};
                $tmpVar = oct $tmpVar if $tmpVar =~ /^0/;
                $tmpVar = $tmpVar - $offset;
                $elementHash = $$confDataHash[$tmpVar];
                $$confDataHash[$tmpVar] = $$confDataHash[$j];
                $$confDataHash[$j] = $elementHash;
                $j = $lengthcdHash;
            }
        }
    }
}

#**************************************************************************************************
# Subroutine: rba_Reset_SortResetGrpIds
# Sort the array of the configured SWReset groups. The ID's must be ordered like in
# reset_order_conf.xml configured. The rest of the ID's are only added like given in the array.
#
# param     $_[0] : configured reset hash
#           $_[1] : hash with reset group order
#           $_[2] : array with configured reset groups
# return    none
#**************************************************************************************************
sub rba_Reset_SortResetGrpIds
{
    my $confDataHash = $_[0];
    my $grpOrderHash = $_[1];
    my $arGrpIds     = $_[2];
    my $lengthcdHash;
    my $lengthgoHash;
    my $lengthGrpArray;
    my $elementHash;
    my $grpMultipleConf;
    my $tmpVar;
    my $i;
    my $j;

    $lengthcdHash = @$confDataHash;
    $lengthgoHash = @$grpOrderHash;
    $lengthGrpArray = @$arGrpIds;

     #now set user defined order
    for($i = 0; $i < $lengthgoHash; $i++)
    {
        for($j = 0; $j < $lengthGrpArray; $j++)
        {
            if($$arGrpIds[$j] eq $$grpOrderHash[$i]->{rba_Reset_GrpOrder_Id__KEY}->{content})
            {
                $tmpVar = $$grpOrderHash[$i]->{rba_Reset_GrpOrder_Value}->{content};
                $tmpVar = oct $tmpVar if $tmpVar =~ /^0/;
                $tmpVar = $tmpVar - 0x0B;
                $elementHash = $$arGrpIds[$tmpVar];
                $$arGrpIds[$tmpVar] = $$arGrpIds[$j];
                $$arGrpIds[$j] = $elementHash;
                $j = $lengthGrpArray;
            }
        }
    }
}

#**************************************************************************************************
# Subroutine: rba_Reset_SortHashLoopCond
#
# param     $_[0] : configured LoopCondition hash
#           $_[1] : hash with LoopCondition order
# return    none
#**************************************************************************************************
sub rba_Reset_SortHashLoopCond
{
    my $loopCondHash = $_[0];
    my $orderHash = $_[1];
    my $lengthlcHash;
    my $lengthoHash;
    my $elementHash;
    my $tmpVar;
    my $i;
    my $j;

    $lengthlcHash = @$loopCondHash;
    $lengthoHash = @$orderHash;

    #now set user defined order
    for($i = 0; $i < $lengthoHash; $i++)
    {
        for($j = 0; $j < $lengthlcHash; $j++)
        {
            if($$loopCondHash[$j]->{rba_Reset_LoopCond__KEY}->{content} eq @$orderHash[$i])
            {
                $elementHash = $$loopCondHash[$i];
                $$loopCondHash[$i] = $$loopCondHash[$j];
                $$loopCondHash[$j] = $elementHash;
                $j = $lengthlcHash;
            }
        }
    }
}



#**************************************************************************************************
# Subroutine: rba_Reset_TestMaxGrpOrderNumber
# Test if the configured values for the SWReset-ID's or SWReset-Grp-ID's are in a valid range.
# (max value).
#
# param     $_[0] : fix group ids
#           $_[1] : configured group ids
#           $_[2] : group order list
#           $_[3] : element of hash
#           $_[4] : first SWResetgrp-id value
# return    0x00 - 0xFE : element of hash which is out of valid range
#           0xFF        : elements are within valid range
#**************************************************************************************************
sub rba_Reset_TestMaxGrpOrderNumber
{
    my $fixGrpIds = $_[0];
    my $confGrpList = $_[1];
    my $orderList = $_[2];
    my $hashElement = $_[3];
    my $firstValue = $_[4];
    my $lengthoList;
    my $maxNumber;
    my $tmpVar;
    my $i;
    my $ret;

    $ret = 0xFF;
    $maxNumber = @$confGrpList + @$fixGrpIds;
    $lengthoList = @$orderList;

    for($i = 0; $i < $lengthoList; $i++)
    {
        $tmpVar = $$orderList[$i]->{$$hashElement}->{content};
        $tmpVar = oct $tmpVar if $tmpVar =~ /^0/;
        $tmpVar -= $firstValue;
        if($tmpVar >= $maxNumber)
        {
            $ret = $i;
            last;
        }
    }
    return($ret);
}

#**************************************************************************************************
# Subroutine: rba_Reset_DoArxmlGen_Stuff
#
#
#
# param     $_[0] : reset stuff
# 			$_[1]: machine type (to distinguish between Jdp and Ifx - enum size)
#			$_[2]: length of extended history buffer
#**************************************************************************************************
sub rba_Reset_DoArxmlGen_Stuff
{
    my $resetStuff_ph = $_[0];
    my $machineType = $_[1];
    my $lengthExtHistBuf = $_[2];
    # variables filled by arxmlgen
    my @ApplDatatypes_a = ();
    my @ImplDatatypes_a = ();
    my @CalParams_a = ();
    my @CompuMethods_a = ();
    my @Measurements_a = ();
    my @ImplDataTypeSubStruct_a = ();
    my @ImplDataTypeSubArrayStruct_a = ();

 # general information required for generation of BswImplementation
    my $displayFormat_s = "%5.1f";
    my $nameComponent_s = 'rba_Reset';
    my $moduleId_s = '255';
    my $componentLongName_s = 'BswLib rba_Reset';
    my $major_version = 3;
    my $minor_version = 0;
    my $patch_version = 0;


  #########################################COMPU-METHODS#################################################
    my @TextTableElements_a = ();

    foreach my $resetSort (sort({($resetStuff_ph->{$a}{val} <=> $resetStuff_ph->{$b}{val})}
                         keys(%$resetStuff_ph)))
    {
        push @TextTableElements_a,
        {
            'rba_ArxmlGen_CompuMethodTextEntry__KEY' 	=> {'content' => $resetStuff_ph->{$resetSort}{id} },
            'rba_ArxmlGen_CompuMethodTEIntVal'       	=> {'content' => $resetStuff_ph->{$resetSort}{val} },
            'rba_ArxmlGen_CompuMethodTENumVals'      	=> {'content' => 1 },
            'rba_ArxmlGen_CompuMethodTEText'         	=> {'content' => $resetStuff_ph->{$resetSort}{id} }
        };
    }


    push @CompuMethods_a,
    {
        'rba_ArxmlGen_CompuMethod__KEY'     		=> {'content' => 'rba_Reset_Id_ten'},
        'rba_ArxmlGen_CompuMethodCategory'  		=> {'content' => 'TextTable'},
        'rba_ArxmlGen_CompuMethodLongName'  		=> {'content' => 'CompuMethod for the Reset Ids'},
        'rba_ArxmlGen_CompuMethodTextEntry' 		=> \@TextTableElements_a
    };


#########################################APPLICATIONDATATYPES#################################################
    my $dataTypeName_s;
    my @ImplDataTypeSubArray_a = ();



#    if($machineType eq "IFX")  # TODO: machinetype abhängige unterscheidung für enum größe
##############################################################################################################
# Calibration parameter: rba_Reset_rstHistBuf_C
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_Reset_ApplType_u8'},
        'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
        'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'uint8 as an application data type (defined via ECUC values, using platform impl. data type)'},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'},
    };
    push @CalParams_a,
    {
        'rba_ArxmlGen_CalParam__KEY'              => {'content' => 'rba_Reset_rstHistBuf_C'},
        'rba_ArxmlGen_CalParamCategory'           => {'content' => 'Simple'},
        'rba_ArxmlGen_CalParamDispFormat'         => {'content' => $displayFormat_s},
        'rba_ArxmlGen_CalParamInitValue'          => {'content' => '0'},
        'rba_ArxmlGen_CalParamLongName'           => {'content' => 'calibration label to reset the reset history buffer'},
        'rba_ArxmlGen_CalParamAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
        'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_ApplType_u8'},
    };
##############################################################################################################
# Calibration parameter: rba_Reset_rstExtHistBuf_C
    push @CalParams_a,
    {
        'rba_ArxmlGen_CalParam__KEY'              => {'content' => 'rba_Reset_rstExtHistBuf_C'},
        'rba_ArxmlGen_CalParamCategory'           => {'content' => 'Simple'},
        'rba_ArxmlGen_CalParamDispFormat'         => {'content' => $displayFormat_s},
        'rba_ArxmlGen_CalParamInitValue'          => {'content' => '0'},
        'rba_ArxmlGen_CalParamLongName'           => {'content' => 'calibration label to reset the extended reset history buffer'},
        'rba_ArxmlGen_CalParamAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
        'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_ApplType_u8'},
    };
##############################################################################################################
# Calibration parameter: rba_Reset_xGrpId_C
    push @CalParams_a,
    {
        'rba_ArxmlGen_CalParam__KEY'              => {'content' => 'rba_Reset_xGrpId_C'},
        'rba_ArxmlGen_CalParamCategory'           => {'content' => 'Simple'},
        'rba_ArxmlGen_CalParamDispFormat'         => {'content' => $displayFormat_s},
        'rba_ArxmlGen_CalParamInitValue'          => {'content' => '0'},
        'rba_ArxmlGen_CalParamLongName'           => {'content' => 'calibration label for setting the reset group for triggering a reset'},
        'rba_ArxmlGen_CalParamAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
        'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_ApplType_u8'},
    };
##############################################################################################################
# Calibration parameter: rba_Reset_xTrgId_C
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_Reset_ApplType_u16'},
        'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.1f'},
        'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'uint16 as an application data type (defined via ECUC values, using platform impl. data type)'},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'},
    };
    push @CalParams_a,
    {
        'rba_ArxmlGen_CalParam__KEY'              => {'content' => 'rba_Reset_xTrgId_C'},
        'rba_ArxmlGen_CalParamCategory'           => {'content' => 'Simple'},
        'rba_ArxmlGen_CalParamDispFormat'         => {'content' => $displayFormat_s},
        'rba_ArxmlGen_CalParamInitValue'          => {'content' => '0'},
        'rba_ArxmlGen_CalParamLongName'           => {'content' => 'calibration label for triggering a reset'},
        'rba_ArxmlGen_CalParamAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
        'rba_ArxmlGen_CalParamApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_ApplType_u16'},
    };
##############################################################################################################
# Measurement parameter: rba_Reset_ApplEnv_st
#struct rba_Reset_ApplEnv_st
#{
#    uint64_reset TiStampCurr_u64;  -> not for INCA                            /* timestamp of current SoftwareReset */
#    uint32 Loc_u32;                                                       /* location where the reset was triggered */
#    uint32 UserValue_u32;                                            /* user defined vaule, free for individual use */
#    rba_Reset_Id_ten Id_en;                                                                             /* reset id */
#    rba_Reset_Grp_ten  Grp_en;                                                                    /* reset group id */
#    uint8  CntrRst_u8;                                       /* count the number of reset since last power on reset */
#};
    if($machineType eq "IFX")
    {
        push @ImplDatatypes_a,
        {
            'rba_ArxmlGen_ImplDataType__KEY'    => {'content' => 'rba_Reset_ApplEnv_ImplType_tst'},
            'rba_ArxmlGen_ImplDataTypeCategory' => {'content' => 'Struct'},
            'rba_ArxmlGen_ImplDataTypeLongName' => {'content' => 'structure implementation data type'},
            'rba_ArxmlGen_ImplDataTypeSub'      => [
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'Loc_u32' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32' }
                                                },
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'UserValue_u32' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32' }
                                                },
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'Id_en' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16' }
                                                },
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'Grp_en' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8' }
                                                },
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'CntrRst_u8' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8' }
                                                }
                                               ]
        };
    }
    else
    {
        push @ImplDatatypes_a,
        {
            'rba_ArxmlGen_ImplDataType__KEY'    => {'content' => 'rba_Reset_ApplEnv_ImplType_tst'},
            'rba_ArxmlGen_ImplDataTypeCategory' => {'content' => 'Struct'},
            'rba_ArxmlGen_ImplDataTypeLongName' => {'content' => 'structure implementation data type'},
            'rba_ArxmlGen_ImplDataTypeSub'      => [
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'Loc_u32' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32' }
                                                },
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'UserValue_u32' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32' }
                                                },
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'Id_en' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32' }
                                                },
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'Grp_en' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32' }
                                                },
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'CntrRst_u8' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8' }
                                                }
                                               ]

        };
    }
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'Loc_u32'},
        'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
        'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'location where the reset was triggered'},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'}
    };
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'UserValue_u32'},
        'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
        'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'user defined value, free for individual use'},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'}
    };
    if($machineType eq "IFX")
    {
        push @ApplDatatypes_a,
        {
            'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'Id_en'},
            'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => '%5.0f'},
            'rba_ArxmlGen_ApplDataTypeLongName'          => {'content' => 'current reset id'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_Id_ten'},
            'rba_ArxmlGen_ApplDataTypeImplRef'           => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
        },
        {
            'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'Grp_en'},
            'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
            'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'current reset group id'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
            'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
        };
    }
    else
    {
        push @ApplDatatypes_a,
        {
            'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'Id_en'},
            'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => '%5.0f'},
            'rba_ArxmlGen_ApplDataTypeLongName'          => {'content' => 'current reset id'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_Id_ten'},
            'rba_ArxmlGen_ApplDataTypeImplRef'           => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'}
        },
        {
            'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'Grp_en'},
            'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
            'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'current reset group id'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
            'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'}
        };
    }
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'CntrRst_u8'},
        'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
        'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'count the number of reset since last power on reset'},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
    };
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'      => {'content' => 'rba_Reset_ApplEnv_ApplType_st'},
        'rba_ArxmlGen_ApplDataTypeCategory'   => {'content' => 'Struct'},
        'rba_ArxmlGen_ApplDataTypeLongName'   => {'content' => 'structure application data type'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_ApplEnv_ImplType_tst'},
        'rba_ArxmlGen_ApplDataTypeSub'        => [
                                                    {
                                                        'rba_ArxmlGen_ApplDataTypeSub__KEY'  => {'content' => 'Loc_u32' },
                                                        'rba_ArxmlGen_ApplDataTypeSubOwnRef' => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/Loc_u32"}
                                                    },
                                                    {
                                                        'rba_ArxmlGen_ApplDataTypeSub__KEY'  => {'content' => 'UserValue_u32' },
                                                        'rba_ArxmlGen_ApplDataTypeSubOwnRef' => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/UserValue_u32"}
                                                    },
                                                    {
                                                        'rba_ArxmlGen_ApplDataTypeSub__KEY'  => {'content' => 'Id_en' },
                                                        'rba_ArxmlGen_ApplDataTypeSubOwnRef' => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/Id_en"}
                                                    },
                                                    {
                                                        'rba_ArxmlGen_ApplDataTypeSub__KEY'  => {'content' => 'Grp_en' },
                                                        'rba_ArxmlGen_ApplDataTypeSubOwnRef' => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/Grp_en"}
                                                    },
                                                    {
                                                        'rba_ArxmlGen_ApplDataTypeSub__KEY'  => {'content' => 'CntrRst_u8' },
                                                        'rba_ArxmlGen_ApplDataTypeSubOwnRef' => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/CntrRst_u8"}
                                                    }
                                                 ]
    };
    push @Measurements_a,
    {
        'rba_ArxmlGen_Measurement__KEY'       => {'content' => 'rba_Reset_ApplEnv_st'},
        'rba_ArxmlGen_MeasCategory'           => {'content' => 'Struct'},
        'rba_ArxmlGen_MeasDispFormat'         => {'content' => $displayFormat_s},
        'rba_ArxmlGen_MeasLongName'           => {'content' => 'reset application environment'},
        'rba_ArxmlGen_MeasAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
        'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_ApplEnv_ApplType_st'},
    };
##############################################################################################################
# Measurement parameter: rba_Reset_HistBuf_a
    if($machineType eq "IFX")
    {
        push @ImplDataTypeSubArray_a,
        {
            'rba_ArxmlGen_ImplDataTypeSub__KEY'    => {'content' => 'rba_Reset_HistBuf_a_Impl' },
            'rba_ArxmlGen_ImplDataTypeSubRef'      => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16' }
        };
    }
    else
    {
        push @ImplDataTypeSubArray_a,
        {
            'rba_ArxmlGen_ImplDataTypeSub__KEY'    => {'content' => 'rba_Reset_HistBuf_a_Impl' },
            'rba_ArxmlGen_ImplDataTypeSubRef'      => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32' }
        };
    }
    push @ImplDatatypes_a,
    {
        'rba_ArxmlGen_ImplDataType__KEY'       => {'content' => 'rba_Reset_HistBuf_ImplType_aten'},
        'rba_ArxmlGen_ImplDataTypeCategory'    => {'content' => 'Array'},
        'rba_ArxmlGen_ImplDataTypeLongName'    => {'content' => 'reset history buffer'},
        'rba_ArxmlGen_ImplDataTypeNumElements' => {'content' => '8'},
        'rba_ArxmlGen_ImplDataTypeSub'         => \@ImplDataTypeSubArray_a
    };
    if($machineType eq "IFX")
    {
        push @ApplDatatypes_a,
        {
            'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_Reset_HistBuf_ApplType_ten'},
            'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => '%5.0f'},
            'rba_ArxmlGen_ApplDataTypeLongName'          => {'content' => 'reset id'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_Id_ten'},
            'rba_ArxmlGen_ApplDataTypeImplRef'           => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'},
        };
    }
    else
    {
        push @ApplDatatypes_a,
        {
            'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_Reset_HistBuf_ApplType_ten'},
            'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => '%5.0f'},
            'rba_ArxmlGen_ApplDataTypeLongName'          => {'content' => 'reset id'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_Id_ten'},
            'rba_ArxmlGen_ApplDataTypeImplRef'           => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'},
        };
    }
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_Reset_HistBuf_ApplType_aten'},
        'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Array'},
        'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'reset history buffer'},
        'rba_ArxmlGen_ApplDataTypeNumElements'    => {'content' => '8'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'     => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_HistBuf_ImplType_aten'},
        'rba_ArxmlGen_ApplDataTypeSub'            =>
        {
            'rba_ArxmlGen_ApplDataTypeSub__KEY'   => {'content' => 'rba_Reset_HistBuf_ApplType_ten'},
            'rba_ArxmlGen_ApplDataTypeSubOwnRef'  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_HistBuf_ApplType_ten'},
        },
    };
    push @Measurements_a,
    {
        'rba_ArxmlGen_Measurement__KEY'       => {'content' => 'rba_Reset_HistBuf_a'},
        'rba_ArxmlGen_MeasCategory'           => {'content' => 'Array'},
        'rba_ArxmlGen_MeasDispFormat'         => {'content' => $displayFormat_s},
        'rba_ArxmlGen_MeasLongName'           => {'content' => 'reset history buffer'},
        'rba_ArxmlGen_MeasAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
        'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_HistBuf_ApplType_aten'},
    };
##############################################################################################################
# Measurement parameter: rba_Reset_ExtHistBuf_a
#typedef struct
#{
#    rba_Reset_Id_ten    ResetId_en;                                                                     /* reset id */
#    uint16              Cntr_u16;                                              /* count the number special reset id */
#    uint32              Addr_u32;                                             /* location where reset was triggered */
#}rba_Reset_ExtHistBuf_tst;
#rba_Reset_ExtHistBuf_tst rba_Reset_ExtHistBuf_ast[RBA_RESET_EXTHISTBUF_SIZE];
    if($machineType eq "IFX")
    {
        push @ImplDatatypes_a,
        {
            'rba_ArxmlGen_ImplDataType__KEY'    => {'content' => 'rba_Reset_ExtHistBuf_ImplType_tst'},
            'rba_ArxmlGen_ImplDataTypeCategory' => {'content' => 'Struct'},
            'rba_ArxmlGen_ImplDataTypeLongName' => {'content' => 'structure implementation data type'},
             'rba_ArxmlGen_ImplDataTypeSub'      => [
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'ResetId_en' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16' }
                                                },
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'Cntr_u16' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16' }
                                                },
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'Addr_u32' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32' }
                                                }
                                               ]
        };
    }
    else
    {
        push @ImplDatatypes_a,
        {
            'rba_ArxmlGen_ImplDataType__KEY'    => {'content' => 'rba_Reset_ExtHistBuf_ImplType_tst'},
            'rba_ArxmlGen_ImplDataTypeCategory' => {'content' => 'Struct'},
            'rba_ArxmlGen_ImplDataTypeLongName' => {'content' => 'structure implementation data type'},
            'rba_ArxmlGen_ImplDataTypeSub'      => [
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'ResetId_en' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32' }
                                                },
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'Cntr_u16' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16' }
                                                },
                                                {
                                                    'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'Addr_u32' },
                                                    'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32' }
                                                }
                                               ]
        };
    }
    push @ImplDatatypes_a,
    {
        'rba_ArxmlGen_ImplDataType__KEY'       => {'content' => 'rba_Reset_ExtHistBuf_ImplType_ast'},
        'rba_ArxmlGen_ImplDataTypeCategory'    => {'content' => 'Array'},
        'rba_ArxmlGen_ImplDataTypeLongName'    => {'content' => 'extended reset history buffer'},
        'rba_ArxmlGen_ImplDataTypeNumElements' => {'content' => $lengthExtHistBuf},
        'rba_ArxmlGen_ImplDataTypeSub'         => {
                                                      'rba_ArxmlGen_ImplDataTypeSub__KEY' => {'content' => 'rba_Reset_ExtHistBuf_ImplType_st' },
                                                      'rba_ArxmlGen_ImplDataTypeSubRef'   => {'content' => '/RB/RBA/rba_Reset/ImplementationDataTypes/rba_Reset_ExtHistBuf_ImplType_tst' }
                                                  }

    };
    if($machineType eq "IFX")
    {
        push @ApplDatatypes_a,
        {
            'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'ResetId_en'},
            'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => '%5.0f'},
            'rba_ArxmlGen_ApplDataTypeLongName'          => {'content' => 'reset id'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_Id_ten'},
            'rba_ArxmlGen_ApplDataTypeImplRef'           => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
        };
    }
    else
    {
        push @ApplDatatypes_a,
        {
            'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'ResetId_en'},
            'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
            'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => '%5.0f'},
            'rba_ArxmlGen_ApplDataTypeLongName'          => {'content' => 'reset id'},
            'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_Id_ten'},
            'rba_ArxmlGen_ApplDataTypeImplRef'           => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'}
        };
    }
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'Cntr_u16'},
        'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
        'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'number of corresponding resets'},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
    };
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'Addr_u32'},
        'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'     => {'content' => '%5.0f'},
        'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'last address where this reset was triggered'},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' => {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplRef'        => {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'}
    };
   push @ApplDatatypes_a,
   {
       'rba_ArxmlGen_ApplDataType__KEY'      => {'content' => 'rba_Reset_ExtHistBuf_ApplType_st'},
       'rba_ArxmlGen_ApplDataTypeCategory'   => {'content' => 'Struct'},
       'rba_ArxmlGen_ApplDataTypeLongName'   => {'content' => 'structure for extended reset history buffer'},
       'rba_ArxmlGen_ApplDataTypeImplOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_ExtHistBuf_ImplType_tst'},
       'rba_ArxmlGen_ApplDataTypeSub'        => [
                                                    {
                                                        'rba_ArxmlGen_ApplDataTypeSub__KEY'  => {'content' => 'ResetId_en' },
                                                        'rba_ArxmlGen_ApplDataTypeSubOwnRef' => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/ResetId_en"}
                                                    },
                                                    {
                                                        'rba_ArxmlGen_ApplDataTypeSub__KEY'  => {'content' => 'Cntr_u16' },
                                                        'rba_ArxmlGen_ApplDataTypeSubOwnRef' => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/Cntr_u16"}
                                                    },
                                                    {
                                                        'rba_ArxmlGen_ApplDataTypeSub__KEY'  => {'content' => 'Addr_u32' },
                                                        'rba_ArxmlGen_ApplDataTypeSubOwnRef' => {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/Addr_u32"}
                                                    }
                                                ]
   },
   {
       'rba_ArxmlGen_ApplDataType__KEY'          => {'content' => 'rba_Reset_ExtHistBuf_ApplType_ast'},
       'rba_ArxmlGen_ApplDataTypeCategory'       => {'content' => 'Array'},
       'rba_ArxmlGen_ApplDataTypeLongName'       => {'content' => 'extended reset history buffer'},
       'rba_ArxmlGen_ApplDataTypeNumElements'    => {'content' => $lengthExtHistBuf},
       'rba_ArxmlGen_ApplDataTypeImplOwnRef'     => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_ExtHistBuf_ImplType_ast'},
       'rba_ArxmlGen_ApplDataTypeSub'            =>
       {
           'rba_ArxmlGen_ApplDataTypeSub__KEY'   => {'content' => 'rba_Reset_ExtHistBuf_ApplType_u16'},
           'rba_ArxmlGen_ApplDataTypeSubOwnRef'  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_ExtHistBuf_ApplType_st'},
       },
    };
    push @Measurements_a,
    {
        'rba_ArxmlGen_Measurement__KEY'       => {'content' => 'rba_Reset_ExtHistBuf_ast'},
        'rba_ArxmlGen_MeasCategory'           => {'content' => 'Array'},
        'rba_ArxmlGen_MeasDispFormat'         => {'content' => $displayFormat_s},
        'rba_ArxmlGen_MeasLongName'           => {'content' => 'extended Reset history buffer'},
        'rba_ArxmlGen_MeasAddrMethodRef'      => {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/INTERNAL_VAR_CLEARED'},
        'rba_ArxmlGen_MeasApplDataTypeOwnRef' => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/rba_Reset/rba_Reset_ExtHistBuf_ApplType_ast'},
    };
##############################################################################################################


# pushing to arxmlgen which will generate a BSWMD file <moduleName>_Cfg_BSWMD.arxml
    my $arxmlGenFileVersion_s = "4.0.2";
    conf_process::Push(
        $nameComponent_s,
        ['rba_ArxmlGen'],
        {
            'rba_ArxmlGen__KEY'  => {'content' => 'rba_ArxmlGen'},
            'rba_ArxmlGen_Comp' =>
            {
                'rba_ArxmlGen_Comp__KEY'          => {'content' => $nameComponent_s},
                'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
                'rba_ArxmlGen_CompId'             => {'content' => $moduleId_s},
                'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'true'},
                'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
                'rba_ArxmlGen_CompLongName'       => {'content' => $componentLongName_s},
                'rba_ArxmlGen_CompVersionAr'      => {'content' => $arxmlGenFileVersion_s},
                'rba_ArxmlGen_CompVersionSw'      => {'content' => $major_version . "." . $minor_version . "." . $patch_version},
                'rba_ArxmlGen_ApplDataType'       => \@ApplDatatypes_a,
                'rba_ArxmlGen_CalParam'           => \@CalParams_a,
                'rba_ArxmlGen_Measurement'        => \@Measurements_a,
                'rba_ArxmlGen_CompuMethod'        => \@CompuMethods_a,
                'rba_ArxmlGen_ImplDataType'	      => \@ImplDatatypes_a
            },
        },
        '/RB/RBA/rba_ArxmlGen/EcucModuleDefs' );
}


#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    # ToDo since BCT does not print the path to file where the error occured it might be usefull to have the full path available here
    #use File::Basename;
    # return name of component file
    #return basename(__FILE__)
    return __FILE__;
}


#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}


