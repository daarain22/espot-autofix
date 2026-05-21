#! /usr/bin/perl -w
#
#######################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#######################################################################################################################
#
####################################################################################################
# Script used to generate configuration files for MCAL rba_IoMcuPwm module:
# - rba_IoMcuPwm_Cfg.h
#
# The script checks if the configuration is valid and forwards signal information to Pwm, Port, rba_Gtm.
#
#
# Author: CDG-SMT/ESS2 - Teckenburg
####################################################################################################

package rba_IoMcuPwm_EcucProc;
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
    my $nameAction_s = 'rba_IoMcuPwm_Forward';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoMcuPwm');

    # Check if IoMcuPwm configuration is available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        my %ecucGeneral_h = GetGeneral($ecuc_ph);
        my $ecucConfig_ph  = GetConfig($nameAction_s, $ecuc_ph);

        # Push data
        ForwardToPwm($nameAction_s, $ecucConfig_ph);
        ForwardToPort($nameAction_s, $ecucConfig_ph);
        ForwardToGtm($nameAction_s, $ecucConfig_ph);

        conf_process::Log("Forwarding data finished.");
    }
    else
    {
        conf_process::Log("No IoMcuPwm configuration present.");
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
    my $nameAction_s = 'rba_IoMcuPwm_Generate';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoMcuPwm');

    # Check if there is rba_IoMcuPwm configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        my %ecucGeneral_h = GetGeneral($ecuc_ph);

        my $uniqueSignals_ph=GetUniquePwmChannels($ecuc_ph);

        # Invoke the actual generator methods
        GenerateCfgH($path_scripts_s, $path_headers_s, \%ecucGeneral_h,$uniqueSignals_ph);

        conf_process::Log("File generation finished.");
    }
    else
    {
        conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
    }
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
    my $ReturnError = '';

    # Get the ECUC values
    if (!defined($ecuc_ph))
    {
        #conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
        $ReturnError .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   No ECU configuration values found!\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
    }

    # Get general information from ECUC values
    my $ecucGeneral_ph = $ecuc_ph->{'rba_IoMcuPwm_General'};
    if (!defined($ecucGeneral_ph))
    {
        #conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
        $ReturnError .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   No general section found in ECU configuration parameters!\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
    }

    # Validate and store the development error detection switch
    my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoMcuPwm_DevErrorDetect'};
    if (!defined($ecucDevErrorDetect_ph))
    {
        #conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
        $ReturnError .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   No development error detection setting found!\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
    }
    $result_h{'rba_IoMcuPwm_DevErrorDetect'} = GetBoolean($ecucDevErrorDetect_ph->{'content'},
                                "ERROR ($nameAction_s): Invalid setting of the development error detection parameter!");

    # Validate and store the IoSigPwm API switch
    my $ecucIoSigPwmApi_ph = $ecucGeneral_ph->{'rba_IoMcuPwm_IoSigPwmApi'};
    my $ecucIoSigPwmApi_s = 1; # default value from ParamDef
    if (defined($ecucIoSigPwmApi_ph))
    {
        $ecucIoSigPwmApi_s = GetBoolean($ecucIoSigPwmApi_ph->{'content'},
                                        "ERROR ($nameAction_s): Invalid setting of the IoSigPwm API parameter!");
    }
    $result_h{'rba_IoMcuPwm_IoSigPwmApi'} = $ecucIoSigPwmApi_s;

    # Validate and store the version info API switch
    my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoMcuPwm_VersionInfoApi'};
    if (!defined($ecucVersionInfoApi_ph))
    {
        #conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
        $ReturnError .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   No version info API setting found!\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
    }
    $result_h{'rba_IoMcuPwm_VersionInfoApi'} = GetBoolean($ecucVersionInfoApi_ph->{'content'},
                                           "ERROR ($nameAction_s): Invalid setting of the version info API parameter!");
    if ($ReturnError)
    {
        conf_process::Exit("$ReturnError");
    }
    else
    {
        # Return result
        return %result_h;
    }
}
#----------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of the PwmConfig configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#
# Returns following hash:
#{
#	ShortName => [
#           {
#               'SignalClass'               => '',
#               'SignalConnector'
#                                           => 'SignalPort' =>'',
#                                           => 'SignalPin'  =>'',
#               'SignalInitDutyCycle'       => '',
#               'SignalInitPeriod'          => '',
#               'SignalClockBase'           => '',
#               'SignalChannelClass'        => '',
#               'SignalMaxPeriod'           => '',
#               'SignalMinPeriod'           => '',
#               'SignalCustSpecName'        => '',
#           }
#   ]
#}
#----------------------------------------------------------------------------------------------------------------------
sub GetConfig
{
    # Store supplied information and declare result hash
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my %result_h;
    my $ReturnError = '';

    # Get general information from ECUC values
    my $ecucConfig_ph = $ecuc_ph->{'rba_IoMcuPwm_ConfigSet'};
    if (!defined($ecucConfig_ph))
    {
        $ReturnError .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   No configuration data set section found in ECU configuration parameters!\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
    }
    # Loop over all available PostBuild configurations
    foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
    {
        my $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_ph->{'rba_IoMcuPwm_ConfigSet__KEY'}{'content'};

        my %signals_h;
        # Loop over all available signal configurations
        foreach my $ecucIoMcuPwmSignal_ph (@{$ecucPostBuildConfig_ph->{'rba_IoMcuPwm_SignalPwm'}})
        {
            # Extract the mandatory parameters from the signal configuration
            my $ecucIoMcuPwm_SignalShortName_s = $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_SignalPwm__KEY'}{'content'};
            my $ecucIoMcuPwm_Connector_pa      = $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_Connector'};
            if (!defined($ecucIoMcuPwm_Connector_pa) || (@{$ecucIoMcuPwm_Connector_pa} == 0))
            {
                $ReturnError .=
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   No connection information found for signal \"$ecucIoMcuPwm_SignalShortName_s\" in".
                "#   data set \"$ecucPbCfg_ShortName_s\"!\n" .
                "#\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
            }
            my @signalConnectors_a;
            my %signalConnector_h;

            # Copy each connection to internal hash
            # Loop over all connections of a signal
            foreach my $ecucIoMcuPwm_Connector_ph (@{$ecucIoMcuPwm_Connector_pa})
            {
                my $ecucIoMcuPwm_Connector_s = $ecucIoMcuPwm_Connector_ph->{'content'};

                # Validate and store connector descriptor name
                # Example for allowed connector names: NO_PORT_PIN
                if (($ecucIoMcuPwm_Connector_s eq 'NO_PORT_PIN'))
                {
                    %signalConnector_h =
                    (
                        'SignalPort'                => $ecucIoMcuPwm_Connector_s,
                        'SignalPin'                 => '0'
                    )
                }
                # Example for allowed connector names: PWM_01_10, PWM_A_09
                elsif ($ecucIoMcuPwm_Connector_s =~ m/PWM\_(\d{2}|[A-Z])_(\d{2})/)
                {
                    %signalConnector_h =
                    (
                        'SignalPort'                => $1,
                        'SignalPin'                 => $2,
                    )
                }
                else
                {
                    $ReturnError .=
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   The connection specification \"$ecucIoMcuPwm_Connector_s\" of signal".
                    "# \"$ecucIoMcuPwm_SignalShortName_s\" in data set \"$ecucPbCfg_ShortName_s\" does not match".
                    "# the pattern for valid connection specifications!\n" .
                    "#\n" .
                    "#   configuration file: FileRef\n" .
                    "#   module description: Module\n" .
                    "#\n";
                }
                push(@signalConnectors_a, \%signalConnector_h);

                # Check whether all connections for a signal specify the same device
                my $ecucSignalDeviceType_s  = GetDeviceType($nameAction_s, $ecucIoMcuPwm_Connector_s);
                if ($ecucSignalDeviceType_s ne GetDeviceType($nameAction_s,
                                                             $ecucIoMcuPwm_Connector_pa->[0]->{'content'}))
                {
                    $ReturnError .=
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   Not all connections configured for signal \"$ecucIoMcuPwm_Connector_s\" in data set".
                    "# \"$ecucPbCfg_ShortName_s\" specify the same device!\n" .
                    "#\n" .
                    "#   configuration file: FileRef\n" .
                    "#   module description: Module\n" .
                    "#\n";
                }
            }
            $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalConnector'} = \@signalConnectors_a;

            # InitDutyCycle
            if (defined ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_InitDutyCycle'}))
            {
                my $pwmInitDutyCycle_s = $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_InitDutyCycle'}{'content'};
                $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalInitDutyCycle'} = $pwmInitDutyCycle_s;
            }
            else
            {
                $ReturnError .=
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   The InitDutyCycle of signal \"$ecucIoMcuPwm_SignalShortName_s\" in data set".
                "# \"$ecucPbCfg_ShortName_s\" is not specified!\n" .
                "#\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
            }

            # InitPeriod
            if (defined ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_InitPeriod'}))
            {
                my $pwmInitPeriod_s = $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_InitPeriod'}{'content'};
                $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalInitPeriod'} = $pwmInitPeriod_s;
            }
            else
            {
                $ReturnError .=
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   The InitPeriod of signal \"$ecucIoMcuPwm_SignalShortName_s\" in data set".
                "# \"$ecucPbCfg_ShortName_s\" is not specified!\n" .
                "#\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
            }

            # Clock Base (optional parameter without default value)
            if (defined ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_ClockBase'}) &&
                (($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_ClockBase'}{'content'} eq 'PWM_TIME') ||
                 ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_ClockBase'}{'content'} eq 'PWM_ANGLE')))
            {
                my $pwmClockBase_s = $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_ClockBase'}{'content'};
                $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalClockBase'} = $pwmClockBase_s;
            }

            # Channel Class
            if (defined ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_ChannelClass'}))
            {
                my $pwmChannelClass_s = $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_ChannelClass'}{'content'};
                if (($pwmChannelClass_s ne 'PWM_VARIABLE_PERIOD') &&
                    ($pwmChannelClass_s ne 'PWM_FIXED_PERIOD')&&
                    ($pwmChannelClass_s ne 'PWM_FIXED_PERIOD_SHIFTED'))
                {
                    $ReturnError .=
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   Invalid setting of the Channel Class of signal \"$ecucIoMcuPwm_SignalShortName_s\"!\n" .
                    "#\n" .
                    "#   configuration file: FileRef\n" .
                    "#   module description: Module\n" .
                    "#\n";
                }
                else
                {
                    $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalChannelClass'} = $pwmChannelClass_s;
                }
            }
            else
            {
                $ReturnError .=
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   The ChannelClass of signal \"$ecucIoMcuPwm_SignalShortName_s\" in data set".
                "# \"$ecucPbCfg_ShortName_s\" is not specified!\n" .
                "#\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
            }

            # Maximum Period (optional parameter without default value)
            if (exists ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_MaxPeriod'}))
            {
                my $pwmMaxPeriod_s = $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_MaxPeriod'}{'content'};
                $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalMaxPeriod'} = $pwmMaxPeriod_s;
            }

            # Minimum Period (optional parameter without default value)
            if (exists ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_MinPeriod'}))
            {
                my $pwmMinPeriod_s = $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_MinPeriod'}{'content'};
                $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalMinPeriod'} = $pwmMinPeriod_s;
            }

            # Output diagnostic current (optional parameter without default value)
            if (defined ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_OutDiagCurrent'}))
            {
                $ReturnError .=
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "# Output diagnostic current is configured for signal \"$ecucIoMcuPwm_SignalShortName_s\" in ".
                "data set \"$ecucPbCfg_ShortName_s\"!\n" .
                "# This needs to be configured only for rba_IoExt-PowerStage signals \n".
                "# configuration file: FileRef\n" .
                "# module description: Module\n" .
                "#\n";
            }

            # Polarity
            if (defined ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_Polarity'}))
            {
                my $pwmPolarity_s = $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_Polarity'}{'content'};
                if( ($pwmPolarity_s ne 'PWM_LOW') && ( $pwmPolarity_s ne 'PWM_HIGH'))
                {
                    $ReturnError .=
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "# Invalid setting for Polarity of signal \"$ecucIoMcuPwm_SignalShortName_s\" in ".
                    "# data set \"$ecucPbCfg_ShortName_s\"!\n" .
                    "#\n" .
                    "# configuration file: FileRef\n" .
                    "# module description: Module\n" .
                    "#\n";
                }
                $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalPolarity'} = $pwmPolarity_s;
            }
            else
            {
                $ReturnError .=
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#   The Polarity of signal \"$ecucIoMcuPwm_SignalShortName_s\" in data set ".
                "# \"$ecucPbCfg_ShortName_s\" is not specified!\n" .
                "#\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
            }

            # Idle State (optional parameter with default value)
            if (defined ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_IdleState'}))
            {
                my $pwmIdleState_s = $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_IdleState'}{'content'};
                if( ($pwmIdleState_s ne 'PWM_LOW') && ( $pwmIdleState_s ne 'PWM_HIGH'))
                {
                    $ReturnError .=
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "# Invalid setting for idlestate of signal \"$ecucIoMcuPwm_SignalShortName_s\" in ".
                    "# data set \"$ecucPbCfg_ShortName_s\"!\n" .
                    "#\n" .
                    "# configuration file: FileRef\n" .
                    "# module description: Module\n" .
                    "#\n";
                }
                $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalIdleState'} = $pwmIdleState_s;
            }
            else
            {
                if ( ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_Polarity'}{'content'}) eq 'PWM_LOW')
                {
                    $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalIdleState'} = 'PWM_HIGH';
                }
                elsif ( ( $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_Polarity'}{'content'}) eq 'PWM_HIGH')
                {
                    $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalIdleState'} = 'PWM_LOW';
                }
            }

            # Edge Notification Callback (optional parameter without default value)
            if (exists ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_Notification'}))
            {
                my $pwmNotification_s = $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_Notification'}{'content'};
                $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalNotification'} = $pwmNotification_s;
            }

            # Add SignalCustSpecName to the signal hash (optional parameter without default value)
            if (exists ($ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_CustSpecName'}))
            {
                my $pwmcustSpecName_s = $ecucIoMcuPwmSignal_ph->{'rba_IoMcuPwm_CustSpecName'}{'content'};
                $signals_h{$ecucIoMcuPwm_SignalShortName_s}{'SignalCustSpecName'} = $pwmcustSpecName_s;
            };

            if (exists($ecucIoMcuPwmSignal_ph->{rba_IoMcuPwm_ShiftContainer}))
            {
                # rba_IoMcuPwm_ShiftIndependentApi parameter (optional parameter without default value)
                if (exists($ecucIoMcuPwmSignal_ph->{rba_IoMcuPwm_ShiftContainer}->{rba_IoMcuPwm_ShiftIndependentApi}))
                {
                    my $ShiftIndependentApi_s = $ecucIoMcuPwmSignal_ph->{rba_IoMcuPwm_ShiftContainer}
                                                                        ->{rba_IoMcuPwm_ShiftIndependentApi}{'content'};
                    $signals_h{$ecucIoMcuPwm_SignalShortName_s}{SignalShiftContainer}{SignalShiftIndependentApi}
                                                                                               = $ShiftIndependentApi_s;
                }
                # rba_IoMcuPwm_ShiftManualStart parameter (optional parameter without default value)
                if (exists($ecucIoMcuPwmSignal_ph->{rba_IoMcuPwm_ShiftContainer}->{rba_IoMcuPwm_ShiftManualStart}))
                {
                    my $ShiftManualStart_s = $ecucIoMcuPwmSignal_ph->{rba_IoMcuPwm_ShiftContainer}
                                                                           ->{rba_IoMcuPwm_ShiftManualStart}{'content'};
                    $signals_h{$ecucIoMcuPwm_SignalShortName_s}{SignalShiftContainer}{SignalShiftManualStart}
                                                                                                  = $ShiftManualStart_s;
                }
                # rba_IoMcuPwm_ShiftMasterChannel parameter (optional parameter without default value)
                if (exists($ecucIoMcuPwmSignal_ph->{rba_IoMcuPwm_ShiftContainer}->{rba_IoMcuPwm_ShiftMasterChannel}))
                {
                    my $ShiftMasterChannel_s = $ecucIoMcuPwmSignal_ph->{rba_IoMcuPwm_ShiftContainer}
                                                                         ->{rba_IoMcuPwm_ShiftMasterChannel}{'content'};
                    $signals_h{$ecucIoMcuPwm_SignalShortName_s}{SignalShiftContainer}{SignalShiftMasterChannel}
                                                                                                = $ShiftMasterChannel_s;
                }
                # rba_IoMcuPwm_ShiftOffset parameter (optional parameter without default value)
                if (exists($ecucIoMcuPwmSignal_ph->{rba_IoMcuPwm_ShiftContainer}->{rba_IoMcuPwm_ShiftOffset}))
                {
                    my $ShiftOffset_s = $ecucIoMcuPwmSignal_ph->{rba_IoMcuPwm_ShiftContainer}
                                                                                ->{rba_IoMcuPwm_ShiftOffset}{'content'};
                    $signals_h{$ecucIoMcuPwm_SignalShortName_s}{SignalShiftContainer}{SignalShiftOffset}
                                                                                                       = $ShiftOffset_s;
                }
                # rba_IoMcuPwm_ShiftSigGroupAlignment parameter (optional parameter without default value)
                if (exists($ecucIoMcuPwmSignal_ph->{rba_IoMcuPwm_ShiftContainer}->{rba_IoMcuPwm_ShiftSigGroupAlignment}))
                {
                    my $ShiftSigGroupAlignment_s = $ecucIoMcuPwmSignal_ph->{rba_IoMcuPwm_ShiftContainer}
                                                                                ->{rba_IoMcuPwm_ShiftSigGroupAlignment}{'content'};
                    $signals_h{$ecucIoMcuPwm_SignalShortName_s}{SignalShiftContainer}{ShiftSigGroupAlignment}
                                                                                                       = $ShiftSigGroupAlignment_s;
                }

            }
            # ToDo Add handling for InitStrategy, MaxLatency, OutMinCurrent and OutProtectStrategy
};

# Add all signals for this PostBuild configuration to the result hash.
# Even empty PostBuild configuration must get an entry in the result hash!
$result_h{$ecucPbCfg_ShortName_s} = \%signals_h;
    };

    if ($ReturnError)
    {
        conf_process::Exit("$ReturnError");
    }
    else
    {
        # Return result
        return (\%result_h);
    }
}

#----------------------------------------------------------------------------------------------------------------------
# GetUniquePwmChannels: Retrieves the unique channels from the Pwm configuration
#
# Parameters:
# $_[0]: Reference to the (complete) Pwm configuration hash [IN]
#
#
# Returns:
# - Hash containing all Pwm channels
#----------------------------------------------------------------------------------------------------------------------
sub GetUniquePwmChannels
{
    # Store supplied information and declare result hash
    my $ecuc_ph      = $_[0];
    my %result_h;

    # Get post-build container from ECUC values
    my $ecucConfig_ph = $ecuc_ph->{'rba_IoMcuPwm_ConfigSet'};

    # Loop over all available PostBuild configurations
    foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
    {
        # Loop over all available PwmPort configurations
        foreach my $ecucPwmPort_ph (@{$ecucPostBuildConfig_ph->{'rba_IoMcuPwm_SignalPwm'}})
        {
            my $ecuc_ShortName_s           = $ecucPwmPort_ph->{'rba_IoMcuPwm_SignalPwm__KEY'}{'content'};
            $result_h{$ecuc_ShortName_s}{'content'} = '';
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
# Input:   rba_IoMcuPwm_ConfigSet_4Cyl    returns   _4Cyl
# Input:   rba_IoMcuPwm_ConfigSet         returns   "" (empty string)
#----------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
    my $nameAction_s  = shift;
    my $DataSetName_s = shift;
    my $PBVar_s;

    if($DataSetName_s =~ /^rba_IoMcuPwm_ConfigSet$/)
    {
        $PBVar_s = "";
    }
    elsif($DataSetName_s =~ /^rba_IoMcuPwm_ConfigSet(_.+)$/)
    {
        $PBVar_s = $1;
    }
    else
    {
        conf_process::Exit( "ERROR ($nameAction_s): $DataSetName_s is not a valid PostBuild configuration name!\n".
                            "Valid names are: rba_IoMcuPwm_ConfigSet or rba_IoMcuPwm_ConfigSet_<PostbuildName>");
    }

    return $PBVar_s;
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardDevInfo: Pushes configuration data to the IoSigPwm module
#----------------------------------------------------------------------------------------------------------------------
sub ForwardDevInfo
{
    # Create initial log entry
    my $nameAction_s = 'rba_IoMcuPwm_ForwardDevInfo';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoMcuPwm');

    # Check if there are configuration values available
    if ( defined $ecuc_ph )
    {
        # Get the ECUC values for this module
        my %general_h = GetGeneral( $ecuc_ph );

      # Check if the IoSigPwm API is enabled
      if ( $general_h{'rba_IoMcuPwm_IoSigPwmApi'} == 1 )
      {

        conf_process::Push(
        "rba_IoMcuPwm",
        ["rba_IoSigPwm"],
        {
            'rba_IoSigPwm__KEY' => {'content' => 'rba_IoSigPwm'},
            'rba_IoSigPwm_Device' => {
                'rba_IoSigPwm_Device__KEY'    => {'content' => 'PWM'},
                'rba_IoSigPwm_DeviceCompName' => {'content' => 'rba_IoMcuPwm'},
                'rba_IoSigPwm_DeviceDescName' => {'content' => 'rba_IoMcuPwm_DeviceInterface_cst'},
                'rba_IoSigPwm_DeviceHeader'   => {'content' => 'rba_IoMcuPwm.h'},
            },
        },
        '/RB/RBA/rba_IoSigPwm/EcucModuleDefs'
    );

	conf_process::Log("Registered rba_IoMcuPwm as PWM device in rba_IoSigPwm.");

       }
    }
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToPwm: Pushes configuration data to the Pwm module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToPwm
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

            # Push forward every PostBuild configuration that you encounter.
            conf_process::Push(
            "rba_IoMcuPwm",
            ["Pwm"],
            {
                'Pwm__KEY'      => {'content' => 'Pwm'},
                'PwmChannelConfigSet' => {
                    'PwmChannelConfigSet__KEY' => {'content' => 'PwmChannelConfigSet'.$postBuildCfgID_s},
                },
            },
            '/AUTOSAR_Pwm/EcucModuleDefs'
            );

            # Extract the hash containing the signals for this postbuild configuration
            my $signals_h = $ecucConfig_ph->{$postBuilCfg_s};

            # Loop over all signals
            foreach my $signalName_s (sort(keys(%{$signals_h})))
            {
                # Extract the hash containing one signal
                my $signal_h = $signals_h->{$signalName_s};
                my $defaultPeriod_s    = $signal_h->{'SignalInitPeriod'};

                # Create hash for mandatory parameters of this signal
                my %pushData_h = (
                'Pwm__KEY'      => {'content' => 'Pwm'},
                'PwmChannelConfigSet' => {
                     'PwmChannelConfigSet__KEY' => {'content' => 'PwmChannelConfigSet'.$postBuildCfgID_s},
                     'PwmChannel'               => {
                         'PwmChannel__KEY'     => {'content' => $signalName_s},
                     },
                },
                );

                # PwmDutycycleDefault (based on optional parameter InitLevel)
                if (exists ($signal_h->{'SignalInitDutyCycle'}))
                {
                    my $defaultDutyCycle_s = $signal_h->{'SignalInitDutyCycle'};
                    $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{'PwmDutycycleDefault'} =
                                                                                      {'content'=> $defaultDutyCycle_s};
                }
                # else: There is no safe default value when the InitDutyCycle is missing.
                #       Therefore do not forward PwmDutycycleDefault.
                #       The Pwm module shall decide what needs to be done.

                # PwmPeriodDefault (based on optional parameter InitLevel)
                if (exists ($signal_h->{'SignalInitPeriod'}))
                {
                    my $defaultPeriod_s = ($signal_h->{'SignalInitPeriod'})/1000000;
                    $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{'PwmPeriodDefault'} =
                                                                                        {'content' => $defaultPeriod_s};
                }
                # else: There is no safe default value when the InitPeriod is missing.
                #       Therefore do not forward PwmPeriodDefault.
                #       The Pwm module shall decide what needs to be done.

                # PwmIdleState
                if (exists ($signal_h->{'SignalIdleState'}))
                {
                    my $pwmIdleState_s = $signal_h->{'SignalIdleState'};
                    $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{'PwmIdleState'} = {'content' => $pwmIdleState_s};
                }

                # PwmPolarity
                if (exists ($signal_h->{'SignalPolarity'}))
                {
                    my $pwmPolarity_s = $signal_h->{'SignalPolarity'};
                    $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{'PwmPolarity'} = {'content' => $pwmPolarity_s};
                }

                # PwmRbTimebase
                if (exists ($signal_h->{'SignalClockBase'}))
                {
                    my $clockBase_s = $signal_h->{'SignalClockBase'};
                    $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{'PwmRbTimebase'} = {'content' => $clockBase_s};

                }

                # PwmChannelClass
                if (exists ($signal_h->{'SignalChannelClass'}))
                {
                    my $channelClass_s = $signal_h->{'SignalChannelClass'};
                    $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{'PwmChannelClass'}=
                                                                                         {'content' => $channelClass_s};
                }

                # PwmRbMaxPeriod
                if (exists ($signal_h->{'SignalMaxPeriod'}))
                {
                    my $maxPeriod_s = ($signal_h->{'SignalMaxPeriod'})/1000000;
                    $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{'PwmRbMaxPeriod'} = {'content' => $maxPeriod_s};
                }

                # PwmRbMinPeriod
                if (exists ($signal_h->{'SignalMinPeriod'}))
                {
                    my $minPeriod_s = ($signal_h->{'SignalMinPeriod'})/1000000;
                    $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{'PwmRbMinPeriod'} = {'content' => $minPeriod_s};
                }

                # PwmNotification
                if (exists ($signal_h->{'SignalNotification'}))
                {
                    my $notification_s = $signal_h->{'SignalNotification'};
                    $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{'PwmNotification'} = {'content' => $notification_s};
                }

                # PwmRbCustSpecName parameter (optional parameter without default value)
                if (exists($signal_h->{'SignalCustSpecName'}))
                {
                    my $CustSpecName_s = $signal_h->{'SignalCustSpecName'};
                    $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{'Pwm0RbCustSpecName'} =
                                                                                         {'content' => $CustSpecName_s};
                }

                # container of Shifted signals (optional parameter without default value)
                if (exists($signal_h->{'SignalShiftContainer'}))
                {

                    # rba_IoMcuPwm_ShiftContainer__KEY parameter (optional parameter without default value)
                    {
                        my $ShiftIndependentApi_s = $signal_h->{SignalShiftContainer}->{SignalShiftIndependentApi};
                        $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{PwmRbShiftContainer}{PwmRbShiftContainer__KEY} =
                                                                                   {'content' => "PwmRbShiftContainer"};
                    }
                    # rba_IoMcuPwm_ShiftIndependentApi parameter (optional parameter without default value)
                    if (exists($signal_h->{SignalShiftContainer}->{SignalShiftIndependentApi}))
                    {
                        my $ShiftIndependentApi_s = $signal_h->{SignalShiftContainer}->{SignalShiftIndependentApi};
                        $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{PwmRbShiftContainer}{PwmRbShiftIndependentApi} =
                                                                                  {'content' => $ShiftIndependentApi_s};
                    }
                    # rba_IoMcuPwm_ShiftManualStart parameter (optional parameter without default value)
                    if (exists($signal_h->{SignalShiftContainer}->{SignalShiftManualStart}))
                    {
                        my $ShiftManualStart_s = $signal_h->{SignalShiftContainer}->{SignalShiftManualStart};
                        $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{PwmRbShiftContainer}{PwmRbShiftManualStart} =
                                                                                     {'content' => $ShiftManualStart_s};
                    }
                    # rba_IoMcuPwm_ShiftMasterChannel parameter (optional parameter without default value)
                    if (exists($signal_h->{SignalShiftContainer}->{SignalShiftMasterChannel}))
                    {
                        my $ShiftMasterChannel_s = $signal_h->{SignalShiftContainer}->{SignalShiftMasterChannel};
                        $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{PwmRbShiftContainer}{PwmRbShiftMasterChannel} =
                                                                                   {'content' => $ShiftMasterChannel_s};
                    }
                    # rba_IoMcuPwm_ShiftOffset parameter (optional parameter without default value)
                    if (exists($signal_h->{SignalShiftContainer}->{SignalShiftOffset}))
                    {
                        my $ShiftOffset_s = $signal_h->{SignalShiftContainer}->{SignalShiftOffset};
                        $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{PwmRbShiftContainer}{PwmRbShiftOffset} =
                                                                                          {'content' => $ShiftOffset_s};
                    }
                    # rba_IoMcuPwm_ShiftSigGroupAlignment parameter (optional parameter without default value)
                    if (exists($signal_h->{SignalShiftContainer}->{ShiftSigGroupAlignment}))
                    {
                        my $ShiftSigGroupAlignment_s = $signal_h->{SignalShiftContainer}->{ShiftSigGroupAlignment};
                        $pushData_h{'PwmChannelConfigSet'}{'PwmChannel'}{PwmRbShiftContainer}{PwmRbShiftSigGroupAlignment} =
                                                                                          {'content' => $ShiftSigGroupAlignment_s};
                    }

                }

                # Forward the signal's configuration
                conf_process::Push("rba_IoMcuPwm",
                                   ["Pwm"],
                                   [\%pushData_h],
                                   '/AUTOSAR_Pwm/EcucModuleDefs'
                                   );
            }
        }
    }
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToPort: Pushes configuration data to the Pwm module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToPort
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
            my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s,$postBuilCfg_s);

            # Push forward every PostBuild configuration that you encounter.
            conf_process::Push(
            "rba_IoMcuPwm",
            ["Port"],
            {
                 'Port__KEY'     => {'content' => 'Port'},
                 'PortConfigSet' =>
                 {
                      'PortConfigSet__KEY' => {'content' => 'PortConfigSet'.$postBuildCfgID_s},
                 },
            },
            '/AUTOSAR_Port/EcucModuleDefs'
            );

            # Extract the hash containing the signals for this postbuild dataset
            my $signals_h = $ecucConfig_ph->{$postBuilCfg_s};

            # Loop over all signals
            foreach my $signalName_s (sort(keys(%{$signals_h})))
            {
                # Extract the hash containing one signal
                my $signal_h = $signals_h->{$signalName_s};
                # Extract the array containing all Connector strings for this signal
                my $signalConnectors_pa = $signal_h->{'SignalConnector'};


                foreach my $signalConnector_ph (@{$signalConnectors_pa})
                {
                    my $rbHwPort_s = $signalConnector_ph->{'SignalPort'};
                    my $rbHwPin_s  = $signalConnector_ph->{'SignalPin'};

                    if (($rbHwPort_s ne 'NO_PORT_PIN'))
                    {
                        # Create hash for mandatory parameters of this signal
                        my %pushData_h = (
                            'Port__KEY'     => {'content' => 'Port'},
                            'PortConfigSet' => {
                                'PortConfigSet__KEY' => {'content' => 'PortConfigSet'.$postBuildCfgID_s},
                                'PortContainer'      => {
                                    'PortContainer__KEY' => {'content' => "Port_".$rbHwPort_s},
                                    # PortNumberOfPortPins will be calculated by the Port module.
                                    'PortPin'            => {
                                        # new syntax for more than one output connection
                                        'PortPin__KEY'   => {'content'
                                                         => "${signalName_s}_P${rbHwPort_s}_" . int($rbHwPin_s)},
                                        # PortPinRbCharacteristicInput must be set manually in the PORT module.
                                        # PortPinRbCharacteristicOutput must be set manually in the PORT module.
                                        'PortPinDirection'           => {'content' => 'PORT_PIN_DIRECTION_OUT'},
                                        'PortPinDirectionChangeable' => {'content' => 'false'},
                                # 'PortPinInitialMode'  will be pushed by Gtm 'PORT_PIN_MODE_OUTPUT_GTM'}
                                # 'PortPinMode'         will be pushed by Gtm ['PORT_PIN_MODE_OUTPUT_GTM'} ]
                                # because for JDP this is required  PORT_PIN_MODE_OUTPUT_MSCR${numMscr_s}_SSS4
                                # PortPinModes will be calculated by the PORT module.
                                # PortPinModeChangeable must be set manually in the PORT module.
                                # PortPinStrength must be set manually in the PORT module.
                                        'PortPinRbHwConnector'       => {'content'
                                                                     => 'PORT_' . $rbHwPort_s . '_' . $rbHwPin_s},
                                    }
                                }
                            }
                        );

                        # PortPinLevelValue (based on optional parameter SignalIdleState)
                        if (exists ($signal_h->{'SignalIdleState'}))
                        {
                            if(($signal_h->{'SignalIdleState'})eq 'PWM_LOW')
                            {
                                $pushData_h{'PortConfigSet'}{'PortContainer'}{'PortPin'}{'PortPinLevelValue'} =
                                                                                     {'content' =>'PORT_PIN_LEVEL_LOW'};
                            }
                            elsif(($signal_h->{'SignalIdleState'})eq 'PWM_HIGH')
                            {
                                $pushData_h{'PortConfigSet'}{'PortContainer'}{'PortPin'}{'PortPinLevelValue'} =
                                                                                    {'content' =>'PORT_PIN_LEVEL_HIGH'};
                            }
                        }
#todo: One push per config set
                        conf_process::Push("rba_IoMcuPwm",
                                           ["Port"],
                                           [\%pushData_h],
                                           '/AUTOSAR_Port/EcucModuleDefs'
                        );
                    }
                }
	        }
        }
	}
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToGtm: Pushes configuration data to the rba_Gtm module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToGtm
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
            my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s, $postBuilCfg_s);

            # Push forward every PostBuild configuration that you encounter.
            conf_process::Push(
            "rba_IoMcuPwm",
            ["rba_Gtm"],
            {
                 'rba_Gtm__KEY'  => {'content' => 'rba_Gtm'},
                 'rba_Gtm_Config' => {
                     'rba_Gtm_Config__KEY' => {'content' => 'rba_Gtm_Config'.$postBuildCfgID_s},
                 },
            },
            '/RB/RBA/rba_Gtm/EcucModuleDefs'
            );

            # Extract the hash containing the signals for this postbuild dataset
            my $signals_h = $ecucConfig_ph->{$postBuilCfg_s};

            # Loop over all signals
            foreach my $signalName_s (sort(keys(%{$signals_h})))
            {
                # Extract the hash containing one signal
                my $signal_h = $signals_h->{$signalName_s};
                # Extract the array containing all Connector strings for this signal
                my $signalConnectors_pa = $signal_h->{'SignalConnector'};
                my @connectors_a;
                foreach my $signalConnector_ph (@{$signalConnectors_pa})
                {
                    my $rbHwPort_s = $signalConnector_ph->{'SignalPort'};
                    my $rbHwPin_s  = $signalConnector_ph->{'SignalPin'};
                    push(@connectors_a, {'content' => 'PORT_' . $rbHwPort_s . '_' . $rbHwPin_s});
                }

                my $rbHwPort_s = $signalConnectors_pa->[0]->{'SignalPort'};
                if(($rbHwPort_s ne 'NO_PORT_PIN'))
                {
                        # Create hash for mandatory parameters of this signal
                    my %pushData_h =
                    (
                            'rba_Gtm__KEY'  => {'content' => 'rba_Gtm'},
                        'rba_Gtm_Config' =>
                        {
                                'rba_Gtm_Config__KEY' => {'content' => 'rba_Gtm_Config'.$postBuildCfgID_s},
                            'rba_Gtm_Tom'         =>
                            {
                                    'rba_Gtm_Tom__KEY' => {'content' => $signalName_s},
                                'rba_Gtm_Tom_5_OutpConn' => \@connectors_a
                                    }
                                }
                        );
# TODO: collect all signals and push only once, for ForwardToPort, ForwardToPwm also
                    conf_process::Push("rba_IoMcuPwm",
                                       ["rba_Gtm"],
                                       [\%pushData_h],
                                       '/RB/RBA/rba_Gtm/EcucModuleDefs'
                                       );
                }
            }
        }
    }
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
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $ecucGeneral_ph                 = $_[2];
    my $uniqueSignals_ph               = $_[3];
    my $nameAction_s 			       = (caller(1))[3] . "->" . (caller(0))[3];
    my $nameTemplateFile_s             = 'rba_IoMcuPwm_Cfg.ht';
    my $nameGenFile_s                  = 'rba_IoMcuPwm_Cfg.h';
    my $contentsGenFile_s              = '';
    my $generalDefines_s               = '';

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or
                          conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
        # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Fill out the Pwm_General setting
    $generalDefines_s .= CreateDefine( "RBA_IOMCUPWM_CFG_VERSION_INFO_API",
                                     (($ecucGeneral_ph->{'rba_IoMcuPwm_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $generalDefines_s .= CreateDefine( "RBA_IOMCUPWM_CFG_DEV_ERROR_DETECT",
                                     (($ecucGeneral_ph->{'rba_IoMcuPwm_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF'));

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOMCUPWM_GENERAL_CONFIG\/>/$generalDefines_s/;

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoMcuPwm');

    # Get general information from ECUC values
    my $ecucConfig_ph = $ecuc_ph->{'rba_IoMcuPwm_ConfigSet'};

    my $xPwmSigDefine_s .= "";   # To Define List of all Pwm signal Ids
    my $xPwmSigName_c=0;
    my $xPwmSigDefineDum_s .= "\n//To be removed after PWM MCAL Generates Channel id's\n";
                                                                            # To Define List of all Temp_Pwm signal Ids

    $xPwmSigName_c=0;
    foreach my $ecucIoMcuPwmSignal_ph (keys %{$uniqueSignals_ph})
    {
        # Only create IoMcuPwm signal IDs for signals in the IoMcuPwm configuration
        if(exists $uniqueSignals_ph->{$ecucIoMcuPwmSignal_ph})
        {
            my $idPwmSignal_s = sprintf("rba_IoMcuPwmConf_rba_IoMcuPwm_SignalPwm_%s",$ecucIoMcuPwmSignal_ph);
            $xPwmSigDefine_s  .= sprintf("#define %-60s PwmConf_PwmChannel_%s\n",$idPwmSignal_s,$ecucIoMcuPwmSignal_ph);
            $xPwmSigDefineDum_s  .= sprintf("#define PwmConf_PwmChannel_%-20s    %s\n",
                                            $ecucIoMcuPwmSignal_ph,$xPwmSigName_c);
            $xPwmSigName_c ++;
        }
    }
#    $xPwmSigDefine_s .=$xPwmSigDefineDum_s;

       # Insert the generated configuration into template
       $contentsGenFile_s =~ s/<\/RBA_IOMCUPWM_SIGID_DEFINE\/>/$xPwmSigDefine_s/;

       # Write the filled out template to the output file
       conf_process::Log("Writing generated file \"$nameGenFile_s\".");
       conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#**********************************************************************************************************************
# Helper methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GetBoolean: Converts a boolean parameter value (as stored in the arxml file) into the corresponding numeric value
#
# Parameters:
# $_[0]: Boolean parameter value as stored in arxml file [IN]
# $_[1]: Error message if conversion failed [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetBoolean
{
    # Store supplied information
    my $ecucBooleanValue_s = $_[0];
    my $strErrorMessage_s  = $_[1];

    # Validate supplied parameter value and convert into numeric value
    my $result_s = 0;
    if (($ecucBooleanValue_s eq 'true') || ($ecucBooleanValue_s eq '1'))
    {
        $result_s = 1;
    }
    elsif (($ecucBooleanValue_s eq 'false') || ($ecucBooleanValue_s eq '0'))
    {
        $result_s = 0;
    }
    else
    {
        conf_process::Exit($strErrorMessage_s);
    }
    return $result_s;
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

    return sprintf( "#define %-30s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# GetDeviceType: Extracts the device type from a given ConnectedTo string.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: ConnectedTo string [IN]
#
# Example:
# Input:   "PWM_10_10"
# Returns: "PWM"
#----------------------------------------------------------------------------------------------------------------------
sub GetDeviceType
{
    my $nameAction_s   = $_[0];
    my $connectedTo_s  = $_[1];
    my $device_s;

    if (($connectedTo_s eq 'NO_PORT_PIN'))
    {
        $device_s = $connectedTo_s;
    }
    else
    {
        $connectedTo_s =~ m/(^[A-Z][A-Z,a-z,0-9]*?)_.*/;

        if(!defined $1)
        {
            conf_process::Exit("ERROR ($nameAction_s): $connectedTo_s is not a valid device type string!");
        }

        $device_s = $1;
    }

    return $device_s;
}

#######################################################################################################################
##################################################  Helper methods ####################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    # ToDo since BCT dos not print the path to file where the error occured
    # it might be usefull to have the full path available here
    #use File::Basename;
    # return name of component file
    #return basename(__FILE__)
    return __FILE__;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}
