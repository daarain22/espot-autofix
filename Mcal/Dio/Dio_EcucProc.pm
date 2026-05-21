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

package Dio_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;
use File::Basename;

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
    my $path_reports_s  = $_[1][6];
    my $path_scripts_s  = $_[2];

    conf_process::Log("Start " . WhoAmI() . " script");

    # Get the ECUC values for modules
    my $DioEcuc_ph = conf_process::Pop("Dio");

    # Load the MSCR Lookup perl module for JDP variant (IFX does not need this)
    RequireMSCRLookupModule($path_scripts_s);

    # Debug output of DIO HASH
    # print Dumper( \$ecuc_ph );

    # Check if there is Dio configuration available
    if(defined $DioEcuc_ph)
    {
        my $ecucGeneral_ph;
        my $ecucConfig_ph;
        my @InfoMsg_a;
        my @ErrorMsg_a;
        my $ConfigData_ph;

        # Get the ECUC values for this module
        $ecucGeneral_ph = GetGeneral($DioEcuc_ph, \@ErrorMsg_a);
        $ecucConfig_ph  = GetConfig($DioEcuc_ph, 'NoIdChk', \@InfoMsg_a, \@ErrorMsg_a);

        # Check if errors occured -> Generate report file and exit
        if(scalar(@ErrorMsg_a) > 0)
        {
            GenerateReport($ecucConfig_ph, \@InfoMsg_a, \@ErrorMsg_a, $path_reports_s);
            ReportErrorAndExit(\@ErrorMsg_a);
        }

        #print Dumper($ecucConfig_ph);

        $ConfigData_ph = GenerateConfigData($ecucConfig_ph);

        # Invoke the actual generator methods
        GenerateCfgH($path_scripts_s, $path_headers_s, $ecucGeneral_ph, $ConfigData_ph);
        GenerateCfgC($path_scripts_s, $path_csources_s, $ConfigData_ph);

        GenerateReport($ecucConfig_ph, \@InfoMsg_a, \@ErrorMsg_a, $path_reports_s);

        conf_process::Log("File generation finished.");
    }
    else
    {
        my %ConfigData_h;

        conf_process::Log("No Dio configuration present exiting.");

        # Create empty source and header files
        GenerateCfgH($path_scripts_s, $path_headers_s, undef, \%ConfigData_h);
        GenerateCfgC($path_scripts_s, $path_csources_s, \%ConfigData_h);

        # Generate empty report file
        GenerateReport(undef, \[], \[], $path_reports_s);
    }
}

#----------------------------------------------------------------------------------------------------------------------
# Prepare: Called by the configuration framework to add all PortId's and ChannelId's
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Prepare
{
    my $path_scripts_s  = $_[2];
    my $path_reports_s  = $_[1][6];

    # Get the ECUC values for this module
    my $DioEcuc_ph = conf_process::Pop("Dio");

    # Debug output of DIO HASH
    # print Dumper( \$ecuc_ph );

    # Check if there is Dio configuration available
    if(defined $DioEcuc_ph)
    {
        my $ecucConfig_ph;
        my @InfoMsg_a;
        my @ErrorMsg_a;

        # Load the MSCR Lookup perl module for JDP variant (IFX does not need this)
        RequireMSCRLookupModule($path_scripts_s);

        # Get the ECUC values for this module
        $ecucConfig_ph = GetConfig($DioEcuc_ph, 'IdChk', \@InfoMsg_a, \@ErrorMsg_a);

        # Check if errors occured -> Generate report file and exit
        if(scalar(@ErrorMsg_a) > 0)
        {
            GenerateReport($ecucConfig_ph, \@InfoMsg_a, \@ErrorMsg_a, $path_reports_s);
            ReportErrorAndExit(\@ErrorMsg_a);
        }

        GenerateIds($ecucConfig_ph);
    }
}

#######################################################################################################################
##################################################  Generate methods ##################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# GenerateConfigData: Generates the C-Code parts which are needed for writing the *.c and *.h files
#
# Parameters:
# $_[0]: Pointer to checked and prepared config hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateConfigData
{
    my $ecucConfig_ph               = $_[0];
    my $McuMachineFam_s             = GetMcuMachineInfo("MachineFam");
    my $McuMachineDev_s             = GetMcuMachineInfo("MachineDev");
    my $McuMachineType_s            = GetMcuMachineInfo("MachineType");
    my $PortNameIdx_s               = 0;
    my $PinPosIdx_s                 = 0;
    my $NumberOfSignals_s;
    my $PortNameArrSize_s;
    my $PinPosArrSize_s;
    my %PortInfo_h;
    my %PortName_h;
    my %PinPos_h;
    my %result_h;
    my @PostBuildConfigNames_a;


    # Init with empty sting
    $result_h{NumOfChannelIds}      = '';
    $result_h{NumOfPortNameIds}     = '';
    $result_h{DioChannelIds}        = '';
    $result_h{DioRbPortNameIds}     = '';
    $result_h{PbReDefs}             = '';
    $result_h{PbContainerExtDec}    = '';
    $result_h{DioInitPbDetermine}   = '';

    $result_h{ChannelArray}         = '';
    $result_h{PortNameArray}        = '';
    $result_h{PostBuildArray}       = '';
    $result_h{PortAdrLookup}        = '';
    $result_h{PinPosArray}          = '';
    $result_h{DioPinPosIds}         = '';
    $result_h{NumOfPinPosIds}       = '';

    # Get list of all available Postbuild configs
    # -> this list is returned in a sorted manner, no additional sort needed
    @PostBuildConfigNames_a = @{GetPbCfgNames($ecucConfig_ph)};

    # Create DioConf_DioChannel #defines and collect all DioRbPortName configurations
    # Loop over all configured Dio_Channels
    foreach my $ecucConfiguredSignal_s (sort(keys(%{$ecucConfig_ph->{'Dio_Channels'}})))
    {
        # Create Dio_Channels symbolic names #defines. DioChannelId is read from array index 0, because it is the same for all indices
        $result_h{DioChannelIds} .= CreateDefine("DioConf_DioChannel_" . $ecucConfiguredSignal_s, @{$ecucConfig_ph->{'Dio_Channels'}{$ecucConfiguredSignal_s}}[0]->{'DioChannelId'});

        # Collect all Postbuild configurations of all DioChannels which have a DioRbPortName configuration
        foreach my $DioChannelPbCfg_ph (@{$ecucConfig_ph->{'Dio_Channels'}{$ecucConfiguredSignal_s}})
        {
            # check if DioRbPortName is configured
            if(defined $DioChannelPbCfg_ph->{DioRbPortName})
            {
                # build lookup hash for PortName
                $PortName_h{$DioChannelPbCfg_ph->{DioRbPortName}}{$DioChannelPbCfg_ph->{PostBuildCfg}}{DioRbHwPort} = $DioChannelPbCfg_ph->{DioRbHwPort};

                # build lookup hash for PinPos
                $PinPos_h{$ecucConfiguredSignal_s}{$DioChannelPbCfg_ph->{PostBuildCfg}}{DioRbHwPin} = $DioChannelPbCfg_ph->{DioRbHwPin};
            }
        }
    }

    # Generate sorted list of all DioConf_DioRbPortName_ #defines
    foreach my $PortName_s (sort(keys(%PortName_h)))
    {
        $result_h{DioRbPortNameIds} .= CreateDefine("DioConf_DioRbPortName_" . $PortName_s, $PortNameIdx_s++);
    }

    # Generate sorted list of all DioConf_DioRbPinPos_ #defines
    foreach my $ChannelSortName_s (sort(keys(%PinPos_h)))
    {
        $result_h{DioPinPosIds} .= CreateDefine("DioConf_DioRbPinPos_" . $ChannelSortName_s, $PinPosIdx_s++);
    }

    # Calculate postbuild array size for ChannelId, PortNameId and PinPosId
    $NumberOfSignals_s = scalar(keys(%{$ecucConfig_ph->{'Dio_Channels'}}));
    $PortNameArrSize_s = scalar(keys(%PortName_h));
    $PinPosArrSize_s   = scalar(keys(%PinPos_h));

    # Create #define which holds the number of all configured DioChannels (maximum over all Postbuild configurations)
    $result_h{NumOfChannelIds} .= CreateDefine("DIO_NUMBER_OF_SIGNALS", $NumberOfSignals_s);

    # Create #define which holds the number of all configured DioChannels with DioRbPortName configured (maximum over all Postbuild configurations)
    $result_h{NumOfPortNameIds} .= CreateDefine("DIO_NUMBER_OF_PORTNAMES", scalar(keys(%PortName_h)));

    # Create #define which holds the number of all configured DioChannels with DioRbPortName configured (maximum over all Postbuild configurations)
    $result_h{NumOfPinPosIds} .= CreateDefine("DIO_NUMBER_OF_PINPOS", scalar(keys(%PinPos_h)));

    # For IFX a Port baseaddress lookup table is used which is generated here
    if ($McuMachineFam_s eq 'MCU_RB_IFX_UC1')
    {
        my $index_s = 0;

        # Create PortInfo hash with all configured Ports over all available postbuild configs
        # Loop over all configured Dio_Ports
        foreach my $ecucConfiguredPorts_s (sort(keys(%{$ecucConfig_ph->{'Dio_Ports'}})))
        {
            # Loop over all PostBuild configurations for current Dio_Port
            foreach my $PortConfig_ph (@{$ecucConfig_ph->{'Dio_Ports'}{$ecucConfiguredPorts_s}})
            {
                # Mark port as used
                $PortInfo_h{$PortConfig_ph->{'DioRbHwPort'}} = 1;
            }
        }

        # Add misra comment
        $result_h{PortAdrLookup} .= "/* MISRA RULE 11.4 VIOLATION: Cast is needed her because we need an array of all port base addresses but each port has its own type (rba_Reg_Pxx_tst) */\n";

        # Create Dio_PortInfo C array for Port base address lookup
        $result_h{PortAdrLookup} .= "uint32* const Dio_PortInfo_acpu32[" . scalar(keys(%PortInfo_h)) . "] = {\n";

        # Loop over all found ports and sort them numerical
        foreach my $Port_s (sort({$a <=> $b} keys(%PortInfo_h)))
        {
            $result_h{PortAdrLookup} .= sprintf ("    (uint32*) &P%02s, /* Index %02s */\n", $Port_s, $index_s);
            # Assign the index for the specific port for later usage
            $PortInfo_h{$Port_s} = $index_s;
            $index_s++;
        }

        $result_h{PortAdrLookup} .= "};\n";
    }

    # Only generate the following postbuild structure if at least one DioRbPortName configuration exists
    if($PortNameArrSize_s > 0)
    {
        # Generate PinPosId postbuild array
        # Generate PortNameId postbuild array
        # Loop over all available Postbuild configs
        foreach my $PostBuildConfigName_s (@PostBuildConfigNames_a)
        {
            $result_h{PortNameArray} .= "static const uint8 ${PostBuildConfigName_s}_PortNameId_acu8[$PortNameArrSize_s] = {\n";
            $result_h{PinPosArray}   .= "static const uint8 ${PostBuildConfigName_s}_PinPosId_acu8[$PinPosArrSize_s] = {\n";

            # Loop over all configurations which have a configured DioRbPortName tag
            foreach my $PortName_s (sort(keys(%PortName_h)))
            {
                if(defined $PortName_h{$PortName_s}{$PostBuildConfigName_s})
                {
                    if($McuMachineFam_s eq 'MCU_RB_IFX_UC1')
                    {
                        $result_h{PortNameArray} .= sprintf("    %4s, /* %-30s Port: %02s */\n",
                            $PortInfo_h{$PortName_h{$PortName_s}{$PostBuildConfigName_s}{DioRbHwPort}},
                            $PortName_s,
                            $PortName_h{$PortName_s}{$PostBuildConfigName_s}{DioRbHwPort}
                        );
                    }
                    elsif($McuMachineFam_s eq 'MCU_RB_JDP_UC1')
                    {
                        # Error Message is not evaluated here since it was previously evaluated in the Prepare Step
                        my ($MSCR_RegIdx_s, $ErrorMsg_s) = Dio_MSCRRegIdxDb_General::GetMSCR_RegIdx($PortName_h{$PortName_s}{$PostBuildConfigName_s}{DioRbHwPort} , 0);

                        # $MSCR_RegIdx_s now contains Port*16+Pin since the funtion is normally used for SIUL_GPDI and SIUL_GPDO registers
                        # the convertion formula is PGPDx[x][y] = GPDx[(x*16)+y], so the correction is done below
                        # the deviation for JDP DEV4 will be ignored here see
                        # \\bosch.com\dfsrb\DfsDE\DIV\CDG\Prj\CUBAS\40_IoStack\10_Mcal\10_IFX_JDP\12_Dio\01_WorkingProducts\03_DevelopmentPapers\AW  JDP Dev4 MSCR numbering scheme deviations.msg
                        $MSCR_RegIdx_s = $MSCR_RegIdx_s / 16;

                        $result_h{PortNameArray} .= sprintf("    %4s, /* %-30s Port: %s */\n",
                            $MSCR_RegIdx_s,
                            $PortName_s,
                            $PortName_h{$PortName_s}{$PostBuildConfigName_s}{DioRbHwPort}
                        );
                    }
                }
                else
                {
                    $result_h{PortNameArray} .= "    0xFF, /* Not configured in this postbuild configuration  */ \n";
                }
            }

            $result_h{PortNameArray} .= "};\n\n";

            foreach my $ChannelShortName_s (sort(keys(%PinPos_h)))
            {
                if(defined $PinPos_h{$ChannelShortName_s}{$PostBuildConfigName_s})
                {
                    $result_h{PinPosArray} .= sprintf("    %4s, /* %-30s Pin: %02s */\n",
                        $PinPos_h{$ChannelShortName_s}{$PostBuildConfigName_s}{DioRbHwPin},
                        $ChannelShortName_s,
                        $PinPos_h{$ChannelShortName_s}{$PostBuildConfigName_s}{DioRbHwPin}
                    );
                }
                else
                {
                     $result_h{PinPosArray} .= "    0xFF, /* Not configured in this postbuild configuration  */ \n"
                }
            }

            $result_h{PinPosArray} .= "};\n\n";
        }
    }

    # Generate PostBuild array for DioChannels
    # Loop over all available Postbuild configs
    foreach my $PostBuildConfigName_s (@PostBuildConfigNames_a)
    {
        $result_h{ChannelArray} .= "static const Dio_SignalConfig_tst ${PostBuildConfigName_s}_ChannelId_acst[$NumberOfSignals_s] = {\n";

        # Loop over all configured signals
        foreach my $DioSignal_s (sort(keys(%{$ecucConfig_ph->{'Dio_Channels'}})))
        {
            my $ConfigForThisPBConfigPresent_s = 0;

            # Loop over all available PostBuild configs for current Signal
            foreach my $PBConfigForDioSignal_ph (@{$ecucConfig_ph->{'Dio_Channels'}{$DioSignal_s}})
            {
                # Check if the found configuration belongs to the current PostBuild variant
                if($PBConfigForDioSignal_ph->{'PostBuildCfg'} eq $PostBuildConfigName_s)
                {
                    if ($McuMachineFam_s eq 'MCU_RB_IFX_UC1')
                    {
                        $result_h{ChannelArray} .= sprintf("    {%4s, %4s}, /* %-30s Port: %02s Pin: %02s */\n",
                            $PortInfo_h{$PBConfigForDioSignal_ph->{'DioRbHwPort'}},
                            $PBConfigForDioSignal_ph->{'DioRbHwPin'},
                            $DioSignal_s,
                            $PBConfigForDioSignal_ph->{'DioRbHwPort'},
                            $PBConfigForDioSignal_ph->{'DioRbHwPin'}
                        );
                    }
                    elsif ($McuMachineFam_s eq 'MCU_RB_JDP_UC1')
                    {
                        my $MSCR_RegIdx_s;
                        my $ErrorMsg_s;
                        my $port_s                         = $PBConfigForDioSignal_ph->{'DioRbHwPort'};
                        my $pin_s                          = $PBConfigForDioSignal_ph->{'DioRbHwPin'};

                        if($McuMachineDev_s eq "MCU_RB_JDP_UC1_DEV4_ALL")
                        {
                            # Error Message is not evaluated here since it was previously evaluated in the Prepare Step
                            ($MSCR_RegIdx_s, $ErrorMsg_s)   = Dio_MSCRRegIdxDb_DEV4::GetMSCR_RegIdx($port_s, $pin_s);
                        }
                        else
                        {
                            # Error Message is not evaluated here since it was previously evaluated in the Prepare Step
                            ($MSCR_RegIdx_s, $ErrorMsg_s)   = Dio_MSCRRegIdxDb_General::GetMSCR_RegIdx($port_s, $pin_s);
                        }

                        $result_h{ChannelArray} .= sprintf("    {%6s}, /* %-30s Port: %s Pin: %02s */\n",
                            $MSCR_RegIdx_s,
                            $DioSignal_s,
                            $PBConfigForDioSignal_ph->{'DioRbHwPort'},
                            $PBConfigForDioSignal_ph->{'DioRbHwPin'}
                        );
                    }

                    $ConfigForThisPBConfigPresent_s = 1;

                    # Since it is not possible that a DioChannel is configured twice in one Postbuild configuration, the search can be aborted here
                    last;
                }
            }

            # If no configuration is found for the current DioChannel in the current Postbuild variant write invalid marker
            if ($ConfigForThisPBConfigPresent_s == 0)
            {
                if ($McuMachineFam_s eq 'MCU_RB_IFX_UC1')
                {
                    $result_h{ChannelArray} .= "    {0xFF, 0xFF}, /* Not configured in this postbuild configuration  */ \n";
                }
                elsif ($McuMachineFam_s eq 'MCU_RB_JDP_UC1')
                {
                    $result_h{ChannelArray} .= "    {0xFFFF}, /* Not configured in this postbuild configuration */ \n";
                }
            }
        }
        $result_h{ChannelArray} .= "};\n\n";
    }

    # Create redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1
    if (scalar(@PostBuildConfigNames_a) > 1)
    {
        $result_h{PbReDefs} = join("", map(CreateDefine("Dio_Config" . ExtractPostBuildName($_), $_),
                                           @PostBuildConfigNames_a));
    }
    else
    {
        # Special treatment in case only one PB variant is present
        $result_h{PbReDefs} = CreateDefine("Dio_Config", $PostBuildConfigNames_a[0]);
    }

    # Generate extern declaration for PostBuild arrays
    # Generate constant PostBuild init structure for init pointer passed to Dio_Init()
    foreach my $PostBuildConfigName_s (@PostBuildConfigNames_a)
    {
        $result_h{PbContainerExtDec} .= "extern const Dio_ConfigType ${PostBuildConfigName_s};\n";

        $result_h{PostBuildArray} .= "const Dio_ConfigType $PostBuildConfigName_s = {\n";
        $result_h{PostBuildArray} .= "    ${PostBuildConfigName_s}_ChannelId_acst,\n";

        if (scalar(keys(%PortName_h)) > 0)
        {
            $result_h{PostBuildArray} .= "    ${PostBuildConfigName_s}_PortNameId_acu8,\n"
        }
        else
        {
            $result_h{PostBuildArray} .= "    NULL_PTR,\n"
        }

        if (scalar(keys(%PinPos_h)) > 0)
        {
            $result_h{PostBuildArray} .= "    ${PostBuildConfigName_s}_PinPosId_acu8,\n";
        }
        else
        {
            $result_h{PostBuildArray} .= "    NULL_PTR,\n";
        }

        $result_h{PostBuildArray} .= "};\n\n"
    }

    # Create extern declaration for Dio_PortInfo_acpu32
    if ($McuMachineFam_s eq 'MCU_RB_IFX_UC1')
    {
         $result_h{PbContainerExtDec} .= "extern uint32* const        Dio_PortInfo_acpu32[". scalar(keys(%PortInfo_h)) . "];\n";
    }

    # Create Dio_Rb_InitPbDetermine
    # This function like macro is used by ECUM to detect the PostBuild configuration
    # The ECUM takes care that the required port pins are configured in each postbuild configuration
    # because of this for the init function it is not important which configuration is choosen
    $result_h{DioInitPbDetermine} = CreateDefine("Dio_Rb_InitPbDetermine()", "Dio_Init(&" . $PostBuildConfigNames_a[0] . ")");

    return(\%result_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateIds: Generates all PortId's and ChannelId's
#
# Parameters:
# $_[0]: Reference to already prepared (by GetConfig) configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateIds
{
    my $ecucConfig_ph   = $_[0];

    my $PortId_s        = 0;
    my $PinId_s         = 0;

    my @PushData_a;

    # Loop over all configured Dio_Channels
    foreach my $ecucConfiguredSignals_s (sort(keys(%{$ecucConfig_ph->{'Dio_Channels'}})))
    {
        # Loop over all PostBuild configurations for current Dio_Channel
        foreach my $DataSetConfig_h (@{$ecucConfig_ph->{'Dio_Channels'}{$ecucConfiguredSignals_s}})
        {
            push(@PushData_a,
                {
                    'Dio__KEY'  => {'content' => 'Dio'},
                    'DioConfig' => {
                        'DioConfig__KEY' => {'content' => $DataSetConfig_h->{'PostBuildCfg'}},
                        'DioPort'        => {
                            'DioPort__KEY' => {'content' => $DataSetConfig_h->{'DioPortShortName'}},
                            'DioChannel'   => {
                                'DioChannel__KEY'   => {'content' => $ecucConfiguredSignals_s},
                                'DioChannelId'      => {'content' => $PinId_s},
                            },
                        },
                    },
                },
            );
        }
        $PinId_s++;
    }

    # Loop over all configured Dio_Ports
    foreach my $ecucConfiguredSignals_s (sort(keys(%{$ecucConfig_ph->{'Dio_Ports'}})))
    {
        # Loop over all PostBuild configurations for current Dio_Port
        foreach my $DataSetConfig_h (@{$ecucConfig_ph->{'Dio_Ports'}{$ecucConfiguredSignals_s}})
        {
            push(@PushData_a,
                {
                    'Dio__KEY'  => {'content' => 'Dio'},
                    'DioConfig' => {
                        'DioConfig__KEY' => {'content' => $DataSetConfig_h->{'PostBuildCfg'}},
                        'DioPort'        => {
                            'DioPort__KEY' => {'content' => $ecucConfiguredSignals_s},
                            'DioPortId'    => {'content' => $PortId_s},
                        },
                    },
                },
            );
        }
        $PortId_s++;
    }

    # Do the single push with all the channel and port ID's
    conf_process::Push(
        "Dio",
        ["Dio"],
        \@PushData_a,
        '/AUTOSAR_Dio/EcucModuleDefs',
    );
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated c-file [IN]
# $_[2]: Destination directory for the generated h-file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
    my $dirSource_s                         = $_[0];
    my $dirCFiles_s                         = $_[1];
    my $InputData_ph                        = $_[2];

    my $nameTemplateFile_s                  = 'Dio_PBcfg.ct';
    my $nameGenFile_s                       = 'Dio_PBcfg.c';
    my $contentsGenFile_s                   = '';

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    $contentsGenFile_s = conf_process::GetFileContent('Dio', $dirSource_s . $nameTemplateFile_s);

    # Handel empty Dio config -> set default values
    $InputData_ph->{ChannelArray}    = '' if(!defined $InputData_ph->{ChannelArray});
    $InputData_ph->{PinPosArray}     = '' if(!defined $InputData_ph->{PinPosArray});
    $InputData_ph->{PortNameArray}   = '' if(!defined $InputData_ph->{PortNameArray});
    $InputData_ph->{PostBuildArray}  = '' if(!defined $InputData_ph->{PostBuildArray});
    $InputData_ph->{PortAdrLookup}   = '' if(!defined $InputData_ph->{PortAdrLookup});

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/DIO_CHANNEL_ARRAY\/>/$InputData_ph->{ChannelArray}/;
    $contentsGenFile_s =~ s/<\/DIO_PINPOS_ARRAY\/>/$InputData_ph->{PinPosArray}/;
    $contentsGenFile_s =~ s/<\/DIO_PORTNAME_ARRAY\/>/$InputData_ph->{PortNameArray}/;
    $contentsGenFile_s =~ s/<\/DIO_POSTBUILD_ARRAY\/>/$InputData_ph->{PostBuildArray}/;
    $contentsGenFile_s =~ s/<\/DIO_PORTADR_LOOKUP\/>/$InputData_ph->{PortAdrLookup}/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirCFiles_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    # Store supplied information
    my $dirSource_s                     = $_[0];
    my $dirDestination_s                = $_[1];
    my $ecucGeneral_ph                  = $_[2];
    my $InputData_ph                    = $_[3];

    my $nameTemplateFile_s              = 'Dio_Cfg.ht';
    my $nameGenFile_s                   = 'Dio_Cfg.h';
    my $contentsGenFile_s               = '';
    my $Dio_GeneralDefines_s            = '';

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    $contentsGenFile_s = conf_process::GetFileContent('Dio', $dirSource_s . $nameTemplateFile_s);

    # Fill out the Dio_General setting
    if(defined $ecucGeneral_ph)
    {
        $Dio_GeneralDefines_s .= CreateDefine( "DIO_VERSION_INFO_API",      (($ecucGeneral_ph->{'DioVersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
        $Dio_GeneralDefines_s .= CreateDefine( "DIO_DEV_ERROR_DETECT",      (($ecucGeneral_ph->{'DioDevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF'));
        $Dio_GeneralDefines_s .= CreateDefine( "DIO_MEDC17_LEGACY_HEADER",  (($ecucGeneral_ph->{'DioRbMedc17LegacyHeader'} != 0) ? 'STD_ON' : 'STD_OFF'));
    }

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/DIO_GENERAL_CONFIG\/>/$Dio_GeneralDefines_s/;

    # Handel empty Dio config -> set default values
    $InputData_ph->{NumOfChannelIds}    = '#define DIO_NUMBER_OF_SIGNALS 0' if(!defined $InputData_ph->{NumOfChannelIds});
    $InputData_ph->{NumOfPortNameIds}   = ''                                if(!defined $InputData_ph->{NumOfPortNameIds});
    $InputData_ph->{NumOfPinPosIds}     = ''                                if(!defined $InputData_ph->{NumOfPinPosIds});

    $InputData_ph->{DioChannelIds}      = ''                                if(!defined $InputData_ph->{DioChannelIds});
    $InputData_ph->{DioRbPortNameIds}   = ''                                if(!defined $InputData_ph->{DioRbPortNameIds});
    $InputData_ph->{PbReDefs}           = ''                                if(!defined $InputData_ph->{PbReDefs});
    $InputData_ph->{PbContainerExtDec}  = ''                                if(!defined $InputData_ph->{PbContainerExtDec});
    $InputData_ph->{DioInitPbDetermine} = ''                                if(!defined $InputData_ph->{DioInitPbDetermine});
    $InputData_ph->{DioPinPosIds}       = ''                                if(!defined $InputData_ph->{DioPinPosIds});

    $contentsGenFile_s =~ s/<\/DIO_NUM_OF_CHANNEL_IDS\/>/$InputData_ph->{NumOfChannelIds}/;
    $contentsGenFile_s =~ s/<\/DIO_NUM_OF_PORTNAME_IDS\/>/$InputData_ph->{NumOfPortNameIds}/;
    $contentsGenFile_s =~ s/<\/DIO_NUM_OF_PINPOS_IDS\/>/$InputData_ph->{NumOfPinPosIds}/;

    $contentsGenFile_s =~ s/<\/DIO_CHANNEL_IDS\/>/$InputData_ph->{DioChannelIds}/;
    $contentsGenFile_s =~ s/<\/DIO_PORTNAME_IDS\/>/$InputData_ph->{DioRbPortNameIds}/;
    $contentsGenFile_s =~ s/<\/DIO_PINPOS_IDS\/>/$InputData_ph->{DioPinPosIds}/;

    $contentsGenFile_s =~ s/<\/DIO_PB_REDEFS\/>/$InputData_ph->{PbReDefs}/;
    $contentsGenFile_s =~ s/<\/DIO_PBCONTAINER_EXT_DEC\/>/$InputData_ph->{PbContainerExtDec}/;
    $contentsGenFile_s =~ s/<\/DIO_INIT_PB_DETERMINE\/>/$InputData_ph->{DioInitPbDetermine}/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#######################################################################################################################
################################################## Validate methods ###################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of the DioConfig configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#
# Returns following hash:
# {
#   'Dio_Ports' => {
#       PortContainer Shortname => [
#           {
#               'DioPortId'         =>
#               'PostBuildCfg'      =>
#               'PbCfg_FileRef'     =>
#               'PbCfg_Module'      =>
#               'DioRbHwPort'       =>
#               'DioPort_Module'    =>
#               'DioPort_FileRef'   =>
#           },
#       ]
#   },
#   'Dio_Channels' => {
#      'DioChannelContainer Shortname ' => [
#           {
#               'DioPortShortName'      =>
#               'PostBuildCfg'          =>
#               'DioRbHwPin'            =>
#               'DioRbHwPort'           =>
#               'DioChannelId'          =>
#               'DioPortId'             =>
#               'PbCfg_Module'          =>
#               'PbCfg_FileRef'         =>
#               'DioChannel_FileRef'    =>
#               'DioChannel_Module'     =>
#               'DioPort_Module'        =>
#               'DioPort_FileRef'       =>
#           },
#       ]
#   },
#}
#----------------------------------------------------------------------------------------------------------------------
sub GetConfig
{
    my $ecuc_ph      = $_[0];
    my $IdChk        = $_[1];
    my $InfoMsg_pa   = $_[2];
    my $ErrorMsg_pa  = $_[3];
    my %result_h;
    my %HwResChk_h;
    my %ChkUniqueDioChannelShortname_h;
    my %PlausChkPortShortname_h;

    # Do parameter check
    if($IdChk ne 'IdChk' && $IdChk ne 'NoIdChk')
    {
        # this error could not appear in a customer project so we do not need to collect it and can abort here
        conf_process::Exit("ERROR " . Where() . ": GetConfig: Parameter 1 $IdChk not valid");
    }

    # Get general information from ECUC values
    my $ecucConfig_ph = $ecuc_ph->{'DioConfig'};

    # print Dumper($ecucConfig_ph);

    ##################################################
    # Loop over all available PostBuild configurations
    ##################################################
    foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
    {
        my $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_ph->{'DioConfig__KEY'}{'content'};
        my $ecucPbCfg_Module_s    = $ecucPostBuildConfig_ph->{'Module'};
        my $ecucPbCfg_FileRef_s   = $ecucPostBuildConfig_ph->{'FileRef'};

        # Check if PostBuild name is valid
        if ($ecucPbCfg_ShortName_s !~ m/^DioConfig_.+|^DioConfig$/)
        {
            push(@{$ErrorMsg_pa},
                "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                "# " . Where() . "\n" .
                "# Invalid Postbuild in DioConfig shortname\n" .
                "#\n" .
                "# Configured Postbuild Name: $ecucPbCfg_ShortName_s\n" .
                "#\n" .
                "# Name must be DioConfig or DioConfig_<PostBuild Name> \n\n");
        }

        ################################################
        # Loop over all available DioPort configurations
        ################################################
        foreach my $ecucDioPort_ph (@{$ecucPostBuildConfig_ph->{'DioPort'}})
        {
            my $ecucDioPort_ShortName_s     = $ecucDioPort_ph->{'DioPort__KEY'}{'content'};
            my $ecucDioPort_Module_s        = $ecucDioPort_ph->{'Module'};
            my $ecucDioPort_FileRef_s       = $ecucDioPort_ph->{'FileRef'};
            my $ecucDioPort_DioPortId_s     = $ecucDioPort_ph->{'DioPortId'}{'content'};
            my $ecucDioPort_DioRbHwPort_s   = $ecucDioPort_ph->{'DioRbHwPort'}{'content'};

            # Check for valid Port Container shortnames
            if (GetMcuMachineInfo("MachineFam") eq 'MCU_RB_IFX_UC1')
            {
                # check if DioPort container shortname is like Port_XY, this needs to be fixed since BCT uses the container shortname for configuration
                # merges and so we need a FIXED nameing convetion to be able to merge configuration together
                if($ecucDioPort_ShortName_s !~ /Port_\d\d/)
                {
                    push(@{$ErrorMsg_pa},
                        "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                        "# " . Where() . "\n" .
                        "# The Shortname of the Port container is not valid\n" .
                        "#\n" .
                        "# Post Build Varaint:       $ecucPbCfg_ShortName_s\n" .
                        "# Port container shortname: $ecucDioPort_ShortName_s\n" .
                        "#\n" .
                        "# For IFX the Port contaniner shortname can be Port_01 .. Port_99 (the leading zero is required)\n");
                }
            }
            elsif (GetMcuMachineInfo("MachineFam") eq 'MCU_RB_JDP_UC1')
            {
                # check if DioPort container shortname is like Port_X, this needs to be fixed since BCT uses the container shortname for configuration
                # merges and so we need a FIXED nameing convetion to be able to merge configuration together
                if($ecucDioPort_ShortName_s !~ /Port_[A-Z]/)
                {
                    push(@{$ErrorMsg_pa},
                        "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                        "# " . Where() . "\n" .
                        "# The Shortname of the Port container is not valid\n" .
                        "#\n" .
                        "# Post Build Varaint:       $ecucPbCfg_ShortName_s\n" .
                        "# Port container shortname: $ecucDioPort_ShortName_s\n" .
                        "#\n" .
                        "# For JDP the Port contaniner shortname can be Port_A .. Port_Z\n");
                }
            }
            else
            {
                # No need to collect this warning since it has such a big impact that further processing is not usefull
                # Do it here once so no need to do it later at other places
                conf_process::Exit("ERROR: Unsupported Machine Family " . GetMcuMachineInfo("MachineFam"));
            }

            # Check for valid DioRbHwPort syntax
            # IFX: no leading zeros allowed
            # JDP: only one uppercase character allowed
            # to ensure that there are no merge conflicts so enforce the correct syntax here
            if (GetMcuMachineInfo("MachineFam") eq 'MCU_RB_IFX_UC1')
            {
                # check if DioRbHwPort does NOT contains leading zeros
                if($ecucDioPort_DioRbHwPort_s =~ /^0\d+$/)
                {
                    push(@{$ErrorMsg_pa},
                        "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                        "# " . Where() . "\n" .
                        "# DioRbHwPort is not valid\n" .
                        "#\n" .
                        "# Post Build Varaint:       $ecucPbCfg_ShortName_s\n" .
                        "# Port container shortname: $ecucDioPort_ShortName_s\n" .
                        "# DioRbHwPort:              $ecucDioPort_DioRbHwPort_s\n" .
                        "#\n" .
                        "# For IFX DioRbHwPort must be an interger WITHOUT a leading zero \n");
                }
            }
            elsif (GetMcuMachineInfo("MachineFam") eq 'MCU_RB_JDP_UC1')
            {
                # check if DioRbHwPort only contains uppercase letters A-Z
                if($ecucDioPort_DioRbHwPort_s !~ /^[A-Z]$/)
                {
                    push(@{$ErrorMsg_pa},
                        "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                        "# " . Where() . "\n" .
                        "# DioRbHwPort is not valid\n" .
                        "#\n" .
                        "# Post Build Varaint:       $ecucPbCfg_ShortName_s\n" .
                        "# Port container shortname: $ecucDioPort_ShortName_s\n" .
                        "# DioRbHwPort:              $ecucDioPort_DioRbHwPort_s\n" .
                        "#\n" .
                        "# For JDP DioRbHwPort can be A, B, C, ...\n");
                }
            }

            # check if DioRbHwPort number(IFX)/string(JDP) matches with DioPort container shortname
            # JDP Port Shortname: Port_A  ->  HwPort: A
            # IFX Port Shortname: Port_00 ->  HwPort: 0
            if(
                ((GetMcuMachineInfo("MachineFam") eq 'MCU_RB_IFX_UC1') && (sprintf("Port_%02u", $ecucDioPort_DioRbHwPort_s) ne $ecucDioPort_ShortName_s)) ||
                ((GetMcuMachineInfo("MachineFam") eq 'MCU_RB_JDP_UC1') && (("Port_" . $ecucDioPort_DioRbHwPort_s)           ne $ecucDioPort_ShortName_s))
            )
            {
               push(@{$ErrorMsg_pa},
                    "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                    "# " . Where() . "\n" .
                    "#\n" .
                    "# Post Build Variant:          $ecucPbCfg_ShortName_s\n" .
                    "# DioPort container shortname: $ecucDioPort_ShortName_s\n" .
                    "# does not match\n" .
                    "# DioRbHwPort:                 $ecucDioPort_DioRbHwPort_s\n" .
                    "#\n".
                    "# IFX:\n".
                    "# DioPort container shortname needs to be Port_XY where\n" .
                    "# the numerical value of XY needs to be equal to DioRbHwPort\n" .
                    "#\n".
                    "# JDP:\n".
                    "# DioPort container shortname needs to be Port_X where\n" .
                    "# the letter X needs to be equal to DioRbHwPort\n"
                );
            }

            # Do this check only if called in the Prepare step since there the ID's needs to be empty
            if ($IdChk eq 'IdChk')
            {
                # Check if PortId is not empty
                if ((defined $ecucDioPort_DioPortId_s) && ($ecucDioPort_DioPortId_s ne ''))
                {
                    push(@{$ErrorMsg_pa},
                        "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                        "# " . Where() . "\n" .
                        "# PortId not empty, please remove PortId from configuration file\n" .
                        "#\n" .
                        "# Post Build Varaint: $ecucPbCfg_ShortName_s\n" .
                        "# Port Container:     $ecucDioPort_ShortName_s\n");
                }
            }

            # Add DioPort ShortNames to result hash
            push(@{$result_h{'Dio_Ports'}{$ecucDioPort_ShortName_s}},
                {
                    'PostBuildCfg'      => $ecucPbCfg_ShortName_s,
                    'PbCfg_Module'      => $ecucPbCfg_Module_s,
                    'PbCfg_FileRef'     => $ecucPbCfg_FileRef_s,
                    'DioPort_Module'    => $ecucDioPort_Module_s,
                    'DioPort_FileRef'   => $ecucDioPort_FileRef_s,
                    'DioPortId'         => $ecucDioPort_DioPortId_s,
                    'DioRbHwPort'       => $ecucDioPort_DioRbHwPort_s,
                }
            );

            ###################################################
            # Loop over all available DioChannel configurations
            ###################################################
            foreach my $ecucDioChannel_ph (@{$ecucDioPort_ph->{'DioChannel'}})
            {
                my $ecucDioChannel_ShortName_s          = $ecucDioChannel_ph->{'DioChannel__KEY'}{'content'};
                my $ecucDioChannel_Module_s             = $ecucDioChannel_ph->{'Module'};
                my $ecucDioChannel_FileRef_s            = $ecucDioChannel_ph->{'FileRef'};
                my $ecucDioChannel_DioChannelId_s       = $ecucDioChannel_ph->{'DioChannelId'}{'content'};
                my $ecucDioChannel_DioRbHwPin_s         = $ecucDioChannel_ph->{'DioRbHwPin'}{'content'};
                my $ecucDioChannel_DioRbCustSpecName_s  = $ecucDioChannel_ph->{'DioRbCustSpecName'}{'content'};
                my $ecucDioChannel_DioRbPortName_s      = $ecucDioChannel_ph->{'DioRbPortName'}{'content'};

                # Do this check only if called in the Prepare step since there the ID's needs to be empty
                if ($IdChk eq 'IdChk')
                {
                    # Check if ChannelId is not empty
                    if((defined $ecucDioChannel_DioChannelId_s) && ($ecucDioChannel_DioChannelId_s ne ''))
                    {
                        push(@{$ErrorMsg_pa},
                            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                            "# " . Where() . "\n" .
                            "# ChannelId not empty, please remove ChannelId from configuration file\n" .
                            "#\n" .
                            "# Post Build Varaint: $ecucPbCfg_ShortName_s\n" .
                            "# Port Container:     $ecucDioPort_ShortName_s\n" .
                            "# Dio Channel:        $ecucDioChannel_ShortName_s\n");
                    }
                }

                # Collect info to check if a hardware resource is used by more than one signal.
                # For input this is no problem and it is supported, but for outputs this will lead to problems.
                # Since the Dio driver does not know the direction of a channel, only a info can be generated
                push(@{$HwResChk_h{$ecucPbCfg_ShortName_s}{$ecucDioPort_DioRbHwPort_s . "_" . $ecucDioChannel_DioRbHwPin_s}}, $ecucDioChannel_ShortName_s);

                # Collect info to check if a DioChannel shortname is used more than once in one Postbuild configuration
                push(@{$ChkUniqueDioChannelShortname_h{$ecucPbCfg_ShortName_s}{$ecucDioChannel_ShortName_s}}, $ecucDioPort_ShortName_s );

                # Collect info to be able to check if a DioRbPortName is used in different Port Containers --> this is not allowed
                if(defined $ecucDioChannel_DioRbPortName_s)
                {
                    $PlausChkPortShortname_h{$ecucPbCfg_ShortName_s}{$ecucDioChannel_DioRbPortName_s}{$ecucDioPort_ShortName_s} .= "$ecucDioChannel_ShortName_s ";
                }

                # Check if DioRbHwPin is a valid integer with one or two digits
                # Check if pin number is >15 since both supported machine families do not have ports with more than 16
                # pins. This is only a general check, it does not work for 8-Bit ports, here the Port module will abort.
                if(($ecucDioChannel_DioRbHwPin_s !~ m/^\d\d?$/) || ($ecucDioChannel_DioRbHwPin_s > 15))
                {
                    push(@{$ErrorMsg_pa},
                            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                            "# " . Where() . "\n" .
                            "#\n" .
                            "# Post Build Varaint: $ecucPbCfg_ShortName_s\n" .
                            "# Port Container:     $ecucDioPort_ShortName_s\n" .
                            "# DioRbHwPort:        $ecucDioPort_DioRbHwPort_s\n" .
                            "# Dio Channel:        $ecucDioChannel_ShortName_s\n" .
                            "# DioRbHwPin:         $ecucDioChannel_DioRbHwPin_s\n" .
                            "#\n" .
                            "# DioRbHwPin: $ecucDioChannel_DioRbHwPin_s is invalid\n" .
                            "# Valid Syntax is: 0..15\n"
                    );
                }

                # Check if port and pin are valid for this variant
                # this check can only be done for JDP since only here the lookup table is needed.
                # For IFX the Port module will detect not available hardware resources
                if (GetMcuMachineInfo("MachineFam") eq 'MCU_RB_JDP_UC1')
                {
                    my $MSCR_RegIdx_s;
                    my $ErrorMsg_s;

                    if(GetMcuMachineInfo("MachineDev") eq "MCU_RB_JDP_UC1_DEV4_ALL")
                    {
                        ($MSCR_RegIdx_s, $ErrorMsg_s)   = Dio_MSCRRegIdxDb_DEV4::GetMSCR_RegIdx($ecucDioPort_DioRbHwPort_s, $ecucDioChannel_DioRbHwPin_s);
                    }
                    else
                    {
                        ($MSCR_RegIdx_s, $ErrorMsg_s)   = Dio_MSCRRegIdxDb_General::GetMSCR_RegIdx($ecucDioPort_DioRbHwPort_s, $ecucDioChannel_DioRbHwPin_s);
                    }

                    if(defined $ErrorMsg_s)
                    {
                        push(@{$ErrorMsg_pa},
                            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                            "# " . Where() . "\n" .
                            "#\n" .
                            "# Post Build Varaint: $ecucPbCfg_ShortName_s\n" .
                            "# Port Container:     $ecucDioPort_ShortName_s\n" .
                            "# DioRbHwPort:        $ecucDioPort_DioRbHwPort_s\n" .
                            "# Dio Channel:        $ecucDioChannel_ShortName_s\n" .
                            "#\n" .
                            $ErrorMsg_s
                        );
                    }
                }

                if(GetMcuMachineInfo("MachineDev") eq "MCU_RB_JDP_UC1_DEV4_ALL")
                {
                    # Check if DioRbPortName is configured and DioRbHwPort >= Port R
                    # Not allowed because of MSCR index problem for JDP DEV4
                    # See \\bosch.com\dfsrb\DfsDE\DIV\CDG\Prj\CUBAS\40_IoStack\10_Mcal\10_IFX_JDP\12_Dio\01_WorkingProducts\03_DevelopmentPapers\AW  JDP Dev4 MSCR numbering scheme deviations.msg
                    if((defined $ecucDioChannel_DioRbPortName_s) && ($ecucDioPort_DioRbHwPort_s =~ m/[R-Z]/))
                    {
                        push(@{$ErrorMsg_pa},
                            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                            "# " . Where() . "\n" .
                            "#\n" .
                            "# Post Build Varaint: $ecucPbCfg_ShortName_s\n" .
                            "# Port Container:     $ecucDioPort_ShortName_s\n" .
                            "# DioRbHwPort:        $ecucDioPort_DioRbHwPort_s\n" .
                            "# Dio Channel:        $ecucDioChannel_ShortName_s\n" .
                            "#\n" .
                            "# DioRbPortName is configured for a Port >= Port_R\n" .
                            "# This is not possible for JDP DEV4\n" .
                            "#\n" .
                            "# DioRbPortName should only be configured for a DioChannel if the user\n" .
                            "# wants to use the Dio_ReadPort API. If this is not the case remove the DioRbPortName tag."
                        );
                    }
                }

                # Add DioChannel ShortNames to result hash
                push(@{$result_h{'Dio_Channels'}{$ecucDioChannel_ShortName_s}},
                    {
                        'PostBuildCfg'          => $ecucPbCfg_ShortName_s,
                        'PbCfg_Module'          => $ecucPbCfg_Module_s,
                        'PbCfg_FileRef'         => $ecucPbCfg_FileRef_s,
                        'DioPortShortName'      => $ecucDioPort_ShortName_s,
                        'DioPort_Module'        => $ecucDioPort_Module_s,
                        'DioPort_FileRef'       => $ecucDioPort_FileRef_s,
                        'DioPortId'             => $ecucDioPort_DioPortId_s,
                        'DioRbHwPort'           => $ecucDioPort_DioRbHwPort_s,
                        'DioChannel_Module'     => $ecucDioChannel_Module_s,
                        'DioChannel_FileRef'    => $ecucDioChannel_FileRef_s,
                        'DioChannelId'          => $ecucDioChannel_DioChannelId_s,
                        'DioRbHwPin'            => $ecucDioChannel_DioRbHwPin_s,
                        'DioRbCustSpecName'     => $ecucDioChannel_DioRbCustSpecName_s,
                        'DioRbPortName'         => $ecucDioChannel_DioRbPortName_s,
                    }
                );
            }
        }
    }

    #print Dumper(\ChkUniqueDioChannelShortname_h);

    # Evaluate %ChkUniqueDioChannelShortname_h
    # Check if a DioChannel is used more than once in one postbuild configuration
    # Loop over all PostBuild variants
    foreach my $PostBuildName_s (sort(keys(%ChkUniqueDioChannelShortname_h)))
    {
        # Loop over all DioChannel shortnames
        foreach my $DioChannelName_s (sort(keys(%{$ChkUniqueDioChannelShortname_h{$PostBuildName_s}})))
        {
            if (scalar(@{$ChkUniqueDioChannelShortname_h{$PostBuildName_s}{$DioChannelName_s}}) > 1)
            {
                my $ErrorMsg_s;

                # Build an error string of all conflicting hardware resources
                foreach my $ConflictPortContainer_s (@{$ChkUniqueDioChannelShortname_h{$PostBuildName_s}{$DioChannelName_s}})
                {
                    $ErrorMsg_s .= "# Port: $ConflictPortContainer_s\n";
                }

                push(@{$ErrorMsg_pa},
                    "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                    "# " . Where() . "\n" .
                    "#\n" .
                    "# Multiple occurrence of DioChannel in a PostBuild configuration\n" .
                    "#\n" .
                    "# PostBuild Variant: $PostBuildName_s\n" .
                    "# DioChannel:        $DioChannelName_s\n" .
                    "#\n" .
                    "# Used in the following PortContainers \n#\n" .
                    "$ErrorMsg_s\n"
                )
            }
        }
    }

    # Evaluate %HwResChk_h
    # Check if a hardware resource is used by more than one signal.
    # For input this is no problem and it is supported, but for outputs this will lead to problems.
    # Since the Dio driver does not know the direction of a channel, only a info can be generated here
    foreach my $PostBuildCfg_s (sort(keys(%HwResChk_h)))
    {
        foreach my $HardwareRes_s (sort(keys(%{$HwResChk_h{$PostBuildCfg_s}})))
        {
            if(scalar(@{$HwResChk_h{$PostBuildCfg_s}{$HardwareRes_s}}) > 1)
            {
                my $Port_s;
                my $Pin_s;
                my $SignalName_s;

                # Extract Port and Pin
                if($HardwareRes_s =~ /(.*)_(.*)/)
                {
                    $Port_s = $1;
                    $Pin_s  = $2;
                }

                # Generate list of possibly conflicting signals
                $SignalName_s = join(", ", sort(@{$HwResChk_h{$PostBuildCfg_s}{$HardwareRes_s}}));

                push(@{$InfoMsg_pa},
                    "# INFO in configuration script of " . WhoAmI() . ":\n" .
                    "# " . Where() . "\n" .
                    "#\n" .
                    "# More than one signal is configured for one hardware resource\n" .
                    "#\n" .
                    "# Post Build Varaint: $PostBuildCfg_s\n" .
                    "# DioRbHwPort:        $Port_s\n" .
                    "# DioRbHwPin:         $Pin_s\n" .
                    "#\n" .
                    "# Configured signals for this resource:\n" .
                    "# $SignalName_s\n" .
                    "#\n".
                    "# Please check if the mentioned signals are output signals\n" .
                    "# For output signals it is not allowed to have more than one signal connected to the same hardware resource.\n" .
                    "# If both are output signals, please remove one of them.\n"
                );
            }
        }
    }

    # Evaluate %PlausChkPortShortname_h
    # Check that a DioRbPortName is only used in one Port Container within a Postbuild configuration
    foreach my $PostBuildCfg_s (sort(keys(%PlausChkPortShortname_h)))
    {
        foreach my $PortName_s (sort(keys(%{$PlausChkPortShortname_h{$PostBuildCfg_s}})))
        {
            if(keys(%{$PlausChkPortShortname_h{$PostBuildCfg_s}{$PortName_s}}) > 1)
            {
                my $PortContainers_s = join(
                    "\n",
                     map(
                        "# $_: $PlausChkPortShortname_h{$PostBuildCfg_s}{$PortName_s}{$_}",
                        keys(%{$PlausChkPortShortname_h{$PostBuildCfg_s}{$PortName_s}})
                    )
                );

                push(@{$ErrorMsg_pa},
                    "# ERROR in configuration script of " . WhoAmI() . ":\n" .
                    "# " . Where() . "\n" .
                    "#\n" .
                    "# Same DioRbPortName is used in more than one PortContanier in one Post Build container\n" .
                    "#\n" .
                    "# Post Build Varaint: $PostBuildCfg_s\n" .
                    "# DioRbPortName:      $PortName_s\n" .
                    "#\n" .
                    "# Used in the following Port Containers:\n" .
                    "$PortContainers_s\n".
                    "#\n".
                    "# Change configuration that DioRbPortName: $PortName_s is used in only one Port Container\n"
                );
            }
        }
    }

    return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{
    # Store supplied information and declare result hash
    my $ecuc_ph      = $_[0];
    my $ErrorMsg_pa  = $_[1];

    my %result_h;

    # Get general information from ECUC values
    my $ecucGeneral_ph = $ecuc_ph->{'DioGeneral'};
    if (!defined($ecucGeneral_ph))
    {
        push(@{$ErrorMsg_pa},
            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
            "# " . Where() . "\n" .
            "#\n" .
            "# No DioGeneral section found in ECU configuration parameters!\n"
        );
    }

    # Validate and store the DioDevErrorDetect switch
    my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'DioDevErrorDetect'};
    if (!defined($ecucDevErrorDetect_ph))
    {
        push(@{$ErrorMsg_pa},
            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
            "# " . Where() . "\n" .
            "#\n" .
            "# No DioGeneral->DioDevErrorDetect setting found!\n"
        );
    }
    $result_h{'DioDevErrorDetect'} = conf_process::GetBoolean($ecucDevErrorDetect_ph->{'content'}, 'DioDevErrorDetect');

    # Validate and store the DioVersionInfoApi switch
    my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'DioVersionInfoApi'};
    if (!defined($ecucVersionInfoApi_ph))
    {
        push(@{$ErrorMsg_pa},
            "# ERROR in configuration script of " . WhoAmI() . ":\n" .
            "# " . Where() . "\n" .
            "#\n" .
            "# No DioGeneral->DioVersionInfoApi setting found!\n"
        );
    }
    $result_h{'DioVersionInfoApi'} = conf_process::GetBoolean($ecucVersionInfoApi_ph->{'content'}, 'DioVersionInfoApi');

    # Validate and store the DioRbLegacyHeader switch
    my $ecucRbLegacyHeader_ph = $ecucGeneral_ph->{'DioRbMedc17LegacyHeader'};
    if (!defined($ecucRbLegacyHeader_ph))
    {
        # Since this is optional do it here and not outside
        $result_h{'DioRbMedc17LegacyHeader'} = 0;
    }
    else
    {
        $result_h{'DioRbMedc17LegacyHeader'} = conf_process::GetBoolean($ecucRbLegacyHeader_ph->{'content'}, 'DioRbMedc17LegacyHeader');
    }

    #print Dumper(\%result_h);

    return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generate report file
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
# $_[1]: Reference to Info Messages                     [IN]
# $_[2]: Reference to Error Messages                    [IN]
# $_[3]: Path to report directory                       [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{
    my $ecucConfig_ph  = $_[0];
    my $InfoMsg_pa     = $_[1];
    my $ErrorMsg_pa    = $_[2];
    my $path_reports_s = $_[3];
    my $strReport_s    = '';
    my $scriptname_s   = __PACKAGE__ . ".pm";
    my %seen_h = ();
    my $InfoMsg_s;
    my $ErrorMsg_s;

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



Report file for the Dio MCAL
====================================================================================================
(auto generated by configuration script $scriptname_s)

EOT

    # if $ecucConfig_ph is undefined generate empty report
    if ($ecucConfig_ph)
    {
        # Preserve order of array and remove duplicated items form array
        # This is done since it could happen that in a loop a message is generated more than once
        my @InfoMsgUnique_a = grep {!$seen_h{$_}++} @{$InfoMsg_pa};
        my @ErrorMsgUnique_a = grep {!$seen_h{$_}++} @{$ErrorMsg_pa};

        my $NumOfInfoMsg_s  = scalar(@InfoMsgUnique_a);
        my $NumOfErrorMsg_s = scalar(@ErrorMsgUnique_a);

        if(scalar(@ErrorMsgUnique_a)>0)
        {
            $ErrorMsg_s  = <<EOT;
!!! ATTENTION ERRORS FOUND
!!! The following report may contain consecutive faults, so only the first error shown below might be correct
!!! ATTENTION ERRORS FOUND

EOT

            $ErrorMsg_s .= join("\n", @ErrorMsgUnique_a);
        }
        else
        {
            $ErrorMsg_s = "None\n";
        }

        if(scalar(@InfoMsgUnique_a)>0)
        {
            $InfoMsg_s = join("\n", @InfoMsgUnique_a);
        }
        else
        {
            $InfoMsg_s = "None\n";
        }

        # Remove Line Numbers form InfoMsg to have the reports diffable , also if in Perl a line number changes
        $InfoMsg_s =~ s/\(Line: \d+\) ?//g;

        $strReport_s .= <<EOT;
Errors:
=======
$ErrorMsg_s

Info:
=====
$InfoMsg_s

Short Signal overview:
======================
EOT

        $strReport_s .= GenerateReportSignalMatrix($ecucConfig_ph);

        $strReport_s .= <<EOT;

Detailed Channel overview:
=======================
EOT

        # Sort Keys
        $Data::Dumper::Sortkeys = 1;

        $strReport_s .= Dumper(\$ecucConfig_ph->{Dio_Channels});

        $strReport_s .= <<EOT;
------------------------------------------------------------------------------------------------------------------------
| Summary of Warnings and Errors
------------------------------------------------------------------------------------------------------------------------

CORE-I-SUM: $NumOfInfoMsg_s
CORE-W-SUM: 0
CORE-E-SUM: $NumOfErrorMsg_s
EOT
    }
    else
    {
        $strReport_s .= <<EOT;

No configuration for Dio found !!!

------------------------------------------------------------------------------------------------------------------------
| Summary of Warnings and Errors
------------------------------------------------------------------------------------------------------------------------

CORE-I-SUM: 0
CORE-W-SUM: 0
CORE-E-SUM: 0
EOT
    }

    conf_process::GenerateFile($path_reports_s . "Dio_Report.txt", $strReport_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateReportSignalMatrix: Generates an ASCII matrix of each signal with each Postbuild config
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReportSignalMatrix
{
    my $ecucConfig_ph  = $_[0];
    my @TableData_a;

    # Add table heading
    push(@TableData_a,
        [
            "Dio Signals", "Cust. Name (" . join(" / ", @{GetPbCfgNames($ecucConfig_ph)}) . ")",
            @{GetPbCfgNames($ecucConfig_ph)}
        ]
    );

    # Loop over all configured DioChannels
    foreach my $DioChannel_s (sort(keys(%{$ecucConfig_ph->{Dio_Channels}})))
    {
        my @DioRbCustSpecName_a;
        my @PortPinInfo_a;
        my $NumOfPbCfg_s = scalar(@{GetPbCfgNames($ecucConfig_ph)});

        # Collect postbuild data (customer specific name and Port pin info)
        for (my $index_s=0; $index_s < $NumOfPbCfg_s; $index_s++)
        {
            # check if postbuild config is present for the current variant
            if(defined $ecucConfig_ph->{Dio_Channels}{$DioChannel_s}[$index_s])
            {
                 # Add customer specific name
                if(defined $ecucConfig_ph->{Dio_Channels}{$DioChannel_s}[$index_s]->{DioRbCustSpecName})
                {
                    push(@DioRbCustSpecName_a, $ecucConfig_ph->{Dio_Channels}{$DioChannel_s}[$index_s]->{DioRbCustSpecName});
                }
                else
                {
                    push(@DioRbCustSpecName_a, "-");
                }

                # Add Port and Pin info
                push(@PortPinInfo_a,
                    $ecucConfig_ph->{Dio_Channels}{$DioChannel_s}[$index_s]->{DioRbHwPort} .
                    "_".
                    $ecucConfig_ph->{Dio_Channels}{$DioChannel_s}[$index_s]->{DioRbHwPin}
                );
            }
            else
            {
                # If postbuild config is not available add empty markers
                push(@PortPinInfo_a, "-");
                push(@DioRbCustSpecName_a, "-")
            }
        }

        # Add signal name, customer specific name and Port pin info for each postbuild config to row
        push (@TableData_a, [$DioChannel_s, join(" / ", @DioRbCustSpecName_a), @PortPinInfo_a])
    }

    return GenerateASCIITable(\@TableData_a);
}

#######################################################################################################################
################################################## Helper methods #####################################################
#######################################################################################################################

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
# RequireMSCRLookupModule:
#
# Parameters:
# $_[0]: Path to scripts folder [IN]
#----------------------------------------------------------------------------------------------------------------------
sub RequireMSCRLookupModule
{
    my $path_scripts_s = $_[0];

    # Load the MSCR Lookup perl modules for JDP (IFX does not need this)
    if(GetMcuMachineInfo("MachineFam") eq "MCU_RB_JDP_UC1")
    {
        require ("${path_scripts_s}Dio_JDP_UC1_DEV4.pm");
        require ("${path_scripts_s}Dio_JDP_UC1.pm");
    }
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
# GetPbCfgNames: Returns a sorted array of all known PostBuild names
#
# Parameters:
# $_[0]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetPbCfgNames
{
    my $ecucConfig_ph = $_[0];
    my %FoundPbCfg;

    # Loop over all configured ports (since there could be more Dio_Ports than Dio_Channels)
    foreach my $PortName_s (keys(%{$ecucConfig_ph->{'Dio_Ports'}}))
    {
        # Loop over all PostBuild configurations of the active port
        foreach my $PortConfig_ph (@{$ecucConfig_ph->{'Dio_Ports'}{$PortName_s}})
        {
           $FoundPbCfg{$PortConfig_ph->{'PostBuildCfg'}} = 1;
        }
    }

    # Return a sorted list of all configured PostBuild configurations
    return [sort(keys(%FoundPbCfg))];
}

#----------------------------------------------------------------------------------------------------------------------
# ExtractPostBuildName: Extracts the individual name from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: post build dataset name [IN]
#
# Example:
# Input:   "DioConfig_4cyl" or "DioConfig"
# Returns: The name suffix or "" if name is correct, otherwise conf process exits.
#----------------------------------------------------------------------------------------------------------------------
sub ExtractPostBuildName
{
  my $DataSetName_s  = $_[0];
  my $PBName_s;

  if ($DataSetName_s =~ /^DioConfig$/)
  {
      $PBName_s = "";
  }
  elsif ($DataSetName_s =~ /^DioConfig(_.+)$/)
  {
      $PBName_s = $1;
  }
  else
  {
      conf_process::Exit( "ERROR: $DataSetName_s is not a valid PostBuild configuration name!\n".
                          "Valid names are: DioConfig or DioConfig_<PostbuildName>");
  }

  return $PBName_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetMcuMachineInfo: Read the Machine Type information form Mcu hash
#
# Parameters:
# $_[0]: Type of information which sould be returned (MachineFam, MachineDev, MachineType, MachineSubType)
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
# WhoAmI: Return full path and filename of current perl script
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
