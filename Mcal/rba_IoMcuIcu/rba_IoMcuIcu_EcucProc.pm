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
# Script used to generate configuration files for MCAL rba_IoMcuIcu module:
# - rba_IoMcuIcu_Cfg.h
#
# The script checks if the configuration is valid and forwards signal information to Icu, Port, rba_Gtm.
#
#
# Author: CDG-SMT/ESS2 - Teckenburg
####################################################################################################

package rba_IoMcuIcu_EcucProc;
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
    my $nameAction_s = 'rba_IoMcuIcu_Forward';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoMcuIcu');

    # Check if IoMcuIcu configuration is available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        my %ecucGeneral_h = GetGeneral($ecuc_ph);
        my $ecucConfig_ph  = GetConfig($nameAction_s, $ecuc_ph);

        # Push data
        ForwardToIcu($nameAction_s, $ecucConfig_ph);
        ForwardToPort($nameAction_s, $ecucConfig_ph);
        ForwardToGtm($nameAction_s, $ecucConfig_ph);

        conf_process::Log("Forwarding data finished.");
    }
    else
    {
        conf_process::Log("No IoMcuIcu configuration present, skip forward");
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
    my $nameAction_s = 'rba_IoMcuIcu_Generate';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoMcuIcu');

    # Check if there is rba_IoMcuIcu configuration available
    if(defined $ecuc_ph)
    {
        # Get the ECUC values for this module
        my %ecucGeneral_h = GetGeneral($ecuc_ph);

        my $uniqueSignals_ph=GetUniqueIcuChannels($ecuc_ph);

        # Invoke the actual generator methods
        GenerateCfgH($path_scripts_s, $path_headers_s, \%ecucGeneral_h,$uniqueSignals_ph);

    }
    else
    {
      # Generating empty files, mandatory as BAMF Output Data
      GenerateEmptyFiles( $path_scripts_s, $path_headers_s );
    }
    conf_process::Log("File generation finished.");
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
    my $ecucGeneral_ph = $ecuc_ph->{'rba_IoMcuIcu_General'};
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
    my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoMcuIcu_DevErrorDetect'};
    if (!defined($ecucDevErrorDetect_ph))
    {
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
    $result_h{'rba_IoMcuIcu_DevErrorDetect'} = GetBoolean($ecucDevErrorDetect_ph->{'content'}, "ERROR ($nameAction_s): Invalid setting of the development error detection parameter!");

    # Validate and store the IoSigIcu API switch
    my $ecucIoSigIcuApi_ph = $ecucGeneral_ph->{'rba_IoMcuIcu_IoSigIcuApi'};
    my $ecucIoSigIcuApi_s = 1; # default value from ParamDef
    if (defined($ecucIoSigIcuApi_ph))
    {
        $ecucIoSigIcuApi_s = GetBoolean($ecucIoSigIcuApi_ph->{'content'}, "ERROR ($nameAction_s): Invalid setting of the IoSigIcu API parameter!");
    }
    $result_h{'rba_IoMcuIcu_IoSigIcuApi'} = $ecucIoSigIcuApi_s;

    # Validate and store the version info API switch
    my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoMcuIcu_VersionInfoApi'};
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
    $result_h{'rba_IoMcuIcu_VersionInfoApi'} = GetBoolean($ecucVersionInfoApi_ph->{'content'}, "ERROR ($nameAction_s): Invalid setting of the version info API parameter!");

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
# GetConfig: Checks the validity of the IcuConfig configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#
#
# Returns:
# - Hash containing all configured signals:
#{
#   ShortName => [
#           {
#               'SignalClass'               => '',
#               'SignalPort'                => '',
#               'SignalPin'                 => '',
#               'SignalInitDutyCycle'       => '',
#               'SignalInitPeriod'          => '',
#				'SignalCustSpecName'        => '',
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

    # Get general information from ECUC values
    my $ecucConfig_ph = $ecuc_ph->{'rba_IoMcuIcu_ConfigSet'};

    # Loop over all available PostBuild configurations
    foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
    {
        my $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_ph->{'rba_IoMcuIcu_ConfigSet__KEY'}{'content'};

        my %signals_h;
        # Loop over all available signal configurations
        foreach my $ecucIoMcuIcuSignal_ph (@{$ecucPostBuildConfig_ph->{'rba_IoMcuIcu_SignalIcu'}})
        {
            # Extract the mandatory parameters from the signal configuration
            my $ecucIoMcuIcu_SignalShortName_s = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_SignalIcu__KEY'}{'content'};
            my $connector_s           = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_Connector'}{'content'};

            # Validate and store connector descriptor name
            # Example for allowed connector names: ICU_01_10, ICU_A_09
            if ($connector_s !~ m/ICU\_(\d{2}|[A-Z])_(\d{2})/)
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "The connection specification \"$connector_s\" of signal \"$ecucIoMcuIcu_SignalShortName_s\" ".
                                   "in data set \"$ecucPbCfg_ShortName_s\" ".
                                   "does not match the pattern for valid connection specifications!");
            }

            # Add mandatory parameters to the signal hash
            $signals_h{$ecucIoMcuIcu_SignalShortName_s} =
            {
                'SignalPort'                => $1,
                'SignalPin'                 => $2,
            };


            # InitDutyCycle (optional parameter)
            # ToDo Simplify handling once BCT automatically fills in default values
            if (exists ($ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_InitDutyCycle'}))
            {
                my $signalInitLevel_s = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_InitDutyCycle'}{'content'};
                $signals_h{$ecucIoMcuIcu_SignalShortName_s}{'SignalInitDutyCycle'} = $signalInitLevel_s;
            };

            # DefaultStartEdge (optional parameter)
            # ToDo Simplify handling once BCT automatically fills in default values
            if (exists ($ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_DefaultStartEdge'}))
            {
                my $signalInitLevel_s = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_DefaultStartEdge'}{'content'};
                $signals_h{$ecucIoMcuIcu_SignalShortName_s}{'SignalDefaultStartEdge'} = $signalInitLevel_s;
            };

            # FilterTime (optional parameter)
            # ToDo Simplify handling once BCT automatically fills in default values
            if (exists ($ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_FilterTime'}))
            {
                my $signalInitLevel_s = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_FilterTime'}{'content'};
                $signals_h{$ecucIoMcuIcu_SignalShortName_s}{'SignalFilterTime'} = $signalInitLevel_s;
            };

            # MaxPeriod (optional parameter)
            # ToDo Simplify handling once BCT automatically fills in default values
            if (exists ($ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_MaxPeriod'}))
            {
                my $signalInitLevel_s = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_MaxPeriod'}{'content'};
                $signals_h{$ecucIoMcuIcu_SignalShortName_s}{'SignalMaxPeriod'} = $signalInitLevel_s;
            };

            # MinPeriod (optional parameter)
            # ToDo Simplify handling once BCT automatically fills in default values
            if (exists ($ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_MinPeriod'}))
            {
                my $signalInitLevel_s = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_MinPeriod'}{'content'};
                $signals_h{$ecucIoMcuIcu_SignalShortName_s}{'SignalMinPeriod'} = $signalInitLevel_s;
            };

            # MeasurementMode (optional parameter)
            # ToDo Simplify handling once BCT automatically fills in default values
            if (exists ($ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_MeasurementMode'}))
            {
                my $signalInitLevel_s = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_MeasurementMode'}{'content'};
                $signals_h{$ecucIoMcuIcu_SignalShortName_s}{'SignalMeasurementMode'} = $signalInitLevel_s;
            };


            # SignalMeasureProperty
            if (exists ($ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_SignalMeasurement'}{'rba_IoMcuIcu_SignalMeasurementProperty'}))
            {
                my $signalInitLevel_s = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_SignalMeasurement'}{'rba_IoMcuIcu_SignalMeasurementProperty'}{'content'};
                $signals_h{$ecucIoMcuIcu_SignalShortName_s}{'SignalMeasureProperty'} = $signalInitLevel_s;
            };
            if (exists ($ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_TimestampMeasurement'}{'rba_IoMcuIcu_TimestampMeasurementProperty'}))
            {
                my $signalInitLevel_s = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_TimestampMeasurement'}{'rba_IoMcuIcu_TimestampMeasurementProperty'}{'content'};
                $signals_h{$ecucIoMcuIcu_SignalShortName_s}{'TimeStampMeasureproperty'} = $signalInitLevel_s;
            };

            # EdgeNotification
            if (exists ($ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_EdgeDetection'}{'rba_IoMcuIcu_EdgeNotification'}))
            {
                my $signalInitLevel_s = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_EdgeDetection'}{'rba_IoMcuIcu_EdgeNotification'}{'content'};
                $signals_h{$ecucIoMcuIcu_SignalShortName_s}{'EdgeNotification'} = $signalInitLevel_s;
            };

            # TimestampNotification
            if (exists ($ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_TimestampMeasurement'}{'rba_IoMcuIcu_TimestampNotification'}))
            {
                my $signalInitLevel_s = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_TimestampMeasurement'}{'rba_IoMcuIcu_TimestampNotification'}{'content'};
                $signals_h{$ecucIoMcuIcu_SignalShortName_s}{'TimestampNotification'} = $signalInitLevel_s;
            };

			# Add SignalCustSpecName to the signal hash (optional parameter without default value)
        	if (exists ($ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_CustSpecName'}))
		    {
				my $custSpecName_s = $ecucIoMcuIcuSignal_ph->{'rba_IoMcuIcu_CustSpecName'}{'content'};
		    	$signals_h{$ecucIoMcuIcu_SignalShortName_s}{'SignalCustSpecName'} = $custSpecName_s;
        	};

            # ToDo Add handling for InitStrategy, MaxLatency, OutMinCurrent and OutProtectStrategy
        };
        # Add all signals for this PostBuild configuration to the result hash.
        # Even empty PostBuild configuration must get an entry in the result hash!
        $result_h{$ecucPbCfg_ShortName_s} = \%signals_h;
    };

    return (\%result_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GetUniqueIcuChannels: Retrieves the unique channels from the Icu configuration
#
# Parameters:
# $_[0]: Reference to the (complete) Icu configuration hash [IN]
#
#
# Returns:
# - Hash containing all Icu channels
#----------------------------------------------------------------------------------------------------------------------
sub GetUniqueIcuChannels
{
    # Store supplied information and declare result hash
    my $ecuc_ph      = $_[0];
    my %result_h;

    # Get post-build container from ECUC values
    my $ecucConfig_ph = $ecuc_ph->{'rba_IoMcuIcu_ConfigSet'};

    # Loop over all available PostBuild configurations
    foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
    {
        # Loop over all available IcuPort configurations
        foreach my $ecucIcuPort_ph (@{$ecucPostBuildConfig_ph->{'rba_IoMcuIcu_SignalIcu'}})
        {
            my $ecuc_ShortName_s           = $ecucIcuPort_ph->{'rba_IoMcuIcu_SignalIcu__KEY'}{'content'};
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
# Input:   rba_IoMcuIcu_ConfigSet_4Cyl    returns   _4Cyl
# Input:   rba_IoMcuIcu_ConfigSet         returns   "" (empty string)
#----------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
    my $nameAction_s  = shift;
    my $DataSetName_s = shift;
    my $PBVar_s;

    if($DataSetName_s =~ /^rba_IoMcuIcu_ConfigSet$/)
    {
        $PBVar_s = "";
    }
    elsif($DataSetName_s =~ /^rba_IoMcuIcu_ConfigSet(_.+)$/)
    {
        $PBVar_s = $1;
    }
    else
    {
        conf_process::Exit( "ERROR ($nameAction_s): $DataSetName_s is not a valid PostBuild configuration name!\n".
                            "Valid names are: rba_IoMcuIcu_ConfigSet or rba_IoMcuIcu_ConfigSet_<PostbuildName>");
    }

    return $PBVar_s;
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardDevInfo: Pushes configuration data to the IoSigIcu module
#----------------------------------------------------------------------------------------------------------------------
sub ForwardDevInfo
{

  # Create initial log entry
  my $nameAction_s = 'rba_IoMcuIcu_ForwardDevInfo';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoMcuIcu');
  # Check if there are configuration values available
  if ( defined $ecuc_ph )
  {
  	# Get the ECUC values for this module
  	my %general_h = GetGeneral( $ecuc_ph );
  	# Check if the IoSigIcu API is enabled
  	if ( $general_h{'rba_IoMcuIcu_IoSigIcuApi'} == 1 )
  	{
  		conf_process::Push(
        "rba_IoMcuIcu",
        ["rba_IoSigIcu"],
        {
            'rba_IoSigIcu__KEY' => {'content' => 'rba_IoSigIcu'},
            'rba_IoSigIcu_Device' => {
                'rba_IoSigIcu_Device__KEY'    => {'content' => 'ICU'},
                'rba_IoSigIcu_DeviceCompName' => {'content' => 'rba_IoMcuIcu'},
                'rba_IoSigIcu_DeviceDescName' => {'content' => 'rba_IoMcuIcu_DeviceInterface_cst'},
                'rba_IoSigIcu_DeviceHeader'   => {'content' => 'rba_IoMcuIcu.h'},
            },
        },
        '/RB/RBA/rba_IoSigIcu/EcucModuleDefs'
        );
        conf_process::Log("Registered rba_IoMcuIcu as ICU device in rba_IoSigIcu.");
  	}
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToIcu: Pushes configuration data to the Icu module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToIcu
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
		    	"rba_IoMcuIcu",
		    	["Icu"],
		    	{
                    'Icu__KEY'      => {'content' => 'Icu'},
                    'IcuConfigSet' => {
                        'IcuConfigSet__KEY' => {'content' => 'IcuConfigSet'.$postBuildCfgID_s},
	    			},
		    	},
		    	'/AUTOSAR_Icu/EcucModuleDefs'
		    );

        	# Extract the hash containing the signals for this postbuild configuration
			my $signals_h = $ecucConfig_ph->{$postBuilCfg_s};

            # Loop over all signals
            foreach my $signalName_s (sort(keys(%{$signals_h})))
            {
                # Extract the hash containing one signal
                my $signal_h = $signals_h->{$signalName_s};

                # Create hash for mandatory parameters of this signal
                my %pushData_h = (
                    'Icu__KEY'      => {'content' => 'Icu'},
                    'IcuConfigSet' => {
                        'IcuConfigSet__KEY' => {'content' => 'IcuConfigSet'.$postBuildCfgID_s},
                        'IcuChannel'               => {
                            'IcuChannel__KEY'     => {'content' => $signalName_s},
                        },
                    },
                );

	        	# IcuDefaultStartEdge
			    if (exists ($signal_h->{'SignalDefaultStartEdge'}))
			    {
					my $icuDefaultStartEdge_s = $signal_h->{'SignalDefaultStartEdge'};
			    	$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'IcuDefaultStartEdge'} = {'content' => $icuDefaultStartEdge_s};
	        	}

                # SignalFilterTime
                if (exists ($signal_h->{'SignalFilterTime'}))
                {
					my $icuFilterTime_s = $signal_h->{'SignalFilterTime'};
			    	$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'IcuRbFilterTime'} = {'content' => $icuFilterTime_s};
	        	}

	        	# SignalMinPeriod
			    if (exists ($signal_h->{'SignalMinPeriod'}))
			    {
					my $icuMinPeriod_s = ($signal_h->{'SignalMinPeriod'})/1000000;
			    	$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'IcuRbMinPeriod'} = {'content' => $icuMinPeriod_s};
	        	}

                # SignalMaxPeriod
                if (exists ($signal_h->{'SignalMaxPeriod'}))
                {
					my $icuMaxPeriod_s = ($signal_h->{'SignalMaxPeriod'})/1000000;
			    	$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'IcuRbMaxPeriod'} = {'content' => $icuMaxPeriod_s};
	        	}

	        	# SignalMeasurementMode
			    if (exists ($signal_h->{'SignalMeasurementMode'}))
			    {
					my $icuMeasurementMode_s = $signal_h->{'SignalMeasurementMode'};
			    	$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'IcuMeasurementMode'} = {'content' => $icuMeasurementMode_s};
	        	}

                # IcuSignalMeasureProperty
                if (exists ($signal_h->{'SignalMeasureProperty'}))
                {
					my $icuSignalMeasureProperty_s = $signal_h->{'SignalMeasureProperty'};
			    	$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'IcuSignalMeasurement'}{'IcuSignalMeasurementProperty'} = {'content' => $icuSignalMeasureProperty_s};
			    	$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'IcuSignalMeasurement'}{'IcuSignalMeasurement__KEY'} = { 'content' => 'IcuSignalMeasurement' };

                }

                # IcuTimeStampMeasureproperty
                if (exists ($signal_h->{'TimeStampMeasureproperty'}))
                {
					my $icuTimeStampMeasureproperty_s = $signal_h->{'TimeStampMeasureproperty'};
			    	$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'IcuTimestampMeasurement'}{'IcuTimestampMeasurementProperty'} = {'content' => $icuTimeStampMeasureproperty_s};
			    	$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'IcuTimestampMeasurement'}{'IcuTimestampMeasurement__KEY'} = { 'content' => 'IcuTimestampMeasurement' };

                }

                # $IcuTimestampNotification
                if (exists ($signal_h->{'TimestampNotification'}))
                {
					my $icuTimestampNotification_s = $signal_h->{'TimestampNotification'};
			    	$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'IcuTimestampMeasurement'}{'IcuTimestampNotification'} = {'content' => $icuTimestampNotification_s};
                }

                # EdgeNotification
                if (exists ($signal_h->{'EdgeNotification'}))
                {
					my $icuEdgeNotification_s = $signal_h->{'EdgeNotification'};
			    	$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'IcuSignalEdgeDetection'}{'IcuSignalNotification'} = {'content' => $icuEdgeNotification_s};
			    	$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'IcuSignalEdgeDetection'}{'IcuSignalEdgeDetection__KEY'} = { 'content' => 'IcuSignalEdgeDetection' };
                }

				# IcuRbCustSpecName parameter (optional parameter without default value)
                if (exists($signal_h->{'SignalCustSpecName'}))
                {
					my $ChannelPushData_s = $signal_h->{'SignalCustSpecName'};
					$pushData_h{'IcuConfigSet'}{'IcuChannel'}{'Icu0RbCustSpecName'} = {'content' => $ChannelPushData_s};
                }

                # Forward the signal's configuration
                conf_process::Push("rba_IoMcuIcu",
                                   ["Icu"],
                                   [\%pushData_h],
                                   '/AUTOSAR_Icu/EcucModuleDefs'
                );
            }
        }
    }
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToPort: Pushes configuration data to the Icu module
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
            my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s,
                                                         $postBuilCfg_s);

            # Push forward every PostBuild configuration that you encounter.
            conf_process::Push(
                "rba_IoMcuIcu",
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
                my $rbHwPort_s = $signal_h->{'SignalPort'};
                my $rbHwPin_s  = $signal_h->{'SignalPin'};

                # Create hash for mandatory parameters of this signal
                my %pushData_h = (
                    'Port__KEY'     => {'content' => 'Port'},
                    'PortConfigSet' => {
                        'PortConfigSet__KEY' => {'content' => 'PortConfigSet'.$postBuildCfgID_s},
                        'PortContainer'      => {
                            'PortContainer__KEY' => {'content' => "Port_".$rbHwPort_s},
                            # PortNumberOfPortPins will be calculated by the Port module.
                            'PortPin'            => {
                                'PortPin__KEY'               => {'content' => $signalName_s},
                                # PortPinRbCharacteristicInput must be set manually in the PORT module.
                                # PortPinRbCharacteristicOutput must be set manually in the PORT module.
                                'PortPinDirection'           => {'content' => 'PORT_PIN_DIRECTION_IN'},
                                'PortPinDirectionChangeable' => {'content' => 'false'},
                                # 'PortPinId' will be calculated by the PORT module.
                                # 'PortPinInitialMode'  will be pushed by Gtm 'PORT_PIN_MODE_INPUT_GTM'}
                                # 'PortPinMode'         will be pushed by Gtm ['PORT_PIN_MODE_INPUT_GTM'} ]
								# because for JDP this is required  PORT_PIN_MODE_INPUT_MSCR${numMscr_s}_SSS4
                                # PortPinModes will be calculated by the PORT module.
                                # PortPinModeChangeable must be set manually in the PORT module.
                                # PortPinStrength must be set manually in the PORT module.
                                'PortPinRbHwConnector'       => {'content' => 'PORT_' . $rbHwPort_s . '_' . $rbHwPin_s},
                            }
                        }
                    }
                );

                # Forward the signal's configuration
                conf_process::Push("rba_IoMcuIcu",
                                   ["Port"],
                                   [\%pushData_h],
                                   '/AUTOSAR_Port/EcucModuleDefs'
                );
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
            my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s,
                                                         $postBuilCfg_s);

            # Push forward every PostBuild configuration that you encounter.
            conf_process::Push(
                "rba_IoMcuIcu",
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
                # Extract Connector string for this signal, it is not an array for Icu
                my $rbHwPort_s = $signal_h->{'SignalPort'};
                my $rbHwPin_s  = $signal_h->{'SignalPin'};

                # Create hash for mandatory parameters of this signal
                my %pushData_h =
                (
                    'rba_Gtm__KEY'  => {'content' => 'rba_Gtm'},
                    'rba_Gtm_Config' => {
	                    'rba_Gtm_Config__KEY' => {'content' => 'rba_Gtm_Config'.$postBuildCfgID_s},
	                    'rba_Gtm_Tim'      => {
		                    'rba_Gtm_Tim__KEY' => {'content' => $signalName_s},
		                    'rba_Gtm_Tim_5_InpConn' => {'content' => 'PORT_' . $rbHwPort_s . '_' . $rbHwPin_s}
	                    }
                    }
                );
# TODO: collect all signals and push only once, for ForwardToPort, ForwardToIcu also
                conf_process::Push("rba_IoMcuIcu",
                                   ["rba_Gtm"],
                                   [\%pushData_h],
                                   '/RB/RBA/rba_Gtm/EcucModuleDefs'
                );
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
# $_[3]: Reference to (already prepared) general configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
    # Store supplied information
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $ecucGeneral_ph                 = $_[2];
    my $uniqueSignals_ph               = $_[3];
    my $nameAction_s                   = (caller(1))[3] . "->" . (caller(0))[3];
    my $nameTemplateFile_s             = 'rba_IoMcuIcu_Cfg.ht';
    my $nameGenFile_s                  = 'rba_IoMcuIcu_Cfg.h';
    my $contentsGenFile_s              = '';
    my $generalDefines_s               = '';

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
    # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Fill out the Icu_General setting
    $generalDefines_s .= CreateDefine( "RBA_IOMCUICU_CFG_VERSION_INFO_API", (($ecucGeneral_ph->{'rba_IoMcuIcu_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
    $generalDefines_s .= CreateDefine( "RBA_IOMCUICU_CFG_DEV_ERROR_DETECT", (($ecucGeneral_ph->{'rba_IoMcuIcu_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF'));

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOMCUICU_GENERAL_CONFIG\/>/$generalDefines_s/;

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoMcuIcu');

    # Get general information from ECUC values
    my $ecucConfig_ph = $ecuc_ph->{'rba_IoMcuIcu_ConfigSet'};

    my $xIcuSigDefine_s = "";   # enumeration list of all Icu signal Ids
    foreach my $ecucIoMcuIcuSignal_ph (keys %{$uniqueSignals_ph})
    {
        # Only create IoMcuIcu signal IDs for signals in the IoMcuIcu configuration
        if(exists $uniqueSignals_ph->{$ecucIoMcuIcuSignal_ph})
        {
            my $idIcuSignal_s = sprintf("rba_IoMcuIcuConf_rba_IoMcuIcu_SignalIcu_%s",$ecucIoMcuIcuSignal_ph);
            $xIcuSigDefine_s  .= sprintf("#define %-60s IcuConf_IcuChannel_%s\n",
                                                $idIcuSignal_s
                                                ,$ecucIoMcuIcuSignal_ph);
        }
    }

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOMCUICU_SIGID_DEFINE\/>/$xIcuSigDefine_s/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#---------------------------------------------------------------------------------------------------
#
# GenerateEmptyFiles
#
# Generates empty template files
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
#---------------------------------------------------------------------------------------------------
sub GenerateEmptyFiles
{
    # Store supplied information
    my $dirSource_s                    = $_[0];
    my $dirDestination_s               = $_[1];
    my $nameAction_s                   = (caller(1))[3] . "->" . (caller(0))[3];
    my $nameTemplateFile_s             = 'rba_IoMcuIcu_Cfg.ht';
    my $nameGenFile_s                  = 'rba_IoMcuIcu_Cfg.h';
    my $contentsGenFile_s              = '';
    my $generalDefines_s               = "// No rba_IoMcuIcu configuration found, generate empty file (as it is given as Output Data in BAMF)\n";
    my $xIcuSigDefine_s                = "";   # enumeration list of all Icu signal Ids

    # Load the template file
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
    {
    # Read entire file at once
        local $/;
        $contentsGenFile_s = <TEMPLATE>;
    }
    close(TEMPLATE);

    # Fill out the Icu_General setting
    $generalDefines_s .= CreateDefine( "RBA_IOMCUICU_CFG_VERSION_INFO_API", 'STD_OFF');
    $generalDefines_s .= CreateDefine( "RBA_IOMCUICU_CFG_DEV_ERROR_DETECT", 'STD_OFF');

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOMCUICU_GENERAL_CONFIG\/>/$generalDefines_s/;

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOMCUICU_SIGID_DEFINE\/>/$xIcuSigDefine_s/;

    # Write the filled out template to the output file
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);

} ## end sub GenerateEmptyFiles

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

#######################################################################################################################
##################################################  Helper methods ####################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    # ToDo since BCT dos not print the path to file where the error occured it might be usefull to have the full path available here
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
