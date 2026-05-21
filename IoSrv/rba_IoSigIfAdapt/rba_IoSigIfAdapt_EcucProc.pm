#/*<RBHead>
# *********************************************************************************************************************
# *                                                                                                                   *
# *                                             ROBERT BOSCH GMBH                                                     *
# *                                                 STUTTGART                                                         *
# *                                                                                                                   *
# *                                 Alle Rechte vorbehalten - All rights reserved                                     *
# *                                                                                                                   *
# *********************************************************************************************************************
# *
# *    __   __   ___  ___
# *   /_ / /  / /__  /    /__/
# *  /__/ /__/ __ / /__  /  /
# *
# *
# *********************************************************************************************************************
# *    Administrative Information (automatically filled in by eASEE)                                                  *
# *********************************************************************************************************************
# *
# * $Filename__:$
# *
# * $Author____:$
# *
# * $Function__:$
# *
# *********************************************************************************************************************
# * $Domain____:$
# * $User______:$
# * $Date______:$
# * $Class_____:$
# * $Name______:$
# * $Variant___:$
# * $Revision__:$
# * $Type______:$
# * $State_____:$
# *
# *********************************************************************************************************************
# * List Of Changes
# *
# * $History$
# *
# *
# *********************************************************************************************************************
#</RBHead>*/

package rba_IoSigIfAdapt_EcucProc;
use strict;
use conf_process;

#**********************************************************************************************************************
# Register methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# Register: Called by the configuration framework to register legacy components (eg. DIO, HBR, PWMIN, PWMOUT)
#
# Parameters: None
#----------------------------------------------------------------------------------------------------------------------
sub Register
{

}

#**********************************************************************************************************************
# Forwarder methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to trigger forwarding of configuration parameters
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
    # Store supplied information
    my $dirSources_s = $_[1][0];
    my $dirHeaders_s = $_[1][1];
    my $dirScripts_s = $_[2];

    require $dirScripts_s . "rba_IoSigIfAdapt_IcuMok.pm";

    # Create initial log entry
    my $nameAction_s = 'rba_IoSigIfAdapt_Forward';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Forward data
    ForwardDio($nameAction_s);
    ForwardHbr($nameAction_s);
    ForwardObs($nameAction_s);
    ForwardPwm($nameAction_s);
    ForwardAdc($nameAction_s);

    conf_process::Log("Forwarding finished.");

    # Create final log entry
    conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardDio: Pushes DIO signal information from MEDC17 configuration to CUBAS IoSrv layer
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardDio
{
    # Store supplied information
    my $nameAction_s    = $_[0];

    # Get the ECUC values for this module
    my $ecucDio_ph = conf_process::Pop('DIO');

    # Check if there are configuration values available
    if(defined $ecucDio_ph)
    {
        my $ecucGeneral_ph = GetGeneral($nameAction_s, $ecucDio_ph);
        my $ecucSignals_ph = GetConfigDio($nameAction_s, $ecucDio_ph, $ecucGeneral_ph);

        my @ecucSignalRequests_a  = ();
        # Loop over all signal requests and store the signal configuration in the array of push data
        foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'DIO_SIGNAL_REQUEST'}})))
        {
            my $ecucDirection = $ecucSignals_ph->{'DIO_SIGNAL_REQUEST'}{$nameSignal_s}{'DIO_DIR'};
            my $direction_s;
            my $directionChangeable_s;
            # Convert MEDC17 direction information to CUBAS direction information
            if ( $ecucDirection eq 'IN' )
            {
                $direction_s           = 'Input';
                $directionChangeable_s = 'false';
            }
            elsif( $ecucDirection eq 'OUT' )
            {
                $direction_s           = 'Output';
                $directionChangeable_s = 'false';
            }
            elsif( $ecucDirection eq 'BIDIR_IN' )
            {
                $direction_s           = 'Input';
                $directionChangeable_s = 'true';
            }
            elsif( $ecucDirection eq 'BIDIR_OUT' )
            {
                $direction_s           = 'Output';
                $directionChangeable_s = 'true';
            }
            else
            {
                conf_process::Exit("ERROR ($nameAction_s): Unknown direction value $ecucDirection in signal $nameSignal_s!");
            };

            my %ecucSignalPushData_h = (
                'rba_IoSigDio_SignalRequest__KEY'   => { 'content' => $nameSignal_s },
                'rba_IoSigDio_1Direction'           => { 'content' => $direction_s },
                'rba_IoSigDio_1DirectionChangeable' => { 'content' => $directionChangeable_s },
            );

            push(@ecucSignalRequests_a, \%ecucSignalPushData_h);
        }

        my %pushData_h = (
            'rba_IoSigDio__KEY' => {'content' => 'rba_IoSigDio'},
            'rba_IoSigDio_SignalRequest' => \@ecucSignalRequests_a
        );

        # Forward data
        conf_process::Push(
            'rba_IoSigIfAdapt',
            ['rba_IoSigDio'],
            [\%pushData_h],
            '/RB/RBA/rba_IoSigDio/EcucModuleDefs'
        );
    }
    else
    {
        conf_process::Log("Found empty DIO configuration -> suppressing forwarding");
    }

    # Create final log entry
    conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardHbr: Pushes HBR signal information from MEDC17 configuration to CUBAS IoSrv layer
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardHbr
{
    # Store supplied information
    my $nameAction_s    = $_[0];

    # Get the ECUC values for this module
    my $ecucHbr_ph = conf_process::Pop('HBR');

    # Check if there are configuration values available
    if(defined $ecucHbr_ph)
    {
        my $ecucGeneral_ph = GetGeneral($nameAction_s, $ecucHbr_ph);
        my $ecucSignals_ph = GetConfigHbr($nameAction_s, $ecucHbr_ph, $ecucGeneral_ph);

        my @ecucSignalRequests_a  = ();
        # Loop over all signal requests and store the signal configuration in the array of push data
        foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'HBR_SIGNAL_REQUEST'}})))
        {
            my $signalRequest_ph = $ecucSignals_ph->{'HBR_SIGNAL_REQUEST'}{$nameSignal_s};

            my %ecucSignalPushData_h = (
                'rba_IoSigHbr_SignalRequest__KEY'   => { 'content' => $nameSignal_s }
            );

            if (exists $signalRequest_ph->{'HBR_INIT_DTYCYC'})
            {
                $ecucSignalPushData_h{'rba_IoSigHbr_InitDutyCycle'} = {'content' => $signalRequest_ph->{'HBR_INIT_DTYCYC'}};
                $ecucSignalPushData_h{'rba_IoSigHbr_InitDirection'} = {'content' => 'Forward'};
            }

            if (exists $signalRequest_ph->{'HBR_INIT_PERIOD'})
            {
                $ecucSignalPushData_h{'rba_IoSigHbr_InitPeriod'} = {'content' => $signalRequest_ph->{'HBR_INIT_PERIOD'}};
            }
            if (exists $signalRequest_ph->{'HBR_INIT_PERIOD'})
            {
                $ecucSignalPushData_h{'rba_IoSigHbr_InitPeriod'} = {'content' => $signalRequest_ph->{'HBR_INIT_PERIOD'}};
            }

            if (exists $signalRequest_ph->{'HBR_MAX_PERIOD'})
            {
                $ecucSignalPushData_h{'rba_IoSigHbr_MaxPeriod'} = {'content' => $signalRequest_ph->{'HBR_MAX_PERIOD'}};
            }

            if (exists $signalRequest_ph->{'HBR_MIN_PERIOD'})
            {
                $ecucSignalPushData_h{'rba_IoSigHbr_MinPeriod'} = {'content' => $signalRequest_ph->{'HBR_MIN_PERIOD'}};
            }

            if (exists $signalRequest_ph->{'HBR_SIGNAL_INVERT'})
            {
                $ecucSignalPushData_h{'rba_IoSigHbr_InvertDutyCycle'} = {'content' => $signalRequest_ph->{'HBR_SIGNAL_INVERT'}};
            }

            if (exists $signalRequest_ph->{'HBR_SIGNAL_REVERSE'})
            {
                $ecucSignalPushData_h{'rba_IoSigHbr_InvertDirection'} = {'content' => $signalRequest_ph->{'HBR_SIGNAL_REVERSE'}};
            }

            push(@ecucSignalRequests_a, \%ecucSignalPushData_h);
        }

        my %pushData_h = (
            'rba_IoSigHbr__KEY' => {'content' => 'rba_IoSigHbr'},
            'rba_IoSigHbr_SignalRequest' => \@ecucSignalRequests_a
        );

        # Forward data
        conf_process::Push(
            'rba_IoSigIfAdapt',
            ['rba_IoSigHbr'],
            [\%pushData_h],
            '/RB/RBA/rba_IoSigHbr/EcucModuleDefs'
        );
    }
    else
    {
        conf_process::Log("Found empty HBR configuration -> suppressing forwarding");
    }

    # Create final log entry
    conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardObs: Pushes OBS signal information from MEDC17 configuration to CUBAS IoSrv layer
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardObs
{
    # Store supplied information
    my $nameAction_s    = $_[0];

    # Get the ECUC values for this module
    my $ecucObs_ph = conf_process::Pop('OBS');

    # Check if there are configuration values available
    if(defined $ecucObs_ph)
    {
        my $ecucSignals_ph = GetConfigObs($nameAction_s, $ecucObs_ph);

        my @ecucSignalRequests_a  = ();
        # Loop over all signals and store the signal configuration in the array of push data
        foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'OBS_SIGNAL'}})))
        {
            my $ecucPhysUnit_s = $ecucSignals_ph->{'OBS_SIGNAL'}{$nameSignal_s}{'OBS_S_PHYS_UNIT'};
            my $physUnit_s;
            # Convert MEDC17 physical unit information to CUBAS physical unit information
            if ( $ecucPhysUnit_s eq 'Pressure' )
            {
                $physUnit_s = 'Pres';
            }
            elsif( $ecucPhysUnit_s eq 'Temperature' )
            {
                $physUnit_s = 'Temp';
            }
            else
            {
                conf_process::Exit("ERROR ($nameAction_s): Unknown physical unit value $ecucPhysUnit_s in signal $nameSignal_s!");
            };

            my %ecucSignalPushData_h = (
                'rba_IoSigObs_SignalRequest__KEY' => { 'content' => $nameSignal_s },
                'rba_IoSigObs_PhysUnit'           => { 'content' => $physUnit_s }
            );

            push(@ecucSignalRequests_a, \%ecucSignalPushData_h);
        }

        my %pushData_h = (
            'rba_IoSigObs__KEY'          => {'content' => 'rba_IoSigObs'},
            'rba_IoSigObs_SignalRequest' => \@ecucSignalRequests_a
        );

        # Forward data
        conf_process::Push(
            'rba_IoSigIfAdapt',
            ['rba_IoSigObs'],
            [\%pushData_h],
            '/RB/RBA/rba_IoSigObs/EcucModuleDefs'
        );
    }
    else
    {
        conf_process::Log("Found empty OBS configuration -> suppressing forwarding");
    }

    # Create final log entry
    conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardPwm: Pushes PWM signal information from MEDC17 configuration to CUBAS IoSrv layer
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardPwm
{
    # Store supplied information
    my $nameAction_s    = $_[0];

    # Get the ECUC values for this module
    my $ecucPwmOut_ph = conf_process::Pop('PWMOUT');

    # Check if there are configuration values available
    if(defined $ecucPwmOut_ph)
    {
        my $ecucGeneral_ph = GetGeneral($nameAction_s, $ecucPwmOut_ph);
        my $ecucSignals_ph = GetConfigPwmOut($nameAction_s, $ecucPwmOut_ph, $ecucGeneral_ph);

        my @ecucSignalRequests_a  = ();
        # Loop over all signal requests and store the signal configuration in the array of push data
        foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'PWMOUTREQUEST'}})))
        {
            my $signalRequest_ph = $ecucSignals_ph->{'PWMOUTREQUEST'}{$nameSignal_s};

            my %ecucSignalPushData_h = (
                'rba_IoSigPwm_SignalRequest__KEY'   => { 'content' => $nameSignal_s }
            );

            if (exists $signalRequest_ph->{'PWMOUTDUTY'})
            {
                $ecucSignalPushData_h{'rba_IoSigPwm_InitDutyCycle'} = {'content' => $signalRequest_ph->{'PWMOUTDUTY'}};
            }

            if (exists $signalRequest_ph->{'PWMOUTPERIOD'})
            {
                # Take the requested initial period duration and forward it.
                # Note: Based in the PWMOUT request information we can not know whether this initial period duration encodes
                #       a time based (unit microseconds) or angle based (unit degree) value!
                my $initPeriod_s = $signalRequest_ph->{'PWMOUTPERIOD'};
                $ecucSignalPushData_h{'rba_IoSigPwm_InitPeriod'} = {'content' => $initPeriod_s};
            }

            push(@ecucSignalRequests_a, \%ecucSignalPushData_h);
        }

        my %pushData_h = (
            'rba_IoSigPwm__KEY' => {'content' => 'rba_IoSigPwm'},
            'rba_IoSigPwm_SignalRequest' => \@ecucSignalRequests_a
        );

        # Forward data
        conf_process::Push(
            'rba_IoSigIfAdapt',
            ['rba_IoSigPwm'],
            [\%pushData_h],
            '/RB/RBA/rba_IoSigPwm/EcucModuleDefs'
        );
    }
    else
    {
        conf_process::Log("Found empty PWMOUT configuration -> suppressing forwarding");
    }

    # Get the ECUC values for this module
    my $ecucPwmIn_ph = conf_process::Pop('PWMIN');

    # Check if there are configuration values available
    if(defined $ecucPwmIn_ph)
    {
        my $ecucGeneral_ph = GetGeneral($nameAction_s, $ecucPwmIn_ph);
        my $ecucSignals_ph = GetConfigPwmIn($nameAction_s, $ecucPwmIn_ph, $ecucGeneral_ph);

        my @ecucSignalRequests_a  = ();
        # Loop over all signal requests and store the signal configuration in the array of push data
        foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'PWMIN_SIGNAL_REQUEST'}})))
        {
            my $signalRequest_ph = $ecucSignals_ph->{'PWMIN_SIGNAL_REQUEST'}{$nameSignal_s};

            my %ecucSignalPushData_h = (
                'rba_IoSigIcu_SignalRequest__KEY' => { 'content' => $nameSignal_s }
            );

            if (exists $signalRequest_ph->{'PWMIN_INVERTED'})
            {
                my $inverted_s = ($signalRequest_ph->{'PWMIN_INVERTED'} eq 'yes') ? 'ICU_FALLING_EDGE' : 'ICU_RISING_EDGE';
                $ecucSignalPushData_h{'rba_IoSigIcu_DefaultStartEdge'} = {'content' => $inverted_s};
            }

            if (exists $signalRequest_ph->{'PWMIN_MAXPERIOD'})
            {
                $ecucSignalPushData_h{'rba_IoSigIcu_MaxPeriod'} = {'content' => $signalRequest_ph->{'PWMIN_MAXPERIOD'}};
            }

            if (exists $signalRequest_ph->{'PWMIN_MINPERIOD'})
            {
                $ecucSignalPushData_h{'rba_IoSigIcu_MinPeriod'} = {'content' => $signalRequest_ph->{'PWMIN_MINPERIOD'}};
            }

            push(@ecucSignalRequests_a, \%ecucSignalPushData_h);
        }

        my %pushData_h = (
            'rba_IoSigIcu__KEY' => {'content' => 'rba_IoSigIcu'},
            'rba_IoSigIcu_SignalRequest' => \@ecucSignalRequests_a
        );

        # Forward data
        conf_process::Push(
            'rba_IoSigIfAdapt',
            ['rba_IoSigIcu'],
            [\%pushData_h],
            '/RB/RBA/rba_IoSigIcu/EcucModuleDefs'
        );
    }
    else
    {
        conf_process::Log("Found empty PWMIN configuration -> suppressing forwarding");
    }

    # Create final log entry
    conf_process::Log("");
}




#----------------------------------------------------------------------------------------------------------------------
# ForwardAdc: Pushes PWM signal information from MEDC17 configuration to CUBAS IoSrv layer
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardAdc
{
    # Store supplied information
    my $nameAction_s    = $_[0];
    # Get the ECUC values for this module
    my $ecucAdc_ph = conf_process::Pop('ADC');
    # Check if there are configuration values available
    if(defined $ecucAdc_ph)
    {
        my $ecucGeneral_ph = GetGeneral($nameAction_s, $ecucAdc_ph);
        my $ecucSignals_ph = GetConfigAdc($nameAction_s, $ecucAdc_ph, $ecucGeneral_ph);
        my @ecucSignalRequests_a  = ();
        # Loop over all signal requests and store the signal configuration in the array of push data
        foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'ADC_SIGNAL_REQUEST'}})))
        {
            my $signalRequest_ph = $ecucSignals_ph->{'ADC_SIGNAL_REQUEST'}{$nameSignal_s};
            # ADC Signal Request
            my %ecucSignalrequestPushData_h = (
                'rba_IoSigAdc_SignalRequest__KEY'   => { 'content' => $nameSignal_s }
            );

            if (exists $signalRequest_ph->{'Callbackfunction'})
            {
                $ecucSignalrequestPushData_h{'rba_IoSigAdc_2CallbackFunctionName'} = {'content' =>
                    $signalRequest_ph->{'Callbackfunction'}};
            }

            if (exists $signalRequest_ph->{'Quantization'})
            {
                $ecucSignalrequestPushData_h{'rba_IoSigAdc_3Quantisation'} = {'content' =>
                     $signalRequest_ph->{'Quantization'}};
            }

            if (exists $signalRequest_ph->{'Reference_Voltage'})
            {
                $ecucSignalrequestPushData_h{'rba_IoSigAdc_7ReferenceVoltage'} = {'content' =>
                    $signalRequest_ph->{'Reference_Voltage'}};
            }
            if (exists $signalRequest_ph->{'Resolution'})
            {
                my $resolutionDummy_s = $signalRequest_ph->{'Resolution'};
                $resolutionDummy_s =~ s/(\d+)/res$1/;
                $ecucSignalrequestPushData_h{'rba_IoSigAdc_4Resolution'} = $resolutionDummy_s;
            }

            if (exists $signalRequest_ph->{'Routing_Factor'})
            {
                $ecucSignalrequestPushData_h{'rba_IoSigAdc_6RoutingFactor'} = {'content' =>
                     $signalRequest_ph->{'Routing_Factor'}};
            }

            if (exists $signalRequest_ph->{'Trigger_type'})
            {
                $ecucSignalrequestPushData_h{'rba_IoSigAdc_1TriggerSource'} = {'content' =>
                    $signalRequest_ph->{'Trigger_type'}};
            }
            push(@ecucSignalRequests_a, \%ecucSignalrequestPushData_h);
        }

        my %pushData_h = ( 'rba_IoSigAdc__KEY' => {'content' => 'rba_IoSigAdc'},
                           'rba_IoSigAdc_SignalRequest' => \@ecucSignalRequests_a,
                          );
        # Forward data
        conf_process::Push(
            'rba_IoSigIfAdapt',
            ['rba_IoSigAdc'],
            [\%pushData_h],
            '/RB/RBA/rba_IoSigAdc/EcucModuleDefs'
        );
    }
    else
    {
        conf_process::Log("Found empty ADC configuration -> suppressing forwarding");
    }
    # Create final log entry
    conf_process::Log("");
}


#**********************************************************************************************************************
# Generator methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate
{
    my $dirSources_s   = $_[1][0];
    my $dirHeaders_s   = $_[1][1];
    my $path_reports_s = $_[1][6];
    my $path_dumps_s   = $_[1][7];
    my $dirScripts_s   = $_[2];

    require $dirScripts_s . "rba_IoSigIfAdapt_IcuMok.pm";
    require $dirScripts_s . "rba_IoSigIfAdapt_Stm.pm";

    # Create initial log entry
    my $nameAction_s = 'rba_IoSigIfAdapt_Generate';
    conf_process::Log("Starting action \"$nameAction_s\".");

    rba_IoSigIfAdapt_IcuMok::Generate(@_);
    rba_IoSigIfAdapt_Stm::Generate(@_);

    #------------------------------------------------------------------------------------------------------------------
    # Adapter
    #------------------------------------------------------------------------------------------------------------------
    # Invoke generator method
    GenerateCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s);

    #------------------------------------------------------------------------------------------------------------------
    # Adc
    #------------------------------------------------------------------------------------------------------------------
    # Get the ECUC values for this module
    my $ecucAdc_ph = conf_process::Pop('ADC');
    my $ecucAdcConfig_ph;

    # Check if there are configuration values available
    if(defined $ecucAdc_ph)
    {
        # Get the ECUC values for this signal class
        $ecucAdcConfig_ph->{'General'} = GetGeneral($nameAction_s, $ecucAdc_ph);
        $ecucAdcConfig_ph->{'Signals'} = GetConfigAdc($nameAction_s, $ecucAdc_ph,
                                                                         $ecucAdcConfig_ph->{'General'});
    }

    # Invoke the actual generator methods
       GenerateAdcCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucAdcConfig_ph);
        conf_process::Log("File generation finished.");


    #------------------------------------------------------------------------------------------------------------------
    # DIO
    #------------------------------------------------------------------------------------------------------------------
    # Get the ECUC values for this module
    my $ecucDio_ph = conf_process::Pop('DIO');
    my $ecucDioConfig_ph;

    # Check if there are configuration values available
    if(defined $ecucDio_ph)
    {
        # Get the ECUC values for this signal class
        $ecucDioConfig_ph->{'General'} = GetGeneral($nameAction_s, $ecucDio_ph);
        $ecucDioConfig_ph->{'Signals'} = GetConfigDio($nameAction_s, $ecucDio_ph, $ecucDioConfig_ph->{'General'});
    }

    # Invoke the actual generator methods
    GenerateDioCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucDioConfig_ph);
    conf_process::Log("File generation finished.");

    #------------------------------------------------------------------------------------------------------------------
    # FSC
    #------------------------------------------------------------------------------------------------------------------
    # Get the ECUC values for this module
    my $ecucFsc_ph = conf_process::Pop('rba_IoSigFsc');

    # Generate CfgH and H for FSC
    GenerateFscCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucFsc_ph);
    GenerateFscH   ($nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucFsc_ph);
    conf_process::Log("File generation finished for Fsc.");

    #------------------------------------------------------------------------------------------------------------------
    # HBR
    #------------------------------------------------------------------------------------------------------------------
    # Get the ECUC values for this module
    my $ecucHbr_ph = conf_process::Pop('HBR');
    my $ecucHbrConfig_ph;

    # Check if there are configuration values available
    if(defined $ecucHbr_ph)
    {
        # Get the ECUC values for this signal class
        $ecucHbrConfig_ph->{'General'} = GetGeneral($nameAction_s, $ecucHbr_ph);
        $ecucHbrConfig_ph->{'Signals'} = GetConfigHbr($nameAction_s, $ecucHbr_ph, $ecucHbrConfig_ph->{'General'});
    }

    # Invoke the actual generator methods
    GenerateHbrCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucHbrConfig_ph);
    GenerateHbrH($nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucHbrConfig_ph);
    conf_process::Log("File generation finished.");

    #------------------------------------------------------------------------------------------------------------------
    # LSM
    #------------------------------------------------------------------------------------------------------------------
    # Invoke the actual generator methods
    GenerateLsmH($nameAction_s, $dirScripts_s, $dirHeaders_s);

    #------------------------------------------------------------------------------------------------------------------
    # OBS
    #------------------------------------------------------------------------------------------------------------------
    # Get the ECUC values for this module
    my $ecucObs_ph = conf_process::Pop('OBS');
    my $ecucObsConfig_ph;

    # Check if there are configuration values available
    if(defined $ecucObs_ph)
    {
        # Get the ECUC values for this signal class
        $ecucObsConfig_ph->{'Signals'} = GetConfigObs($nameAction_s, $ecucObs_ph);
    }

    # Invoke the actual generator methods
    GenerateObsCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucObsConfig_ph);
    GenerateObsH($nameAction_s, $dirScripts_s, $dirHeaders_s);
    conf_process::Log("File generation finished.");

    #------------------------------------------------------------------------------------------------------------------
    # PWMOUT
    #------------------------------------------------------------------------------------------------------------------
    # Get the ECUC values for this module
    my $ecucPwmOut_ph = conf_process::Pop('PWMOUT');
    my $ecucPwmOutConfig_ph;

    # Check if there are configuration values available
    if(defined $ecucPwmOut_ph)
    {
        # First get the ECUC values for rba_IoSigPwm
        my $ecucSignalRequests_pa = conf_process::Pop('rba_IoSigPwm');
        # Calculate hash of signal requests in the configuration of rba_IoSigPwm
        my %ecucSignalRequests_h = GetHashFromKeyedArray($nameAction_s,
                                                         $ecucSignalRequests_pa->{'rba_IoSigPwm_SignalRequest'},
                                                         'rba_IoSigPwm_SignalRequest',
                                                         'rba_IoSigPwm_SignalRequest__KEY');
        # Loop over all signal requests in rba_IoSigPwm and store their signal IDs in the internal hash
        foreach my $ecucArrayInstance_ph (@{$ecucSignalRequests_pa->{'rba_IoSigPwm_ConfigSet'}})
        {
            foreach my $ecucArrayInstanceSignal_ph(@{$ecucArrayInstance_ph->{'rba_IoSigPwm_Signal'}})
            {
                my $ecuPwmSignalId_s=$ecucArrayInstanceSignal_ph->{'rba_IoSigPwm_SignalId'}{content};
                if(defined ($ecuPwmSignalId_s))
                {
                    my $SignalIdCount_s=0;
                    my $SignalName_s=$ecucArrayInstanceSignal_ph->{'rba_IoSigPwm_Signal__KEY'}{content};
                    foreach my $ecucPwmOut_ddph (@{$ecucPwmOut_ph->{'PWMOUTREQUEST'}})
                    {
                        my $SignalNamePwmout_s=$ecucPwmOut_ddph->{'PWMOUTSIGNALNAME'}{content};
                        if($SignalNamePwmout_s eq $SignalName_s)
                        {
                            $ecucPwmOut_ph->{'PWMOUTREQUEST'}[$SignalIdCount_s]->{'PWMSIGNALID'}={'content' => $ecuPwmSignalId_s};
                        }
                        $SignalIdCount_s++;
                    }
                }
            }
        }
        # Now loop again over all signal requests in rba_IoSigPwm
        foreach my $nameSignal_s (sort(keys(%ecucSignalRequests_h)))
        {
          # Verify that all requested signal properties are identically configured in all data sets
          my $ecucInitPeriodReq_ph = $ecucSignalRequests_h{$nameSignal_s}->{'rba_IoSigPwm_InitPeriod'};
          if (defined($ecucInitPeriodReq_ph))
          {
            foreach my $ecucSignalRequest_ph (@{$ecucPwmOut_ph->{'PWMOUTREQUEST'}})
            {
              my $ecucSignalName_s = $ecucSignalRequest_ph->{'PWMOUTSIGNALNAME'}{'content'};
              if($ecucSignalName_s eq $nameSignal_s)
              {
                $ecucSignalRequest_ph->{'PWMOUTPERIOD'}{'content'}=$ecucInitPeriodReq_ph->{'content'};
              }
            }
          }
        }

        # Get the ECUC values for this signal class
        $ecucPwmOutConfig_ph->{'General'} = GetGeneral($nameAction_s, $ecucPwmOut_ph);
        $ecucPwmOutConfig_ph->{'Signals'} = GetConfigPwmOut($nameAction_s, $ecucPwmOut_ph,
                                                                           $ecucPwmOutConfig_ph->{'General'});
    }

    # Invoke the actual generator methods
    GeneratePwmOutCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucPwmOutConfig_ph);
    GeneratePwmOutCfgC($nameAction_s, $dirScripts_s, $dirSources_s, $ecucPwmOutConfig_ph);
    conf_process::Log("File generation finished.");

    #------------------------------------------------------------------------------------------------------------------
    # PWMIN
    #------------------------------------------------------------------------------------------------------------------
    # Get the ECUC values for this module
    my $ecucPwmIn_ph = conf_process::Pop('PWMIN');
    my $ecucPwmInConfig_ph;

    # Check if there are configuration values available
    if(defined $ecucPwmIn_ph)
    {
        # Get the ECUC values for this signal class
        $ecucPwmInConfig_ph->{'General'} = GetGeneral($nameAction_s, $ecucPwmIn_ph);
        $ecucPwmInConfig_ph->{'Signals'} = GetConfigPwmIn($nameAction_s, $ecucPwmIn_ph,
                                                                         $ecucPwmInConfig_ph->{'General'});
    }

    # Invoke the actual generator methods
    GeneratePwmInCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $ecucPwmInConfig_ph);
    conf_process::Log("File generation finished.");


    #------------------------------------------------------------------------------------------------------------------
    # PWR
    #------------------------------------------------------------------------------------------------------------------
    # Invoke the actual generator methods
    GeneratePwrH($nameAction_s, $dirScripts_s, $dirHeaders_s);


    # Create final log entry
    conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];


    #..................................................................................................................
    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Cfg.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);

    # Currently no configuration is done here, keep this function for future uses

    #..................................................................................................................
    # Write the template to the output file
    my $nameGenFile_s = 'rba_IoSigIfAdapt_Cfg.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateDioCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateDioCfgH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $config_ph        = $_[3];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Cfg_Dio.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);

    # Check if the integrator has cleared the DIO configuration
    if (!defined $config_ph)
    {
        $contentsGenFile_s  = "#ifndef RBA_IOSIGIFADAPT_CFG_DIO_H\n";
        $contentsGenFile_s .= "#define RBA_IOSIGIFADAPT_CFG_DIO_H\n";
        # Replace the content of the template with just one line for the switch to deactivate the module's code
        $contentsGenFile_s .= sprintf("#define %-40s %s\n",
                                     'RBA_IOSIGIFADAPT_CFG_DIO_ACTIVE',
                                     'STD_OFF');
        $contentsGenFile_s .= "#endif\n";
    }
    else
    {
        # Fill out the RBA_IOSIGIFADAPT_CFG_GENERAL section
        my $generalDefines_s = sprintf("#define %-40s %s\n",
                                       'RBA_IOSIGIFADAPT_CFG_DIO_ACTIVE',
                                       'STD_ON');
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_GENERAL\/>\n/$generalDefines_s/;

        # Fill out the RBA_IOSIGIFADAPT_CFG_SIGNAL_NAMES section
        my $codeSignalNameDefines_s = '';
        my $ecucSignals_ph          = $config_ph->{'Signals'};

        foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'DIO_SIGNAL_REQUEST'}})))
        {
            # Create the define that associates this legacy signals ID with the signal ID provided by rba_IoSigDio
            $codeSignalNameDefines_s .= sprintf("#define %-40s %s\n",
                                                $nameSignal_s,
                                                'rba_IoSigDioConf_rba_IoSigDio_Signal_'.$nameSignal_s);
        }
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_SIGNAL_NAMES\/>\n/$codeSignalNameDefines_s/;
    }

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigIfAdapt_Cfg_Dio.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateFscCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action                              [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file             [IN]
# $_[3]: Ecuc values                                              [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateFscCfgH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $ecucValues_ph    = $_[3];

    ###################################################################################################################
    # Set a general switch whether the fsc legacy interface is available
    ###################################################################################################################

    my $fscActiveDefine_s = "#define RBA_IOSIGIFADAPT_FSC_CFG_MODULE_ACTIVE ";
    if( defined( $ecucValues_ph ) )
    {
        $fscActiveDefine_s .= "STD_ON";
    }
    else
    {
        $fscActiveDefine_s .= "STD_OFF";
    }

    # Extract the ecuc values hash reference for each subcomponent
    my @pushedSubcmps_a = ();
    my $subkey_s        = 'rba_IoSigFsc_Subcmp__KEY';
    if( defined( $ecucValues_ph->{rba_IoSigFsc_Subcmp} ) )
    {
        @pushedSubcmps_a = @{ $ecucValues_ph->{rba_IoSigFsc_Subcmp} };
        @pushedSubcmps_a = sort({ $a->{$subkey_s}->{content} cmp $b->{$subkey_s}->{content} }  @pushedSubcmps_a);
    }

    # Signal hash table starts with 0 entries
    my $signals_ph = {};

    # iterate over the pushes of all subcomponents
    foreach my $ecucValuesSubcmp_ph (@pushedSubcmps_a)
    {
        ###############################################################################################################
        # Get all pushed signals
        ###############################################################################################################

        my @pushedSignals_a = ();
        if( defined( $ecucValuesSubcmp_ph->{rba_IoSigFsc_Signal} ) )
        {
            @pushedSignals_a = @{$ecucValuesSubcmp_ph->{rba_IoSigFsc_Signal}};
            @pushedSignals_a = sort(
                { $a->{rba_IoSigFsc_Signal__KEY}->{content} cmp $b->{rba_IoSigFsc_Signal__KEY}->{content} }
                @pushedSignals_a
            );
        }



        ###############################################################################################################
        # Denote all pushed signals in a hash table in order to unify the signal names
        # by mapping them to the same key, for example the ACT signal is pushed several times from different modules
        ###############################################################################################################

        foreach my $pushedSignal_ph (@pushedSignals_a)
        {
            # If an alias was defined use the alias
            if(defined( $pushedSignal_ph->{rba_IoSigFsc_SignalAlias} ))
            {
                my $alias_s = $pushedSignal_ph->{rba_IoSigFsc_SignalAlias}->{content};
                $alias_s    =~ s/^RBA_IOSIGFSC_//i;

                # The new NR_DEVICES signal does not belong to a specific subcomponent
                # Therefore it is mapped to FSCHAL
                $alias_s = 'FSCHAL_NR_DEVICES' if($alias_s eq 'NR_DEVICES');

                $signals_ph->{$alias_s} = $pushedSignal_ph->{rba_IoSigFsc_SignalAlias}->{content};
            }
            # If not, directly use the signal name pushed by the subcomponent
            else
            {
                $signals_ph->{ $pushedSignal_ph->{rba_IoSigFsc_Signal__KEY}->{content} } =
                    'RBA_IOSIGFSC_' . $pushedSignal_ph->{rba_IoSigFsc_Signal__KEY}->{content};
            }
        }
    }

    # Get the signals
    # Make sure they are sorted because the order must the same like in the signal typedef of rba_IoSigFsc
    my @keys_a = sort( { _expand($a) cmp _expand($b) } keys(%$signals_ph));

    # If no signals are defined, define a dummy signal to handle the NULL configuration
    if(0 == @keys_a)
    {
        $signals_ph->{ 'SIGNAL_TEN__NO_SIGNALS' } = '0';
    }

    # Generate the code for the signal typedef
    my $typedef_s = "typedef enum\n{";
    map({ $typedef_s .= sprintf("\n    %-50s = %s,", $_, $signals_ph->{$_}); }  @keys_a);
    $typedef_s =~ s/,$//;
    $typedef_s .= "\n} Fsc_Signal_t;";

    # Fill out template for the typedefs
    my $legacyTmpl_s = $dirSource_s      . 'rba_IoSigIfAdapt_Cfg_Fsc.ht';
    my $legacyGen_s  = $dirDestination_s . 'rba_IoSigIfAdapt_Cfg_Fsc.h';
    conf_process::Log("Loading template file '$legacyTmpl_s'.");
    my $contentsCfgFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $legacyTmpl_s);

    $contentsCfgFile_s =~ s~</RBA_IOSIGIFADAPT_CFG_GENERAL/>~$fscActiveDefine_s~;
    $contentsCfgFile_s =~ s~</RBA_IOSIGIFADAPT_CFG_SIGNAL_NAMES/>~$typedef_s~;

    conf_process::Log("Writing generated file '$legacyGen_s'.");
    conf_process::GenerateFile($legacyGen_s, $contentsCfgFile_s);
}

# Helper function for a correct sorting of fsc signals
sub _expand
{
    my $string_s = $_[0];

    # Modifier g: process all numbers not only 1
    # Modifier e: execute sprintf("%05d", $1) as perl code before substitution
    $string_s =~ s{(\d+)}{sprintf("%05d", $1)}eg;

    return($string_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateFscH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action                               [IN]
# $_[1]: Source directory of the template file for this generator  [IN]
# $_[2]: Destination directory for the generated file              [IN]
# $_[3]: Reference to (already prepared) configuration information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateFscH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $ecucValues_ph    = $_[3];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Fsc.ht';
    conf_process::Log("Loading template file '$nameTemplateFile_s'.");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);

    # Check if the integrator has cleared the FSC configuration
    if (!defined $ecucValues_ph)
    {
        # Make sure the generated file is empty
        $contentsGenFile_s = "\n";
    }

    # Write the filled out template to the output file
    my $nameGenFile_s = 'fsc.h';
    conf_process::Log("Writing generated file '$nameGenFile_s'.");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateHbrCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateHbrCfgH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $config_ph        = $_[3];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Cfg_Hbr.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);

    # Check if the integrator has cleared the HBR configuration
    if (!defined $config_ph)
    {
        $contentsGenFile_s  = "#ifndef RBA_IOSIGIFADAPT_CFG_HBR_H\n";
        $contentsGenFile_s .= "#define RBA_IOSIGIFADAPT_CFG_HBR_H\n";
        # Replace the content of the template with just one line for the switch to deactivate the module's code
        $contentsGenFile_s .= sprintf("#define %-40s %s\n",
                                     'RBA_IOSIGIFADAPT_CFG_HBR_ACTIVE',
                                     'STD_OFF');
        $contentsGenFile_s .= "#endif\n";
    }
    else
    {
        # Fill out the RBA_IOSIGIFADAPT_CFG_GENERAL section
        my $generalDefines_s = sprintf("#define %-40s %s\n",
                                       'RBA_IOSIGIFADAPT_CFG_HBR_ACTIVE',
                                       'STD_ON');
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_GENERAL\/>\n/$generalDefines_s/;

        # Fill out the RBA_IOSIGIFADAPT_CFG_SIGNAL_NAMES section
        my $codeSignalNameDefines_s = '';
        my $ecucSignals_ph          = $config_ph->{'Signals'};

        foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'HBR_SIGNAL_REQUEST'}})))
        {
            # Create the define that associates this legacy signals ID with the signal ID provided by rba_IoSigHbr
            $codeSignalNameDefines_s .= sprintf("#define %-40s %s\n",
                                                $nameSignal_s,
                                                'rba_IoSigHbrConf_rba_IoSigHbr_Signal_'.$nameSignal_s);
        }
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_SIGNAL_NAMES\/>\n/$codeSignalNameDefines_s/;
    }

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigIfAdapt_Cfg_Hbr.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateHbrH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateHbrH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $config_ph        = $_[3];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Hbr.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);

    # Check if the integrator has cleared the HBR configuration
    if (!defined $config_ph)
    {
        # Make sure the generated file is empty
        $contentsGenFile_s = "\n";
    }

    # Write the filled out template to the output file
    my $nameGenFile_s = 'hbr.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateLsmH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateLsmH
{
    # Store supplied information
    my $nameAction_s      = $_[0];
    my $dirSource_s       = $_[1];
    my $dirDestination_s  = $_[2];
    my $contentsGenFile_s = "";

    my $ioExtCj135_ph = conf_process::Pop("rba_IoExtCj135");

    if(defined $ioExtCj135_ph)
    {
        # Load the template file
        my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Lsm.ht';
        conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
        $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);
    }
    else
    {
        $contentsGenFile_s  = "#ifndef RBA_IOSIGIFADAPT_LSM_H\n";
        $contentsGenFile_s .= "#define RBA_IOSIGIFADAPT_LSM_H\n";
        $contentsGenFile_s .= "/* This define switches off all the Cj135 adapter. */\n\n".
                              "#define RBA_IOEXTCJ135_ADAPT_OFF\n";
        $contentsGenFile_s .= "#endif\n";
    }

    # Write the filled out template to the output file
    my $nameGenFile_s = 'lsm.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateObsCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateObsCfgH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $config_ph        = $_[3];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Cfg_Obs.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);

    # Check if the integrator has cleared the OBS configuration
    if (!defined $config_ph)
    {
        $contentsGenFile_s  = "#ifndef RBA_IOSIGIFADAPT_CFG_OBS_H\n";
        $contentsGenFile_s .= "#define RBA_IOSIGIFADAPT_CFG_OBS_H\n";
        # Replace the content of the template with just one line for the switch to deactivate the module's code
        $contentsGenFile_s .= sprintf("#define %-40s %s\n",
                                      'RBA_IOSIGIFADAPT_CFG_OBS_ACTIVE',
                                      'STD_OFF');
        $contentsGenFile_s .= "#endif\n";
    }
    else
    {
        # Fill out the RBA_IOSIGIFADAPT_CFG_GENERAL section
        my $generalDefines_s = sprintf("#define %-40s %s\n",
                                    'RBA_IOSIGIFADAPT_CFG_OBS_ACTIVE',
                                    'STD_ON');
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_GENERAL\/>\n/$generalDefines_s/;

        # Fill out the RBA_IOSIGIFADAPT_CFG_SIGNAL_NAMES section
        my $codeSignalNameDefines_s = "";
        my $ecucSignals_ph          = $config_ph->{'Signals'};

        foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'OBS_SIGNAL'}})))
        {
            # Create the define that associates this legacy signals ID with the signal ID provided by rba_IoSigObs
            $codeSignalNameDefines_s .= sprintf("#define %-40s %s\n",
                                                $nameSignal_s,
                                                'rba_IoSigObsConf_rba_IoSigObs_Signal_'.$nameSignal_s);
        }
        if( $codeSignalNameDefines_s eq "" )
        {
            $codeSignalNameDefines_s = "/* no signals configured inside OBS-Configuration */";
        }
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_SIGNAL_NAMES\/>\n/$codeSignalNameDefines_s/;
    }

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigIfAdapt_Cfg_Obs.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateObsH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateObsH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Obs.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);

    # Write the template to the output file
    my $nameGenFile_s = 'obs.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateAdcCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateAdcCfgH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $config_ph        = $_[3];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Cfg_Adc.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);

    # Check if the integrator has cleared the Adc configuration
    if (!defined $config_ph)
    {
        $contentsGenFile_s  = "#ifndef RBA_IOSIGIFADAPT_CFG_ADC_H\n";
        $contentsGenFile_s .= "#define RBA_IOSIGIFADAPT_CFG_ADC_H\n";
        # Replace the content of the template with just one line for the switch to deactivate the module's code
        $contentsGenFile_s .= sprintf("#define %-40s %s\n",
                                     'RBA_IOSIGIFADAPT_CFG_ADC_ACTIVE',
                                     'STD_OFF');
        $contentsGenFile_s .= "#endif\n";
    }
    else
    {
        # Fill out the RBA_IOSIGIFADAPT_CFG_GENERAL section
        my $generalDefines_s = sprintf("#define %-40s %s\n",
                                       'RBA_IOSIGIFADAPT_CFG_ADC_ACTIVE',
                                       'STD_ON');
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_GENERAL\/>\n/$generalDefines_s/;

        # Fill out the RBA_IOSIGIFADAPT_CFG_SIGNAL_NAMES section
        my $codeSignalNameDefines_s = '';
        my $ecucSignals_ph          = $config_ph->{'Signals'};

        foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'ADC_SIGNAL_REQUEST'}})))
        {
            # Create the define that associates this legacy signals ID with the signal ID provided by rba_IoSigAdc
            $codeSignalNameDefines_s .= sprintf("#define %-40s %s\n",
                                                $nameSignal_s,
                                                'rba_IoSigAdcConf_rba_IoSigAdc_Signal_'.$nameSignal_s);
        }
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_SIGNAL_NAMES\/>\n/$codeSignalNameDefines_s/;
    }

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigIfAdapt_Cfg_Adc.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePwmInCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePwmInCfgH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $config_ph        = $_[3];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Cfg_PwmIn.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);

    # Check if the integrator has cleared the PWMIN configuration
    if (!defined $config_ph)
    {
        # Replace the content of the template with just one line for the switch to deactivate the module's code
        $contentsGenFile_s  = "#ifndef RBA_IOSIGIFADAPT_CFG_PWMIN_H\n";
        $contentsGenFile_s .= "#define RBA_IOSIGIFADAPT_CFG_PWMIN_H\n";
        $contentsGenFile_s .= sprintf("#define %-40s %s\n",
                                     'RBA_IOSIGIFADAPT_CFG_PWMIN_ACTIVE',
                                     'STD_OFF');
        $contentsGenFile_s .= "#endif\n";
    }
    else
    {
        # Fill out the RBA_IOSIGIFADAPT_CFG_GENERAL section
        my $generalDefines_s = sprintf("#define %-40s %s\n",
                                       'RBA_IOSIGIFADAPT_CFG_PWMIN_ACTIVE',
                                       'STD_ON');
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_GENERAL\/>\n/$generalDefines_s/;

        # Fill out the RBA_IOSIGIFADAPT_CFG_SIGNAL_NAMES section
        my $codeSignalNameDefines_s = '';
        my $ecucSignals_ph          = $config_ph->{'Signals'};

        foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'PWMIN_SIGNAL_REQUEST'}})))
        {
            # Create the define that associates this legacy signals ID with the signal ID provided by rba_IoSigPwm
            $codeSignalNameDefines_s .= sprintf("#define %-40s %s\n",
                                                $nameSignal_s,
                                                'rba_IoSigIcuConf_rba_IoSigIcu_Signal_'.$nameSignal_s);
        }
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_SIGNAL_NAMES\/>\n/$codeSignalNameDefines_s/;
    }

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigIfAdapt_Cfg_PwmIn.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePwmOutCfgC: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePwmOutCfgC
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $config_ph        = $_[3];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Cfg_PwmOut.ct';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);

    # Check if the integrator has cleared the PWMOUT configuration
    if (!defined $config_ph)
    {
        # Make sure the generated file is empty
        $contentsGenFile_s = "\n";
    }
    else
    {
        # Fill out the RBA_IOSIGIFADAPT_CFG_APPAR section
        my $codeSignalNameDefines_s =  CreateApparStructC($nameAction_s, $config_ph->{'Signals'});
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_APPAR_STRUCTURE\/>\n/$codeSignalNameDefines_s/;
    }

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigIfAdapt_Cfg_PwmOut.c';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}
#----------------------------------------------------------------------------------------------------------------------
# GeneratePwmOutCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePwmOutCfgH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $config_ph        = $_[3];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Cfg_PwmOut.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);

    # Check if the integrator has cleared the PWMOUT configuration
    if (!defined $config_ph)
    {
        $contentsGenFile_s  = "#ifndef RBA_IOSIGIFADAPT_CFG_PWMOUT_H\n";
        $contentsGenFile_s .= "#define RBA_IOSIGIFADAPT_CFG_PWMOUT_H\n";
        # Replace the content of the template with just one line for the switch to deactivate the module's code
        $contentsGenFile_s .= sprintf("#define %-40s %s\n",
                                     'RBA_IOSIGIFADAPT_CFG_PWMOUT_ACTIVE',
                                     'STD_OFF');
        $contentsGenFile_s .= "#endif\n";    }
    else
    {
        # Fill out the RBA_IOSIGIFADAPT_CFG_GENERAL section
        my $generalDefines_s = sprintf("#define %-40s %s\n",
                                       'RBA_IOSIGIFADAPT_CFG_PWMOUT_ACTIVE',
                                       'STD_ON');
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_GENERAL\/>\n/$generalDefines_s/;

        # Fill out the RBA_IOSIGIFADAPT_CFG_APPAR section
        my %codeAppar_h = CreateApparStructH($nameAction_s, $config_ph->{'Signals'});

        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_SIGNAL_NAMES\/>\n/$codeAppar_h{'nameCalSignalName'}/;
        $contentsGenFile_s =~ s/<\/RBA_IOSIGIFADAPT_CFG_APPAR_STRUCTURE\/>\n/$codeAppar_h{'nameCalSignalExtern'}/;
    }

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigIfAdapt_Cfg_PwmOut.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePwrH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePwrH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIfAdapt_Pwr.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIfAdapt', $dirSource_s . $nameTemplateFile_s);

    # Write the template to the output file
    my $nameGenFile_s = 'pwr.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#**********************************************************************************************************************
# Helper methods
#**********************************************************************************************************************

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
    my %result_h;

    # Get the ECUC values
    if (!defined($ecuc_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
    }

    # Get general information from ECUC values
    my $ecucGeneral_ph = $ecuc_ph->{'RBA_IOSIGIFADAPT_GENERAL'};
    if (!defined($ecucGeneral_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
    }

    # Validate and store the signal request handling switch
    my $ecucRequestHandling_ph = $ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'};
    if (!defined($ecucRequestHandling_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No signal request handling setting found!");
    }
    my $ecucRequestHandling_s = $ecucRequestHandling_ph->{'content'};
    if (($ecucRequestHandling_s ne 'STRICT') && ($ecucRequestHandling_s ne 'RELAXED'))
    {
        conf_process::Exit("ERROR ($nameAction_s): Invalid setting of the signal request handling parameter!");
    }
    $result_h{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} = $ecucRequestHandling_s;

    return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetConfigDio: Extracts the signal configuration and stores them in an internal hash
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetConfigDio
{
    # Store supplied information
    my $nameAction_s   = $_[0];
    my $ecuc_ph        = $_[1];
    my $ecucGeneral_ph = $_[2];
    my %result_h;

    my %signalRequests_h;
    # Loop over all available signal requests
    foreach my $ecucSignalRequest_ph (@{$ecuc_ph->{'DIO_SIGNAL_REQUEST'}})
    {
        my $ecucSignalName_s = $ecucSignalRequest_ph->{'DIO_SIGNAL_NAME'}{'content'};

        # Store the DIO_DIR parameter
        $signalRequests_h{$ecucSignalName_s}{'DIO_DIR'} = $ecucSignalRequest_ph->{'DIO_DIR'}{'content'};

        # Validate the DIO_CALIBRATION parameter (optional parameter)
        if (defined($ecucSignalRequest_ph->{'DIO_CALIBRATION'}))
        {
            my $ecucCalibration_s = $ecucSignalRequest_ph->{'DIO_CALIBRATION'}->{'content'};
            # The DIO_CALIBRATION parameter may only be set to NO because the IoStack provides no calibration support.
            if ($ecucCalibration_s ne 'NO')
            {
                ReportError($nameAction_s,
                            "Found unsupported value \"$ecucCalibration_s\" for parameter DIO_CALIBRATION in signal \"$ecucSignalName_s\"!",
                            ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
            }
        }

        # Check if the unsupported DIO_INIT parameter has been set (optional parameter)
        if (defined($ecucSignalRequest_ph->{'DIO_INIT'}))
        {
            ReportError($nameAction_s,
                        "Found unsupported parameter DIO_INIT in signal \"$ecucSignalName_s\"!",
                        ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
        }

        # Check if the unsupported DIO_SIGNAL_LOCATION parameter has been set (optional parameter)
        if (defined($ecucSignalRequest_ph->{'DIO_SIGNAL_LOCATION'}))
        {
            ReportError($nameAction_s,
                        "Found unsupported parameter DIO_SIGNAL_LOCATION in signal \"$ecucSignalName_s\"!",
                        ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
        }

        # Check if the unsupported DIO_ALIAS_SIGNAL container has been set (optional container)
        if (defined($ecucSignalRequest_ph->{'DIO_ALIAS_SIGNAL'}))
        {
            ReportError($nameAction_s,
                        "Found unsupported parameter DIO_ALIAS_SIGNAL in signal \"$ecucSignalName_s\"!",
                        ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
        }
    }

    # Add the validated signal requests to the result hash
    $result_h{'DIO_SIGNAL_REQUEST'} = \%signalRequests_h;

    return (\%result_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GetConfigHbr: Extracts the signal configuration and stores them in an internal hash
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetConfigHbr
{
    # Store supplied information
    my $nameAction_s   = $_[0];
    my $ecuc_ph        = $_[1];
    my $ecucGeneral_ph = $_[2];
    my %result_h;

    my %signalRequests_h;
    # Loop over all available signal requests
    foreach my $ecucSignalRequest_ph (@{$ecuc_ph->{'HBR_SIGNAL_REQUEST'}})
    {
        my $ecucSignalName_s = $ecucSignalRequest_ph->{'HBR_SIGNAL_NAME'}{'content'};

        # Store the signal request (just an empty hash)
        $signalRequests_h{$ecucSignalName_s} = {};

        # Validate the HBR_INIT_DTYCYC parameter (optional parameter)
        if (defined($ecucSignalRequest_ph->{'HBR_INIT_DTYCYC'}))
        {
            my $ecucInitDutyCycle_s = $ecucSignalRequest_ph->{'HBR_INIT_DTYCYC'}->{'content'};

            if ( ($ecucInitDutyCycle_s < 0) || ($ecucInitDutyCycle_s > 100) )
            {
                ReportError($nameAction_s,
                            "Parameter HBR_INIT_DTYCYC in signal \"$ecucSignalName_s\" is outside of the permitted range (0..100 percent)!",
                            ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
            }
            # Store the HBR_INIT_DTYCYC parameter (optional parameter)
            $signalRequests_h{$ecucSignalName_s}{'HBR_INIT_DTYCYC'} = $ecucInitDutyCycle_s;
        }

        # Validate the HBR_INIT_PERIOD parameter (optional parameter)
        if (defined($ecucSignalRequest_ph->{'HBR_INIT_PERIOD'}))
        {
            # Store the HBR_INIT_PERIOD parameter (optional parameter)
            $signalRequests_h{$ecucSignalName_s}{'HBR_INIT_PERIOD'} = $ecucSignalRequest_ph->{'HBR_INIT_PERIOD'}{'content'};
        }

        # Validate the HBR_MAX_PERIOD parameter (optional parameter)
        if (defined($ecucSignalRequest_ph->{'HBR_MAX_PERIOD'}))
        {
            # Store the HBR_MAX_PERIOD parameter (optional parameter)
            $signalRequests_h{$ecucSignalName_s}{'HBR_MAX_PERIOD'} = $ecucSignalRequest_ph->{'HBR_MAX_PERIOD'}{'content'};
        }

        # Validate the HBR_MIN_PERIOD parameter (optional parameter)
        if (defined($ecucSignalRequest_ph->{'HBR_MIN_PERIOD'}))
        {
            # Store the HBR_MIN_PERIOD parameter (optional parameter)
            $signalRequests_h{$ecucSignalName_s}{'HBR_MIN_PERIOD'} = $ecucSignalRequest_ph->{'HBR_MIN_PERIOD'}{'content'};
        }

        # Validate the HBR_SIGNAL_INVERT parameter (optional parameter)
        if (defined($ecucSignalRequest_ph->{'HBR_SIGNAL_INVERT'}))
        {
            # Store the HBR_SIGNAL_INVERT parameter (optional parameter)
            if( "YES" eq $ecucSignalRequest_ph->{'HBR_SIGNAL_INVERT'}->{'content'})
            {
              $signalRequests_h{$ecucSignalName_s}{'HBR_SIGNAL_INVERT'} = "true"
            }
            else
            {
              $signalRequests_h{$ecucSignalName_s}{'HBR_SIGNAL_INVERT'} = "false"
            }
        }

        # Validate the HBR_SIGNAL_INVERT parameter (optional parameter)
        if (defined($ecucSignalRequest_ph->{'HBR_SIGNAL_REVERSE'}))
        {
            # Store the HBR_SIGNAL_INVERT parameter (optional parameter)
            if( "YES" eq $ecucSignalRequest_ph->{'HBR_SIGNAL_REVERSE'}->{'content'})
            {
              $signalRequests_h{$ecucSignalName_s}{'HBR_SIGNAL_REVERSE'} = "true"
            }
            else
            {
              $signalRequests_h{$ecucSignalName_s}{'HBR_SIGNAL_REVERSE'} = "false"
            }
        }

        # Check if the unsupported HBR_MOC_MON parameter has been set (optional parameter)
        if (defined($ecucSignalRequest_ph->{'HBR_MOC_MON'}))
        {
            ReportError($nameAction_s,
                        "Found unsupported parameter HBR_MOC_MON in signal \"$ecucSignalName_s\"!",
                        ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
        }

    }

    # Add the validated signal requests to the result hash
    $result_h{'HBR_SIGNAL_REQUEST'} = \%signalRequests_h;

    return (\%result_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GetConfigObs: Extracts the signal configuration and stores them in an internal hash
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetConfigObs
{
    # Store supplied information
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my %result_h;

    my %signals_h;
    # Loop over all available signals
    foreach my $ecucSignal_ph (@{$ecuc_ph->{'OBS_SIGNAL'}})
    {
        my $ecucSignalName_s = $ecucSignal_ph->{'OBS_S_NAME'}{'content'};

        # Store the OBS_S_PHYS_UNIT parameter
        $signals_h{$ecucSignalName_s}{'OBS_S_PHYS_UNIT'} = $ecucSignal_ph->{'OBS_S_PHYS_UNIT'}{'content'};
    }

    # Add the validated signals to the result hash
    $result_h{'OBS_SIGNAL'} = \%signals_h;

    return (\%result_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GetConfigPwmIn: Extracts the signal configuration and stores them in an internal hash
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetConfigPwmIn
{
    # Store supplied information
    my $nameAction_s   = $_[0];
    my $ecuc_ph        = $_[1];
    my $ecucGeneral_ph = $_[2];
    my %result_h;

    my %signalRequests_h;
    # Loop over all available signal requests
    foreach my $ecucSignalRequest_ph (@{$ecuc_ph->{'PWMIN_SIGNAL_REQUEST'}})
    {
        my $ecucSignalName_s = $ecucSignalRequest_ph->{'PWMIN_SIGNALNAME'}{'content'};
        # Evaluate only signal request that are tagged as used.
        if ($ecucSignalRequest_ph->{'PWMIN_USED'}{'content'} eq 'yes')
        {
            # Store the signal request (just an empty hash)
            $signalRequests_h{$ecucSignalName_s} = {};

            # Validate the PWMIN_MAXPERIOD parameter (optional parameter)
            if (defined($ecucSignalRequest_ph->{'PWMIN_MAXPERIOD'}))
            {
                # Store the PWMIN_MAXPERIOD parameter (optional parameter)
                $signalRequests_h{$ecucSignalName_s}{'PWMIN_MAXPERIOD'} = $ecucSignalRequest_ph->{'PWMIN_MAXPERIOD'}{'content'};
            }

            # Validate the PWMIN_MINPERIOD parameter (optional parameter)
            if (defined($ecucSignalRequest_ph->{'PWMIN_MINPERIOD'}))
            {
                # Store the PWMIN_MINPERIOD parameter (optional parameter)
                $signalRequests_h{$ecucSignalName_s}{'PWMIN_MINPERIOD'} = $ecucSignalRequest_ph->{'PWMIN_MINPERIOD'}{'content'};
            }

            # Validate the PWMIN_INVERTED parameter (optional parameter)
            if (defined($ecucSignalRequest_ph->{'PWMIN_INVERTED'}))
            {
                # Store the PWMIN_INVERTED parameter (optional parameter)
                $signalRequests_h{$ecucSignalName_s}{'PWMIN_INVERTED'} = $ecucSignalRequest_ph->{'PWMIN_INVERTED'}{'content'};
            }

            # Check if the unsupported PWMIN_SIGNAL_LOCATION parameter has been set (optional parameter)
            if (defined($ecucSignalRequest_ph->{'PWMIN_SIGNAL_LOCATION'}))
            {
                ReportError($nameAction_s,
                            "Found unsupported parameter PWMIN_SIGNAL_LOCATION in signal \"$ecucSignalName_s\"!",
                            ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
            }

            # Check if the unsupported PWMIN_ALIAS_SIGNAL container has been set (optional container)
            if (defined($ecucSignalRequest_ph->{'PWMIN_ALIAS_SIGNAL'}))
            {
                ReportError($nameAction_s,
                            "Found unsupported parameter PWMIN_ALIAS_SIGNAL in signal \"$ecucSignalName_s\"!",
                            ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
            }

            # Validate the PWMIN_CALIBRATION parameter (optional parameter)
            if (defined($ecucSignalRequest_ph->{'PWMIN_CALIBRATION'}))
            {
                my $ecucCalibration_s = $ecucSignalRequest_ph->{'PWMIN_CALIBRATION'}->{'content'};
                # The PWMIN_CALIBRATION parameter may only be set to NO because the IoStack provides no calibration support.
                if ($ecucCalibration_s ne 'no')
                {
                    ReportError($nameAction_s,
                                "Found unsupported value \"$ecucCalibration_s\" for parameter PWMIN_CALIBRATION in signal \"$ecucSignalName_s\"!",
                                ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
                }
            }
        }
    }

    # Add the validated signal requests to the result hash
    $result_h{'PWMIN_SIGNAL_REQUEST'} = \%signalRequests_h;

    return (\%result_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GetConfigPwmOut: Extracts the signal configuration and stores them in an internal hash
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetConfigPwmOut
{
    # Store supplied information
    my $nameAction_s   = $_[0];
    my $ecuc_ph        = $_[1];
    my $ecucGeneral_ph = $_[2];
    my %result_h;

    my %signalRequests_h;
    # Loop over all available signal requests
    foreach my $ecucSignalRequest_ph (@{$ecuc_ph->{'PWMOUTREQUEST'}})
    {
        my $ecucSignalName_s = $ecucSignalRequest_ph->{'PWMOUTSIGNALNAME'}{'content'};
        # Store the signal request (just an empty hash)
        $signalRequests_h{$ecucSignalName_s} = {};

        # Validate the PWMOUT_CALIBRATION parameter (optional parameter)
        if (defined($ecucSignalRequest_ph->{'PWMOUT_CALIBRATION'}))
        {
            my $ecucCalibration_s = $ecucSignalRequest_ph->{'PWMOUT_CALIBRATION'}->{'content'};
            # The PWMOUT_CALIBRATION parameter may only be set to NO because the IoStack provides no calibration support.
            if ($ecucCalibration_s ne 'NO')
            {
                ReportError($nameAction_s,
                            "Found unsupported value \"$ecucCalibration_s\" for parameter PWMOUT_CALIBRATION in signal \"$ecucSignalName_s\"!",
                            ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
            }
        }

        # Check if the unsupported PWMOUT_SIGNAL_LOCATION parameter has been set (optional parameter)
        if (defined($ecucSignalRequest_ph->{'PWMOUT_SIGNAL_LOCATION'}))
        {
            ReportError($nameAction_s,
                        "Found unsupported parameter PWMOUT_SIGNAL_LOCATION in signal \"$ecucSignalName_s\"!",
                        ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
        }

        # Check if the unsupported PWMOUT_ALIAS_SIGNAL container has been set (optional container)
        if (defined($ecucSignalRequest_ph->{'PWMOUT_ALIAS_SIGNAL'}))
        {
            ReportError($nameAction_s,
                        "Found unsupported parameter PWMOUT_ALIAS_SIGNAL in signal \"$ecucSignalName_s\"!",
                        ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
        }

        # Validate the PWMOUT_MAXDUTY parameter (optional parameter)
        if (defined($ecucSignalRequest_ph->{'PWMOUT_MAXDUTY'}))
        {
          my $ecucMaxDutyCycle_s = $ecucSignalRequest_ph->{'PWMOUT_MAXDUTY'}{'content'};
          if($ecucMaxDutyCycle_s =~/^0x/gi)
          {
            $ecucMaxDutyCycle_s =~ s/0X/0x/;                   # replace 0X by 0x
            $ecucMaxDutyCycle_s = sprintf("%d",hex($ecucMaxDutyCycle_s));
          }
          if ( ($ecucMaxDutyCycle_s < 0) || ($ecucMaxDutyCycle_s > 32767) )
          {
            ReportError($nameAction_s,
                  "Parameter PWMOUT_MAXDUTY in signal \"$ecucSignalName_s\" is outside of the permitted range (0..32768)!",
                  ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
          }
          else
          {
            # Store the PWMOUT_MAXDUTY parameter (optional parameter)
            $signalRequests_h{$ecucSignalName_s}{'PWMOUT_MAXDUTY'} = $ecucMaxDutyCycle_s;
          }
        }

        # Validate the PWMOUTDUTY parameter (optional parameter)
        if (defined($ecucSignalRequest_ph->{'PWMOUTDUTY'}))
        {
            my $ecucInitDutyCycle_s = $ecucSignalRequest_ph->{'PWMOUTDUTY'}{'content'};

            if ( ($ecucInitDutyCycle_s < 0) || ($ecucInitDutyCycle_s > 100) )
            {
                ReportError($nameAction_s,
                            "Parameter PWMOUTDUTY in signal \"$ecucSignalName_s\" is outside of the permitted range (0..100 percent)!",
                            ($ecucGeneral_ph->{'RBA_IOSIGIFADAPT_REQUESTHANDLING'} eq 'STRICT'));
            }
            else
            {
              # Store the PWMOUTDUTY parameter (optional parameter)
              $signalRequests_h{$ecucSignalName_s}{'PWMOUTDUTY'} = $ecucInitDutyCycle_s;
            }
        }

        # Validate the PWMOUTPERIOD parameter (optional parameter)
        if (defined($ecucSignalRequest_ph->{'PWMOUTPERIOD'}))
        {
            # Store the PWMOUTPERIOD parameter (optional parameter)
            $signalRequests_h{$ecucSignalName_s}{'PWMOUTPERIOD'} = $ecucSignalRequest_ph->{'PWMOUTPERIOD'}{'content'};
        }
        # Validate the PWMSIGNALID parameter
        if (defined($ecucSignalRequest_ph->{'PWMSIGNALID'}))
        {
            # Store the PWMOUTPERIOD parameter (optional parameter)
            $signalRequests_h{$ecucSignalName_s}{'PWMSIGNALID'} = $ecucSignalRequest_ph->{'PWMSIGNALID'}{'content'};
        }
    }

    # Add the validated signal requests to the result hash
    $result_h{'PWMOUTREQUEST'} = \%signalRequests_h;

    return (\%result_h);
}




#----------------------------------------------------------------------------------------------------------------------
# GetConfigAdc: Extracts the signal configuration and stores them in an internal hash
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetConfigAdc
{
    # Store supplied information
    my $nameAction_s   = $_[0];
    my $ecuc_ph        = $_[1];
    my $ecucGeneral_ph = $_[2];
    my %result_h;
    my $ReturnError = '';
    my $ReturnErrorFinal = '';

    my %signalRequests_h;
    # Loop over all available signal requests

    foreach my $ecucSignalRequest_ph (@{$ecuc_ph->{'ADC_SIGNALS'}{'ADC_SIGNAL'}})
    {
        my $ecucSignalName_s = $ecucSignalRequest_ph->{'ADC_SIGNAL_NAME'}{'content'};
        # Store the signal request (just an empty hash)
        $signalRequests_h{$ecucSignalName_s} = {};

        #  Validate ADC_SIGNAL_LOCATION parameter has been set (optional parameter)
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_LOCATION'}))
        {
        	 $ReturnError .= "\n  >> Found unsupported parameter ADC_SIGNAL_LOCATION \n ";
        }
        # ADC_SIGNAL_CONVERSION

        # Validate Multiplexer index [opt.]
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_CONVERSION'}{'ADC_DEVICE_MULTIPLEXER_IDX'}))
        {
        	$ReturnError .= "\n >> Found unsupported parameter ADC_DEVICE_MULTIPLEXER_IDX \n ";

        }

        # Validate Sample time [opt.]
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_CONVERSION'}{'ADC_SAMPLE_TIME'}))
        {
            $ReturnError .= "\n >> Found unsupported parameter ADC_SAMPLE_TIME \n";
        }

		# Validate Channel multiplexing [opt.]
		if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_CONVERSION'}{'ADC_CHANNEL_MULTIPLEXING'}))
        {
           $ReturnError .= "\n >> Found unsupported parameter ADC_CHANNEL_MULTIPLEXING \n ";
        }

        # Validate the Channel Resolution  parameter (optional parameter)
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_CONVERSION'}{'ADC_CHANNEL_RESOLUTION'}))
        {
            my $Resolution = $ecucSignalRequest_ph->{'ADC_SIGNAL_CONVERSION'}{'ADC_CHANNEL_RESOLUTION'}{'content'};
            if ( ($Resolution == 8) || ($Resolution == 10) ||  ($Resolution == 12) )
            {
                # Store the Resolution parameter (optional parameter)
                   $signalRequests_h{$ecucSignalName_s}{'Resolution'} = $Resolution;
            }
            else
            {
            	$ReturnError .= "\n >> Parameter ADC_CHANNEL_RESOLUTION
            					  \n   is outside the permitted group (8, 10, 12)!";
            }
        }
        # Validate the connected  parameter (optional parameter)ADC1.3 --> ADC_1_3
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_CONVERSION'}{'ADC_DEVICE_CHANNEL'}))
        {
            $ReturnError .= "\n >> Found unsupported parameter ADC_DEVICE_CHANNEL  \n ";
        }

        # Validate Device Type
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_CONVERSION'}{'ADC_DEVICE_TYPE'}))
        {
            my $device_type =$ecucSignalRequest_ph->{'ADC_SIGNAL_CONVERSION'}{'ADC_DEVICE_TYPE'}{'content'};
            if($device_type eq "ADCI")
            {
                # Store the Adc_type parameter (optional parameter)
                $signalRequests_h{$ecucSignalName_s}{'Adc_type'} = $device_type;
            }
            else
            {
               $ReturnError .= "\n >> Found unsupported Parameter ADC_DEVICE_TYPE is not available
               (available device is ADCI)!\n";
            }
        }
        # Validate reference Voltage
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_CONVERSION'}{'ADC_REFERENCE_VOLTAGE'}))
        {
            # Store the Reference_Voltage parameter (optional parameter)
            $signalRequests_h{$ecucSignalName_s}{'Reference_Voltage'} =
                $ecucSignalRequest_ph->{'ADC_SIGNAL_CONVERSION'}{'ADC_REFERENCE_VOLTAGE'}{'content'};
        }
        # Validate trigger type
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_CONVERSION'}{'ADC_TRIGGER_TYPE'}))
        {
            my $trigger_type = $ecucSignalRequest_ph->{'ADC_SIGNAL_CONVERSION'}{'ADC_TRIGGER_TYPE'}{'content'};
            if ($trigger_type eq "Timer")
            {
                # Store the Trigger_type parameter (optional parameter)
                $signalRequests_h{$ecucSignalName_s}{'Trigger_type'} = "Background";
            }
            elsif ($trigger_type eq "Event")
            {
                # Store the Trigger_type parameter (optional parameter)
                $signalRequests_h{$ecucSignalName_s}{'Trigger_type'} = "ADC_Event_Trigger1";
            }
            elsif ($trigger_type eq "Event2")
            {
                # Store the Trigger_type parameter (optional parameter)
                $signalRequests_h{$ecucSignalName_s}{'Trigger_type'} = "ADC_Event_Trigger2";
            }
            elsif ($trigger_type eq "Software")
            {
                # Store the Trigger_type parameter (optional parameter)
                $signalRequests_h{$ecucSignalName_s}{'Trigger_type'} = "Software";
            }
            else
            {
            	$ReturnError .= "\n >> Found unsupported  Parameter ADC_TRIGGER_TYPE \n ";
            }
        }

        # Post processing [opt.]

        # Validate call back function
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_PROCESSING'}{'ADC_CALLBACK_FUNCTION'}))
        {
            # Store the Callbackfunction parameter (optional parameter)
            $signalRequests_h{$ecucSignalName_s}{'Callbackfunction'} =
                $ecucSignalRequest_ph->{'ADC_SIGNAL_PROCESSING'}{'ADC_CALLBACK_FUNCTION'}{'content'};
        }
        # Validate Quantization
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_PROCESSING'}{'ADC_QUANTIZATION'}))
        {
            # Store the Quantization parameter (optional parameter)
            $signalRequests_h{$ecucSignalName_s}{'Quantization'} =
                $ecucSignalRequest_ph->{'ADC_SIGNAL_PROCESSING'}{'ADC_QUANTIZATION'}{'content'};
        }

        # Validate Ratiometric correction activation [opt.]
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_ROUTING'}{'ADC_RATIOMETRIC_CORRECTION'}))
        {
            $ReturnError .= "\n >> Found unsupported parameter ADC_RATIOMETRIC_CORRECTION \n";

        }

        # Validate Calling task [opt.]
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_ROUTING'}{'ADC_CALLING_TASK'}))
        {
            $ReturnError .= "\n >> Found unsupported parameter ADC_CALLING_TASK \n ";

        }

        # Validate Interface header [opt.]
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_ROUTING'}{'ADC_INTERFACE_HEADER'}))
        {
            $ReturnError .= "\n >> Found unsupported parameter ADC_INTERFACE_HEADER \n ";

        }

        # Validate Request line [opt.]
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_ROUTING'}{'ADC_REQUEST_LINE'}))
        {
            $ReturnError .= "\n >> Found unsupported parameter ADC_REQUEST_LINE \n";

        }

        # Validate Define request [opt.]
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_ROUTING'}{'ADC_DEFINE_REQUEST'}))
        {
            $ReturnError .= "\n >> Found unsupported parameter ADC_DEFINE_REQUEST \n ";

        }

        # ADC_SIGNAL_ROUTING

        # Validate Ecu Pin
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_ROUTING'}{'ADC_ROUTING_ECU_PIN'}))
        {
            $ReturnError .= "\n >> Found unsupported parameter ADC_ROUTING_ECU_PIN \n";
        }

        # Validate Offset Voltage
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_ROUTING'}{'ADC_ROUTING_OFFSET'}))
        {
            $ReturnError .= "\n >> Found unsupported parameter ADC_ROUTING_OFFSET \n ";
        }

        # Validate Filter time constant [opt.]

        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_ROUTING'}{'ADC_ROUTING_TIME_CONST'}))
        {
            $ReturnError .= "\n >> Found unsupported parameter ADC_ROUTING_TIME_CONST \n";

        }

        # Validate Calibratable routing activation [opt.]

        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_ROUTING'}{'ADC_ROUTING_CALIBRATABLE'}))
        {
            $ReturnError .= "\n >> Found unsupported parameter ADC_ROUTING_CALIBRATABLE \n";
        }

        # Validate Routing factor
        if (defined($ecucSignalRequest_ph->{'ADC_SIGNAL_ROUTING'}{'ADC_ROUTING_FACTOR'}))
        {
            # Store the Routing_Factor parameter (optional parameter)
            $signalRequests_h{$ecucSignalName_s}{'Routing_Factor'} =
                $ecucSignalRequest_ph->{'ADC_SIGNAL_ROUTING'}{'ADC_ROUTING_FACTOR'}{'content'};
        }
    if ($ReturnError)
    {
        $ReturnErrorFinal .= "\n ###################################################################\n";
        $ReturnErrorFinal .= " # Error in $nameAction_s for signal $ecucSignalName_s \n ".$ReturnError;
        $ReturnError = '';
    }

    }
    # Add the validated signal requests to the result hash
    if ($ReturnErrorFinal)
    {
    	conf_process::Exit("$ReturnErrorFinal");
    }
    else
    {
    	$result_h{'ADC_SIGNAL_REQUEST'} = \%signalRequests_h;
    	return (\%result_h);
    }
}

#----------------------------------------------------------------------------------------------------------------------
# ReportError: Encapsulates the reporting of errors during parsing of the configuration
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Error description text [IN]
# $_[1]: Exit confprocess switch (true/false) [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ReportError
{
    my $nameAction_s  = $_[0];
    my $description_s = $_[1];
    my $isError_s     = $_[2];

    if($isError_s)
    {
        conf_process::Exit("ERROR ($nameAction_s): ".$description_s);
    }
    else
    {
        conf_process::Log("WARNING ($nameAction_s): ".$description_s);
    }
}
#----------------------------------------------------------------------------------------------------------------------
# CreateApparStructH: Create Appar structure for legacy adapter
#
# Parameters:
# $_[0]: Reference to (already prepared) signal information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub CreateApparStructH
{
    my $nameAction_s            = $_[0];
    my $ecucSignals_ph          = $_[1];

    my $calibration_declarations_s = '';
    my $codeSignalCalNameDefines_s = '';
    my $codeSignalNameDefines_s = '';

    foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'PWMOUTREQUEST'}})))
    {
        my $PwmOutCalPeriodus_s = 20000;
        my $PwmOutCalrusPerUnit_s = 1;
        my $PwmOutSignalId_s = '';

        if(defined $ecucSignals_ph-> {'PWMOUTREQUEST'}{$nameSignal_s}{'PWMOUTPERIOD'})
        {
            $PwmOutCalPeriodus_s = $ecucSignals_ph-> {'PWMOUTREQUEST'}{$nameSignal_s}{'PWMOUTPERIOD'}
        }

        while ($PwmOutCalPeriodus_s > 32767)
        {
            $PwmOutCalPeriodus_s   /= 10;
            $PwmOutCalrusPerUnit_s *= 10;
            # do not change buffer period, it is independend from rusPerUnit handling
        }
        if(defined $ecucSignals_ph-> {'PWMOUTREQUEST'}{$nameSignal_s}{'PWMSIGNALID'})
        {
            $PwmOutSignalId_s = $ecucSignals_ph-> {'PWMOUTREQUEST'}{$nameSignal_s}{'PWMSIGNALID'};
            $codeSignalCalNameDefines_s .= sprintf("#define %-40s %s\n",
                                                    $nameSignal_s."_cal",
                                                    "PwmSignal_" . $PwmOutSignalId_s . "_cal");

            $codeSignalNameDefines_s    .= sprintf("#define %-40s rba_IoSigPwmConf_rba_IoSigPwm_Signal_%s\n",
                                                    $nameSignal_s,
                                                    $nameSignal_s);

            $calibration_declarations_s .= "extern Pwmout_appar_t PwmSignal_" . $PwmOutSignalId_s . "_cal;\n"; # gil2si
        }
        else
        {
            conf_process::Exit("ERROR ($nameAction_s): Signal $nameSignal_s is requested in PwmOut but PWMSIGNALID is not found!");
        }
    }

    my %result_h = (
        'nameCalSignalName'    => $codeSignalNameDefines_s."\n".$codeSignalCalNameDefines_s,
        'nameCalSignalExtern'  => $calibration_declarations_s
    );

    return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetHashFromKeyedArray: Takes an array as supplied by the configuration framework where the corresponding
#                        configuration data is a keyed group with an upper muliplicity greater than one.
#                        From this array, a hash is generated and returned with the keys of this hash being
#                        the contents of the key item.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to an array of keyed group instances [IN]
# $_[2]: Name of the configuration container represented by this array [IN]
# $_[3]: Name of the key item in this array [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetHashFromKeyedArray
{
  # Store supplied information and declare result hash
  my $nameAction_s  = $_[0];
  my $ecucArray_pa  = $_[1];
  my $nameArray_s   = $_[2];
  my $nameKeyItem_s = $_[3];
  my %result_h;

  # Create a hash from the input array
  foreach my $ecucArrayInstance_ph (@{$ecucArray_pa})
  {
    if (!exists($ecucArrayInstance_ph->{$nameKeyItem_s}))
    {
      conf_process::Exit("ERROR ($nameAction_s): Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not exist!");
    }
    my $ecucKeyItem_ph = $ecucArrayInstance_ph->{$nameKeyItem_s};
    if (!exists($ecucKeyItem_ph->{'content'}))
    {
      conf_process::Exit("ERROR ($nameAction_s): Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not have content data!");
    }
    my $ecucKey_s = $ecucKeyItem_ph->{'content'};
    if (exists($result_h{$ecucKey_s}))
    {
      conf_process::Exit("ERROR ($nameAction_s): The item \"$ecucKey_s\" is contained more than once inside \"$nameArray_s\"!");
    }
    $result_h{$ecucKey_s} = $ecucArrayInstance_ph;
  }
  return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# CreateApparStructC: Create Appar structure for legacy adapter
#
# Parameters:
# $_[0]: Reference to (already prepared) signal information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub CreateApparStructC
{
    my $nameAction_s            = $_[0];
    my $ecucSignals_ph          = $_[1];

    my $calibration_declarations_s      = '';
    my $calibration_translation_table_s = '';

    foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'PWMOUTREQUEST'}})))
    {
        my $PwmOutCalPeriodus_s      = 20000; # 20ms default
        my $PwmOutCalrusPerUnit_s    = 1;
        my $PwmOutCalstLevel_s       = 1;
        my $PwmOutCaltiPhase_s       = 0;
        my $PwmOutCalrMaxDuty_s      = 10000; # 100%
        my $PwmOutPostBuildDataSet_s = '';
        my $PwmOutSignalId_s='';

        if(defined $ecucSignals_ph-> {'PWMOUTREQUEST'}{$nameSignal_s}{'PWMOUTPERIOD'})
        {
            $PwmOutCalPeriodus_s = $ecucSignals_ph-> {'PWMOUTREQUEST'}{$nameSignal_s}{'PWMOUTPERIOD'};
        }
        if(defined $ecucSignals_ph-> {'PWMOUTREQUEST'}{$nameSignal_s}{'PWMOUT_MAXDUTY'})
        {
            $PwmOutCalrMaxDuty_s = $ecucSignals_ph-> {'PWMOUTREQUEST'}{$nameSignal_s}{'PWMOUT_MAXDUTY'};
        }

        while ($PwmOutCalPeriodus_s > 32767)
        {
            $PwmOutCalPeriodus_s   /= 10;
            $PwmOutCalrusPerUnit_s *= 10;
            # do not change buffer period, it is independend from rusPerUnit handling
        }
        if(defined $ecucSignals_ph-> {'PWMOUTREQUEST'}{$nameSignal_s}{'PWMSIGNALID'})
        {
            $PwmOutSignalId_s = $ecucSignals_ph-> {'PWMOUTREQUEST'}{$nameSignal_s}{'PWMSIGNALID'};
            $calibration_declarations_s .= "Pwmout_appar_t PwmSignal_"
                                      . $PwmOutSignalId_s . "_cal = {  "
                                      . $PwmOutCalPeriodus_s        . ","
                                      . $PwmOutCalstLevel_s         . ","
                                      . $PwmOutCalrMaxDuty_s        . ","
                                      . $PwmOutCalrusPerUnit_s      . ","
                                      . $PwmOutCaltiPhase_s         . "  };\n";

            $calibration_translation_table_s .= "    { ${nameSignal_s}_SIG, &${nameSignal_s}_cal },\n";
        }
        else
        {
            conf_process::Exit("ERROR ($nameAction_s): Signal $nameSignal_s is requested in PwmOut but PWMSIGNALID is not found777!");
        }
    }

    return $calibration_declarations_s;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}
