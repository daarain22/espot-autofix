#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, 2010 Robert Bosch GmbH. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:$
# $Namespace_:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
#**********************************************************************************************************************
#</BASDKey>

package rba_BootCtrl_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;
use Math::BigInt;

my $HexString = "NoData";
my @HexData = ();
my %BootCtrlCfg_h;
my $BootCtrl_CpuType;
my $BootCtrl_CpuDev;
my $BootCtrl_CpuFam;

# Configuration of cpu frequencies to corresponding cpu types
my %BootCtrlCpuConf =
(
    #-------------------------------------------------------------------------------------------------------------------
    # IFX

    MCU_RB_IFX_UC1_DEV2_B => {
                       Freq         =>
                                       {
                                           cpufreq      =>   ["200", "270", "300"],
                                           Supported    =>   ["yes", "no",  "no"],
                                           FreqDefines  =>
                                           {
                                                F_CPU0           =>   ["200000", "270000", "300000"],
                                                F_CPU1           =>   ["200000", "270000", "300000"],
                                                F_PLL            =>   ["200000", "270000", "300000"],
                                                F_PLL_ERAY       =>   ["80000", "270000", "300000"],
                                                F_SPB            =>   ["100000", "135000", "150000"],
                                                F_MAX            =>   ["200000", "135000", "150000"],
                                                F_FSI            =>   ["100000", "135000", "150000"],
                                                F_FSI2           =>   ["200000", "135000", "150000"],
                                                F_SRI            =>   ["200000", "135000", "150000"],
                                                F_BAUD1          =>   ["20000",  "135000", "150000"],
                                                F_BAUD2          =>   ["40000",  "135000", "150000"],
                                                F_ERAY           =>   ["80000",  "135000", "150000"],
                                                F_GTM            =>   ["100000", "135000", "150000"],
                                                F_STM            =>   ["100000", "135000", "150000"],
                                                F_MCU_SYSTIMER   =>   ["100000", "135000", "150000"],
                                                F_ETH            =>   ["100000", "135000", "150000"],
                                                F_ASCLINF        =>   ["100000", "135000", "150000"],
                                                F_ASCLINS        =>   ["20000",  "135000", "150000"]
                                           }
                                       },
                       HexFile      =>   "rba_bootctrl_ifx_dev2_b.hxt",
                       MemDef       =>
                                       {
                                           ElfStartAdr           =>   0x80000198
                                       }
                   },
    MCU_RB_IFX_UC1_DEV3_C => {
                       Freq         =>
                                       {
                                           cpufreq      =>   ["200", "270", "300"],
                                           Supported    =>   ["yes", "no",  "no"],
                                           FreqDefines  =>
                                           {
                                                F_CPU0           =>   ["200000", "270000", "300000"],
                                                F_CPU1           =>   ["200000", "270000", "300000"],
                                                F_CPU2           =>   ["200000", "270000", "300000"],
                                                F_PLL            =>   ["200000", "270000", "300000"],
                                                F_PLL_ERAY       =>   ["80000", "270000", "300000"],
                                                F_SPB            =>   ["100000", "135000", "150000"],
                                                F_MAX            =>   ["200000", "135000", "150000"],
                                                F_FSI            =>   ["100000", "135000", "150000"],
                                                F_FSI2           =>   ["200000", "135000", "150000"],
                                                F_SRI            =>   ["200000", "135000", "150000"],
                                                F_BAUD1          =>   ["20000",  "135000", "150000"],
                                                F_BAUD2          =>   ["40000",  "135000", "150000"],
                                                F_ERAY           =>   ["80000",  "135000", "150000"],
                                                F_GTM            =>   ["100000", "135000", "150000"],
                                                F_STM            =>   ["100000", "135000", "150000"],
                                                F_MCU_SYSTIMER   =>   ["100000", "135000", "150000"],
                                                F_ETH            =>   ["100000", "135000", "150000"],
                                                F_ASCLINF        =>   ["100000", "135000", "150000"],
                                                F_ASCLINS        =>   ["20000",  "135000", "150000"]
                                           }
                                       },
                       HexFile      =>   "rba_bootctrl_ifx_dev3_c.hxt",
                       MemDef       =>
                                       {
                                           ElfStartAdr           =>   0x80000198
                                       }
                   },
    MCU_RB_IFX_UC1_DEV3_D => {
                       Freq         =>
                                       {
                                           cpufreq      =>   ["200", "270", "300"],
                                           Supported    =>   ["yes", "no",  "no"],
                                           FreqDefines  =>
                                           {
                                                F_CPU0           =>   ["200000", "270000", "300000"],
                                                F_CPU1           =>   ["200000", "270000", "300000"],
                                                F_CPU2           =>   ["200000", "270000", "300000"],
                                                F_PLL            =>   ["200000", "270000", "300000"],
                                                F_PLL_ERAY       =>   ["80000", "270000", "300000"],
                                                F_SPB            =>   ["100000", "135000", "150000"],
                                                F_MAX            =>   ["200000", "135000", "150000"],
                                                F_FSI            =>   ["100000", "135000", "150000"],
                                                F_FSI2           =>   ["200000", "135000", "150000"],
                                                F_SRI            =>   ["200000", "135000", "150000"],
                                                F_BAUD1          =>   ["20000",  "135000", "150000"],
                                                F_BAUD2          =>   ["40000",  "135000", "150000"],
                                                F_ERAY           =>   ["80000",  "135000", "150000"],
                                                F_GTM            =>   ["100000", "135000", "150000"],
                                                F_STM            =>   ["100000", "135000", "150000"],
                                                F_MCU_SYSTIMER   =>   ["100000", "135000", "150000"],
                                                F_ETH            =>   ["100000", "135000", "150000"],
                                                F_ASCLINF        =>   ["100000", "135000", "150000"],
                                                F_ASCLINS        =>   ["20000",  "135000", "150000"]
                                           }
                                       },
                       HexFile      =>   "rba_bootctrl_ifx_dev3_c.hxt",
                       MemDef       =>
                                       {
                                           ElfStartAdr           =>   0x80000198
                                       }
                   },
    MCU_RB_IFX_UC1_DEV4_B => {
                       Freq         =>
                                       {
                                           cpufreq      =>   ["200", "270", "300"],
                                           Supported    =>   ["yes", "no",  "no"],
                                           FreqDefines  =>
                                           {
                                                F_CPU0           =>   ["200000", "270000", "300000"],
                                                F_CPU1           =>   ["300000", "270000", "300000"],
                                                F_CPU2           =>   ["300000", "270000", "300000"],
                                                F_PLL            =>   ["300000", "270000", "300000"],
                                                F_PLL_ERAY       =>   ["80000", "270000", "300000"],
                                                F_SPB            =>   ["100000", "135000", "150000"],
                                                F_MAX            =>   ["300000", "135000", "150000"],
                                                F_FSI            =>   ["100000", "135000", "150000"],
                                                F_FSI2           =>   ["300000", "135000", "150000"],
                                                F_SRI            =>   ["300000", "135000", "150000"],
                                                F_BAUD1          =>   ["20000",  "135000", "150000"],
                                                F_BAUD2          =>   ["100000",  "135000", "150000"],
                                                F_ERAY           =>   ["80000",  "135000", "150000"],
                                                F_GTM            =>   ["100000", "135000", "150000"],
                                                F_STM            =>   ["100000", "135000", "150000"],
                                                F_MCU_SYSTIMER   =>   ["100000", "135000", "150000"],
                                                F_ETH            =>   ["100000", "135000", "150000"],
                                                F_ASCLINF        =>   ["100000", "135000", "150000"],
                                                F_ASCLINS        =>   ["20000",  "135000", "150000"]
                                           }
                                       },
                       HexFile      =>   "rba_bootctrl_ifx_dev4_b.hxt",
                       MemDef       =>
                                       {
                                           ElfStartAdr           =>   0x80000198
                                       }
                   },

    #-------------------------------------------------------------------------------------------------------------------
    # JDP

    MCU_RB_JDP_UC1_DEV2_C2 => {
                       Freq         =>
                                       {
                                           cpufreq      =>   ["160", "270", "300"],
                                           Supported    =>   ["yes", "no",  "no"],
                                           speed        =>   ["1",   "2",   "00"],
                                           FreqDefines  =>
                                           {
                                                F_CPU0           =>   ["80000",  "270000", "300000"],
                                                F_CPU1           =>   ["160000", "270000", "300000"],
                                                F_PLL0           =>   ["400000", "270000", "300000"],
                                                F_PLL1           =>   ["160000", "270000", "300000"],
                                                F_STM            =>   ["40000",  "135000", "150000"],
                                                F_GTM            =>   ["80000",  "135000", "150000"],
                                                F_PER_CLK        =>   ["80000",  "135000", "150000"],
                                                F_MCU_SYSTIMER   =>   ["80000",  "135000", "150000"],
                                                F_DSPI_CLK0      =>   ["80000",  "135000", "150000"],
                                                F_DSPI_CLK1      =>   ["80000",  "135000", "150000"],
                                                F_LIN_CLK        =>   ["80000",  "135000", "150000"],
                                                F_SD_CLK         =>   ["16000",  "135000", "150000"],
                                                F_SAR_CLK        =>   ["14286",  "135000", "150000"],
                                                F_SXBAR_CLK      =>   ["80000",  "135000", "150000"],
                                                F_FXBAR_CLK      =>   ["160000", "135000", "150000"],
                                                F_PBRIDGE_A      =>   ["40000",  "135000", "150000"],
                                                F_PBRIDGE_B      =>   ["40000",  "135000", "150000"],
                                                F_SYSCLK0        =>   ["0", "0", "0"],
                                                F_SYSCLK1        =>   ["0", "0", "0"],
                                                F_M_CAN          =>   ["20000",  "135000", "150000"],
                                                F_FRAY_CLK       =>   ["80000",  "135000", "150000"],
                                                F_SENT_CLK       =>   ["40000",  "135000", "150000"]
                                           }
                                       },
                       HexFile      =>   "rba_bootctrl_jdp_dev2_c2.hxt",
                       MemDef       =>
                                       {
                                           BootType              =>   "Intern",
                                           ElfStartAdr           =>   0x08FC0198
                                       }
                   },
    MCU_RB_JDP_UC1_DEV3_C2 => {
                       Freq         =>
                                       {
                                           cpufreq      =>   ["200", "270", "300"],
                                           Supported    =>   ["yes", "no",  "no"],
                                           speed        =>   ["1",   "2",   "00"],
                                           FreqDefines  =>
                                           {
                                                F_CPU0           =>   ["200000", "270000", "300000"],
                                                F_CPU1           =>   ["200000", "270000", "300000"],
                                                F_CPU2           =>   ["200000", "270000", "300000"],
                                                F_PLL0           =>   ["80000",  "270000", "300000"],
                                                F_PLL1           =>   ["200000", "270000", "300000"],
                                                F_STM            =>   ["50000",  "135000", "150000"],
                                                F_GTM            =>   ["80000",  "135000", "150000"],
                                                F_PER_CLK        =>   ["80000",  "135000", "150000"],
                                                F_MCU_SYSTIMER   =>   ["80000",  "135000", "150000"],
                                                F_DSPI_CLK0      =>   ["80000",  "135000", "150000"], # ToDo: Should be 100MHz but requires change in Target Init
                                                F_DSPI_CLK1      =>   ["80000",  "135000", "150000"],
                                                F_LIN_CLK        =>   ["80000",  "135000", "150000"],
                                                F_SD_CLK         =>   ["16000",  "135000", "150000"],
                                                F_SAR_CLK        =>   ["14286",  "135000", "150000"],
                                                F_SXBAR_CLK      =>   ["100000", "135000", "150000"],
                                                F_FXBAR_CLK      =>   ["200000", "135000", "150000"],
                                                F_PBRIDGE_A      =>   ["50000",  "135000", "150000"],
                                                F_PBRIDGE_B      =>   ["50000",  "135000", "150000"],
                                                F_SYSCLK0        =>   ["0", "0", "0"],
                                                F_SYSCLK1        =>   ["0", "0", "0"],
                                                F_M_CAN          =>   ["40000",  "135000", "150000"],
                                                F_FRAY_CLK       =>   ["80000",  "135000", "150000"],
                                                F_SENT_CLK       =>   ["80000",  "135000", "150000"]
                                           }
                                       },
                       HexFile      =>   "rba_bootctrl_jdp_dev3_c2.hxt",
                       MemDef       =>
                                       {
                                           BootType              =>   "Intern",
                                           ElfStartAdr           =>   0x08FC0198
                                       }
                   },
    MCU_RB_JDP_UC1_DEV4_C2 => {
                       Freq         =>
                                       {
                                           cpufreq      =>   ["200", "270", "300"],
                                           Supported    =>   ["yes", "no",  "no"],
                                           speed        =>   ["1",   "2",   "00"],
                                           FreqDefines  =>
                                           {
                                                F_CPU0           =>   ["200000", "270000", "300000"],
                                                F_CPU1           =>   ["300000", "270000", "300000"],
                                                F_CPU2           =>   ["300000", "270000", "300000"],
                                                F_PLL0           =>   ["400000", "270000", "300000"],
                                                F_PLL1           =>   ["600000", "270000", "300000"],
                                                F_STM            =>   ["50000",  "135000", "150000"],
                                                F_GTM            =>   ["80000",  "135000", "150000"],
                                                F_PER_CLK        =>   ["80000",  "135000", "150000"],
                                                F_MCU_SYSTIMER   =>   ["80000",  "135000", "150000"],
                                                F_DSPI_CLK0      =>   ["100000", "135000", "150000"], # Attention: This value will be patched if config parameter rba_BootCtrlSwitchMSCFreq = NO
                                                F_DSPI_CLK1      =>   ["80000",  "135000", "150000"],
                                                F_LIN_CLK        =>   ["80000",  "135000", "150000"],
                                                F_SAR_CLK        =>   ["14286",  "135000", "150000"],
                                                F_SD_CLK         =>   ["16000",  "135000", "150000"],
                                                F_PBRIDGE_A      =>   ["50000",  "135000", "150000"],
                                                F_PBRIDGE_B      =>   ["50000",  "135000", "150000"],
                                                F_SXBAR_CLK      =>   ["100000", "135000", "150000"],
                                                F_FXBAR_CLK      =>   ["200000", "135000", "150000"],
                                                F_SYSCLK0        =>   ["0", "0", "0"],
                                                F_SYSCLK1        =>   ["0", "0", "0"],
                                                F_M_CAN          =>   ["40000",  "135000", "150000"],
                                                F_FRAY_CLK       =>   ["80000",  "135000", "150000"],
                                                F_SENT_CLK       =>   ["40000",  "135000", "150000"]
                                           }
                                       },
                       HexFile      =>   "rba_bootctrl_jdp_dev4_c2.hxt",
                       MemDef       =>
                                       {
                                           BootType              =>   "Intern",
                                           ElfStartAdr           =>   0x08FC0198
                                       }
                   },

    #-------------------------------------------------------------------------------------------------------------------
    # ST
    MCU_RB_ST_UC1_DEV3PLUS_C1 => {
                       Freq         =>
                                       {
                                           cpufreq      =>   ["200", "270", "300"],
                                           Supported    =>   ["yes", "no",  "no"],
                                           speed        =>   ["1",   "2",   "00"],
                                           FreqDefines  =>
                                           {
                                                F_CPU0           =>   ["200000", "270000", "300000"],
                                                F_CPU1           =>   ["200000", "270000", "300000"],
                                                F_CPU2           =>   ["200000", "270000", "300000"],
                                                F_PLL0           =>   ["400000",  "270000", "300000"],
                                                F_PLL1           =>   ["200000", "270000", "300000"],
                                                F_STM            =>   ["50000",  "135000", "150000"],
                                                F_GTM            =>   ["80000",  "135000", "150000"],
                                                F_PER_CLK        =>   ["80000",  "135000", "150000"],
                                                F_MCU_SYSTIMER   =>   ["80000",  "135000", "150000"],
                                                F_DSPI_CLK0      =>   ["80000",  "135000", "150000"], # ToDo: Should be 100MHz but requires change in Target Init
                                                F_DSPI_CLK1      =>   ["80000",  "135000", "150000"],
                                                F_LIN_CLK        =>   ["80000",  "135000", "150000"],
                                                F_SD_CLK         =>   ["16000",  "135000", "150000"],
                                                F_SAR_CLK        =>   ["14286",  "135000", "150000"],
                                                F_SXBAR_CLK      =>   ["100000", "135000", "150000"],
                                                F_FXBAR_CLK      =>   ["200000", "135000", "150000"],
                                                F_PBRIDGE_A      =>   ["50000",  "135000", "150000"],
                                                F_PBRIDGE_B      =>   ["50000",  "135000", "150000"],
                                                F_SYSCLK0        =>   ["0", "0", "0"],
                                                F_SYSCLK1        =>   ["0", "0", "0"],
                                                F_M_CAN          =>   ["40000",  "135000", "150000"],
                                                F_FRAY_CLK       =>   ["80000",  "135000", "150000"],
                                                F_SENT_CLK       =>   ["40000",  "135000", "150000"]
                                           }
                                       },
                       HexFile      =>   "rba_bootctrl_st_dev3plus_c1.hxt",
                       MemDef       =>
                                       {
                                           BootType              =>   "Intern",
                                           ElfStartAdr           =>   0x08FC0198
                                       }
                   },
);



#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to check configuration
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
    my $dirScripts_s = $_[2];

    my %Clock_h = ();
    my @arrayPostvar_a;
    my $nameAction_s ="Forward";
    require $dirScripts_s . "rba_BootCtrl_Switch.pm";

    # Get the ECUC values for this module
    my $tmpGlobData_h = conf_process::Pop("rba_BootCtrl");

    my $mcu_hr = conf_process::Pop("Mcu");
    $BootCtrl_CpuType = $mcu_hr->{'McuRbCpuInformation'}{'McuRbMachineType'}{'content'};
    $BootCtrl_CpuDev  = $mcu_hr->{'McuRbCpuInformation'}{'McuRbMachineDev'}{'content'};
    $BootCtrl_CpuFam  = $mcu_hr->{'McuRbCpuInformation'}{'McuRbMachineFam'}{'content'};

    #check if configured CpuTypes is supported by BootCtrl
    my $BootCtrlSupported = "";                     # empty leads to confprocess-exit if no supported version is found
    foreach my $CpuType (keys %BootCtrlCpuConf)
    { # check configured version against all versions implemented in script
        if ($BootCtrl_CpuType eq $CpuType)
        {
            $BootCtrlSupported = $BootCtrl_CpuType;
        }
    }

    if ($BootCtrlSupported eq "")
    {
        # abort conf process if configured CpuType is not supported by BootCtrl
        my $ErrorMsg .= "Current version of BootCtrl does not support $BootCtrl_CpuType\n";
        conf_process::Exit($ErrorMsg);
    }

    # Patch module clock for MSC (F_DSPI_CLK0 for DSPI4, DSPI5, DSPI6 used for MSC) to old value (80MHz)
    # -> only do this for JDP device 3 and 4, if the MSC module clock shall not be switched
    if (($BootCtrl_CpuDev eq "MCU_RB_JDP_UC1_DEV3_ALL") || ($BootCtrl_CpuDev eq "MCU_RB_JDP_UC1_DEV4_ALL"))
    {
        if (exists($tmpGlobData_h->{rba_BootCtrlConfig}{rba_BootCtrlSwitchMSCFreq}))
        {
            if($tmpGlobData_h->{rba_BootCtrlConfig}{rba_BootCtrlSwitchMSCFreq}->{content} eq "NO")
            {
                $BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{FreqDefines}{F_DSPI_CLK0} = ["80000", "135000", "150000"];
            }
        }
    }

    # Push of of clock reference points to MCU
    foreach my $ClkCfg_s(sort(keys( %{$BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{FreqDefines}})))
    {
        push(@{$Clock_h{McuClockReferencePoint}},
        {
            McuClockReferencePoint__KEY      => {content => $ClkCfg_s},
            McuClockReferencePointFrequency  => {content => ($BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{FreqDefines}{$ClkCfg_s}[0] * 1000)},
        });
    }

    $Clock_h{McuClockSettingConfig__KEY} = {content => "General"}; # McuClockSettingConfig_0
    $Clock_h{McuClockSettingId}          = {content => 1};

    # Generate clock tree for all post build variants
    @arrayPostvar_a = GetPostBuildVariants();

    foreach my $postBuildVar_s (@arrayPostvar_a) {
        my $McuPostBuildVariant_s = "McuModuleConfiguration".$postBuildVar_s;
        conf_process::Push(
                   "BootCtrl",
                   ["Mcu"],
                   {
                        Mcu__KEY  => {content => "Mcu"},
                        McuModuleConfiguration =>
                        {
                            McuModuleConfiguration__KEY => {content => $McuPostBuildVariant_s},
                            McuClockSettingConfig       => \%Clock_h
                        },
                    },
                    '/AUTOSAR_Mcu/EcucModuleDefs'
        );
    }
}


#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate {
    # Store supplied information
    my $dirSources_s = $_[1][0];
    my $dirHeaders_s = $_[1][1];
    my $dirReport_s  = $_[1][1];
    my $dirScripts_s = $_[2];


    # Create initial log entry
    my $nameAction_s = (caller(0))[3];
    my $name_Report_TemplateFile_s = 'rba_BootCtrl_Report.rt';  # name of template file
    my $name_H_TemplateFile_s    = 'rba_BootCtrl_Cfg.ht';   # name of template file

    require $dirScripts_s . "rba_BootCtrl_Switch.pm";

    conf_process::Log("Starting action \"$nameAction_s\".");

    my $mcu_hr = conf_process::Pop("Mcu");
    $BootCtrl_CpuType = $mcu_hr->{'McuRbCpuInformation'}{'McuRbMachineType'}{'content'};
    $BootCtrl_CpuDev  = $mcu_hr->{'McuRbCpuInformation'}{'McuRbMachineDev'}{'content'};
    $BootCtrl_CpuFam  = $mcu_hr->{'McuRbCpuInformation'}{'McuRbMachineFam'}{'content'};

    # Register the generated files
    conf_process::RegisterDynamicArtifact("rba_BootCtrl_Cfg.h");
    conf_process::RegisterDynamicArtifact("rba_BootCtrl_Report.txt");
    conf_process::RegisterDynamicArtifact("rba_BootCtrl_Cfg.hex");


    # Generate BootCtrl hex template only in case of build of application sw
    if(rba_BootCtrl_Switch->rba_BootCtrl_RunningInBoot() != 0) {
        conf_process::RegisterDynamicArtifact("rba_BootCtrl.hex");
    }

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_BootCtrl');

    # Check configuration and generate a hash, which contains only valid data
    my %ecucGeneral_h = GetGeneral($nameAction_s, $ecuc_ph);

    # Patch module clock for MSC (F_DSPI_CLK0 for DSPI4, DSPI5, DSPI6 used for MSC) to old value (80MHz)
    # -> only do this for JDP device 3 and 4, if the MSC module clock shall not be switched
    if (($BootCtrl_CpuDev eq "MCU_RB_JDP_UC1_DEV3_ALL") || ($BootCtrl_CpuDev eq "MCU_RB_JDP_UC1_DEV4_ALL"))
    {
        if (exists($ecuc_ph->{rba_BootCtrlConfig}{rba_BootCtrlSwitchMSCFreq}))
        {
            if($ecuc_ph->{rba_BootCtrlConfig}{rba_BootCtrlSwitchMSCFreq}->{content} eq "NO")
            {
                $BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{FreqDefines}{F_DSPI_CLK0} = ["80000", "135000", "150000"];
            }
        }
    }

    # Check configuration and generate a hash, which contains only valid data
    my $ecucBootCtrlConfig_pa = GetBootCtrlConfig($nameAction_s, $ecuc_ph);

    # Push informations to other modules
    PushToOtherModules();

    # Generate conf header file
    GenerateCfgH($nameAction_s,  $dirScripts_s, $dirHeaders_s, $ecucBootCtrlConfig_pa, $name_H_TemplateFile_s);

    # Generate hex files data
    GenerateHex($nameAction_s,  $dirScripts_s, $dirSources_s, $ecucBootCtrlConfig_pa);

    # Generate report of BootCtrlCfg
    GenerateReport($nameAction_s,$dirScripts_s, $dirReport_s,  \%ecucGeneral_h, $ecucBootCtrlConfig_pa, $name_Report_TemplateFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# PushToOtherModules: Push informations to other modules
#
# Parameters: none
#----------------------------------------------------------------------------------------------------------------------
sub PushToOtherModules {
    my $PrjStart;
    my $BootCtrl_Start;
    my $BootCtrl_End;

    if ($BootCtrl_CpuFam eq "MCU_RB_IFX_UC1") {
        $PrjStart = "0x80000000";
        $BootCtrl_Start  = "0x80000020";
        $BootCtrl_End    = "0x8000BFFF";
    }
    if ($BootCtrl_CpuFam eq "MCU_RB_JDP_UC1") {
        $PrjStart = "0x08FC0000";
        $BootCtrl_Start  = "0x08FC0020";
        $BootCtrl_End    = "0x08FCBFFF";
    }

    #ba_MemLay_BootCtrl_AdrDataFreezeMailbox
    # Push of BOOTCTRL infoblock only in build of application sw
    if(rba_BootCtrl_Switch->rba_BootCtrl_RunningInBoot() != 0) {
        conf_process::Push(
                "BootCtrl",
                ["rba_MemLay"],
                {
                    rba_MemLay__KEY => {content => "rba_MemLay"},
                    rba_MemLayConfig =>
                    {
                        rba_MemLayConfig__KEY     => {content => "rba_MemLayConfig"},
                        rba_MemLay_Sec  =>
                        {
                                rba_MemLay_Sec__KEY       => {content => "BOOTCTRL",     },
                                rba_MemLay_Begin          => {content => $BootCtrl_Start },
                                rba_MemLay_End            => {content => $BootCtrl_End   },
                                rba_MemLay_ProgType       => {content => "Reserved"      },
                                rba_MemLay_MemType        => {content => "Flash"         },
                        },
                    },
                },
                '/RB/RBA/rba_MemLay/EcucModuleDefs'
        );
    }

#    my $DataFrzAdr = sprintf("0x%X", $BootCtrlCpuConf{$BootCtrl_CpuType}{MemDef}{FixRamStart});
    conf_process::Push(
            "BootCtrl",
            ["rba_MemLay"],
            {
                rba_MemLay__KEY  => {content => "rba_MemLay"},
                rba_MemLayConfig =>
                {
                    rba_MemLayConfig__KEY                    => {content => "rba_MemLayConfig"},
                    rba_MemLay_A2L_Start                     => {content => $PrjStart}
#                    rba_MemLay_BootCtrl_AdrDataFreezeMailbox => {content => $DataFrzAdr},
                },
            },
            '/RB/RBA/rba_MemLay/EcucModuleDefs'
    );
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates the report with Fee configuration
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) FeeGeneral configuration [IN]
# $_[4]: Reference to (already prepared) FeeBlockDescriptor information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{
    # Store supplied information
    my $nameAction_s       = $_[0];
    my $dirSource_s        = $_[1];
    my $dirDestination_s   = $_[2];
    my $ecucGeneral_ph     = $_[3];
    my $ecucBootCtrl_pa    = $_[4];
    my $nameTemplateFile_s = $_[5];

    my $nameGenFile_s      = "rba_BootCtrl_Report.txt";
    my $GeneralConfig = "";
    my $ProjectConfig = "";
    my $ResLen;
    my $value;
    my $str1;
    my $str2;
    my $str3;
    my $str4;
    my $len;

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = '';
    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);
    $GeneralConfig .= "Cpu type:    ".$BootCtrl_CpuType."\n";
    $str1 = FillString("XML Tag", " ", 30);
    $str2 = FillString("Value", " ", 20);
    $str3 = FillString("Description", " ", 60);
    $str4 = FillString("Take Default", " ", 40);

    $ProjectConfig .= "# ".$str1.$str2.$str3.$str4."\n";

    $str1 = FillString("-", "-", 125);
    $ProjectConfig .= "# ".$str1."\n";

    for my $index (0 .. $#{$ecucBootCtrl_pa}) {
        if ($$ecucBootCtrl_pa[$index]{XMLTag} eq "Reserved")  {$ResLen = $$ecucBootCtrl_pa[$index]{DataLen};next;}
        if ($$ecucBootCtrl_pa[$index]{Format} eq "HEX") {
            #$value = "0x".$$ecucBootCtrl_pa[$index]{Value};
            $value = Dez2Hex($$ecucBootCtrl_pa[$index]{Value});
        }
        if (($$ecucBootCtrl_pa[$index]{Format} eq "ASCII") || ($$ecucBootCtrl_pa[$index]{Format} eq "DEZ")){
            $value = ($$ecucBootCtrl_pa[$index]{Value});
        }
        else {
#           $value = $$ecucBootCtrl_pa[$index]{Value};
        }
        $str1 = FillString(($$ecucBootCtrl_pa[$index]{XMLTag}), " ", 30);
        $str2 = FillString($value, " ", 20);
        $str3 = FillString(($$ecucBootCtrl_pa[$index]{Description}), " ", 60);
        $str4 = FillString(($$ecucBootCtrl_pa[$index]{TakeDefault}), " ", 40);

        $ProjectConfig .= "# ".$str1."\t".$str2.$str3.$str4."\n";
    }

    $contentsGenFile_s =~ s/<\/BOOTCTRL_GENERAL_CONFIG\/>/$GeneralConfig/ig;
    $contentsGenFile_s =~ s/<\/BOOTCTRL_PROJECT_CONFIG\/>/$ProjectConfig/ig;

    $contentsGenFile_s .= "\n# Free space in BootCtrlCfg: $ResLen bytes";
    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# FillString: Fills a string with a character.
#
# Parameters:
# $_[0]: String to expand [IN]
# $_[1]: Character for filling [IN]
# $_[2]: Requested length of string [IN]
#----------------------------------------------------------------------------------------------------------------------
sub FillString {
    my ($string, $char, $destlen) = @_;
    my $actlen = length ($string);

    for my $cnt  ($actlen .. $destlen) {
        $string .= $char;
    }
    return $string;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{
    # Store supplied information and declare result hash
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my @result_a;
    my $localData_ph = {};

    # Get the ECUC values
    if (!defined($ecuc_ph)){
        conf_process::Log("Maybe ERROR ($nameAction_s): No BootCtrl-ECU configuration values found!");
    }
    else {
        # Get FeeGeneral information from ECUC values
        my $ecucBootCtrlGeneral_ph = $ecuc_ph->{'rba_BootCtrlGeneral'};
        my $ecucBootCtrlvarConfig_ph = $ecuc_ph->{'rba_BootCtrlVariantECUContainer'};

        if (!defined($ecucBootCtrlGeneral_ph)){
            conf_process::Log("Maybe ERROR ($nameAction_s): No rba_BootCtrlGeneral configuration values found!");
        }else{
            my $config_tag_name = 'rba_BootCtrlDevErrorDetect';
            $localData_ph = {};
            Get_EcucBooleanParamDef($ecucBootCtrlGeneral_ph, $ecucBootCtrlvarConfig_ph, $nameAction_s, $config_tag_name, "boolean", "FALSE", $localData_ph);
            push @result_a, $localData_ph;

            $config_tag_name = 'rba_BootCtrlVersionInfoApi';
            $localData_ph = {};
            Get_EcucBooleanParamDef($ecucBootCtrlGeneral_ph, $ecucBootCtrlvarConfig_ph, $nameAction_s, $config_tag_name, "boolean", "FALSE", $localData_ph);
            push @result_a, $localData_ph;
        }
    }
    # Return result
    return @result_a;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the BootCtrl configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetBootCtrlConfig
{
    # Store supplied information and declare result hash
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my @result_a = ();
    my $ConfValue;
    my $localData_ph = {};
    my $SizeOfCS = 4;
    my $SizeOfPattern = 4;
    my $SizeofBootCtrlCfg  = 512 - $SizeOfCS - (1 * $SizeOfPattern);
    my $CountByte = 0;
    my $idx;
    my $lenFill_s;

    # BootCfg configuration list
    my @ConfigurationList =
    (
        {
            XMLTag        => "StartPattern",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xStartPattern_u32",
            Description   => "Start pattern for BootCtrl configuration",
            CheckFunction => "None",
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0xA5A5A5A5,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "Config_Version",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xVersionInfo_u32",
            Description   => "Configuration version",
            CheckFunction => "None",
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x00000001,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCpuFreq",
            DataType      => "uint32",
            Format        => "DEZ",
            DataLen       => 4,
            ElementName   => "xCpuFreq_u32",
            Description   => "Configured cpu frequency",
            CheckFunction => \&Get_EcucCpuFreq,
            GenFunction   => "None",
            Optional      => "No",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlMainStartAdr",
            DataType      => "uint32",
            Format        => "DEZ",
            DataLen       => 4,
            ElementName   => "adMain_u32",
            Description   => "Configured start address of application",
            CheckFunction => \&Get_EcucCheckAdr,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x00000000,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCBStart",
            DataType      => "uint32",
            Format        => "DEZ",
            DataLen       => 4,
            ElementName   => "adCB_u32",
            Description   => "Configured start address of CB",
            CheckFunction => \&Get_EcucCheckAdr,
            GenFunction   => "None",
            Optional      => "No",
            Default       => 0x80000000,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCB2Start",
            DataType      => "uint32",
            Format        => "DEZ",
            DataLen       => 4,
            ElementName   => "adCB2_u32",
            Description   => "Configured start address of CB2",
            CheckFunction => \&Get_EcucCheckAdr,
            GenFunction   => "None",
            Optional      => "No",
            Default       => 0x80000000,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanFDR",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xCanFDRValue_u32",
            Description   => "Configured of can FDR register value",
            CheckFunction => \&GenCanFDRValue,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanBdr",
            DataType      => "uint32",
            Format        => "ASCII",
            DataLen       => 4,
            ElementName   => "xCanBdr_u32",
            Description   => "Configured of can BDR register value",
            CheckFunction => \&GenCanNBTRValue,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => "CAN_1M",
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanPortAdr",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "adCanPortAdr_u32",
            Description   => "Address of can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanPortMsk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xCanPortMsk_u32",
            Description   => "Mask for can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanPortValue",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xCanPortVal_u32",
            Description   => "Value for can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlResetStayLoop",
            DataType      => "uint32",
            Format        => "ASCII",
            DataLen       => 4,
            ElementName   => "xResetLoopCond_u32",
            Description   => "Configuration of behavior in case of reset loop",
            CheckFunction => \&Get_EcucBooleanParamDef,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => "TRUE",
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlRxId",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xRxCanId_u32",
            Description   => "Configured can Rx id",
            CheckFunction => \&Get_EcucCanId,
            GenFunction   => "None",
            Optional      => "No",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlTxId",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xTxCanId_u32",
            Description   => "Configured can Tx id",
            CheckFunction => \&Get_EcucCanId,
            GenFunction   => "None",
            Optional      => "No",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanNode",
            DataType      => "uint16",
            Format        => "ASCII",
            DataLen       => 2,
            ElementName   => "xCanNode_u16",
            Description   => "Configured can node",
            CheckFunction => \&Get_EcucCanNodeParamDef,
            GenFunction   => "None",
            Optional      => "No",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlDummy",
            DataType      => "uint16",
            Format        => "ASCII",
            DataLen       => 2,
            ElementName   => "xDummy_u16",
            Description   => "Dummy for alignment",
            CheckFunction => "None",
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanPortAdrTx",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "adCanPortJdpAdrTx_u32",
            Description   => "Tx Address of jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanPortMskTx",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xTxCanPortMsk_u32",
            Description   => "Tx Mask for jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanPortValueTx",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xTxCanPortVal_u32",
            Description   => "Tx Value for jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanPortAdrRx",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "adCanPortJdpAdrRx_u32",
            Description   => "Rx Address of jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanPortMskRx",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xRxCanPortMsk_u32",
            Description   => "Rx Mask for jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanPortValueRx",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xRxCanPortVal_u32",
            Description   => "Rx Value for jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanPortAdrRxIp",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "adCanPortJdpAdrRxIp_u32",
            Description   => "RxIp Address of jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanPortMskRxIp",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xRxIpCanPortMsk_u32",
            Description   => "RxIp Mask for jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanPortValueRxIp",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xRxIpCanPortVal_u32",
            Description   => "RxIp Value for jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanNodeStdID",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xCanStdIdVal_u32",
            Description   => "StdId Value for jdp can node",
            CheckFunction => \&GenCanNodeConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanNodeRxFifo",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xCanRxFifoVal_u32",
            Description   => "RxFifo Value for jdp can node",
            CheckFunction => \&GenCanNodeConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlCanNodeTxBuffer",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xCanTxBufVal_u32",
            Description   => "TxBuffer Value for jdp can node",
            CheckFunction => \&GenCanNodeConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlAdrRST5IOCR",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "adrRST5IOCR_u32",
            Description   => "Address port for IOCR register for reading RST5 input signal",
            CheckFunction => \&Get_RST5Configuration,
            GenFunction   => "None",
            Optional      => "Yes",
#            Default       => 0xF003B018,
            Default       => 0x00,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlMaskRST5IOCR",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xMskRST5IOCR_u32",
            Description   => "Mask for IOCR register for reading RST5 input signal",
            CheckFunction => \&Get_RST5Configuration,
            GenFunction   => "None",
            Optional      => "Yes",
#            Default       => 0x0F8,
            Default       => 0x00,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlAdrRST5IN",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "adrRST5IN_u32",
            Description   => "Address port for reading RST5 input signal",
            CheckFunction => \&Get_RST5Configuration,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0xFFFFFFFF,
            Valid4CpuType => "ALL"
#            Default       => 0xF003B024           # IFX
#            Default       => 0x0007               # JDP
        },
        {
            XMLTag        => "rba_BootCtrlMaskRST5IN",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xMskRST5IN_u32",
            Description   => "Mask for reading RST5 input signal",
            CheckFunction => \&Get_RST5Configuration,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x00,
            Valid4CpuType => "ALL"
#            Default       => 0x100               # IFX
#            Default       => 0x0008              # JDP
        },
        {
            XMLTag        => "rba_BootCtrlEcuVarPortAddress",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVarPortAddress_u32",
            Description   => "Ecu variants port address",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x11,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlEcuVarPortMask",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVarPortMask_u32",
            Description   => "Ecu variants port mask",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x00000100,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUPattern0",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVarPattern0_u32",
            Description   => "Ecu variants pattern 0",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x00000100,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECURxId0",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar0RxCanId_u32",
            Description   => "Ecu variants Can Rx Id 0",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUTxId0",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar0TxCanId_u32",
            Description   => "Ecu variants Can Tx Id 0",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUPattern1",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVarPattern1_u32",
            Description   => "Ecu variants pattern 1",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x00000100,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECURxId1",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar1RxCanId_u32",
            Description   => "Ecu variants Can Rx Id 1",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUTxId1",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar1TxCanId_u32",
            Description   => "Ecu variants Can Tx Id 1",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUPattern2",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVarPattern2_u32",
            Description   => "Ecu variants pattern 2",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x00000100,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECURxId2",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar2RxCanId_u32",
            Description   => "Ecu variants Can Rx Id 2",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUTxId2",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar2TxCanId_u32",
            Description   => "Ecu variants Can Tx Id 2",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUPattern3",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVarPattern3_u32",
            Description   => "Ecu variants pattern 3",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x00000100,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECURxId3",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar3RxCanId_u32",
            Description   => "Ecu variants Can Rx Id 3",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUTxId3",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar3TxCanId_u32",
            Description   => "Ecu variants Can Tx Id 3",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUPattern4",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVarPattern4_u32",
            Description   => "Ecu variants pattern 4",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x00000100,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECURxId4",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar4RxCanId_u32",
            Description   => "Ecu variants Can Rx Id 4",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUTxId4",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar4TxCanId_u32",
            Description   => "Ecu variants Can Tx Id 4",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUPattern5",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVarPattern5_u32",
            Description   => "Ecu variants pattern 5",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x00000100,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECURxId5",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar5RxCanId_u32",
            Description   => "Ecu variants Can Rx Id 5",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUTxId5",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar5TxCanId_u32",
            Description   => "Ecu variants Can Tx Id 5",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUPattern6",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVarPattern6_u32",
            Description   => "Ecu variants pattern 6",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x00000100,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECURxId6",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar6RxCanId_u32",
            Description   => "Ecu variants Can Rx Id 6",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUTxId6",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar6TxCanId_u32",
            Description   => "Ecu variants Can Tx Id 6",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUPattern7",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVarPattern7_u32",
            Description   => "Ecu variants pattern 7",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0x00000100,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECURxId7",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar7RxCanId_u32",
            Description   => "Ecu variants Can Rx Id 7",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrlVariantECUTxId7",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xEcuVar7TxCanId_u32",
            Description   => "Ecu variants Can Tx Id 7",
            CheckFunction => \&Get_EcucVariants,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
    );
    my @ConfigurationList2 =
    (
        {
            XMLTag        => "rba_BootCtrlDisableRBProg",
            DataType      => "uint32",
            Format        => "ASCII",
            DataLen       => 4,
            ElementName   => "xDisableRBProg_u32",
            Description   => "Disable RB programming",
            CheckFunction => \&Get_EcucBooleanParamDef,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => "FALSE",
            Valid4CpuType => "ALL",
            SubConfig     => 0
        },
        {
            XMLTag        => "rba_BootCtrlDisableNoKL15RBProg",
            DataType      => "uint32",
            Format        => "ASCII",
            DataLen       => 4,
            ElementName   => "xDisableNoKL15RBProg_u32",
            Description   => "Disable RB programming with no KL15",
            CheckFunction => \&Get_EcucBooleanParamDef,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => "TRUE",
            Valid4CpuType => "ALL",
            SubConfig     => 0
        },
        {
            XMLTag        => "rba_BootCtrlSwitchMSCFreq",
            DataType      => "uint32",
            Format        => "ASCII",
            DataLen       => 4,
            ElementName   => "xSwitchMSCFreq_u32",
            Description   => "Switch MSC module clock to 100Mhz (only JDP Dev3 and Dev4)",
            CheckFunction => \&Get_EcucBooleanParamDef,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => "YES",
            Valid4CpuType => "ALL",
            SubConfig     => 0
        },
        {
            XMLTag        => "rba_BootCtrlLCL0",
            DataType      => "uint32",
            Format        => "ASCII",
            DataLen       => 4,
            ElementName   => "xLCL0Cond_u32",
            Description   => "Lockstep comparator logic for CPU0 activation",
            CheckFunction => \&Get_EcucBooleanParamDef,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => "FALSE",
            Valid4CpuType => "ALL",
            SubConfig     => 0
        },
	    {
            XMLTag        => "rba_BootCtrl_TxRxCanPort01Adr",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "adCanPortJdpAdrTxRxEn_u32",
            Description   => "TxRx Enable signal Address of jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL",
            SubConfig     => 1
        },
        {
            XMLTag        => "rba_BootCtrl_TxRxCanPort01Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xCanPortJdpValueTxRxEn_u32",
            Description   => "TxRx Enable signal Value of jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL",
            SubConfig     => 1
        },
        {
            XMLTag        => "rba_BootCtrl_TxRxCanPort02Adr",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "adCanPortJdpAdrTxRxNstb_u32",
            Description   => "TxRx NSTB signal Address of jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL",
            SubConfig     => 1
        },
        {
            XMLTag        => "rba_BootCtrl_TxRxCanPort02Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xCanPortJdpValueTxRxNstb_u32",
            Description   => "TxRx NSTB signal Value of jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL",
            SubConfig     => 1
        },
        {
            XMLTag        => "rba_BootCtrl_TxRxCanPort03Adr",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "adCanPortJdpAdrTxRxGpdo1_u32",
            Description   => "TxRx Enable signal GPDO Address of jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL",
            SubConfig     => 1
        },
        {
            XMLTag        => "rba_BootCtrl_TxRxCanPort04Adr",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "adCanPortJdpAdrTxRxGpdo2_u32",
            Description   => "TxRx NSTB signal GPDO Address of jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL",
            SubConfig     => 1
        },
        {
            XMLTag        => "rba_BootCtrl_TxRxCanPort3Val",
            DataType      => "uint8",
            Format        => "HEX",
            DataLen       => 1,
            ElementName   => "xCanPortJdpValueTxRxGpdo1_u8",
            Description   => "TxRx Enable signal GPDO Value of jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL",
            SubConfig     => 1
        },
         {
            XMLTag        => "rba_BootCtrl_TxRxCanPort4Val",
            DataType      => "uint8",
            Format        => "HEX",
            DataLen       => 1,
            ElementName   => "xCanPortJdpValueTxRxGpdo2_u8",
            Description   => "TxRx NSTB signal GPDO Value of jdp can port",
            CheckFunction => \&GenCanPortConfig,
            GenFunction   => "None",
            Optional      => "Yes",
            Default       => 0,
            Valid4CpuType => "ALL",
            SubConfig     => 1
        },
    );

    # system chip configuration list
    # -> default values are for IFX device 3 with CY327 on SPI0 and CS2
    my @ScComCfgList_ca =
    (
        {
            XMLTag        => "rba_BootCtrl_ScComPort01Adr",
            DataType      => "uint32 *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort01Adr_pu32",
            Description   => "ScCom port 1 adress",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort01Msk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort01Msk_u32",
            Description   => "ScCom port 1 mask",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort01Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort01Val_u32",
            Description   => "ScCom port 1 value",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort02Adr",
            DataType      => "uint32 *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort02Adr_pu32",
            Description   => "ScCom port 2 adress",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort02Msk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort02Msk_u32",
            Description   => "ScCom port 2 mask",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort02Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort02Val_u32",
            Description   => "ScCom port 2 value",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort03Adr",
            DataType      => "uint32 *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort03Adr_pu32",
            Description   => "ScCom port 3 adress",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort03Msk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort03Msk_u32",
            Description   => "ScCom port 3 mask",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort03Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort03Val_u32",
            Description   => "ScCom port 3 value",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort04Adr",
            DataType      => "uint32 *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort04Adr_pu32",
            Description   => "ScCom port 4 adress",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort04Msk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort04Msk_u32",
            Description   => "ScCom port 4 mask",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort04Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort04Val_u32",
            Description   => "ScCom port 4 value",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort05Adr",
            DataType      => "uint32 *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort05Adr_pu32",
            Description   => "ScCom port 5 adress",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort05Msk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort05Msk_u32",
            Description   => "ScCom port 5 mask",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort05Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort05Val_u32",
            Description   => "ScCom port 5 value",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort06Adr",
            DataType      => "uint32 *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort06Adr_pu32",
            Description   => "ScCom port 6 adress",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort06Msk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort06Msk_u32",
            Description   => "ScCom port 6 mask",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort06Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort06Val_u32",
            Description   => "ScCom port 6 value",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort07Adr",
            DataType      => "uint32 *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort07Adr_pu32",
            Description   => "ScCom port 7 adress",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort07Msk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort07Msk_u32",
            Description   => "ScCom port 7 mask",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort07Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort07Val_u32",
            Description   => "ScCom port 7 value",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort08Adr",
            DataType      => "uint32 *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort08Adr_pu32",
            Description   => "ScCom port 8 adress",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort08Msk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort08Msk_u32",
            Description   => "ScCom port 8 mask",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort08Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort08Val_u32",
            Description   => "ScCom port 8 value",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort09Adr",
            DataType      => "uint32 *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort09Adr_pu32",
            Description   => "ScCom port 9 adress",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort09Msk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort09Msk_u32",
            Description   => "ScCom port 9 mask",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort09Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort09Val_u32",
            Description   => "ScCom port 9 value",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort10Adr",
            DataType      => "uint32 *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort10Adr_pu32",
            Description   => "ScCom port 10 adress",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort10Msk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort10Msk_u32",
            Description   => "ScCom port 10 mask",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort10Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort10Val_u32",
            Description   => "ScCom port 10 value",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort11Adr",
            DataType      => "uint32 *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort11Adr_pu32",
            Description   => "ScCom port 11 adress",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort11Msk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort11Msk_u32",
            Description   => "ScCom port 11 mask",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort11Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort11Val_u32",
            Description   => "ScCom port 11 value",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort12Adr",
            DataType      => "uint32 *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort12Adr_pu32",
            Description   => "ScCom port 12 adress",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort12Msk",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort12Msk_u32",
            Description   => "ScCom port 12 mask",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComPort12Val",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComPort12Val_u32",
            Description   => "ScCom port 12 value",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComBaseAdr1",
            DataType      => "void *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComBaseAdr1_pv",
            Description   => "ScCom base address 1",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComBaseAdr2",
            DataType      => "void *",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComBaseAdr2_pv",
            Description   => "ScCom base address 2",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComCfg01",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComCfg01_u32",
            Description   => "ScCom config value 1",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComCfg02",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComCfg02_u32",
            Description   => "ScCom config value 2",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComCfg03",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComCfg03_u32",
            Description   => "ScCom config value 3",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComCfg04",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComCfg04_u32",
            Description   => "ScCom config value 4",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComCfg05",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComCfg05_u32",
            Description   => "ScCom config value 5",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComCfg06",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComCfg06_u32",
            Description   => "ScCom config value 6",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
        {
            XMLTag        => "rba_BootCtrl_ScComDevice",
            DataType      => "uint32",
            Format        => "HEX",
            DataLen       => 4,
            ElementName   => "xScComType_u32",
            Description   => "ScCom system chip type",
            Default       => 0,
            Valid4CpuType => "ALL"
        },
    );

    # Get BootCtrl Config hash
    my $ecucBootCtrlConfig_ph    = $ecuc_ph->{'rba_BootCtrlConfig'};
    my $ecucBootCtrlScComCfg_ph  = $ecuc_ph->{'rba_BootCtrl_ScComCfg'};
    my $ecucBootCtrlTxRXCanCfg_ph = $ecuc_ph->{'rba_BootCtrl_TxRxCanCfg'};
    my $ecucBootCtrlvarConfig_ph = $ecuc_ph->{'rba_BootCtrlVariantECUContainer'};

#print Dumper(\$ecucBootCtrlvarConfig_ph);
#    Get_EcucCanId($ecucBootCtrlConfig_ph, $ecucBootCtrlvarConfig_ph, $nameAction_s, my $var1, my $var2, my $var3, my $var4);
#    exit;

    # Loop over config tags and check the configuration
    for my $idx (0 .. $#ConfigurationList)
    {
        # check if the configuration element is valid for the current CPU type
        if (   ($ConfigurationList[$idx]{Valid4CpuType} eq "ALL")
            || ($BootCtrl_CpuType =~ m/$ConfigurationList[$idx]{Valid4CpuType}/)
            || ($ConfigurationList[$idx]{Valid4CpuType} =~ m/$BootCtrl_CpuType/))
        {
            $localData_ph = {};

            if (!defined($ecucBootCtrlConfig_ph->{$ConfigurationList[$idx]{XMLTag}}->{content}))
            {
                if ($ConfigurationList[$idx]{Optional} ne "Yes")
                {
                    conf_process::Exit("ERROR ($nameAction_s): No $ConfigurationList[$idx]{XMLTag} configuration values found!");
                }
                else
                {
                    $localData_ph->{XMLTag}      = $ConfigurationList[$idx]{XMLTag};
                    $localData_ph->{DataType}    = $ConfigurationList[$idx]{DataType};
                    $localData_ph->{Value}       = $ConfigurationList[$idx]{Default};
                    $localData_ph->{TakeDefault} = "yes";
                }
            }
            else
            {
                $localData_ph->{XMLTag}      = $ConfigurationList[$idx]{XMLTag};
                $localData_ph->{Value}       = $ecucBootCtrlConfig_ph->{$ConfigurationList[$idx]{XMLTag}}->{content};
                $localData_ph->{DataType}    = $ConfigurationList[$idx]{DataType};
                $localData_ph->{TakeDefault} = "no";
            }

            if ($ConfigurationList[$idx]{CheckFunction} ne "None")
            {
                &{$ConfigurationList[$idx]{CheckFunction}}($ecucBootCtrlConfig_ph,
                                                           $ecucBootCtrlvarConfig_ph,
                                                           $nameAction_s,
                                                           $ConfigurationList[$idx]{XMLTag},
                                                           $ConfigurationList[$idx]{DataType},
                                                           $ConfigurationList[$idx]{Default},
                                                           $localData_ph);
            }

            $localData_ph->{ElemName}    = $ConfigurationList[$idx]{ElementName};
            $localData_ph->{Description} = $ConfigurationList[$idx]{Description};
            $localData_ph->{DataLen}     = $ConfigurationList[$idx]{DataLen};
            $localData_ph->{Format}      = $ConfigurationList[$idx]{Format};

            $CountByte += $ConfigurationList[$idx]{DataLen};

            push @result_a, $localData_ph;
        }
    }

    # add forwarded configuration items
    foreach my $xScComCfg_ph (@ScComCfgList_ca)
    {
        # check if the configuration element is valid for the current CPU type
        if (   ($xScComCfg_ph->{Valid4CpuType} eq "ALL")
            || ($BootCtrl_CpuType =~ m/$xScComCfg_ph->{Valid4CpuType}/)
            || ($xScComCfg_ph->{Valid4CpuType} =~ m/$BootCtrl_CpuType/))
        {
            $localData_ph = {};

            $localData_ph->{XMLTag}      = $xScComCfg_ph->{XMLTag};
            $localData_ph->{DataType}    = $xScComCfg_ph->{DataType};
            $localData_ph->{ElemName}    = $xScComCfg_ph->{ElementName};
            $localData_ph->{Description} = $xScComCfg_ph->{Description};
            $localData_ph->{DataLen}     = $xScComCfg_ph->{DataLen};
            $localData_ph->{Format}      = $xScComCfg_ph->{Format};

            if (   defined($ecucBootCtrlScComCfg_ph)
                && exists($ecucBootCtrlScComCfg_ph->{$xScComCfg_ph->{XMLTag}})
                && defined($ecucBootCtrlScComCfg_ph->{$xScComCfg_ph->{XMLTag}}{content}))
            {
                # use forwarded value
                $localData_ph->{Value}       = $ecucBootCtrlScComCfg_ph->{$xScComCfg_ph->{XMLTag}}{content};
                $localData_ph->{TakeDefault} = "no";

                # special treatment for rba_BootCtrl_ScComDevice
                if ($xScComCfg_ph->{XMLTag} eq "rba_BootCtrl_ScComDevice")
                {
                    if ($localData_ph->{Value} =~ m/CY327/i)
                    {
                        # found CY327
                        $localData_ph->{Value} = 0;
                    }
                    elsif ($localData_ph->{Value} =~ m/CJ721/i)
                    {
                        # found CJ721
                        $localData_ph->{Value} = 1;
                    }
                    elsif ($localData_ph->{Value} =~ m/NONE/i)
                    {
                        # For projects without Bosch Specific ASICs
                        $localData_ph->{Value} = 2;
                    }
                    elsif ($localData_ph->{Value} =~ m/CY326/i)
                    {
                        # found CY326
                        $localData_ph->{Value} = 3;
                    }
                    else
                    {
                        conf_process::Exit("ERROR ($nameAction_s): Found not supported system chip $localData_ph->{Value}!");
                    }
                }
            }
            else
            {
                # use default value
                $localData_ph->{Value}       = $xScComCfg_ph->{Default};
                $localData_ph->{TakeDefault} = "yes";
            }

            $CountByte += $xScComCfg_ph->{DataLen};

            push @result_a, $localData_ph;
        }
    }

    # Loop over config tags and check the configuration
    for my $idx (0 .. $#ConfigurationList2)
    {
        my $LocalCtrlConfig_ph;
        # check if the configuration element is valid for the current CPU type
        if (   ($ConfigurationList2[$idx]{Valid4CpuType} eq "ALL")
            || ($BootCtrl_CpuType =~ m/$ConfigurationList2[$idx]{Valid4CpuType}/)
            || ($ConfigurationList2[$idx]{Valid4CpuType} =~ m/$BootCtrl_CpuType/))
        {
            $localData_ph = {};
            if($ConfigurationList2[$idx]{SubConfig} == 1)
            {    $LocalCtrlConfig_ph = $ecucBootCtrlTxRXCanCfg_ph;  }
            elsif($ConfigurationList2[$idx]{SubConfig} == 0)
           {    $LocalCtrlConfig_ph = $ecucBootCtrlConfig_ph;  }

            if (!defined($LocalCtrlConfig_ph->{$ConfigurationList2[$idx]{XMLTag}}->{content}))
            {

                if ($ConfigurationList2[$idx]{Optional} ne "Yes")
                {
                    conf_process::Exit("ERROR ($nameAction_s): No $ConfigurationList2[$idx]{XMLTag} configuration values found!");
                }
                else
                {
                    $localData_ph->{XMLTag}      = $ConfigurationList2[$idx]{XMLTag};
                    $localData_ph->{DataType}    = $ConfigurationList2[$idx]{DataType};
                    $localData_ph->{Value}       = $ConfigurationList2[$idx]{Default};
                    $localData_ph->{TakeDefault} = "yes";
                }
            }
            else
            {
                $localData_ph->{XMLTag}      = $ConfigurationList2[$idx]{XMLTag};
                $localData_ph->{Value}       = $LocalCtrlConfig_ph->{$ConfigurationList2[$idx]{XMLTag}}->{content};
                $localData_ph->{DataType}    = $ConfigurationList2[$idx]{DataType};
                $localData_ph->{TakeDefault} = "no";
            }

            if ($ConfigurationList2[$idx]{CheckFunction} ne "None")
            {
                &{$ConfigurationList2[$idx]{CheckFunction}}($LocalCtrlConfig_ph,
                                                           $ecucBootCtrlvarConfig_ph,
                                                           $nameAction_s,
                                                           $ConfigurationList2[$idx]{XMLTag},
                                                           $ConfigurationList2[$idx]{DataType},
                                                           $ConfigurationList2[$idx]{Default},
                                                           $localData_ph);
            }

            $localData_ph->{ElemName}    = $ConfigurationList2[$idx]{ElementName};
            $localData_ph->{Description} = $ConfigurationList2[$idx]{Description};
            $localData_ph->{DataLen}     = $ConfigurationList2[$idx]{DataLen};
            $localData_ph->{Format}      = $ConfigurationList2[$idx]{Format};

            $CountByte += $ConfigurationList2[$idx]{DataLen};

            push @result_a, $localData_ph;
        }
    }


    # now fill the config data till size of BootCtrl config
    $lenFill_s = $SizeofBootCtrlCfg - $CountByte;

    if ($lenFill_s > 0)
    {
        $localData_ph = {};

        $localData_ph->{XMLTag}       = "Reserved";
        $localData_ph->{DataType}     = "uint8";
        $localData_ph->{Value}        = "0xFF" x $lenFill_s;
        $localData_ph->{DataLen}      = $lenFill_s;
        $localData_ph->{ElemName}     = "xReserved[" . $lenFill_s . "]";
        $localData_ph->{Description}  = "Reserved bytes";
        $localData_ph->{TakeDefault}  = "no";

        $CountByte += $lenFill_s;

        push @result_a, $localData_ph;
    }

    # check if size of config data is too big
    if ($lenFill_s < 0)
    {
        conf_process::Exit("ERROR ($nameAction_s): " .
                           "The size of config data ($CountByte) exceeds the maximum size ($SizeofBootCtrlCfg)!");
    }

    # Add end pattern to BootCtrl config
    $localData_ph = {};
    $localData_ph->{XMLTag}       = "EndPattern";
    $localData_ph->{DataType}     = "uint32";
    $localData_ph->{Format}       = "HEX";
    $localData_ph->{Value}        = 0xC3C3C3C3;
    $localData_ph->{DataLen}      = 4;
    $localData_ph->{ElemName}     = "xEndPattern_u32";
    $localData_ph->{Description}  = "End pattern for BootCtrl configuration";
    $localData_ph->{TakeDefault}  = "no";
    $CountByte += 4;
    push @result_a, $localData_ph;

    # Add checksum over BootCtrl config
    $localData_ph = {};
    $localData_ph->{XMLTag}       = "Checksum";
    $localData_ph->{DataType}     = "uint32";
    $localData_ph->{Format}       = "HEX";
    $localData_ph->{Value}        = 0xAFAFAFAF;
    $localData_ph->{DataLen}      = 4;
    $localData_ph->{ElemName}     = "xChecksum_u32";
    $localData_ph->{Description}  = "Checksum over BootCtrl configuration";
    $localData_ph->{TakeDefault}  = "no";
    $CountByte += 4;
    push @result_a, $localData_ph;

    $BootCtrlCfg_h{CBSTART} = $ecucBootCtrlConfig_ph->{rba_BootCtrlCBStart}->{content};
    $BootCtrlCfg_h{CB2START} = $ecucBootCtrlConfig_ph->{rba_BootCtrlCB2Start}->{content};

    if( exists($ecucBootCtrlConfig_ph->{rba_BootCtrlLCL0}))
    {
        $BootCtrlCfg_h{LCL0} = $ecucBootCtrlConfig_ph->{rba_BootCtrlLCL0}->{content};
    }
    else
    {
        $BootCtrlCfg_h{LCL0} = "FALSE";
    }

    # Return result
    return \@result_a;
}

####################################################################################################
# Function adding hex data to global array @HexData
#
# \return  none
# \retval  none
####################################################################################################
sub AddHexData {
     my $Value = $_[0];
     my $Size = $_[1];
     my $HexData_Local = {};

     $HexData_Local->{VALUE} = $Value;
     $HexData_Local->{SIZE} = $Size;
     push @HexData, $HexData_Local;
}

####################################################################################################
# Function generating hex data, this data is filled in scalar $HexString
#
# \return  none
# \retval  none
####################################################################################################
sub GenerateHexData {
    my $HexStartAdr = "B8C0";
    my $HexActAdr = $HexStartAdr;
    my $ScrambleValue;
    my $Data;
    my $HexValue;
    my $BytesInALine = 0;
    my $BytesRemain = 0;
    my $HexLineData;
    my @Nibbles;
    my $Tmp;
    my $NibbleIndex;
    my $HexCS;
    my $GlobData;
#   my $HexStartIntern = ":02000004800179";
    my $HexStartIntern;
    my $HexEndString = ":00000001FF\n";
    my $HexLineLen = 16;
    my @TmpArray = ();
    my $TmpLen;
    my $LenData;
    my $TmpData;

    if ($BootCtrl_CpuFam eq "MCU_RB_IFX_UC1") {
        $HexStartIntern = ":0200000480007A";
    }
    if ($BootCtrl_CpuFam eq "MCU_RB_JDP_UC1") {
        $HexStartIntern = ":0200000408FCF6";
    }

    $HexString = $HexStartIntern."\n";
    $BytesRemain = $HexLineLen;
    $HexLineData = ":".sprintf("%X", $HexLineLen).$HexActAdr."00";

    # Check is an entry has more data like a hex file length
    foreach $Data (@HexData) {
        if ($Data->{SIZE} > $HexLineLen) {
            $LenData = $Data->{SIZE};
            while ($LenData > 0) {
                if ($LenData > $HexLineLen) {
                    $TmpLen = $HexLineLen;
                }
                else {
                    $TmpLen = $LenData;
                }
                $LenData -= $TmpLen;
                $TmpData = ();
                my $data = "";
                for (my $idx=0; $idx < $TmpLen; $idx++) {
                    $data .= substr($Data->{VALUE}, 0, 4);
                }
                $TmpData->{VALUE} = $data;
                $TmpData->{SIZE} = $TmpLen;
                push @TmpArray, $TmpData;
            }
        }
        else {
            push @TmpArray, $Data;
        }
    }

    @HexData = @TmpArray;

    foreach $Data (@HexData) {
        if (uc$Data->{VALUE} eq "FALSE") {
            $Data->{VALUE} = 0x00;
        }
        if (uc$Data->{VALUE} eq "TRUE") {
            $Data->{VALUE} = 0x01;
        }
        if (uc$Data->{VALUE} eq "NO") {
            $Data->{VALUE} = 0x00;
        }
        if (uc$Data->{VALUE} eq "YES") {
            $Data->{VALUE} = 0x01;
        }
        if (uc$Data->{VALUE} eq "LOW") {
            $Data->{VALUE} = 0x00;
        }
        if (uc$Data->{VALUE} eq "HIGH") {
            $Data->{VALUE} = 0x01;
        }
        if (uc$Data->{VALUE} eq "CAN_A") {
            $Data->{VALUE} = 0x00;
        }
        if (uc$Data->{VALUE} eq "CAN_B") {
            $Data->{VALUE} = 0x01;
        }
        if (uc$Data->{VALUE} eq "CAN_C") {
            $Data->{VALUE} = 0x02;
        }
        if (uc$Data->{VALUE} eq "CAN_D") {
            $Data->{VALUE} = 0x03;
        }
        if (uc$Data->{VALUE} eq "M_CAN_1") {
            $Data->{VALUE} = 0x00;
        }
        if (uc$Data->{VALUE} eq "M_CAN_2") {
            $Data->{VALUE} = 0x01;
        }
        if (uc$Data->{VALUE} eq "M_CAN_3") {
            $Data->{VALUE} = 0x02;
        }
        if (uc$Data->{VALUE} eq "SSC0") {
            $Data->{VALUE} = 0x00;
        }
        if ( (uc$Data->{VALUE} eq "SSC1A") || (uc$Data->{VALUE} eq "SSC1") ) {
            $Data->{VALUE} = 0x02;
        }
        if (uc$Data->{VALUE} eq "SSC1B") {
            $Data->{VALUE} = 0x03;
        }
        if ($Data->{VALUE} =~ /0x|0X/) {
            $Data->{VALUE} =~ s/0x|0X//g;
            $Data->{VALUE} = uc($Data->{VALUE});
            $HexValue = $Data->{VALUE};
        }
        else {
            $HexValue = sprintf ("%X", $Data->{VALUE});   # Convert in a hex value
        }

        $ScrambleValue = ScrambleHexData($HexValue, $Data->{SIZE});  # This is the value for the hex file
        # Check if the data fits still in this line
        if ($Data->{SIZE}<= $BytesRemain) {
             $HexLineData .= $ScrambleValue;
             $BytesRemain -= $Data->{SIZE};
        }
        else {
            if ($BytesRemain == 0) {
                $HexCS = HexCalculateCS($HexLineData);
                $HexLineData .= $HexCS."\n";
                $HexString .= $HexLineData;
                $HexActAdr = hex($HexActAdr) + $HexLineLen;    # Calculate new relativ address
                $HexActAdr = sprintf("%X", $HexActAdr);
                $HexLineData = ":".sprintf("%X", $HexLineLen);
                $HexLineData .= $HexActAdr."00";
                $HexLineData .= $ScrambleValue;
                $BytesRemain = $HexLineLen - $Data->{SIZE};
            }
            else {
                @Nibbles = split(//, $ScrambleValue);
                # Fill the rest of the hex line with data
                $NibbleIndex = 0;
                for ($Tmp = ($HexLineLen - $BytesRemain); $Tmp < $HexLineLen; $Tmp++) {
                    $HexLineData .= $Nibbles[$NibbleIndex];
                    $HexLineData .= $Nibbles[$NibbleIndex+1];
                    $NibbleIndex += 2;
                }
                $BytesRemain = $HexLineLen;
                $HexCS = HexCalculateCS($HexLineData);
                $HexLineData .= $HexCS."\n";
                $HexString .= $HexLineData;
                $HexActAdr = hex($HexActAdr) + $HexLineLen;    # Calculate new relativ address
                $HexActAdr = sprintf("%X", $HexActAdr);
                $HexLineData = ":".sprintf("%X", $HexLineLen);
                $HexLineData .= $HexActAdr."00";
                for ($Tmp = $NibbleIndex; $Tmp < ($Data->{SIZE})*2; $Tmp+=2) {
                    $HexLineData .= $Nibbles[$Tmp];
                    $HexLineData .= $Nibbles[$Tmp+1];
                    $BytesRemain--;
                }
            }
        }
    }
    $HexCS = HexCalculateCS($HexLineData);
    $HexLineData .= $HexCS."\n";
    $HexString .= $HexLineData;
    $HexString .= $HexEndString;
}

####################################################################################################
# Function scrambling hex data, input is unscrambled hex data
#
# \return  $ScrambleValue: scrambled hex value
# \retval  none
####################################################################################################
sub ScrambleHexData
{
    my $Value = $_[0];
    my $Size = $_[1];
    my $ScrambleValue = "";
    my @DataArray;
    my @ByteArray;
    my $ByteCnt;
    my @Byte;
    my $NibbleCnt = 0;
    my $Tmp;
    my $NullString = "";

    @DataArray = split(//,$Value);
    $NibbleCnt = @DataArray;
    for ($Tmp = $NibbleCnt; $Tmp < ($Size*2); $Tmp++) {
        $NullString .= "0";
    }
    $Value = $NullString.$Value;
    @DataArray = split(//,$Value);

    if ($BootCtrl_CpuFam eq "MCU_RB_IFX_UC1") {
        for ($ByteCnt = 0; $ByteCnt < $Size; $ByteCnt++) {
            $ByteArray[$ByteCnt] = join('',$DataArray[($ByteCnt*2)].$DataArray[($ByteCnt*2)+1]);
        }
        for ($ByteCnt = ($Size-1); $ByteCnt >= 0; $ByteCnt--) {
            $ScrambleValue .= $ByteArray[$ByteCnt];
        }
    }

    if ($BootCtrl_CpuFam eq "MCU_RB_JDP_UC1") {
        for ($ByteCnt = 0; $ByteCnt < $Size; $ByteCnt++) {
            $ByteArray[$ByteCnt] = join('',$DataArray[($ByteCnt*2)].$DataArray[($ByteCnt*2)+1]);
        }
        for ($ByteCnt = 0; $ByteCnt <= ($Size-1); $ByteCnt++) {
            $ScrambleValue .= $ByteArray[$ByteCnt];
        }
    }
    return $ScrambleValue;
}

####################################################################################################
# Function calculating checksum of hex line, input is hex line with data
#
# \return  $CSSum: checksum
# \retval  none
####################################################################################################
sub HexCalculateCS {
    my $HexData = $_[0];
    my @Data = ();
    my $Sum = 0;
    my $CSSum = 0;
    my $Tmp;
    my $HexLineLen = 16;

    @Data = split(//, $HexData);
    for ($Tmp = 1; $Tmp < (($HexLineLen+4)*2); $Tmp+=2) {
        $Sum = join('',$Data[$Tmp], $Data[$Tmp+1]);
        $CSSum = hex($Sum) + $CSSum;

    }
    $Sum = $CSSum % 256;
    $CSSum = 256 - $Sum;
    return sprintf("%02X", ($CSSum%256));
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to Bootctrl config [IN]
# $_[4]: Reference to name of header file template [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    # Store supplied information
    my $nameAction_s       = $_[0];
    my $dirSource_s        = $_[1];
    my $dirDestination_s   = $_[2];
    my $ecucBootCtrl_pa    = $_[3];
    my $nameTemplateFile_s = $_[4];

    my $nameGenFile_s      = 'rba_BootCtrl_Cfg.h';  # name of required, generated AUTOSAR configuration file
    my $BootCtrlCfg = "";
    my $BootCtrlDefines = "";
    my $TmpHex;
    my $lIndex_s;

    $BootCtrlDefines .= "/* Start address for entry symbol in elf file */\n";
    $TmpHex = Dez2Hex($BootCtrlCpuConf{$BootCtrl_CpuType}{MemDef}{ElfStartAdr});
    $BootCtrlDefines .= "#define RBA_BOOTCTRL_ELF_START_ADR      ". $TmpHex."\n\n";

    # Generate defines abd access macros for frequencies
    $BootCtrlDefines .= "/* Access macro for BootCtrl frequencies */\n";
    $BootCtrlDefines .= "#define RBA_BootCtrl_GetFreq(FreqName)  RBA_BOOTCTRL_##FreqName\n\n";

    for my $lTmpIdx_s (0.. $#{$BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{cpufreq}}) {
        if ($BootCtrlCfg_h{CPU_FREQ} eq $BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{cpufreq}[$lTmpIdx_s]) {
                $lIndex_s = $lTmpIdx_s;
        }
    }

    $BootCtrlDefines .= "/* Different values for frequencies */\n";
    foreach my $ClkCfg_s(sort(keys( %{$BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{FreqDefines}}))) {
        $BootCtrlDefines .= "#define RBA_BOOTCTRL_" . sprintf("%-17s  %s", $ClkCfg_s, $BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{FreqDefines}{$ClkCfg_s}[0])."uL\n";
    }

    $BootCtrlDefines .= "\n\n/* Location of CB start */\n";
    $BootCtrlDefines .= "#define RBA_BOOTCTRL_CBSTART            ". $BootCtrlCfg_h{CBSTART}."\n";
    $BootCtrlDefines .= "\n/* Location of CB2 start */\n";
    $BootCtrlDefines .= "#define RBA_BOOTCTRL_CB2START           ". $BootCtrlCfg_h{CB2START};

    for my $index (0 .. $#{$ecucBootCtrl_pa})
    {
        #$BootCtrlCfg .= "\t $$ecucBootCtrl_pa[$index]{DataType}\t$$ecucBootCtrl_pa[$index]{ElemName};\t\t\t\/* $$ecucBootCtrl_pa[$index]{Description} *\/\n";
        $BootCtrlCfg .= sprintf("    %-15s %-31s /* %-62s */\n", $$ecucBootCtrl_pa[$index]{DataType}, $$ecucBootCtrl_pa[$index]{ElemName}.";", $$ecucBootCtrl_pa[$index]{Description});
    }
    # Remove last \n
    $BootCtrlCfg =~ s/\n$//;

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = '';
    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # If we are running in the BootCtrl make generate the SHA1 as refenrece in the BootCtrl code
    if(rba_BootCtrl_Switch->rba_BootCtrl_RunningInBoot() == 0) {
     # Create here the SHA1 in a c file for reference the bootctrl hex file in asw, for that the GIT command:
        if (-d 'C:\\Tools\\Git_Inst\\cmd') {
            my $git_cmd_s;
            my $sha1Ref_s;
            my $root_folder_s = $dirSource_s;


            $root_folder_s =~ s/\\BootCtrlSrc\\rba_BootCtrl\\//;
            $git_cmd_s = "C:\\Tools\\Git_Inst\\cmd\\git --work-tree=$root_folder_s --git-dir=$root_folder_s\\.git rev-parse HEAD";

            $sha1Ref_s =  `$git_cmd_s`;
            $sha1Ref_s =~ s/\n//;

            $BootCtrlDefines .= "\n\n/* SHA1 reference for building BootCtrl hex file */\n";
            $BootCtrlDefines .= "#define MAIN_BOOTCTRL_SHA1_REFERENCE                \"<BOOTCTRL_SHA1_REFERENCE>". $sha1Ref_s."</BOOTCTRL_SHA1_REFERENCE>\"\n";
        }
        else {
            conf_process::Exit("ERROR ($nameAction_s): Git could not be found, should be installed in C:\\Tools\\Git_Inst\\cmd\\git !");
        }
    }

    $contentsGenFile_s =~ s/<\/RBA_BOOTCTRL_CONFIG_DEFINES\/>/$BootCtrlDefines/i;
    $contentsGenFile_s =~ s/<\/RBA_BOOTCTRL_CONFIG_STRUCT\/>/$BootCtrlCfg/i;

    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateHex: Generates the hex file for BootCtrl config
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to Bootctrl config [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateHex
{
    # Store supplied information
    my $nameAction_s       = $_[0];
    my $dirSource_s        = $_[1];
    my $dirDestination_s   = $_[2];
    my $ecucBootCtrl_pa    = $_[3];
    my $nameGenFileCfg_s       = 'rba_BootCtrl_Cfg.hex';
    my $nameGenFileHex_s       = 'rba_BootCtrl.hex';
    my $BootCtrlHexString_s;

    my @BootCtrlHexString_array;
    my $BootCtrlHexString_array_size;
    my $BootCtrlHex_tmp_s;
    my $BootModeIndex;
    my $string1;
    my $string3;
    my $string2_hex;
    my $HexCS2;

    for my $index (0 .. $#{$ecucBootCtrl_pa}) {
        AddHexData($$ecucBootCtrl_pa[$index]{Value}, $$ecucBootCtrl_pa[$index]{DataLen});
    }
    #Generate Hex data for BootCtrl_cfg.hex
    &GenerateHexData();

    conf_process::Log("Writing generated file \"$nameGenFileCfg_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFileCfg_s, $HexString);

    # Generate hex file, reading from hexfile template
    my $lFile_s = $BootCtrlCpuConf{$BootCtrl_CpuType}{HexFile};

    # Reading template only if we are not running in the BootCtrl make
    if(rba_BootCtrl_Switch->rba_BootCtrl_RunningInBoot() != 0) {
        # Read hex file as template
        open(HEXFile, "< $dirSource_s/$lFile_s")
            or die "template file $dirSource_s/$lFile_s not existing";
        {
            local $/;
            $BootCtrlHexString_s =<HEXFile>;

            #BootMode patch - only if necessary
            if ($BootCtrl_CpuFam eq "MCU_RB_IFX_UC1")
            {
                @BootCtrlHexString_array = split(/\n/, $BootCtrlHexString_s);
                $BootCtrlHexString_array_size = @BootCtrlHexString_array;

                #working only with the array element 1
                #:1000000098010080680259B3E0BA0080FCBF00800C
                # extract the data without ':' and without CS
                $BootCtrlHex_tmp_s = substr($BootCtrlHexString_array[1], 1, length($BootCtrlHexString_array[1]) - 3);

                #split the string into 3 string
                $string1 = substr($BootCtrlHex_tmp_s, 0, 16);
                $BootModeIndex = substr($BootCtrlHex_tmp_s,16,4);
                $string3 = substr($BootCtrlHex_tmp_s, 20);
                $string2_hex = hex($BootModeIndex);

                if($BootCtrlCfg_h{LCL0}!~ m/true/i)
                {
                    $string2_hex &= ~(0x1);
                    conf_process::Log("disable LCL0 - BMI value was modified to .. \"$string2_hex\".");
                }
                else
                {
                    $string2_hex = $string2_hex | 0x01;
                    conf_process::Log("enable LCL0 - BMI value was modified to .. \"$string2_hex\".");
                }
                $BootModeIndex = sprintf ("%4X", $string2_hex);
                $BootCtrlHex_tmp_s =  ':' . $string1 .  $BootModeIndex .  $string3;
                $HexCS2 = HexCalculateCS($BootCtrlHex_tmp_s);
                $BootCtrlHex_tmp_s = $BootCtrlHex_tmp_s . $HexCS2;
                $BootCtrlHexString_array[1] = $BootCtrlHex_tmp_s;
                $BootCtrlHexString_s = join("\n", @BootCtrlHexString_array);
            }

        }
        close(HEXFile);
        conf_process::Log("Writing generated file \"$nameGenFileHex_s\".");
        conf_process::GenerateFile($dirDestination_s . $nameGenFileHex_s, $BootCtrlHexString_s);
    }
}


#----------------------------------------------------------------------------------------------------------------------
# GenCanFDRValue: Generates the FDR register value
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to Bootctrl config [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenCanFDRValue {
    # Store supplied information
    my ($ecuc_ph, $ecuVar_ph, $nameAction_s, $config_tag_name, $type, $default, $localData_ph) = @_;
    my $FracValue_s;


    # for all devices fCAN is 40MHz, because f_eray is used as clock source
    $FracValue_s = 0x43FE;


    $localData_ph->{XMLTag} = $config_tag_name;
    $localData_ph->{Value} = $FracValue_s;
    $localData_ph->{DataType} = $type;
}


#----------------------------------------------------------------------------------------------------------------------
# GenCanNBTRValue: Generates the NBTR register value for the baud rate
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to Bootctrl config [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenCanNBTRValue {
    # Store supplied information
    my ($ecuc_ph, $ecuVar_ph, $nameAction_s, $config_tag_name, $type, $default, $localData_ph) = @_;

    my $NBTRValue_s = "";
    my $tmpbdr;
    my %Baudrate = (
        MCU_RB_IFX_UC1_DEV2_B     => {      CAN_1M   => {
                                                         NBTRValue => "0x3E41",
                                                         Baudrate  => "1000000",
                                                        },
                                            CAN_500k => {
                                                         NBTRValue => "0x2B44",
                                                         Baudrate  => "500000",
                                                        },
                                            CAN_250k => {
                                                         NBTRValue => "0x2B49",
                                                         Baudrate  => "250000",
                                                        }
                                   },
        MCU_RB_IFX_UC1_DEV3_C   => {        CAN_1M   => {
                                                         NBTRValue => "0x3E41",
                                                         Baudrate  => "1000000",
                                                        },
                                            CAN_500k => {
                                                         NBTRValue => "0x2B44",
                                                         Baudrate  => "500000",
                                                        },
                                            CAN_250k => {
                                                         NBTRValue => "0x2B49",
                                                         Baudrate  => "250000",
                                                        }
                                   },
        MCU_RB_IFX_UC1_DEV3_D   => {        CAN_1M   => {
                                                         NBTRValue => "0x3E41",
                                                         Baudrate  => "1000000",
                                                        },
                                            CAN_500k => {
                                                         NBTRValue => "0x2B44",
                                                         Baudrate  => "500000",
                                                        },
                                            CAN_250k => {
                                                         NBTRValue => "0x2B49",
                                                         Baudrate  => "250000",
                                                        }
                                   },
        MCU_RB_IFX_UC1_DEV4_B   => {        CAN_1M   => {
                                                         NBTRValue => "0x3E41",
                                                         Baudrate  => "1000000",
                                                        },
                                            CAN_500k => {
                                                         NBTRValue => "0x2B44",
                                                         Baudrate  => "500000",
                                                        },
                                            CAN_250k => {
                                                         NBTRValue => "0x2B49",
                                                         Baudrate  => "250000",
                                                        }
                                   },
        MCU_RB_JDP_UC1_DEV3_C2  => {        CAN_1M   => {
                                                         NBTRValue => "0x0010F21",
                                                         Baudrate  => "1000000",
                                                        },
                                            CAN_500k => {
                                                         NBTRValue => "0x00040B21",
                                                         Baudrate  => "500000",
                                                        },
                                            CAN_250k => {
                                                         NBTRValue => "0x00090B21",
                                                         Baudrate  => "250000",
                                                        }
                                   },
        MCU_RB_JDP_UC1_DEV4_C2  => {        CAN_1M   => {
                                                         NBTRValue => "0x0010F21",
                                                         Baudrate  => "1000000",
                                                        },
                                            CAN_500k => {
                                                         NBTRValue => "0x00040B21",
                                                         Baudrate  => "500000",
                                                        },
                                            CAN_250k => {
                                                         NBTRValue => "0x00090B21",
                                                         Baudrate  => "250000",
                                                        }
                                   },
        MCU_RB_JDP_UC1_DEV2_C2  => {        CAN_1M   => {
                                                         NBTRValue => "0x0000F21",
                                                         Baudrate  => "1000000",
                                                        },
                                            CAN_500k => {
                                                         NBTRValue => "0x00010F21",
                                                         Baudrate  => "500000",
                                                        },
                                            CAN_250k => {
                                                         NBTRValue => "0x00040b21",
                                                         Baudrate  => "250000",
                                                        }
                                   },
        MCU_RB_ST_UC1_DEV3PLUS_C1  => {     CAN_1M   => {
                                                         NBTRValue => "0x0010F21",
                                                         Baudrate  => "1000000",
                                                        },
                                            CAN_500k => {
                                                         NBTRValue => "0x00040B21",
                                                         Baudrate  => "500000",
                                                        },
                                            CAN_250k => {
                                                         NBTRValue => "0x00090B21",
                                                         Baudrate  => "250000",
                                                        }
                                   },
                  );

    my $ReqBaudrate = $ecuc_ph->{rba_BootCtrlCanBdr}->{content};
    foreach my $device(sort keys %Baudrate) {
        my $x_ph = $Baudrate{$device};
        foreach $tmpbdr(sort keys %{$x_ph}) {
            if ($device eq $BootCtrl_CpuType) {
        if ($tmpbdr eq $ReqBaudrate) {
                    $NBTRValue_s = $Baudrate{$device}{$tmpbdr}{NBTRValue};
        }
            }
        }
    }
    if ($NBTRValue_s eq "") {
        conf_process::Exit("\n# Error: Baudrate $ReqBaudrate not supported !\n");
    }

    $localData_ph->{XMLTag} = $config_tag_name;
    $localData_ph->{Value} = $NBTRValue_s;
    $localData_ph->{DataType} = $type;
}


#----------------------------------------------------------------------------------------------------------------------
# GenCanPortConfig: Generates port config for can
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to Bootctrl config [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenCanPortConfig {
    # Store supplied information
    my ($ecuc_ph, $ecuVar_ph, $nameAction_s, $config_tag_name, $type, $default, $localData_ph) = @_;

    # CAN0 : Tx: P02.0  -> P2_IOCR0 =
    #        Rx: P02.1
    # CAN1 : Tx: P14.0  -> P14_IOCR0 =
    #        Rx: P14.1
    # CAN2 : Tx: P15.0  -> P15_IOCR0 = IFX_DEV2&3
    #        Rx: P15.1
    # CAN2 : Tx: P02.2  -> P02_IOCR0 = IFX_Dev4
    #        Rx: P02.3
    # CAN3 : Tx: P32.3  -> P32_IOCR0 =
    #        Rx: P32.2

    my %CanNodes_h = (
        MCU_RB_IFX_UC1_DEV2_B     => {
                                            CAN_A => {
                                                        CanPortrAdr  => 0xF003A210,
                                                        CanPortrMask => 0x0000FFFF,
                                                        CanPortValue => 0x000000A8
                                                    },
                                            CAN_B => {
                                                        CanPortrAdr  => 0xF003B410,
                                                        CanPortrMask => 0x0000FFFF,
                                                        CanPortValue => 0x000000A8
                                                    },
                                            CAN_C => {
                                                        CanPortrAdr  => 0xF003B510,
                                                        CanPortrMask => 0x0000FFFF,
                                                        CanPortValue => 0x000000A8
                                                    },
                                            CAN_D => {
                                                        CanPortrAdr  => 0xF003D210,
                                                        CanPortrMask => 0xFFFF0000,
                                                        CanPortValue => 0xA8000000
                                                    }
                                   },
        MCU_RB_IFX_UC1_DEV3_C     => {
                                            CAN_A => {
                                                        CanPortrAdr  => 0xF003A210,
                                                        CanPortrMask => 0x0000FFFF,
                                                        CanPortValue => 0x000000A8
                                                    },
                                            CAN_B => {
                                                        CanPortrAdr  => 0xF003B410,
                                                        CanPortrMask => 0x0000FFFF,
                                                        CanPortValue => 0x000000A8
                                                    },
                                            CAN_C => {
                                                        CanPortrAdr  => 0xF003B510,
                                                        CanPortrMask => 0x0000FFFF,
                                                        CanPortValue => 0x000000A8
                                                    },
                                            CAN_D => {
                                                        CanPortrAdr  => 0xF003D210,
                                                        CanPortrMask => 0xFFFF0000,
                                                        CanPortValue => 0xA8000000
                                                    }
                                   },
        MCU_RB_IFX_UC1_DEV3_D     => {
                                            CAN_A => {
                                                        CanPortrAdr  => 0xF003A210,
                                                        CanPortrMask => 0x0000FFFF,
                                                        CanPortValue => 0x000000A8
                                                    },
                                            CAN_B => {
                                                        CanPortrAdr  => 0xF003B410,
                                                        CanPortrMask => 0x0000FFFF,
                                                        CanPortValue => 0x000000A8
                                                    },
                                            CAN_C => {
                                                        CanPortrAdr  => 0xF003B510,
                                                        CanPortrMask => 0x0000FFFF,
                                                        CanPortValue => 0x000000A8
                                                    },
                                            CAN_D => {
                                                        CanPortrAdr  => 0xF003D210,
                                                        CanPortrMask => 0xFFFF0000,
                                                        CanPortValue => 0xA8000000
                                                    }
                                   },
        MCU_RB_IFX_UC1_DEV4_B   => {
                                            CAN_A => {
                                                        CanPortrAdr  => 0xF003A210,
                                                        CanPortrMask => 0x0000FFFF,
                                                        CanPortValue => 0x000000A8
                                                    },
                                            CAN_B => {
                                                        CanPortrAdr  => 0xF003B410,
                                                        CanPortrMask => 0x0000FFFF,
                                                        CanPortValue => 0x000000A8
                                                    },
                                            CAN_C => {
                                                        CanPortrAdr  => 0xF003A210,
                                                        CanPortrMask => 0xFFFF0000,
                                                        CanPortValue => 0x00A80000
                                                    },
                                            CAN_D => {
                                                        CanPortrAdr  => 0xF003D210,
                                                        CanPortrMask => 0xFFFF0000,
                                                        CanPortValue => 0xA8000000
                                                    }
                                   },
        MCU_RB_JDP_UC1_DEV3_C2  => {
                                            M_CAN_1_TX1 => {
                                                              CanPortrAdrTx  => 0xFFFC0268,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_TX2  => {
                                                              CanPortrAdrTx  => 0xFFFC0270,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_TX3  => {
                                                              CanPortrAdrTx  => 0xFFFC0504,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_TX4  => {
                                                              CanPortrAdrTx  => 0xFFFC050C,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX1  => {
                                                              CanPortrAdrTx  => 0xFFFC0248,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX2  => {
                                                              CanPortrAdrTx  => 0xFFFC02E4,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX3  => {
                                                              CanPortrAdrTx  => 0xFFFC041C,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX4  => {
                                                              CanPortrAdrTx  => 0xFFFC0498,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX5  => {
                                                              CanPortrAdrTx  => 0xFFFC0568,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_3_TX1  => {
                                                              CanPortrAdrTx  => 0xFFFC02C0,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_3_TX2  => {
                                                              CanPortrAdrTx  => 0xFFFC03BC,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_3_TX3  => {
                                                              CanPortrAdrTx  => 0xFFFC0484,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_RX1  => {
                                                              CanPortrAdrRx  => 0xFFFC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000001
                                                           },
                                            M_CAN_1_RX2  => {
                                                              CanPortrAdrRx  => 0xFFFC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000002
                                                           },
                                            M_CAN_1_RX3  => {
                                                              CanPortrAdrRx  => 0xFFFC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000003
                                                           },
                                            M_CAN_1_RX4  => {
                                                              CanPortrAdrRx  => 0xFFFC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000004
                                                           },
                                            M_CAN_2_RX1  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000001
                                                           },
                                            M_CAN_2_RX2  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000002
                                                           },
                                            M_CAN_2_RX3  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000003
                                                           },
                                            M_CAN_2_RX4  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000004
                                                           },
                                            M_CAN_2_RX5  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000005
                                                           },
                                            M_CAN_2_RX6  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000006
                                                           },
                                            M_CAN_2_RX7  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000007
                                                           },
                                            M_CAN_3_RX1  => {
                                                              CanPortrAdrRx  => 0xFFFC0E20,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000001
                                                           },
                                            M_CAN_3_RX2  => {
                                                              CanPortrAdrRx  => 0xFFFC0E20,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000002
                                                           },
                                            M_CAN_3_RX3  => {
                                                              CanPortrAdrRx  => 0xFFFC0E20,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000003
                                                           },
                                            M_CAN_1_RX1_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0274,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_1_RX2_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC026C,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_1_RX3_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0510,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_1_RX4_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0500,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX1_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0274,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX2_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC026C,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX3_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC02E0,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX4_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0244,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX5_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0424,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX6_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0394,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX7_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC049C,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_3_RX1_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0340,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_3_RX2_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0480,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_3_RX3_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC03B8,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                   },



		MCU_RB_ST_UC1_DEV3PLUS_C1  => {
                                            M_CAN_1_TX1 => {
                                                              CanPortrAdrTx  => 0xF7FC0268,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_TX2  => {
                                                              CanPortrAdrTx  => 0xF7FC0270,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_TX3  => {
                                                              CanPortrAdrTx  => 0xF7FC0504,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_TX4  => {
                                                              CanPortrAdrTx  => 0xF7FC050C,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX1  => {
                                                              CanPortrAdrTx  => 0xF7FC0248,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX2  => {
                                                              CanPortrAdrTx  => 0xF7FC02E4,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX3  => {
                                                              CanPortrAdrTx  => 0xF7FC041C,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX4  => {
                                                              CanPortrAdrTx  => 0xF7FC0498,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX5  => {
                                                              CanPortrAdrTx  => 0xF7FC0568,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_3_TX1  => {
                                                              CanPortrAdrTx  => 0xF7FC02C0,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_3_TX2  => {
                                                              CanPortrAdrTx  => 0xF7FC03BC,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_3_TX3  => {
                                                              CanPortrAdrTx  => 0xF7FC0484,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_RX1  => {
                                                              CanPortrAdrRx  => 0xF7FC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000001
                                                           },
                                            M_CAN_1_RX2  => {
                                                              CanPortrAdrRx  => 0xF7FC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000002
                                                           },
                                            M_CAN_1_RX3  => {
                                                              CanPortrAdrRx  => 0xF7FC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000003
                                                           },
                                            M_CAN_1_RX4  => {
                                                              CanPortrAdrRx  => 0xF7FC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000004
                                                           },
                                            M_CAN_2_RX1  => {
                                                              CanPortrAdrRx  => 0xF7FC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000001
                                                           },
                                            M_CAN_2_RX2  => {
                                                              CanPortrAdrRx  => 0xF7FC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000002
                                                           },
                                            M_CAN_2_RX3  => {
                                                              CanPortrAdrRx  => 0xF7FC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000003
                                                           },
                                            M_CAN_2_RX4  => {
                                                              CanPortrAdrRx  => 0xF7FC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000004
                                                           },
                                            M_CAN_2_RX5  => {
                                                              CanPortrAdrRx  => 0xF7FC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000005
                                                           },
                                            M_CAN_2_RX6  => {
                                                              CanPortrAdrRx  => 0xF7FC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000006
                                                           },
                                            M_CAN_2_RX7  => {
                                                              CanPortrAdrRx  => 0xF7FC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000007
                                                           },
                                            M_CAN_3_RX1  => {
                                                              CanPortrAdrRx  => 0xF7FC0E20,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000001
                                                           },
                                            M_CAN_3_RX2  => {
                                                              CanPortrAdrRx  => 0xF7FC0E20,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000002
                                                           },
                                            M_CAN_3_RX3  => {
                                                              CanPortrAdrRx  => 0xF7FC0E20,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000003
                                                           },
                                            M_CAN_1_RX1_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC0274,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_1_RX2_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC026C,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_1_RX3_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC0510,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_1_RX4_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC0500,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX1_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC0274,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX2_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC026C,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX3_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC02E0,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX4_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC0244,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX5_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC0424,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX6_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC0394,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX7_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC049C,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_3_RX1_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC0340,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_3_RX2_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC0480,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_3_RX3_IP  => {
                                                              CanPortrAdrRxIp  => 0xF7FC03B8,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                   },


        MCU_RB_JDP_UC1_DEV4_C2  => {
                                            M_CAN_1_TX1 => {
                                                              CanPortrAdrTx  => 0xFFFC0268,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_TX2  => {
                                                              CanPortrAdrTx  => 0xFFFC0270,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_TX3  => {
                                                              CanPortrAdrTx  => 0xFFFC0504,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_TX4  => {
                                                              CanPortrAdrTx  => 0xFFFC050C,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX1  => {
                                                              CanPortrAdrTx  => 0xFFFC0248,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX2  => {
                                                              CanPortrAdrTx  => 0xFFFC02E4,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX3  => {
                                                              CanPortrAdrTx  => 0xFFFC041C,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX4  => {
                                                              CanPortrAdrTx  => 0xFFFC0498,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX5  => {
                                                              CanPortrAdrTx  => 0xFFFC0568,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_3_TX1  => {
                                                              CanPortrAdrTx  => 0xFFFC02C0,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_3_TX2  => {
                                                              CanPortrAdrTx  => 0xFFFC03BC,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_3_TX3  => {
                                                              CanPortrAdrTx  => 0xFFFC0484,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_RX1  => {
                                                              CanPortrAdrRx  => 0xFFFC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000001
                                                           },
                                            M_CAN_1_RX2  => {
                                                              CanPortrAdrRx  => 0xFFFC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000002
                                                           },
                                            M_CAN_1_RX3  => {
                                                              CanPortrAdrRx  => 0xFFFC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000003
                                                           },
                                            M_CAN_1_RX4  => {
                                                              CanPortrAdrRx  => 0xFFFC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000004
                                                           },
                                            M_CAN_2_RX1  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000001
                                                           },
                                            M_CAN_2_RX2  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000002
                                                           },
                                            M_CAN_2_RX3  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000003
                                                           },
                                            M_CAN_2_RX4  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000004
                                                           },
                                            M_CAN_2_RX5  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000005
                                                           },
                                            M_CAN_2_RX6  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000006
                                                           },
                                            M_CAN_2_RX7  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000007
                                                           },
                                            M_CAN_3_RX1  => {
                                                              CanPortrAdrRx  => 0xFFFC0E20,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000001
                                                           },
                                            M_CAN_3_RX2  => {
                                                              CanPortrAdrRx  => 0xFFFC0E20,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000002
                                                           },
                                            M_CAN_3_RX3  => {
                                                              CanPortrAdrRx  => 0xFFFC0E20,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000003
                                                           },
                                            M_CAN_1_RX1_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0274,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_1_RX2_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC026C,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_1_RX3_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0510,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_1_RX4_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0500,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX1_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0274,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX2_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC026C,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX3_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC02E0,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX4_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0244,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX5_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0424,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX6_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0394,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX7_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC049C,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_3_RX1_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0340,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_3_RX2_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0480,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_3_RX3_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC03B8,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                   },
        MCU_RB_JDP_UC1_DEV2_C2  => {
                                            M_CAN_1_TX1 => {
                                                              CanPortrAdrTx  => 0xFFFC0268,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_TX2  => {
                                                              CanPortrAdrTx  => 0xFFFC0270,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_TX3  => {
                                                              CanPortrAdrTx  => 0xFFFC0504,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_TX4  => {
                                                              CanPortrAdrTx  => 0xFFFC050C,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX1  => {
                                                              CanPortrAdrTx  => 0xFFFC0248,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX2  => {
                                                              CanPortrAdrTx  => 0xFFFC02E4,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX3  => {
                                                              CanPortrAdrTx  => 0xFFFC041C,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX4  => {
                                                              CanPortrAdrTx  => 0xFFFC0498,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_2_TX5  => {
                                                              CanPortrAdrTx  => 0xFFFC0568,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_3_TX1  => {
                                                              CanPortrAdrTx  => 0xFFFC02C0,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_3_TX2  => {
                                                              CanPortrAdrTx  => 0xFFFC03BC,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_3_TX3  => {
                                                              CanPortrAdrTx  => 0xFFFC0484,
                                                              CanPortrMaskTx => 0xFFFF000F,
                                                              CanPortValueTx => 0x12890001
                                                           },
                                            M_CAN_1_RX1  => {
                                                              CanPortrAdrRx  => 0xFFFC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000001
                                                           },
                                            M_CAN_1_RX2  => {
                                                              CanPortrAdrRx  => 0xFFFC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000002
                                                           },
                                            M_CAN_1_RX3  => {
                                                              CanPortrAdrRx  => 0xFFFC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000003
                                                           },
                                            M_CAN_1_RX4  => {
                                                              CanPortrAdrRx  => 0xFFFC0E18,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000004
                                                           },
                                            M_CAN_2_RX1  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000001
                                                           },
                                            M_CAN_2_RX2  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000002
                                                           },
                                            M_CAN_2_RX3  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000003
                                                           },
                                            M_CAN_2_RX4  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000004
                                                           },
                                            M_CAN_2_RX5  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000005
                                                           },
                                            M_CAN_2_RX6  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000006
                                                           },
                                            M_CAN_2_RX7  => {
                                                              CanPortrAdrRx  => 0xFFFC0E1C,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000007
                                                           },
                                            M_CAN_3_RX1  => {
                                                              CanPortrAdrRx  => 0xFFFC0E20,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000001
                                                           },
                                            M_CAN_3_RX2  => {
                                                              CanPortrAdrRx  => 0xFFFC0E20,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000002
                                                           },
                                            M_CAN_3_RX3  => {
                                                              CanPortrAdrRx  => 0xFFFC0E20,
                                                              CanPortrMaskRx => 0x0000000F,
                                                              CanPortValueRx => 0x00000003
                                                           },
                                            M_CAN_1_RX1_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0274,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_1_RX2_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC026C,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_1_RX3_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0510,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_1_RX4_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0500,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX1_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0274,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX2_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC026C,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX3_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC02E0,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX4_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0244,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX5_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0424,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX6_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0394,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_2_RX7_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC049C,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_3_RX1_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0340,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_3_RX2_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC0480,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           },
                                            M_CAN_3_RX3_IP  => {
                                                              CanPortrAdrRxIp  => 0xFFFC03B8,
                                                              CanPortrMaskRxIp => 0x00FF0000,
                                                              CanPortValueRxIp => 0x001C0000
                                                           }
                                      },

                           );
    my $cannode;

    $localData_ph->{XMLTag} = $config_tag_name;
    $localData_ph->{DataType} = $type;

    if ($BootCtrl_CpuFam eq "MCU_RB_JDP_UC1") {
        if (($config_tag_name eq "rba_BootCtrlCanPortAdrTx") || ($config_tag_name eq  "rba_BootCtrlCanPortMskTx") || ($config_tag_name eq"rba_BootCtrlCanPortValueTx" )) {
            $cannode = $ecuc_ph->{rba_BootCtrlCanTx}->{content};
        }
        elsif(($config_tag_name eq "rba_BootCtrlCanPortAdrRx") || ($config_tag_name eq "rba_BootCtrlCanPortMskRx") || ($config_tag_name eq"rba_BootCtrlCanPortValueRx" )) {
              $cannode = $ecuc_ph->{rba_BootCtrlCanRx}->{content};
        }
        elsif(($config_tag_name eq "rba_BootCtrlCanPortAdrRxIp") || ($config_tag_name eq "rba_BootCtrlCanPortMskRxIp") || ($config_tag_name eq "rba_BootCtrlCanPortValueRxIp" )) {
              $cannode = $ecuc_ph->{rba_BootCtrlCanRxIp}->{content};
        }
    }
    else {
        $cannode = $ecuc_ph->{rba_BootCtrlCanNode}->{content};
    }

    if ($BootCtrl_CpuFam eq "MCU_RB_JDP_UC1") {
        if ($config_tag_name eq "rba_BootCtrlCanPortAdrTx") {
            $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{CanPortrAdrTx};
        }
        elsif ($config_tag_name eq "rba_BootCtrlCanPortMskTx") {
            $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{CanPortrMaskTx};
        }
        elsif ($config_tag_name eq "rba_BootCtrlCanPortValueTx") {
            $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{CanPortValueTx};
        }
        elsif ($config_tag_name eq "rba_BootCtrlCanPortAdrRx") {
            $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{CanPortrAdrRx};
        }
        elsif ($config_tag_name eq "rba_BootCtrlCanPortMskRx") {
            $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{CanPortrMaskRx};
        }
        elsif ($config_tag_name eq "rba_BootCtrlCanPortValueRx") {
            $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{CanPortValueRx};
        }
        elsif ($config_tag_name eq "rba_BootCtrlCanPortAdrRxIp") {
            $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{CanPortrAdrRxIp};
        }
        elsif ($config_tag_name eq "rba_BootCtrlCanPortMskRxIp") {
            $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{CanPortrMaskRxIp};
        }
        elsif ($config_tag_name eq "rba_BootCtrlCanPortValueRxIp") {
            $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{CanPortValueRxIp};
        }
        elsif ($config_tag_name eq "rba_BootCtrl_TxRxCanPort01Adr") {
            if (defined($ecuc_ph->{$config_tag_name}->{content})){
                $localData_ph->{Value} = $ecuc_ph->{$config_tag_name}->{content};
            }
        }
        elsif ($config_tag_name eq "rba_BootCtrl_TxRxCanPort01Val") {
            if (defined($ecuc_ph->{$config_tag_name}->{content})){
                $localData_ph->{Value} = $ecuc_ph->{$config_tag_name}->{content};
            }
        }
        elsif ($config_tag_name eq "rba_BootCtrl_TxRxCanPort02Adr") {
            if (defined($ecuc_ph->{$config_tag_name}->{content})){
                $localData_ph->{Value} = $ecuc_ph->{$config_tag_name}->{content};
            }
        }
        elsif ($config_tag_name eq "rba_BootCtrl_TxRxCanPort02Val") {
            if (defined($ecuc_ph->{$config_tag_name}->{content})){
                $localData_ph->{Value} = $ecuc_ph->{$config_tag_name}->{content};
            }
        }
        elsif ($config_tag_name eq "rba_BootCtrl_TxRxCanPort02Val") {
            if (defined($ecuc_ph->{$config_tag_name}->{content})){
                $localData_ph->{Value} = $ecuc_ph->{$config_tag_name}->{content};
            }
        }
        elsif ($config_tag_name eq "rba_BootCtrl_TxRxCanPort03Adr") {
            if (defined($ecuc_ph->{$config_tag_name}->{content})){
                $localData_ph->{Value} = $ecuc_ph->{$config_tag_name}->{content};
            }
        }
        elsif ($config_tag_name eq "rba_BootCtrl_TxRxCanPort04Adr") {
            if (defined($ecuc_ph->{$config_tag_name}->{content})){
                $localData_ph->{Value} = $ecuc_ph->{$config_tag_name}->{content};
            }
        }
        elsif ($config_tag_name eq "rba_BootCtrl_TxRxCanPort3Val") {
            if (defined($ecuc_ph->{$config_tag_name}->{content})){
                $localData_ph->{Value} = $ecuc_ph->{$config_tag_name}->{content};
            }
        }
        elsif ($config_tag_name eq "rba_BootCtrl_TxRxCanPort4Val") {
            if (defined($ecuc_ph->{$config_tag_name}->{content})){
                $localData_ph->{Value} = $ecuc_ph->{$config_tag_name}->{content};
            }
        }

    }
    else
    {
        if ($config_tag_name eq "rba_BootCtrlCanPortAdr") {
            $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{CanPortrAdr};
        }
        if ($config_tag_name eq "rba_BootCtrlCanPortMsk") {
            $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{CanPortrMask};
        }
        if ($config_tag_name eq "rba_BootCtrlCanPortValue") {
            $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{CanPortValue};
        }
    }
}

#----------------------------------------------------------------------------------------------------------------------
# Libraray functions, which could be moved later in central lib
#----------------------------------------------------------------------------------------------------------------------

#----------------------------------------------------------------------------------------------------------------------
# Get_EcucBooleanParamDef: check if configured value is allowed and return correct configuration value
#
# Parameters:
# $_[0]: Hash to upper structue, e.g. NvMCommon) [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucBooleanParamDef
{
    # Store supplied information
    my ($ecuc_ph, $ecuVar_ph, $nameAction_s, $config_tag_name, $type, $default, $localData_ph) = @_;

    # Validate supplied parameter value and convert into numeric value
    my $ConfValue = 'false';

    # Check if configuration tag exists
    if (defined($ecuc_ph->{$config_tag_name}->{content})){
        $ConfValue = $ecuc_ph->{$config_tag_name}->{content};

        # (3) check if the configured value is in the allowes range
        if ( ($ConfValue !~ m/true/i) && ($ConfValue !~ m/false/i) && ($ConfValue !~ m/yes/i) && ($ConfValue !~ m/no/i)){
            conf_process::Exit("ERROR ($nameAction_s): $ConfValue is not in allowed range $config_tag_name\[TRUE | FALSE | YES | NO\]!");
        }
        $localData_ph->{XMLTag} = $config_tag_name;
        $localData_ph->{Value} = $ConfValue;
        $localData_ph->{DataType} = $type;
    }
}

#----------------------------------------------------------------------------------------------------------------------
# Get_EcucCanNodeParamDef: Check the configuration of the can node
#
# Parameters:
# $_[0]: Hash to upper structue, e.g. NvMCommon) [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
# $_[4]: pointer to result structure [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucCanNodeParamDef
{
    # Store supplied information
    my ($ecuc_ph, $ecuVar_ph, $nameAction_s, $config_tag_name, $type, $default, $localData_ph) = @_;

    # Validate supplied parameter value and convert into numeric value
    my $ConfValue = 'false';

    my %CanNodes_h = (
        MCU_RB_IFX_UC1_DEV2_B     => {
                                        CAN_A => "valid",
                                        CAN_B => "valid",
                                        CAN_C => "valid",
                                        CAN_D => "valid",
                                   },
        MCU_RB_IFX_UC1_DEV3_C   => {
                                        CAN_A => "valid",
                                        CAN_B => "valid",
                                        CAN_C => "valid",
                                        CAN_D => "valid",
                                   },
        MCU_RB_IFX_UC1_DEV3_D   => {
                                        CAN_A => "valid",
                                        CAN_B => "valid",
                                        CAN_C => "valid",
                                        CAN_D => "valid",
                                   },
        MCU_RB_IFX_UC1_DEV4_B   => {
                                        CAN_A => "valid",
                                        CAN_B => "valid",
                                        CAN_C => "valid",
                                        CAN_D => "valid",
                                   },
        MCU_RB_JDP_UC1_DEV3_C2  => {
                                        M_CAN_1 => "valid",
                                        M_CAN_2 => "valid",
                                        M_CAN_3 => "valid",
                                        M_CAN_1_TX1 => "valid",
                                        M_CAN_1_TX2 => "valid",
                                        M_CAN_1_TX3 => "valid",
                                        M_CAN_1_TX4 => "valid",
                                        M_CAN_2_TX1 => "valid",
                                        M_CAN_2_TX2 => "valid",
                                        M_CAN_2_TX3 => "valid",
                                        M_CAN_2_TX4 => "valid",
                                        M_CAN_2_TX5 => "valid",
                                        M_CAN_3_TX1 => "valid",
                                        M_CAN_3_TX2 => "valid",
                                        M_CAN_3_TX3 => "valid",
                                        M_CAN_1_RX1 => "valid",
                                        M_CAN_1_RX2 => "valid",
                                        M_CAN_1_RX3 => "valid",
                                        M_CAN_1_RX4 => "valid",
                                        M_CAN_2_RX1 => "valid",
                                        M_CAN_2_RX2 => "valid",
                                        M_CAN_2_RX3 => "valid",
                                        M_CAN_2_RX4 => "valid",
                                        M_CAN_2_RX5 => "valid",
                                        M_CAN_2_RX6 => "valid",
                                        M_CAN_2_RX7 => "valid",
                                        M_CAN_3_RX1 => "valid",
                                        M_CAN_3_RX2 => "valid",
                                        M_CAN_3_RX3 => "valid",
                                        M_CAN_1_RX1_IP => "valid",
                                        M_CAN_1_RX2_IP => "valid",
                                        M_CAN_1_RX3_IP => "valid",
                                        M_CAN_1_RX4_IP => "valid",
                                        M_CAN_2_RX1_IP => "valid",
                                        M_CAN_2_RX2_IP => "valid",
                                        M_CAN_2_RX3_IP => "valid",
                                        M_CAN_2_RX4_IP => "valid",
                                        M_CAN_2_RX5_IP => "valid",
                                        M_CAN_2_RX6_IP => "valid",
                                        M_CAN_2_RX7_IP => "valid",
                                        M_CAN_3_RX1_IP => "valid",
                                        M_CAN_3_RX2_IP => "valid",
                                        M_CAN_3_RX3_IP => "valid",
                                   },
        MCU_RB_JDP_UC1_DEV4_C2  => {
                                        M_CAN_1 => "valid",
                                        M_CAN_2 => "valid",
                                        M_CAN_3 => "valid",
                                        M_CAN_1_TX1 => "valid",
                                        M_CAN_1_TX2 => "valid",
                                        M_CAN_1_TX3 => "valid",
                                        M_CAN_1_TX4 => "valid",
                                        M_CAN_2_TX1 => "valid",
                                        M_CAN_2_TX2 => "valid",
                                        M_CAN_2_TX3 => "valid",
                                        M_CAN_2_TX4 => "valid",
                                        M_CAN_2_TX5 => "valid",
                                        M_CAN_3_TX1 => "valid",
                                        M_CAN_3_TX2 => "valid",
                                        M_CAN_3_TX3 => "valid",
                                        M_CAN_1_RX1 => "valid",
                                        M_CAN_1_RX2 => "valid",
                                        M_CAN_1_RX3 => "valid",
                                        M_CAN_1_RX4 => "valid",
                                        M_CAN_2_RX1 => "valid",
                                        M_CAN_2_RX2 => "valid",
                                        M_CAN_2_RX3 => "valid",
                                        M_CAN_2_RX4 => "valid",
                                        M_CAN_2_RX5 => "valid",
                                        M_CAN_2_RX6 => "valid",
                                        M_CAN_2_RX7 => "valid",
                                        M_CAN_3_RX1 => "valid",
                                        M_CAN_3_RX2 => "valid",
                                        M_CAN_3_RX3 => "valid",
                                        M_CAN_1_RX1_IP => "valid",
                                        M_CAN_1_RX2_IP => "valid",
                                        M_CAN_1_RX3_IP => "valid",
                                        M_CAN_1_RX4_IP => "valid",
                                        M_CAN_2_RX1_IP => "valid",
                                        M_CAN_2_RX2_IP => "valid",
                                        M_CAN_2_RX3_IP => "valid",
                                        M_CAN_2_RX4_IP => "valid",
                                        M_CAN_2_RX5_IP => "valid",
                                        M_CAN_2_RX6_IP => "valid",
                                        M_CAN_2_RX7_IP => "valid",
                                        M_CAN_3_RX1_IP => "valid",
                                        M_CAN_3_RX2_IP => "valid",
                                        M_CAN_3_RX3_IP => "valid",
                                   },
        MCU_RB_JDP_UC1_DEV2_C2  => {
                                        M_CAN_1 => "valid",
                                        M_CAN_2 => "valid",
                                        M_CAN_3 => "valid",
                                        M_CAN_1_TX1 => "valid",
                                        M_CAN_1_TX2 => "valid",
                                        M_CAN_1_TX3 => "valid",
                                        M_CAN_1_TX4 => "valid",
                                        M_CAN_2_TX1 => "valid",
                                        M_CAN_2_TX2 => "valid",
                                        M_CAN_2_TX3 => "valid",
                                        M_CAN_2_TX4 => "valid",
                                        M_CAN_2_TX5 => "valid",
                                        M_CAN_3_TX1 => "valid",
                                        M_CAN_3_TX2 => "valid",
                                        M_CAN_3_TX3 => "valid",
                                        M_CAN_1_RX1 => "valid",
                                        M_CAN_1_RX2 => "valid",
                                        M_CAN_1_RX3 => "valid",
                                        M_CAN_1_RX4 => "valid",
                                        M_CAN_2_RX1 => "valid",
                                        M_CAN_2_RX2 => "valid",
                                        M_CAN_2_RX3 => "valid",
                                        M_CAN_2_RX4 => "valid",
                                        M_CAN_2_RX5 => "valid",
                                        M_CAN_2_RX6 => "valid",
                                        M_CAN_2_RX7 => "valid",
                                        M_CAN_3_RX1 => "valid",
                                        M_CAN_3_RX2 => "valid",
                                        M_CAN_3_RX3 => "valid",
                                        M_CAN_1_RX1_IP => "valid",
                                        M_CAN_1_RX2_IP => "valid",
                                        M_CAN_1_RX3_IP => "valid",
                                        M_CAN_1_RX4_IP => "valid",
                                        M_CAN_2_RX1_IP => "valid",
                                        M_CAN_2_RX2_IP => "valid",
                                        M_CAN_2_RX3_IP => "valid",
                                        M_CAN_2_RX4_IP => "valid",
                                        M_CAN_2_RX5_IP => "valid",
                                        M_CAN_2_RX6_IP => "valid",
                                        M_CAN_2_RX7_IP => "valid",
                                        M_CAN_3_RX1_IP => "valid",
                                        M_CAN_3_RX2_IP => "valid",
                                        M_CAN_3_RX3_IP => "valid",
                                   },
        MCU_RB_ST_UC1_DEV3PLUS_C1  => {
                                        M_CAN_1 => "valid",
                                        M_CAN_2 => "valid",
                                        M_CAN_3 => "valid",
                                        M_CAN_1_TX1 => "valid",
                                        M_CAN_1_TX2 => "valid",
                                        M_CAN_1_TX3 => "valid",
                                        M_CAN_1_TX4 => "valid",
                                        M_CAN_2_TX1 => "valid",
                                        M_CAN_2_TX2 => "valid",
                                        M_CAN_2_TX3 => "valid",
                                        M_CAN_2_TX4 => "valid",
                                        M_CAN_2_TX5 => "valid",
                                        M_CAN_3_TX1 => "valid",
                                        M_CAN_3_TX2 => "valid",
                                        M_CAN_3_TX3 => "valid",
                                        M_CAN_1_RX1 => "valid",
                                        M_CAN_1_RX2 => "valid",
                                        M_CAN_1_RX3 => "valid",
                                        M_CAN_1_RX4 => "valid",
                                        M_CAN_2_RX1 => "valid",
                                        M_CAN_2_RX2 => "valid",
                                        M_CAN_2_RX3 => "valid",
                                        M_CAN_2_RX4 => "valid",
                                        M_CAN_2_RX5 => "valid",
                                        M_CAN_2_RX6 => "valid",
                                        M_CAN_2_RX7 => "valid",
                                        M_CAN_3_RX1 => "valid",
                                        M_CAN_3_RX2 => "valid",
                                        M_CAN_3_RX3 => "valid",
                                        M_CAN_1_RX1_IP => "valid",
                                        M_CAN_1_RX2_IP => "valid",
                                        M_CAN_1_RX3_IP => "valid",
                                        M_CAN_1_RX4_IP => "valid",
                                        M_CAN_2_RX1_IP => "valid",
                                        M_CAN_2_RX2_IP => "valid",
                                        M_CAN_2_RX3_IP => "valid",
                                        M_CAN_2_RX4_IP => "valid",
                                        M_CAN_2_RX5_IP => "valid",
                                        M_CAN_2_RX6_IP => "valid",
                                        M_CAN_2_RX7_IP => "valid",
                                        M_CAN_3_RX1_IP => "valid",
                                        M_CAN_3_RX2_IP => "valid",
                                        M_CAN_3_RX3_IP => "valid",
                                   },
                     );

    # (1) check if configuration tag exists
    if (!defined($ecuc_ph->{$config_tag_name}->{content})){
            conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
    }else{
        # (2) copy content of $config_tag_name in a local variable
        $ConfValue = $ecuc_ph->{$config_tag_name}->{content};
    }

    # (3) check if the configured value is in the allowes range
    if (!exists ($CanNodes_h{$BootCtrl_CpuType}{$ConfValue})) {
            conf_process::Exit(
                "#\n" .
                "# ERROR in configuration script of BootCtrl:\n" .
                "#   Configured can node $ConfValue for XML tag $config_tag_name is not supported for machine type $BootCtrl_CpuType.\n" .
                "#   list of supported can nodes: " .
                   join(", ", sort(keys(%{$CanNodes_h{$BootCtrl_CpuType}}))) . "\n" .
                "#\n" .
                "#"
            );
    }

    $localData_ph->{XMLTag} = $config_tag_name;
    $localData_ph->{Value} = uc $ConfValue;
    $localData_ph->{DataType} = $type;
}


#----------------------------------------------------------------------------------------------------------------------
# Get_EcucCpuFreq: Check the configuration of the cpu frequency
#
# Parameters:
# $_[0]: Hash to upper structue [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
# $_[4]: pointer to result structure [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucCpuFreq
{
    # Store supplied information
    my ($ecuc_ph, $ecuVar_ph, $nameAction_s, $config_tag_name, $type, $default, $localData_ph) = @_;

    my $ConfValue = 0;
    my $lIndex_s = -1;

    # (1) check if configuration tag exists
    if (!defined($ecuc_ph->{$config_tag_name}->{content})){
            conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
    }
    else {
        # (2) copy content of $config_tag_name in a local variable
        $ConfValue = $ecuc_ph->{$config_tag_name}->{content};
    }

    for my $lTmpIdx_s (0.. $#{$BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{cpufreq}}) {
        if ($ConfValue eq $BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{cpufreq}[$lTmpIdx_s]) {
                $lIndex_s = $lTmpIdx_s;
        }
    }

    # if frequency could be found and is supported
    if (($lIndex_s == -1) || (($BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{Supported}[$lIndex_s]) ne "yes")) {
        my $lString_s;
        {
            local $" = ", ";
            $lString_s = "@{$BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{cpufreq}}";
        }
        conf_process::Exit(
           "#\n" .
           "# ERROR in configuration script of HSB:\n" .
           "#   Configured cpu frequency $ConfValue MHz for cpu type $BootCtrl_CpuType not supported \n" .
           "#   list of supported cpu frequencies for $BootCtrl_CpuType:\n" .
           "#    $lString_s MHz\n".
           "#"
        );
    }

    $localData_ph->{XMLTag} = $config_tag_name;
    $localData_ph->{Value} = uc $ConfValue;
    $localData_ph->{DataType} = $type;

    # Write config data to BootCtrlCfg hash
    $BootCtrlCfg_h{CPU_FREQ} = uc $ConfValue;
    $BootCtrlCfg_h{SYS_FREQ} = $BootCtrlCpuConf{$BootCtrl_CpuType}{Freq}{FreqDefines}{F_STM}[$lIndex_s];
}

#----------------------------------------------------------------------------------------------------------------------
# Get_EcucCanId: Check the configuration of the can id's
#
# Parameters:
# $_[0]: Hash to upper structue [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
# $_[4]: pointer to result structure [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucCanId
{
    # Store supplied information
    my ($ecuc_ph, $ecuVar_ph, $nameAction_s, $config_tag_name, $type, $default, $localData_ph) = @_;

    my $ConfValue = 0;

    # (1) check if configuration tag exists
    if (!defined($ecuc_ph->{$config_tag_name}->{content})){
            conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
    }
    else {
        # (2) copy content of $config_tag_name in a local variable
        $ConfValue = $ecuc_ph->{$config_tag_name}->{content};
    }

    $localData_ph->{XMLTag} = $config_tag_name;
    #$localData_ph->{Value} = (1 << 30) | (hex($ConfValue) << 18);
    $localData_ph->{Value} = Can_GenerateCanId($ConfValue, $nameAction_s, $config_tag_name);
    $localData_ph->{DataType} = $type;
}

#----------------------------------------------------------------------------------------------------------------------
# GenCanNodeConfig: Generates can node config
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to Bootctrl config [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenCanNodeConfig {
    # Store supplied information
    my ($ecuc_ph, $ecuVar_ph, $nameAction_s, $config_tag_name, $type, $default, $localData_ph) = @_;


    my $cannode;
    my %CanNodes_h =
    (
        MCU_RB_JDP_UC1_DEV3_C2  => {
                                        M_CAN_1 => {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0400,
                                                       TxBuf  => 0x0D00
                                                   },
                                        M_CAN_2 => {
                                                       StdId  => 0x0F00,
                                                       RxFifo => 0x1300,
                                                       TxBuf  => 0x1C00
                                                   },
                                        M_CAN_3 => {
                                                       StdId  => 0x2F00,
                                                       RxFifo => 0x3300,
                                                       TxBuf  => 0x3C00
                                                   }
                                    },
        MCU_RB_JDP_UC1_DEV2_C2  => {
                                        M_CAN_1 => {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0400,
                                                       TxBuf  => 0x0D00
                                                   },
                                        M_CAN_2 => {
                                                       StdId  => 0x0F00,
                                                       RxFifo => 0x1300,
                                                       TxBuf  => 0x1C00
                                                   },
                                        M_CAN_3 => {
                                                       StdId  => 0x2F00,
                                                       RxFifo => 0x3300,
                                                       TxBuf  => 0x3C00
                                                   }

                                    },
        MCU_RB_JDP_UC1_DEV4_C2  => {
                                        M_CAN_1 => {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0400,
                                                       TxBuf  => 0x0D00
                                                   },
                                        M_CAN_2 => {
                                                       StdId  => 0x0F00,
                                                       RxFifo => 0x1300,
                                                       TxBuf  => 0x1C00
                                                   },
                                        M_CAN_3 => {
                                                       StdId  => 0x2F00,
                                                       RxFifo => 0x3300,
                                                       TxBuf  => 0x3C00
                                                   }
                                    },
        # For IFX these values are only dummy
        MCU_RB_IFX_UC1_DEV2_B      => {
                                        CAN_A =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   },
                                        CAN_B =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   },
                                        CAN_C =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   },
                                        CAN_D =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   }
                                    },
        MCU_RB_IFX_UC1_DEV3_C     => {
                                        CAN_A =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   },
                                        CAN_B =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   },
                                        CAN_C =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   },
                                        CAN_D =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   }
                                    },
        MCU_RB_IFX_UC1_DEV3_D     => {
                                        CAN_A =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   },
                                        CAN_B =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   },
                                        CAN_C =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   },
                                        CAN_D =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   }
                                    },
        MCU_RB_IFX_UC1_DEV4_B     => {
                                        CAN_A =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   },
                                        CAN_B =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   },
                                        CAN_C =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   },
                                        CAN_D =>   {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0000,
                                                       TxBuf  => 0x0000
                                                   }
                                    },
        MCU_RB_ST_UC1_DEV3PLUS_C1  => {
                                        M_CAN_1 => {
                                                       StdId  => 0x0000,
                                                       RxFifo => 0x0400,
                                                       TxBuf  => 0x0D00
                                                   },
                                        M_CAN_2 => {
                                                       StdId  => 0x0F00,
                                                       RxFifo => 0x1300,
                                                       TxBuf  => 0x1C00
                                                   },
                                        M_CAN_3 => {
                                                       StdId  => 0x2F00,
                                                       RxFifo => 0x3300,
                                                       TxBuf  => 0x3C00
                                                   }
                                    },
                     );


    $cannode = $ecuc_ph->{rba_BootCtrlCanNode}->{content};
    if ($config_tag_name eq "rba_BootCtrlCanNodeStdID") {
        $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{StdId};
    }
    if ($config_tag_name eq "rba_BootCtrlCanNodeRxFifo") {
        $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{RxFifo};
        }
    if ($config_tag_name eq "rba_BootCtrlCanNodeTxBuffer") {
        $localData_ph->{Value} = $CanNodes_h{$BootCtrl_CpuType}{$cannode}{TxBuf};
    }
}

#----------------------------------------------------------------------------------------------------------------------
# Can_GenerateCanId: Genartion register value for can id
#
# Parameters:
# $_[0]: can id as hex value [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Can_GenerateCanId {
    my ($canid, $nameAction_s, $config_tag_name) = @_;
    my $regValue = 0x0;

    if ($canid =~ /0x|0X/) {
        $canid =~ s/0x|0X//;
        $canid = hex($canid);
    }
    # Check of range for can id's
    if  (($canid < 1) || ($canid > 4095)) {
        conf_process::Exit("ERROR ($nameAction_s): $canid is not in allowed range $config_tag_name 0x001..0xFFF!");
    }

    if ($BootCtrl_CpuFam eq "MCU_RB_IFX_UC1") {
        $regValue = (1 << 30) | ($canid << 18);
    }
    if ($BootCtrl_CpuFam eq "MCU_RB_JDP_UC1") {
         if ($config_tag_name =~ /TxId/) {
             $regValue = $canid << 18;
         }
         else {
             $regValue = ((0x88 << 24) | ($canid << 16));
         }
    }
    return ($regValue);
}

#----------------------------------------------------------------------------------------------------------------------
# Get_EcucVariants: Check the configuration of ecu variants
#
# Parameters:
# $_[0]: Hash to upper structue [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
# $_[4]: pointer to result structure [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucVariants
{
    # Store supplied information
    my ($ecuc_ph, $ecuVar_ph, $nameAction_s, $config_tag_name, $type, $default, $localData_ph) = @_;

    my $ConfValue = 0;
    my $baseAdr_s = 'UNDEF';
    my $mask_s    = 'UNDEF';
    my $varRxId_s;
    my $varTxId_s;
    my @arVar_a = ();

    my %BaseLookUp_h = (
        A =>
            {
                regIndex => 0,
                numShift => 0,
            },
        B =>
            {
                regIndex => 1,
                numShift => 0,
            },
        C =>
            {
                regIndex => 2,
                numShift => 0,
            },
        D =>
            {
                regIndex => 3,
                numShift => 0,
            },
        E =>
            {
                regIndex => 4,
                numShift => 0,
            },
        F =>
            {
                regIndex => 5,
                numShift => 0,
            },
        G =>
            {
                regIndex => 6,
                numShift => 0,
            },
        H =>
            {
                regIndex => 7,
                numShift => 0,
            },
        I =>
            {
                regIndex => 8,
                numShift => 0,
            },
        J =>
            {
                regIndex => 9,
                numShift => 0,
            },
        K =>
            {
                regIndex => 10,
                numShift => 0,
            },
        L =>
            {
                regIndex => 11,
                numShift => 0,
            },
        M =>
            {
                regIndex => 12,
                numShift => 0,
            },
        N =>
            {
                regIndex => 13,
                numShift => 0,
            },
      # O           Not Available
      # P           Not Available
        Q =>
            {
                regIndex => 14,
                numShift => 0,
            },
        R =>
            {
                regIndex => 15,
                numShift => 0,
            },
        S =>
            {
                regIndex => 16,
                numShift => 0,
            },
        T =>
            {
                regIndex => 17,
                numShift => 0,
            },
      # U           Not Available
        V =>
            {
                regIndex => 18,
                numShift => 0,
            },
        W =>
            {
                regIndex => 19,
                numShift => 0,
            },
        X =>
            {
                regIndex => 20,
                numShift => 0,
            },
        Y =>
            {
                regIndex => 21,
                numShift => 0,
            }
    );
    my $portIndex_s;
    my $indexPGPDI_s;

    my $reg_hr = conf_process::Pop("rba_Reg");
    # if there is a ecu variant container available
    if (defined $ecuVar_ph) {
        # Get configured port name
        my $port = $ecuVar_ph->{rba_BootCtrlVariantECUDetPortName}->{content};
        $port =~ s/\s*\t*//g;

        # Address calculation of port for IFX
        if ($BootCtrl_CpuFam eq "MCU_RB_IFX_UC1") {
            # Loop over all modules provided from rba_Reg
            foreach my $regMod_a (@{$reg_hr->{rba_Reg_Module}}) {
                if ($regMod_a->{rba_Reg_Module__KEY}->{content} eq $port) {

                    # For IFX the base address could be take from REG data in BDOM
                    $baseAdr_s = hex($regMod_a->{rba_Reg_Module_BaseAddr}->{content});
                    $baseAdr_s =~ s/0X|0x//;
                    # For IFX offset of PIN register is 0x24 to base address of port
                    $baseAdr_s += 0x24;
                }
                $mask_s = $ecuVar_ph->{rba_BootCtrlVariantECUDetPortMask}->{content};
            }
        }

        # Address calculation of port for JDP
        if ($BootCtrl_CpuFam eq "MCU_RB_JDP_UC1") {
            # For JDP in REG data only base address of SIUL2 is present,
            # calculation of port address must be done manually.
            $portIndex_s = $port;
            $portIndex_s =~ s/PORT//;
            $indexPGPDI_s = $BaseLookUp_h{$portIndex_s}{regIndex};

            foreach my $regMod_a (@{$reg_hr->{rba_Reg_Module}}) {
                if ($regMod_a->{rba_Reg_Module__KEY}->{content} eq 'SIUL2_PD') {
                    #$baseAdr_s = hex($regMod_a->{rba_Reg_Module_BaseAddr}->{content});
                    # Address offset for PGPDI register: 0x1740-0x177E based on SIUL2
                    $baseAdr_s = $indexPGPDI_s;
                    $mask_s = $ecuVar_ph->{rba_BootCtrlVariantECUDetPortMask}->{content};
                    # Consider endianess for port pin mask
                    my $ConvBitMask_s = 0;
                    for (my $pinNr_s = 0; $pinNr_s < 16; $pinNr_s++) {
                        # if bit for port pin is set
                        if (($mask_s & (1 << $pinNr_s))) {
                            my $tmp_s = (0x8000 >> $pinNr_s);
                            $ConvBitMask_s |= $tmp_s;
                        }
                    }
                    $mask_s = $ConvBitMask_s;
                }
            }
        }

        # Check if valid port could be found
        if ($baseAdr_s eq 'UNDEF') {
            conf_process::Exit("ERROR ($nameAction_s): Configured port name $port could not be found!");
        }
        my $countCfg = 0;
        my $config;
        foreach my $var (@{$ecuVar_ph->{rba_BootCtrlVariantECUVariant}})
        {
            my $varPattern_s = 'UNDEF';
            $config = {};
            if ($BootCtrl_CpuFam eq "MCU_RB_IFX_UC1")
            {
                #IFX: Copy original configured pattern value
                $varPattern_s = $var->{rba_BootCtrlVariantECUPattern}->{content};
            }
            if ($BootCtrl_CpuFam eq "MCU_RB_JDP_UC1")
            {
                #JDP: Consider endianness for pattern value
                $varPattern_s = $var->{rba_BootCtrlVariantECUPattern}->{content};
                my $ConvBitPattern_s = 0;
                for (my $pinNr_s = 0; $pinNr_s < 16; $pinNr_s++)
                {
                    # if bit for port pin is set
                    if (($varPattern_s & (1 << $pinNr_s)))
                    {
                        my $tmp_s = (0x8000 >> $pinNr_s);
                        $ConvBitPattern_s |= $tmp_s;
                    }
                }
                $varPattern_s = $ConvBitPattern_s;
            }

            # Check if valid pattern could be found
            if ($varPattern_s eq 'UNDEF') {
                conf_process::Exit("ERROR ($nameAction_s): Pattern not configured!");
            }

            $config->{Pattern}->{content} = $varPattern_s;
            $config->{RxId}               = $var->{rba_BootCtrlVariantECURxId};
            $config->{TxId}               = $var->{rba_BootCtrlVariantECUTxId};
            $config->{FillByte}           = 'no';
            push @arVar_a, $config;
            $countCfg++;
        }

        # Fill remaining variants
        for (my $tmp = $countCfg; $tmp < 8; $tmp++) {
            $config = {};
            $config->{Pattern}->{content} = 0x0;
            $config->{RxId}->{content} = 0x0;
            $config->{TxId}->{content} = 0x0;
            $config->{FillByte} = 'yes';
            push @arVar_a, $config;
        }

        if ($config_tag_name eq 'rba_BootCtrlEcuVarPortAddress') {
            $ConfValue = $baseAdr_s;
        }
        if ($config_tag_name eq 'rba_BootCtrlEcuVarPortMask') {
            $ConfValue = $mask_s;
        }
        if ($config_tag_name =~ /rba_BootCtrlVariantECUPattern/) {
            my $arIndex = $config_tag_name;
            $arIndex    =~ s/rba_BootCtrlVariantECUPattern//;
            my $value = $arVar_a[$arIndex];
            $ConfValue = $value->{Pattern}->{content};
        }
        if ($config_tag_name =~ /rba_BootCtrlVariantECURxId/) {
            my $arIndex = $config_tag_name;
            $arIndex    =~ s/rba_BootCtrlVariantECURxId//;
            my $value = $arVar_a[$arIndex];
            if ($value->{FillByte} eq 'no') {
                 $ConfValue = Can_GenerateCanId($value->{RxId}->{content}, $nameAction_s, $config_tag_name);
            }
            else {
                $ConfValue = 0x0;
            }
        }
        if ($config_tag_name =~ /rba_BootCtrlVariantECUTxId/) {
            my $arIndex = $config_tag_name;
            $arIndex    =~ s/rba_BootCtrlVariantECUTxId//;
            my $value = $arVar_a[$arIndex];
            if ($value->{FillByte} eq 'no') {
                $ConfValue = Can_GenerateCanId($value->{TxId}->{content}, $nameAction_s, $config_tag_name);
            }
            else {
                $ConfValue = 0x0;
            }
        }
    }
    else {
        # No ecu variants available, so fill address with 0x0 to disable this case in the init
        if ($config_tag_name eq 'rba_BootCtrlEcuVarPortAddress') {
            $ConfValue = 0xFFFFFFFF;
        }
        if (($config_tag_name eq 'rba_BootCtrlRxId') || ($config_tag_name eq 'rba_BootCtrlTxId')) {
            # Legacy configuration to support old tags if no ecu variant container exists
            # Check if configuration tag exists
            if (!defined($ecuc_ph->{$config_tag_name}->{content})){
                conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
            }
            else{
               # Copy content of $config_tag_name in a local variable
                $ConfValue = $ecuc_ph->{$config_tag_name}->{content};
            }

            # Check of range for can id's
            if  ((hex($ConfValue) < 1) || (hex($ConfValue) > 4095)) {
                conf_process::Exit("ERROR ($nameAction_s): $ConfValue is not in allowed range $config_tag_name 0x001..0xFFF!");
            }
        }
    }

    $localData_ph->{XMLTag} = $config_tag_name;
    $localData_ph->{Value} = $ConfValue;
    $localData_ph->{DataType} = $type;
}

#----------------------------------------------------------------------------------------------------------------------
# Get_EcucVariants: Check the configuration of ecu variants
#
# Parameters:
# $_[0]: Hash to upper structue [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
# $_[4]: pointer to result structure [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub Get_RST5Configuration
{
    # Store supplied information
    my ($ecuc_ph, $ecuVar_ph, $nameAction_s, $config_tag_name, $type, $default, $localData_ph) = @_;

    my $ConfValue = 0;
    my $baseAdr_s = 'UNDEF';
    my $mask_s    = 'UNDEF';
    my $varPattern_s;
    my $varRxId_s;
    my $varTxId_s;
    my @arVar_a = ();

    my %BaseLookUp_h = (
        A =>
            {
                regIndex => 0,
                numShift => 0,
            },
        B =>
            {
                regIndex => 1,
                numShift => 0,
            },
        C =>
            {
                regIndex => 2,
                numShift => 0,
            },
        D =>
            {
                regIndex => 3,
                numShift => 0,
            },
        E =>
            {
                regIndex => 4,
                numShift => 0,
            },
        F =>
            {
                regIndex => 5,
                numShift => 0,
            },
        G =>
            {
                regIndex => 6,
                numShift => 0,
            },
        H =>
            {
                regIndex => 7,
                numShift => 0,
            },
        I =>
            {
                regIndex => 8,
                numShift => 0,
            },
        J =>
            {
                regIndex => 9,
                numShift => 0,
            },
        K =>
            {
                regIndex => 10,
                numShift => 0,
            },
        L =>
            {
                regIndex => 11,
                numShift => 0,
            },
        M =>
            {
                regIndex => 12,
                numShift => 0,
            },
        N =>
            {
                regIndex => 13,
                numShift => 0,
            },
      # O           Not Available
      # P           Not Available
        Q =>
            {
                regIndex => 14,
                numShift => 0,
            },
        R =>
            {
                regIndex => 15,
                numShift => 0,
            },
        S =>
            {
                regIndex => 16,
                numShift => 0,
            },
        T =>
            {
                regIndex => 17,
                numShift => 0,
            },
      # U           Not Available
        V =>
            {
                regIndex => 18,
                numShift => 0,
            },
        W =>
            {
                regIndex => 19,
                numShift => 0,
            },
        X =>
            {
                regIndex => 20,
                numShift => 0,
            },
        Y =>
            {
                regIndex => 21,
                numShift => 0,
            }
    );
    my $portIndex_s;
    my $indexPGPDI_s;
    my @arrayPostvar_a;
    my $ioMcuDioVar_s;
    my $signalRST5_s;
    my $portRST5_s = undef;
    my $pinRST5_s;

    # Check for RST5 only in build of application sw
    if(rba_BootCtrl_Switch->rba_BootCtrl_RunningInBoot() != 0) {
        @arrayPostvar_a = GetPostBuildVariants();
        # Take first post build variant of port conatiner
        $ioMcuDioVar_s = 'rba_IoMcuDio_ConfigSet'.$arrayPostvar_a[0];

        # Loop over all port container and grep for RST5
        my $ecucIoMcuDio_ph = conf_process::Pop('rba_IoMcuDio');
        foreach my $IoMcuDioConfigSet_s (@{$ecucIoMcuDio_ph->{rba_IoMcuDio_ConfigSet}}) {
            if ($IoMcuDioConfigSet_s->{rba_IoMcuDio_ConfigSet__KEY}{content} eq $ioMcuDioVar_s) {
                foreach my $signal_s (@{$IoMcuDioConfigSet_s->{rba_IoMcuDio_SignalDio}}) {
                    if ($signal_s->{rba_IoMcuDio_SignalDio__KEY}{content} eq "RST5_IN_DIO") {
                        $signalRST5_s = $signal_s->{rba_IoMcuDio_Connector}[0]{content};
                        $signalRST5_s =~ s/DIO_//;
                        $signalRST5_s =~ m/(.*)_(.*)/;
                        $portRST5_s = $1;
                        $pinRST5_s = $2;
                    }
                }
            }
        }

        # calculate port address if Postbuild dataset provided a valid configuration of RST5_IN_DIO signal
        if (defined $portRST5_s)
        {
            my $reg_hr = conf_process::Pop("rba_Reg");
            # Address calculation of port for IFX
            if ($BootCtrl_CpuFam eq "MCU_RB_IFX_UC1") {
              $portRST5_s = 'P'.$portRST5_s;
                # Loop over all modules provided from rba_Reg
                foreach my $regMod_a (@{$reg_hr->{rba_Reg_Module}}) {
                    if ($regMod_a->{rba_Reg_Module__KEY}->{content} eq $portRST5_s) {
                        # For IFX the base address could be take from REG data in BDOM
                        $baseAdr_s = hex($regMod_a->{rba_Reg_Module_BaseAddr}->{content});
                        $baseAdr_s =~ s/0X|0x//;
                        }
                }
                if ($config_tag_name eq 'rba_BootCtrlAdrRST5IOCR') {
                    # For IFX offset of IOCR register is 0x10 to base address of port
                    $baseAdr_s += 0x10;
                    my $IOCR_s = int($pinRST5_s / 4);
                    $baseAdr_s += $IOCR_s * 4;
                    $ConfValue = $baseAdr_s;
                }
                if ($config_tag_name eq 'rba_BootCtrlAdrRST5IN') {
                    # For IFX offset of PIN register is 0x24 to base address of port
                    $baseAdr_s += 0x24;
                    $ConfValue = $baseAdr_s;
                }
                if ($config_tag_name eq 'rba_BootCtrlMaskRST5IOCR') {
                    my $IOCRPos_s = $pinRST5_s % 4 ;
                    $mask_s = 0xF8 << ($IOCRPos_s * 8);
                    $ConfValue = $mask_s;
                }
                if ($config_tag_name eq 'rba_BootCtrlMaskRST5IN') {
                    $mask_s = 1 << $pinRST5_s;
                    $ConfValue = $mask_s;
                }
            }

            # Address calculation of port for JDP
            if ($BootCtrl_CpuFam eq "MCU_RB_JDP_UC1") {
                # For JDP in REG data only base address of SIUL2 is present,
                # calculation of port address must be done manually.
                $portIndex_s = $portRST5_s;
                $portIndex_s =~ s/PORT//;
                $indexPGPDI_s = $BaseLookUp_h{$portIndex_s}{regIndex};

                foreach my $regMod_a (@{$reg_hr->{rba_Reg_Module}}) {
                    if ($regMod_a->{rba_Reg_Module__KEY}->{content} eq 'SIUL2_PD') {
                        #$baseAdr_s = hex($regMod_a->{rba_Reg_Module_BaseAddr}->{content});
                        # Address offset for PGPDI register: 0x1740-0x177E based on SIUL2
                        $baseAdr_s = $indexPGPDI_s;
                        #$mask_s = 1 << $pinRST5_s;
                        # For JDP port pin is not along to bit position in register,
                        # so this has to be considered
                        $mask_s = 0x8000 >> $pinRST5_s;
                    }
                }
                if ($config_tag_name eq 'rba_BootCtrlAdrRST5IN') {
                    $ConfValue = $baseAdr_s;
                }
                if ($config_tag_name eq 'rba_BootCtrlMaskRST5IN') {
                    $ConfValue = $mask_s;
                }
            }
        }
        else
        {
            # no RST5 definition found in MCU --> use default value
            $ConfValue = $default;
        }
    }
    # We are running in BootCtrl, take the default value
    else {
      $ConfValue = $default;
    }

    $localData_ph->{XMLTag} = $config_tag_name;
    $localData_ph->{Value} = $ConfValue;
    $localData_ph->{DataType} = $type;
}

#----------------------------------------------------------------------------------------------------------------------
# Get_EcucCheckAdr: Check the configuration of addresses
#
# Parameters:
# $_[0]: Hash to upper structue [IN]
# $_[1]: Name of the invoking action [IN]
# $_[2]: Name of configuration tag which should be checked [IN]
# $_[3]: pointer to a list with allowed values [IN]
# $_[4]: pointer to result structure [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub Get_EcucCheckAdr
{
    # Store supplied information
    my ($ecuc_ph, $ecuVar_ph, $nameAction_s, $config_tag_name, $type, $default, $localData_ph) = @_;
    my $index_s;
    my $ib_s;
    my $status_s = 0;
    my $lReturn_s = 0;
    my $ConfValue;
    my %AdrRanges_h = (
         MCU_RB_IFX_UC1_DEV2_B     => {  # Internal Flash, range for BootCtrl, HSM and EcuSecu is excluded
                                       StartAdr =>   [0x8001C000],
                                       EndAdr   =>   [0x8027FFFF]
                                    },
         MCU_RB_IFX_UC1_DEV3_C   => {  # Internal Flash, range for BootCtrl, HSM and EcuSecu is excluded
                                       StartAdr =>   [0x8001C000, 0x80080000],
                                       EndAdr   =>   [0x8005FFFF, 0x803FFFFF]
                                    },
         MCU_RB_IFX_UC1_DEV3_D   => {  # Internal Flash, range for BootCtrl, HSM and EcuSecu is excluded
                                       StartAdr =>   [0x8001C000, 0x80080000],
                                       EndAdr   =>   [0x8005FFFF, 0x803FFFFF]
                                    },
         MCU_RB_IFX_UC1_DEV4_B   => {  # Internal Flash, range for BootCtrl, HSM and EcuSecu is excluded
                                       StartAdr =>   [0x8001C000, 0x80080000],
                                       EndAdr   =>   [0x8005FFFF, 0x807FFFFF]
                                    },
         MCU_RB_JDP_UC1_DEV3_C2  => {  # Internal Flash, range for BootCtrl, HSM and EcuSecu is excluded
                                       StartAdr =>   [0x08FD0000],
                                       EndAdr   =>   [0x0937FFFF]
                                    },
         MCU_RB_JDP_UC1_DEV2_C2  => {  # Internal Flash, range for BootCtrl, HSM and EcuSecu is excluded
                                       StartAdr =>   [0x08FD0000],
                                       EndAdr   =>   [0x0923FFFF]
                                    },
         MCU_RB_JDP_UC1_DEV4_C2  => {  # Internal Flash, range for BootCtrl, HSM and EcuSecu is excluded
                                       StartAdr =>   [0x08FD0000],
                                       EndAdr   =>   [0x0977FFFF]
                                    },
         MCU_RB_ST_UC1_DEV3PLUS_C1  => {  # Internal Flash, range for BootCtrl, HSM and EcuSecu is excluded
                                       StartAdr =>   [0x08FD0000],
                                       EndAdr   =>   [0x095BFFFF]
                                    },
                      );

    my %IBNames = (
        CB0  => 0x50,
        CB1  => 0x51,
        ASW0 => 0x60,
        ASW1 => 0x61,
        ASW2 => 0x62,
        ASW3 => 0x63,
        ASW4 => 0x64
    );

    # (1) check if configuration tag exists
    if (!defined($ecuc_ph->{$config_tag_name}->{content})){
            conf_process::Exit("ERROR ($nameAction_s): No $config_tag_name configuration values found!");
    }else{
        # (2) copy content of $config_tag_name in a local variable
        $ConfValue = $ecuc_ph->{$config_tag_name}->{content};
    }
    if ($ConfValue eq "DEFAULT") {
        $lReturn_s = ((0x00 << 24) | ($IBNames{CB} << 16) | 0x0000);
        return($lReturn_s);
    }

    for $index_s (0.. $#{$AdrRanges_h{$BootCtrl_CpuType}{StartAdr}}) {
        foreach my $IBName_s (sort keys %IBNames) {
        if (($IBNames{$IBName_s} << 16 >= $AdrRanges_h{$BootCtrl_CpuType}{StartAdr}[$index_s]) &&
           ($IBNames{$IBName_s} << 16 <= $AdrRanges_h{$BootCtrl_CpuType}{EndAdr}[$index_s]))
           {
               conf_process::Exit("ERROR ($nameAction_s): No possibility to differ Short name and address!");
           }
        }
    }

    # Seems to be an address
    if ($ConfValue =~ /^(80|0x80|0X80|0x08|0x09)/) {
        $ConfValue =~ s/^(0x|0X)//;
        for $index_s (0.. $#{$AdrRanges_h{$BootCtrl_CpuType}{StartAdr}}) {
            if ((hex($ConfValue) >= $AdrRanges_h{$BootCtrl_CpuType}{StartAdr}[$index_s]) &&
                (hex($ConfValue) <= $AdrRanges_h{$BootCtrl_CpuType}{EndAdr}[$index_s])) {
                $status_s = 1;
                $lReturn_s = "0x".$ConfValue;
            }
        }
        if ($status_s == 0) {
            conf_process::Exit(
               "#\n" .
               "# ERROR in configuration script of BOOTCTRL:\n" .
               "#   Configured address 0x$ConfValue for main symbol of next block is no valid address !!! \n" .
               "#"
            );
        }
    }
    # it seems to be an infoblock
    else {
        $ib_s = $ConfValue;
        $ib_s =~ s/,.*//;
        $index_s = $ConfValue;
        $index_s =~ s/.*,//;
        $index_s =~ s/^0x//;
        $index_s = hex($index_s);

        if ((uc($ib_s) ne "CB0") && (uc($ib_s) ne "ASW0") && (uc($ib_s) ne "ASW1") && (uc($ib_s) ne "ASW2") && (uc($ib_s) ne "ASW3")) {
            conf_process::Exit(
               "#\n" .
               "# ERROR in configuration script of BOOTCTRL:\n" .
               "#   Configured infoblock id $ib_s for main symbol of next block is no valid infoblock id !!! \n" .
               "#"
            );
        }
        if (($index_s < 0) || ($index_s > 0xFFFF)) {
            conf_process::Exit(
               "#\n" .
               "# ERROR in configuration script of BOOTCTRL:\n" .
               "#   Configured index $index_s for main symbol of next block is no valid info table entry. \n" .
               "#   Valid range: 0 - 65535 (0xFFFF) \n".
               "#"
            );
        }
        $lReturn_s = ((0x00 << 24) | ($IBNames{$ib_s} << 16) | $index_s);
        $status_s = 1;
    }

    $localData_ph->{XMLTag} = $config_tag_name;
    $localData_ph->{Value} = $lReturn_s;
    $localData_ph->{DataType} = $type;
}

#---------------------------------------------------------------------------------------------------
# Function for converting dez to hex value.
#
# \param   value as dez
# \return  value as hex
# \retval  none
#---------------------------------------------------------------------------------------------------
sub Dez2Hex {
    my $lDez_s = $_[0];

    if ($lDez_s =~ /^0x0X/) {
        return $lDez_s;
    }
    else {
        return sprintf("0x%04X", $lDez_s);
    }
}

# --------------------------------------------------------------------------
# GetPostBuildVariants: Reads the postbuild variants for pushing.
#
# returns an array with _4Cyl or _6Cyl for example
# --------------------------------------------------------------------------
sub GetPostBuildVariants
{
    my $ecuc_ph = conf_process::Pop('EcuM');
    my @result_a = ();
    if (defined $ecuc_ph)
    {
        if(exists($ecuc_ph->{"EcuMConfiguration"}))
        {
            foreach my $EcuMConfiguration_ph (@{$ecuc_ph->{"EcuMConfiguration"}})
            {
                # if one or more postbuild
                if($EcuMConfiguration_ph->{"EcuMConfiguration__KEY"}{"content"} =~ m/EcuMConfiguration_(.*)/)
                {
                    push(@result_a, "_" . $1);
                }
                elsif($EcuMConfiguration_ph->{"EcuMConfiguration__KEY"}{"content"} =~ m/^EcuMConfiguration$/)
                {
                    push(@result_a, "");
                }
                else
                {
                    conf_process::Exit("Unable to get postbuild variants form EcuM");
                }
            }
        }
        elsif (exists($ecuc_ph->{"EcuM_Config"}))
        {
            foreach my $EcuMConfiguration_ph (@{$ecuc_ph->{"EcuM_Config"}})
            {
                # if one or more postbuild
                if($EcuMConfiguration_ph->{"EcuMConfiguration__KEY"}{"content"} =~ m/EcuMConfiguration_(.*)/)
                {
                    push(@result_a, "_" . $1);
                }
                elsif($EcuMConfiguration_ph->{"EcuMConfiguration__KEY"}{"content"} =~ m/^EcuMConfiguration$/)
                {
                    push(@result_a, "");
                }
                else
                {
                    conf_process::Exit("Unable to get postbuild variants form EcuM");
                }
            }
        }
    }
    else {
        push(@result_a, "_BootCtrl_Make");
    }
    return sort(@result_a);
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}
