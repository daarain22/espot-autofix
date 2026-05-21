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

package rba_IoMcuDio_EcucProc;
use strict;
use warnings;
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[1][0]: Path to C source files
# $_[1][1]: Path to C header files
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward {

    # Create initial log entry
    my $nameAction_s = 'rba_IoMcuDio_Forward';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoMcuDio');

    # Check if IoMcuDio configuration is available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        (my $ecucConfig_ph, my $uniqueSignals_ph)  = GetConfig($nameAction_s, $ecuc_ph);

        # Check if configuration hash has members
        if(defined $ecucConfig_ph)
        {
            # Forward data
            ForwardToDio($nameAction_s, $ecucConfig_ph);
            ForwardToPort($nameAction_s, $ecucConfig_ph);

            conf_process::Log("Forwarding data finished.");
        }
        else
        {
            conf_process::Log("There is no data that needs forwarding.");
        }
    }
    else
    {
        conf_process::Exit("No IoMcuDio configuration present.");
    }

    # Create final log entry
    conf_process::Log("");
}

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

    # Create initial log entry
    my $nameAction_s = 'rba_IoMcuDio_Generate';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoMcuDio');
    # Get the ECUC values of the Dio module
    my $ecucDio_ph = conf_process::Pop('Dio');

    # Check if there is rba_IoMcuDio configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        my %ecucGeneral_h = GetGeneral($ecuc_ph);
        (my $ecucConfig_ph,
         my $uniqueSignals_ph)  = GetConfig($nameAction_s, $ecuc_ph);

        # Check if there is Dio configuration available
        if(defined $ecucDio_ph)
        {
            # Get the channels from the Dio module configuration
            my $uniqueDioChannels_ph = GetUniqueDioChannels($nameAction_s, $ecucDio_ph);

            # Invoke the header and source file generators
            GenerateCfgH($nameAction_s, $path_scripts_s, $path_headers_s, \%ecucGeneral_h, $uniqueSignals_ph, $uniqueDioChannels_ph);
            GenerateCfgC($nameAction_s, $path_scripts_s, $path_headers_s, $uniqueSignals_ph, $uniqueDioChannels_ph);
        }

        conf_process::Log("File generation finished.");

    }
    else
    {
        conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
    }

    # Create final log entry
    conf_process::Log("");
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
    my %result_h;
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # Get the ECUC values
    if (!defined($ecuc_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
    }

    # Get general information from ECUC values
    my $ecucGeneral_ph = $ecuc_ph->{'rba_IoMcuDio_General'};
    if (!defined($ecucGeneral_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
    }

    # Validate and store the development error detection switch
    my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoMcuDio_DevErrorDetect'};
    if (!defined($ecucDevErrorDetect_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
    }
    $result_h{'rba_IoMcuDio_DevErrorDetect'} = conf_process::GetBoolean($ecucDevErrorDetect_ph->{'content'});

    # Validate and store the IoSigDio API switch
    my $ecucIoSigDioApi_ph = $ecucGeneral_ph->{'rba_IoMcuDio_IoSigDioApi'};
    my $ecucIoSigDioApi_s = 1; # default value from ParamDef
    if (defined($ecucIoSigDioApi_ph))
    {
        $ecucIoSigDioApi_s = conf_process::GetBoolean($ecucIoSigDioApi_ph->{'content'});
    }
    $result_h{'rba_IoMcuDio_IoSigDioApi'} = $ecucIoSigDioApi_s;

    # Validate and store the version info API switch
    my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoMcuDio_VersionInfoApi'};
    if (!defined($ecucVersionInfoApi_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
    }
    $result_h{'rba_IoMcuDio_VersionInfoApi'} = conf_process::GetBoolean($ecucVersionInfoApi_ph->{'content'});

    return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of the DioConfig configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#
#
# Returns:
# - Hash containing all configured signals:
#    {
#        ShortName => [
#                {
#                    'SignalClass'               => '',
#                    'SignalPort'                => '',
#                    'SignalPin'                 => '',
#                    'SignalDirection'           => '',
#                    'SignalDirectionChangeable' => '',
#                    'SignalInitState'           => '',
#                    'SignalCustSpecName'        => '',
#                }
#       ]
#    }
# - Hash containing all unique signals
#----------------------------------------------------------------------------------------------------------------------
sub GetConfig
{
    # Store supplied information and declare result hash
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my %resultUniqueSignals_h;
    my %result_h;

    # Get general information from ECUC values
    my $ecucConfig_ph = $ecuc_ph->{'rba_IoMcuDio_ConfigSet'};

    # Loop over all available PostBuild configurations
    foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
    {
        my $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_ph->{'rba_IoMcuDio_ConfigSet__KEY'}{'content'};

        my %signals_h;
        # Loop over all available signal configurations
        foreach my $ecucIoMcuDioSignal_ph (@{$ecucPostBuildConfig_ph->{'rba_IoMcuDio_SignalDio'}})
        {
            # Extract the mandatory parameters from the signal configuration
            my $shortName_s           = $ecucIoMcuDioSignal_ph->{'rba_IoMcuDio_SignalDio__KEY'}{'content'};
            my $connector_pa          = $ecucIoMcuDioSignal_ph->{'rba_IoMcuDio_Connector'};
            my $connector_s           = $ecucIoMcuDioSignal_ph->{'rba_IoMcuDio_Connector'}->[0]->{'content'};
            my $direction_s           = $ecucIoMcuDioSignal_ph->{'rba_IoMcuDio_Direction'}{'content'};
            my $directionChangeable_s = conf_process::GetBoolean($ecucIoMcuDioSignal_ph->{'rba_IoMcuDio_DirectionChangeable'}{'content'});
            my $port_s;
            my $pin_s;

            # check if rba_IoMcuDio_OutDiagCurrent is configured -> exit if yes
            if(exists $ecucIoMcuDioSignal_ph->{rba_IoMcuDio_OutDiagCurrent})
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "The signal \"$shortName_s\" in data set \"$ecucPbCfg_ShortName_s\" contains \n".
                                   "a configuration for rba_IoMcuDio_OutDiagCurrent. This tag is not supported by rba_IoMcuDio. \n" .
                                   "It is only provided to have the same forwarding structure as for all other rba_IoExt-PowerStages. \n" .
                                   "To remove this error remove the configuration of the tag rba_IoMcuDio_OutDiagCurrent.");
            }

            # Validate parallel connectors and exit in case of existence
            if (@{$connector_pa} > 1)
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "The signal \"$shortName_s\" in data set \"$ecucPbCfg_ShortName_s\" contains ".
                                   "more than one Connector parameter. This is not supported for DIO signals on µC pins!");
            }
            # Validate and store connector descriptor name
            # Example for allowed connector names: DIO_01_10, DIO_A_09
            if ($connector_s !~ m/DIO\_(\d{2}|[A-Z])_(\d{2})/)
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "The connection specification \"$connector_s\" of signal \"$shortName_s\" ".
                                   "in data set \"$ecucPbCfg_ShortName_s\" ".
                                   "does not match the pattern for valid connection specifications!");
            }

            $port_s = $1;
            $pin_s  = $2;

            # IFX: remove leading zeros if they exist and capture the number
            # JDP: capture the uppercase character
            # REGEXP: Alternative capture group numbering is used here (?|...) to have the
            # capture result always in $1 whatever alternative is used
            $port_s =~ s/(?|^0*(\d+)$|^([A-Z])$)/$1/;

            # Add mandatory parameters to the signal hash
            $signals_h{$shortName_s} =
            {
                'SignalPort'                => $port_s,
                'SignalPin'                 => $pin_s,
                'SignalDirection'           => $direction_s,
                'SignalDirectionChangeable' => $directionChangeable_s,
            };

            # Add SignalInitState to the signal hash (optional parameter without default value)
            if ($signals_h{$shortName_s}{'SignalDirection'} eq 'Output')
            {
                my $initState_ph = $ecucIoMcuDioSignal_ph->{'rba_IoMcuDio_InitState'};
                if (defined($initState_ph))
                {
                    $signals_h{$shortName_s}{'SignalInitState'} = $initState_ph->{'content'};
                }
                else
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "The \"Init state\" parameter of signal \"$shortName_s\" ".
                                       "in data set \"$ecucPbCfg_ShortName_s\" ".
                                       "is missing! This is only allowed for input signals");
                }
            }

            # Add SignalCustSpecName to the signal hash (optional parameter without default value)
            my $custSpecName_ph = $ecucIoMcuDioSignal_ph->{'rba_IoMcuDio_CustSpecName'};
            if (defined($custSpecName_ph))
            {
            	$signals_h{$shortName_s}{'SignalCustSpecName'} = $custSpecName_ph->{'content'};
            }

            # ToDo Add handling for optional parameters: InitStrategy, MaxLatency, OutMinCurrent and OutProtectStrategy
        };

        # Calculate the list of all signals in all post-build configurations
        foreach my $signal_s (sort(keys(%signals_h)))
        {
            # Check if the signal is already used in another post-build configuration
            if (!exists($resultUniqueSignals_h{$signal_s}))
            {
                # Add the signal to the hash and assign the dummy value 0 to it.
                $resultUniqueSignals_h{$signal_s} = 0;
            }
        }

        # Add all signals for this PostBuild configuration to the result hash.
        # Even empty PostBuild configuration must get an entry in the result hash!
        $result_h{$ecucPbCfg_ShortName_s} = \%signals_h;
    };

    return (\%result_h, \%resultUniqueSignals_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GetUniqueDioChannels: Retrieves the unique channels from the Dio configuration
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) Dio configuration hash [IN]
#
#
# Returns:
# - Hash containing all Dio channels
#----------------------------------------------------------------------------------------------------------------------
sub GetUniqueDioChannels
{
    # Store supplied information and declare result hash
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my %result_h;

    # Get post-build container from ECUC values
    my $ecucConfig_ph = $ecuc_ph->{'DioConfig'};

    # Loop over all available PostBuild configurations
    foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
    {
        # Loop over all available DioPort configurations
        foreach my $ecucDioPort_ph (@{$ecucPostBuildConfig_ph->{'DioPort'}})
        {
            # Loop over all available DioChannel configurations
            foreach my $ecucDioChannel_ph (@{$ecucDioPort_ph->{'DioChannel'}})
            {
                my $ecuc_ShortName_s           = $ecucDioChannel_ph->{'DioChannel__KEY'}{'content'};
                # Add channel and ID to the result hash
                # Note: Channel IDs are post-build independent.
                #       Thus there is no need to save the post-build configuration name in the result hash.
                $result_h{$ecuc_ShortName_s}{'DioChannelId'} = $ecucDioChannel_ph->{'DioChannelId'}{'content'};
            }
        };
    };

    return (\%result_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GetPostBuildConfigSetID: Extracts the individual ID from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: post build dataset name [IN]
#
# Example:
# Input:   "IoSigDio_Config_4cyl"
# Returns: "4cyl"
#----------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
    my $nameAction_s          = $_[0];
    my $postBuildDataSetName  = $_[1];
    my $PostBuildVaraint_s;

    if($postBuildDataSetName =~ /^rba_IoMcuDio_ConfigSet$/)
    {
        $PostBuildVaraint_s = "";
    }
    elsif($postBuildDataSetName =~ /^rba_IoMcuDio_ConfigSet(_.+)$/)
    {
        $PostBuildVaraint_s = $1;
    }
    else
    {
        conf_process::Exit( "ERROR ($nameAction_s): $postBuildDataSetName is not a valid PostBuild configuration name!\n".
                            "Valid names are: rba_IoMcuDio_ConfigSet or rba_IoMcuDio_ConfigSet_<PostbuildName>");
    }

    return $PostBuildVaraint_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPortPinDirection: Extracts the PortPinDirection from the 'Direction' parameter of the signal
#
# Parameters:
# $_[0]: Direction parameter from the ECU configuration [IN]
#
# Returns the PortPinDirection
#----------------------------------------------------------------------------------------------------------------------
sub GetPortPinDirection
{
    my $direction_s = $_[0];
    my $result_s;

    if($direction_s eq 'Input')
    {
        $result_s = 'PORT_PIN_DIRECTION_IN';
    }
    else
    {
        $result_s = 'PORT_PIN_DIRECTION_OUT';
    }

    return $result_s;
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardDevInfo: Pushes configuration data to the IoSigDio module
#----------------------------------------------------------------------------------------------------------------------
sub ForwardDevInfo
{
    # Create initial log entry
    my $nameAction_s = 'rba_IoMcuDio_ForwardDevInfo';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoMcuDio');

    # Check if there are configuration values available
    if ( defined $ecuc_ph )
    {
        # Get the ECUC values for this module
        my %general_h = GetGeneral( $ecuc_ph );

        # Check if the IoSigDio API is enabled
        if ( $general_h{'rba_IoMcuDio_IoSigDioApi'} == 1 )
        {
            conf_process::Push(
                "rba_IoMcuDio",
                ["rba_IoSigDio"],
                {
                    'rba_IoSigDio__KEY' => {'content' => 'rba_IoSigDio'},
                    'rba_IoSigDio_Device' => {
                        'rba_IoSigDio_Device__KEY'    => {'content' => 'DIO'},
                        'rba_IoSigDio_DeviceCompName' => {'content' => 'rba_IoMcuDio'},
                        'rba_IoSigDio_DeviceDescName' => {'content' => 'rba_IoMcuDio_DeviceInterface_cst'},
                        'rba_IoSigDio_DeviceHeader'   => {'content' => 'rba_IoMcuDio.h'},
                    },
                },
                '/RB/RBA/rba_IoSigDio/EcucModuleDefs'
            );

            conf_process::Log("Registered rba_IoMcuDio as Dio device in rba_IoSigDio.");
            conf_process::Log("");
        }
    }
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToDio: Pushes configuration data to the Dio module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToDio
{
    my $nameAction_s = $_[0];
    my $ecucConfig_ph = $_[1];

    # Check if configuration is available
    if(defined $ecucConfig_ph)
    {
        # Loop over all PostBuild configurations
        foreach my $postBuilCfg_s (sort(keys(%{$ecucConfig_ph})))
        {
            # Get the PostBuild configuration's ID
            my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s,
                                                           $postBuilCfg_s);

            # Extract the hash containing the signals for this postbuild configuration
            my $signals_h = $ecucConfig_ph->{$postBuilCfg_s};

            # Loop over all signals
            foreach my $signalName_s (sort(keys(%{$signals_h})))
            {
                # Extract the hash containing one signal
                my $signal_h = $signals_h->{$signalName_s};
                my $rbHwPort_s = $signal_h->{'SignalPort'};
                my $rbHwPin_s  = $signal_h->{'SignalPin'};
                my $rbHwPortShortName_s;

                if ($rbHwPort_s =~ m/\d\d?/)
                {
                    $rbHwPortShortName_s = sprintf("Port_%02u", $rbHwPort_s);
                }
                else
                {
                    $rbHwPortShortName_s = "Port_" . $rbHwPort_s
                }

                # Remove leading zeros here to be sure that it is interpreted as decimal and not as a wrong octal number
                $rbHwPin_s = sprintf("%d", $rbHwPin_s);

                # Create Subhash to be able to push optional parameter DioRbCustSpecName
                my %dioChannelPushData_h = ( 'DioChannel__KEY' => {'content' => $signalName_s},
                                            # DioChannelId will be calculated by the Dio module.
                                             'DioRbHwPin'      => {'content' => $rbHwPin_s},
                                           );

                # DioRbCustSpecName parameter (optional parameter without default value)
                if (exists($signal_h->{'SignalCustSpecName'}))
                {
                    $dioChannelPushData_h{'DioRbCustSpecName'} = { 'content' => $signal_h->{'SignalCustSpecName'} }
                }

                conf_process::Push(
                    "rba_IoMcuDio",
                    ["Dio"],
                    {
                        'Dio__KEY'  => {'content' => 'Dio'},
                        'DioConfig' => {
                            'DioConfig__KEY' => {'content' => 'DioConfig' . $postBuildCfgID_s},
                            'DioPort'        => {
                                'DioPort__KEY' => {'content' => $rbHwPortShortName_s},
                               # DioPortId will be calculated by the Dio module.
                                'DioRbHwPort'  => {'content' => $rbHwPort_s},
                                'DioChannel'   => \%dioChannelPushData_h,
                                # Push DioChannel__KEY
                                #      DioChannelId (will be calculated by the Dio module)
                                #      DioRbCustSpecName
                                #      DioRbHwPin
                                # from Subhash %dioChannelPushData_h
                            },
                        },
                    },
                    '/AUTOSAR_Dio/EcucModuleDefs'
                );
            }
        }
    }
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToPort: Pushes configuration data to the Port module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToPort
{
    my $nameAction_s  = $_[0];
    my $ecucConfig_ph = $_[1];

    # Check if configuration is available
    if(defined $ecucConfig_ph)
    {
        # Loop over all PostBuild configurations
        foreach my $postBuilCfg_s (sort(keys(%{$ecucConfig_ph})))
        {
            # Get the PostBuild configuration's ID
            my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s,
                                                           $postBuilCfg_s);

            # Extract the hash containing the signals for this postbuild dataset
            my $signals_ph = $ecucConfig_ph->{$postBuilCfg_s};

            # Loop over all signals
            foreach my $signalName_s (sort(keys(%{$signals_ph})))
            {
                # Extract the hash containing one signal
                my $signal_ph = $signals_ph->{$signalName_s};

                my $rbHwPort_s                   = $signal_ph->{'SignalPort'};
                my $rbHwPin_s                    = $signal_ph->{'SignalPin'};
                my $portPinDirection_s           = GetPortPinDirection($signal_ph->{'SignalDirection'});
                my $portPinDirectionChangeable_s = $signal_ph->{'SignalDirectionChangeable'};

                # Determine the PortPinMode parameter for this signal based on direction and bidirectioness
                my $portPinMode_s;
                my $portPinModeBidir_s;
                my @portPinModeList_a;

                # check if port is a number and if add leading zero if neccesarry
                if ($rbHwPort_s =~ m/\d\d?/)
                {
                    $rbHwPort_s = sprintf("%02u", $rbHwPort_s);
                }

                if ($portPinDirection_s eq 'PORT_PIN_DIRECTION_IN')
                {
                    $portPinMode_s      = 'PORT_PIN_MODE_INPUT_DIO';
                    $portPinModeBidir_s = 'PORT_PIN_MODE_OUTPUT_DIO';
                }
                else
                {
                    $portPinMode_s       = 'PORT_PIN_MODE_OUTPUT_DIO';
                    $portPinModeBidir_s  = 'PORT_PIN_MODE_INPUT_DIO';
                }
                push(@portPinModeList_a, {'content' => $portPinMode_s});
                push(@portPinModeList_a, {'content' => $portPinModeBidir_s}) if ($portPinDirectionChangeable_s eq '1');

                # Create hash for mandatory parameters of this signal
                my %pushData_h = (
                    'PortPin__KEY'               => {'content' => $signalName_s},
                    # PortPinRbCharacteristicInput must be set manually in the PORT module.
                    # PortPinRbCharacteristicOutput must be set manually in the PORT module.
                    'PortPinDirection'           => {'content' => $portPinDirection_s},
                    'PortPinDirectionChangeable' => {'content' => $portPinDirectionChangeable_s},
                    # PortPinId will be calculated by the PORT module.
                    'PortPinInitialMode'         => {'content' => $portPinMode_s},
                    # PortPinLevelValue will be set further down in this subroutine
                    'PortPinMode'                => [ @portPinModeList_a ],
                    # PortPinModes will be calculated by the PORT module.
                    # PortPinModeChangeable must be set manually in the PORT module.
                    # PortPinStrength must be set manually in the PORT module.
                    'PortPinRbHwConnector'       => {'content' => 'PORT_' . $rbHwPort_s . '_' . $rbHwPin_s},
                );

                # PortPinLevelValue parameter (optional parameter without default value)
                if ($portPinDirection_s eq 'PORT_PIN_DIRECTION_OUT')
                {
                    if ($signal_ph->{'SignalInitState'} eq 'Active')
                    {
                        $pushData_h{'PortPinLevelValue'}{'content'} = 'PORT_PIN_LEVEL_HIGH';
                    }
                    else
                    {
                        $pushData_h{'PortPinLevelValue'}{'content'} = 'PORT_PIN_LEVEL_LOW';
                    }
                }

                # PortPinRbCustSpecName parameter (optional parameter without default value)
                if (exists($signal_ph->{'SignalCustSpecName'}))
                {
                    $pushData_h{'PortPinRbCustSpecName'} = { 'content' => $signal_ph->{'SignalCustSpecName'} }
                }

                # Forward the signal's configuration
                conf_process::Push(
                    "rba_IoMcuDio",
                    ["Port"],
                    {
                        'Port__KEY'     => {'content' => 'Port'},
                        'PortConfigSet' => {
                            'PortConfigSet__KEY' => {'content' => 'PortConfigSet' . $postBuildCfgID_s},
                            'PortContainer'      => {
                                'PortContainer__KEY' => {'content' => "Port_".$rbHwPort_s},
                                # PortNumberOfPortPins will be calculated by the Port module.
                                'PortPin'            => [\%pushData_h]
                            }
                        }
                    },
                    '/AUTOSAR_Port/EcucModuleDefs'
                );
            }
        }
    }
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
# $_[4]: Reference to (already prepared) hash containing the list of unique signals [IN]
# $_[5]: Reference to (already prepared) hash containing the unique channels from the Dio configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    # Store supplied information
    my $nameAction_s                   = $_[0];
    my $dirSource_s                    = $_[1];
    my $dirDestination_s               = $_[2];
    my $ecucGeneral_ph                 = $_[3];
    my $uniqueSignals_ph               = $_[4];
    my $uniqueDioChannels_ph           = $_[5];
    my $nameTemplateFile_s             = 'rba_IoMcuDio_Cfg.ht';
    my $nameGenFile_s                  = 'rba_IoMcuDio_Cfg.h';
    my $contentsGenFile_s              = '';
    my $generalDefines_s               = '';
    my $signalDefines_s                = '';

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    $contentsGenFile_s = conf_process::GetFileContent('rba_IoMcuDio', $dirSource_s . $nameTemplateFile_s);

    # Fill out the general settings
    $generalDefines_s .= CreateDefine( "RBA_IOMCUDIO_CFG_VERSION_INFO_API", (($ecucGeneral_ph->{'rba_IoMcuDio_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $generalDefines_s .= CreateDefine( "RBA_IOMCUDIO_CFG_DEV_ERROR_DETECT", (($ecucGeneral_ph->{'rba_IoMcuDio_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF'));

    # Fill out the signal related settings
    $signalDefines_s .= CreateDefine( "RBA_IOMCUDIO_PORT_PIN_ID_UNKNOWN", '0xFFFFu');

    # Check if the hashes of the unique signals are available
    if(defined $uniqueSignals_ph && defined $uniqueDioChannels_ph)
    {
        # Calculate the number of Dio channel IDs.
        my $numDioChannels_s = keys(%{$uniqueDioChannels_ph});
        $signalDefines_s .= CreateDefine( "RBA_IOMCUDIO_NR_OF_DIO_CHANNELS", $numDioChannels_s);
        $signalDefines_s .= "\n";

        # Create the IoMcuDio signal IDs
        # Note: These IDs are just reused DioChannelIds from the Dio configuration.
        $signalDefines_s .= <<EOT;
/* MR12 RULE 1.3, 5.2 VIOLATION: Due to naming conventions, the name of the defines could not have less than 63 characters */
EOT
        foreach my $nameDioChannel_s (sort(keys %{$uniqueDioChannels_ph}))
        {
            # Only create IoMcuDio signal IDs for signals in the IoMcuDio configuration
            if(exists $uniqueSignals_ph->{$nameDioChannel_s})
            {
                # Set up the symbolic names
                my $nameIoMcuDioSignalId_s = "rba_IoMcuDioConf_rba_IoMcuDio_SignalDio_" . $nameDioChannel_s;
                my $nameDioChannelId_s     = "DioConf_DioChannel_" . $nameDioChannel_s;
                # Create the define for the IoMcuDio signal ID
                $signalDefines_s .= CreateDefine($nameIoMcuDioSignalId_s, $nameDioChannelId_s);
            }
            else
            {
                # Create no IoMcuDio signal ID
            }
        }
    }
    else
    {
        # Set the number of Dio channel IDs to 1 to provide room for the dummy entry.
        $signalDefines_s .= CreateDefine( "RBA_IOMCUDIO_NR_OF_DIO_CHANNELS", 1);

        # Create no IoMcuDio signal Ids
    }

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOMCUDIO_GENERAL_CONFIG\/>\n/$generalDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOMCUDIO_SIGNAL_CONFIG\/>\n/$signalDefines_s/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) hash containing the list of unique signals [IN]
# $_[4]: Reference to (already prepared) hash containing the unique channels from the Dio configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
    # Store supplied information
    my $nameAction_s                   = $_[0];
    my $dirSource_s                    = $_[1];
    my $dirDestination_s               = $_[2];
    my $uniqueSignals_ph               = $_[3];
    my $uniqueDioChannels_ph           = $_[4];
    my $nameTemplateFile_s             = 'rba_IoMcuDio_Cfg.ct';
    my $nameGenFile_s                  = 'rba_IoMcuDio_Cfg.c';
    my $contentsGenFile_s              = '';
    my $portIDs_s                      = '';

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    $contentsGenFile_s = conf_process::GetFileContent('rba_IoMcuDio', $dirSource_s . $nameTemplateFile_s);

    # Create the code for the array of Port signal IDs
    $portIDs_s .= "// Port signal IDs\n";
    $portIDs_s .= "const Port_PinType rba_IoMcuDio_PortPinId_ca[RBA_IOMCUDIO_NR_OF_DIO_CHANNELS] = \n";
    $portIDs_s .= "{\n";

    # Check if the hashes of the unique signals are available
    if(defined $uniqueSignals_ph && defined $uniqueDioChannels_ph)
    {
        foreach my $nameDioChannel_s (keys %{$uniqueDioChannels_ph})
        {
            if(exists $uniqueSignals_ph->{$nameDioChannel_s})
            {
                $uniqueDioChannels_ph->{$nameDioChannel_s}{'PortPinId'} = "PortConf_PortPin_" . $nameDioChannel_s;
            }
            else
            {
                $uniqueDioChannels_ph->{$nameDioChannel_s}{'PortPinId'} = "RBA_IOMCUDIO_PORT_PIN_ID_UNKNOWN";
            }
        }

        # Create the entries in the array of Port signal IDs
        # Note: These entries must be sorted by their DioChannelId value because during runtime the IoMcuDio code will use
        #       the DioChannelId as the index to this array.
        #       This code only works under the assumption that the Dio generator creates consequtively numbered channel IDs.
        my $oldDioChannelId_s = -1;
        foreach my $nameDioChannel_s (sort{$uniqueDioChannels_ph->{$a}{'DioChannelId'} <=> $uniqueDioChannels_ph->{$b}{'DioChannelId'}}keys(%{$uniqueDioChannels_ph}))
        {
            # Check that the DioChannelIds are consecutively numbered starting with 0.
            if ($uniqueDioChannels_ph->{$nameDioChannel_s}{'DioChannelId'} == $oldDioChannelId_s + 1)
            {
                $portIDs_s .= "    " . $uniqueDioChannels_ph->{$nameDioChannel_s}{'PortPinId'} . ",\n";
                # Save this DioChannelId for the next iteration.
                $oldDioChannelId_s = $uniqueDioChannels_ph->{$nameDioChannel_s}{'DioChannelId'};
            }
            else
            {
                conf_process::Exit("ERROR ($nameAction_s): Found violation of consecutive numbering scheme for DioChannelId between DioChannel $nameDioChannel_s->{$oldDioChannelId_s} and $nameDioChannel_s->{'DioChannelId'}!");
            }
        }
    }
    else
    {
        # Create only one dummy entry
        $portIDs_s .= "    RBA_IOMCUDIO_PORT_PIN_ID_UNKNOWN\n";
    }

    $portIDs_s .= "};\n";

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOMCUDIO_CFG_PORT_ID_LIST\/>\n/$portIDs_s/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#**********************************************************************************************************************
# Helper methods
#**********************************************************************************************************************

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

    return sprintf( "#define %-60s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}

#<RBHead>
#***********************************************************************************************************************
# $History$
#***********************************************************************************************************************
#</RBHead>
