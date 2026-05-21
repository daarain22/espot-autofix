#<RBHead>
#************************************************************************
#                                                                       *
#                      ROBERT BOSCH GMBH                                *
#                          STUTTGART                                    *
#                                                                       *
#          Alle Rechte vorbehalten - All rights reserved                *
#                                                                       *
#************************************************************************
#
#************************************************************************
#    Administrative Information (automatically filled in by eASEE)      *
#************************************************************************
#
# $Filename__:$
#
# $Author____:$
#
# $Function__:$
#
#************************************************************************
# $Domain____:$
# $User______:$
# $Date______:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
# $Type______:$
# $State_____:$
# $Generated_:$
#************************************************************************
#
# $UniqueName:$
# $Component_:$
#
#
#************************************************************************
#</RBHead>
package Mcu_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;
use File::Basename;


# If the following variables are changed the corresponding #defines in Mcu_Rb_GetLockStepStatus.c must also be changed !!!
my $JDP_InvalidCoreNumber_s   = 255;
my $JDP_CoreWithoutLockStep_s = 254;
my $IFX_InvalidCoreNumber_s   = "NULL_PTR";
my $IFX_CoreWithoutLockStep_s = "(uint32*)0x00000004UL";

#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate {
    my $path_headers_s  = $_[1][1];
    my $path_reports_s  = $_[1][6];
    my $path_scripts_s  = $_[2];
    my @ErrorMsg_a;

    conf_process::Log("Start " . WhoAmI() . " script");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop("Mcu");

    # Debug output of CPU HASH
    # print Dumper( \$ecuc_ph );

    # Check if there is Mcu configuration available
    if(defined $ecuc_ph)
    {
        # Get configured Machine Family
        my $MachineFam_s     = GetMcuMachineInfo("MachineFam");
        my $MachineDev_s     = GetMcuMachineInfo("MachineDev");
        my $MachineType_s    = GetMcuMachineInfo("MachineType");
        my $MachineSubType_s = GetMcuMachineInfo("MachineSubType");

        # Get the ECUC values from McuGeneralConfiguration
        my %ecucGeneralCfg_h = Get_McuGeneralConfiguration(\@ErrorMsg_a);

        # Get the ECUC values from McuCpuConfiguration
        my %ecucCpuCfg_h     = Get_McuCpuConfiguration(\@ErrorMsg_a);

        # Check if errors occured -> Report them and Exit
        if(scalar(@ErrorMsg_a) > 0)
        {
            ReportErrorAndExit(\@ErrorMsg_a);
        }

        # Generate Export XML
        WriteExportXML($path_headers_s, $MachineFam_s, $MachineDev_s, $MachineType_s, $MachineSubType_s);

        # Forward error interrupt resets only if MachineFam == MCU_RB_IFX_UC1 and bus errors are enabled in config
        if ($ecucCpuCfg_h{'McuErrorInt'} eq "Enabled")
        {
            # Pushes resets for Bus error interrupts to rba_Reset
            ForwardErrIntCfg();
        }

        # Pushes resets to rba_Reset which are required to to map Autosar API to rba_Reset
        ForwardGeneralResetCfg($ecucGeneralCfg_h{McuPerformResetApi});

        # Invoke the actual generator methods
        GenerateCfgH        ($path_scripts_s, $path_headers_s, \%ecucGeneralCfg_h, \%ecucCpuCfg_h);
        GenerateMachineCfgH ($path_scripts_s, $path_headers_s);
        GenerateCfgC        ($path_scripts_s, $path_headers_s);
        GeneratePBCfgC      ($path_scripts_s, $path_headers_s);

        # Generate Report File
        GenerateReport($path_reports_s, \%ecucGeneralCfg_h, \%ecucCpuCfg_h);

        conf_process::Log("File generation finished.");
    }
    else
    {
        conf_process::Log("No Mcu configuration present exiting.");

        conf_process::Exit(
            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
            "# " . Where() . "\n" .
            "#\n" .
            "# No Mcu configuration present. Please configure Mcu Module.\n" .
            "# Without Mcu configuration no other Mcal Module can be used !\n"
        );
    }
}

#----------------------------------------------------------------------------------------------------------------------
# Validate: Called by the configuration framework to allow ECUC processors to validate
# the Mcu/McuRbCpuConfiguration configuration
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Validate
{
    # Get the ECUC values for this module
    my $ecuc_ph         = conf_process::Pop("Mcu");
    my %CpuInfo_h       = %{GetCpuInfo()};
    my @ErrorMsg_a;

    # Check if there is Mcu configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values from McuCpuConfiguration
        my %ecucCpuCfg_h            = Get_McuCpuConfiguration(\@ErrorMsg_a);
        my $ConfiguredMachineType_s = $ecucCpuCfg_h{'McuCpuType'};

        # Check if McuRbCpuInformation Container exists if yes abort
        # This container must not exist since it is pushed by this step !!!
        if(defined $ecuc_ph->{'McuRbCpuInformation'})
        {
            push(@ErrorMsg_a,
                "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                "# " . Where() . "\n" .
                "#\n" .
                "# Mcu->McuRbCpuInformation container exist please delete it.\n" .
                "# This container is pushed by MCU script\n"
            );
        }

        # Check if errors occured -> Report them and xxit
        if(scalar(@ErrorMsg_a) > 0)
        {
            ReportErrorAndExit(\@ErrorMsg_a);
        }

        # Push CpuType information to Mcu->McuRbCpuInformation that other modules can read the configured cpu type
        conf_process::Push(
            "Mcu",
            ["Mcu"],
            {
                'Mcu__KEY'  => {'content' => 'Mcu'},
                'McuRbCpuInformation' => {
                    'McuRbCpuInformation__KEY'  => {'content' => "McuRbCpuInformation"},
                    'McuRbArchitecture'         => {'content' => $CpuInfo_h{$ConfiguredMachineType_s}{'MachineType'}{'MachineDev'}{'MachineFam'}{'Architecture'} . " Bit"},
                    'McuRbByteOrder'            => {'content' => $CpuInfo_h{$ConfiguredMachineType_s}{'MachineType'}{'MachineDev'}{'MachineFam'}{'ByteOrder'}},
                    'McuRbMachineFam'           => {'content' => $CpuInfo_h{$ConfiguredMachineType_s}{'MachineType'}{'MachineDev'}{'MachineFam'}{'Define'}},
                    'McuRbMachineDev'           => {'content' => $CpuInfo_h{$ConfiguredMachineType_s}{'MachineType'}{'MachineDev'}{'Define'}},
                    'McuRbNrOfAvlCores'         => {'content' => $CpuInfo_h{$ConfiguredMachineType_s}{'MachineType'}{'MachineDev'}{'NumCores'}},
                    'McuRbMachineType'          => {'content' => $CpuInfo_h{$ConfiguredMachineType_s}{'MachineType'}{'Define'}},
                    'McuRbMachineSubType'       => {'content' => $ConfiguredMachineType_s},
                    'McuRbHsmSwbActive'         => {'content' => "FALSE"},
                },
            },
            '/AUTOSAR_Mcu/EcucModuleDefs'
        );
    }
    else
    {
        conf_process::Log("No Mcu configuration present exiting.");

        conf_process::Exit(
            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
            "# " . Where() . "\n" .
            "#\n" .
            "# No Mcu configuration present. Please configure Mcu Module.\n" .
            "# Without Mcu configuration no other Mcal Module can be used !\n"
        );
    }
}

#----------------------------------------------------------------------------------------------------------------------
# GetClockConfig: Reads frequency of the given clock symbol
#
# Parameters:
# $_[0]: Clock symbol (Name of the clock source)
#----------------------------------------------------------------------------------------------------------------------
sub GetClockConfig
{
    my $SearchString_s = $_[0];
    my $ecucMcu_ph     = conf_process::Pop("Mcu");
    my %EqualChk_h;

    foreach my $ecucPbCfg_ph (@{$ecucMcu_ph->{McuModuleConfiguration}})
    {
        foreach my $ecucMcuClkCfg_ph (@{$ecucPbCfg_ph->{McuClockSettingConfig}})
        {
            foreach my $ecucMcuClkRefPnt_ph (@{$ecucMcuClkCfg_ph->{McuClockReferencePoint}})
            {
                if ($ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} =~ m/$SearchString_s/)
                {
                    # check if it exist already
                    if (exists $EqualChk_h{$ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content}})
                    {
                        # check if it is not equal to the current one if unequal abort here
                        if($EqualChk_h{$ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content}} != $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content})
                        {
                            conf_process::Exit(
                                "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                                "# " . Where() . "\n" .
                                "#\n" .
                                "# Found differing configurations for $ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} in MCU clock settings config.\n" .
                                "# Mcu currently only supports one $ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content} setting accross all PB variants.\n"
                            );
                        }
                    }
                    else
                    {
                        # store frequency information
                        $EqualChk_h{$ecucMcuClkRefPnt_ph->{McuClockReferencePoint__KEY}{content}} = $ecucMcuClkRefPnt_ph->{McuClockReferencePointFrequency}{content};
                    }
                }
            }
        }
    }

    return \%EqualChk_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generate report file
#
# Parameters:
# $_[0]: Path to report directory                       [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{
    my $path_reports_s      = $_[0];
    my $strReport_s         = '';
    my $scriptname_s        = __PACKAGE__ . ".pm";
    my %CpuInfo_h           = %{GetCpuInfo()};
    my $CpuOverview_s       =  '';
    my $UsedTimer_s;
    my $TimerFreq_s;
    my $ErrorInterrupts_s;
    my %ecucCpuCfg_h;
    my @ErrorMsg_a;
    my @TimerTable_a;
    my @FreqTable_a;
    my $ModFreqCfg_ph;

    # Get configured Machine information
    my $MachineFam_s          = GetMcuMachineInfo("MachineFam");
    my $MachineDev_s          = GetMcuMachineInfo("MachineDev");
    my $MachineType_s         = GetMcuMachineInfo("MachineType");
    my $MachineSubType_s      = GetMcuMachineInfo("MachineSubType");
    my $MachineArchitecture_s = GetMcuMachineInfo("Architecture");

    # Extract Core Info
    foreach my $CoreId_s (sort(keys(%{$CpuInfo_h{$MachineSubType_s}{'MachineType'}{'CoreInfo'}})))
    {
        # skip if core id is not available
        next if($CpuInfo_h{$MachineSubType_s}{'MachineType'}{'CoreInfo'}{$CoreId_s}{LockStepInfo} =~ m/^($JDP_InvalidCoreNumber_s|$IFX_InvalidCoreNumber_s)$/);

        # Search for the freq for the current core
        my $ClkCfg_ph = GetClockConfig("^" . $CpuInfo_h{$MachineSubType_s}{'MachineType'}{'CoreInfo'}{$CoreId_s}{FreqSym} . "\$");

        $CpuOverview_s .= "Physical Core ID: $CoreId_s\n";
        $CpuOverview_s .= "====================\n";

        # Check if we got the core freq -> Mcu Clock Tree is available ?
        if(scalar(keys(%{$ClkCfg_ph})) == 1)
        {
            $CpuOverview_s .= " Core frequency: " . $ClkCfg_ph->{$CpuInfo_h{$MachineSubType_s}{'MachineType'}{'CoreInfo'}{$CoreId_s}{FreqSym}} / 1000000 . " MHz\n";
        }
        else
        {
            $CpuOverview_s .= " Core frequency: Not found. No ClockTree Info available (maybe rba_BootCtrl is missing)\n";
        }

        if($CpuInfo_h{$MachineSubType_s}{'MachineType'}{'CoreInfo'}{$CoreId_s}{LockStepInfo} =~ m/^(RBA_REG|&SCU)/)
        {
            $CpuOverview_s .= " Lockstep      : Available\n";
        }
        else
        {
            $CpuOverview_s .= " Lockstep      : Not Available\n";
        }

        $CpuOverview_s .= "\n";
    }

    # Extract Error Interrupt configuration
    # Get the ECUC values from McuCpuConfiguration
    # @ErrorMsg_a is passe here but not checked since this function is executed for code generation so it would abort there
    %ecucCpuCfg_h      = Get_McuCpuConfiguration(\@ErrorMsg_a);
    $ErrorInterrupts_s = $ecucCpuCfg_h{McuErrorInt};

    # Build information for time measurement functions
    if($MachineFam_s eq "MCU_RB_IFX_UC1")
    {
        my $ClkCfg_ph = GetClockConfig("^F_STM\$");
        $UsedTimer_s  = "STM0";

        # Check if we got the core freq -> Mcu Clock Tree is available ?
        if(scalar(keys(%{$ClkCfg_ph})) == 1)
        {
            $TimerFreq_s  = $ClkCfg_ph->{F_STM} / 1000000;
        }
    }
    elsif($MachineFam_s eq "MCU_RB_JDP_UC1")
    {
        my $ClkCfg_ph = GetClockConfig("^F_PER_CLK\$");
        $UsedTimer_s  = "PIT1.TIMER[0]";

        # Check if we got the core freq -> Mcu Clock Tree is available ?
        if(scalar(keys(%{$ClkCfg_ph})) == 1)
        {
            $TimerFreq_s  = $ClkCfg_ph->{F_PER_CLK} / 1000000;
        }
    }
    else
    {
        conf_process::Exit("Mcu: Unkown Machine Family: " . GetMcuMachineInfo("MachineFam"));
    }

    # If no timer freq is available no details can be generated
    if(defined $TimerFreq_s)
    {
        # Generate time measurement table headline
        push(@TimerTable_a, [" Timer ", " Frequency [Hz] ", " Resolution ", " Overflow "]);

        # Generate time measurement table
        for(my $i = 0; $i <= 6; $i++)
        {
            my $Freq_s       = '';
            my $Res_s        = '';
            my $OverFlow_s   = '';
            my @TimDivider_a = (0,4,8,12,16,20,32);
            my @ResCfg_a     = (
                {Scaler => 1000000000, Unit=>" ns"}, # Tim0
                {Scaler => 1000000000, Unit=>" ns"}, # Tim1
                {Scaler => 1000000,    Unit=>" us"}, # Tim2
                {Scaler => 1000000,    Unit=>" us"}, # Tim3
                {Scaler => 1000000,    Unit=>" us"}, # Tim4
                {Scaler => 1000,       Unit=>" ms"}, # Tim5
                {Scaler => 1,          Unit=>" s" }, # Tim6
            );
            my @OverFlowCfg_a     = (
                {Scaler => 1,             Unit=>" Seconds"}, # Tim0
                {Scaler => 60,            Unit=>" Minutes"}, # Tim1
                {Scaler => 60*60,         Unit=>" Hours"},   # Tim2
                {Scaler => 60*60*24,      Unit=>" Days"},    # Tim3
                {Scaler => 60*60*24,      Unit=>" Days"},    # Tim4
                {Scaler => 60*60*24,      Unit=>" Days"},    # Tim5
                {Scaler => 60*60*24*365,  Unit=>" Years"},   # Tim6
            );

            $Freq_s     = ($TimerFreq_s * 1000000) / 2**$TimDivider_a[$i];  # always in [Hz]
            $Res_s      = $ResCfg_a[$i]->{Scaler} / $Freq_s;
            $OverFlow_s = (0xFFFFFFFF / $Freq_s) / $OverFlowCfg_a[$i]->{Scaler};

            push(@TimerTable_a, ["Tim$i", $Freq_s, $Res_s . $ResCfg_a[$i]->{Unit}, $OverFlow_s . $OverFlowCfg_a[$i]->{Unit}]);
        }
    }
    else
    {
        $TimerFreq_s = "Not found !!!"
    }

    # Generate Overview about all configured module frequencies

    # Add table header
    push(@FreqTable_a, [" Clock Source ", "Frequency [MHz]"]);

    $ModFreqCfg_ph = GetClockConfig(".*");

    # Collect all module frequencies
    foreach my $ModFreq_s (sort(keys(%{$ModFreqCfg_ph})))
    {
        push(@FreqTable_a, [$ModFreq_s, $ModFreqCfg_ph->{$ModFreq_s}/1000000]);
    }

    # Put the whole report together
    $strReport_s .= <<EOT;
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#    __   __   ___  __
#   /_ / /  / /__  /    /__/
#  /__/ /__/ __ / /__  /  /
#
#
####################################################################################################

Report file for the Mcu MCAL
====================================================================================================
(auto generated by configuration script $scriptname_s)


****************************************************************************************************
* Configuration of processor type:                                                                 *
****************************************************************************************************

Processor Architecture   : $MachineArchitecture_s Bit
Processor Family         : $MachineFam_s
Processor Device         : $MachineDev_s
Processor Type           : $MachineType_s
Processor SubType        : $MachineSubType_s
Description              : $CpuInfo_h{$MachineSubType_s}{Desc}
Byte ordering            : $CpuInfo_h{$MachineSubType_s}{MachineType}{MachineDev}{MachineFam}{ByteOrder}
Number of Core's         : $CpuInfo_h{$MachineSubType_s}{MachineType}{MachineDev}{NumCores}

Core numbering scheme
======================
IFX physical         JDP physical        Logical (OS)
core numbering       core numbering      core numbering
-------------------------------------------------------
     0                    2                   0
     1                    0                   1
     2                    1                   2
-------------------------------------------------------

The following overview uses PHYSICAL CORE NUMBERS !!!

EOT

    $strReport_s .= $CpuOverview_s;

    $strReport_s .= <<EOT;
****************************************************************************************************
* Error interrupt handling configuration:                                                          *
****************************************************************************************************

Error Interrupts are: $ErrorInterrupts_s

****************************************************************************************************
* Details for time measurement functions                                                           *
****************************************************************************************************

Used timer     : $UsedTimer_s
Timer Frequency: $TimerFreq_s MHz

EOT
    # Insert time measurement table
    $strReport_s .= GenerateASCIITable(\@TimerTable_a);

    $strReport_s .= <<EOT;

****************************************************************************************************
* Details for for all the configured module frequencies                                            *
****************************************************************************************************

The following module frequencies are set up by rba_BootCtrl they are only reported
here because according to Autosar Mcu is responsible for clock setup.

THEY CAN'T BE CHANGED / CONFIGURED IN THE MCU

EOT

    $strReport_s .= GenerateASCIITable(\@FreqTable_a);

    $strReport_s .= <<EOT;

****************************************************************************************************
* Summary of Warnings and Errors                                                                   *
****************************************************************************************************

CORE-I-SUM: 0
CORE-W-SUM: 0
CORE-E-SUM: 0
EOT

    conf_process::GenerateFile($path_reports_s . "Mcu_Report.txt", $strReport_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateASCIITable: Generates an ASCII matrix of each signal with each Postbuild config
#
# Parameters:
# $_[0]: Reference of table array [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateASCIITable
{
    my $TableData_pa = $_[0];
    my @ColWidthMax_a;
    my @SprintfVarString_s;
    my $SprintfString_s;
    my $SprintfFormatString_s = '';
    my $SprintfLineString_s   = '';
    my $ReturnStr_s           = '';

    # Get max width of all rows and store them seperatly
    foreach my $row_pa (@{$TableData_pa})
    {
        my $ColIdx_s = 0;
        foreach my $cell_s (@{$row_pa})
        {
            # Pre-init possibly undefined value
            $ColWidthMax_a[$ColIdx_s] = 0 if (!defined $ColWidthMax_a[$ColIdx_s]);
            if (length($cell_s) > $ColWidthMax_a[$ColIdx_s])
            {
                $ColWidthMax_a[$ColIdx_s] = length($cell_s);
            }
            $ColIdx_s++;
        }
    }

    # Generate width format string for sprintf
    foreach my $RowWidth (@ColWidthMax_a)
    {
        $SprintfFormatString_s .= "|%-${RowWidth}s";
        $SprintfLineString_s   .= "+%-${RowWidth}s";
    }
    # Add newline to both srings
    $SprintfFormatString_s .= "|\\n";
    $SprintfLineString_s   .= "+\\n";

    # Generate the whole ASCII table
    foreach my $row_pa (@{$TableData_pa})
    {
        # Create data part for sprintf
        foreach my $row_s (@{$row_pa})
        {
            push(@SprintfVarString_s, "\"$row_s\"");
        }

        # Genertate line delimiter
        $SprintfString_s = "sprintf(\"$SprintfLineString_s\", " . join(",", map {"\"-\" x $_"} @ColWidthMax_a) . ")";
        $ReturnStr_s .= eval $SprintfString_s;

        # Generate data line
        $SprintfString_s = "sprintf(\"$SprintfFormatString_s\", " . join(",", @SprintfVarString_s) . ")";
        $ReturnStr_s .= eval $SprintfString_s;

        # Delete array for next loop run
        @SprintfVarString_s = ();
    }

    # Genertate last line delimiter
    $SprintfString_s = "sprintf(\"$SprintfLineString_s\", " . join(",", map {"\"-\" x $_"} @ColWidthMax_a) . ")";

    $ReturnStr_s .= eval $SprintfString_s;
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardGeneralResetCfg: Pushes resets to rba_Reset which are required to to map
# Mcu_GetResetReason -> rba_Reset_GetResetReason
# Mcu_PerformReset   -> rba_Reset_Request
# for Autosar compatibility
#
# Parameters: none
#----------------------------------------------------------------------------------------------------------------------
sub ForwardGeneralResetCfg
{
    my $McuPerformResetApi_s = $_[0];

    # To satisfy
    # MCU134: The MCU module shall provide at least the values MCU_POWER_ON_RESET and
    # MCU_RESET_UNDEFINED for the enumeration Mcu_ResetType.
    # the MCU_RESET_UNDEFINED is pushed here (ECUM uses it today).
    # MCU_POWER_ON_RESET is not pushed since then it would exists but would never be reported
    # by Mcu_GetResetReason since this maps to rba_Reset and power on is called RBA_RESET_POWERON_E in rba_Reset
    conf_process::Push(
        "Mcu",
        ["rba_Reset"],
        {
            rba_Reset__KEY      => {content => "rba_Reset"},
            rba_Reset_Config    => {
                rba_Reset_Config__KEY   => {content => "rba_Reset_Config"},
                rba_Reset_ConfData      => [
                    (
                        {
                            rba_Reset_ConfData__KEY => {content => "MCU_RESET_UNDEFINED"},
                                rba_Reset_DemVis        => {content => "RBA_RESET_DEM_0"},
                                rba_Reset_Desc          => {content => "Mcu Module dummy reset type for Mcu_GetResetReason()"},
                                rba_Reset_GrpId         => {content => "MCU_RB_GET_RESET_REASON"},
                                rba_Reset_HistBufVis    => {content => "true"},
                                rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"},
                        }
                    )
                ]
            },
        },
        "/RB/RBA/rba_Reset/EcucModuleDefs"
    );

    # this reset reason is used if someone calls Mcu_PerformReset() which is not allowed in DGS environment
    if($McuPerformResetApi_s == 1)
    {
        conf_process::Push(
            "Mcu",
            ["rba_Reset"],
            {
                rba_Reset__KEY      => {content => "rba_Reset"},
                rba_Reset_Config    => {
                    rba_Reset_Config__KEY   => {content => "rba_Reset_Config"},
                    rba_Reset_ConfData      => [
                        (
                            {
                                rba_Reset_ConfData__KEY => {content => "MCU_RESET_ILLEGAL_CALL_OF_MCU_PERFORM_RESET"},
                                    rba_Reset_DemVis        => {content => "RBA_RESET_DEM_0"},
                                    rba_Reset_Desc          => {content => "Illegal usage of Mcu_PerformReset()"},
                                    rba_Reset_GrpId         => {content => "MCU_RB_MCU_PERFORM_RESET"},
                                    rba_Reset_HistBufVis    => {content => "true"},
                                    rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND"},
                            }
                        )
                    ]
                },
            },
            "/RB/RBA/rba_Reset/EcucModuleDefs"
        );
    }
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardErrIntCfg: Pushes resets for Bus error interrupts to rba_Reset
#
# Parameters: none
#----------------------------------------------------------------------------------------------------------------------
sub ForwardErrIntCfg
{
  # Check this list for every MCU_RB_MACHINE_TYPE !!!
  # Changes made here needs to be applied also in Mcu_Rb_ErrorInt_Ifx.c

  # The not available are pushed to be on the safe side. If for ex. MCI1 is available on the device
  # but forgotten in the list below we would have the wrong reset reason in the history buffer.

  my @XbarResetReasons_a = (
    # XBAR_IDINTSAT
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI00",
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI01",     # Not available
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI02",     # Not available
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI03",     # Not available
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI04",
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI05",
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI06",
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI07",
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI08",
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI09",
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI10",
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI11",
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI12",
    "MCU_RB_RESET_XBAR_TRANS_ID_MCI13",

    "MCU_RB_RESET_XBAR_TRANS_ID_SCI00",
    "MCU_RB_RESET_XBAR_TRANS_ID_SCI01",
    "MCU_RB_RESET_XBAR_TRANS_ID_SCI02",
    "MCU_RB_RESET_XBAR_TRANS_ID_SCI03",
    "MCU_RB_RESET_XBAR_TRANS_ID_SCI04",
    "MCU_RB_RESET_XBAR_TRANS_ID_SCI05",     # Not available
    "MCU_RB_RESET_XBAR_TRANS_ID_SCI06",
    "MCU_RB_RESET_XBAR_TRANS_ID_SCI07",
    "MCU_RB_RESET_XBAR_TRANS_ID_SCI08",
    "MCU_RB_RESET_XBAR_TRANS_ID_SCI09",
    "MCU_RB_RESET_XBAR_TRANS_ID_SCI10",

    "MCU_RB_RESET_XBAR_TRANS_DEF_SLAVE",

    # XBAR_INTSAT
    "MCU_RB_RESET_XBAR_PROT_SCI00",
    "MCU_RB_RESET_XBAR_PROT_SCI01",
    "MCU_RB_RESET_XBAR_PROT_SCI02",
    "MCU_RB_RESET_XBAR_PROT_SCI03",
    "MCU_RB_RESET_XBAR_PROT_SCI04",
    "MCU_RB_RESET_XBAR_PROT_SCI05",         # Not available
    "MCU_RB_RESET_XBAR_PROT_SCI06",
    "MCU_RB_RESET_XBAR_PROT_SCI07",
    "MCU_RB_RESET_XBAR_PROT_SCI08",
    "MCU_RB_RESET_XBAR_PROT_SCI09",
    "MCU_RB_RESET_XBAR_PROT_SCI10",

    "MCU_RB_RESET_XBAR_PROT_DEF_SLAVE",

    "MCU_RB_RESET_XBAR_STARV_SCI00",
    "MCU_RB_RESET_XBAR_STARV_SCI01",
    "MCU_RB_RESET_XBAR_STARV_SCI02",
    "MCU_RB_RESET_XBAR_STARV_SCI03",
    "MCU_RB_RESET_XBAR_STARV_SCI04",
    "MCU_RB_RESET_XBAR_STARV_SCI05",        # Not available
    "MCU_RB_RESET_XBAR_STARV_SCI06",
    "MCU_RB_RESET_XBAR_STARV_SCI07",
    "MCU_RB_RESET_XBAR_STARV_SCI08",
    "MCU_RB_RESET_XBAR_STARV_SCI09",
    "MCU_RB_RESET_XBAR_STARV_SCI10",

    "MCU_RB_RESET_XBAR_STARV_DEF_SLAVE",

    # SBCU
    "MCU_RB_RESET_BUSERR_SBCU",

    # UNKNOWN is used if the Error Interrupt is called but no reason could be found (should never be seen)
    "MCU_RB_RESET_UNKNOWN",
  );

  foreach my $Reset_s (@XbarResetReasons_a)
  {
      conf_process::Push(
          "Mcu",
          ["rba_Reset"],
          {
            rba_Reset__KEY      => {content => "rba_Reset"},
              rba_Reset_Config  => {
                rba_Reset_Config__KEY   => {content => "rba_Reset_Config"},
                rba_Reset_ConfData      => [
                  (
                    {
                      rba_Reset_ConfData__KEY => {content => $Reset_s },
                              rba_Reset_DemVis        => {content => "RBA_RESET_DEM_0" },
                              rba_Reset_Desc          => {content => "Mcu Module detected a " . $Reset_s . " Error Interrupt"  },
                              rba_Reset_GrpId         => {content => "MCU_RB_RESET_BUSERR_GRP" },
                              rba_Reset_HistBufVis    => {content => "true" },
                              rba_Reset_LoopCond      => {content => "RBA_RESET_DEFAULT_LOOPCOND" },
                           }
                       )
                ]
               },
          },
           "/RB/RBA/rba_Reset/EcucModuleDefs"
    )
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generate the Mcu_Cfg.c
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
    # Store supplied information
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $nameTemplateFile_s             = 'Mcu_Cfg.ct';
    my $nameGenFile_s                  = 'Mcu_Cfg.c';
    my %CpuInfo_h                      = %{GetCpuInfo()};
    my $contentsGenFile_s              = '';
    my $LockStepArray_s                = '';
    my $LockStepHeader_s               = '';

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    $contentsGenFile_s = conf_process::GetFileContent('Mcu', $dirSource_s . $nameTemplateFile_s);

    if(GetMcuMachineInfo("MachineFam") eq "MCU_RB_IFX_UC1")
    {
        my $MachineSubType_s     = GetMcuMachineInfo("MachineSubType");
        my $NumOfCores_s         = scalar(keys(%{$CpuInfo_h{$MachineSubType_s}{'MachineType'}{'CoreInfo'}}));
        my $LockStepArrayLines_s = '';

        $LockStepHeader_s = "#include RBA_REG_SCU_H\n";

        foreach my $LockStepCoreInfo_s (sort(keys(%{$CpuInfo_h{$MachineSubType_s}{'MachineType'}{'CoreInfo'}})))
        {
            $LockStepArrayLines_s .= sprintf("    %-40s // Address of LCLCON register for Core %s\n",
                $CpuInfo_h{$MachineSubType_s}{'MachineType'}{'CoreInfo'}{$LockStepCoreInfo_s}{'LockStepInfo'} . ",",
                $LockStepCoreInfo_s
            );
        }

        $LockStepArray_s = <<EOT;
#define MCU_START_SEC_NORMAL_CONST_32
#include "Mcu_Cfg_MemMap.h"

/* MISRA RULE 11.3 VIOLATION: Cast between a pointer to object and an integral type. Is needed for invalid marker (if one exist)*/
volatile uint32* const Mcu_Rb_LockStep_acpvu32[$NumOfCores_s] =
{
$LockStepArrayLines_s
};

#define MCU_STOP_SEC_NORMAL_CONST_32
#include "Mcu_Cfg_MemMap.h"
EOT
    }
    elsif(GetMcuMachineInfo("MachineFam") eq "MCU_RB_JDP_UC1")
    {
        my $MachineSubType_s     = GetMcuMachineInfo("MachineSubType");
        my $NumOfCores_s         = scalar(keys(%{$CpuInfo_h{$MachineSubType_s}{'MachineType'}{'CoreInfo'}}));
        my $LockStepArrayLines_s = '';

        $LockStepHeader_s = "#include RBA_REG_MC_ME_H\n";

        foreach my $LockStepCoreInfo_s (sort(keys(%{$CpuInfo_h{$MachineSubType_s}{'MachineType'}{'CoreInfo'}})))
        {
            $LockStepArrayLines_s .= sprintf("    %-40s // Bit Position in MC_ME.CS for Core %s\n",
                $CpuInfo_h{$MachineSubType_s}{'MachineType'}{'CoreInfo'}{$LockStepCoreInfo_s}{'LockStepInfo'} . ",",
                $LockStepCoreInfo_s
            );
        }

        $LockStepArray_s = <<EOT;
#define MCU_START_SEC_NORMAL_CONST_8
#include "Mcu_Cfg_MemMap.h"

const uint8 Mcu_Rb_LockStep_acu8[$NumOfCores_s] =
{
$LockStepArrayLines_s
};

#define MCU_STOP_SEC_NORMAL_CONST_8
#include "Mcu_Cfg_MemMap.h"

EOT
    }
    else
    {
        conf_process::Exit("Mcu: Unkown Machine Family: " . GetMcuMachineInfo("MachineFam"));
    }

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/MCU_LOCKSTEP_HEADER\/>/$LockStepHeader_s/;
    $contentsGenFile_s =~ s/<\/MCU_LOCKSTEP_INFO_ARRAYS\/>/$LockStepArray_s/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GeneratePBCfgC: Generate Mcu_PBcfg.c
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBCfgC
{
    # Store supplied information
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $nameTemplateFile_s             = 'Mcu_PBcfg.ct';
    my $nameGenFile_s                  = 'Mcu_PBcfg.c';
    my $contentsGenFile_s              = '';
    my $Mcu_PBData_s                   = '';

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    # Read template
    $contentsGenFile_s = conf_process::GetFileContent('Mcu', $dirSource_s . $nameTemplateFile_s);

    # Create dummy PostBuild init pointer, since Mcu does not have any postbuild data up to now
    $Mcu_PBData_s .= <<EOT;
#define MCU_START_SEC_SLOW_CONST_8
#include "Mcu_Cfg_MemMap.h"

EOT

    $Mcu_PBData_s .= join("\n", map("const Mcu_ConfigType $_ = 0;", @{GetPbCfgNames("Mcu", "McuModuleConfiguration")}));

    $Mcu_PBData_s .= <<EOT;


#define MCU_STOP_SEC_SLOW_CONST_8
#include "Mcu_Cfg_MemMap.h"
EOT

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/MCU_POSTBUILD_ARRAYS\/>/$Mcu_PBData_s/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GetPbCfgNames: Returns a sorted array of all known PostBuild names
#
# Parameters:
#   $_[0]: ModuleName
#   $_[1]: PostBuild container name
#----------------------------------------------------------------------------------------------------------------------
sub GetPbCfgNames
{
    my $ModName_s           = $_[0];
    my $PBContainerName_s   = $_[1];
    my @result_a            = ();

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop($ModName_s);

    if(defined $ecuc_ph)
    {
        foreach my $PBCfg_ph (@{$ecuc_ph->{$PBContainerName_s}})
        {
            push(@result_a, $PBCfg_ph->{$PBContainerName_s.'__KEY'}{'content'});
        }
    }

    return [sort(@result_a)];
}

#----------------------------------------------------------------------------------------------------------------------
# ExtractPostBuildName: Extracts the individual name from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: post build dataset name [IN]
#
# Example:
# Input:   "McuModuleConfiguration_4cyl" or "McuModuleConfiguration"
# Returns: The name suffix or "" if name is correct, otherwise conf process exits.
#----------------------------------------------------------------------------------------------------------------------
sub ExtractPostBuildName
{
  my $DataSetName_s  = $_[0];
  my $PBName_s;

  if ($DataSetName_s =~ /^McuModuleConfiguration$/)
  {
      $PBName_s = "";
  }
  elsif ($DataSetName_s =~ /^McuModuleConfiguration(_.+)$/)
  {
      $PBName_s = $1;
  }
  else
  {
      conf_process::Exit( "ERROR: $DataSetName_s is not a valid PostBuild configuration name!\n".
                          "Valid names are: McuModuleConfiguration or McuModuleConfiguration_<PostbuildName>");
  }

  return $PBName_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetMcuMachineInfo: Read the Machine Type information form Mcu hash
# This function can not be called in the Validate step
#
# Parameters:
# $_[0]: Type of information which sould be returned (MachineFam, MachineType, MachineSubType, Architecture, ByteOrder )
#----------------------------------------------------------------------------------------------------------------------
sub GetMcuMachineInfo
{
    my $InfoType   = $_[0];
    my $McuEcuc_ph = conf_process::Pop("Mcu");

    if (defined $McuEcuc_ph)
    {
        if(defined $McuEcuc_ph->{'McuRbCpuInformation'})
        {
            if($InfoType eq "MachineFam")
            {
                return $McuEcuc_ph->{'McuRbCpuInformation'}{'McuRbMachineFam'}{'content'};
            }
            elsif($InfoType eq "MachineDev")
            {
                return $McuEcuc_ph->{'McuRbCpuInformation'}{'McuRbMachineDev'}{'content'};
            }
            elsif($InfoType eq "MachineType")
            {
                return $McuEcuc_ph->{'McuRbCpuInformation'}{'McuRbMachineType'}{'content'};
            }
            elsif($InfoType eq "MachineSubType")
            {
                return $McuEcuc_ph->{'McuRbCpuInformation'}{'McuRbMachineSubType'}{'content'};
            }
            elsif($InfoType eq "Architecture")
            {
                return $McuEcuc_ph->{'McuRbCpuInformation'}{'McuRbArchitecture'}{'content'};
            }
            elsif($InfoType eq "ByteOrder")
            {
                return $McuEcuc_ph->{'McuRbCpuInformation'}{'McuRbByteOrder'}{'content'};
            }
            else
            {
                conf_process::Exit("ERROR: Invalid parameter for GetMcuMachineInfo (valid ones are MachineFam, MachineDev, MachineType, MachineSubType)");
            }
        }
        else
        {
            conf_process::Exit("ERROR: McuRbCpuInformation is not available (GetMcuMachineInfo() can not be called in Mcu_Validate)");
        }
    }
    else
    {
        conf_process::Exit("ERROR: Mcu configuration not available");
    }
}

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    # Return only script name to have no full path in reports -> for easy report file diff
    return basename(__FILE__);

    # Could be changed to
    #my $path_s = __FILE__;
    #conf_process::MakePathRelative($path_s);
    #return $path_s;

    # but up to now MakePathRelative ist not 100% safe to work under all conditions
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateMachineCfgH: Generates the header file which is used in the link run
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateMachineCfgH
{
    # Store supplied information
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $nameTemplateFile_s             = 'Mcu_Cfg_Machine.ht';
    my $nameGenFile_s                  = 'Mcu_Cfg_Machine.h';
    my $Mcu_MachineDefines_s           = '';
    my $Mcu_MachineTypeDefine_s        = '';
    my $contentsGenFile_s              = '';
    my %CpuInfo_h                      = %{GetCpuInfo()};
    my $MachineSubType_s               = GetMcuMachineInfo("MachineSubType");
    my %MachineDefines_h;

    # Collect all supported MachineTypes, MachineDevices and MachineFamilies defines
    # Loop over all MachineSubType
    foreach my $Cpu_s (sort(keys(%CpuInfo_h)))
    {
        $MachineDefines_h{$CpuInfo_h{$Cpu_s}{'Define'}}
            = $CpuInfo_h{$Cpu_s}{'Id'};
        $MachineDefines_h{$CpuInfo_h{$Cpu_s}{'MachineType'}{'Define'}}
            = $CpuInfo_h{$Cpu_s}{'MachineType'}{'Id'};
        $MachineDefines_h{$CpuInfo_h{$Cpu_s}{'MachineType'}{'MachineDev'}{'Define'}}
            = $CpuInfo_h{$Cpu_s}{'MachineType'}{'MachineDev'}{'Id'};
        $MachineDefines_h{$CpuInfo_h{$Cpu_s}{'MachineType'}{'MachineDev'}{'MachineFam'}{'Define'}}
            = $CpuInfo_h{$Cpu_s}{'MachineType'}{'MachineDev'}{'MachineFam'}{'Id'};
    }

    # Sort $MachineDefines_h according to MACHINE_FAM name and then according their #define number
    foreach my $Cpu_s (sort({(substr($a,0,10) cmp substr($b,0,10)) || ($MachineDefines_h{$a} <=> $MachineDefines_h{$b})} keys(%MachineDefines_h)))
    {
        $Mcu_MachineDefines_s .= CreateDefine($Cpu_s, $MachineDefines_h{$Cpu_s});
    }

    # Create #defines for current Cpu
    $Mcu_MachineTypeDefine_s .= CreateDefine('MCU_RB_MACHINE_FAM'    , $CpuInfo_h{$MachineSubType_s}{'MachineType'}{'MachineDev'}{'MachineFam'}{'Define'});
    $Mcu_MachineTypeDefine_s .= CreateDefine('MCU_RB_MACHINE_DEV'    , $CpuInfo_h{$MachineSubType_s}{'MachineType'}{'MachineDev'}{'Define'});
    $Mcu_MachineTypeDefine_s .= CreateDefine('MCU_RB_MACHINE_TYPE'   , $CpuInfo_h{$MachineSubType_s}{'MachineType'}{'Define'});
    $Mcu_MachineTypeDefine_s .= CreateDefine('MCU_RB_MACHINE_SUBTYPE', $MachineSubType_s);
    $Mcu_MachineTypeDefine_s .= CreateDefine('MCU_RB_BYTE_ORDER'     , "MCU_RB_" . $CpuInfo_h{$MachineSubType_s}{'MachineType'}{'MachineDev'}{'MachineFam'}{'ByteOrder'});
    $Mcu_MachineTypeDefine_s .= CreateDefine('MCU_RB_ARCHITECTURE'   , $CpuInfo_h{$MachineSubType_s}{'MachineType'}{'MachineDev'}{'MachineFam'}{'Architecture'});

    # Create #define MCU_RB_NR_OF_AVL_CORES
    $Mcu_MachineTypeDefine_s .= CreateDefine('MCU_RB_NR_OF_AVL_CORES', $CpuInfo_h{$MachineSubType_s}{'MachineType'}{'MachineDev'}{'NumCores'}."u");

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    $contentsGenFile_s = conf_process::GetFileContent('Mcu', $dirSource_s . $nameTemplateFile_s);

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/MCU_MACHINE_DEFINES\/>/$Mcu_MachineDefines_s/;
    $contentsGenFile_s =~ s/<\/MCU_MACHINETYPE_DEFINES\/>/$Mcu_MachineTypeDefine_s/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates Mcu_Cfg.h
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
# $_[3]: Reference to (already prepared) Cpu configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    # Store supplied information
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $ecucGeneral_ph                 = $_[2];
    my $ecucCpuCfg_ph                  = $_[3];
    my %CpuInfo_h                      = %{GetCpuInfo()};
    my $nameTemplateFile_s             = 'Mcu_Cfg.ht';
    my $nameGenFile_s                  = 'Mcu_Cfg.h';
    my $contentsGenFile_s              = '';
    my $Mcu_GeneralDefines_s           = '';
    my $Mcu_PbExtDec_s                 = '';
    my $Mcu_LockStepExtDec_s           = '';
    my $Mcu_ArbCon_s                   = '';
    my $Mcu_DbCon_s                    = '';
    my $NumOfLockStepCfg_s;
    my @PbNames_a;


    # Fill out the Mcu_General setting
    $Mcu_GeneralDefines_s .= CreateDefine( "MCU_VERSION_INFO_API",      (($ecucGeneral_ph->{'McuVersionInfoApi'}    != 0) ? 'STD_ON' : 'STD_OFF'));
    $Mcu_GeneralDefines_s .= CreateDefine( "MCU_DEV_ERROR_DETECT",      (($ecucGeneral_ph->{'McuDevErrorDetect'}    != 0) ? 'STD_ON' : 'STD_OFF'));
    $Mcu_GeneralDefines_s .= CreateDefine( "MCU_PERFORM_RESET_API",     (($ecucGeneral_ph->{'McuPerformResetApi'}   != 0) ? 'STD_ON' : 'STD_OFF'));

    $Mcu_GeneralDefines_s .= CreateDefine( "MCU_RB_LEGACY_GETECUTYPE_INTERNAL",         0);
    $Mcu_GeneralDefines_s .= CreateDefine( "MCU_RB_LEGACY_GETECUTYPE_INTEGRATION_CODE", 1);
    $Mcu_GeneralDefines_s .= CreateDefine( "MCU_RB_LEGACY_GETECUTYPE",
                                           (($ecucGeneral_ph->{'McuRbLegacyGetECUType'} eq "INTERNAL") ?
                                           'MCU_RB_LEGACY_GETECUTYPE_INTERNAL' : 'MCU_RB_LEGACY_GETECUTYPE_INTEGRATION_CODE')
                             );

    $Mcu_GeneralDefines_s .= CreateDefine( "MCU_RB_ERROR_INTERRUPTS",   (($ecucCpuCfg_ph->{'McuErrorInt'} eq "Enabled")   ? 'STD_ON' : 'STD_OFF'));

    # Get all PostBuild names
    # -> the returned list of PostBuild configuration names is already sorted
    @PbNames_a = @{GetPbCfgNames("Mcu", "McuModuleConfiguration")};

    # Create redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1
    if (scalar(@PbNames_a) > 1)
    {
        $Mcu_PbExtDec_s .= join("", map(CreateDefine("Mcu_Config" . ExtractPostBuildName($_), $_), @PbNames_a)) . "\n";
    }
    else
    {
        $Mcu_PbExtDec_s .= CreateDefine("Mcu_Config", $PbNames_a[0]) . "\n";
    }

    # Add exten decleration for PostBuild datasets
    $Mcu_PbExtDec_s .= <<EOT;
#define MCU_START_SEC_SLOW_CONST_8
#include "Mcu_Cfg_MemMap.h"

EOT

    $Mcu_PbExtDec_s .= join("\n", map("extern const Mcu_ConfigType $_;", @PbNames_a));

    $Mcu_PbExtDec_s .= <<EOT;


#define MCU_STOP_SEC_SLOW_CONST_8
#include "Mcu_Cfg_MemMap.h"
EOT

    # Get Number of lock step entries for the current machine type (can be bigger than the real number of Core's)
    $NumOfLockStepCfg_s = scalar(keys(%{$CpuInfo_h{GetMcuMachineInfo("MachineSubType")}{'MachineType'}{'CoreInfo'}}));

    # Add exten decleration for LockStep configuration Array
    if(GetMcuMachineInfo("MachineFam")    eq "MCU_RB_IFX_UC1")
    {
        $Mcu_LockStepExtDec_s = <<EOT;
#define MCU_START_SEC_NORMAL_CONST_32
#include "Mcu_Cfg_MemMap.h"

extern volatile uint32* const Mcu_Rb_LockStep_acpvu32[$NumOfLockStepCfg_s];

#define MCU_STOP_SEC_NORMAL_CONST_32
#include "Mcu_Cfg_MemMap.h"
EOT
    }
    elsif(GetMcuMachineInfo("MachineFam") eq "MCU_RB_JDP_UC1")
    {
        $Mcu_LockStepExtDec_s = <<EOT;
#define MCU_START_SEC_NORMAL_CONST_8
#include "Mcu_Cfg_MemMap.h"

extern const uint8 Mcu_Rb_LockStep_acu8[$NumOfLockStepCfg_s];

#define MCU_STOP_SEC_NORMAL_CONST_8
#include "Mcu_Cfg_MemMap.h"

EOT
    }
    else
    {
        conf_process::Exit("Mcu: Unkown Machine Family: " . GetMcuMachineInfo("MachineFam"));
    }

    # Generate ARBCON and DBCON init code
    if(GetMcuMachineInfo("MachineFam") eq "MCU_RB_IFX_UC1")
    {
        my $Xbar_Arbiters_s;

        # check if Arbiter data is present
        if(!exists $CpuInfo_h{GetMcuMachineInfo("MachineSubType")}{'MachineType'}{'Xbar_Arbiter'})
        {
            conf_process::Exit("Mcu: No Arbiter data found for " . GetMcuMachineInfo("MachineSubType"));
        }

        # get all available arbiters for the current sub machine type
        $Xbar_Arbiters_s = $CpuInfo_h{GetMcuMachineInfo("MachineSubType")}{'MachineType'}{'Xbar_Arbiter'};

        # remove all possible spaces from comma seperated list
        $Xbar_Arbiters_s =~ s/\s//g;

        $Mcu_ArbCon_s .= <<EOT;
#define MCU_PRV_RB_ARBCON_INIT()                                                    \\
    /* MISRA RULE 1.1 VIOLATION: statement expression is required by function */    \\
EOT

        $Mcu_DbCon_s  .= <<EOT;
#define MCU_PRV_RB_DBCON_INIT()                                                     \\
    /* MISRA RULE 1.1 VIOLATION: statement expression is required by function */    \\
EOT
        # generate code for all ARBCON and DBCON registers
        foreach my $Xbar_Arbiter_s (split(",", $Xbar_Arbiters_s))
        {
            $Mcu_ArbCon_s .= <<EOT;
    Mcu_Prv_Or(XBAR.ARBCON${Xbar_Arbiter_s}, 0x13uL);                                               \\
EOT

            $Mcu_DbCon_s .= <<EOT;
    Mcu_Prv_SetBit(XBAR, DBCON${Xbar_Arbiter_s}, DBCOND_REARM);                                     \\
EOT
        }
    }

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    $contentsGenFile_s = conf_process::GetFileContent('Mcu', $dirSource_s . $nameTemplateFile_s);

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/MCU_PBCFG_EXTERNAL_DECL\/>/$Mcu_PbExtDec_s/;
    $contentsGenFile_s =~ s/<\/MCU_LOCKSTEP_EXTERNAL_DECL\/>/$Mcu_LockStepExtDec_s/;
    $contentsGenFile_s =~ s/<\/MCU_GENERAL_CONFIG\/>/$Mcu_GeneralDefines_s/;
    $contentsGenFile_s =~ s/<\/MCU_ARBCON\/>/$Mcu_ArbCon_s/;
    $contentsGenFile_s =~ s/<\/MCU_DBCON\/>/$Mcu_DbCon_s/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to generate a #define
#
# Parameters:
# $_[0]: Name of the define to be generated
# $_[1]: Value which should be assigned to the define
#----------------------------------------------------------------------------------------------------------------------
sub CreateDefine {
    my $name_s  = shift();
    my $value_s = shift();

    return sprintf( "#define %-80s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# Get_McuGeneralConfiguration: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_McuGeneralConfiguration
{
    # Store supplied information and declare result hash
    my $ErrorMsg_pa  = $_[0];
    my %result_h;

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop("Mcu");

    # Get general information from ECUC values
    my $ecucGeneral_ph = $ecuc_ph->{'McuGeneralConfiguration'};

    # Check if General container exist
    if(!defined($ecucGeneral_ph))
    {
        push(@{$ErrorMsg_pa},
            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
            "# " . Where() . "\n" .
            "#\n" .
            "# No McuGeneral section found in ECU configuration parameters!\n"
        );
    }

    # Validate and store the McuDevErrorDetect switch
    if(!defined($ecucGeneral_ph->{'McuDevErrorDetect'}))
    {
        push(@{$ErrorMsg_pa},
            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
            "# " . Where() . "\n" .
            "#\n" .
            "# No McuGeneralConfiguration->McuDevErrorDetect setting found!\n"
        );
    }
    $result_h{'McuDevErrorDetect'} = conf_process::GetBoolean($ecucGeneral_ph->{'McuDevErrorDetect'}{'content'}, 'McuDevErrorDetect');

    # Validate and store the McuVersionInfoApi switch
    if(!defined($ecucGeneral_ph->{'McuVersionInfoApi'}))
    {
        push(@{$ErrorMsg_pa},
            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
            "# " . Where() . "\n" .
            "#\n" .
            "# No McuGeneralConfiguration->McuVersionInfoApi setting found!\n"
        );
    }
    $result_h{'McuVersionInfoApi'} = conf_process::GetBoolean($ecucGeneral_ph->{'McuVersionInfoApi'}{'content'}, 'McuVersionInfoApi');

    # Validate and store the McuPerformResetApi switch
    if(!defined($ecucGeneral_ph->{'McuPerformResetApi'}))
    {
        push(@{$ErrorMsg_pa},
            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
            "# " . Where() . "\n" .
            "#\n" .
            "# No McuGeneralConfiguration->McuPerformResetApi setting found!\n"
        );
    }
    $result_h{'McuPerformResetApi'} = conf_process::GetBoolean($ecucGeneral_ph->{'McuPerformResetApi'}{'content'}, 'McuPerformResetApi');

    # Validate and store the McuRbLegacyGetECUType switch
    if(!defined($ecucGeneral_ph->{'McuRbLegacyGetECUType'}))
    {
        # set default value
        $result_h{'McuRbLegacyGetECUType'} = 'INTERNAL';
    }
    else
    {
        my $McuRbLegacyGetECUType_s = $ecucGeneral_ph->{'McuRbLegacyGetECUType'}{'content'};

        if (($McuRbLegacyGetECUType_s eq 'INTERNAL') || ($McuRbLegacyGetECUType_s eq 'INTEGRATION_CODE'))
        {
            $result_h{'McuRbLegacyGetECUType'} = $McuRbLegacyGetECUType_s;
        }
        else
        {
            push(@{$ErrorMsg_pa},
                "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                "# " . Where() . "\n" .
                "#\n" .
                "# Invalid configuration for McuGeneralConfiguration->McuRbLegacyGetECUType\n" .
                "#\n" .
                "# Configured value  : $McuRbLegacyGetECUType_s\n" .
                "# Valid configuratin: INTERNAL or INTEGRATION_CODE"
            );
        }
    }

    return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# Get_McuCpuConfiguration: Checks the validity of the McuCpu configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Get_McuCpuConfiguration
{
    # Store supplied information and declare result hash
    my $ErrorMsg_pa  = $_[0];
    my %CpuInfo_h    = %{GetCpuInfo()};
    my %result_h;

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop("Mcu");

    # Get McuRbCpuConfiguration information from ECUC values
    my $ecucCpuConf_ph = $ecuc_ph->{'McuRbCpuConfiguration'};

    # Check if McuRbCpuConfiguration exists
    if(!defined($ecucCpuConf_ph))
    {
        push(@{$ErrorMsg_pa},
            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
            "# " . Where() . "\n" .
            "#\n" .
            "# No McuCpuConfiguration section found in ECU configuration parameters!\n" .
            "#\n" .
            "# Mcu->McuRbCpuConfiguration\n"
        )
    }

    # Check if McuRbCpuType does exist and validate McuRbCpuType
    if(!defined($ecucCpuConf_ph->{'McuRbCpuType'}) || !exists($CpuInfo_h{$ecucCpuConf_ph->{'McuRbCpuType'}{'content'}}))
    {
        my $SupportedMachineTypes = "\n#\t\t\t" . join("\n#\t\t\t", sort(keys(%CpuInfo_h)));
        my $ConfiguredCpuType_s;

        # Set $ConfiguredCpuType_s to configured Machine Type or to "Tag is not configured"
        $ConfiguredCpuType_s = defined($ecucCpuConf_ph->{'McuRbCpuType'}) ? $ecucCpuConf_ph->{'McuRbCpuType'}{'content'} : "Tag is not configured";

        # Set it to "Tag is empty" if it is empty
        $ConfiguredCpuType_s = "Tag is empty" if($ConfiguredCpuType_s eq "");

        push(@{$ErrorMsg_pa},
            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
            "# " . Where() . "\n" .
            "#\n" .
            "#   Mcu->McuRbCpuConfiguration->McuRbCpuType\n" .
            "#\n" .
            "#   Configured value: $ConfiguredCpuType_s\n" .
            "#   Valid values    : $SupportedMachineTypes\n" .
            "#\n"
        );
    }

    # Store McuRbCpuType in result hash
    $result_h{'McuCpuType'} = $ecucCpuConf_ph->{'McuRbCpuType'}{'content'};

    # Check ErrorInterrupt config
    if(defined($ecucCpuConf_ph->{'McuRbErrorInterrupts'}{'content'}))
    {
        # Validate the string
        if($ecucCpuConf_ph->{'McuRbErrorInterrupts'}{'content'} !~ m/^(Enabled|Disabled)$/)
        {
            push(@{$ErrorMsg_pa},
                "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                "# " . Where() . "\n" .
                "#\n" .
                "# Invalid configuration of:\n" .
                "# Mcu->McuRbCpuConfiguration->McuRbErrorInterrupts = " . $ecucCpuConf_ph->{'McuRbErrorInterrupts'}{'content'} . "\n" .
                "# Valid config is: Enabled or Disabled"
            );
        }

        # Check if it is disabled for JDP if not report error
        if($CpuInfo_h{$result_h{'McuCpuType'}}{'MachineType'}{'MachineDev'}{'MachineFam'}{'Define'} eq "MCU_RB_JDP_UC1")
        {
            # JDP machine family is active and ErrorInterrupts are active which is not supported on JDP
            if($ecucCpuConf_ph->{'McuRbErrorInterrupts'}{'content'} eq "Enabled")
            {
                push(@{$ErrorMsg_pa},
                    "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                    "# " . Where() . "\n" .
                    "#\n" .
                    "# Mcu->McuRbCpuConfiguration->McuRbErrorInterrupts = " . $ecucCpuConf_ph->{'McuRbErrorInterrupts'}{'content'} . "\n" .
                    "# Is not supported for JDP please delete this tag"
                );
            }
        }

        # Read ErrorInterrupt configuration and store it
        $result_h{'McuErrorInt'} = $ecucCpuConf_ph->{'McuRbErrorInterrupts'}{'content'};
    }
    else
    {
        # If tag is not configured set default value
        if($CpuInfo_h{$result_h{'McuCpuType'}}{'MachineType'}{'MachineDev'}{'MachineFam'}{'Define'} eq "MCU_RB_IFX_UC1")
        {
            $result_h{'McuErrorInt'} = "Enabled";
        }
        elsif($CpuInfo_h{$result_h{'McuCpuType'}}{'MachineType'}{'MachineDev'}{'MachineFam'}{'Define'} eq "MCU_RB_JDP_UC1")
        {
            $result_h{'McuErrorInt'} = "Disabled"
        }
        else
        {
            conf_process::Exit("Mcu: Unkown Machine Family.");
        }
    }

    return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# ReportErrorAndExit: Calls conf_process::Exit with all the collected error messages
# The passed array is made unique so no duplicated items are printed
#
# Parameters:
# $_[0]: Array with error information  [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ReportErrorAndExit
{
    my $ErrorMsg_a = $_[0];
    my %seen_h = ();

    # Preserve order of array and remove duplicated items form array
    my @ErrMsgUnique_a = grep {!$seen_h{$_}++} @{$ErrorMsg_a};

    conf_process::Exit(join("\n", @ErrMsgUnique_a));
}

#----------------------------------------------------------------------------------------------------------------------
# Where: Returns the call stack with linenumber and subroutine name
#
# Parameters: None
#----------------------------------------------------------------------------------------------------------------------
sub Where()
{
    my $i      = 0;
    my $line_s = 0;

    my $package_s;
    my $filename_s;
    my $subroutine_s;

    my @result_a = ();

    do
    {
        my $LastLine_s = $line_s;

        ($package_s, $filename_s, $line_s, $subroutine_s) = caller($i);

        push(@result_a, "$subroutine_s (Line: $LastLine_s)") if ($i != 0);

        $i++;
    }while($filename_s !~ m/conf_process/i);

    return "In " . join(" called by ", @result_a);
}

#----------------------------------------------------------------------------------------------------------------------
# GetCpuInfo: Returns CPU hardware information for all CPU's
#
# Parameters:
#   None
# Returns:
#   Hash Ref wit CPU Information
#----------------------------------------------------------------------------------------------------------------------
sub GetCpuInfo
{
    ###################################################################################################################
    ###################################################################################################################
    ## Contact Rohith K Velloli (RBEI/EBA3) if a new MACHINE_TYPE is added below
    ###################################################################################################################
    ###################################################################################################################

    # Core numbering scheme
    # ======================
    # IFX physical         JDP physical        Logical (OS)
    # core numbering       core numbering      core numbering
    # -------------------------------------------------------
    #     0                    2                   0
    #     1                    0                   1
    #     2                    1                   2
    # -------------------------------------------------------

    # CoreInfo hash below uses the PHYSICAL CORE ID as an "index (the keys of the hash)".
    # The FreqSym is the name of the frequency which is pushed by rba_BootCtrl to
    # Mcu->McuModuleConfiguration->McuClockSettingConfig. This clock-name is used
    # to clock the core with given core id.

    use constant MachFamStrtNr_s     => 1;
    use constant MachTypeStrtNr_s    => 10;
    use constant MachSubTypeStrtNr_s => 50;
    use constant MachDevStrtNr_s     => 150;

    my $MachFamNr_s       = MachFamStrtNr_s;
    my $MachTypeNr_s      = MachTypeStrtNr_s;
    my $MachSubTypeNr_s   = MachSubTypeStrtNr_s;
    my $MachDevNr_s       = MachDevStrtNr_s;

    my %MachineFam_h = (
        ### IFX
        MCU_RB_IFX_UC1 => {
            Id => $MachFamNr_s++,
            Define => "MCU_RB_IFX_UC1",
            ByteOrder => "LITTLE_ENDIAN",
            Architecture => 32, },

        ### JDP
        MCU_RB_JDP_UC1 => {
            Id => $MachFamNr_s++,
            Define => "MCU_RB_JDP_UC1",
            ByteOrder => "BIG_ENDIAN",
            Architecture => 32, },
    );

    my %MachineDev_h = (
        ### IFX
        MCU_RB_IFX_UC1_DEV1_ALL => {
            Id => $MachDevNr_s++,
            MachineFam => $MachineFam_h{MCU_RB_IFX_UC1},
            Define => "MCU_RB_IFX_UC1_DEV1_ALL",
            NumCores   => 1 },

        MCU_RB_IFX_UC1_DEV2_ALL => {
            Id => $MachDevNr_s++,
            MachineFam => $MachineFam_h{MCU_RB_IFX_UC1},
            Define => "MCU_RB_IFX_UC1_DEV2_ALL",
            NumCores   => 2 },

        MCU_RB_IFX_UC1_DEV3_ALL => {
            Id => $MachDevNr_s++,
            MachineFam => $MachineFam_h{MCU_RB_IFX_UC1},
            Define => "MCU_RB_IFX_UC1_DEV3_ALL",
            NumCores   => 3 },

        MCU_RB_IFX_UC1_DEV4_ALL => {
            Id => $MachDevNr_s++,
            MachineFam => $MachineFam_h{MCU_RB_IFX_UC1},
            Define => "MCU_RB_IFX_UC1_DEV4_ALL",
            NumCores   => 3},

        ### JDP
        MCU_RB_JDP_UC1_DEV1_ALL => {
            Id => $MachDevNr_s++,
            MachineFam => $MachineFam_h{MCU_RB_JDP_UC1},
            Define => "MCU_RB_JDP_UC1_DEV1_ALL",
            NumCores   => 1 },

        MCU_RB_JDP_UC1_DEV2_ALL => {
            Id => $MachDevNr_s++,
            MachineFam => $MachineFam_h{MCU_RB_JDP_UC1},
            Define => "MCU_RB_JDP_UC1_DEV2_ALL",
            NumCores   => 2 },

        MCU_RB_JDP_UC1_DEV3_ALL => {
            Id => $MachDevNr_s++,
            MachineFam => $MachineFam_h{MCU_RB_JDP_UC1},
            Define => "MCU_RB_JDP_UC1_DEV3_ALL",
            NumCores   => 3 },

        MCU_RB_JDP_UC1_DEV4_ALL => {
            Id => $MachDevNr_s++,
            MachineFam => $MachineFam_h{MCU_RB_JDP_UC1},
            Define => "MCU_RB_JDP_UC1_DEV4_ALL",
            NumCores   => 3 },

        ### ST
        MCU_RB_ST_UC1_DEV3PLUS_ALL => {
            Id => $MachDevNr_s++,
            MachineFam => $MachineFam_h{MCU_RB_JDP_UC1},
            Define => "MCU_RB_ST_UC1_DEV3PLUS_ALL",
            NumCores   => 3 },
    );

    my %MachineType_h = (
        MCU_RB_IFX_UC1_DEV2_B   => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_IFX_UC1_DEV2_ALL},
            Define     => "MCU_RB_IFX_UC1_DEV2_B",
            CoreInfo   => {
                # Core-0 always exists and is the boot core in the system. If there is more than one core
                # then Core-0 is the TC16E core with the smallest amount of memory (typically the
                # peripheral processor). Typically this core will be lockstepped.
                # Core 1. If there is a second lockstepped core this is core-1
                # Core 2. If there is a performance core this is core-2
                0 => {LockStepInfo => $IFX_CoreWithoutLockStep_s,   FreqSym => "F_CPU0"},
                1 => {LockStepInfo => "&SCU.LCLCON1",               FreqSym => "F_CPU1"},
            },
            Xbar_Arbiter => "0,1,4,6,7,8",
        },

        MCU_RB_IFX_UC1_DEV3     => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_IFX_UC1_DEV3_ALL},
            Define     => "MCU_RB_IFX_UC1_DEV3",
            CoreInfo   => {
                # Core-0 always exists and is the boot core in the system. If there is more than one core
                # then Core-0 is the TC16E core with the smallest amount of memory (typically the
                # peripheral processor). Typically this core will be lockstepped.
                # Core 1. If there is a second lockstepped core this is core-1
                # Core 2. If there is a performance core this is core-2
                0 => {LockStepInfo => "&SCU.LCLCON0",               FreqSym => "F_CPU0"},
                1 => {LockStepInfo => "&SCU.LCLCON1",               FreqSym => "F_CPU1"},
                2 => {LockStepInfo => $IFX_CoreWithoutLockStep_s,   FreqSym => "F_CPU2"},
            },
            Xbar_Arbiter => "0,1,2,3,4,5,6,7,8,9",
        },

        MCU_RB_IFX_UC1_DEV3_B   => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_IFX_UC1_DEV3_ALL},
            Define     => "MCU_RB_IFX_UC1_DEV3_B",
            CoreInfo   => {
                # Core-0 always exists and is the boot core in the system. If there is more than one core
                # then Core-0 is the TC16E core with the smallest amount of memory (typically the
                # peripheral processor). Typically this core will be lockstepped.
                # Core 1. If there is a second lockstepped core this is core-1
                # Core 2. If there is a performance core this is core-2
                0 => {LockStepInfo => "&SCU.LCLCON0",               FreqSym => "F_CPU0"},
                1 => {LockStepInfo => "&SCU.LCLCON1",               FreqSym => "F_CPU1"},
                2 => {LockStepInfo => $IFX_CoreWithoutLockStep_s,   FreqSym => "F_CPU2"},
            },
            Xbar_Arbiter => "0,1,2,4,6,7,8",
        },

        MCU_RB_IFX_UC1_DEV3_C   => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_IFX_UC1_DEV3_ALL},
            Define     => "MCU_RB_IFX_UC1_DEV3_C",
            CoreInfo   => {
                # Core-0 always exists and is the boot core in the system. If there is more than one core
                # then Core-0 is the TC16E core with the smallest amount of memory (typically the
                # peripheral processor). Typically this core will be lockstepped.
                # Core 1. If there is a second lockstepped core this is core-1
                # Core 2. If there is a performance core this is core-2
                0 => {LockStepInfo => "&SCU.LCLCON0",               FreqSym => "F_CPU0"},
                1 => {LockStepInfo => "&SCU.LCLCON1",               FreqSym => "F_CPU1"},
                2 => {LockStepInfo => $IFX_CoreWithoutLockStep_s,   FreqSym => "F_CPU2"},
            },
            Xbar_Arbiter => "0,1,2,4,6,7,8",
        },

        MCU_RB_IFX_UC1_DEV3_D   => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_IFX_UC1_DEV3_ALL},
            Define     => "MCU_RB_IFX_UC1_DEV3_D",
            CoreInfo   => {
                # Core-0 always exists and is the boot core in the system. If there is more than one core
                # then Core-0 is the TC16E core with the smallest amount of memory (typically the
                # peripheral processor). Typically this core will be lockstepped.
                # Core 1. If there is a second lockstepped core this is core-1
                # Core 2. If there is a performance core this is core-2
                0 => {LockStepInfo => "&SCU.LCLCON0",               FreqSym => "F_CPU0"},
                1 => {LockStepInfo => "&SCU.LCLCON1",               FreqSym => "F_CPU1"},
                2 => {LockStepInfo => $IFX_CoreWithoutLockStep_s,   FreqSym => "F_CPU2"},
            },
            Xbar_Arbiter => "0,1,2,4,6,7,8",
        },

        MCU_RB_IFX_UC1_DEV4     => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_IFX_UC1_DEV4_ALL},
            Define     => "MCU_RB_IFX_UC1_DEV4",
            CoreInfo   => {
                # Core-0 always exists and is the boot core in the system. If there is more than one core
                # then Core-0 is the TC16E core with the smallest amount of memory (typically the
                # peripheral processor). Typically this core will be lockstepped.
                # Core 1. If there is a second lockstepped core this is core-1
                # Core 2. If there is a performance core this is core-2
                0 => {LockStepInfo => $IFX_CoreWithoutLockStep_s,   FreqSym => "F_CPU0"},
                1 => {LockStepInfo => "&SCU.LCLCON1",               FreqSym => "F_CPU1"},
                2 => {LockStepInfo => $IFX_CoreWithoutLockStep_s,   FreqSym => "F_CPU2"},
            },
            Xbar_Arbiter => "0,1,2,4,5,6,7,8,9,10",
        },

        MCU_RB_IFX_UC1_DEV4_B   => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_IFX_UC1_DEV4_ALL},
            Define     => "MCU_RB_IFX_UC1_DEV4_B",
            CoreInfo   => {
                # Core-0 always exists and is the boot core in the system. If there is more than one core
                # then Core-0 is the TC16E core with the smallest amount of memory (typically the
                # peripheral processor). Typically this core will be lockstepped.
                # Core 1. If there is a second lockstepped core this is core-1
                # Core 2. If there is a performance core this is core-2
                0 => {LockStepInfo => $IFX_CoreWithoutLockStep_s,   FreqSym => "F_CPU0"},
                1 => {LockStepInfo => "&SCU.LCLCON1",               FreqSym => "F_CPU1"},
                2 => {LockStepInfo => $IFX_CoreWithoutLockStep_s,   FreqSym => "F_CPU2"},
            },
            Xbar_Arbiter => "0,1,2,4,5,6,7,8,9,10",
        },

        ### JDP
        MCU_RB_JDP_UC1_DEV1     => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_JDP_UC1_DEV1_ALL},
            Define     => "MCU_RB_JDP_UC1_DEV1",
            CoreInfo   => {
                # Core:              p_cpuid[0:7] = 0x00
                0 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU1"},
            },
        },

        MCU_RB_JDP_UC1_DEV2     => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_JDP_UC1_DEV2_ALL},
            Define     => "MCU_RB_JDP_UC1_DEV2",
            CoreInfo   => {
                # Main_Core_0:       p_cpuid[0:7] = 0x00
                # Peripheral_Core_2: p_cpuid[0:7] = 0x02

                # S_CORE2 Core 2 status — This bits specifies the current status of checker core_0s which is controlled by ...
                0 => {LockStepInfo => "RBA_REG_MC_ME_CS_S_CORE2_POS",   FreqSym => "F_CPU1"},
                1 => {LockStepInfo => $JDP_InvalidCoreNumber_s},
                2 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU0"},
            },
        },

        MCU_RB_JDP_UC1_DEV2_C2  => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_JDP_UC1_DEV2_ALL},
            Define     => "MCU_RB_JDP_UC1_DEV2_C2",
            CoreInfo   => {
                # Main_Core_0:       p_cpuid[0:7] = 0x00
                # Peripheral_Core_2: p_cpuid[0:7] = 0x02

                # S_CORE2 Core 2 status — This bits specifies the current status of checker core_0s which is controlled by ...
                0 => {LockStepInfo => "RBA_REG_MC_ME_CS_S_CORE2_POS",   FreqSym => "F_CPU1"},
                1 => {LockStepInfo => $JDP_InvalidCoreNumber_s},
                2 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU0"},
            },
        },

        MCU_RB_JDP_UC1_DEV3     => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_JDP_UC1_DEV3_ALL},
            Define     => "MCU_RB_JDP_UC1_DEV3",
            CoreInfo   => {
                # Main_Core_0:       p_cpuid[0:7] = 0x00
                # Main_core_1:       p_cpuid[0:7] = 0x01
                # Peripheral_Core_2: p_cpuid[0:7] = 0x02

                # S_CORE2 Core 2 status — This bits specifies the current status of checker core_0s which is controlled by ...
                0 => {LockStepInfo => "RBA_REG_MC_ME_CS_S_CORE2_POS",   FreqSym => "F_CPU1"},
                1 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU2"},
                2 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU0"},
            },
        },

        MCU_RB_JDP_UC1_DEV3_C2  => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_JDP_UC1_DEV3_ALL},
            Define     => "MCU_RB_JDP_UC1_DEV3_C2",
            CoreInfo   => {
                # Main_Core_0:       p_cpuid[0:7] = 0x00
                # Main_core_1:       p_cpuid[0:7] = 0x01
                # Peripheral_Core_2: p_cpuid[0:7] = 0x02

                # S_CORE2 Core 2 status — This bits specifies the current status of checker core_0s which is controlled by ...
                0 => {LockStepInfo => "RBA_REG_MC_ME_CS_S_CORE2_POS",   FreqSym => "F_CPU1"},
                1 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU2"},
                2 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU0"},
            },
        },

        MCU_RB_JDP_UC1_DEV4     => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_JDP_UC1_DEV4_ALL},
            Define     => "MCU_RB_JDP_UC1_DEV4",
            CoreInfo   => {
                # Main_Core_0:       p_cpuid[0:7] = 0x00
                # Main_core_1:       p_cpuid[0:7] = 0x01
                # Peripheral_Core_2: p_cpuid[0:7] = 0x02

                # S_CORE2 Core 2 status — This bits specifies the current status of checker core_0s which is controlled by ...
                0 => {LockStepInfo => "RBA_REG_MC_ME_CS_S_CORE2_POS",   FreqSym => "F_CPU1"},
                1 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU2"},
                2 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU0"},
            },
        },

        MCU_RB_JDP_UC1_DEV4_C2   => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_JDP_UC1_DEV4_ALL},
            Define     => "MCU_RB_JDP_UC1_DEV4_C2",
            CoreInfo   => {
                # Main_Core_0:       p_cpuid[0:7] = 0x00
                # Main_core_1:       p_cpuid[0:7] = 0x01
                # Peripheral_Core_2: p_cpuid[0:7] = 0x02

                # S_CORE2 Core 2 status — This bits specifies the current status of checker core_0s which is controlled by ...
                0 => {LockStepInfo => "RBA_REG_MC_ME_CS_S_CORE2_POS",   FreqSym => "F_CPU1"},
                1 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU2"},
                2 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU0"},
            },
        },

        ### ST
        MCU_RB_ST_UC1_DEV3PLUS_C1  => {
            Id         => $MachTypeNr_s++,
            MachineDev => $MachineDev_h{MCU_RB_ST_UC1_DEV3PLUS_ALL},
            Define     => "MCU_RB_ST_UC1_DEV3PLUS_C1",
            CoreInfo   => {
                # Main_Core_0:       p_cpuid[0:7] = 0x00
                # Main_core_1:       p_cpuid[0:7] = 0x01
                # Peripheral_Core_2: p_cpuid[0:7] = 0x02

                # S_CORE2 Core 2 status — This bits specifies the current status of checker core_0s which is controlled by ...
                0 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU1"},
                1 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU2"},
                2 => {LockStepInfo => $JDP_CoreWithoutLockStep_s,       FreqSym => "F_CPU0"},
            },
        },


    );

    my %MachineSubType_h = (
        ### IFX
        MCU_RB_IFX_UC1_DEV2_B_LQFP_144 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV2_B_LQFP_144",
            Desc        => "Infineon TriCore 1.6 Device 2 B-Step LQFP 144 Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV2_B},
        },

        MCU_RB_IFX_UC1_DEV2_B_LQFP_176 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV2_B_LQFP_176",
            Desc        => "Infineon TriCore 1.6 Device 2 B-Step LQFP 176 Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV2_B},
        },

        MCU_RB_IFX_UC1_DEV3_B_LQFP_176 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV3_B_LQFP_176",
            Desc        => "Infineon TriCore 1.6 Device 3 B-Step LQFP 176 Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV3_B},
        },

        MCU_RB_IFX_UC1_DEV3_B_BGA_292 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV3_B_BGA_292",
            Desc        => "Infineon TriCore 1.6 Device 3 B-Step BGA 292 Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV3_B},
        },

        MCU_RB_IFX_UC1_DEV3_C_LQFP_176 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV3_C_LQFP_176",
            Desc        => "Infineon TriCore 1.6 Device 3 C-Step LQFP 176 Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV3_C},
        },

        MCU_RB_IFX_UC1_DEV3_C_BGA_292 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV3_C_BGA_292",
            Desc        => "Infineon TriCore 1.6 Device 3 C-Step BGA 292 Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV3_C},
        },

        MCU_RB_IFX_UC1_DEV3_D_LQFP_176 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV3_D_LQFP_176",
            Desc        => "Infineon TriCore 1.6 Device 3 D-Step LQFP 176 Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV3_D},
        },

        MCU_RB_IFX_UC1_DEV3_D_BGA_292 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV3_D_BGA_292",
            Desc        => "Infineon TriCore 1.6 Device 3 D-Step BGA 292 Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV3_D},
        },

        MCU_RB_IFX_UC1_DEV3_LQFP => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV3_LQFP",
            Desc        => "Infineon TriCore 1.6 Device 3 LQFP Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV3},
        },

        MCU_RB_IFX_UC1_DEV3_BGA_292 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV3_BGA_292",
            Desc        => "Infineon TriCore 1.6 Device 3 BGA 292 Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV3},
        },

        MCU_RB_IFX_UC1_DEV4_BGA_416 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV4_BGA_416",
            Desc        => "Infineon TriCore 1.6 Device 4 BGA 416 Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV4},
        },

        MCU_RB_IFX_UC1_DEV4_B_BGA_416 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV4_B_BGA_416",
            Desc        => "Infineon TriCore 1.6 Device 4 B-Step BGA 416 Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV4_B},
        },

        MCU_RB_IFX_UC1_DEV4_B_BGA_516 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_IFX_UC1_DEV4_B_BGA_516",
            Desc        => "Infineon TriCore 1.6 Device 4 B-Step BGA 516 Package",
            MachineType => $MachineType_h{MCU_RB_IFX_UC1_DEV4_B},
        },

        ### JDP
        MCU_RB_JDP_UC1_DEV1_LQFP_80 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_JDP_UC1_DEV1_LQFP_80",
            Desc        => "JDP PowerPC Device 1 LQFP 80 Package",
            MachineType => $MachineType_h{MCU_RB_JDP_UC1_DEV1},
        },

        MCU_RB_JDP_UC1_DEV1_LQFP_100 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_JDP_UC1_DEV1_LQFP_100",
            Desc        => "JDP PowerPC Device 1 LQFP 100 Package",
            MachineType => $MachineType_h{MCU_RB_JDP_UC1_DEV1},
        },

        MCU_RB_JDP_UC1_DEV2_LQFP_144 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_JDP_UC1_DEV2_LQFP_144",
            Desc        => "JDP PowerPC Device 2 LQFP 144 Package",
            MachineType => $MachineType_h{MCU_RB_JDP_UC1_DEV2},
        },

        MCU_RB_JDP_UC1_DEV2_C2_LQFP_144 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_JDP_UC1_DEV2_C2_LQFP_144",
            Desc        => "JDP PowerPC Device 2 Cut 2 LQFP 144 Package",
            MachineType => $MachineType_h{MCU_RB_JDP_UC1_DEV2_C2},
        },

        MCU_RB_JDP_UC1_DEV2_C2_LQFP_176 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_JDP_UC1_DEV2_C2_LQFP_176",
            Desc        => "JDP PowerPC Device 2 Cut 2 LQFP 176 Package",
            MachineType => $MachineType_h{MCU_RB_JDP_UC1_DEV2_C2},
        },

        MCU_RB_JDP_UC1_DEV3_LQFP => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_JDP_UC1_DEV3_LQFP",
            Desc        => "JDP PowerPC Device 3 LQFP Package",
            MachineType => $MachineType_h{MCU_RB_JDP_UC1_DEV3},
        },

        MCU_RB_JDP_UC1_DEV3_C2_LQFP_176 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_JDP_UC1_DEV3_C2_LQFP_176",
            Desc        => "JDP PowerPC Device 3 Cut 2 LQFP 176 Package",
            MachineType => $MachineType_h{MCU_RB_JDP_UC1_DEV3_C2},
        },

        MCU_RB_JDP_UC1_DEV3_C2_BGA_292 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_JDP_UC1_DEV3_C2_BGA_292",
            Desc        => "JDP PowerPC Device 3 Cut 2 BGA 292 Package",
            MachineType => $MachineType_h{MCU_RB_JDP_UC1_DEV3_C2},
        },

        MCU_RB_JDP_UC1_DEV4_BGA_416 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_JDP_UC1_DEV4_BGA_416",
            Desc        => "JDP PowerPC Device 4 BGA 416 Package",
            MachineType => $MachineType_h{MCU_RB_JDP_UC1_DEV4},
        },

        MCU_RB_JDP_UC1_DEV4_C2_BGA_416 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_JDP_UC1_DEV4_C2_BGA_416",
            Desc        => "JDP PowerPC Device 4 Cut 2 BGA 416 Package",
            MachineType => $MachineType_h{MCU_RB_JDP_UC1_DEV4_C2},
        },

        MCU_RB_JDP_UC1_DEV4_C2_BGA_516 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_JDP_UC1_DEV4_C2_BGA_516",
            Desc        => "JDP PowerPC Device 4 Cut 2 BGA 516 Package",
            MachineType => $MachineType_h{MCU_RB_JDP_UC1_DEV4_C2},
        },

        ### ST
        MCU_RB_ST_UC1_DEV3PLUS_C1_LQFP_176 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_ST_UC1_DEV3PLUS_C1_LQFP_176",
            Desc        => "ST PowerPC Device 3+ Cut 1 LQFP 176 Package",
            MachineType => $MachineType_h{MCU_RB_ST_UC1_DEV3PLUS_C1},
        },

        MCU_RB_ST_UC1_DEV3PLUS_C1_BGA_292 => {
            Id          => $MachSubTypeNr_s++,
            Define      => "MCU_RB_ST_UC1_DEV3PLUS_C1_BGA_292",
            Desc        => "ST PowerPC Device 3+ Cut 1 BGA 292 Package",
            MachineType => $MachineType_h{MCU_RB_ST_UC1_DEV3PLUS_C1},
        },

    );

    # check if we have an "overflow" of the machine types defines (one define is in the reange of the next define)
    if (   ($MachFamNr_s     >= MachTypeStrtNr_s)
        || ($MachTypeNr_s    >= MachSubTypeStrtNr_s)
        || ($MachSubTypeNr_s >= MachDevStrtNr_s)
    )
    {
        conf_process::Exit(
            "# Error in Machine type numbering scheme !\n"
        );
    }

    # We need to do it in this way to print the whole hash without the references to the other hashes
    #$Data::Dumper::Deepcopy = 1;
    #print Dumper(\%MachineSubType_h);
    #$Data::Dumper::Deepcopy = 0;

    return \%MachineSubType_h;
}

sub WriteExportXML
{
    my $dirDestination_s    = $_[0];
    my $MachineFam_s        = $_[1];
    my $MachineDev_s        = $_[2];
    my $MachineType_s       = $_[3];
    my $MachineSubType_s    = $_[4];

    my %CpuInfo_h           = %{GetCpuInfo()};
    my $nameGenFile_s       = 'Mcu_Export.xml';

    # ToDo mcu_export.dtd anlegen
    # ToDo medc17_auto_export.dtd anpassen

    my $Mcu_ConfExpFile_s = <<EOT;
<?xml version="1.0" encoding="ISO-8859-1" standalone="no"?>
<!DOCTYPE CONF PUBLIC "-//Robert Bosch GmbH//DTD CONF V 1.0//EN" "medc17_auto_export.dtd">
<CONF>
  <CFGEXP>
    <CFGEXP_MACHINE_FAM>$MachineFam_s</CFGEXP_MACHINE_FAM>
    <CFGEXP_MACHINE_DEV>$MachineDev_s</CFGEXP_MACHINE_DEV>
    <CFGEXP_MACHINE_TYPE>$MachineType_s</CFGEXP_MACHINE_TYPE>
    <CFGEXP_MACHINE_SUBTYPE>$MachineSubType_s</CFGEXP_MACHINE_SUBTYPE>
    <CFGEXP_MACHINE_BYTEORDER>$CpuInfo_h{$MachineSubType_s}{MachineType}{MachineDev}{MachineFam}{ByteOrder}</CFGEXP_MACHINE_BYTEORDER>
    <CFGEXP_ECU_TYPE>SINGLE</CFGEXP_ECU_TYPE> <!-- Always SINGLE since Master Slave is not supported  -->
  </CFGEXP>
</CONF>
EOT

    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $Mcu_ConfExpFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#----------------------------------------------------------------------------------------------------------------------
{
    1;
}

#<RBHead>
#***********************************************************************************************************************
# $History$
#***********************************************************************************************************************
#</RBHead>
