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

package rba_IoMcuAdc_EcucProc;
use strict;
use warnings;
use conf_process;

#---------------------------------------------------------------------------------------------------------------------
# Forward: Forwards configuration data to device drivers
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[1][0]: Path to C source files
# $_[1][1]: Path to C header files
# $_[2]: Path to this ECUC processor [IN]
#
# Return values:
# None
#---------------------------------------------------------------------------------------------------------------------
sub Forward
{
  # Create initial log entry
  my $nameAction_s = 'rba_IoMcuAdc_Forward';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoMcuAdc');

  # Check if IoMcuAdc configuration is available
  if ( defined $ecuc_ph )
  {
    # Get the ECUC values for this module
    my %ecucGeneral_h  = GetGeneral($ecuc_ph);
    my %ecucConfig_h   = GetConfig($nameAction_s, $ecuc_ph, \%ecucGeneral_h);

    # Validation for the Test mode
    ValidateTestMode($nameAction_s,\%ecucConfig_h);

    # Validate the ADC Signals
    ValidateAdcSignals($nameAction_s, \%ecucConfig_h);

    # Don't change the flow - ForwardToPort->TranslatetoUniqueChannelId->EvalIoMcuAdc
    ForwardToPort($nameAction_s, \%ecucConfig_h);

    # Translate the hardware connectivity of the device to unique channelId.
    TranslatetoUniqueChannelId($nameAction_s, \%ecucConfig_h);

    # Evaluate the configuration data
    my ( $group_info_ph, $signal_info_ph, $mux_info_ph ) = EvalIoMcuAdc($nameAction_s, \%ecucConfig_h);

    # Forward Configuration Data to AUTOSAR MCAL ADC
    ForwardToAdc($nameAction_s, \%ecucGeneral_h, \%ecucConfig_h, $group_info_ph, $signal_info_ph, $mux_info_ph);

    conf_process::Log("Forwarding data finished.");
  }
  else
  {
    conf_process::Exit("No IoMcuAdc configuration present.");
  }

  # Create final log entry
  conf_process::Log("");
}

#---------------------------------------------------------------------------------------------------------------------
# Generate: Generates all output files of this module
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#
# Return values:
# None
#---------------------------------------------------------------------------------------------------------------------
sub Generate
{
  # Store supplied information
  my $path_csources_s = $_[1][0];
  my $path_headers_s  = $_[1][1];
  my $path_scripts_s  = $_[2];

  # Create initial log entry
  my $nameAction_s = 'rba_IoMcuAdc_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoMcuAdc');

  # Check if there is Adc configuration available
  if ( defined $ecuc_ph )
  {
    # Get the ECUC values for this module
    my %ecucGeneral_h     = GetGeneral($ecuc_ph);
    my %ecucConfig_h      = GetConfig($nameAction_s, $ecuc_ph, \%ecucGeneral_h);
    my @uniqueSignals_a   = GetUniqueAdcChannels($ecuc_ph);

    # Translate the hardware connectivity of the device to unique channelId.
    TranslatetoUniqueChannelId($nameAction_s, \%ecucConfig_h);

    # Evaluate the configuration data
    my ( $group_info_ph, $signal_info_ph, $mux_info_ph ) = EvalIoMcuAdc($nameAction_s, \%ecucConfig_h);

    # Allocate the ram buffer to each Channel
    AssignRamBuffer($nameAction_s, $group_info_ph, $signal_info_ph, $mux_info_ph);

    # Invoke the actual generator methods
    GeneratePBcfgC($path_scripts_s, $path_headers_s, $group_info_ph, $signal_info_ph, \%ecucGeneral_h, \@uniqueSignals_a );
    GeneratePBcfgH($path_scripts_s, $path_headers_s, \%ecucConfig_h, \%ecucGeneral_h, $group_info_ph, $signal_info_ph, \@uniqueSignals_a);
    GenerateReport($path_headers_s, $signal_info_ph);

    conf_process::Log("File generation finished.");
  }
  else
  {
    conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
  }
}

#---------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Reference to the (complete) configuration hash [IN]
#
# Return values:
# Reference to the General Configuration information
#---------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{
  # Store supplied information and declare result hash
  my $ecuc_ph      = $_[0];
  my %result_h;
  my $nameAction_s = ( caller(1))[3] . "->" . (caller(0) )[3];

  # Get the ECUC values
  if ( !defined($ecuc_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
  }

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoMcuAdc_General'};
  if ( !defined($ecucGeneral_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
  }

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoMcuAdc_DevErrorDetect'};
  if ( !defined($ecucDevErrorDetect_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): General Settings : No development error detection setting found!");
  }
  $result_h{'rba_IoMcuAdc_DevErrorDetect'} = GetBoolean( $ecucDevErrorDetect_ph->{'content'},
      "ERROR ($nameAction_s): General Settings : Invalid setting of the development error detection parameter!" );

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoMcuAdc_VersionInfoApi'};
  if ( !defined($ecucVersionInfoApi_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): General Settings : No version info API setting found!");
  }
  $result_h{'rba_IoMcuAdc_VersionInfoApi'} = GetBoolean( $ecucVersionInfoApi_ph->{'content'},
      "ERROR ($nameAction_s): General Settings : Invalid setting of the version info API parameter!" );

  # Validate and store the rba_IoMcuAdc_BackgroundCallbackFunctionName info
  my $ecucBackgroundCallbackFun_ph = $ecucGeneral_ph->{'rba_IoMcuAdc_BackgroundCallbackFunctionName'};
  if ( defined($ecucBackgroundCallbackFun_ph) )
  {
    $result_h{'rba_IoMcuAdc_BGcallbackfun'} = $ecucBackgroundCallbackFun_ph -> {'content'};
  }

  # Validate and store the Request Compatibility
  my $ecucRequestCompatibility_ph = $ecucGeneral_ph->{'rba_IoMcuAdc_RequestCompatibility'};
  my $ecucRequestCompatibility_s;
  if ( defined($ecucRequestCompatibility_ph) )
  {
    $ecucRequestCompatibility_s = $ecucRequestCompatibility_ph->{'content'};
  }
  else
  {
    $ecucRequestCompatibility_s = 'Old';
  }
  if ( ( $ecucRequestCompatibility_s ne 'New' ) && ( $ecucRequestCompatibility_s ne 'Old' ) )
  {
    conf_process::Exit("ERROR ($nameAction_s): General Settings : Invalid entry for Request compatibility parameter!");
  }
  $result_h{'rba_IoMcuAdc_RequestCompatibility'} = $ecucRequestCompatibility_s;

  # Validate and store the Trigger Edge selection for Event Trigger 1
  my $ecucEventTrig1_TrigEdge_s  = 'ADC_HW_TRIG_RISING_EDGE';         #default from paramdef to ensure compatibility
  my $ecucEventTrig1_TrigEdge_ph = $ecucGeneral_ph->{'rba_IoMcuAdc_Event_Trigger1_TriggerEdge'};
  if ( defined $ecucEventTrig1_TrigEdge_ph )
  {
    $ecucEventTrig1_TrigEdge_s   = $ecucEventTrig1_TrigEdge_ph->{'content'};
  }
  $result_h{'rba_IoMcuAdc_EventTrig1_TrigEdge'} = $ecucEventTrig1_TrigEdge_s;

  # Validate and store the Trigger Edge selection for Event Trigger 2
  my $ecucEventTrig2_TrigEdge_s  = 'ADC_HW_TRIG_RISING_EDGE';         #default from paramdef to ensure compatibility
  my $ecucEventTrig2_TrigEdge_ph = $ecucGeneral_ph->{'rba_IoMcuAdc_Event_Trigger2_TriggerEdge'};
  if ( defined $ecucEventTrig2_TrigEdge_ph )
  {
    $ecucEventTrig2_TrigEdge_s   = $ecucEventTrig2_TrigEdge_ph->{'content'};
  }
  $result_h{'rba_IoMcuAdc_EventTrig2_TrigEdge'} = $ecucEventTrig2_TrigEdge_s;

  # Return result
  return %result_h;
}

#--------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of rba_IoMcuAdc configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to the (already prepared) General configuration hash [IN]
#
# Return value:
# Reference to the PB configuration information
#---------------------------------------------------------------------------------------------------------------------
sub GetConfig
{
  # Store supplied information and declare result hash
  my $nameAction_s  = $_[0];
  my $ecuc_ph       = $_[1];
  my $ecucGeneral_h = $_[2];
  my %result_h;

  my %ecucDataSetsSignals_h;
  my %ecucDataSetMuxInfo_h;
  my $rba_IoMcuAdc_RequestCompatibility_s = $ecucGeneral_h->{'rba_IoMcuAdc_RequestCompatibility'};

  # Get general information from ECUC values
  my $ecucConfig_ph = $ecuc_ph->{'rba_IoMcuAdc_ConfigSet'};

  my $MachineFam_s     = GetMachineType();
  my $MachineSubType_s = GetMachineSubType();

  # Extract the mandatory parameters from the Multiplexer configuration
  # Loop over all available Datasets
  foreach my $ecucPostBuildConfig_ph ( @{$ecucConfig_ph} )
  {
    my %muxConf_h;
    my $muxShortName_s;
    my $muxHwunit_s;
    my $muxConnTo_s;
    my $ecucMultiplexerRequest_pa;
    my $ecucMuxConf_pa;
    my $ecucPbCfg_ShortName_s;
    $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_ph->{'rba_IoMcuAdc_ConfigSet__KEY'}{'content'};

    # For Compatibility with older IoSrv Versions
    if ($rba_IoMcuAdc_RequestCompatibility_s eq 'New')
    {
      if ( defined ($ecucPostBuildConfig_ph->{'rba_IoMcuMultiplexerAdc_MultiplexerDevice'} ) )
      {
        $ecucMuxConf_pa = $ecucPostBuildConfig_ph->{'rba_IoMcuMultiplexerAdc_MultiplexerDevice'};
      }
      if ( defined $ecucMuxConf_pa )
      {
        # Loop over all available Multiplexer configurations
        foreach my $ecucIoMcuAdcMux_ph ( @$ecucMuxConf_pa )
        {
          $muxShortName_s = $ecucIoMcuAdcMux_ph->{'rba_IoMcuMultiplexerAdc_MultiplexerDevice__KEY'}{'content'};
          $muxHwunit_s    = $ecucIoMcuAdcMux_ph->{'rba_IoMcuMultiplexerAdc_1HardwareIndex'}{'content'};
          $muxConnTo_s    = $ecucIoMcuAdcMux_ph->{'rba_IoMcuMultiplexerAdc_2OutputConnectedTo'}{'content'};
          $muxConf_h{$muxHwunit_s}=
          {
            'MuxShortName'        => $muxShortName_s,
            'Adc_ConnectedTo_ref' => $muxConnTo_s,
          };
        }
      }
    }
    else
    {
      if ( defined ($ecuc_ph->{'rba_IoMcuMultiplexerAdc_MultiplexerRequest'} ) )
      {
        $ecucMultiplexerRequest_pa = $ecuc_ph->{'rba_IoMcuMultiplexerAdc_MultiplexerRequest'};
      }
      if (defined $ecucMultiplexerRequest_pa )
      {
        foreach my $ecucMultiplexerRequest_ph ( @$ecucMultiplexerRequest_pa )
        {
          $muxShortName_s = $ecucMultiplexerRequest_ph->{'rba_IoMcuMultiplexerAdc_MultiplexerRequest__KEY'}{'content'};
          $muxHwunit_s    = $ecucMultiplexerRequest_ph->{'rba_IoMcuMultiplexerAdc_1HardwareIndex'}{'content'};
          $muxConnTo_s    = $ecucMultiplexerRequest_ph->{'rba_IoMcuMultiplexerAdc_2OutputConnectedTo'}{'content'};
          $muxConf_h{$muxHwunit_s}=
          {
            'MuxShortName'        => $muxShortName_s,
            'Adc_ConnectedTo_ref' => $muxConnTo_s,
          };
        }
      }
    }

    # Add all Multiplexer for this PostBuild configuration to the Multiplexer hash.
    $ecucDataSetMuxInfo_h{$ecucPbCfg_ShortName_s} = \%muxConf_h;
  }

  # Extract the mandatory parameters from the signal configuration
  # Loop over all available PostBuild configurations
  foreach my $ecucPostBuildConfig_ph ( @{$ecucConfig_ph} )
  {
    my $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_ph->{'rba_IoMcuAdc_ConfigSet__KEY'}{'content'};
    my %signals_h;

    # Loop over all available signal configurations
    foreach my $ecucIoMcuAdcSignal_ph ( @{$ecucPostBuildConfig_ph->{'rba_IoMcuAdc_SignalAdc'}} )
    {
       my $ecucIoMcuAdc_triggerSource_s;
       my $ecucIoMcuAdc_Callback_s;
       my $ecucIoMcuAdc_resolution_s;
       my $ecucIoMcuAdc_testMode_s;
       my $ecucIoMcuAdc_refVoltage_s;
       my $ecucIoMcuAdc_signalIndex_s;
       my $ecucIoMcuAdc_accessMode_s;
       my $ecucIoMcuAdc_dmaShortName_s;
       my $ecucIoMcuAdc_swShortName_s;

      # Get the Signal Short Name
      my $ecucIoMcuAdc_SignalShortName_s = $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_SignalAdc__KEY'}{'content'};

      # Get the connector info
      my $ecucIoMcuAdc_Connector_s = $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_Connector'}{'content'};
      unless ( defined $ecucIoMcuAdc_Connector_s )                # for compatibility with older IoSrv versions
      {
        $ecucIoMcuAdc_Connector_s = $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_ConnectedTo'}{'content'};
      }

      # Get the Customer Specific Name
      my $rba_IoMcuAdc_CustSpecName = $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_CustSpecName'}{'content'};

      # For Compatibility with older IoSrv Versions
      if ($rba_IoMcuAdc_RequestCompatibility_s eq 'New')
      {
        # Get the trigger source
        $ecucIoMcuAdc_triggerSource_s = $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_1TriggerSource'}{'content'};

        # Get the Call back function name
        $ecucIoMcuAdc_Callback_s = $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_2CallbackFunctionName'}{'content'};

        # Get the resolution
        my $resolution_s = $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_4Resolution'}{'content'};
        if( ($resolution_s ne 'res8') && ($resolution_s ne 'res10') && ($resolution_s ne 'res12') )
        {
          conf_process::Exit(
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "#   Unsupported resolution! Only 8, 10 or 12 bit resolution is allowed\n" .
              "#\n" .
              "#   Signal:     $ecucIoMcuAdc_SignalShortName_s\n" .
              "#   Resolution: $resolution_s\n" .
              "#   PBcfg:      $ecucPbCfg_ShortName_s\n" .
              "#\n"
          );
        }
        $resolution_s =~ s/res(\d+)/$1/;
        $ecucIoMcuAdc_resolution_s = $resolution_s;

        # Get the Testmode API
        $ecucIoMcuAdc_testMode_s = conf_process::GetBoolean (
          $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_5TestModeApi'}{'content'} );

        # Get the reference voltage
        $ecucIoMcuAdc_refVoltage_s = $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_7ReferenceVoltage'}{'content'};

        # Get the unique signal index that is used for all the datasets
        $ecucIoMcuAdc_signalIndex_s = $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_8UniqueSignalIndex'}{'content'};

        # Get the Access mode
        if ( (exists $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_8AccessMode'})
            && (defined $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_8AccessMode'}{'content'}) )
        {
           $ecucIoMcuAdc_accessMode_s = $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_8AccessMode'}{'content'};
        }
        else
        {
           $ecucIoMcuAdc_accessMode_s = "ADC_RB_ACCESS_MODE_NORMAL";
        }

        # Get the DMA Short Name
        if ( defined $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_9DmaShortName'}{'content'} )
        {
          $ecucIoMcuAdc_dmaShortName_s = $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_9DmaShortName'}{'content'};
        }

        # Get the Software Shortname
        if ( defined $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_SoftwareShortName'}{'content'} )
        {
          $ecucIoMcuAdc_swShortName_s = $ecucIoMcuAdcSignal_ph->{'rba_IoMcuAdc_SoftwareShortName'}{'content'};
        }
      }

      else
      {
        # Get Signal Request information from ECUC values
        my $ecucSignalsRequest_pa = $ecuc_ph->{'rba_IoMcuAdc_SignalRequest'};
        if ( !defined($ecucSignalsRequest_pa) )
        {
          conf_process::Exit("ERROR ($nameAction_s): No Signal Request info found in ECU configuration parameters!");
        }

        foreach my $ecucChannel_ph ( @$ecucSignalsRequest_pa )
        {
          my $nameChannel_s = $ecucChannel_ph->{'rba_IoMcuAdc_SignalRequest__KEY'}{'content'};
          if ( $ecucIoMcuAdc_SignalShortName_s eq $nameChannel_s)
          {
            # Get the trigger source
            $ecucIoMcuAdc_triggerSource_s = $ecucChannel_ph->{'rba_IoMcuAdc_1TriggerSource'}{'content'};

            # Get the Call back function name
            $ecucIoMcuAdc_Callback_s = $ecucChannel_ph->{'rba_IoMcuAdc_2CallbackFunctionName'}{'content'};

            # Get the resolution
            my $Resolution_s = $ecucChannel_ph->{'rba_IoMcuAdc_4Resolution'}{'content'};
            $Resolution_s =~ s/res(\d+)/$1/;
            $ecucIoMcuAdc_resolution_s = $Resolution_s;

            # Get the Testmode API
            $ecucIoMcuAdc_testMode_s = conf_process::GetBoolean (
              $ecucChannel_ph->{'rba_IoMcuAdc_5TestModeApi'}{'content'} );

            # Get the reference voltage
            $ecucIoMcuAdc_refVoltage_s = $ecucChannel_ph->{'rba_IoMcuAdc_7ReferenceVoltage'}{'content'};

            # Get the unique signal index that is used for all the datasets
            $ecucIoMcuAdc_signalIndex_s = $ecucChannel_ph->{'rba_IoMcuAdc_8UniqueSignalIndex'}{'content'};

            # Get the Access mode
            if ( (exists $ecucChannel_ph->{'rba_IoMcuAdc_8AccessMode'})
                && (defined $ecucChannel_ph->{'rba_IoMcuAdc_8AccessMode'}{'content'}) )
            {
              $ecucIoMcuAdc_accessMode_s = $ecucChannel_ph->{'rba_IoMcuAdc_8AccessMode'}{'content'};
            }
            else
            {
              $ecucIoMcuAdc_accessMode_s = "ADC_RB_ACCESS_MODE_NORMAL";
            }

            # Get the DMA Short Name
            if ( defined $ecucChannel_ph->{'rba_IoMcuAdc_9DmaShortName'}{'content'} )
            {
              $ecucIoMcuAdc_dmaShortName_s = $ecucChannel_ph->{'rba_IoMcuAdc_9DmaShortName'}{'content'};
            }
            last;
          }
        }
      }

      # Decode Signal-Connected to Information
      my %connectorItems_h = DecodeSignalConnector( $ecucPbCfg_ShortName_s, $ecucIoMcuAdc_SignalShortName_s,
        $ecucIoMcuAdc_Connector_s );

      # Validate the above connection
      ValidateSignalConnector($MachineFam_s, $ecucPbCfg_ShortName_s, $ecucIoMcuAdc_SignalShortName_s,
        $ecucIoMcuAdc_Connector_s, $ecucIoMcuAdc_triggerSource_s);

      # If the Signal is connected to MUX, get the connected-to info of Mux unit and validate the same
      if ( $connectorItems_h{'UnitType'} eq 'MUX' )
      {
        my $muxConnectionInfo_s = $ecucDataSetMuxInfo_h{$ecucPbCfg_ShortName_s}{$connectorItems_h{'UnitName'}}{'Adc_ConnectedTo_ref'};
        ValidateSignalConnector($MachineFam_s, $ecucPbCfg_ShortName_s, $connectorItems_h{'UnitName'},
          $muxConnectionInfo_s, $ecucIoMcuAdc_triggerSource_s);
      }

      # Check if Normal Access mode is configured for Background signals
      if (($ecucIoMcuAdc_accessMode_s ne 'ADC_RB_ACCESS_MODE_NORMAL') && ($ecucIoMcuAdc_triggerSource_s eq 'Background'))
      {
          conf_process::Exit(
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "#   The background conversion does not support DMA access or direct register access!\n" .
              "#\n" .
              "#   Connector:  $ecucIoMcuAdc_Connector_s\n" .
              "#   Signal:     $ecucIoMcuAdc_SignalShortName_s\n" .
              "#   Mode:       $ecucIoMcuAdc_accessMode_s\n" .
              "#   Trigger:    $ecucIoMcuAdc_triggerSource_s\n" .
              "#   PBcfg:      $ecucPbCfg_ShortName_s\n" .
              "#\n"
            );
      }

      # Check if resolution is 10bit for ADC10 connections
      if (($connectorItems_h{'UnitType'} eq 'ADC10') && (int($ecucIoMcuAdc_resolution_s) > 10))
      {
          conf_process::Exit(
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "#   The resolution must not exceed 10-Bit for this channel!\n" .
              "#\n" .
              "#   Connector:  $ecucIoMcuAdc_Connector_s\n" .
              "#   Signal:     $ecucIoMcuAdc_SignalShortName_s\n" .
              "#   Resolution: $ecucIoMcuAdc_resolution_s\n" .
              "#   PBcfg:      $ecucPbCfg_ShortName_s\n" .
              "#\n"
            );
      }

      # Add mandatory parameters to the signal hash
      $signals_h{$ecucIoMcuAdc_SignalShortName_s} = {
          'SignalConnector'      => $ecucIoMcuAdc_Connector_s,
          'CustSpecName'         => $rba_IoMcuAdc_CustSpecName,
          'TriggerSource'        => $ecucIoMcuAdc_triggerSource_s,
          'CallbackFunctionName' => $ecucIoMcuAdc_Callback_s,
          'Resolution'           => $ecucIoMcuAdc_resolution_s,
          'TestModeApi'          => $ecucIoMcuAdc_testMode_s,
          'ReferenceVoltage'     => $ecucIoMcuAdc_refVoltage_s,
          'UniqueSignalIndex'    => $ecucIoMcuAdc_signalIndex_s,
          'Accessmode'           => $ecucIoMcuAdc_accessMode_s
         };

      # Add Dma Short Name info to the signal hash
      if (defined $ecucIoMcuAdc_dmaShortName_s)
      {
        $signals_h{$ecucIoMcuAdc_SignalShortName_s}{'Dma_ShortName'} = $ecucIoMcuAdc_dmaShortName_s;
      }

      # Add Software Short Name info to the Signal hash
      if (defined $ecucIoMcuAdc_swShortName_s)
      {
        $signals_h{$ecucIoMcuAdc_SignalShortName_s}{'SoftwareShortName'} = $ecucIoMcuAdc_swShortName_s;
      }
    };

    # Add all signals for this PostBuild configuration to the Signals hash.
    # Even empty PostBuild configuration must get an entry in the Signals hash!
    $ecucDataSetsSignals_h{$ecucPbCfg_ShortName_s} = \%signals_h;
  };

  # Return result hash
  %result_h = (
    'DataSetsSignals'        => \%ecucDataSetsSignals_h,
    'DataSetsMuxConf'        => \%ecucDataSetMuxInfo_h,
              );
  return %result_h;
}

#---------------------------------------------------------------------------------------------------------------------
# GetPostBuildConfigSetID: Extracts the variant name from the name of a postbuild data set.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: post build dataset name [IN]
#
# Example:
# Input:   "rba_IoMcuAdc_ConfigSet_4cyl"
# Returns: "_4cyl"
#---------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
    my $nameAction_s          = $_[0];
    my $postBuildDataSetName  = $_[1];
    my $PostBuildVariant_s;

    if($postBuildDataSetName =~ /^rba_IoMcuAdc_ConfigSet$/)
    {
        $PostBuildVariant_s = "";
    }
    elsif($postBuildDataSetName =~ /^rba_IoMcuAdc_ConfigSet(_.+)$/)
    {
        $PostBuildVariant_s = $1;
    }
    else
    {
        conf_process::Exit( "ERROR ($nameAction_s): $postBuildDataSetName is not a valid PostBuild configuration name!".
                            "\nValid names are: rba_IoMcuAdc_ConfigSet or rba_IoMcuAdc_ConfigSet_<PostbuildName>");
    }

    return $PostBuildVariant_s;
}

#---------------------------------------------------------------------------------------------------------------------
# ForwardDevInfo: Pushes configuration data to the IoSigAdc module
#---------------------------------------------------------------------------------------------------------------------
sub ForwardDevInfo
{
  # Create initial log entry
  my $nameAction_s = 'rba_IoMcuAdc_ForwardDevInfo';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoMcuAdc');

  # Check if there are configuration values available
  if ( defined $ecuc_ph )
  {
    # Get general information from ECUC values
    my $ecucGeneral_ph = $ecuc_ph->{'rba_IoMcuAdc_General'};
    if ( !defined($ecucGeneral_ph) )
    {
      conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
    }

    # Validate the IoSigAdc API switch
    my $ecucIoSigAdcApi_ph = $ecucGeneral_ph->{'rba_IoMcuAdc_IoSigAdcApi'};
    my $ecucIoSigAdcApi_s = 1; # default value from ParamDef
    if ( defined($ecucIoSigAdcApi_ph) )
    {
      $ecucIoSigAdcApi_s = GetBoolean($ecucIoSigAdcApi_ph->{'content'},
        "ERROR ($nameAction_s): General Settings : Invalid setting of the IoSigAdc API parameter!");
    }

    # Check if the IoSigAdc API is enabled
    if ( $ecucIoSigAdcApi_s == 1 )
    {
      conf_process::Push("rba_IoMcuAdc",["rba_IoSigAdc"],
      {
        'rba_IoSigAdc__KEY' => {'content' => 'rba_IoSigAdc'},
        'rba_IoSigAdc_Device' => {
           'rba_IoSigAdc_Device__KEY'    => {'content' => 'ADC'},
           'rba_IoSigAdc_DeviceCompName' => {'content' => 'rba_IoMcuAdc'},
           'rba_IoSigAdc_DeviceDescName' => {'content' => 'rba_IoMcuAdc_DeviceInterface_cst'},
           'rba_IoSigAdc_DeviceHeader'   => {'content' => 'rba_IoMcuAdc.h'},
         },
      },
      '/RB/RBA/rba_IoSigAdc/EcucModuleDefs');

      conf_process::Log("Registered rba_IoMcuAdc as ADC device in rba_IoSigAdc.");

      # Special 10-Bit devices for ST required.
      if (GetMachineType() eq 'MCU_RB_ST_UC1')
      {
          conf_process::Push("rba_IoMcuAdc",["rba_IoSigAdc"],
          {
            'rba_IoSigAdc__KEY' => {'content' => 'rba_IoSigAdc'},
            'rba_IoSigAdc_Device' => {
               'rba_IoSigAdc_Device__KEY'    => {'content' => 'ADC10'},
               'rba_IoSigAdc_DeviceCompName' => {'content' => 'rba_IoMcuAdc'},
               'rba_IoSigAdc_DeviceDescName' => {'content' => 'rba_IoMcuAdc_DeviceInterface_cst'},
               'rba_IoSigAdc_DeviceHeader'   => {'content' => 'rba_IoMcuAdc.h'},
             },
          },
          '/RB/RBA/rba_IoSigAdc/EcucModuleDefs');

          conf_process::Log("Registered rba_IoMcuAdc as ADC10 device in rba_IoSigAdc.");
      }

      conf_process::Push("rba_IoMcuAdc",["rba_IoSigAdc"],
      {
        'rba_IoSigAdc__KEY' => {'content' => 'rba_IoSigAdc'},
        'rba_IoSigAdc_Device' => {
           'rba_IoSigAdc_Device__KEY'    => {'content' => 'MUX'},
            'rba_IoSigAdc_DeviceCompName' => {'content' => 'rba_IoMcuAdc'},
            'rba_IoSigAdc_DeviceDescName' => {'content' => 'rba_IoMcuAdc_DeviceInterface_cst'},
            'rba_IoSigAdc_DeviceHeader'   => {'content' => 'rba_IoMcuAdc.h'},
          },
       },
       '/RB/RBA/rba_IoSigAdc/EcucModuleDefs');

      conf_process::Log("Registered rba_IoMcuAdc as MUX device in rba_IoSigAdc.");
    }
  }
}

#---------------------------------------------------------------------------------------------------------------------
# TranslatetoUniqueChannelId: Maps the hardware connection of the analog channel to unique index.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (already prepared) Postbuild configuration hash [IN]
#
# Return Values:
# None
#---------------------------------------------------------------------------------------------------------------------
sub TranslatetoUniqueChannelId
{
  # Store supplied information
  my $nameAction_s              = $_[0];
  my $ecucConfig_ph             = $_[1];

  my $channelId_s;
  if ( defined $ecucConfig_ph )
  {
    my $MachineFam_s     = GetMachineType();
    my $MachineSubType_s = GetMachineSubType();

    # Load device package
    my %devicePackage_h = GetDevicePackage($MachineFam_s, $MachineSubType_s);

    # Loop over all PostBuild configurations
    foreach my $postBuilCfg_s ( sort( keys( %{ $ecucConfig_ph->{'DataSetsSignals'} } ) ) )
    {
      # Extract the hash containing the signals for this postbuild configuration
      my $signals_h = $ecucConfig_ph->{'DataSetsSignals'}{$postBuilCfg_s};

      # Loop over all signals
      foreach my $signalName_s ( sort( keys(%{$signals_h}) ) )
      {
        # Extract the hash containing one signal
        my $signal_h          = $signals_h->{$signalName_s};
        my $signalconnected_s = $signal_h->{'SignalConnector'};
        my $triggerType_s     = $signal_h->{'TriggerSource'};

        my %connectorItems_h = DecodeSignalConnector( $postBuilCfg_s, $signalName_s, $signalconnected_s );

        if ($triggerType_s eq 'Background')
        {

          # Add a new key 'Adc_ChannelConnect_ref' to store the actual connected-to info.
          # Content of the key 'SignalConnector' will be changed based on the look-up table data.
          $signal_h->{'Adc_ChannelConnect_ref'} = $signalconnected_s;

          if (($connectorItems_h{'UnitType'} eq 'ADC') || ($connectorItems_h{'UnitType'} eq 'ADC10'))
          {
              if ( ( exists ($devicePackage_h{$signalconnected_s}) ) &&
                 ( defined ($devicePackage_h{$signalconnected_s}{'ChannelId'}) ) )
              {

                  # For compatibility with JDP concatenate with _B_, check is already done.
                  # Update the key 'SignalConnector' with ChannelId info from the JDP/IFX look up table
                  $signal_h->{'SignalConnector'} = $connectorItems_h{'UnitType'}
                                                 .'_B_'
                                                 .$devicePackage_h{$signalconnected_s}{'ChannelId'};
              }
              elsif ( ( exists ($devicePackage_h{$signalconnected_s}) ) &&
                    ( ( defined ($devicePackage_h{$signalconnected_s}{'AN'}) ) ||
                      ( defined ($devicePackage_h{$signalconnected_s}{'synonym'}) ) ) )
              {

                  # Do nothing. Retain the 'SignalConnector' info as it is. (For ST devices)
                  # Keys 'SignalConnector' and 'Adc_ChannelConnect_ref' will contain the same info.
              }
              else
              {
                conf_process::Exit(
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   The following analog channel is not available for machine subtype $MachineSubType_s!\n" .
                    "#\n" .
                    "#   Connector: $signal_h->{'Adc_ChannelConnect_ref'}\n" .
                    "#   Signal:    $signalName_s\n" .
                    "#   PBcfg:     $postBuilCfg_s\n" .
                    "#\n"
                  );
              }
          }

          elsif ($connectorItems_h{'UnitType'} eq 'MUX')
          {
            # Get the connected-to info of the MUX unit.
            $signalconnected_s = $ecucConfig_ph->{'DataSetsMuxConf'}{$postBuilCfg_s}{$connectorItems_h{'UnitName'}}{'Adc_ConnectedTo_ref'};

            if ($signalconnected_s =~ /^(ADC_([\d]+|B))_*./)
            {
              if ( ( exists ($devicePackage_h{$signalconnected_s}) ) &&
                 ( defined ($devicePackage_h{$signalconnected_s}{'ChannelId'}) ) )
              {

                  # Add a new key 'MuxConnectedTo' to store the ChannelId info from the JDP/IFX look up table
                  $ecucConfig_ph->{'DataSetsMuxConf'}{$postBuilCfg_s}{$connectorItems_h{'UnitName'}}{'MuxConnectedTo'}
                      = 'ADC_B_'.$devicePackage_h{$signalconnected_s}{'ChannelId'};
              }
              elsif ( ( exists ($devicePackage_h{$signalconnected_s}) ) &&
                    ( ( defined ($devicePackage_h{$signalconnected_s}{'AN'}) ) ||
                      ( defined ($devicePackage_h{$signalconnected_s}{'synonym'}) ) ) )
              {

                  # Do nothing. Copy the 'Adc_ConnectedTo_ref' info to the new key 'MuxConnectedTo'. (For ST devices)
                  $ecucConfig_ph->{'DataSetsMuxConf'}{$postBuilCfg_s}{$connectorItems_h{'UnitName'}}{'MuxConnectedTo'} =
                    $signalconnected_s;
              }
              else
              {
                conf_process::Exit(
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   The following multiplexer is not connectable for machine subtype $MachineSubType_s (no analog channel found)!\n" .
                    "#\n" .
                    "#   Connector: $ecucConfig_ph->{'DataSetsMuxConf'}{$postBuilCfg_s}{$connectorItems_h{'UnitName'}}{'Adc_ConnectedTo_ref'}\n" .
                    "#   Signal:    $signalName_s\n" .
                    "#   MUX unit:  $connectorItems_h{'UnitName'}\n" .
                    "#   PBcfg:     $postBuilCfg_s\n" .
                    "#\n"
                  );
              }
            }
          }
        }

        elsif (   ($triggerType_s eq 'ADC_Timer_Trigger1') || ($triggerType_s eq 'ADC_Timer_Trigger2')
               || ($triggerType_s eq 'ADC_Event_Trigger1') || ($triggerType_s eq 'ADC_Event_Trigger2')
               || ($triggerType_s eq 'Software') )
        {
          $signal_h->{'Adc_ChannelConnect_ref'} = $signalconnected_s;
          if (($connectorItems_h{'UnitType'} eq 'ADC') || ($connectorItems_h{'UnitType'} eq 'ADC10'))
          {
            #check if channel is not available
            unless (exists $devicePackage_h{$signalconnected_s})
            {
              conf_process::Exit(
                  "#\n" .
                  "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                  "#\n" .
                  "#   The analog channel is not available for use with selected trigger type!\n" .
                  "#\n" .
                  "#   Connector: $signalconnected_s\n" .
                  "#   Signal:    $signalName_s\n" .
                  "#   Trigger:   $triggerType_s\n" .
                  "#   PBcfg:     $postBuilCfg_s\n" .
                  "#\n"
                );
            }

            if ($MachineFam_s eq 'MCU_RB_JDP_UC1')
            {
              #check if only background is allowed
              if ( grep{$_ eq $signalconnected_s} @{$devicePackage_h{'SARADC_B'}} )
              {
                conf_process::Exit(
                    "#\n" .
                    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                    "#\n" .
                    "#   The analog channel is available for use with background trigger only!\n" .
                    "#\n" .
                    "#   Connector: $signalconnected_s\n" .
                    "#   Signal:    $signalName_s\n" .
                    "#   Trigger:   $triggerType_s\n" .
                    "#   PBcfg:     $postBuilCfg_s\n" .
                    "#\n"
                );
              }
            }
          }
        }

        else
        {
          conf_process::Exit(
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "#   Unknown trigger type found!\n" .
              "#\n" .
              "#   Trigger:   $triggerType_s\n" .
              "#   Signal:    $signalName_s\n" .
              "#   PBcfg:     $postBuilCfg_s\n" .
              "#\n"
          );
        }
      }
    }
  }
}

#---------------------------------------------------------------------------------------------------------------------
# GetDevicePackage: To get the device package for the selected machine subtype.
#
# Parameters:
# $_[0]: Name of the machine subtype [IN]
# $_[1]: Name of the machine family [IN]
#
# Return Value: Hash for device package.
#---------------------------------------------------------------------------------------------------------------------
sub GetDevicePackage
{
    my $MachineFam_s              = $_[0];
    my $MachineSubType_s          = $_[1];
    my $nameAction_s = (caller(1))[3] . "->" . (caller(0))[3];

    # Device mapping
    # This is used to prevent redundant packages for the devices.
    my %packageMapping_h =
    (
      'MCU_RB_IFX_UC1_DEV2_LQFP_144'        => 'IFX_DEV2_X_LQFP_144',
      'MCU_RB_IFX_UC1_DEV2_B_LQFP_144'      => 'IFX_DEV2_X_LQFP_144',
      'MCU_RB_IFX_UC1_DEV2_B_LQFP_176'      => 'IFX_DEV2_X_LQFP_176',

      'MCU_RB_IFX_UC1_DEV3_B_LQFP_176'      => 'IFX_DEV3_X_LQFP_176',
      'MCU_RB_IFX_UC1_DEV3_C_LQFP_176'      => 'IFX_DEV3_X_LQFP_176',
      'MCU_RB_IFX_UC1_DEV3_D_LQFP_176'      => 'IFX_DEV3_X_LQFP_176',
      'MCU_RB_IFX_UC1_DEV3_B_BGA_292'       => 'IFX_DEV3_X_BGA_292',
      'MCU_RB_IFX_UC1_DEV3_C_BGA_292'       => 'IFX_DEV3_X_BGA_292',
      'MCU_RB_IFX_UC1_DEV3_D_BGA_292'       => 'IFX_DEV3_X_BGA_292',

      'MCU_RB_IFX_UC1_DEV4_B_BGA_416'       => 'IFX_DEV4_X_BGA_416',
      'MCU_RB_IFX_UC1_DEV4_B_BGA_516'       => 'IFX_DEV4_X_BGA_516',

      'MCU_RB_JDP_UC1_DEV2_C2_LQFP_144'     => 'JDP_DEV2_X_LQFP_144',
      'MCU_RB_JDP_UC1_DEV2_C2_LQFP_176'     => 'JDP_DEV2_X_LQFP_176',

      'MCU_RB_JDP_UC1_DEV3_C2_LQFP_176'     => 'JDP_DEV3_X_LQFP_176',
      'MCU_RB_JDP_UC1_DEV3_C2_BGA_292'      => 'JDP_DEV3_X_BGA_292',

      'MCU_RB_JDP_UC1_DEV4_C2_BGA_416'      => 'JDP_DEV4_X_BGA_416',
      'MCU_RB_JDP_UC1_DEV4_C2_BGA_516'      => 'JDP_DEV4_X_BGA_516',

      'MCU_RB_ST_UC1_DEV3PLUS_C1_BGA_292'   => 'ST_DEV3PLUS_X_BGA_292',
      'MCU_RB_ST_UC1_DEV3PLUS_C1_LQFP_176'  => 'ST_DEV3PLUS_X_LQFP_176',
    );

    # Find mapped package for different machine subtypes
    my $mappedPackage_s = "";
    if (exists $packageMapping_h{$MachineSubType_s})
    {
        $mappedPackage_s = $packageMapping_h{$MachineSubType_s};
    }
    else
    {
        conf_process::Exit(
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   Package mapping for machine subtype $MachineSubType_s (machine family $MachineFam_s) not yet supported from script!\n" .
          "#\n"
      );
    }

    # Load device package
    my %devicePackage_h;
    if ($mappedPackage_s eq 'IFX_DEV2_X_LQFP_144')
    {
      %devicePackage_h =
      (
        'ADC_0_0'  => {'ChannelId' => 0},
        'ADC_0_1'  => {'ChannelId' => 1},
        'ADC_0_2'  => {'ChannelId' => 2},
        'ADC_0_3'  => {'ChannelId' => 3},
        'ADC_0_4'  => {'ChannelId' => 4},
        'ADC_0_5'  => {'ChannelId' => 5},
        'ADC_0_6'  => {'ChannelId' => 6},
        'ADC_0_7'  => {'ChannelId' => 7},
        'ADC_0_8'  => {'ChannelId' => 8},
         ## AN9 does not exist in document!!!
        'ADC_0_10' => {'ChannelId' => 10},
        'ADC_0_11' => {'ChannelId' => 11},
        'ADC_0_12' => {'ChannelId' => 12},
        'ADC_0_13' => {'ChannelId' => 13},
         ## AN14-15 does not exist in document!!!

        'ADC_1_0'  => {'ChannelId' => 16},
        'ADC_1_1'  => {'ChannelId' => 17},
         ## AN18-19 does not exist in document!!!
        'ADC_1_4'  => {'ChannelId' => 20},
        'ADC_1_5'  => {'ChannelId' => 21},
         ## AN22-23 does not exist in document!!!
        'ADC_1_8'  => {'ChannelId' => 24, 'PortConnection' => 'PORT_40_00'},
        'ADC_1_9'  => {'ChannelId' => 25, 'PortConnection' => 'PORT_40_01'},
         ## AN26-31 does not exist in document!!!

         ## AN32-34 does not exist in document!!!
        'ADC_2_3'  => {'ChannelId' => 35},
        'ADC_2_4'  => {'ChannelId' => 36, 'PortConnection' => 'PORT_40_06'},
        'ADC_2_5'  => {'ChannelId' => 37, 'PortConnection' => 'PORT_40_07'},
        'ADC_2_6'  => {'ChannelId' => 38, 'PortConnection' => 'PORT_40_08'},
        'ADC_2_7'  => {'ChannelId' => 39, 'PortConnection' => 'PORT_40_09'},
         ## AN40-41 does not exist in document!!!
        'ADC_2_10' => {'ChannelId' => 42},
        'ADC_2_11' => {'ChannelId' => 43},
        'ADC_2_12' => {'ChannelId' => 44},
        'ADC_2_13' => {'ChannelId' => 45},
        'ADC_2_14' => {'ChannelId' => 46},
        'ADC_2_15' => {'ChannelId' => 47},

        'ADC_3_0'  => {'ChannelId' => 48, 'PortConnection' => 'PORT_00_12'},
         ## AN49-50 does not exist in document!!!
        'ADC_3_3'  => {'ChannelId' => 51, 'PortConnection' => 'PORT_00_09'},
        'ADC_3_4'  => {'ChannelId' => 52, 'PortConnection' => 'PORT_00_08'},
        'ADC_3_5'  => {'ChannelId' => 53, 'PortConnection' => 'PORT_00_07'},
        'ADC_3_6'  => {'ChannelId' => 54, 'PortConnection' => 'PORT_00_06'},
        'ADC_3_7'  => {'ChannelId' => 55, 'PortConnection' => 'PORT_00_05'},
        'ADC_3_8'  => {'ChannelId' => 56, 'PortConnection' => 'PORT_00_04'},
        'ADC_3_9'  => {'ChannelId' => 57, 'PortConnection' => 'PORT_00_03'},
        'ADC_3_10' => {'ChannelId' => 58, 'PortConnection' => 'PORT_00_02'},
        'ADC_3_11' => {'ChannelId' => 59, 'PortConnection' => 'PORT_00_01'},
         ## AN60-63 does not exist in document!!!
      );
    }
    elsif ($mappedPackage_s eq 'IFX_DEV2_X_LQFP_176')
    {
      %devicePackage_h =
      (
        'ADC_0_0'  => {'ChannelId' => 0},
        'ADC_0_1'  => {'ChannelId' => 1},
        'ADC_0_2'  => {'ChannelId' => 2},
        'ADC_0_3'  => {'ChannelId' => 3},
        'ADC_0_4'  => {'ChannelId' => 4},
        'ADC_0_5'  => {'ChannelId' => 5},
        'ADC_0_6'  => {'ChannelId' => 6},
        'ADC_0_7'  => {'ChannelId' => 7},
        'ADC_0_8'  => {'ChannelId' => 8},
         ## AN9 does not exist in document!!!
        'ADC_0_10' => {'ChannelId' => 10},
        'ADC_0_11' => {'ChannelId' => 11},
        'ADC_0_12' => {'ChannelId' => 12},
        'ADC_0_13' => {'ChannelId' => 13},
         ## AN14-15 does not exist in document!!!

        'ADC_1_0'  => {'ChannelId' => 16},
        'ADC_1_1'  => {'ChannelId' => 17},
        'ADC_1_2'  => {'ChannelId' => 18},
        'ADC_1_3'  => {'ChannelId' => 19},
        'ADC_1_4'  => {'ChannelId' => 20},
        'ADC_1_5'  => {'ChannelId' => 21},
         ## AN22-23 does not exist in document!!!
        'ADC_1_8'  => {'ChannelId' => 24, 'PortConnection' => 'PORT_40_00'},
        'ADC_1_9'  => {'ChannelId' => 25, 'PortConnection' => 'PORT_40_01'},
        'ADC_1_10' => {'ChannelId' => 26, 'PortConnection' => 'PORT_40_02'},
        'ADC_1_11' => {'ChannelId' => 27, 'PortConnection' => 'PORT_40_03'},
        'ADC_1_12' => {'ChannelId' => 28},
        'ADC_1_13' => {'ChannelId' => 29},
         ## AN30-31 does not exist in document!!!

        'ADC_2_0'  => {'ChannelId' => 32},
        'ADC_2_1'  => {'ChannelId' => 33},
         ## AN34 does not exist in document!!!
        'ADC_2_3'  => {'ChannelId' => 35},
        'ADC_2_4'  => {'ChannelId' => 36, 'PortConnection' => 'PORT_40_06'},
        'ADC_2_5'  => {'ChannelId' => 37, 'PortConnection' => 'PORT_40_07'},
        'ADC_2_6'  => {'ChannelId' => 38, 'PortConnection' => 'PORT_40_08'},
        'ADC_2_7'  => {'ChannelId' => 39, 'PortConnection' => 'PORT_40_09'},
         ## AN40-41 does not exist in document!!!
        'ADC_2_10' => {'ChannelId' => 42},
        'ADC_2_11' => {'ChannelId' => 43},
        'ADC_2_12' => {'ChannelId' => 44},
        'ADC_2_13' => {'ChannelId' => 45},
        'ADC_2_14' => {'ChannelId' => 46},
        'ADC_2_15' => {'ChannelId' => 47},

        'ADC_3_0'  => {'ChannelId' => 48, 'PortConnection' => 'PORT_00_12'},
        'ADC_3_1'  => {'ChannelId' => 49, 'PortConnection' => 'PORT_00_11'},
        'ADC_3_2'  => {'ChannelId' => 50, 'PortConnection' => 'PORT_00_10'},
        'ADC_3_3'  => {'ChannelId' => 51, 'PortConnection' => 'PORT_00_09'},
        'ADC_3_4'  => {'ChannelId' => 52, 'PortConnection' => 'PORT_00_08'},
        'ADC_3_5'  => {'ChannelId' => 53, 'PortConnection' => 'PORT_00_07'},
        'ADC_3_6'  => {'ChannelId' => 54, 'PortConnection' => 'PORT_00_06'},
        'ADC_3_7'  => {'ChannelId' => 55, 'PortConnection' => 'PORT_00_05'},
        'ADC_3_8'  => {'ChannelId' => 56, 'PortConnection' => 'PORT_00_04'},
        'ADC_3_9'  => {'ChannelId' => 57, 'PortConnection' => 'PORT_00_03'},
        'ADC_3_10' => {'ChannelId' => 58, 'PortConnection' => 'PORT_00_02'},
        'ADC_3_11' => {'ChannelId' => 59, 'PortConnection' => 'PORT_00_01'},
         ## AN60-63 does not exist in document!!!
      );
    }
    elsif ($mappedPackage_s eq 'IFX_DEV3_X_LQFP_176')
    {
      %devicePackage_h =
      (
        'ADC_0_0' => {'ChannelId' => 0},
        'ADC_0_1' => {'ChannelId' => 1},
        'ADC_0_2' => {'ChannelId' => 2},
        'ADC_0_3' => {'ChannelId' => 3},
        'ADC_0_4' => {'ChannelId' => 4},
        'ADC_0_5' => {'ChannelId' => 5},
        'ADC_0_6' => {'ChannelId' => 6},
        'ADC_0_7' => {'ChannelId' => 7},

        'ADC_1_0' => {'ChannelId' => 16},
         ## AN17 does not exist in document!!!
        'ADC_1_2' => {'ChannelId' => 18},
        'ADC_1_3' => {'ChannelId' => 19},
        'ADC_1_4' => {'ChannelId' => 20},
        'ADC_1_5' => {'ChannelId' => 21},
         ## AN22-23 does not exist in document!!!

        'ADC_2_0' => {'ChannelId' => 32},
        'ADC_2_1' => {'ChannelId' => 33},
        'ADC_2_2' => {'ChannelId' => 34},
        'ADC_2_3' => {'ChannelId' => 35},
        'ADC_2_4' => {'ChannelId' => 36},
        'ADC_2_5' => {'ChannelId' => 37},
         ## AN38-39 does not exist in document!!!

        'ADC_3_0' => {'ChannelId' => 48, 'PortConnection' => 'PORT_40_00'},
        'ADC_3_1' => {'ChannelId' => 49, 'PortConnection' => 'PORT_40_01'},
        'ADC_3_2' => {'ChannelId' => 50, 'PortConnection' => 'PORT_40_02'},
        'ADC_3_3' => {'ChannelId' => 51, 'PortConnection' => 'PORT_40_03'},
        'ADC_3_4' => {'ChannelId' => 52},
        'ADC_3_5' => {'ChannelId' => 53},
         ## AN54-55 does not exist in document!!!

        'ADC_4_0' => {'ChannelId' => 64, 'PortConnection' => 'PORT_40_04'},
        'ADC_4_1' => {'ChannelId' => 65, 'PortConnection' => 'PORT_40_05'},
         ## AN66 does not exist in document!!!
        'ADC_4_3' => {'ChannelId' => 67},
        'ADC_4_4' => {'ChannelId' => 68, 'PortConnection' => 'PORT_40_06'},
        'ADC_4_5' => {'ChannelId' => 69, 'PortConnection' => 'PORT_40_07'},
        'ADC_4_6' => {'ChannelId' => 70, 'PortConnection' => 'PORT_40_08'},
        'ADC_4_7' => {'ChannelId' => 71, 'PortConnection' => 'PORT_40_09'},

         ## AN80-83 does not exist in document!!!
        'ADC_5_4' => {'ChannelId' => 84},
        'ADC_5_5' => {'ChannelId' => 85},
        'ADC_5_6' => {'ChannelId' => 86},
        'ADC_5_7' => {'ChannelId' => 87},

        'ADC_6_0' => {'ChannelId' => 96,  'PortConnection' => 'PORT_00_12'},
        'ADC_6_1' => {'ChannelId' => 97,  'PortConnection' => 'PORT_00_11'},
        'ADC_6_2' => {'ChannelId' => 98,  'PortConnection' => 'PORT_00_10'},
        'ADC_6_3' => {'ChannelId' => 99,  'PortConnection' => 'PORT_00_09'},
        'ADC_6_4' => {'ChannelId' => 100, 'PortConnection' => 'PORT_00_08'},
        'ADC_6_5' => {'ChannelId' => 101, 'PortConnection' => 'PORT_00_07'},
         ## AN102-103 does not exist in document!!!

        'ADC_7_0' => {'ChannelId' => 112, 'PortConnection' => 'PORT_00_06'},
        'ADC_7_1' => {'ChannelId' => 113, 'PortConnection' => 'PORT_00_05'},
        'ADC_7_2' => {'ChannelId' => 114, 'PortConnection' => 'PORT_00_04'},
        'ADC_7_3' => {'ChannelId' => 115, 'PortConnection' => 'PORT_00_03'},
        'ADC_7_4' => {'ChannelId' => 116, 'PortConnection' => 'PORT_00_02'},
        'ADC_7_5' => {'ChannelId' => 117, 'PortConnection' => 'PORT_00_01'},
         ## AN118-119 does not exist in document!!!
      );
    }
    elsif ($mappedPackage_s eq 'IFX_DEV3_X_BGA_292')
    {
      %devicePackage_h =
      (
        'ADC_0_0' => {'ChannelId' => 0},
        'ADC_0_1' => {'ChannelId' => 1},
        'ADC_0_2' => {'ChannelId' => 2},
        'ADC_0_3' => {'ChannelId' => 3},
        'ADC_0_4' => {'ChannelId' => 4},
        'ADC_0_5' => {'ChannelId' => 5},
        'ADC_0_6' => {'ChannelId' => 6},
        'ADC_0_7' => {'ChannelId' => 7},

        'ADC_1_0' => {'ChannelId' => 16},
        'ADC_1_1' => {'ChannelId' => 17},
        'ADC_1_2' => {'ChannelId' => 18},
        'ADC_1_3' => {'ChannelId' => 19},
        'ADC_1_4' => {'ChannelId' => 20},
        'ADC_1_5' => {'ChannelId' => 21},
        'ADC_1_6' => {'ChannelId' => 22},
        'ADC_1_7' => {'ChannelId' => 23},

        'ADC_2_0' => {'ChannelId' => 32},
        'ADC_2_1' => {'ChannelId' => 33},
        'ADC_2_2' => {'ChannelId' => 34},
        'ADC_2_3' => {'ChannelId' => 35},
        'ADC_2_4' => {'ChannelId' => 36},
        'ADC_2_5' => {'ChannelId' => 37},
        'ADC_2_6' => {'ChannelId' => 38},
        'ADC_2_7' => {'ChannelId' => 39},

        'ADC_3_0' => {'ChannelId' => 48, 'PortConnection' => 'PORT_40_00'},
        'ADC_3_1' => {'ChannelId' => 49, 'PortConnection' => 'PORT_40_01'},
        'ADC_3_2' => {'ChannelId' => 50, 'PortConnection' => 'PORT_40_02'},
        'ADC_3_3' => {'ChannelId' => 51, 'PortConnection' => 'PORT_40_03'},
        'ADC_3_4' => {'ChannelId' => 52},
        'ADC_3_5' => {'ChannelId' => 53},
        'ADC_3_6' => {'ChannelId' => 54},
        'ADC_3_7' => {'ChannelId' => 55},

        'ADC_4_0' => {'ChannelId' => 64, 'PortConnection' => 'PORT_40_04'},
        'ADC_4_1' => {'ChannelId' => 65, 'PortConnection' => 'PORT_40_05'},
        'ADC_4_2' => {'ChannelId' => 66},
        'ADC_4_3' => {'ChannelId' => 67},
        'ADC_4_4' => {'ChannelId' => 68, 'PortConnection' => 'PORT_40_06'},
        'ADC_4_5' => {'ChannelId' => 69, 'PortConnection' => 'PORT_40_07'},
        'ADC_4_6' => {'ChannelId' => 70, 'PortConnection' => 'PORT_40_08'},
        'ADC_4_7' => {'ChannelId' => 71, 'PortConnection' => 'PORT_40_09'},

        'ADC_5_0' => {'ChannelId' => 80},
        'ADC_5_1' => {'ChannelId' => 81},
        'ADC_5_2' => {'ChannelId' => 82},
        'ADC_5_3' => {'ChannelId' => 83},
        'ADC_5_4' => {'ChannelId' => 84},
        'ADC_5_5' => {'ChannelId' => 85},
        'ADC_5_6' => {'ChannelId' => 86},
        'ADC_5_7' => {'ChannelId' => 87},

        'ADC_6_0' => {'ChannelId' => 96,  'PortConnection' => 'PORT_00_12'},
        'ADC_6_1' => {'ChannelId' => 97,  'PortConnection' => 'PORT_00_11'},
        'ADC_6_2' => {'ChannelId' => 98,  'PortConnection' => 'PORT_00_10'},
        'ADC_6_3' => {'ChannelId' => 99,  'PortConnection' => 'PORT_00_09'},
        'ADC_6_4' => {'ChannelId' => 100, 'PortConnection' => 'PORT_00_08'},
        'ADC_6_5' => {'ChannelId' => 101, 'PortConnection' => 'PORT_00_07'},
         ## AN102-103 does not exist in document!!!

        'ADC_7_0' => {'ChannelId' => 112, 'PortConnection' => 'PORT_00_06'},
        'ADC_7_1' => {'ChannelId' => 113, 'PortConnection' => 'PORT_00_05'},
        'ADC_7_2' => {'ChannelId' => 114, 'PortConnection' => 'PORT_00_04'},
        'ADC_7_3' => {'ChannelId' => 115, 'PortConnection' => 'PORT_00_03'},
        'ADC_7_4' => {'ChannelId' => 116, 'PortConnection' => 'PORT_00_02'},
        'ADC_7_5' => {'ChannelId' => 117, 'PortConnection' => 'PORT_00_01'},
         ## AN118-119 does not exist in document!!!
      );
    }
    elsif ($mappedPackage_s eq 'IFX_DEV4_X_BGA_416')
    {
      %devicePackage_h =
      (
        'ADC_0_0' => {'ChannelId' => 0},
        'ADC_0_1' => {'ChannelId' => 1},
        'ADC_0_2' => {'ChannelId' => 2},
        'ADC_0_3' => {'ChannelId' => 3},
        'ADC_0_4' => {'ChannelId' => 4},
        'ADC_0_5' => {'ChannelId' => 5},
        'ADC_0_6' => {'ChannelId' => 6},
        'ADC_0_7' => {'ChannelId' => 7},

        'ADC_1_0' => {'ChannelId' => 16},
        'ADC_1_1' => {'ChannelId' => 17},
        'ADC_1_2' => {'ChannelId' => 18},
        'ADC_1_3' => {'ChannelId' => 19},
         ## AN20-23 does not exist in document!!!

        'ADC_2_0' => {'ChannelId' => 32},
        'ADC_2_1' => {'ChannelId' => 33},
        'ADC_2_2' => {'ChannelId' => 34},
        'ADC_2_3' => {'ChannelId' => 35},
        'ADC_2_4' => {'ChannelId' => 36},
        'ADC_2_5' => {'ChannelId' => 37},
         ## AN38-39 does not exist in document!!!

        'ADC_3_0' => {'ChannelId' => 48, 'PortConnection' => 'PORT_40_00'},
        'ADC_3_1' => {'ChannelId' => 49, 'PortConnection' => 'PORT_40_01'},
        'ADC_3_2' => {'ChannelId' => 50, 'PortConnection' => 'PORT_40_02'},
        'ADC_3_3' => {'ChannelId' => 51, 'PortConnection' => 'PORT_40_03'},
        'ADC_3_4' => {'ChannelId' => 52},
        'ADC_3_5' => {'ChannelId' => 53},
         ## AN54-55 does not exist in document!!!

        'ADC_4_0' => {'ChannelId' => 64, 'PortConnection' => 'PORT_40_04'},
        'ADC_4_1' => {'ChannelId' => 65, 'PortConnection' => 'PORT_40_05'},
         ## AN66-67 does not exist in document!!!
        'ADC_4_4' => {'ChannelId' => 68, 'PortConnection' => 'PORT_40_06'},
        'ADC_4_5' => {'ChannelId' => 69, 'PortConnection' => 'PORT_40_07'},
         ## AN70-71 does not exist in document!!!

        'ADC_5_0' => {'ChannelId' => 80},
        'ADC_5_1' => {'ChannelId' => 81},
        'ADC_5_2' => {'ChannelId' => 82},
        'ADC_5_3' => {'ChannelId' => 83},
         ## AN84-87 does not exist in document!!!

        'ADC_6_0' => {'ChannelId' => 96,  'PortConnection' => 'PORT_00_12'},
        'ADC_6_1' => {'ChannelId' => 97,  'PortConnection' => 'PORT_00_11'},
        'ADC_6_2' => {'ChannelId' => 98,  'PortConnection' => 'PORT_00_10'},
        'ADC_6_3' => {'ChannelId' => 99,  'PortConnection' => 'PORT_00_09'},
        'ADC_6_4' => {'ChannelId' => 100, 'PortConnection' => 'PORT_00_08'},
        'ADC_6_5' => {'ChannelId' => 101, 'PortConnection' => 'PORT_00_07'},
         ## AN102-103 does not exist in document!!!

        'ADC_7_0' => {'ChannelId' => 112, 'PortConnection' => 'PORT_00_06'},
        'ADC_7_1' => {'ChannelId' => 113, 'PortConnection' => 'PORT_00_05'},
        'ADC_7_2' => {'ChannelId' => 114, 'PortConnection' => 'PORT_00_04'},
        'ADC_7_3' => {'ChannelId' => 115, 'PortConnection' => 'PORT_00_03'},
        'ADC_7_4' => {'ChannelId' => 116, 'PortConnection' => 'PORT_00_02'},
        'ADC_7_5' => {'ChannelId' => 117, 'PortConnection' => 'PORT_00_01'},
         ## AN118-119 does not exist in document!!!

        'ADC_8_0' => {'ChannelId' => 128},
        'ADC_8_1' => {'ChannelId' => 129},
         ## AN130-131 does not exist in document!!!
        'ADC_8_4' => {'ChannelId' => 132},
        'ADC_8_5' => {'ChannelId' => 133},
        'ADC_8_6' => {'ChannelId' => 134},
        'ADC_8_7' => {'ChannelId' => 135},

        'ADC_9_0' => {'ChannelId' => 144},
        'ADC_9_1' => {'ChannelId' => 145},
         ## AN146-147 does not exist in document!!!
        'ADC_9_4' => {'ChannelId' => 148},
        'ADC_9_5' => {'ChannelId' => 149},
         ## AN150-151 does not exist in document!!!

        'ADC_10_0' => {'ChannelId' => 160},
        'ADC_10_1' => {'ChannelId' => 161},
         ## AN162-163 does not exist in document!!!
        'ADC_10_4' => {'ChannelId' => 164, 'PortConnection' => 'PORT_40_11'},
        'ADC_10_5' => {'ChannelId' => 165, 'PortConnection' => 'PORT_40_12'},
        'ADC_10_6' => {'ChannelId' => 166, 'PortConnection' => 'PORT_40_13'},
        'ADC_10_7' => {'ChannelId' => 167, 'PortConnection' => 'PORT_40_14'},
      );
    }
    elsif ($mappedPackage_s eq 'IFX_DEV4_X_BGA_516')
    {
      %devicePackage_h =
      (
        'ADC_0_0' => {'ChannelId' => 0},
        'ADC_0_1' => {'ChannelId' => 1},
        'ADC_0_2' => {'ChannelId' => 2},
        'ADC_0_3' => {'ChannelId' => 3},
        'ADC_0_4' => {'ChannelId' => 4},
        'ADC_0_5' => {'ChannelId' => 5},
        'ADC_0_6' => {'ChannelId' => 6},
        'ADC_0_7' => {'ChannelId' => 7},

        'ADC_1_0' => {'ChannelId' => 16},
        'ADC_1_1' => {'ChannelId' => 17},
        'ADC_1_2' => {'ChannelId' => 18},
        'ADC_1_3' => {'ChannelId' => 19},
        'ADC_1_4' => {'ChannelId' => 20},
        'ADC_1_5' => {'ChannelId' => 21},
        'ADC_1_6' => {'ChannelId' => 22},
        'ADC_1_7' => {'ChannelId' => 23},

        'ADC_2_0' => {'ChannelId' => 32},
        'ADC_2_1' => {'ChannelId' => 33},
        'ADC_2_2' => {'ChannelId' => 34},
        'ADC_2_3' => {'ChannelId' => 35},
        'ADC_2_4' => {'ChannelId' => 36},
        'ADC_2_5' => {'ChannelId' => 37},
        'ADC_2_6' => {'ChannelId' => 38},
        'ADC_2_7' => {'ChannelId' => 39},

        'ADC_3_0' => {'ChannelId' => 48, 'PortConnection' => 'PORT_40_00'},
        'ADC_3_1' => {'ChannelId' => 49, 'PortConnection' => 'PORT_40_01'},
        'ADC_3_2' => {'ChannelId' => 50, 'PortConnection' => 'PORT_40_02'},
        'ADC_3_3' => {'ChannelId' => 51, 'PortConnection' => 'PORT_40_03'},
        'ADC_3_4' => {'ChannelId' => 52},
        'ADC_3_5' => {'ChannelId' => 53},
        'ADC_3_6' => {'ChannelId' => 54},
        'ADC_3_7' => {'ChannelId' => 55},

        'ADC_4_0' => {'ChannelId' => 64, 'PortConnection' => 'PORT_40_04'},
        'ADC_4_1' => {'ChannelId' => 65, 'PortConnection' => 'PORT_40_05'},
        'ADC_4_2' => {'ChannelId' => 66},
        'ADC_4_3' => {'ChannelId' => 67},
        'ADC_4_4' => {'ChannelId' => 68, 'PortConnection' => 'PORT_40_06'},
        'ADC_4_5' => {'ChannelId' => 69, 'PortConnection' => 'PORT_40_07'},
        'ADC_4_6' => {'ChannelId' => 70, 'PortConnection' => 'PORT_40_08'},
        'ADC_4_7' => {'ChannelId' => 71, 'PortConnection' => 'PORT_40_09'},

        'ADC_5_0' => {'ChannelId' => 80},
        'ADC_5_1' => {'ChannelId' => 81},
        'ADC_5_2' => {'ChannelId' => 82},
        'ADC_5_3' => {'ChannelId' => 83},
        'ADC_5_4' => {'ChannelId' => 84},
        'ADC_5_5' => {'ChannelId' => 85},
        'ADC_5_6' => {'ChannelId' => 86},
        'ADC_5_7' => {'ChannelId' => 87},

        'ADC_6_0' => {'ChannelId' => 96,  'PortConnection' => 'PORT_00_12'},
        'ADC_6_1' => {'ChannelId' => 97,  'PortConnection' => 'PORT_00_11'},
        'ADC_6_2' => {'ChannelId' => 98,  'PortConnection' => 'PORT_00_10'},
        'ADC_6_3' => {'ChannelId' => 99,  'PortConnection' => 'PORT_00_09'},
        'ADC_6_4' => {'ChannelId' => 100, 'PortConnection' => 'PORT_00_08'},
        'ADC_6_5' => {'ChannelId' => 101, 'PortConnection' => 'PORT_00_07'},
         ## AN102-103 does not exist in document!!!

        'ADC_7_0' => {'ChannelId' => 112, 'PortConnection' => 'PORT_00_06'},
        'ADC_7_1' => {'ChannelId' => 113, 'PortConnection' => 'PORT_00_05'},
        'ADC_7_2' => {'ChannelId' => 114, 'PortConnection' => 'PORT_00_04'},
        'ADC_7_3' => {'ChannelId' => 115, 'PortConnection' => 'PORT_00_03'},
        'ADC_7_4' => {'ChannelId' => 116, 'PortConnection' => 'PORT_00_02'},
        'ADC_7_5' => {'ChannelId' => 117, 'PortConnection' => 'PORT_00_01'},
         ## AN118-119 does not exist in document!!!

        'ADC_8_0' => {'ChannelId' => 128},
        'ADC_8_1' => {'ChannelId' => 129},
        'ADC_8_2' => {'ChannelId' => 130},
        'ADC_8_3' => {'ChannelId' => 131},
        'ADC_8_4' => {'ChannelId' => 132},
        'ADC_8_5' => {'ChannelId' => 133},
        'ADC_8_6' => {'ChannelId' => 134},
        'ADC_8_7' => {'ChannelId' => 135},

        'ADC_9_0' => {'ChannelId' => 144},
        'ADC_9_1' => {'ChannelId' => 145},
        'ADC_9_2' => {'ChannelId' => 146},
        'ADC_9_3' => {'ChannelId' => 147},
        'ADC_9_4' => {'ChannelId' => 148},
        'ADC_9_5' => {'ChannelId' => 149},
        'ADC_9_6' => {'ChannelId' => 150},
        'ADC_9_7' => {'ChannelId' => 151},

        'ADC_10_0' => {'ChannelId' => 160},
        'ADC_10_1' => {'ChannelId' => 161},
        'ADC_10_2' => {'ChannelId' => 162},
        'ADC_10_3' => {'ChannelId' => 163, 'PortConnection' => 'PORT_40_10'},
        'ADC_10_4' => {'ChannelId' => 164, 'PortConnection' => 'PORT_40_11'},
        'ADC_10_5' => {'ChannelId' => 165, 'PortConnection' => 'PORT_40_12'},
        'ADC_10_6' => {'ChannelId' => 166, 'PortConnection' => 'PORT_40_13'},
        'ADC_10_7' => {'ChannelId' => 167, 'PortConnection' => 'PORT_40_14'},
      );
    }
    elsif ($mappedPackage_s eq 'JDP_DEV2_X_LQFP_144')
    {
      %devicePackage_h =
      (
        'ADC_0_0'  => {'ChannelId' => 0, 'PortConnection' => 'PORT_B_00', 'MSCR' => '16'},
        'ADC_0_1'  => {'ChannelId' => 1, 'PortConnection' => 'PORT_B_01', 'MSCR' => '17'},
        'ADC_0_2'  => {'ChannelId' => 2, 'PortConnection' => 'PORT_B_02', 'MSCR' => '18'},
        'ADC_0_3'  => {'ChannelId' => 3, 'PortConnection' => 'PORT_B_03', 'MSCR' => '19'},
        'ADC_0_4'  => {'ChannelId' => 4, 'PortConnection' => 'PORT_D_11', 'MSCR' => '59'},
        'ADC_0_5'  => {'ChannelId' => 5, 'PortConnection' => 'PORT_E_13', 'MSCR' => '77'},
        'ADC_0_6'  => {'ChannelId' => 6, 'PortConnection' => 'PORT_B_04', 'MSCR' => '20'},
        'ADC_0_7'  => {'ChannelId' => 7, 'PortConnection' => 'PORT_E_14', 'MSCR' => '78'},
        'ADC_0_8'  => {'ChannelId' => 8, 'PortConnection' => 'PORT_E_15', 'MSCR' => '79'},
         ## AN9 does not exist in document!!!
        'ADC_0_10' => {'ChannelId' => 10, 'PortConnection' => 'PORT_G_12', 'MSCR' => '108'},
        'ADC_0_11' => {'ChannelId' => 11, 'PortConnection' => 'PORT_G_11', 'MSCR' => '107'},
        'ADC_0_12' => {'ChannelId' => 12, 'PortConnection' => 'PORT_G_10', 'MSCR' => '106'},
        'ADC_0_13' => {'ChannelId' => 13, 'PortConnection' => 'PORT_G_09', 'MSCR' => '105'},
         ## AN14-15 does not exist in document!!!

        'ADC_2_0'  => {'ChannelId' => 32, 'PortConnection' => 'PORT_G_08', 'MSCR' => '104'},
        'ADC_2_1'  => {'ChannelId' => 33, 'PortConnection' => 'PORT_G_07', 'MSCR' => '103'},
         ## AN34-35 does not exist in document!!!
        'ADC_2_4'  => {'ChannelId' => 36, 'PortConnection' => 'PORT_B_06', 'MSCR' => '22'},
        'ADC_2_5'  => {'ChannelId' => 37, 'PortConnection' => 'PORT_B_07', 'MSCR' => '23'},
         ## AN38-39 does not exist in document!!!
        'ADC_2_8'  => {'ChannelId' => 40, 'PortConnection' => 'PORT_G_06', 'MSCR' => '102'},
        'ADC_2_9'  => {'ChannelId' => 41, 'PortConnection' => 'PORT_G_05', 'MSCR' => '101'},
         ## AN42-47 does not exist in document!!!

         ## AN64-66 does not exist in document!!!
        'ADC_4_3'  => {'ChannelId' => 67, 'PortConnection' => 'PORT_B_05', 'MSCR' => '21'},
        'ADC_4_4'  => {'ChannelId' => 68, 'PortConnection' => 'PORT_B_12', 'MSCR' => '28'},
        'ADC_4_5'  => {'ChannelId' => 69, 'PortConnection' => 'PORT_B_13', 'MSCR' => '29'},
        'ADC_4_6'  => {'ChannelId' => 70, 'PortConnection' => 'PORT_B_14', 'MSCR' => '30'},
        'ADC_4_7'  => {'ChannelId' => 71, 'PortConnection' => 'PORT_B_15', 'MSCR' => '31'},
         ## AN72-75 does not exist in document!!!
        'ADC_4_12' => {'ChannelId' => 76, 'PortConnection' => 'PORT_G_04', 'MSCR' => '100'},
        'ADC_4_13' => {'ChannelId' => 77, 'PortConnection' => 'PORT_G_03', 'MSCR' => '99'},
        'ADC_4_14' => {'ChannelId' => 78, 'PortConnection' => 'PORT_G_02', 'MSCR' => '98'},
        'ADC_4_15' => {'ChannelId' => 79, 'PortConnection' => 'PORT_G_01', 'MSCR' => '97'},

        'ADC_6_0'  => {'ChannelId' => 96, 'PortConnection' => 'PORT_I_09', 'MSCR' => '137'},
         ## AN97-98 does not exist in document!!!
        'ADC_6_3'  => {'ChannelId' => 99,  'PortConnection' => 'PORT_E_04', 'MSCR' => '68'},
        'ADC_6_4'  => {'ChannelId' => 100, 'PortConnection' => 'PORT_E_03', 'MSCR' => '67'},
        'ADC_6_5'  => {'ChannelId' => 101, 'PortConnection' => 'PORT_D_13', 'MSCR' => '61'},
         ## AN102-103 does not exist in document!!!
        'ADC_6_8'  => {'ChannelId' => 104, 'PortConnection' => 'PORT_D_12', 'MSCR' => '60'},
        'ADC_6_9'  => {'ChannelId' => 105, 'PortConnection' => 'PORT_E_02', 'MSCR' => '66'},
        'ADC_6_10' => {'ChannelId' => 106, 'PortConnection' => 'PORT_E_01', 'MSCR' => '65'},
        'ADC_6_11' => {'ChannelId' => 107, 'PortConnection' => 'PORT_E_00', 'MSCR' => '64'},
        'ADC_6_12' => {'ChannelId' => 108, 'PortConnection' => 'PORT_C_00', 'MSCR' => '32'},
        'ADC_6_13' => {'ChannelId' => 109, 'PortConnection' => 'PORT_C_01', 'MSCR' => '33'},
         ## AN110-111 does not exist in document!!!

        'SARADC_B' => ['ADC_0_0', 'ADC_0_1', 'ADC_0_2', 'ADC_0_3',
                       'ADC_4_4', 'ADC_4_5', 'ADC_4_6', 'ADC_4_7'],
      );
    }
    elsif ($mappedPackage_s eq 'JDP_DEV2_X_LQFP_176')
    {
      %devicePackage_h =
      (
        'ADC_0_0'  => {'ChannelId' => 0, 'PortConnection' => 'PORT_B_00', 'MSCR' => '16'},
        'ADC_0_1'  => {'ChannelId' => 1, 'PortConnection' => 'PORT_B_01', 'MSCR' => '17'},
        'ADC_0_2'  => {'ChannelId' => 2, 'PortConnection' => 'PORT_B_02', 'MSCR' => '18'},
        'ADC_0_3'  => {'ChannelId' => 3, 'PortConnection' => 'PORT_B_03', 'MSCR' => '19'},
        'ADC_0_4'  => {'ChannelId' => 4, 'PortConnection' => 'PORT_D_11', 'MSCR' => '59'},
        'ADC_0_5'  => {'ChannelId' => 5, 'PortConnection' => 'PORT_E_13', 'MSCR' => '77'},
        'ADC_0_6'  => {'ChannelId' => 6, 'PortConnection' => 'PORT_B_04', 'MSCR' => '20'},
        'ADC_0_7'  => {'ChannelId' => 7, 'PortConnection' => 'PORT_E_14', 'MSCR' => '78'},
        'ADC_0_8'  => {'ChannelId' => 8, 'PortConnection' => 'PORT_E_15', 'MSCR' => '79'},
         ## AN9 does not exist in document!!!
        'ADC_0_10' => {'ChannelId' => 10, 'PortConnection' => 'PORT_G_12', 'MSCR' => '108'},
        'ADC_0_11' => {'ChannelId' => 11, 'PortConnection' => 'PORT_G_11', 'MSCR' => '107'},
        'ADC_0_12' => {'ChannelId' => 12, 'PortConnection' => 'PORT_G_10', 'MSCR' => '106'},
        'ADC_0_13' => {'ChannelId' => 13, 'PortConnection' => 'PORT_G_09', 'MSCR' => '105'},
         ## AN14-15 does not exist in document!!!

        'ADC_2_0'  => {'ChannelId' => 32, 'PortConnection' => 'PORT_G_08', 'MSCR' => '104'},
        'ADC_2_1'  => {'ChannelId' => 33, 'PortConnection' => 'PORT_G_07', 'MSCR' => '103'},
        'ADC_2_2'  => {'ChannelId' => 34, 'PortConnection' => 'PORT_I_07', 'MSCR' => '135'},
        'ADC_2_3'  => {'ChannelId' => 35, 'PortConnection' => 'PORT_I_06', 'MSCR' => '134'},
        'ADC_2_4'  => {'ChannelId' => 36, 'PortConnection' => 'PORT_B_06', 'MSCR' => '22'},
        'ADC_2_5'  => {'ChannelId' => 37, 'PortConnection' => 'PORT_B_07', 'MSCR' => '23'},
         ## AN38-39 does not exist in document!!!
        'ADC_2_8'  => {'ChannelId' => 40, 'PortConnection' => 'PORT_G_06', 'MSCR' => '102'},
        'ADC_2_9'  => {'ChannelId' => 41, 'PortConnection' => 'PORT_G_05', 'MSCR' => '101'},
        'ADC_2_10' => {'ChannelId' => 42, 'PortConnection' => 'PORT_I_05', 'MSCR' => '133'},
        'ADC_2_11' => {'ChannelId' => 43, 'PortConnection' => 'PORT_I_04', 'MSCR' => '132'},
        'ADC_2_12' => {'ChannelId' => 44, 'PortConnection' => 'PORT_I_03', 'MSCR' => '131'},
        'ADC_2_13' => {'ChannelId' => 45, 'PortConnection' => 'PORT_I_02', 'MSCR' => '130'},
         ## AN46-47 does not exist in document!!!

        'ADC_4_0'  => {'ChannelId' => 64, 'PortConnection' => 'PORT_I_01', 'MSCR' => '129'},
        'ADC_4_1'  => {'ChannelId' => 65, 'PortConnection' => 'PORT_I_00', 'MSCR' => '128'},
         ## AN66 does not exist in document!!!
        'ADC_4_3'  => {'ChannelId' => 67, 'PortConnection' => 'PORT_B_05', 'MSCR' => '21'},
        'ADC_4_4'  => {'ChannelId' => 68, 'PortConnection' => 'PORT_B_12', 'MSCR' => '28'},
        'ADC_4_5'  => {'ChannelId' => 69, 'PortConnection' => 'PORT_B_13', 'MSCR' => '29'},
        'ADC_4_6'  => {'ChannelId' => 70, 'PortConnection' => 'PORT_B_14', 'MSCR' => '30'},
        'ADC_4_7'  => {'ChannelId' => 71, 'PortConnection' => 'PORT_B_15', 'MSCR' => '31'},
         ## AN72-75 does not exist in document!!!
        'ADC_4_12' => {'ChannelId' => 76, 'PortConnection' => 'PORT_G_04', 'MSCR' => '100'},
        'ADC_4_13' => {'ChannelId' => 77, 'PortConnection' => 'PORT_G_03', 'MSCR' => '99'},
        'ADC_4_14' => {'ChannelId' => 78, 'PortConnection' => 'PORT_G_02', 'MSCR' => '98'},
        'ADC_4_15' => {'ChannelId' => 79, 'PortConnection' => 'PORT_G_01', 'MSCR' => '97'},

        'ADC_6_0'  => {'ChannelId' => 96,  'PortConnection' => 'PORT_I_09', 'MSCR' => '137'},
        'ADC_6_1'  => {'ChannelId' => 97,  'PortConnection' => 'PORT_I_08', 'MSCR' => '136'},
        'ADC_6_2'  => {'ChannelId' => 98,  'PortConnection' => 'PORT_G_00', 'MSCR' => '96'},
        'ADC_6_3'  => {'ChannelId' => 99,  'PortConnection' => 'PORT_E_04', 'MSCR' => '68'},
        'ADC_6_4'  => {'ChannelId' => 100, 'PortConnection' => 'PORT_E_03', 'MSCR' => '67'},
        'ADC_6_5'  => {'ChannelId' => 101, 'PortConnection' => 'PORT_D_13', 'MSCR' => '61'},
         ## AN102-103 does not exist in document!!!
        'ADC_6_8'  => {'ChannelId' => 104, 'PortConnection' => 'PORT_D_12', 'MSCR' => '60'},
        'ADC_6_9'  => {'ChannelId' => 105, 'PortConnection' => 'PORT_E_02', 'MSCR' => '66'},
        'ADC_6_10' => {'ChannelId' => 106, 'PortConnection' => 'PORT_E_01', 'MSCR' => '65'},
        'ADC_6_11' => {'ChannelId' => 107, 'PortConnection' => 'PORT_E_00', 'MSCR' => '64'},
        'ADC_6_12' => {'ChannelId' => 108, 'PortConnection' => 'PORT_C_00', 'MSCR' => '32'},
        'ADC_6_13' => {'ChannelId' => 109, 'PortConnection' => 'PORT_C_01', 'MSCR' => '33'},
         ## AN110-111 does not exist in document!!!

        'SARADC_B' => ['ADC_0_0', 'ADC_0_1', 'ADC_0_2', 'ADC_0_3',
                       'ADC_4_4', 'ADC_4_5', 'ADC_4_6', 'ADC_4_7'],
      );
    }
    elsif ($mappedPackage_s eq 'JDP_DEV3_X_LQFP_176')
    {
      %devicePackage_h =
      (
        'ADC_0_0' => {'ChannelId' => 0, 'PortConnection' => 'PORT_B_00', 'MSCR' => '16'},
        'ADC_0_1' => {'ChannelId' => 1, 'PortConnection' => 'PORT_B_01', 'MSCR' => '17'},
        'ADC_0_2' => {'ChannelId' => 2, 'PortConnection' => 'PORT_B_02', 'MSCR' => '18'},
        'ADC_0_3' => {'ChannelId' => 3, 'PortConnection' => 'PORT_B_03', 'MSCR' => '19'},
        'ADC_0_4' => {'ChannelId' => 4, 'PortConnection' => 'PORT_D_11', 'MSCR' => '59'},
        'ADC_0_5' => {'ChannelId' => 5, 'PortConnection' => 'PORT_E_13', 'MSCR' => '77'},
        'ADC_0_6' => {'ChannelId' => 6, 'PortConnection' => 'PORT_B_04', 'MSCR' => '20'},
        'ADC_0_7' => {'ChannelId' => 7, 'PortConnection' => 'PORT_E_14', 'MSCR' => '78'},

        'ADC_1_0' => {'ChannelId' => 16, 'PortConnection' => 'PORT_E_15', 'MSCR' => '79'},
         ## AN17 does not exist in document!!!
        'ADC_1_2' => {'ChannelId' => 18, 'PortConnection' => 'PORT_G_12', 'MSCR' => '108'},
        'ADC_1_3' => {'ChannelId' => 19, 'PortConnection' => 'PORT_G_11', 'MSCR' => '107'},
        'ADC_1_4' => {'ChannelId' => 20, 'PortConnection' => 'PORT_G_10', 'MSCR' => '106'},
        'ADC_1_5' => {'ChannelId' => 21, 'PortConnection' => 'PORT_G_09', 'MSCR' => '105'},
         ## AN22-23 does not exist in document!!!

        'ADC_2_0' => {'ChannelId' => 32, 'PortConnection' => 'PORT_G_08', 'MSCR' => '104'},
        'ADC_2_1' => {'ChannelId' => 33, 'PortConnection' => 'PORT_G_07', 'MSCR' => '103'},
        'ADC_2_2' => {'ChannelId' => 34, 'PortConnection' => 'PORT_I_07', 'MSCR' => '135'},
        'ADC_2_3' => {'ChannelId' => 35, 'PortConnection' => 'PORT_I_06', 'MSCR' => '134'},
        'ADC_2_4' => {'ChannelId' => 36, 'PortConnection' => 'PORT_B_06', 'MSCR' => '22'},
        'ADC_2_5' => {'ChannelId' => 37, 'PortConnection' => 'PORT_B_07', 'MSCR' => '23'},
         ## AN38-39 does not exist in document!!!

        'ADC_3_0' => {'ChannelId' => 48, 'PortConnection' => 'PORT_G_06', 'MSCR' => '102'},
        'ADC_3_1' => {'ChannelId' => 49, 'PortConnection' => 'PORT_G_05', 'MSCR' => '101'},
        'ADC_3_2' => {'ChannelId' => 50, 'PortConnection' => 'PORT_I_05', 'MSCR' => '133'},
        'ADC_3_3' => {'ChannelId' => 51, 'PortConnection' => 'PORT_I_04', 'MSCR' => '132'},
        'ADC_3_4' => {'ChannelId' => 52, 'PortConnection' => 'PORT_I_03', 'MSCR' => '131'},
        'ADC_3_5' => {'ChannelId' => 53, 'PortConnection' => 'PORT_I_02', 'MSCR' => '130'},
         ## AN54-55 does not exist in document!!!

        'ADC_4_0' => {'ChannelId' => 64, 'PortConnection' => 'PORT_I_01', 'MSCR' => '129'},
        'ADC_4_1' => {'ChannelId' => 65, 'PortConnection' => 'PORT_I_00', 'MSCR' => '128'},
         ## AN66 does not exist in document!!!
        'ADC_4_3' => {'ChannelId' => 67, 'PortConnection' => 'PORT_B_05', 'MSCR' => '21'},
        'ADC_4_4' => {'ChannelId' => 68, 'PortConnection' => 'PORT_B_12', 'MSCR' => '28'},
        'ADC_4_5' => {'ChannelId' => 69, 'PortConnection' => 'PORT_B_13', 'MSCR' => '29'},
        'ADC_4_6' => {'ChannelId' => 70, 'PortConnection' => 'PORT_B_14', 'MSCR' => '30'},
        'ADC_4_7' => {'ChannelId' => 71, 'PortConnection' => 'PORT_B_15', 'MSCR' => '31'},

         ## AN80-83 does not exist in document!!!
        'ADC_5_4' => {'ChannelId' => 84, 'PortConnection' => 'PORT_G_04', 'MSCR' => '100'},
        'ADC_5_5' => {'ChannelId' => 85, 'PortConnection' => 'PORT_G_03', 'MSCR' => '99'},
        'ADC_5_6' => {'ChannelId' => 86, 'PortConnection' => 'PORT_G_02', 'MSCR' => '98'},
        'ADC_5_7' => {'ChannelId' => 87, 'PortConnection' => 'PORT_G_01', 'MSCR' => '97'},

        'ADC_6_0' => {'ChannelId' => 96,  'PortConnection' => 'PORT_I_09', 'MSCR' => '137'},
        'ADC_6_1' => {'ChannelId' => 97,  'PortConnection' => 'PORT_I_08', 'MSCR' => '136'},
        'ADC_6_2' => {'ChannelId' => 98,  'PortConnection' => 'PORT_G_00', 'MSCR' => '96'},
        'ADC_6_3' => {'ChannelId' => 99,  'PortConnection' => 'PORT_E_04', 'MSCR' => '68'},
        'ADC_6_4' => {'ChannelId' => 100, 'PortConnection' => 'PORT_E_03', 'MSCR' => '67'},
        'ADC_6_5' => {'ChannelId' => 101, 'PortConnection' => 'PORT_D_13', 'MSCR' => '61'},
         ## AN102-103 does not exist in document!!!

        'ADC_7_0' => {'ChannelId' => 112, 'PortConnection' => 'PORT_D_12', 'MSCR' => '60'},
        'ADC_7_1' => {'ChannelId' => 113, 'PortConnection' => 'PORT_E_02', 'MSCR' => '66'},
        'ADC_7_2' => {'ChannelId' => 114, 'PortConnection' => 'PORT_E_01', 'MSCR' => '65'},
        'ADC_7_3' => {'ChannelId' => 115, 'PortConnection' => 'PORT_E_00', 'MSCR' => '64'},
        'ADC_7_4' => {'ChannelId' => 116, 'PortConnection' => 'PORT_C_00', 'MSCR' => '32'},
        'ADC_7_5' => {'ChannelId' => 117, 'PortConnection' => 'PORT_C_01', 'MSCR' => '33'},
         ## AN118-119 does not exist in document!!!

        'SARADC_B' => ['ADC_0_0', 'ADC_0_1', 'ADC_0_2', 'ADC_0_3',
                       'ADC_2_4', 'ADC_2_5',
                       'ADC_3_0', 'ADC_3_1',
                       'ADC_4_4', 'ADC_4_5', 'ADC_4_6', 'ADC_4_7',
                       'ADC_5_4', 'ADC_5_5', 'ADC_5_6', 'ADC_5_7',
                       'ADC_6_4', 'ADC_6_5',
                       'ADC_7_4', 'ADC_7_5'],
      );
    }
    elsif ($mappedPackage_s eq 'JDP_DEV3_X_BGA_292')
    {
      %devicePackage_h =
      (
        'ADC_0_0' => {'ChannelId' => 0, 'PortConnection' => 'PORT_B_00', 'MSCR' => '16'},
        'ADC_0_1' => {'ChannelId' => 1, 'PortConnection' => 'PORT_B_01', 'MSCR' => '17'},
        'ADC_0_2' => {'ChannelId' => 2, 'PortConnection' => 'PORT_B_02', 'MSCR' => '18'},
        'ADC_0_3' => {'ChannelId' => 3, 'PortConnection' => 'PORT_B_03', 'MSCR' => '19'},
        'ADC_0_4' => {'ChannelId' => 4, 'PortConnection' => 'PORT_D_11', 'MSCR' => '59'},
        'ADC_0_5' => {'ChannelId' => 5, 'PortConnection' => 'PORT_E_13', 'MSCR' => '77'},
        'ADC_0_6' => {'ChannelId' => 6, 'PortConnection' => 'PORT_B_04', 'MSCR' => '20'},
        'ADC_0_7' => {'ChannelId' => 7, 'PortConnection' => 'PORT_E_14', 'MSCR' => '78'},

        'ADC_1_0' => {'ChannelId' => 16, 'PortConnection' => 'PORT_E_15', 'MSCR' => '79'},
        'ADC_1_1' => {'ChannelId' => 17, 'PortConnection' => 'PORT_K_10', 'MSCR' => '170'},
        'ADC_1_2' => {'ChannelId' => 18, 'PortConnection' => 'PORT_G_12', 'MSCR' => '108'},
        'ADC_1_3' => {'ChannelId' => 19, 'PortConnection' => 'PORT_G_11', 'MSCR' => '107'},
        'ADC_1_4' => {'ChannelId' => 20, 'PortConnection' => 'PORT_G_10', 'MSCR' => '106'},
        'ADC_1_5' => {'ChannelId' => 21, 'PortConnection' => 'PORT_G_09', 'MSCR' => '105'},
        'ADC_1_6' => {'ChannelId' => 22, 'PortConnection' => 'PORT_K_11', 'MSCR' => '171'},
        'ADC_1_7' => {'ChannelId' => 23, 'PortConnection' => 'PORT_K_09', 'MSCR' => '169'},

        'ADC_2_0' => {'ChannelId' => 32, 'PortConnection' => 'PORT_G_08', 'MSCR' => '104'},
        'ADC_2_1' => {'ChannelId' => 33, 'PortConnection' => 'PORT_G_07', 'MSCR' => '103'},
        'ADC_2_2' => {'ChannelId' => 34, 'PortConnection' => 'PORT_I_07', 'MSCR' => '135'},
        'ADC_2_3' => {'ChannelId' => 35, 'PortConnection' => 'PORT_I_06', 'MSCR' => '134'},
        'ADC_2_4' => {'ChannelId' => 36, 'PortConnection' => 'PORT_B_06', 'MSCR' => '22'},
        'ADC_2_5' => {'ChannelId' => 37, 'PortConnection' => 'PORT_B_07', 'MSCR' => '23'},
        'ADC_2_6' => {'ChannelId' => 38, 'PortConnection' => 'PORT_K_08', 'MSCR' => '168'},
        'ADC_2_7' => {'ChannelId' => 39, 'PortConnection' => 'PORT_K_06', 'MSCR' => '166'},

        'ADC_3_0' => {'ChannelId' => 48, 'PortConnection' => 'PORT_G_06', 'MSCR' => '102'},
        'ADC_3_1' => {'ChannelId' => 49, 'PortConnection' => 'PORT_G_05', 'MSCR' => '101'},
        'ADC_3_2' => {'ChannelId' => 50, 'PortConnection' => 'PORT_I_05', 'MSCR' => '133'},
        'ADC_3_3' => {'ChannelId' => 51, 'PortConnection' => 'PORT_I_04', 'MSCR' => '132'},
        'ADC_3_4' => {'ChannelId' => 52, 'PortConnection' => 'PORT_I_03', 'MSCR' => '131'},
        'ADC_3_5' => {'ChannelId' => 53, 'PortConnection' => 'PORT_I_02', 'MSCR' => '130'},
        'ADC_3_6' => {'ChannelId' => 54, 'PortConnection' => 'PORT_K_07', 'MSCR' => '167'},
        'ADC_3_7' => {'ChannelId' => 55, 'PortConnection' => 'PORT_K_04', 'MSCR' => '164'},

        'ADC_4_0' => {'ChannelId' => 64, 'PortConnection' => 'PORT_I_01', 'MSCR' => '129'},
        'ADC_4_1' => {'ChannelId' => 65, 'PortConnection' => 'PORT_I_00', 'MSCR' => '128'},
        'ADC_4_2' => {'ChannelId' => 66, 'PortConnection' => 'PORT_K_05', 'MSCR' => '165'},
        'ADC_4_3' => {'ChannelId' => 67, 'PortConnection' => 'PORT_B_05', 'MSCR' => '21'},
        'ADC_4_4' => {'ChannelId' => 68, 'PortConnection' => 'PORT_B_12', 'MSCR' => '28'},
        'ADC_4_5' => {'ChannelId' => 69, 'PortConnection' => 'PORT_B_13', 'MSCR' => '29'},
        'ADC_4_6' => {'ChannelId' => 70, 'PortConnection' => 'PORT_B_14', 'MSCR' => '30'},
        'ADC_4_7' => {'ChannelId' => 71, 'PortConnection' => 'PORT_B_15', 'MSCR' => '31'},

        'ADC_5_0' => {'ChannelId' => 80, 'PortConnection' => 'PORT_K_03', 'MSCR' => '163'},
        'ADC_5_1' => {'ChannelId' => 81, 'PortConnection' => 'PORT_K_02', 'MSCR' => '162'},
        'ADC_5_2' => {'ChannelId' => 82, 'PortConnection' => 'PORT_K_01', 'MSCR' => '161'},
        'ADC_5_3' => {'ChannelId' => 83, 'PortConnection' => 'PORT_K_00', 'MSCR' => '160'},
        'ADC_5_4' => {'ChannelId' => 84, 'PortConnection' => 'PORT_G_04', 'MSCR' => '100'},
        'ADC_5_5' => {'ChannelId' => 85, 'PortConnection' => 'PORT_G_03', 'MSCR' => '99'},
        'ADC_5_6' => {'ChannelId' => 86, 'PortConnection' => 'PORT_G_02', 'MSCR' => '98'},
        'ADC_5_7' => {'ChannelId' => 87, 'PortConnection' => 'PORT_G_01', 'MSCR' => '97'},

        'ADC_6_0' => {'ChannelId' => 96,  'PortConnection' => 'PORT_I_09', 'MSCR' => '137'},
        'ADC_6_1' => {'ChannelId' => 97,  'PortConnection' => 'PORT_I_08', 'MSCR' => '136'},
        'ADC_6_2' => {'ChannelId' => 98,  'PortConnection' => 'PORT_G_00', 'MSCR' => '96'},
        'ADC_6_3' => {'ChannelId' => 99,  'PortConnection' => 'PORT_E_04', 'MSCR' => '68'},
        'ADC_6_4' => {'ChannelId' => 100, 'PortConnection' => 'PORT_E_03', 'MSCR' => '67'},
        'ADC_6_5' => {'ChannelId' => 101, 'PortConnection' => 'PORT_D_13', 'MSCR' => '61'},
         ## AN102-103 does not exist in document!!!

        'ADC_7_0' => {'ChannelId' => 112, 'PortConnection' => 'PORT_D_12', 'MSCR' => '60'},
        'ADC_7_1' => {'ChannelId' => 113, 'PortConnection' => 'PORT_E_02', 'MSCR' => '66'},
        'ADC_7_2' => {'ChannelId' => 114, 'PortConnection' => 'PORT_E_01', 'MSCR' => '65'},
        'ADC_7_3' => {'ChannelId' => 115, 'PortConnection' => 'PORT_E_00', 'MSCR' => '64'},
        'ADC_7_4' => {'ChannelId' => 116, 'PortConnection' => 'PORT_C_00', 'MSCR' => '32'},
        'ADC_7_5' => {'ChannelId' => 117, 'PortConnection' => 'PORT_C_01', 'MSCR' => '33'},
         ## AN118-119 does not exist in document!!!

        'SARADC_B' => ['ADC_0_0', 'ADC_0_1', 'ADC_0_2', 'ADC_0_3',
                       'ADC_2_4', 'ADC_2_5',
                       'ADC_3_0', 'ADC_3_1',
                       'ADC_4_4', 'ADC_4_5', 'ADC_4_6', 'ADC_4_7',
                       'ADC_5_4', 'ADC_5_5', 'ADC_5_6', 'ADC_5_7',
                       'ADC_6_4', 'ADC_6_5',
                       'ADC_7_4', 'ADC_7_5'],
      );
    }
    elsif ($mappedPackage_s eq 'JDP_DEV4_X_BGA_416')
    {
      %devicePackage_h =
      (
        'ADC_0_0' => {'ChannelId' => 0, 'PortConnection' => 'PORT_B_00', 'MSCR' => '16'},
        'ADC_0_1' => {'ChannelId' => 1, 'PortConnection' => 'PORT_B_01', 'MSCR' => '17'},
        'ADC_0_2' => {'ChannelId' => 2, 'PortConnection' => 'PORT_B_02', 'MSCR' => '18'},
        'ADC_0_3' => {'ChannelId' => 3, 'PortConnection' => 'PORT_B_03', 'MSCR' => '19'},
        'ADC_0_4' => {'ChannelId' => 4, 'PortConnection' => 'PORT_D_11', 'MSCR' => '59'},
        'ADC_0_5' => {'ChannelId' => 5, 'PortConnection' => 'PORT_E_13', 'MSCR' => '77'},
        'ADC_0_6' => {'ChannelId' => 6, 'PortConnection' => 'PORT_B_04', 'MSCR' => '20'},
        'ADC_0_7' => {'ChannelId' => 7, 'PortConnection' => 'PORT_E_14', 'MSCR' => '78'},

        'ADC_1_0' => {'ChannelId' => 16, 'PortConnection' => 'PORT_E_15', 'MSCR' => '79'},
        'ADC_1_1' => {'ChannelId' => 17, 'PortConnection' => 'PORT_K_10', 'MSCR' => '170'},
        'ADC_1_2' => {'ChannelId' => 18, 'PortConnection' => 'PORT_G_12', 'MSCR' => '108'},
        'ADC_1_3' => {'ChannelId' => 19, 'PortConnection' => 'PORT_G_11', 'MSCR' => '107'},
         ## AN20-23 does not exist in document!!!

        'ADC_2_0' => {'ChannelId' => 32, 'PortConnection' => 'PORT_G_08', 'MSCR' => '104'},
        'ADC_2_1' => {'ChannelId' => 33, 'PortConnection' => 'PORT_G_07', 'MSCR' => '103'},
        'ADC_2_2' => {'ChannelId' => 34, 'PortConnection' => 'PORT_I_07', 'MSCR' => '135'},
        'ADC_2_3' => {'ChannelId' => 35, 'PortConnection' => 'PORT_I_06', 'MSCR' => '134'},
        'ADC_2_4' => {'ChannelId' => 36, 'PortConnection' => 'PORT_B_06', 'MSCR' => '22'},
        'ADC_2_5' => {'ChannelId' => 37, 'PortConnection' => 'PORT_B_07', 'MSCR' => '23'},
         ## AN38-39 does not exist in document!!!

        'ADC_3_0' => {'ChannelId' => 48, 'PortConnection' => 'PORT_G_06', 'MSCR' => '102'},
        'ADC_3_1' => {'ChannelId' => 49, 'PortConnection' => 'PORT_G_05', 'MSCR' => '101'},
        'ADC_3_2' => {'ChannelId' => 50, 'PortConnection' => 'PORT_I_05', 'MSCR' => '133'},
        'ADC_3_3' => {'ChannelId' => 51, 'PortConnection' => 'PORT_I_04', 'MSCR' => '132'},
        'ADC_3_4' => {'ChannelId' => 52, 'PortConnection' => 'PORT_I_03', 'MSCR' => '131'},
        'ADC_3_5' => {'ChannelId' => 53, 'PortConnection' => 'PORT_I_02', 'MSCR' => '130'},
         ## AN54-55 does not exist in document!!!

        'ADC_4_0' => {'ChannelId' => 64, 'PortConnection' => 'PORT_I_01', 'MSCR' => '129'},
        'ADC_4_1' => {'ChannelId' => 65, 'PortConnection' => 'PORT_I_00', 'MSCR' => '128'},
         ## AN66-67 does not exist in document!!!
        'ADC_4_4' => {'ChannelId' => 68, 'PortConnection' => 'PORT_B_12', 'MSCR' => '28'},
        'ADC_4_5' => {'ChannelId' => 69, 'PortConnection' => 'PORT_B_13', 'MSCR' => '29'},
         ## AN70-71 does not exist in document!!!

        'ADC_5_0' => {'ChannelId' => 80, 'PortConnection' => 'PORT_K_03', 'MSCR' => '163'},
        'ADC_5_1' => {'ChannelId' => 81, 'PortConnection' => 'PORT_K_02', 'MSCR' => '162'},
        'ADC_5_2' => {'ChannelId' => 82, 'PortConnection' => 'PORT_K_01', 'MSCR' => '161'},
        'ADC_5_3' => {'ChannelId' => 83, 'PortConnection' => 'PORT_K_00', 'MSCR' => '160'},
         ## AN84-87 does not exist in document!!!

        'ADC_6_0' => {'ChannelId' => 96, 'PortConnection' => 'PORT_I_09', 'MSCR' => '137'},
        'ADC_6_1' => {'ChannelId' => 97, 'PortConnection' => 'PORT_I_08', 'MSCR' => '136'},
        'ADC_6_2' => {'ChannelId' => 98, 'PortConnection' => 'PORT_G_00', 'MSCR' => '96'},
        'ADC_6_3' => {'ChannelId' => 99, 'PortConnection' => 'PORT_E_04', 'MSCR' => '68'},
        'ADC_6_4' => {'ChannelId' => 100, 'PortConnection' => 'PORT_E_03', 'MSCR' => '67'},
        'ADC_6_5' => {'ChannelId' => 101, 'PortConnection' => 'PORT_D_13', 'MSCR' => '61'},
         ## AN102-103 does not exist in document!!!

        'ADC_7_0' => {'ChannelId'=> 112, 'PortConnection' => 'PORT_D_12', 'MSCR' => '60'},
        'ADC_7_1' => {'ChannelId'=> 113, 'PortConnection' => 'PORT_E_02', 'MSCR' => '66'},
        'ADC_7_2' => {'ChannelId'=> 114, 'PortConnection' => 'PORT_E_01', 'MSCR' => '65'},
        'ADC_7_3' => {'ChannelId'=> 115, 'PortConnection' => 'PORT_E_00', 'MSCR' => '64'},
        'ADC_7_4' => {'ChannelId'=> 116, 'PortConnection' => 'PORT_C_00', 'MSCR' => '32'},
        'ADC_7_5' => {'ChannelId'=> 117, 'PortConnection' => 'PORT_C_01', 'MSCR' => '33'},
         ## AN118-119 does not exist in document!!!

        'ADC_8_0' => {'ChannelId' => 128, 'PortConnection' => 'PORT_R_00', 'MSCR' => '241'},
        'ADC_8_1' => {'ChannelId' => 129, 'PortConnection' => 'PORT_R_01', 'MSCR' => '242'},
         ## AN130-131 does not exist in document!!!
        'ADC_8_4' => {'ChannelId' => 132, 'PortConnection' => 'PORT_R_02', 'MSCR' => '243'},
        'ADC_8_5' => {'ChannelId' => 133, 'PortConnection' => 'PORT_R_03', 'MSCR' => '244'},
        'ADC_8_6' => {'ChannelId' => 134, 'PortConnection' => 'PORT_R_04', 'MSCR' => '245'},
        'ADC_8_7' => {'ChannelId' => 135, 'PortConnection' => 'PORT_R_05', 'MSCR' => '246'},

        'ADC_9_0' => {'ChannelId' => 144, 'PortConnection' => 'PORT_R_06', 'MSCR' => '247'},
        'ADC_9_1' => {'ChannelId' => 145, 'PortConnection' => 'PORT_R_07', 'MSCR' => '248'},
         ## AN146-147 does not exist in document!!!
        'ADC_9_4' => {'ChannelId' => 148, 'PortConnection' => 'PORT_R_08', 'MSCR' => '249'},
        'ADC_9_5' => {'ChannelId' => 149, 'PortConnection' => 'PORT_R_09', 'MSCR' => '250'},
         ## AN150-151 does not exist in document!!!

        'ADC_10_0' => {'ChannelId' => 160, 'PortConnection' => 'PORT_R_10', 'MSCR' => '251'},
        'ADC_10_1' => {'ChannelId' => 161, 'PortConnection' => 'PORT_R_11', 'MSCR' => '252'},
         ## AN162-163 does not exist in document!!!
        'ADC_10_4' => {'ChannelId' => 164, 'PortConnection' => 'PORT_R_12', 'MSCR' => '253'},
        'ADC_10_5' => {'ChannelId' => 165, 'PortConnection' => 'PORT_R_13', 'MSCR' => '254'},
        'ADC_10_6' => {'ChannelId' => 166, 'PortConnection' => 'PORT_R_14', 'MSCR' => '255'},
        'ADC_10_7' => {'ChannelId' => 167, 'PortConnection' => 'PORT_R_15', 'MSCR' => '256'},

        'SARADC_B' => ['ADC_0_0',  'ADC_0_1',  'ADC_0_2',  'ADC_0_3',
                       'ADC_2_4',  'ADC_2_5',
                       'ADC_3_0',  'ADC_3_1',
                       'ADC_4_4',  'ADC_4_5',
                       'ADC_6_4',  'ADC_6_5',
                       'ADC_7_4',  'ADC_7_5',
                       'ADC_8_4',  'ADC_8_5',  'ADC_8_6',  'ADC_8_7',
                       'ADC_9_4',  'ADC_9_5',
                       'ADC_10_4', 'ADC_10_5', 'ADC_10_6', 'ADC_10_7'],
      );
    }
    elsif ($mappedPackage_s eq 'JDP_DEV4_X_BGA_516')
    {
      %devicePackage_h =
      (
        'ADC_0_0' => {'ChannelId' => 0, 'PortConnection' => 'PORT_B_00', 'MSCR' => '16'},
        'ADC_0_1' => {'ChannelId' => 1, 'PortConnection' => 'PORT_B_01', 'MSCR' => '17'},
        'ADC_0_2' => {'ChannelId' => 2, 'PortConnection' => 'PORT_B_02', 'MSCR' => '18'},
        'ADC_0_3' => {'ChannelId' => 3, 'PortConnection' => 'PORT_B_03', 'MSCR' => '19'},
        'ADC_0_4' => {'ChannelId' => 4, 'PortConnection' => 'PORT_D_11', 'MSCR' => '59'},
        'ADC_0_5' => {'ChannelId' => 5, 'PortConnection' => 'PORT_E_13', 'MSCR' => '77'},
        'ADC_0_6' => {'ChannelId' => 6, 'PortConnection' => 'PORT_B_04', 'MSCR' => '20'},
        'ADC_0_7' => {'ChannelId' => 7, 'PortConnection' => 'PORT_E_14', 'MSCR' => '78'},

        'ADC_1_0' => {'ChannelId' => 16, 'PortConnection' => 'PORT_E_15', 'MSCR' => '79'},
        'ADC_1_1' => {'ChannelId' => 17, 'PortConnection' => 'PORT_K_10', 'MSCR' => '170'},
        'ADC_1_2' => {'ChannelId' => 18, 'PortConnection' => 'PORT_G_12', 'MSCR' => '108'},
        'ADC_1_3' => {'ChannelId' => 19, 'PortConnection' => 'PORT_G_11', 'MSCR' => '107'},
        'ADC_1_4' => {'ChannelId' => 20, 'PortConnection' => 'PORT_G_10', 'MSCR' => '106'},
        'ADC_1_5' => {'ChannelId' => 21, 'PortConnection' => 'PORT_G_09', 'MSCR' => '105'},
        'ADC_1_6' => {'ChannelId' => 22, 'PortConnection' => 'PORT_K_11', 'MSCR' => '171'},
        'ADC_1_7' => {'ChannelId' => 23, 'PortConnection' => 'PORT_K_09', 'MSCR' => '169'},

        'ADC_2_0' => {'ChannelId' => 32, 'PortConnection' => 'PORT_G_08', 'MSCR' => '104'},
        'ADC_2_1' => {'ChannelId' => 33, 'PortConnection' => 'PORT_G_07', 'MSCR' => '103'},
        'ADC_2_2' => {'ChannelId' => 34, 'PortConnection' => 'PORT_I_07', 'MSCR' => '135'},
        'ADC_2_3' => {'ChannelId' => 35, 'PortConnection' => 'PORT_I_06', 'MSCR' => '134'},
        'ADC_2_4' => {'ChannelId' => 36, 'PortConnection' => 'PORT_B_06', 'MSCR' => '22'},
        'ADC_2_5' => {'ChannelId' => 37, 'PortConnection' => 'PORT_B_07', 'MSCR' => '23'},
        'ADC_2_6' => {'ChannelId' => 38, 'PortConnection' => 'PORT_K_08', 'MSCR' => '168'},
        'ADC_2_7' => {'ChannelId' => 39, 'PortConnection' => 'PORT_K_06', 'MSCR' => '166'},

        'ADC_3_0' => {'ChannelId' => 48, 'PortConnection' => 'PORT_G_06', 'MSCR' => '102'},
        'ADC_3_1' => {'ChannelId' => 49, 'PortConnection' => 'PORT_G_05', 'MSCR' => '101'},
        'ADC_3_2' => {'ChannelId' => 50, 'PortConnection' => 'PORT_I_05', 'MSCR' => '133'},
        'ADC_3_3' => {'ChannelId' => 51, 'PortConnection' => 'PORT_I_04', 'MSCR' => '132'},
        'ADC_3_4' => {'ChannelId' => 52, 'PortConnection' => 'PORT_I_03', 'MSCR' => '131'},
        'ADC_3_5' => {'ChannelId' => 53, 'PortConnection' => 'PORT_I_02', 'MSCR' => '130'},
        'ADC_3_6' => {'ChannelId' => 54, 'PortConnection' => 'PORT_K_07', 'MSCR' => '167'},
        'ADC_3_7' => {'ChannelId' => 55, 'PortConnection' => 'PORT_K_04', 'MSCR' => '164'},

        'ADC_4_0' => {'ChannelId' => 64, 'PortConnection' => 'PORT_I_01', 'MSCR' => '129'},
        'ADC_4_1' => {'ChannelId' => 65, 'PortConnection' => 'PORT_I_00', 'MSCR' => '128'},
        'ADC_4_2' => {'ChannelId' => 66, 'PortConnection' => 'PORT_K_05', 'MSCR' => '165'},
        'ADC_4_3' => {'ChannelId' => 67, 'PortConnection' => 'PORT_B_05', 'MSCR' => '21'},
        'ADC_4_4' => {'ChannelId' => 68, 'PortConnection' => 'PORT_B_12', 'MSCR' => '28'},
        'ADC_4_5' => {'ChannelId' => 69, 'PortConnection' => 'PORT_B_13', 'MSCR' => '29'},
        'ADC_4_6' => {'ChannelId' => 70, 'PortConnection' => 'PORT_B_14', 'MSCR' => '30'},
        'ADC_4_7' => {'ChannelId' => 71, 'PortConnection' => 'PORT_B_15', 'MSCR' => '31'},

        'ADC_5_0' => {'ChannelId' => 80, 'PortConnection' => 'PORT_K_03', 'MSCR' => '163'},
        'ADC_5_1' => {'ChannelId' => 81, 'PortConnection' => 'PORT_K_02', 'MSCR' => '162'},
        'ADC_5_2' => {'ChannelId' => 82, 'PortConnection' => 'PORT_K_01', 'MSCR' => '161'},
        'ADC_5_3' => {'ChannelId' => 83, 'PortConnection' => 'PORT_K_00', 'MSCR' => '160'},
        'ADC_5_4' => {'ChannelId' => 84, 'PortConnection' => 'PORT_G_04', 'MSCR' => '100'},
        'ADC_5_5' => {'ChannelId' => 85, 'PortConnection' => 'PORT_G_03', 'MSCR' => '99'},
        'ADC_5_6' => {'ChannelId' => 86, 'PortConnection' => 'PORT_G_02', 'MSCR' => '98'},
        'ADC_5_7' => {'ChannelId' => 87, 'PortConnection' => 'PORT_G_01', 'MSCR' => '97'},

        'ADC_6_0' => {'ChannelId' => 96, 'PortConnection' => 'PORT_I_09', 'MSCR' => '137'},
        'ADC_6_1' => {'ChannelId' => 97, 'PortConnection' => 'PORT_I_08', 'MSCR' => '136'},
        'ADC_6_2' => {'ChannelId' => 98, 'PortConnection' => 'PORT_G_00', 'MSCR' => '96'},
        'ADC_6_3' => {'ChannelId' => 99, 'PortConnection' => 'PORT_E_04', 'MSCR' => '68'},
        'ADC_6_4' => {'ChannelId' => 100, 'PortConnection' => 'PORT_E_03', 'MSCR' => '67'},
        'ADC_6_5' => {'ChannelId' => 101, 'PortConnection' => 'PORT_D_13', 'MSCR' => '61'},
         ## AN102-103 does not exist in document!!!

        'ADC_7_0' => {'ChannelId'=> 112, 'PortConnection' => 'PORT_D_12', 'MSCR' => '60'},
        'ADC_7_1' => {'ChannelId'=> 113, 'PortConnection' => 'PORT_E_02', 'MSCR' => '66'},
        'ADC_7_2' => {'ChannelId'=> 114, 'PortConnection' => 'PORT_E_01', 'MSCR' => '65'},
        'ADC_7_3' => {'ChannelId'=> 115, 'PortConnection' => 'PORT_E_00', 'MSCR' => '64'},
        'ADC_7_4' => {'ChannelId'=> 116, 'PortConnection' => 'PORT_C_00', 'MSCR' => '32'},
        'ADC_7_5' => {'ChannelId'=> 117, 'PortConnection' => 'PORT_C_01', 'MSCR' => '33'},
         ## AN118-119 does not exist in document!!!

        'ADC_8_0' => {'ChannelId' => 128, 'PortConnection' => 'PORT_R_00', 'MSCR' => '241'},
        'ADC_8_1' => {'ChannelId' => 129, 'PortConnection' => 'PORT_R_01', 'MSCR' => '242'},
        'ADC_8_2' => {'ChannelId' => 130, 'PortConnection' => 'PORT_X_12', 'MSCR' => '332'},
        'ADC_8_3' => {'ChannelId' => 131, 'PortConnection' => 'PORT_X_13', 'MSCR' => '333'},
        'ADC_8_4' => {'ChannelId' => 132, 'PortConnection' => 'PORT_R_02', 'MSCR' => '243'},
        'ADC_8_5' => {'ChannelId' => 133, 'PortConnection' => 'PORT_R_03', 'MSCR' => '244'},
        'ADC_8_6' => {'ChannelId' => 134, 'PortConnection' => 'PORT_R_04', 'MSCR' => '245'},
        'ADC_8_7' => {'ChannelId' => 135, 'PortConnection' => 'PORT_R_05', 'MSCR' => '246'},

        'ADC_9_0' => {'ChannelId' => 144, 'PortConnection' => 'PORT_R_06', 'MSCR' => '247'},
        'ADC_9_1' => {'ChannelId' => 145, 'PortConnection' => 'PORT_R_07', 'MSCR' => '248'},
        'ADC_9_2' => {'ChannelId' => 146, 'PortConnection' => 'PORT_X_14', 'MSCR' => '334'},
        'ADC_9_3' => {'ChannelId' => 147, 'PortConnection' => 'PORT_X_15', 'MSCR' => '335'},
        'ADC_9_4' => {'ChannelId' => 148, 'PortConnection' => 'PORT_R_08', 'MSCR' => '249'},
        'ADC_9_5' => {'ChannelId' => 149, 'PortConnection' => 'PORT_R_09', 'MSCR' => '250'},
        'ADC_9_6' => {'ChannelId' => 150, 'PortConnection' => 'PORT_Y_00', 'MSCR' => '336'},
        'ADC_9_7' => {'ChannelId' => 151, 'PortConnection' => 'PORT_Y_01', 'MSCR' => '337'},

        'ADC_10_0' => {'ChannelId' => 160, 'PortConnection' => 'PORT_R_10', 'MSCR' => '251'},
        'ADC_10_1' => {'ChannelId' => 161, 'PortConnection' => 'PORT_R_11', 'MSCR' => '252'},
        'ADC_10_2' => {'ChannelId' => 162, 'PortConnection' => 'PORT_Y_02', 'MSCR' => '338'},
        'ADC_10_3' => {'ChannelId' => 163, 'PortConnection' => 'PORT_Y_03', 'MSCR' => '339'},
        'ADC_10_4' => {'ChannelId' => 164, 'PortConnection' => 'PORT_R_12', 'MSCR' => '253'},
        'ADC_10_5' => {'ChannelId' => 165, 'PortConnection' => 'PORT_R_13', 'MSCR' => '254'},
        'ADC_10_6' => {'ChannelId' => 166, 'PortConnection' => 'PORT_R_14', 'MSCR' => '255'},
        'ADC_10_7' => {'ChannelId' => 167, 'PortConnection' => 'PORT_R_15', 'MSCR' => '256'},

        'SARADC_B' => ['ADC_0_0',  'ADC_0_1',  'ADC_0_2',  'ADC_0_3',
                       'ADC_2_4',  'ADC_2_5',
                       'ADC_3_0',  'ADC_3_1',
                       'ADC_4_4',  'ADC_4_5',  'ADC_4_6',  'ADC_4_7',
                       'ADC_5_4',  'ADC_5_5',  'ADC_5_6',  'ADC_5_7',
                       'ADC_6_4',  'ADC_6_5',
                       'ADC_7_4',  'ADC_7_5',
                       'ADC_8_4',  'ADC_8_5',  'ADC_8_6',  'ADC_8_7',
                       'ADC_9_4',  'ADC_9_5',  'ADC_9_6',  'ADC_9_7',
                       'ADC_10_4', 'ADC_10_5', 'ADC_10_6', 'ADC_10_7'],
      );
    }
    elsif ($mappedPackage_s eq 'ST_DEV3PLUS_X_BGA_292')
    {
      %devicePackage_h =
      (
      #----------------------------------------------
        'ADC_B_0' =>    {'AN' => 0, 'Bits' => 12,   'PortConnection' => 'PORT_B_00', 'MSCR' => '16'},
        'ADC_B_1' =>    {'AN' => 1, 'Bits' => 12,   'PortConnection' => 'PORT_B_01', 'MSCR' => '17'},
        'ADC_B_2' =>    {'AN' => 2, 'Bits' => 12,   'PortConnection' => 'PORT_B_02', 'MSCR' => '18'},
        'ADC_B_3' =>    {'AN' => 3, 'Bits' => 12,   'PortConnection' => 'PORT_B_03', 'MSCR' => '19'},

        'ADC_3_4' =>    {'AN' => 4, 'Bits' => 12,   'PortConnection' => 'PORT_D_11', 'MSCR' => '59'},
        'ADC_B_4' =>    {'synonym' => 'ADC_3_4'},
        'ADC_3_5' =>    {'AN' => 5, 'Bits' => 12,   'PortConnection' => 'PORT_E_13', 'MSCR' => '77'},
        'ADC_B_5' =>    {'synonym' => 'ADC_3_5'},
        'ADC_3_6' =>    {'AN' => 6, 'Bits' => 12,   'PortConnection' => 'PORT_B_04', 'MSCR' => '20'},
        'ADC_B_6' =>    {'synonym' => 'ADC_3_6'},
        'ADC_3_7' =>    {'AN' => 7, 'Bits' => 12,   'PortConnection' => 'PORT_E_14', 'MSCR' => '78'},
        'ADC_B_7' =>    {'synonym' => 'ADC_3_7'},
        #----------------------------------------------
        'ADC_0_8' =>    {'AN' => 8, 'Bits' => 12,   'PortConnection' => 'PORT_E_15', 'MSCR' => '79'},
        'ADC_B_8' =>    {'synonym' => 'ADC_0_8'},
        'ADC_0_9' =>    {'AN' => 9, 'Bits' => 12,   'PortConnection' => 'PORT_K_10', 'MSCR' => '170'},
        'ADC_B_9' =>    {'synonym' => 'ADC_0_9'},
        'ADC_0_10' =>   {'AN' => 10, 'Bits' => 12,  'PortConnection' => 'PORT_G_12', 'MSCR' => '108'},
        'ADC_B_10' =>   {'synonym' => 'ADC_0_10'},
        'ADC_0_11' =>   {'AN' => 11, 'Bits' => 12,  'PortConnection' => 'PORT_G_11', 'MSCR' => '107'},
        'ADC_B_11' =>   {'synonym' => 'ADC_0_11'},
        'ADC_0_12' =>   {'AN' => 12, 'Bits' => 12,  'PortConnection' => 'PORT_G_10', 'MSCR' => '106'},
        'ADC_B_12' =>   {'synonym' => 'ADC_0_12'},
        'ADC_0_13' =>   {'AN' => 13, 'Bits' => 12,  'PortConnection' => 'PORT_G_09', 'MSCR' => '105'},
        'ADC_B_13' =>   {'synonym' => 'ADC_0_13'},
        'ADC_0_14' =>   {'AN' => 14, 'Bits' => 12,  'PortConnection' => 'PORT_K_11', 'MSCR' => '171'},
        'ADC_B_14' =>   {'synonym' => 'ADC_0_14'},
        'ADC_0_15' =>   {'AN' => 15, 'Bits' => 12,  'PortConnection' => 'PORT_K_09', 'MSCR' => '169'},
        'ADC_B_15' =>   {'synonym' => 'ADC_0_15'},
        #----------------------------------------------
        'ADC10_0_16' => {'AN' => 16, 'Bits' => 10,  'PortConnection' => 'PORT_G_08', 'MSCR' => '104'},
        'ADC_B_16' =>   {'AN' => 16, 'Bits' => 12,  'PortConnection' => 'PORT_G_08', 'MSCR' => '104'},
        'ADC10_0_17' => {'AN' => 17, 'Bits' => 10,  'PortConnection' => 'PORT_G_07', 'MSCR' => '103'},
        'ADC_B_17' =>   {'AN' => 17, 'Bits' => 12,  'PortConnection' => 'PORT_G_07', 'MSCR' => '103'},
        'ADC10_0_18' => {'AN' => 18, 'Bits' => 10,  'PortConnection' => 'PORT_I_07', 'MSCR' => '135'},
        'ADC_B_18' =>   {'AN' => 18, 'Bits' => 12,  'PortConnection' => 'PORT_I_07', 'MSCR' => '135'},
        'ADC10_0_19' => {'AN' => 19, 'Bits' => 10,  'PortConnection' => 'PORT_I_06', 'MSCR' => '134'},
        'ADC_B_19' =>   {'AN' => 19, 'Bits' => 12,  'PortConnection' => 'PORT_I_06', 'MSCR' => '134'},

        'ADC_B_20' =>   {'AN' => 20, 'Bits' => 12,  'PortConnection' => 'PORT_B_06', 'MSCR' => '22'},
        'ADC_B_21' =>   {'AN' => 21, 'Bits' => 12,  'PortConnection' => 'PORT_B_07', 'MSCR' => '23'},

        'ADC_1_22' =>   {'AN' => 22, 'Bits' => 12,  'PortConnection' => 'PORT_K_08', 'MSCR' => '168'},
        'ADC_B_22' =>   {'synonym' => 'ADC_1_22'},
        'ADC_1_23' =>   {'AN' => 23, 'Bits' => 12,  'PortConnection' => 'PORT_K_06', 'MSCR' => '166'},
        'ADC_B_23' =>   {'synonym' => 'ADC_1_23'},
        #----------------------------------------------
        'ADC_B_24' =>   {'AN' => 24, 'Bits' => 12,  'PortConnection' => 'PORT_G_06', 'MSCR' => '102'},
        'ADC_B_25' =>   {'AN' => 25, 'Bits' => 12,  'PortConnection' => 'PORT_G_05', 'MSCR' => '101'},

        'ADC_1_26' =>   {'AN' => 26, 'Bits' => 12,  'PortConnection' => 'PORT_I_05', 'MSCR' => '133'},
        'ADC_B_26' =>   {'synonym' => 'ADC_1_26'},
        'ADC_1_27' =>   {'AN' => 27, 'Bits' => 12,  'PortConnection' => 'PORT_I_04', 'MSCR' => '132'},
        'ADC_B_27' =>   {'synonym' => 'ADC_1_27'},
        'ADC_1_28' =>   {'AN' => 28, 'Bits' => 12,  'PortConnection' => 'PORT_I_03', 'MSCR' => '131'},
        'ADC_B_28' =>   {'synonym' => 'ADC_1_28'},
        'ADC_1_29' =>   {'AN' => 29, 'Bits' => 12,  'PortConnection' => 'PORT_I_02', 'MSCR' => '130'},
        'ADC_B_29' =>   {'synonym' => 'ADC_1_29'},
        'ADC_1_30' =>   {'AN' => 30, 'Bits' => 12,  'PortConnection' => 'PORT_K_07', 'MSCR' => '167'},
        'ADC_B_30' =>   {'synonym' => 'ADC_1_30'},
        'ADC_1_31' =>   {'AN' => 31, 'Bits' => 12,  'PortConnection' => 'PORT_K_04', 'MSCR' => '164'},
        'ADC_B_31' =>   {'synonym' => 'ADC_1_31'},
        #----------------------------------------------
        'ADC10_1_32' => {'AN' => 32, 'Bits' => 10,  'PortConnection' => 'PORT_I_01', 'MSCR' => '129'},
        'ADC_B_32' =>   {'AN' => 32, 'Bits' => 12,  'PortConnection' => 'PORT_I_01', 'MSCR' => '129'},
        'ADC10_1_33' => {'AN' => 33, 'Bits' => 10,  'PortConnection' => 'PORT_I_00', 'MSCR' => '128'},
        'ADC_B_33' =>   {'AN' => 33, 'Bits' => 12,  'PortConnection' => 'PORT_I_00', 'MSCR' => '128'},
        'ADC10_1_34' => {'AN' => 34, 'Bits' => 10,  'PortConnection' => 'PORT_K_05', 'MSCR' => '165'},
        'ADC_B_34' =>   {'AN' => 34, 'Bits' => 12,  'PortConnection' => 'PORT_K_05', 'MSCR' => '165'},
        'ADC10_1_35' => {'AN' => 35, 'Bits' => 10,  'PortConnection' => 'PORT_B_05', 'MSCR' => '21'},
        'ADC_B_35' =>   {'AN' => 35, 'Bits' => 12,  'PortConnection' => 'PORT_B_05', 'MSCR' => '21'},

        'ADC_B_36' =>   {'AN' => 36, 'Bits' => 12,  'PortConnection' => 'PORT_B_12', 'MSCR' => '28'},
        'ADC_B_37' =>   {'AN' => 37, 'Bits' => 12,  'PortConnection' => 'PORT_B_13', 'MSCR' => '29'},
        'ADC_B_38' =>   {'AN' => 38, 'Bits' => 12,  'PortConnection' => 'PORT_B_14', 'MSCR' => '30'},
        'ADC_B_39' =>   {'AN' => 39, 'Bits' => 12,  'PortConnection' => 'PORT_B_15', 'MSCR' => '31'},
        #----------------------------------------------
        'ADC_2_40' =>   {'AN' => 40, 'Bits' => 12,  'PortConnection' => 'PORT_K_03', 'MSCR' => '163'},
        'ADC_B_40' =>   {'synonym' => 'ADC_2_40'},
        'ADC_2_41' =>   {'AN' => 41, 'Bits' => 12,  'PortConnection' => 'PORT_K_02', 'MSCR' => '162'},
        'ADC_B_41' =>   {'synonym' => 'ADC_2_41'},
        'ADC_2_42' =>   {'AN' => 42, 'Bits' => 12,  'PortConnection' => 'PORT_K_01', 'MSCR' => '161'},
        'ADC_B_42' =>   {'synonym' => 'ADC_2_42'},
        'ADC_2_43' =>   {'AN' => 43, 'Bits' => 12,  'PortConnection' => 'PORT_K_00', 'MSCR' => '160'},
        'ADC_B_43' =>   {'synonym' => 'ADC_2_43'},

        'ADC_B_44' =>   {'AN' => 44, 'Bits' => 12,  'PortConnection' => 'PORT_G_04', 'MSCR' => '100'},
        'ADC_B_45' =>   {'AN' => 45, 'Bits' => 12,  'PortConnection' => 'PORT_G_03', 'MSCR' => '99'},
        'ADC_B_46' =>   {'AN' => 46, 'Bits' => 12,  'PortConnection' => 'PORT_G_02', 'MSCR' => '98'},
        'ADC_B_47' =>   {'AN' => 47, 'Bits' => 12,  'PortConnection' => 'PORT_G_01', 'MSCR' => '97'},
        #----------------------------------------------
        'ADC_2_48' =>   {'AN' => 48, 'Bits' => 12,  'PortConnection' => 'PORT_I_09', 'MSCR' => '137'},
        'ADC_B_48' =>   {'synonym' => 'ADC_2_48'},
        'ADC_2_49' =>   {'AN' => 49, 'Bits' => 12,  'PortConnection' => 'PORT_I_08', 'MSCR' => '136'},
        'ADC_B_49' =>   {'synonym' => 'ADC_2_49'},
        'ADC_2_50' =>   {'AN' => 50, 'Bits' => 12,  'PortConnection' => 'PORT_G_00', 'MSCR' => '96'},
        'ADC_B_50' =>   {'synonym' => 'ADC_2_50'},
        'ADC_2_51' =>   {'AN' => 51, 'Bits' => 12,  'PortConnection' => 'PORT_E_04', 'MSCR' => '68'},
        'ADC_B_51' =>   {'synonym' => 'ADC_2_51'},

        'ADC_B_52' =>   {'AN' => 52, 'Bits' => 12,  'PortConnection' => 'PORT_E_03', 'MSCR' => '67'},
        'ADC_B_53' =>   {'AN' => 53, 'Bits' => 12,  'PortConnection' => 'PORT_D_13', 'MSCR' => '61'},

        'ADC_2_54' =>   {'AN' => 54, 'Bits' => 12,  'PortConnection' => 'PORT_M_11', 'MSCR' => '203'},
        'ADC_B_54' =>   {'synonym' => 'ADC_2_54'},
        'ADC_2_55' =>   {'AN' => 55, 'Bits' => 12,  'PortConnection' => 'PORT_M_12', 'MSCR' => '204'},
        'ADC_B_55' =>   {'synonym' => 'ADC_2_55'},
        #----------------------------------------------
        'ADC_2_56' =>   {'AN' => 56, 'Bits' => 12,  'PortConnection' => 'PORT_D_12', 'MSCR' => '60'},
        'ADC_B_56' =>   {'synonym' => 'ADC_2_56'},
        'ADC_2_57' =>   {'AN' => 57, 'Bits' => 12,  'PortConnection' => 'PORT_E_02', 'MSCR' => '66'},
        'ADC_B_57' =>   {'synonym' => 'ADC_2_57'},
        'ADC_2_58' =>   {'AN' => 58, 'Bits' => 12,  'PortConnection' => 'PORT_E_01', 'MSCR' => '65'},
        'ADC_B_58' =>   {'synonym' => 'ADC_2_58'},
        'ADC_2_59' =>   {'AN' => 59, 'Bits' => 12,  'PortConnection' => 'PORT_E_00', 'MSCR' => '64'},
        'ADC_B_59' =>   {'synonym' => 'ADC_2_59'},

        'ADC_B_60' =>   {'AN' => 60, 'Bits' => 12,  'PortConnection' => 'PORT_C_00', 'MSCR' => '32'},
        'ADC_B_61' =>   {'AN' => 61, 'Bits' => 12,  'PortConnection' => 'PORT_C_01', 'MSCR' => '33'},

        ## AN62 does not exist in document!!!
        'ADC_2_63' =>   {'AN' => 63, 'Bits' => 12,  'PortConnection' => 'PORT_L_08', 'MSCR' => '184'},
        'ADC_B_63' =>   {'synonym' => 'ADC_2_63'},
        #----------------------------------------------
        ## AN64 does not exist in document!!!
        'ADC_3_65' =>   {'AN' => 65, 'Bits' => 12,  'PortConnection' => 'PORT_C_04', 'MSCR' => '36'},
        'ADC_B_65' =>   {'synonym' => 'ADC_3_65'},
        ## AN66 does not exist in document!!!
        ## AN67 does not exist in document!!!
        'ADC_3_68' =>   {'AN' => 68, 'Bits' => 12,  'PortConnection' => 'PORT_L_02', 'MSCR' => '178'},
        'ADC_B_68' =>   {'synonym' => 'ADC_3_68'},
        'ADC_3_69' =>   {'AN' => 69, 'Bits' => 12,  'PortConnection' => 'PORT_L_03', 'MSCR' => '179'},
        'ADC_B_69' =>   {'synonym' => 'ADC_3_69'},
        'ADC_3_70' =>   {'AN' => 70, 'Bits' => 12,  'PortConnection' => 'PORT_L_04', 'MSCR' => '180'},
        'ADC_B_70' =>   {'synonym' => 'ADC_3_70'},
        'ADC_3_71' =>   {'AN' => 71, 'Bits' => 12,  'PortConnection' => 'PORT_L_05', 'MSCR' => '181'},
        'ADC_B_71' =>   {'synonym' => 'ADC_3_71'},
        #----------------------------------------------
        'ADC_3_72' =>   {'AN' => 72, 'Bits' => 12,  'PortConnection' => 'PORT_L_06', 'MSCR' => '182'},
        'ADC_B_72' =>   {'synonym' => 'ADC_3_72'},
        'ADC_3_73' =>   {'AN' => 73, 'Bits' => 12,  'PortConnection' => 'PORT_L_07', 'MSCR' => '183'},
        'ADC_B_73' =>   {'synonym' => 'ADC_3_73'},
        ## AN74 does not exist in document!!!
        ## AN75 does not exist in document!!!
        'ADC_3_76' =>   {'AN' => 76, 'Bits' => 12,  'PortConnection' => 'PORT_L_10', 'MSCR' => '186'},
        'ADC_B_76' =>   {'synonym' => 'ADC_3_76'},
        'ADC_3_77' =>   {'AN' => 77, 'Bits' => 12,  'PortConnection' => 'PORT_L_12', 'MSCR' => '188'},
        'ADC_B_77' =>   {'synonym' => 'ADC_3_77'},
        'ADC_3_78' =>   {'AN' => 78, 'Bits' => 12,  'PortConnection' => 'PORT_L_14', 'MSCR' => '190'},
        'ADC_B_78' =>   {'synonym' => 'ADC_3_78'},
        'ADC_3_79' =>   {'AN' => 79, 'Bits' => 12,  'PortConnection' => 'PORT_J_06', 'MSCR' => '150'},
        'ADC_B_79' =>   {'synonym' => 'ADC_3_79'},
        #----------------------------------------------
        ## AN80-87 does not exist in document!!!
        #----------------------------------------------
        'ADC_B_88' =>   {'AN' => 88, 'Bits' => 12,  'PortConnection' => 'PORT_B_08', 'MSCR' => '24'},
        'ADC_B_89' =>   {'AN' => 89, 'Bits' => 12,  'PortConnection' => 'PORT_B_09', 'MSCR' => '25'},
        'ADC_B_90' =>   {'AN' => 90, 'Bits' => 12,  'PortConnection' => 'PORT_B_10', 'MSCR' => '26'},
        'ADC_B_91' =>   {'AN' => 91, 'Bits' => 12,  'PortConnection' => 'PORT_B_11', 'MSCR' => '27'},
        'ADC_B_92' =>   {'AN' => 92, 'Bits' => 12,  'PortConnection' => 'PORT_D_09', 'MSCR' => '57'},
        'ADC_B_93' =>   {'AN' => 93, 'Bits' => 12,  'PortConnection' => 'PORT_D_10', 'MSCR' => '58'},
        'ADC_B_94' =>   {'AN' => 94, 'Bits' => 12,  'PortConnection' => 'PORT_F_00', 'MSCR' => '80'},
        'ADC_B_95' =>   {'AN' => 95, 'Bits' => 12,  'PortConnection' => 'PORT_F_01', 'MSCR' => '81'},
      );
    }
    elsif ($mappedPackage_s eq 'ST_DEV3PLUS_X_LQFP_176')
    {
      %devicePackage_h =
      (
        #----------------------------------------------
        'ADC_B_0' =>    {'AN' => 0, 'Bits' => 12,   'PortConnection' => 'PORT_B_00', 'MSCR' => '16'},
        'ADC_B_1' =>    {'AN' => 1, 'Bits' => 12,   'PortConnection' => 'PORT_B_01', 'MSCR' => '17'},
        'ADC_B_2' =>    {'AN' => 2, 'Bits' => 12,   'PortConnection' => 'PORT_B_02', 'MSCR' => '18'},
        'ADC_B_3' =>    {'AN' => 3, 'Bits' => 12,   'PortConnection' => 'PORT_B_03', 'MSCR' => '19'},

        'ADC_3_4' =>    {'AN' => 4, 'Bits' => 12,   'PortConnection' => 'PORT_D_11', 'MSCR' => '59'},
        'ADC_B_4' =>    {'synonym' => 'ADC_3_4'},
        'ADC_3_5' =>    {'AN' => 5, 'Bits' => 12,   'PortConnection' => 'PORT_E_13', 'MSCR' => '77'},
        'ADC_B_5' =>    {'synonym' => 'ADC_3_5'},
        'ADC_3_6' =>    {'AN' => 6, 'Bits' => 12,   'PortConnection' => 'PORT_B_04', 'MSCR' => '20'},
        'ADC_B_6' =>    {'synonym' => 'ADC_3_6'},
        'ADC_3_7' =>    {'AN' => 7, 'Bits' => 12,   'PortConnection' => 'PORT_E_14', 'MSCR' => '78'},
        'ADC_B_7' =>    {'synonym' => 'ADC_3_7'},
        #----------------------------------------------
        'ADC_0_8' =>    {'AN' => 8, 'Bits' => 12,   'PortConnection' => 'PORT_E_15', 'MSCR' => '79'},
        'ADC_B_8' =>    {'synonym' => 'ADC_0_8'},

        ## AN9 does not exist in document!!!

        'ADC_0_10' =>   {'AN' => 10, 'Bits' => 12,  'PortConnection' => 'PORT_G_12', 'MSCR' => '108'},
        'ADC_B_10' =>   {'synonym' => 'ADC_0_10'},
        'ADC_0_11' =>   {'AN' => 11, 'Bits' => 12,  'PortConnection' => 'PORT_G_11', 'MSCR' => '107'},
        'ADC_B_11' =>   {'synonym' => 'ADC_0_11'},
        'ADC_0_12' =>   {'AN' => 12, 'Bits' => 12,  'PortConnection' => 'PORT_G_10', 'MSCR' => '106'},
        'ADC_B_12' =>   {'synonym' => 'ADC_0_12'},
        'ADC_0_13' =>   {'AN' => 13, 'Bits' => 12,  'PortConnection' => 'PORT_G_09', 'MSCR' => '105'},
        'ADC_B_13' =>   {'synonym' => 'ADC_0_13'},

        ## AN14-15 does not exist in document!!!
        #----------------------------------------------
        'ADC10_0_16' => {'AN' => 16, 'Bits' => 10,  'PortConnection' => 'PORT_G_08', 'MSCR' => '104'},
        'ADC_B_16' =>   {'AN' => 16, 'Bits' => 12,  'PortConnection' => 'PORT_G_08', 'MSCR' => '104'},
        'ADC10_0_17' => {'AN' => 17, 'Bits' => 10,  'PortConnection' => 'PORT_G_07', 'MSCR' => '103'},
        'ADC_B_17' =>   {'AN' => 17, 'Bits' => 12,  'PortConnection' => 'PORT_G_07', 'MSCR' => '103'},
        'ADC10_0_18' => {'AN' => 18, 'Bits' => 10,  'PortConnection' => 'PORT_I_07', 'MSCR' => '135'},
        'ADC_B_18' =>   {'AN' => 18, 'Bits' => 12,  'PortConnection' => 'PORT_I_07', 'MSCR' => '135'},
        'ADC10_0_19' => {'AN' => 19, 'Bits' => 10,  'PortConnection' => 'PORT_I_06', 'MSCR' => '134'},
        'ADC_B_19' =>   {'AN' => 19, 'Bits' => 12,  'PortConnection' => 'PORT_I_06', 'MSCR' => '134'},

        'ADC_B_20' =>   {'AN' => 20, 'Bits' => 12,  'PortConnection' => 'PORT_B_06', 'MSCR' => '22'},
        'ADC_B_21' =>   {'AN' => 21, 'Bits' => 12,  'PortConnection' => 'PORT_B_07', 'MSCR' => '23'},

        ## AN22-23 does not exist in document!!!
        #----------------------------------------------
        'ADC_B_24' =>   {'AN' => 24, 'Bits' => 12,  'PortConnection' => 'PORT_G_06', 'MSCR' => '102'},
        'ADC_B_25' =>   {'AN' => 25, 'Bits' => 12,  'PortConnection' => 'PORT_G_05', 'MSCR' => '101'},

        'ADC_1_26' =>   {'AN' => 26, 'Bits' => 12,  'PortConnection' => 'PORT_I_05', 'MSCR' => '133'},
        'ADC_B_26' =>   {'synonym' => 'ADC_1_26'},
        'ADC_1_27' =>   {'AN' => 27, 'Bits' => 12,  'PortConnection' => 'PORT_I_04', 'MSCR' => '132'},
        'ADC_B_27' =>   {'synonym' => 'ADC_1_27'},
        'ADC_1_28' =>   {'AN' => 28, 'Bits' => 12,  'PortConnection' => 'PORT_I_03', 'MSCR' => '131'},
        'ADC_B_28' =>   {'synonym' => 'ADC_1_28'},
        'ADC_1_29' =>   {'AN' => 29, 'Bits' => 12,  'PortConnection' => 'PORT_I_02', 'MSCR' => '130'},
        'ADC_B_29' =>   {'synonym' => 'ADC_1_29'},

        ## AN30-31 does not exist in document!!!
        #----------------------------------------------
        'ADC10_1_32' => {'AN' => 32, 'Bits' => 10,  'PortConnection' => 'PORT_I_01', 'MSCR' => '129'},
        'ADC_B_32' =>   {'AN' => 32, 'Bits' => 12,  'PortConnection' => 'PORT_I_01', 'MSCR' => '129'},
        'ADC10_1_33' => {'AN' => 33, 'Bits' => 10,  'PortConnection' => 'PORT_I_00', 'MSCR' => '128'},
        'ADC_B_33' =>   {'AN' => 33, 'Bits' => 12,  'PortConnection' => 'PORT_I_00', 'MSCR' => '128'},

        ## AN34 does not exist in document!!!

        'ADC10_1_35' => {'AN' => 35, 'Bits' => 10,  'PortConnection' => 'PORT_B_05', 'MSCR' => '21'},
        'ADC_B_35' =>   {'AN' => 35, 'Bits' => 12,  'PortConnection' => 'PORT_B_05', 'MSCR' => '21'},

        'ADC_B_36' =>   {'AN' => 36, 'Bits' => 12,  'PortConnection' => 'PORT_B_12', 'MSCR' => '28'},
        'ADC_B_37' =>   {'AN' => 37, 'Bits' => 12,  'PortConnection' => 'PORT_B_13', 'MSCR' => '29'},
        'ADC_B_38' =>   {'AN' => 38, 'Bits' => 12,  'PortConnection' => 'PORT_B_14', 'MSCR' => '30'},
        'ADC_B_39' =>   {'AN' => 39, 'Bits' => 12,  'PortConnection' => 'PORT_B_15', 'MSCR' => '31'},
        #----------------------------------------------

        ## AN40-43 does not exist in document!!!

        'ADC_B_44' =>   {'AN' => 44, 'Bits' => 12,  'PortConnection' => 'PORT_G_04', 'MSCR' => '100'},
        'ADC_B_45' =>   {'AN' => 45, 'Bits' => 12,  'PortConnection' => 'PORT_G_03', 'MSCR' => '99'},
        'ADC_B_46' =>   {'AN' => 46, 'Bits' => 12,  'PortConnection' => 'PORT_G_02', 'MSCR' => '98'},
        'ADC_B_47' =>   {'AN' => 47, 'Bits' => 12,  'PortConnection' => 'PORT_G_01', 'MSCR' => '97'},
        #----------------------------------------------
        'ADC_2_48' =>   {'AN' => 48, 'Bits' => 12,  'PortConnection' => 'PORT_I_09', 'MSCR' => '137'},
        'ADC_B_48' =>   {'synonym' => 'ADC_2_48'},
        'ADC_2_49' =>   {'AN' => 49, 'Bits' => 12,  'PortConnection' => 'PORT_I_08', 'MSCR' => '136'},
        'ADC_B_49' =>   {'synonym' => 'ADC_2_49'},
        'ADC_2_50' =>   {'AN' => 50, 'Bits' => 12,  'PortConnection' => 'PORT_G_00', 'MSCR' => '96'},
        'ADC_B_50' =>   {'synonym' => 'ADC_2_50'},
        'ADC_2_51' =>   {'AN' => 51, 'Bits' => 12,  'PortConnection' => 'PORT_E_04', 'MSCR' => '68'},
        'ADC_B_51' =>   {'synonym' => 'ADC_2_51'},

        'ADC_B_52' =>   {'AN' => 52, 'Bits' => 12,  'PortConnection' => 'PORT_E_03', 'MSCR' => '67'},
        'ADC_B_53' =>   {'AN' => 53, 'Bits' => 12,  'PortConnection' => 'PORT_D_13', 'MSCR' => '61'},

        ## AN54-55 does not exist in document!!!
        #----------------------------------------------
        'ADC_2_56' =>   {'AN' => 56, 'Bits' => 12,  'PortConnection' => 'PORT_D_12', 'MSCR' => '60'},
        'ADC_B_56' =>   {'synonym' => 'ADC_2_56'},
        'ADC_2_57' =>   {'AN' => 57, 'Bits' => 12,  'PortConnection' => 'PORT_E_02', 'MSCR' => '66'},
        'ADC_B_57' =>   {'synonym' => 'ADC_2_57'},
        'ADC_2_58' =>   {'AN' => 58, 'Bits' => 12,  'PortConnection' => 'PORT_E_01', 'MSCR' => '65'},
        'ADC_B_58' =>   {'synonym' => 'ADC_2_58'},
        'ADC_2_59' =>   {'AN' => 59, 'Bits' => 12,  'PortConnection' => 'PORT_E_00', 'MSCR' => '64'},
        'ADC_B_59' =>   {'synonym' => 'ADC_2_59'},

        'ADC_B_60' =>   {'AN' => 60, 'Bits' => 12,  'PortConnection' => 'PORT_C_00', 'MSCR' => '32'},
        'ADC_B_61' =>   {'AN' => 61, 'Bits' => 12,  'PortConnection' => 'PORT_C_01', 'MSCR' => '33'},

        ## AN62 does not exist in document!!!

        'ADC_2_63' =>   {'AN' => 63, 'Bits' => 12,  'PortConnection' => 'PORT_L_08', 'MSCR' => '184'},
        'ADC_B_63' =>   {'synonym' => 'ADC_2_63'},
        #----------------------------------------------
        ## AN64 does not exist in document!!!

        'ADC_3_65' =>   {'AN' => 65, 'Bits' => 12,  'PortConnection' => 'PORT_C_04', 'MSCR' => '36'},
        'ADC_B_65' =>   {'synonym' => 'ADC_3_65'},
        #----------------------------------------------
        ## AN66-87 does not exist in document!!!
        #----------------------------------------------
        'ADC_B_88' =>   {'AN' => 88, 'Bits' => 12,  'PortConnection' => 'PORT_B_08', 'MSCR' => '24'},
        'ADC_B_89' =>   {'AN' => 89, 'Bits' => 12,  'PortConnection' => 'PORT_B_09', 'MSCR' => '25'},
        'ADC_B_90' =>   {'AN' => 90, 'Bits' => 12,  'PortConnection' => 'PORT_B_10', 'MSCR' => '26'},
        'ADC_B_91' =>   {'AN' => 91, 'Bits' => 12,  'PortConnection' => 'PORT_B_11', 'MSCR' => '27'},
        'ADC_B_92' =>   {'AN' => 92, 'Bits' => 12,  'PortConnection' => 'PORT_D_09', 'MSCR' => '57'},
        'ADC_B_93' =>   {'AN' => 93, 'Bits' => 12,  'PortConnection' => 'PORT_D_10', 'MSCR' => '58'},
        'ADC_B_94' =>   {'AN' => 94, 'Bits' => 12,  'PortConnection' => 'PORT_F_00', 'MSCR' => '80'},
        'ADC_B_95' =>   {'AN' => 95, 'Bits' => 12,  'PortConnection' => 'PORT_F_01', 'MSCR' => '81'},
      );
    }
    else
    {
      # Do nothing. No device package is assigned.
    }

    unless (%devicePackage_h)
    {
        conf_process::Exit(
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   No device package $mappedPackage_s found in this script for the machine subtype $MachineSubType_s!\n" .
          "#\n"
        );
    }

    return %devicePackage_h;
}

#---------------------------------------------------------------------------------------------------------------------
# DecodeSignalConnector: Splits the signal connector items into different sub-items
#
# Parameters:
# $_[0]: Name of the PostBuild configuration [IN]
# $_[1]: Name of the signal [IN]
# $_[2]: Name of the signal connector [IN]
#
# Return Value: Hash with decoded signal connector items.
#---------------------------------------------------------------------------------------------------------------------
sub DecodeSignalConnector
{
  # Store supplied information
  my $pbCfg_s             = $_[0];
  my $signalName_s        = $_[1];
  my $signalConnector_s   = $_[2];
  my $nameAction_s        = (caller(1))[3] . "->" . (caller(0))[3];

  my $checkDetail_s       = '';
  my %connectorItems_h;

  if ($signalConnector_s  =~ /^((ADC|MUX|ADC10)_([\d]+|B))_(AN)*([\d]+)$/)
  {
    %connectorItems_h = (
                            'UnitName'          => $1,      # ADC_B, MUX_1, ADC10_0, ...
                            'UnitType'          => $2,      # ADC, MUX, ADC10
                            'UnitNumber'        => $3,      # 0, 1, ..., B
                            'ChannelNumber'     => $5,      # 0...95
    );

  }
  else
  {
    conf_process::Exit(
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   The signal connector has invalid strings!\n" .
        "#\n" .
        "#   Connector:   $signalConnector_s\n" .
        "#   Signal/Mux:  $signalName_s\n".
        "#   PBcfg:       $pbCfg_s\n" .
        "#\n"
      );
  }

  return %connectorItems_h;
}

#---------------------------------------------------------------------------------------------------------------------
# ValidateSignalConnector: Check connector name according to device, crash if invalid combination is detected.
#
# Parameters:
# $_[0]: Name of the machine type [IN]
# $_[1]: Name of the PostBuild configuration [IN]
# $_[2]: Name of the signal [IN]
# $_[3]: Name of the signal connector [IN]
# $_[4]: Name of the trigger type [IN] (Note: may be undef!)
#
# Return Value: None
#---------------------------------------------------------------------------------------------------------------------
sub ValidateSignalConnector
{
  # Store supplied information
  my $machineType_s      = $_[0];
  my $pbCfg_s            = $_[1];
  my $signalName_s       = $_[2];
  my $signalConnector_s  = $_[3];
  my $triggerType_s      = $_[4];
  my $nameAction_s       = (caller(1))[3] . "->" . (caller(0))[3];

  my $checkDetail_s      = '';
  my %connectorItems_h   = DecodeSignalConnector( $pbCfg_s, $signalName_s, $signalConnector_s );

  if ($machineType_s =~ 'MCU_RB_ST_UC1')
  {
    # ST check
    # possible strings: ADC_B_10, ADC10_1_10, MUX_2_1, ....
    if (int($connectorItems_h{'ChannelNumber'}) > 95)
    {
      $checkDetail_s .= "Channel number must not exceed 95.\n";
    }
    if ((defined $triggerType_s) && ($connectorItems_h{'UnitType'} !~ 'MUX'))
    {
      if (($connectorItems_h{'UnitNumber'} eq 'B') && ($triggerType_s ne 'Background'))
      {
        $checkDetail_s .= "Channel must not be connected with $triggerType_s, use background trigger instead.\n";
      }
      if (($connectorItems_h{'UnitNumber'} ne 'B') && ($triggerType_s eq 'Background'))
      {
        $checkDetail_s .= "Non Background channel is connected with background trigger, ADC_B or another trigger required.\n";
      }
    }
  }
  else
  {
    # JDP/IFX check
    # possible strings: ADC_0_10, MUX_2_1, ADC_B_54 (for JDP), ....
    if ($machineType_s =~ 'MCU_RB_IFX_UC1')
    {
      if (int($connectorItems_h{'ChannelNumber'}) > 15)
      {
        $checkDetail_s .= "Channel number must not exceed 15.\n";
      }
      if ($connectorItems_h{'UnitNumber'} eq 'B')
      {
        $checkDetail_s .= "Reference to unit \"B\" is invalid, use unit number instead.\n";
      }
    }
    else
    {
      if (int($connectorItems_h{'ChannelNumber'}) > 95)
      {
        $checkDetail_s .= "Channel number must not exceed 95.\n";
      }
    }
    if ($connectorItems_h{'UnitType'} eq 'ADC10')
    {
      $checkDetail_s .= "ADC10 is an invalid unit.\n";
    }
  }

  # Common check for all devices
  if ($connectorItems_h{'UnitType'} eq 'MUX')
  {
    if ($triggerType_s ne 'Background')
    {
      $checkDetail_s .= "MUX unit should not be connected to $triggerType_s. Use Background type only.\n";
    }
    if (($connectorItems_h{'UnitNumber'} eq 'B') || (int($connectorItems_h{'UnitNumber'}) > 7))
    {
      $checkDetail_s .= "MUX connector requires unit number from 0...7 (MUX_<unit>_<channel>).\n";
    }
    if (int($connectorItems_h{'ChannelNumber'}) > 7)
    {
      $checkDetail_s .= "MUX connector requires channel number from 0...7 (MUX_<unit>_<channel>).\n";
    }
  }

  if ($checkDetail_s ne '')
  {
    conf_process::Exit(
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   The signal connector is invalid for machine subtype $machineType_s!\n" .
        "#\n" .
        "#   Connector:   $signalConnector_s\n".
        "#   Signal/Mux:  $signalName_s\n".
        "#   PBcfg:       $pbCfg_s\n" .
        "#   Detail:      $checkDetail_s\n" .
        "#\n"
      );
  }
}

#---------------------------------------------------------------------------------------------------------------------
# EvalIoMcuAdc: Evaluates the configuration data and Group the Signals accordingly
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (already prepared) Postbuild configuration hash [IN]
#
# Return Value:
# Reference to the Signal Information, Group information and Multiplexer Information
#---------------------------------------------------------------------------------------------------------------------
sub EvalIoMcuAdc
{
  # Store supplied information
  my $nameAction_s              = $_[0];
  my $ecucConfig_ph             = $_[1];

  my $pushData_ph;
  my (%group_info_h, %signal_info_h, %muxSignals_h);

  # Check if configuration is available
  if ( defined $ecucConfig_ph )
  {
    # Loop over all PostBuild configurations
    foreach my $postBuilCfg_s ( sort( keys( %{ $ecucConfig_ph->{'DataSetsSignals'} } ) ) )
    {
      # Get the PostBuild configuration's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $postBuilCfg_s );

      $group_info_h{$postBuilCfg_s}{'Totals'}{'Background'}{'NoofGroups'}{'content'} = 0;
      $group_info_h{$postBuilCfg_s}{'Totals'}{'Background'}{'GroupIndexes'}{'content'} = 'NULL_PTR';
      $group_info_h{$postBuilCfg_s}{'Totals'}{'ADC_Timer_Trigger1'}{'NoofGroups'}{'content'} = 0;
      $group_info_h{$postBuilCfg_s}{'Totals'}{'ADC_Timer_Trigger1'}{'GroupIndexes'}{'content'} = 'NULL_PTR';
      $group_info_h{$postBuilCfg_s}{'Totals'}{'ADC_Timer_Trigger2'}{'NoofGroups'}{'content'} = 0;
      $group_info_h{$postBuilCfg_s}{'Totals'}{'ADC_Timer_Trigger2'}{'GroupIndexes'}{'content'} = 'NULL_PTR';
      $group_info_h{$postBuilCfg_s}{'Totals'}{'ADC_Event_Trigger1'}{'NoofGroups'}{'content'} = 0;
      $group_info_h{$postBuilCfg_s}{'Totals'}{'ADC_Event_Trigger1'}{'GroupIndexes'}{'content'} = 'NULL_PTR';
      $group_info_h{$postBuilCfg_s}{'Totals'}{'ADC_Event_Trigger2'}{'NoofGroups'}{'content'} = 0;
      $group_info_h{$postBuilCfg_s}{'Totals'}{'ADC_Event_Trigger2'}{'GroupIndexes'}{'content'} = 'NULL_PTR';
      $group_info_h{$postBuilCfg_s}{'Totals'}{'Software'}{'NoofGroups'}{'content'} = 0;
      $group_info_h{$postBuilCfg_s}{'Totals'}{'Software'}{'GroupIndexes'}{'content'} = 'NULL_PTR';

      # Extract the hash containing the signals for this postbuild configuration
      my $signals_h = $ecucConfig_ph->{'DataSetsSignals'}{$postBuilCfg_s};

      my $hwunit_nameindex_s = 0;
      my $hwunit_groupindex_s = 0;
      my $numchannelPb_s = 0;

      # Loop over all signals
      foreach my $signalName_s ( sort( keys(%{$signals_h}) ) )
      {
        # Extract the hash containing one signal
        my $signal_h = $signals_h->{$signalName_s};
        $numchannelPb_s++;

        # Store the total number of channels that is connected to MCU layer
        $group_info_h{$postBuilCfg_s}{'Totals'}{'NoofRamBuffer'}{'content'} = $numchannelPb_s;

        my $resolution_s  = $signal_h->{'Resolution'};
        my $triggertype_s = $signal_h->{'TriggerSource'};
        my $callback_s    = $signal_h->{'CallbackFunctionName'};
        my $Accessmode_s  = $signal_h->{'Accessmode'};
        my $Dma_ShortName_s;
        my $SoftwareShortName_s;
        if ( defined $signal_h->{'Dma_ShortName'} )
        {
          $Dma_ShortName_s = $signal_h->{'Dma_ShortName'};
        }
        if ( defined $signal_h->{'SoftwareShortName'} )
        {
          $SoftwareShortName_s = $signal_h->{'SoftwareShortName'};
        }

        my ( $hwunitId_s, $channelId_s, $muxUnitId_s, $muxchannelId_s, $muxSignalname_s );
        my $Adcconnectedref_s   = $signal_h->{'Adc_ChannelConnect_ref'};

        my %connectorItems_h = DecodeSignalConnector($postBuilCfg_s, $signalName_s, $signal_h->{'SignalConnector'});
            #'UnitName'          # ADC_B, MUX_B, ADC10_0, ...
            #'UnitType'          # ADC, MUX, ADC10
            #'UnitNumber'        # 0, 1, ..., B
            #'ChannelNumber'     # 0...95

        if (($connectorItems_h{'UnitType'} eq 'ADC') || ($connectorItems_h{'UnitType'} eq 'ADC10'))
        {
          $hwunitId_s  = $connectorItems_h{'UnitName'};
          $channelId_s = $connectorItems_h{'ChannelNumber'};
        }
        elsif ($connectorItems_h{'UnitType'} eq 'MUX')
        {
          $muxUnitId_s        = $connectorItems_h{'UnitName'};
          $muxchannelId_s     = $connectorItems_h{'ChannelNumber'};
          $muxSignalname_s    = $signalName_s;

          # New connector for related ADC channel required.
          %connectorItems_h = DecodeSignalConnector( $postBuilCfg_s, $signalName_s,
             $ecucConfig_ph->{'DataSetsMuxConf'}{$postBuilCfg_s}{$muxUnitId_s}{'MuxConnectedTo'} );

          # The MUX is connected to background always, so use unit ADC_B always.
          # This ensures that the MUX will not create a separate group.
          $hwunitId_s         = 'ADC_B';
          $channelId_s        = $connectorItems_h{'ChannelNumber'};
          $signalName_s       = $muxUnitId_s."OUTPUT".$postBuildCfgID_s;
          if ( !defined ($muxSignals_h{$postBuilCfg_s}{$signalName_s}) )
          {
            $muxSignals_h{$postBuilCfg_s}{$signalName_s} = { 'AdcConnectionType' => 'MUX'};
          }
          my $ref_muxin_pa = $muxSignals_h{$postBuilCfg_s}{$signalName_s}{'AdcMuxInputChannels'};
          $muxSignals_h{$postBuilCfg_s}{$signalName_s}{'AdcMuxInputChannels'}[$#$ref_muxin_pa+1] = {
              'AdcMuxInputSignalName' => $muxSignalname_s,
              'AdcMuxInputChannelId'  => $muxchannelId_s,
          };
        }

        # Create hash for mandatory parameters of this signal
        my $hwUnitName_s;
        if (!exists($group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{'HwUnitIndex'}))
        {
            # Add leading zeros to unit ID to ensure that sort algorithm in Adc will find the
            # same order as added to $group_info_h above. Works with 2 digits which is sufficient
            # for this controllers.
            if ($hwunit_nameindex_s < 10)
            {
               $hwUnitName_s = 'AdcHwUnitId_0'.$hwunit_nameindex_s;
            }
            else
            {
               $hwUnitName_s = 'AdcHwUnitId_'.$hwunit_nameindex_s;
            }
            $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{'HwUnitIndex'} = $hwUnitName_s;
            $hwunit_nameindex_s++;
        }
        $hwUnitName_s = $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{'HwUnitIndex'};
        my $groupKey_s;

        if ( (!exists($group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{$triggertype_s}) ) &&
            ( ($triggertype_s ne 'Software') ) )
        {
          # Add leading zeros to group ID to ensure that sort algorithm in Adc will find the
          # same order as added to $group_info_h above. Works with 2 digits which is sufficient
          # for this controllers.
          if ($hwunit_groupindex_s < 10)
          {
            $groupKey_s = 'AdcGroup_Id0'.$hwunit_groupindex_s;
          }
          else
          {
            $groupKey_s = 'AdcGroup_Id'.$hwunit_groupindex_s;
          }

          my $ref_pa = $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{$triggertype_s}{'GroupId'};
          $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{$triggertype_s}{'GroupId'}[$#$ref_pa+1] = $groupKey_s;

          $hwunit_groupindex_s++;
          $group_info_h{$postBuilCfg_s}{'Totals'}{'NoofGroups'}{'content'} =  $hwunit_groupindex_s;
          $group_info_h{$postBuilCfg_s}{'Totals'}{$triggertype_s}{'NoofGroups'}{'content'}++;
        }

        elsif( $triggertype_s eq 'Software' )
        {
          if (!exists($group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{$triggertype_s}{$SoftwareShortName_s}) )
          {
            # Add leading zeros to group ID to ensure that sort algorithm in Adc will find the
            # same order as added to $group_info_h above. Works with 2 digits which is sufficient
            # for this controllers.
            if ($hwunit_groupindex_s < 10)
            {
              $groupKey_s = 'AdcGroup_Id0'.$hwunit_groupindex_s;
            }
            else
            {
              $groupKey_s = 'AdcGroup_Id'.$hwunit_groupindex_s;
            }

            my $ref_pa =
              $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{$triggertype_s}{$SoftwareShortName_s}{'GroupId'};
            $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{$triggertype_s}{$SoftwareShortName_s}{'GroupId'}[$#$ref_pa+1] =
               $groupKey_s;

            $hwunit_groupindex_s++;
            $group_info_h{$postBuilCfg_s}{'Totals'}{'NoofGroups'}{'content'} =  $hwunit_groupindex_s;
            $group_info_h{$postBuilCfg_s}{'Totals'}{$triggertype_s}{'NoofGroups'}{'content'}++;
          }
          else
          {
            $groupKey_s =
              $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{$triggertype_s}{$SoftwareShortName_s}{'GroupId'}[0];
          }
        }
        else
        {
           $groupKey_s = $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{$triggertype_s}{'GroupId'}[0];
        }

        $groupKey_s =~ /AdcGroup_Id(\d+)/;
        my $groupId_s = $1;

        my $custSpecName_s;
        if ( $signal_h->{'CustSpecName'} )
        {
          $custSpecName_s = $signal_h->{'CustSpecName'};
        }

         if ( (defined ($muxSignals_h{$postBuilCfg_s}{$signalName_s})) &&
            ($muxSignals_h{$postBuilCfg_s}{$signalName_s}{'AdcConnectionType'} eq 'MUX') )
        {
          $signal_info_h{$postBuilCfg_s}{'SignalNames'}{$muxSignalname_s} = {
              'AdcTriggerType'          => {'content' => $triggertype_s},
              'AdcGroupId'              => {'content' => $groupKey_s},
              'AdcHardwareUnit'         => {'content' => $muxUnitId_s},
              'AdcHwUnitId'             => {'content' => $hwunitId_s},
              'AdcHwUnitName'           => {'content' => $hwUnitName_s},
              'AdcChannelId'            => {'content' => $muxchannelId_s},
              'AdcSignalChannelId'      => {'content' => $channelId_s},
              'AdcCallBack'             => {'content' => $callback_s },
              'AdcResolution'           => {'content' => $resolution_s},
              'Adc_ChannelConnect_ref'  => {'content' => $Adcconnectedref_s},
              'AdcSignalComName'        => {'content' => $signalName_s},
              'AdcCustomerSpecificName' => {'content' => $custSpecName_s},
              'Adc_AccessMode'          => $Accessmode_s,
          };
          if ( $Dma_ShortName_s )
          {
            $signal_info_h{$postBuilCfg_s}{'SignalNames'}{$muxSignalname_s}{'AdcDmaShortName'} = $Dma_ShortName_s;
          }
        }
        else
        {
          $signal_info_h{$postBuilCfg_s}{'SignalNames'}{$signalName_s} = {
              'AdcTriggerType'          => {'content' => $triggertype_s},
              'AdcGroupId'              => {'content' => $groupKey_s},
              'AdcHardwareUnit'         => {'content' => $hwunitId_s},
              'AdcHwUnitName'           => {'content' => $hwUnitName_s},
              'AdcChannelId'            => {'content' => $channelId_s},
              'AdcCallBack'             => {'content' => $callback_s},
              'AdcResolution'           => {'content' => $resolution_s},
              'Adc_ChannelConnect_ref'  => {'content' => $Adcconnectedref_s},
              'AdcSignalComName'        => {'content' => 'undef'},
              'AdcCustomerSpecificName' => {'content' => $custSpecName_s},
              'Adc_AccessMode'          => $Accessmode_s,
          };
          if ( $Dma_ShortName_s )
          {
            $signal_info_h{$postBuilCfg_s}{'SignalNames'}{$signalName_s}{'AdcDmaShortName'} =  $Dma_ShortName_s;
          }
        }

        # Updating TriggerType, Group ID, Channel ID and Resolution details to group info
        if ( !defined ($group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}
            {'Groups'}{$groupKey_s}{'SignalNames'}{$signalName_s}) )
        {
          $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{'Groups'}{$groupKey_s}{'SignalNames'}{$signalName_s} =
          {
            'AdcTriggerType'         => {'content' => $triggertype_s},
            'AdcGroupId'             => {'content' => $groupKey_s},
            'AdcChannelId'           => {'content' => $channelId_s},
            'AdcResolution'          => {'content' => $resolution_s},
            'AdcCustomerSpecificName'=> {'content' => $custSpecName_s}
          };
        }

        # Updating Callback function details to group info
        my $ref_cbg_pa = $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{'Groups'}{$groupKey_s}{'AdcCallBack'};
        if ( ( defined $callback_s) && ( $callback_s ne 'undef' ) )
        {
          $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{'Groups'}{$groupKey_s}{'AdcCallBack'}[$#$ref_cbg_pa+1] =
              $callback_s ;
        }

        # Updating access mode details to group info
        $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{'Groups'}{$groupKey_s}{'AdcGroupAccessmode'} =
            $Accessmode_s;

        # Updating DMA Shortname details to group info
        if ( defined $Dma_ShortName_s )
        {
          $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{'Groups'}{$groupKey_s}{'AdcDmaShortName'} =
              $Dma_ShortName_s;
        }

        # Updating Software ShortName details to group info
        if ( defined $SoftwareShortName_s )
        {
          $group_info_h{$postBuilCfg_s}{'HWUnits'}{$hwunitId_s}{'Groups'}{$groupKey_s}{'AdcSoftwareShortName'} =
              $SoftwareShortName_s;
        }

        GroupInfoTotals( \%group_info_h, $postBuilCfg_s, $groupId_s, $triggertype_s );
      }
    }
  }

  # Return result
  return ( \%group_info_h, \%signal_info_h, \%muxSignals_h );
}

#---------------------------------------------------------------------------------------------------------------------
# AssignRamBuffer: Allocate the ram buffer to each Channel
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the group info hash [IN]
# $_[2]: Reference to the signal info hash [IN]
# $_[3]: Reference to the Multiplexer info hash [IN]
#
# Return value:
# None
#---------------------------------------------------------------------------------------------------------------------
sub AssignRamBuffer
{
  # Store supplied information
  my $nameAction_s              = $_[0];
  my $group_info_ph             = $_[1];
  my $signal_info_ph            = $_[2];
  my $mux_info_ph               = $_[3];

  foreach my $nameDataSet_s ( sort( keys(%{$group_info_ph}) ) )
  {
    my $rambufferindex_s = 0;
    foreach my $hwunit_s ( sort( keys( %{ $group_info_ph->{$nameDataSet_s}{'HWUnits'} } ) ) )
    {
      my $group_ref_ph = $group_info_ph->{$nameDataSet_s}{'HWUnits'}{$hwunit_s}{'Groups'};
      foreach my $groupId_ph ( sort( keys(%{$group_ref_ph}) ) )
      {
        my $signalNames_ph = $group_ref_ph->{$groupId_ph}{'SignalNames'};
        my @sortlist_a = sort {$signalNames_ph->{$a}{'AdcChannelId'}{'content'} <=>
            $signalNames_ph->{$b}{'AdcChannelId'}{'content'}} keys %$signalNames_ph;
        $group_info_ph->{$nameDataSet_s}{'HWUnits'}{$hwunit_s}{'Groups'}{$groupId_ph}{'AdcGroupRamIndex'}{'content'} =
            $rambufferindex_s;
        $group_info_ph->{$nameDataSet_s}{'Totals'}{'GroupIds'}{$groupId_ph}{'AdcGroupRamIndex'}{'content'} =
            $rambufferindex_s;
        foreach my $signalname_s (@sortlist_a)
        {
          if ( defined ($mux_info_ph->{$nameDataSet_s}{$signalname_s} )
              && ( $mux_info_ph->{$nameDataSet_s}{$signalname_s}{'AdcConnectionType'} eq 'MUX') )
          {
            my %muxchannel_h;
            my $muxinputchannels_pa = $mux_info_ph->{$nameDataSet_s}{$signalname_s}{'AdcMuxInputChannels'};
            my $numberofmuxinputs_s = 8;
            my $muxcount_s = scalar ( @$muxinputchannels_pa );
            $group_info_ph->{$nameDataSet_s}{'Totals'}{'NoofRamBuffer'}{'content'} +=
                ($numberofmuxinputs_s-$muxcount_s);
            my %muxbind_h;
            foreach my $muxinputchannel_s( @$muxinputchannels_pa )
            {
              my $muxSignalname_s = $muxinputchannel_s->{'AdcMuxInputSignalName'};
              my $muxchannelId_s  = $muxinputchannel_s->{'AdcMuxInputChannelId'};
              $muxchannel_h{$muxSignalname_s} = {'AdcMuxInputChannelId' => $muxchannelId_s};
              $muxbind_h{$muxchannelId_s} = $muxSignalname_s;
            }
            for ( my $loop_s = 0; $loop_s < $numberofmuxinputs_s; $loop_s++ )
            {
              my $muxsignalname_s = $muxbind_h{$loop_s} if (defined $muxbind_h{$loop_s});
              if (defined $muxsignalname_s)
              {
                $signal_info_ph->{$nameDataSet_s}{'SignalNames'}{$muxsignalname_s}{'AdcRamIndex'}{'content'} =
                    $rambufferindex_s ;
              }
              $rambufferindex_s++;
            }
          }
          else
          {
            $signal_info_ph->{$nameDataSet_s}{'SignalNames'}{$signalname_s}{'AdcRamIndex'}{'content'} =
                $rambufferindex_s;
            $rambufferindex_s++;
          }
        }
      }
    }
  }
}

#---------------------------------------------------------------------------------------------------------------------
# ForwardToAdc: Pushes configuration data to the AUTOSAR-MCAL-ADC module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (already prepared) General configuration hash [IN]
# $_[2]: Reference to the (already prepared) Postbuild configuration hash [IN]
# $_[3]: Reference to the group info hash [IN]
# $_[4]: Reference to the signal info hash [IN]
# $_[5]: Reference to the Multiplexer signal info hash [IN]
#
# Return Value:
# None
#---------------------------------------------------------------------------------------------------------------------
sub ForwardToAdc
{
  # Store supplied information
  my $nameAction_s     = $_[0],
  my $ecucGeneral_h    = $_[1];
  my $ecucConfig_h     = $_[2];
  my $group_info_h     = $_[3];
  my $signal_info_h    = $_[4];
  my $muxSignals_h     = $_[5];

  my $pushData_ph;

  # Loop over Data Sets
  foreach my $nameDataSet_s ( sort( keys(%{$signal_info_h}) ) )
  {
    foreach my $signalName_s ( sort( keys(%{$signal_info_h->{$nameDataSet_s}{'SignalNames'}}) ) )
    {
      my ( $groupAccessmode_s, $groupConvmode_s, $groupPriority_s, $groupReplacement_s, $groupTriggSrc_s );
      my ( $groupTrigSignal_s, $groupNotification_s, $groupStreamigNumSamples_s, $groupStreamingBufferMode_s );

      # Collect the necessary information from the hash
      my $hwUnitName_s  = $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcHwUnitName'}->{'content'};
      my $triggertype_s = $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcTriggerType'}->{'content'};
      my $resolution_s  = $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcResolution'}->{'content'};
      my $accessMode_s  = $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'Adc_AccessMode'};
      my $dmaShortName_s;
      if ( defined $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcDmaShortName'} )
      {
        $dmaShortName_s = $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcDmaShortName'};
      }
      my $groupKey_s    = $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcGroupId'}->{'content'};
      $groupKey_s       =~ /AdcGroup_Id(\d+)/;
      my $groupIdValue_s = $1;

      # Updating Group Access Mode, Conversion Mode, Priority, Replacement mechanism, Type of Trigger Source
      # Active Trigger Edge, Type of Buffer, Number of values to be acquired based on the Trigger type information
      if ( $triggertype_s eq 'Background' )
      {
        ( $groupAccessmode_s, $groupConvmode_s, $groupPriority_s ,$groupReplacement_s ) =
          ( 'ADC_ACCESS_MODE_STREAMING', 'ADC_CONV_MODE_ONESHOT', 0, 'ADC_GROUP_REPL_SUSPEND_RESUME' );

        ( $groupTriggSrc_s, $groupTrigSignal_s, $groupStreamingBufferMode_s, $groupStreamigNumSamples_s ) =
          ( 'ADC_TRIGG_SRC_HW', '', 'ADC_STREAM_BUFFER_CIRCULAR', 1 );
      }
      elsif ( $triggertype_s eq 'ADC_Timer_Trigger1' )
      {
        ( $groupAccessmode_s, $groupConvmode_s, $groupPriority_s ,$groupReplacement_s ) = ('ADC_ACCESS_MODE_SINGLE',
          'ADC_CONV_MODE_ONESHOT', 2, 'ADC_GROUP_REPL_ABORT_RESTART' );

        ( $groupTriggSrc_s, $groupTrigSignal_s, $groupStreamingBufferMode_s, $groupStreamigNumSamples_s ) =
          ('ADC_TRIGG_SRC_HW', 'ADC_HW_TRIG_RISING_EDGE', 'ADC_STREAM_BUFFER_LINEAR', 1 );
      }
      elsif ( $triggertype_s eq 'ADC_Timer_Trigger2' )
      {
        ( $groupAccessmode_s, $groupConvmode_s, $groupPriority_s ,$groupReplacement_s) = ('ADC_ACCESS_MODE_SINGLE',
          'ADC_CONV_MODE_ONESHOT', 2, 'ADC_GROUP_REPL_ABORT_RESTART' );

        ( $groupTriggSrc_s, $groupTrigSignal_s, $groupStreamingBufferMode_s, $groupStreamigNumSamples_s ) =
          ('ADC_TRIGG_SRC_HW', 'ADC_HW_TRIG_RISING_EDGE', 'ADC_STREAM_BUFFER_LINEAR', 1 );
      }
      elsif ( $triggertype_s eq 'ADC_Event_Trigger1' )
      {
        ( $groupAccessmode_s, $groupConvmode_s, $groupPriority_s ,$groupReplacement_s) = ('ADC_ACCESS_MODE_SINGLE',
          'ADC_CONV_MODE_ONESHOT', 2, 'ADC_GROUP_REPL_ABORT_RESTART' );

        ( $groupTriggSrc_s, $groupTrigSignal_s, $groupStreamingBufferMode_s, $groupStreamigNumSamples_s ) =
          ('ADC_TRIGG_SRC_HW', $ecucGeneral_h->{'rba_IoMcuAdc_EventTrig1_TrigEdge'}, 'ADC_STREAM_BUFFER_LINEAR', 1 );
      }
      elsif ( $triggertype_s eq 'ADC_Event_Trigger2' )
      {
        ( $groupAccessmode_s, $groupConvmode_s, $groupPriority_s ,$groupReplacement_s) = ('ADC_ACCESS_MODE_SINGLE',
          'ADC_CONV_MODE_ONESHOT', 2, 'ADC_GROUP_REPL_ABORT_RESTART' );

        ( $groupTriggSrc_s, $groupTrigSignal_s, $groupStreamingBufferMode_s, $groupStreamigNumSamples_s ) =
          ( 'ADC_TRIGG_SRC_HW', $ecucGeneral_h->{'rba_IoMcuAdc_EventTrig2_TrigEdge'}, 'ADC_STREAM_BUFFER_LINEAR', 1 );
      }
      elsif ( $triggertype_s eq 'Software' )
      {
        ( $groupAccessmode_s, $groupConvmode_s, $groupPriority_s ,$groupReplacement_s) = ('ADC_ACCESS_MODE_SINGLE',
          'ADC_CONV_MODE_ONESHOT', 1, 'ADC_GROUP_REPL_SUSPEND_RESUME' );

        ( $groupTriggSrc_s, $groupTrigSignal_s, $groupStreamingBufferMode_s, $groupStreamigNumSamples_s) =
          ('ADC_TRIGG_SRC_SW', '', 'ADC_STREAM_BUFFER_LINEAR', 1 );
      }
      else
      {
         conf_process::Exit("ERROR ($nameAction_s): The trigger type \"$triggertype_s\" of the signal \"$signalName_s\" ".
           "in the dataset \"$nameDataSet_s\" is not valid for the project.");
      }

      my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );
      $groupNotification_s = "rba_IoMcuCB_" .$groupKey_s.$postBuildCfgID_s;

      # Pushing the Signal configuration datas to AUTOSAR MCAL ADC
      my $signalComName_s;
      if ($signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcSignalComName'}->{'content'})
      {
        $signalComName_s =
            $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcSignalComName'}->{'content'};
      }

      if ( (defined ($muxSignals_h->{$nameDataSet_s}{$signalComName_s})) &&
        ($muxSignals_h->{$nameDataSet_s}{$signalComName_s}{'AdcConnectionType'} eq 'MUX'))
      {
        my $muxSignalname_s = $signalName_s;
        my $channelId_s     =
           $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$muxSignalname_s}{'AdcSignalChannelId'}->{'content'};
        my $muxchannelId_s  =
           $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$muxSignalname_s}{'AdcChannelId'}->{'content'};
        my $hwunit_s        =
           $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$muxSignalname_s}{'AdcHwUnitId'}->{'content'};

        $pushData_ph = {
          'Adc__KEY'      => {'content' => 'Adc'},
          'AdcConfigSet'  => {
            'AdcConfigSet__KEY' => {'content' => 'AdcConfigSet'.$postBuildCfgID_s},
            'AdcHwUnit'         => [{
              'AdcHwUnit__KEY'  => {'content' => $hwUnitName_s},
              'AdcHwUnitId'     => {'content' => $hwunit_s},
              'AdcChannel'                   => [{
                'AdcChannel__KEY'            => {'content' => $muxSignalname_s},
                'AdcChannelConvTime'         => {'content' => '1'},
                'AdcChannelHighLimit'        => {'content' => 0},
                'AdcChannelId'               => {'content' => $channelId_s},
                'AdcChannelLimitCheck'       => {'content' => 'false'},
                'AdcChannelLowLimit'         => {'content' => 0},
                'AdcChannelResolution'       => {'content' => $resolution_s},
                'AdcChannelSampTime'         => {'content' => 1},
                'AdcMuxChannel'              => {'content' => $muxchannelId_s},
                                                }],
              'AdcGroup'                     => [{
                'AdcGroup__KEY'              => {'content' => $groupKey_s},
                'AdcGroupAccessMode'         => {'content' => $groupAccessmode_s},
                'AdcGroupConversionMode'     => {'content' => $groupConvmode_s},
                'AdcGroupId'                 => {'content' => $groupIdValue_s},
                'AdcGroupPriority'           => {'content' => $groupPriority_s},
                'AdcGroupReplacement'        => {'content' => $groupReplacement_s},
                'AdcGroupTriggSrc'           => {'content' => $groupTriggSrc_s},
                'AdcHwTrigSignal'            => {'content' => $groupTrigSignal_s},
                'AdcNotification'            => {'content' => $groupNotification_s},
                'AdcStreamingBufferMode'     => {'content' => $groupStreamingBufferMode_s},
                'AdcStreamingNumSamples'     => {'content' => $groupStreamigNumSamples_s},
                'AdcGroupDefinition'         => [{
                     'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Adc/AdcConfigSet'.$postBuildCfgID_s.'/'.$hwUnitName_s.'/'.$muxSignalname_s }],
                                                }],
                                   }],
                             },
                       };

      # Updating hash(pushing to AUTOSAR MCAL ADC) with Customer Specific Name
      if ( $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcCustomerSpecificName'}->{'content'} )
      {
        $pushData_ph->{'AdcConfigSet'}{'AdcHwUnit'}[0]{'AdcChannel'}[0]{'AdcRbCustSpecName'} =
           {'content' =>
               $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcCustomerSpecificName'}->{'content'}};
      }
    }

      else
      {
        my $hwunit_s   = $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcHardwareUnit'}->{'content'};
        my $channelId_s = $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcChannelId'}->{'content'};

        $pushData_ph = {
          'Adc__KEY'      => {'content' => 'Adc'},
          'AdcConfigSet'  => {
            'AdcConfigSet__KEY' => {'content' => 'AdcConfigSet'.$postBuildCfgID_s},
            'AdcHwUnit'         => [{
              'AdcHwUnit__KEY'  => {'content' => $hwUnitName_s},
              'AdcHwUnitId'     => {'content' => $hwunit_s},
              'AdcChannel'                   => [{
                'AdcChannel__KEY'            => {'content' => $signalName_s},
                'AdcChannelConvTime'         => {'content' => '1'},
                'AdcChannelHighLimit'        => {'content' => 0},
                'AdcChannelId'               => {'content' => $channelId_s},
                'AdcChannelLimitCheck'       => {'content' => 'false'},
                'AdcChannelLowLimit'         => {'content' => 0},
                'AdcChannelResolution'       => {'content' => $resolution_s},
                'AdcChannelSampTime'         => {'content' => 1},
                                                }],
              'AdcGroup'                     => [{
                'AdcGroup__KEY'              => {'content' => $groupKey_s},
                'AdcGroupAccessMode'         => {'content' => $groupAccessmode_s},
                'AdcGroupConversionMode'     => {'content' => $groupConvmode_s},
                'AdcGroupId'                 => {'content' => $groupIdValue_s},
                'AdcGroupPriority'           => {'content' => $groupPriority_s},
                'AdcGroupReplacement'        => {'content' => $groupReplacement_s},
                'AdcGroupTriggSrc'           => {'content' => $groupTriggSrc_s},
                'AdcHwTrigSignal'            => {'content' => $groupTrigSignal_s},
                'AdcNotification'            => {'content' => $groupNotification_s},
                'AdcStreamingBufferMode'     => {'content' => $groupStreamingBufferMode_s},
                'AdcStreamingNumSamples'     => {'content' => $groupStreamigNumSamples_s},
                'AdcGroupDefinition'         => [{
                     'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Adc/AdcConfigSet'.$postBuildCfgID_s.'/'.$hwUnitName_s.'/'.$signalName_s}],
                                                }],
                                   }],
                             },
                       };

        # Updating hash(pushing to AUTOSAR MCAL ADC) with Customer Specific Name
        if ( $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcCustomerSpecificName'}->{'content'} )
        {
          $pushData_ph->{'AdcConfigSet'}{'AdcHwUnit'}[0]{'AdcChannel'}[0]{'AdcRbCustSpecName'} =
            {'content' => $signal_info_h->{$nameDataSet_s}{'SignalNames'}{$signalName_s}{'AdcCustomerSpecificName'}->{'content'}};
        }

        # Updating hash(pushing to AUTOSAR MCAL ADC) with access mode
        if ( defined $accessMode_s )
        {
          $pushData_ph->{'AdcConfigSet'}{'AdcHwUnit'}[0]{'AdcChannel'}[0]{'AdcRbChannelResAccess'} = $accessMode_s;
        }

        # Updating hash(pushing to AUTOSAR MCAL ADC) with DMA Shortname
        if ( defined $dmaShortName_s )
        {
          $pushData_ph->{'AdcConfigSet'}{'AdcHwUnit'}[0]{'AdcChannel'}[0]{'AdcRbChannelResDmaName'} = $dmaShortName_s;
        }
      }

      # Forward the signal's configuration
      conf_process::Push("rba_IoMcuAdc",
            ["Adc"],
            [$pushData_ph],
            '/AUTOSAR_Adc/EcucModuleDefs' );
    }
  }

  # Push the MUX Connected to Info from rba_IoMcuAdc to AUTOSAR MCAL ADC layer.
  my $pushMuxData_ph;
  my $isMuxConfPresent_s = 0;

  # Check if Multiplexer configuration is available
  if ( defined $ecucConfig_h->{'DataSetsMuxConf'} )
  {
    # Loop over all available PostBuild configurations in rba_IoMcuAdc
    foreach my $postBuildCfg_s ( sort( keys( %{ $ecucConfig_h->{'DataSetsMuxConf'} } ) ) )
    {
      # Extract the hash containing the MUX info for this postbuild configuration
      my $McuAdcMuxCfg_h = $ecucConfig_h->{'DataSetsMuxConf'}{$postBuildCfg_s};
      my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s,$postBuildCfg_s);

      # Loop over all MUX Configuration in rba_IoMcuAdc
      foreach my $McuAdcMuxCfg_s ( sort( keys(%{$McuAdcMuxCfg_h}) ) )
      {
        my $McuAdcMuxName_s = $ecucConfig_h->{'DataSetsMuxConf'}{$postBuildCfg_s}{$McuAdcMuxCfg_s}{'MuxShortName'};
        my $McuAdcMuxConn_s = $ecucConfig_h->{'DataSetsMuxConf'}{$postBuildCfg_s}{$McuAdcMuxCfg_s}{'Adc_ConnectedTo_ref'};

        $pushMuxData_ph = {
            'Adc__KEY'      => {'content' => 'Adc'},
              'AdcConfigSet'  => {
                    'AdcConfigSet__KEY' => {'content' => 'AdcConfigSet'.$postBuildCfgID_s},
                       'AdcMuxConfig'      => [{
                       'AdcMuxConfig__KEY'  => {'content' => $McuAdcMuxName_s},
                       'AdcMuxInput'        => {'content' => $McuAdcMuxConn_s},
                                              }],
                                 },
                           };

        # Forward the MUX configuration
        conf_process::Push("rba_IoMcuAdc",
                          ["Adc"],
                          [$pushMuxData_ph],
                          '/AUTOSAR_Adc/EcucModuleDefs');

        # Increment the local variable to denote the presence of External Multiplexer
        $isMuxConfPresent_s++ ;
       }
     }
   }

  # Push the general settings from rba_IoMcuAdc to AUTOSAR MCAL ADC layer.
  my $enableMuxUsage_s;

  # Set the AdcEnableMuxUse value based on E-MUX availability
  if ($isMuxConfPresent_s == 0)
  {
    $enableMuxUsage_s = 'false';
  }
  else
  {
    $enableMuxUsage_s = 'true';
  }

  my %pushGeneralData_h = (
     'Adc__KEY'   => {'content' => 'Adc'},
     'AdcGeneral'                   => {
       'AdcGeneral__KEY'            => {'content' => 'AdcGeneral'},
       'AdcEnableLimitCheck'        => {'content' => 'false'},
       'AdcEnableMedc17Legacy'      => {'content' => 'true'},
       'AdcEnableMuxUse'            => {'content' => $enableMuxUsage_s},
       'AdcEnableQueuing'           => {'content' => 'false'},
       'AdcEnableStartStopGroupApi' => {'content' => 'true'},
       'AdcGetStreamLastPointerApi' => {'content' => 'true'},
       'AdcGrpNotifCapability'      => {'content' => 'true'},
       'AdcHwTriggerApi'            => {'content' => 'true'},
       'AdcPriorityImplementation'  => {'content' => 'ADC_PRIORITY_NONE'},
       'AdcReadGroupApi'            => {'content' => 'true'},
       'AdcResultAlignment'         => {'content' => 'ADC_ALIGN_LEFT'},
                                       },
                          );

   conf_process::Push("rba_IoMcuAdc",
            ["Adc"],
            [\%pushGeneralData_h],
            '/AUTOSAR_Adc/EcucModuleDefs' );
}

#--------------------------------------------------------------------------------------------------------------------
# ForwardToPort: Pushes configuration data to the AUTOSAR-MCAL-PWM module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (already prepared) Postbuild configuration hash [IN]
#
# Return Value:
# None
#--------------------------------------------------------------------------------------------------------------------
sub ForwardToPort
{
  # Store supplied information
  my $nameAction_s              = $_[0];
  my $ecucConfig_ph             = $_[1];

  if ( defined ($ecucConfig_ph) )
  {
    my $MachineFam_s = GetMachineType();
    my $MachineFamSub_s = GetMachineSubType();

    # Find mapped package for different machine subtypes
    my %devicePackage_h = GetDevicePackage($MachineFam_s, $MachineFamSub_s);

    # Loop over all available PostBuild configurations
    foreach my $postBuilCfg_s ( sort( keys( %{ $ecucConfig_ph->{'DataSetsSignals'} } ) ) )
    {
      # Get the PostBuild configuration's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $postBuilCfg_s );

      # Extract the hash containing the signals for this postbuild configuration
      my $signals_h = $ecucConfig_ph->{'DataSetsSignals'}{$postBuilCfg_s};

      # Loop over all signals
      foreach my $signalName_s (sort(keys(%{$signals_h})))
      {
        # Extract the hash containing one signal
        my $signal_h = $signals_h->{$signalName_s};
        my $signalconnected_s = $signal_h->{'SignalConnector'};
        my ( $PortPinInitialMode_s, $portConnected_s, $portHwunit_s, $portPin_s );

        if ( $signalconnected_s =~ /^(MUX_[\d]+)[\_]([\d]+)\b/)
        {
          my $muxUnitId_s = $1;
          $signalconnected_s = $ecucConfig_ph->{'DataSetsMuxConf'}{$postBuilCfg_s}{$muxUnitId_s}{'Adc_ConnectedTo_ref'};
        }

        # For ST devices: if there is a synonym for the connector use this.
        if (defined ($devicePackage_h{$signalconnected_s}{'synonym'}))
        {
          $signalconnected_s = $devicePackage_h{$signalconnected_s}{'synonym'};
        }

        # Note that PortConnection is not required for every signal.
        if (($MachineFam_s eq 'MCU_RB_JDP_UC1') || ($MachineFam_s eq 'MCU_RB_ST_UC1'))
        {
            my $mscr_s = $devicePackage_h{$signalconnected_s}{'MSCR'};
            $portConnected_s = $devicePackage_h{$signalconnected_s}{'PortConnection'};
            $PortPinInitialMode_s = 'PORT_PIN_MODE_INPUT_ADC_MSCR'.$mscr_s.'_SSS0';
        }
        elsif ($MachineFam_s eq 'MCU_RB_IFX_UC1')
        {
            $portConnected_s = $devicePackage_h{$signalconnected_s}{'PortConnection'};
            $PortPinInitialMode_s = 'PORT_PIN_MODE_INPUT_ADC';
        }

        # Pushing the configuration datas to AUTOSAR MCAL PWM
        if ( defined ($portConnected_s) )
        {
          $portConnected_s =~ /^PORT_(\d{2}|[A-Z])[\_]([\d]+)\b/;
          $portHwunit_s = $1;
          $portPin_s = $2;
          my %pushData_h = (
              'Port__KEY'     => {'content' => 'Port'},
              'PortConfigSet' => {
                'PortConfigSet__KEY' => {'content' => 'PortConfigSet'.$postBuildCfgID_s},
                'PortContainer'      => {
                  'PortContainer__KEY' => {'content' => "Port_".$portHwunit_s},
                   # PortNumberOfPortPins will be calculated by the Port module.
                   'PortPin'                        => {

                   # original
                   # 'PortPin__KEY'                  => {'content' => $signalName_s},

                   # new syntax for more than one output connection
                     'PortPin__KEY'                 => {'content' =>
                         "${signalName_s}_P${portHwunit_s}_" .int($portPin_s)},
                     'PortPinRbHwConnector'         => {'content' => 'PORT_' . $portHwunit_s . '_' . $portPin_s},
                     'PortPinDirection'             => {'content' => 'PORT_PIN_DIRECTION_IN'},
                     'PortPinDirectionChangeable'   => {'content' => 'false'},
                     'PortPinModeChangeable'        => {'content' => 'false'},
                     'PortPinRbCharacteristicInput' => {'content' => 'PORT_PIN_CHARACTERISTIC_INPUT_NOPULL'},
                     'PortPinMode'                  => $PortPinInitialMode_s,
                     'PortPinInitialMode'           => $PortPinInitialMode_s,
                                                       }
                                        }
                                 }
                           );
          conf_process::Push("rba_IoMcuAdc",
             ["Port"],
             [\%pushData_h],
             '/AUTOSAR_Port/EcucModuleDefs'
          );
        }
      }
    }
  }
}

#---------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the post-build time header file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to the (already prepared) Postbuild configuration hash [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
# $_[4]: Reference to the group info hash [IN]
# $_[5]: Reference to the signal info hash [IN]
# $_[6]: Reference to the Unique Signal info array [IN]
#
# Return Value:
# None
#---------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgH
{
  # Store the supplied information
  my $dirSource_s                    = $_[0];
  my $dirDestination_s               = $_[1];
  my $ecucConfig_ph                  = $_[2];
  my $ecucGeneral_ph                 = $_[3];
  my $group_info_ph                  = $_[4];
  my $signal_info_ph                 = $_[5];
  my $uniqueSignals_pa               = $_[6];
  my $nameAction_s                   = (caller(1))[3] . "->" . (caller(0))[3];

  my $nameTemplateFile_s             = 'rba_IoMcuAdc_PBcfg.ht';
  my $nameGenFile_s                  = 'rba_IoMcuAdc_PBcfg.h';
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

  # Fill out the Adc_General setting
  $generalDefines_s .= sprintf("\n// Enables/disables the version info API\n");
  $generalDefines_s .= CreateDefine( "RBA_IOMCUADC_CFG_VERSION_INFO_API", (
      ($ecucGeneral_ph->{'rba_IoMcuAdc_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF'));
  $generalDefines_s .= sprintf("\n// Enables/disables the development error detection functionality\n");
  $generalDefines_s .= CreateDefine( "RBA_IOMCUADC_CFG_DEV_ERROR_DETECT", (
      ($ecucGeneral_ph->{'rba_IoMcuAdc_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF'));
  $generalDefines_s .= sprintf("\n// Status of Request Compatibility Tag\n// Default value is RBA_IOMCUADC_OLD - "
                    . "It means that the IoSrv package used is lesser than BC : IoSrv / 5.5.0; 0\n");
  $generalDefines_s .= CreateDefine( "RBA_IOMCUADC_CFG_REQUEST_COMPATIBILITY", (
      ($ecucGeneral_ph->{'rba_IoMcuAdc_RequestCompatibility'} eq 'New') ? 'RBA_IOMCUADC_NEW' : 'RBA_IOMCUADC_OLD'));

  # Move the contents of RBA_IOMCUADC_GENERAL_CONFIG section to the template
  $contentsGenFile_s =~ s/<\/RBA_IOMCUADC_GENERAL_CONFIG\/>/$generalDefines_s/;

  my $xMcuAdcSigDefine_s .= "";   # To Define List of all Adc signal Ids
  my $numSignalNameDefines_s  = 0;

  foreach my $ecucIoMcuAdcSignal_s (sort (@{$uniqueSignals_pa}) )
  {
      my $idMcuAdcSignal_s  = sprintf("rba_IoMcuAdcConf_rba_IoMcuAdc_SignalAdc_%s",$ecucIoMcuAdcSignal_s);
      $xMcuAdcSigDefine_s  .= sprintf("#define %-60s %s\n",$idMcuAdcSignal_s,$numSignalNameDefines_s."u");
      $numSignalNameDefines_s++;
  }

  my @triggertype_a = ('Background','ADC_Timer_Trigger1','ADC_Timer_Trigger2',
      'ADC_Event_Trigger1','ADC_Event_Trigger2','Software');
  $xMcuAdcSigDefine_s .= sprintf("\n\n// Definition for total number of possible Trigger Types");
  my $numTriggerType_s = $#triggertype_a+1;
  $xMcuAdcSigDefine_s .= sprintf("\n#define %-60s %s\n","RBA_IOMCUADC_NUM_TRIGGER_TYPES", $numTriggerType_s."u");

  my $maxRambuffer_s = 0;
  my $prototype_s ="\n#define  RBA_IOMCUADC_START_SECTION_VAR_CLEARED_16\n#include RBA_IOMCUADC_MEMMAP_H\n\n";
  foreach my $nameDataSet_s ( sort( keys( %{$signal_info_ph} ) ) )
  {
    # To find the maximum number of channels in datasets
    my $maxSignals_s = $group_info_ph->{$nameDataSet_s}{'Totals'}{'NoofRamBuffer'}{'content'};
    $maxRambuffer_s = $maxSignals_s if ($maxSignals_s > $maxRambuffer_s);
  }
  $xMcuAdcSigDefine_s .= sprintf("\n// Definition for total number of signal entries.");
  $xMcuAdcSigDefine_s .= sprintf("\n#define %-60s %s\n","RBA_IOMCUADC_NUM_MAX_SIGNAL_ENTRIES", $maxRambuffer_s."u");

  # Move the contents of RBA_IOMCUADC_SIGID_DEFINE section to the template
  $contentsGenFile_s =~ s/<\/RBA_IOMCUADC_SIGID_DEFINE\/>/$xMcuAdcSigDefine_s/;

  $prototype_s .= "extern rba_IoMcuAdc_ValueGroupType_tu16 rba_IoMcuAdc_rambuffer[RBA_IOMCUADC_NUM_MAX_SIGNAL_ENTRIES];\n\n"
       ."#define  RBA_IOMCUADC_STOP_SECTION_VAR_CLEARED_16\n#include RBA_IOMCUADC_MEMMAP_H\n\n";

  my $dma_dummy_int_s;
  foreach my $nameDataSet_s ( sort( keys( %{$signal_info_ph} ) ) )
  {
    my $dma_dummy_int1_s;
    foreach my $signalname_s( sort( keys( %{ $signal_info_ph->{$nameDataSet_s}{'SignalNames'} } ) ) )
    {
      if ( $signal_info_ph->{$nameDataSet_s}{'SignalNames'}{$signalname_s}{'Adc_AccessMode'} ne
          "ADC_RB_ACCESS_MODE_NORMAL" )
      {
        $dma_dummy_int1_s =
            "extern rba_IoMcuAdc_ValueGroupType_tu16 rba_IoMcuAdc_rambuffer_Dummy_".$nameDataSet_s.";\n";
      }
    }
    if ( defined $dma_dummy_int1_s )
    {
      $dma_dummy_int_s .= $dma_dummy_int1_s;
    }
  }
  if ( defined $dma_dummy_int_s )
  {
    $prototype_s .= "\n\n#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_16\n#include RBA_IOMCUADC_MEMMAP_H\n\n";
    $prototype_s .= $dma_dummy_int_s;
    $prototype_s .= "\n#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_16\n#include RBA_IOMCUADC_MEMMAP_H\n\n\n";
  }

  $prototype_s .= "\n#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_UNSPECIFIED\n#include RBA_IOMCUADC_MEMMAP_H\n\n";
  foreach my $nameDataSet_s( sort( keys( %{$group_info_ph} ) ) )
  {
    my $maxgroup_s = $group_info_ph->{$nameDataSet_s}{'Totals'}{'NoofGroups'}{'content'};

    # check if configuration is not empty
    if (defined $maxgroup_s)
    {
        $prototype_s .= "extern rba_IoMcuAdc_ValueGroupType_tu16* GroupRamIndex".GetPostBuildConfigSetID(
            $nameAction_s, $nameDataSet_s)."[".$maxgroup_s."u]; \n";
    }
  }
  $prototype_s .= "\n#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_UNSPECIFIED\n#include RBA_IOMCUADC_MEMMAP_H\n\n";

  $prototype_s .= "\n\n#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_8\n#include RBA_IOMCUADC_MEMMAP_H\n\n";
  foreach my $nameDataSet_s( sort( keys( %{$group_info_ph} ) ) )
  {
    my @triggertype_a = ('Background','ADC_Timer_Trigger1','ADC_Timer_Trigger2','ADC_Event_Trigger1',
        'ADC_Event_Trigger2','Software');
    foreach my $triggertype_s( @triggertype_a )
    {
      if ( $group_info_ph->{$nameDataSet_s}{'Totals'}{$triggertype_s}{'NoofGroups'}{'content'} != 0 )
      {
        my $notriggroups_s = $group_info_ph->{$nameDataSet_s}{'Totals'}{$triggertype_s}{'NoofGroups'}{'content'};
        $prototype_s .= "extern rba_IoMcuAdc_GroupType_tu8 rba_IoMcuAdc_".$triggertype_s.
            GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s )."[".$notriggroups_s."u];\n";
      }
    }
  }
  $prototype_s .= "\n#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_8\n#include RBA_IOMCUADC_MEMMAP_H\n\n";

  # Move the contents of RBA_IOMCUADC_PROTOTYPE section to the template
  $contentsGenFile_s =~ s/<\/RBA_IOMCUADC_PROTOTYPE\/>/$prototype_s/;

  # Insert the prototype declaration for configuration data set and call back functions that are used in MCAL ADC layer
  my $prototypeCB_s = "";
  my @callback_a;
  my @nameDataSets_a = sort( keys( %{$group_info_ph} ) );

  # Create redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1
  $prototypeCB_s .= "// Create redefinition macros required for PostBuildSelectable configuration approach according to AR4.2.1\n";
  if (scalar(@nameDataSets_a) > 1)
  {
    $prototypeCB_s .= join("", map(CreateDefine("rba_IoMcuAdc_Config" . GetPostBuildConfigSetID($nameAction_s, $_), $_),
                                   @nameDataSets_a)) . "\n";
  }
  else
  {
    # Special treatment in case only one PB variant is present
    $prototypeCB_s .= CreateDefine("rba_IoMcuAdc_Config", $nameDataSets_a[0]) . "\n";
  }

  foreach my $nameDataSet_s ( @nameDataSets_a )
  {
    # Prototype declaration for configuration data set
    $prototypeCB_s .= "\n\n#define  RBA_IOMCUADC_START_SECTION_CONST_32\n#include RBA_IOMCUADC_MEMMAP_H\n\n";
    $prototypeCB_s .= "// Prototype declaration of rba_IoMcuAdc_ConfigType for post build variant \"$nameDataSet_s\"\n";
    $prototypeCB_s .= "extern const rba_IoMcuAdc_ConfigType " . $nameDataSet_s . ";"."\n";
    $prototypeCB_s .= "\n#define  RBA_IOMCUADC_STOP_SECTION_CONST_32\n#include RBA_IOMCUADC_MEMMAP_H\n\n";

    if (scalar(keys(%{$group_info_ph->{$nameDataSet_s}{'HWUnits'}})) > 0)
    {
      # Prototype declaration for call back functions
      $prototypeCB_s .= "\n\n#define  RBA_IOMCUADC_START_SECTION_CODE_NORMAL\n#include RBA_IOMCUADC_MEMMAP_H\n\n";
      $prototypeCB_s .= "// Prototype declaration of callback function and GroupNotification in \"$nameDataSet_s\"\n";
      foreach my $hwunit_s ( sort( keys( %{ $group_info_ph->{$nameDataSet_s}{'HWUnits'} } ) ) )
      {
        my $group_ref_ph = $group_info_ph->{$nameDataSet_s}{'HWUnits'}{$hwunit_s}{'Groups'};
        foreach my $groupId_s ( sort( keys( %{$group_ref_ph} ) ) )
        {
          $prototypeCB_s .= "void rba_IoMcuCB_"
              .$groupId_s.GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s ) ."(void);\n";
          if ( defined ($group_ref_ph->{$groupId_s}{'AdcCallBack'}))
          {
            my $groupCallback_pa = $group_ref_ph->{$groupId_s}{'AdcCallBack'};
            foreach my $callback_s ( @$groupCallback_pa )
            {
              # Loop to avoid redeclaration of call back functions among different datasets
              push( @callback_a,$callback_s );
              my $callbacklen_s=@callback_a;
              my $temp_s=0;
              my $temp1_s=0;
              for(my $temp_s=0; $temp_s<($callbacklen_s); $temp_s++)
              {
                if ( ($callback_a[$temp_s] eq $callback_s) )
                {
                  $temp1_s+=1;
                }
              }
              if ( $temp1_s == 1 )
              {
                $prototypeCB_s .= "extern void ".$callback_s."(void);\n";
              }
            }
          }
        }
      }
      $prototypeCB_s .= "\n#define  RBA_IOMCUADC_STOP_SECTION_CODE_NORMAL\n#include RBA_IOMCUADC_MEMMAP_H\n\n";
    }
  }

  my $backgroundcallback_s = $ecucGeneral_ph->{'rba_IoMcuAdc_BGcallbackfun'};
  if ( defined $backgroundcallback_s )
  {
    $prototypeCB_s .= "\n\n#define  RBA_IOMCUADC_START_SECTION_CODE_NORMAL\n#include RBA_IOMCUADC_MEMMAP_H\n";
    $prototypeCB_s .= "// Prototype declaration of callback function which is "
      ."called after all background channels conversion \n";
    $prototypeCB_s .= "extern void ".$backgroundcallback_s."(void);\n";
    $prototypeCB_s .= "\n#define  RBA_IOMCUADC_STOP_SECTION_CODE_NORMAL\n#include RBA_IOMCUADC_MEMMAP_H\n";
  }

  # Write the filled out template to the output file
  $contentsGenFile_s =~ s/<\/RBA_IOMCUADC_PROTOTYPE_CALLBACK\/>/$prototypeCB_s/;

  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#---------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgC: Generates the post-build time source file
#
# Parameters:
# $_[0]: Source directory of the template file for this generator [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to the group info hash [IN]
# $_[3]: Reference to the signal info hash [IN]
# $_[4]: Reference to (already prepared) signal information [IN]
# $_[5]: Reference to the Unique Signal info array [IN]
#
# Return Value:
# None
#---------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgC
{
  # Store supplied information
  my $dirSource_s                    = $_[0];
  my $dirDestination_s               = $_[1];
  my $group_info_ph                  = $_[2];
  my $signal_info_ph                 = $_[3];
  my $ecucGeneral_ph                 = $_[4];
  my $uniqueSignals_pa               = $_[5];
  my $nameAction_s                   = (caller(1))[3] . "->" . (caller(0))[3];

  my $nameTemplateFile_s             = 'rba_IoMcuAdc_PBcfg.ct';
  my $nameGenFile_s                  = 'rba_IoMcuAdc_PBcfg.c';
  my $contentsGenFile_s              = '';
  my $generalDefines_s               = '';

  my %mcu_channelindex_h;

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  open(TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s) or
      conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
  {
    local $/;
    $contentsGenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  # Fill out the RBA_IOMCUADC_CFG_GROUPINITIALRAMINDEX section
  my $codeSignalLists_s = '';
  my $codeGroupRamIndex_s = '';
  foreach my $nameDataSet_s( sort( keys( %{$group_info_ph} ) ) )
  {
    my $maxgroup_s = $group_info_ph->{$nameDataSet_s}{'Totals'}{'NoofGroups'}{'content'};

    # check if configuration is not empty
    if (!defined $maxgroup_s)
    {
      $maxgroup_s = 0;
    }

    # Check for signals in the data set...
    if (   (!exists $signal_info_ph->{$nameDataSet_s})
        || (!exists $signal_info_ph->{$nameDataSet_s}{'SignalNames'})
        || (scalar(keys(%{$signal_info_ph->{$nameDataSet_s}{'SignalNames'}})) == 0))
    {
        # ...and create empty configuration if no signal is found
        $codeSignalLists_s .= "\n#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_UNSPECIFIED \n#include RBA_IOMCUADC_MEMMAP_H\n";
        $codeSignalLists_s .= "// Empty group info that is relevant for the initialization function of rba_IoMcuAdc in \"$nameDataSet_s\"\n";
        $codeSignalLists_s .= "const rba_IoMcuAdc_ConfigType ".$nameDataSet_s." =\n";
        $codeSignalLists_s .= "{\n";
        $codeSignalLists_s .= "    0u,\n";
        $codeSignalLists_s .= "    NULL_PTR,\n";
        $codeSignalLists_s .= "    NULL_PTR,\n";
        $codeSignalLists_s .= "    NULL_PTR,\n";
        $codeSignalLists_s .= "};\n\n";
        $codeSignalLists_s .= "#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_UNSPECIFIED \n#include RBA_IOMCUADC_MEMMAP_H\n\n\n";

        # Nothing else to do.
        next;
    }

    $codeGroupRamIndex_s .= "\n// Array definition to hold the information of RAM "
        ."initial address location in dataset \"$nameDataSet_s\"\n";
    $codeGroupRamIndex_s .= "rba_IoMcuAdc_ValueGroupType_tu16* GroupRamIndex"
         .GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s )."[".$maxgroup_s."u] = \n{\n";
    foreach my $groupId_s (0..($maxgroup_s-1))
    {
      # Add leading zeros to group ID to ensure that sort algorithm in Adc will find the
      # same order as added to $group_info_h above. Works with 2 digits which is sufficient
      # for this controllers.
      my $groupKey_s;
      if ($groupId_s < 10)
      {
        $groupKey_s = 'AdcGroup_Id0'.$groupId_s;
      }
      else
      {
        $groupKey_s = 'AdcGroup_Id'.$groupId_s;
      }

      my $grouprambuffer_s = $group_info_ph->{$nameDataSet_s}{'Totals'}{'GroupIds'}{$groupKey_s}{'AdcGroupRamIndex'}{'content'};
      $codeGroupRamIndex_s .= "  &rba_IoMcuAdc_rambuffer[".$grouprambuffer_s."u],\n";
    }
    $codeGroupRamIndex_s .= "};\n";
  }

  # Move the contents of RBA_IOMCUADC_CFG_GROUPINITIALRAMINDEX section to the template
  $contentsGenFile_s =~ s/<\/RBA_IOMCUADC_CFG_GROUPINITIALRAMINDEX\/>/$codeGroupRamIndex_s/;

  # Fill out the RBA_IOMCU_RAM_BUFFER_DECLARATION section and RBA_IOMCUADC_CFG_SIGNAL_LISTS section
  # Loop over Datasets
  foreach my $nameDataSet_s ( sort( keys( %{$signal_info_ph} ) ) )
  {
    my $numSignals_s = @{$uniqueSignals_pa};

    # Check for signals in the data set...
    if (   (!exists $signal_info_ph->{$nameDataSet_s})
        || (!exists $signal_info_ph->{$nameDataSet_s}{'SignalNames'})
        || (scalar(keys(%{$signal_info_ph->{$nameDataSet_s}{'SignalNames'}})) == 0))
    {
        # Nothing to do.
        next;
    }

    $codeSignalLists_s .= "\n";
    $codeSignalLists_s .= "#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_UNSPECIFIED\n#include RBA_IOMCUADC_MEMMAP_H\n\n";
    $codeSignalLists_s .= "// Array of descriptors of all signals used in data set \"$nameDataSet_s\"\n";
    $codeSignalLists_s .=
        "static rba_IoMcuAdc_SigGrpConfig_tst " . $nameDataSet_s . "SigGrpDescs_ast[".$numSignals_s."u] =\n";
    $codeSignalLists_s .= "{\n";
    my $dma_buffer;

    foreach my $ecucIoMcuAdcSignal_s (sort @{$uniqueSignals_pa} )
    {
      if(exists $signal_info_ph->{$nameDataSet_s}{'SignalNames'}{$ecucIoMcuAdcSignal_s})
      {
        my $resolution_s  = $signal_info_ph->{$nameDataSet_s}{'SignalNames'}{$ecucIoMcuAdcSignal_s}{'AdcResolution'}{'content'};
        my $groupid_s     = $signal_info_ph->{$nameDataSet_s}{'SignalNames'}{$ecucIoMcuAdcSignal_s}{'AdcGroupId'}{'content'};
        my $triggerType_s = $signal_info_ph->{$nameDataSet_s}{'SignalNames'}{$ecucIoMcuAdcSignal_s}{'AdcTriggerType'}{'content'};
        my $signalramindex_s= $signal_info_ph->{$nameDataSet_s}{'SignalNames'}{$ecucIoMcuAdcSignal_s}{'AdcRamIndex'}{'content'};
        # must prevent leading "0" to avoid octal constants in c code
        if ($groupid_s =~/([a-z A-Z _ ]+)([0]?)(\d+)/ )
        {
            $groupid_s=$3;
        }

        # Fill out the signal name, Group Id, Resolution, RAM Buffer location, ID of the signal, Access Mode for
        # each signal based on the access mode
        if ( $signal_info_ph->{$nameDataSet_s}{'SignalNames'}{$ecucIoMcuAdcSignal_s}{'Adc_AccessMode'} eq
            "ADC_RB_ACCESS_MODE_NORMAL" )
        {
          $codeSignalLists_s .= "    {\n";
          $codeSignalLists_s .= "        // Signal \"$ecucIoMcuAdcSignal_s\"\n";
          $codeSignalLists_s .= CreateLine ( 2, $groupid_s."u,", "Group ID of the Signal" );
          $codeSignalLists_s .= CreateLine ( 2, $resolution_s."u,", "Resolution" );
          $codeSignalLists_s .= CreateLine ( 2, "&rba_IoMcuAdc_rambuffer[".$signalramindex_s."u],", "RAM Buffer Location" );
          $codeSignalLists_s .= CreateLine ( 2, "Adc_".$ecucIoMcuAdcSignal_s.",", "Index of the signal in the Adc driver" );
          $codeSignalLists_s .= CreateLine ( 2, "rba_IoMcuAdc_Normal_mode,", "Accessmode" );
          $codeSignalLists_s .= CreateLine ( 2, $triggerType_s.",", "Trigger Type" );
          $codeSignalLists_s .= "    },\n";
        }

        elsif( $signal_info_ph->{$nameDataSet_s}{'SignalNames'}{$ecucIoMcuAdcSignal_s}{'Adc_AccessMode'} eq
            "ADC_RB_ACCESS_MODE_REGISTER" )
        {
          $codeSignalLists_s .= "    {\n";
          $codeSignalLists_s .= "        // Signal \"$ecucIoMcuAdcSignal_s\" is using Direct Register Access Mode\n";
          $codeSignalLists_s .= CreateLine ( 2, $groupid_s."u,", "Group ID of the Signal" );
          $codeSignalLists_s .= CreateLine ( 2, $resolution_s."u,", "Resolution" );
          $codeSignalLists_s .= CreateLine ( 2, "&rba_IoMcuAdc_rambuffer_Dummy_".$nameDataSet_s.", ", "RAM Buffer Location" );
          $codeSignalLists_s .= CreateLine ( 2, "Adc_".$ecucIoMcuAdcSignal_s.",", "Index of the signal in the Adc driver" );
          $codeSignalLists_s .= CreateLine ( 2, "rba_IoMcuAdc_Directregister_mode,", "Accessmode" );
          $codeSignalLists_s .= CreateLine ( 2, $triggerType_s.",", "Trigger Type" );
          $codeSignalLists_s .= "    },\n";
          $dma_buffer         ="rba_IoMcuAdc_rambuffer_Dummy";
        }

        elsif( $signal_info_ph->{$nameDataSet_s}{'SignalNames'}{$ecucIoMcuAdcSignal_s}{'Adc_AccessMode'} eq
            "ADC_RB_ACCESS_MODE_DMA" )
        {
          $codeSignalLists_s .= "    {\n";
          $codeSignalLists_s .= "        // Signal $ecucIoMcuAdcSignal_s is using DMA Access Mode \n";
          $codeSignalLists_s .= CreateLine ( 2, $groupid_s."u,", "Group ID of the Signal" );
          $codeSignalLists_s .= CreateLine ( 2, $resolution_s."u,", "Resolution" );
          $codeSignalLists_s .= CreateLine ( 2, "&rba_IoMcuAdc_rambuffer_Dummy_".$nameDataSet_s.", ", "RAM Buffer Location" );
          $codeSignalLists_s .= CreateLine ( 2, "Adc_".$ecucIoMcuAdcSignal_s.",", "Index of the signal in the Adc driver" );
          $codeSignalLists_s .= CreateLine ( 2, "rba_IoMcuAdc_Dma_Transfer_mode,", "Accessmode" );
          $codeSignalLists_s .= CreateLine ( 2, $triggerType_s.",", "Trigger Type" );
          $codeSignalLists_s .= "    },\n";
          $dma_buffer         ="rba_IoMcuAdc_rambuffer_Dummy";
        }
      }
      else
      {
        $codeSignalLists_s .= "    {\n";
        $codeSignalLists_s .= "        // Signal $ecucIoMcuAdcSignal_s is unused by Adc\n";
        $codeSignalLists_s .= CreateLine ( 2, "RBA_IOMCUADC_DUMMY_NOTUSED,", "Dummy Group ID" );
        $codeSignalLists_s .= CreateLine ( 2, "0u,", "Dummy Resolution" );
        $codeSignalLists_s .= CreateLine ( 2, "NULL_PTR,", "Dummy RAM Buffer" );
        $codeSignalLists_s .= CreateLine ( 2, "ADC_CFG_LAST_SIGNAL_NUMBER,", "Dummy Index for the Signal" );
        $codeSignalLists_s .= CreateLine ( 2, "rba_IoMcuAdc_Notdefined,", "Dummy Access Mode" );
        $codeSignalLists_s .= CreateLine ( 2, "ADC_NotUsed,", "Dummy Trigger Type" );
        $codeSignalLists_s .= "    },\n";
      }
    }

    # Delete the last comma operator
    $codeSignalLists_s  =~ s/,\n$/\n/;
    $codeSignalLists_s .= "};\n";
    $codeSignalLists_s .= "#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_UNSPECIFIED\n#include RBA_IOMCUADC_MEMMAP_H\n\n";

    if ( defined $dma_buffer )
    {
      my $memmap_start = "\n#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_16\n#include RBA_IOMCUADC_MEMMAP_H\n\n";
      my $memmap_stop  = "#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_16\n#include RBA_IOMCUADC_MEMMAP_H\n\n\n";
      $codeSignalLists_s = $memmap_start."rba_IoMcuAdc_ValueGroupType_tu16 rba_IoMcuAdc_rambuffer_Dummy_$nameDataSet_s"
          . " = 0xFFFFu;\n\n". $memmap_stop . $codeSignalLists_s;
    }

    # Array definition which maps the GroupId to trigger type
    $codeSignalLists_s .= "\n\n#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_8 \n#include RBA_IOMCUADC_MEMMAP_H \n";
    $codeSignalLists_s .= "\n//Array definition to hold the information of indices that is "
        ."assigned to each trigger type in \"$nameDataSet_s\"\n";
    my @triggertype_a = ('Background','ADC_Timer_Trigger1','ADC_Timer_Trigger2','ADC_Event_Trigger1',
        'ADC_Event_Trigger2','Software');
    foreach my $triggertype_s( @triggertype_a )
    {
      if ( $group_info_ph->{$nameDataSet_s}{'Totals'}{$triggertype_s}{'NoofGroups'}{'content'} != 0 )
      {
        my $notriggroups_s = $group_info_ph->{$nameDataSet_s}{'Totals'}{$triggertype_s}{'NoofGroups'}{'content'};
        $codeSignalLists_s .= "rba_IoSigAdc_GroupType_tu8 rba_IoMcuAdc_".$triggertype_s.
           GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s)."[".$notriggroups_s."u] = {";
        # remove leading 0 in IDs to avoid octal numbers in code
        my @id_a;
        foreach my $id_s(@{$group_info_ph->{$nameDataSet_s}{'Totals'}{$triggertype_s}{'GroupIds'}})
        {
          push(@id_a, (int($id_s))."u");
        }
        $codeSignalLists_s .= join(',',@id_a);
        $codeSignalLists_s .="};\n";
      }
    }
    my $numGroups_s  = $group_info_ph->{$nameDataSet_s}{'Totals'}{'NoofGroups'}{'content'};
    $codeSignalLists_s .= "\n";
    $codeSignalLists_s .= "#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_8\n#include RBA_IOMCUADC_MEMMAP_H\n\n\n";

    $codeSignalLists_s .=
        "\n#define  RBA_IOMCUADC_START_SECTION_VAR_INIT_UNSPECIFIED \n#include RBA_IOMCUADC_MEMMAP_H\n";
    $codeSignalLists_s .= "// Array to hold the Trigger type info in \"$nameDataSet_s\"\n";
    $codeSignalLists_s .=
        "static rba_IoMcuAdc_Trigger_tst ".$nameDataSet_s."Trigger_acst[RBA_IOMCUADC_NUM_TRIGGER_TYPES]=\n";
    $codeSignalLists_s .= "{\n";
    foreach my $triggertype_s(@triggertype_a)
    {
      $codeSignalLists_s .="  {\n";
      $codeSignalLists_s .=
          "    ".$group_info_ph->{$nameDataSet_s}{'Totals'}{$triggertype_s}{'NoofGroups'}{'content'}."u,\n";
      $codeSignalLists_s .=
          "    ".$group_info_ph->{$nameDataSet_s}{'Totals'}{$triggertype_s}{'GroupIndexes'}{'content'}.",\n";
      $codeSignalLists_s .=
          "    ".$triggertype_s."\n";
      $codeSignalLists_s .="  },\n";
    }

    # Delete the last comma operator
    $codeSignalLists_s  =~ s/,\n$/\n/;
    $codeSignalLists_s .= "};\n\n";

    $codeSignalLists_s .=
         "#define  RBA_IOMCUADC_STOP_SECTION_VAR_INIT_UNSPECIFIED \n#include RBA_IOMCUADC_MEMMAP_H\n\n\n\n";

    # Group configuration data set to hold group information
    $codeSignalLists_s .=
         "#define  RBA_IOMCUADC_START_SECTION_CONST_32 \n#include RBA_IOMCUADC_MEMMAP_H\n\n";
    $codeSignalLists_s .=
        "// Group info that is relevant for the initialization function of rba_IoMcuAdc in \"$nameDataSet_s\"\n";
    $codeSignalLists_s .= "const rba_IoMcuAdc_ConfigType ".$nameDataSet_s." =\n";
    $codeSignalLists_s .= "{\n";
    $codeSignalLists_s .= "    ".$group_info_ph->{$nameDataSet_s}{'Totals'}{'NoofGroups'}{'content'}."u,\n";
    $codeSignalLists_s .= "    ".$nameDataSet_s."Trigger_acst,\n";
    $codeSignalLists_s .= "    GroupRamIndex".GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s ).",\n";
    $codeSignalLists_s .=
         "    rba_IoMcuAdc_ConfigSet".GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s )."SigGrpDescs_ast\n";
    $codeSignalLists_s .= "};\n\n";

    $codeSignalLists_s .=
         "#define  RBA_IOMCUADC_STOP_SECTION_CONST_32 \n#include RBA_IOMCUADC_MEMMAP_H\n\n";
  }

  # Move the contents of RBA_IOMCUADC_CFG_SIGNAL_LISTS section to the template
  $contentsGenFile_s =~ s/<\/RBA_IOMCUADC_CFG_SIGNAL_LISTS\/>/$codeSignalLists_s/;

  # Move the contents of RBA_IOMCU_RAM_BUFFER_DECLARATION section to the template
  my $codeRambuffer_s = "\nrba_IoMcuAdc_ValueGroupType_tu16 rba_IoMcuAdc_rambuffer[RBA_IOMCUADC_NUM_MAX_SIGNAL_ENTRIES];\n";
  $contentsGenFile_s =~ s/<\/RBA_IOMCUADC_CFG_RAMBUFFER_DECLARATION\/>/$codeRambuffer_s/;

  # Fill out the RBA_IOMCUADC_CFG_DATA_SETS section
  my $codeDataSets_s = '';
  my $datasetnum_s = scalar ( ( keys %{$group_info_ph} ) );
  $codeDataSets_s .= "\nconst rba_IoMcuAdc_ConfigType * rba_IoMcuAdc_GrpInfoConfigSetList_acpcst[".$datasetnum_s."]=\n";
  $codeDataSets_s .= "{\n";
  foreach my $nameDataSet_s ( sort( keys( %{$group_info_ph} ) ) )
  {
    $codeDataSets_s .= "    &rba_IoMcuAdc_ConfigSet".GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s ).",\n";
  }

  # Delete last Comma Operator
  $codeDataSets_s  =~ s/,\n$/\n/;
  $codeDataSets_s .= "};\n";

  # Move the contents of RBA_IOMCUADC_CFG_DATA_SETS section to the template
  $contentsGenFile_s =~ s/<\/RBA_IOMCUADC_CFG_DATA_SETS\/>/$codeDataSets_s/;

  # Fill out the RBA_IOMCUADC_CFG_DEFINITION_CALLBACK section which has function definition of each group Notification
  my $codeDefinitionCB_s = '';

  # Loop over Datasets
  foreach my $nameDataSet_s ( sort( keys( %{$group_info_ph} ) ) )
  {
    # Check for signals in the data set...
    if ( !( scalar(keys(%{$group_info_ph->{$nameDataSet_s}{'HWUnits'}})) > 0 ) )
    {
        # Nothing else to do.
        next;
    }

    $codeDefinitionCB_s .= "// Function definition of Group Notification function in \"$nameDataSet_s\"\n";
    foreach my $hwunit_s ( sort( keys( %{ $group_info_ph->{$nameDataSet_s}{'HWUnits'} } ) ) )
    {
      my $group_ref_ph = $group_info_ph->{$nameDataSet_s}{'HWUnits'}{$hwunit_s}{'Groups'};
      foreach my $groupId_s ( sort( keys( %{$group_ref_ph} ) ) )
      {
        $groupId_s =~ /AdcGroup_Id([0]?)(\d+)/;
        my $groupKey_s = $2;
        if ($group_ref_ph->{$groupId_s}{'AdcGroupAccessmode'} eq "ADC_RB_ACCESS_MODE_NORMAL" )
        {
          $codeDefinitionCB_s .= "\n";
          $codeDefinitionCB_s .= "void rba_IoMcuCB_" .$groupId_s.
              GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s ) ."(void)\n{\n";
          my $backgroundcallback_s = $ecucGeneral_ph->{'rba_IoMcuAdc_BGcallbackfun'} if ( $hwunit_s eq "ADC_B" );

          # For run time optimisation, Function has to be defined only if Callback is present in the group
          if ( (defined ($group_ref_ph->{$groupId_s}{'AdcCallBack'}) ) || ( defined $backgroundcallback_s) )
          {
            if ( $hwunit_s eq "ADC_B" )
            {
              my $backgroundcallback_s = $ecucGeneral_ph->{'rba_IoMcuAdc_BGcallbackfun'};
              if ( defined $backgroundcallback_s )
              {
                $codeDefinitionCB_s .= "    ".$backgroundcallback_s."();\n";
              }
            }

            if ( defined ($group_ref_ph->{$groupId_s}{'AdcCallBack'}) )
            {
              my $groupCallback_pa = $group_ref_ph->{$groupId_s}{'AdcCallBack'};
              foreach my $callback_s (@$groupCallback_pa)
              {
                $codeDefinitionCB_s .= "    ".$callback_s."();\n";
              }
            }
          }

          # If Callback is not configured, create dummy callback function
          else
          {
            $codeDefinitionCB_s .= " // $groupId_s : No Callback Configured for this group \n";
          }
          $codeDefinitionCB_s .= "}\n";
        }

        # If access mode is DMA transfer or Direct register mode, create dummy callback function
        else
        {
          $codeDefinitionCB_s .= "void rba_IoMcuCB_" .$groupId_s.
               GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s ) ."(void)\n{\n";
          $codeDefinitionCB_s .= " // $groupId_s : DMA Transfer or Direct Register mode Enabled for this Group \n";
          $codeDefinitionCB_s .= "}\n";
        }
      }
    }
    $codeDefinitionCB_s .= "\n";
  }

  # Move the contents of RBA_IOMCUADC_CFG_DEFINITION_CALLBACK section to the template
  $contentsGenFile_s =~ s/<\/RBA_IOMCUADC_CFG_DEFINITION_CALLBACK\/>/$codeDefinitionCB_s/;

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#---------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates the report text
#
# Parameters:
# $_[0]: Destination directory for the generated file [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
#
# Return Values:
# None
#---------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{
  # Store supplied information
  my $dirDestination_s               = $_[0];
  my $ecucSignalinfo_ph              = $_[1];
  my $nameAction_s                   = (caller(1))[3] . "->" . (caller(0))[3];

  my $nameGenFile_s                  = 'rba_IoMcuAdc_Report.txt';
  my $contentsGenFile_s              = '';
  $contentsGenFile_s .=
    "####################################################################################################\n" .
    "#\n" .
    "#    __   __   ___  __\n" .
    "#   /_ / /  / /__  /    /__/\n" .
    "#  /__/ /__/ __ / /__  /  /\n" .
    "#\n" .
    "#\n" .
    "####################################################################################################\n";

  my @headline_a = ('Signalname','ConnectedTo', 'Triggertype', 'GroupId', 'RamBufferIndex');
  my @headlength_a;
  my $headsum_s = 0;
  foreach my $headword_s (@headline_a)
  {
    push @headlength_a,(length($headword_s));
  }

  foreach my $nameDataset_s (sort ( keys %{$ecucSignalinfo_ph} ) )
  {
    foreach my $signalname_s ( sort( keys %{ $ecucSignalinfo_ph->{$nameDataset_s}{'SignalNames'} } ) )
    {
      my $connectedTo_s =
          $ecucSignalinfo_ph->{$nameDataset_s}{'SignalNames'}{$signalname_s}{'Adc_ChannelConnect_ref'}{'content'};
      my $triggertype_s =
          $ecucSignalinfo_ph->{$nameDataset_s}{'SignalNames'}{$signalname_s}{'AdcTriggerType'}{'content'};
      my $groupId_s    = $ecucSignalinfo_ph->{$nameDataset_s}{'SignalNames'}{$signalname_s}{'AdcGroupId'}{'content'};
      my $rambuffer_s  = $ecucSignalinfo_ph->{$nameDataset_s}{'SignalNames'}{$signalname_s}{'AdcRamIndex'}{'content'};
      my $Accessmode_s = $ecucSignalinfo_ph->{$nameDataset_s}{'SignalNames'}{$signalname_s}{'Adc_AccessMode'};
      if ( $Accessmode_s ne "ADC_RB_ACCESS_MODE_NORMAL" )
      {
        $rambuffer_s =" Not Used";
      }
      my @arrayinfo_a = ($signalname_s, $connectedTo_s, $triggertype_s, $groupId_s, $rambuffer_s);
      for(my $i_s = 0; $i_s < scalar(@headlength_a); $i_s++)
      {
        $headlength_a[$i_s] = $headlength_a[$i_s]< length($arrayinfo_a[$i_s])?
            length($arrayinfo_a[$i_s]):$headlength_a[$i_s];
      }
    }
  }
  foreach my $count_s (@headlength_a)
  {
    $headsum_s+= $count_s;
  }
  $headsum_s = $headsum_s + (scalar(@headlength_a)*3) + 1;
  foreach my $nameDataset_s (sort ( keys %{$ecucSignalinfo_ph} ) )
  {
    $contentsGenFile_s .= "-" x $headsum_s;
    $contentsGenFile_s .= "\n Signal info that is configured in Dataset ".$nameDataset_s."\n";
    my $hypen_s = "-";
    $contentsGenFile_s .= "-" x $headsum_s."\n";
    $contentsGenFile_s.= CentreAlign(\@headline_a, \@headlength_a);
    $contentsGenFile_s .= "-" x $headsum_s."\n";
    foreach my $signalname_s (sort (keys %{$ecucSignalinfo_ph->{$nameDataset_s}{'SignalNames'} } ) )
    {
      my $connectedTo_s =
          $ecucSignalinfo_ph->{$nameDataset_s}{'SignalNames'}{$signalname_s}{'Adc_ChannelConnect_ref'}{'content'};
      my $triggertype_s =
          $ecucSignalinfo_ph->{$nameDataset_s}{'SignalNames'}{$signalname_s}{'AdcTriggerType'}{'content'};
      my $groupId_s     = $ecucSignalinfo_ph->{$nameDataset_s}{'SignalNames'}{$signalname_s}{'AdcGroupId'}{'content'};
      my $rambuffer_s   = $ecucSignalinfo_ph->{$nameDataset_s}{'SignalNames'}{$signalname_s}{'AdcRamIndex'}{'content'};
      my $Accessmode_s  = $ecucSignalinfo_ph->{$nameDataset_s}{'SignalNames'}{$signalname_s}{'Adc_AccessMode'};
      if ( $Accessmode_s ne "ADC_RB_ACCESS_MODE_NORMAL" )
      {
        $rambuffer_s =" Not Used";
      }
      my @arrayinfo_a = ($signalname_s, $connectedTo_s, $triggertype_s, $groupId_s, $rambuffer_s);
      $contentsGenFile_s .= CentreAlign(\@arrayinfo_a,\@headlength_a);
    }
    $contentsGenFile_s .= "-" x $headsum_s."\n";
    $contentsGenFile_s .= "\n";
  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#*********************************************************************************************************************
# Helper methods
#*********************************************************************************************************************
#---------------------------------------------------------------------------------------------------------------------
# WhoAmI: Returns the module name in CamelText
#---------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
  return 'rba_IoMcuAdc';
}

#---------------------------------------------------------------------------------------------------------------------
# GetBoolean: Converts a boolean parameter value (as stored in the arxml file) into the corresponding numeric value
#
# Parameters:
# $_[0]: Boolean parameter value as stored in arxml file [IN]
# $_[1]: Error message if conversion failed [IN]
#
# Return Value:
# 0 or 1
#---------------------------------------------------------------------------------------------------------------------

sub GetBoolean
{
  # Store supplied information
  my $ecucBooleanValue_s = $_[0];
  my $strErrorMessage_s  = $_[1];

  # Validate supplied parameter value and convert into numeric value
  my $result_s = 0;
  if ( ($ecucBooleanValue_s eq 'true') || ($ecucBooleanValue_s eq '1') )
  {
     $result_s = 1;
  }
  elsif ( ($ecucBooleanValue_s eq 'false') || ($ecucBooleanValue_s eq '0') )
  {
     $result_s = 0;
  }
  else
  {
    conf_process::Exit($strErrorMessage_s);
  }
  return $result_s;
}

#---------------------------------------------------------------------------------------------------------------------
# Subroutine to generate a #define
#
# Parameters:
# $_[0]: Name of the define to be generated
# $_[1]: Value which should be assigned to the define
#---------------------------------------------------------------------------------------------------------------------
sub CreateDefine
{
  my $name_s  = shift();
  my $value_s = shift();

  # Return result
  return sprintf( "#define %-60s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to create a line with an aligned comment at the end
#
# Parameters:
# $_[0]: Number of indentation (4 Spaces per indentation)
# $_[1]: String to be added
# $_[2]: Comment at the end
#
# Return value:
# Definite text as a scalar
#----------------------------------------------------------------------------------------------------------------------
sub CreateLine
{
  # Store supplied information
  my $indent  = shift();
  my $string_s = shift();
  my $comment_s = shift();

  my $entry_s = "";
  for ( my $cnt=0; $cnt < $indent; $cnt++ )
  {
    $entry_s .= "    ";
  }

  return sprintf( "%-50s// %s\n", $entry_s.$string_s, $comment_s);
}

#---------------------------------------------------------------------------------------------------------------------
# Subroutine to fillup the Totals that require in GroupInfo hash
#
# Parameters:
# $_[0]: Pointer to groupinfo hash to update it to be match
# $_[1]: Post build configuration info
# $_[2]: Group Id which is currently processing
# $_[3]: Trigger type of the group
#
# Return Value:
# None
#---------------------------------------------------------------------------------------------------------------------
sub GroupInfoTotals
{
  # Store supplied information
  my $group_info_ph  = $_[0];
  my $postBuilCfg_s  = $_[1];
  my $groupId_s      = $_[2];
  my $triggertype_s  = $_[3];
  my $nameAction_s   = (caller(1))[3] . "->" . (caller(0))[3];

  $group_info_ph->{$postBuilCfg_s}{'Totals'}{$triggertype_s}{'GroupIndexes'}{'content'} =
      'rba_IoMcuAdc_'.$triggertype_s.GetPostBuildConfigSetID( $nameAction_s, $postBuilCfg_s );
  my $ref_pa = $group_info_ph->{$postBuilCfg_s}{'Totals'}{$triggertype_s}{'GroupIds'};
  my $match_s = 0;
  foreach my $arrayele_s(@$ref_pa)
  {
    $match_s = 1 if ( $arrayele_s eq $groupId_s );
  }
  $group_info_ph->{$postBuilCfg_s}{'Totals'}{$triggertype_s}{'GroupIds'}[$#$ref_pa+1] = $groupId_s if ( $match_s == 0 );
}

#---------------------------------------------------------------------------------------------------------------------
# Subroutine CentreAlign to align the vertical arrows in report file based on the total length of each parameter
#
# Parameters:
# @_ : gives the arguments passed to the Sub routine
#
# Return value:
# Defenite string with centre alignment
#---------------------------------------------------------------------------------------------------------------------
sub CentreAlign
{
  my ($arraycol_pa, $headlength_pa) = @_;

  my $space_s = " ";
  my (@arrayali_a, @arrali_a);
  my $format_s = "| " ;

  for (my $i_s = 0; $i_s < scalar(@$arraycol_pa); $i_s++)
  {
    $arrayali_a[$i_s] = $$headlength_pa[$i_s] >length($$arraycol_pa[$i_s])?
        int(($$headlength_pa[$i_s]+length($$arraycol_pa[$i_s]))/2):$$headlength_pa[$i_s];
    $arrali_a[$i_s]   = $$headlength_pa[$i_s]-$arrayali_a[$i_s];
    $arrali_a[$i_s]   = $space_s x $arrali_a[$i_s];
    $format_s .= "%".$arrayali_a[$i_s]."s ".$arrali_a[$i_s]."| ";
  }
  $format_s .= "\n";

  sprintf $format_s, @$arraycol_pa;
}

#---------------------------------------------------------------------------------------------------------------------
# ValidateTestMode: Checks whether the Test Mode is Supported or not Supported for the configured Signal
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the Signal configuration hash [IN]
#
# Return value:
# None
#---------------------------------------------------------------------------------------------------------------------
sub ValidateTestMode()
{
  # Store supplied information
  my $nameAction_s        = $_[0];
  my $ecucConfig_ph       = $_[1];

  my $MachineFam_s = GetMachineType();

  # Check if configuration is available
  if ( defined $ecucConfig_ph )
  {
    # Loop over all PostBuild configurations
    foreach my $postBuilCfg_s ( sort( keys( %{ $ecucConfig_ph->{'DataSetsSignals'} } ) ) )
    {
      # Extract the hash containing the signals for this postbuild configuration
      my $signals_h = $ecucConfig_ph->{'DataSetsSignals'}{$postBuilCfg_s};

      # Loop over all signals
      foreach my $signalName_s ( sort( keys(%{$signals_h}) ) )
      {
        # Extract the hash containing one signal
        my $signal_h      = $signals_h->{$signalName_s};
        my $ConnectedTo_s = $signal_h->{'SignalConnector'};
        my $TestMode_s    = $signal_h->{'TestModeApi'};

        if ( $TestMode_s == 1 )
        {
          # Decode Signal-Connected to Information
          my %connectorItems_h = DecodeSignalConnector($postBuilCfg_s, $signalName_s, $ConnectedTo_s);

          my $hwUnitId_s  = $connectorItems_h{'UnitNumber'};
          my $channelId_s = $connectorItems_h{'ChannelNumber'};

          if ( $MachineFam_s eq 'MCU_RB_JDP_UC1' )
          {
            if ( ($hwUnitId_s == 0 && $channelId_s == 7)
                  || ($hwUnitId_s == 1 && $channelId_s == 3)
                  || ($hwUnitId_s == 4 && $channelId_s == 3) )
            {
              conf_process::Log("\nTestMode is enabled for \"$signalName_s\" in dataset \"$postBuilCfg_s\".");
            }
            else
            {
              conf_process::Exit("ERROR ($nameAction_s): TestMode for the signal \"$signalName_s\" is not supported with "
                    ."\n the connection \"$ConnectedTo_s\" in the dataset \"$postBuilCfg_s\"!");
            }
          }

          elsif ( $MachineFam_s eq 'MCU_RB_IFX_UC1' )
          {
            if ( ($hwUnitId_s == 0 && $channelId_s == 7)
                  || ($hwUnitId_s == 1 && $channelId_s == 3)
                  || ($hwUnitId_s == 2 && $channelId_s == 3)
                  || ($hwUnitId_s == 3 && $channelId_s == 3)
                  || ($hwUnitId_s == 4 && $channelId_s == 3)
                  || ($hwUnitId_s == 5 && $channelId_s == 3) )
            {
              conf_process::Log("\nTestMode is enabled for \"$signalName_s\" in dataset \"$postBuilCfg_s\".");
            }
            else
            {
              conf_process::Exit("ERROR ($nameAction_s): TestMode for the signal \"$signalName_s\" is not supported with "
                    ."\n the connection \"$ConnectedTo_s\" in the dataset \"$postBuilCfg_s\"!");
            }
          }
        }
      }
    }
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GetUniqueAdcChannels: Retrieves the unique channels from the rba_IoMcuAdc configuration
#
# Parameters:
# $_[0]: Reference to the (complete) rba_IoMcuAdc configuration hash [IN]
#
#
# Returns:
# - Array containing all rba_IoMcuAdc channels
#----------------------------------------------------------------------------------------------------------------------
sub GetUniqueAdcChannels
{
    # Store supplied information and declare result array
    my $ecuc_ph      = $_[0];
    my @result_a;
    my %seen = ();

    # Get post-build container from ECUC values
    my $ecucConfig_ph = $ecuc_ph->{'rba_IoMcuAdc_ConfigSet'};

    # Loop over all available PostBuild configurations
    foreach my $ecucPostBuildConfig_ph (@{$ecucConfig_ph})
    {
        # Loop over all available rba_IoMcuAdc configurations
        foreach my $ecucMcuAdc_ph (@{$ecucPostBuildConfig_ph->{'rba_IoMcuAdc_SignalAdc'}})
        {
            my $ecuc_ShortName_s = $ecucMcuAdc_ph->{'rba_IoMcuAdc_SignalAdc__KEY'}{'content'};

            # Add the signal unique signals to the result array using the "seen" hash
            push(@result_a, $ecuc_ShortName_s)unless $seen{$ecuc_ShortName_s}++;
        };
    };

    return (@result_a);
}

#---------------------------------------------------------------------------------------------------------------------
# ValidateAdcSignals: Validate the ADC connected signals against Hardware Compatibility
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the Signal configuration hash [IN]
#
# Return value:
# None
#---------------------------------------------------------------------------------------------------------------------
sub ValidateAdcSignals()
{
	# Store supplied information
    my $nameAction_s        = $_[0];
    my $ecucConfig_ph       = $_[1];

    my $HWunit_Signalname_Adc_ph;

    # Check if configuration is available
    if ( defined $ecucConfig_ph )
    {
        # Loop over all PostBuild configurations
        foreach my $postBuildCfg_s ( sort( keys( %{ $ecucConfig_ph->{'DataSetsSignals'} } ) ) )
        {

            # Extract the hash containing the signals for this postbuild configuration
            my $signals_h = $ecucConfig_ph->{'DataSetsSignals'}{$postBuildCfg_s};

            my $index_DmaTotal_s = -1;

            # Loop over all signals
            foreach my $signalName_s ( sort( keys(%{$signals_h}) ) )
            {
                # Extract the hash containing one signal
                my $signal_h = $signals_h->{$signalName_s};

                # Checking whether signals are properly connected to limited hardware index and channels it can hold
                my $signalconnected_to  = $signal_h->{'SignalConnector'};

                # Decode Signal-Connected to Information
                my %connectorItems_h = DecodeSignalConnector($postBuildCfg_s, $signalName_s, $signalconnected_to);

                my $hwUnitType_s = $connectorItems_h{'UnitType'};
                my $hwUnitId_s   = $connectorItems_h{'UnitNumber'};
                if ( ($hwUnitType_s eq 'ADC') || ($hwUnitType_s eq 'ADC10') )
                {
                    my $index_s = $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{ $hwUnitType_s."_".$hwUnitId_s }{'SignalNames'};
                    my $match_s = 0;
                    foreach my $element_s (@$index_s)
                    {
                        $match_s = 1 if ( $element_s eq $signalName_s );
                    }
                    if ( $signal_h->{'TriggerSource'} ne 'Background' )
                    {
                        $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{ $hwUnitType_s."_".$hwUnitId_s }{'SignalNames'}[ $#$index_s + 1 ] =
                            $signalName_s if ( $match_s == 0 );
                    }
                    else
                    {
                        $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{ $hwUnitType_s."_"."B" }{'SignalNames'}[ $#$index_s + 1 ] =
                            $signalName_s if ( $match_s == 0 );
                    }

                    # Check that all channels that connected to each ADC device should be of same Hardware TriggerSource.
                    if ( (!defined( $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{ $hwUnitType_s."_".$hwUnitId_s }{'HWTriggerSource'} )
                        || ( $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{ $hwUnitType_s."_".$hwUnitId_s }{'HWTriggerSource'} eq
                        $signal_h->{'TriggerSource'} ) ) && ( $signal_h->{'TriggerSource'} ne 'Software' ) )
                    {
                        if ( $signal_h->{'TriggerSource'} ne 'Background' )
                        {
                            $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{ $hwUnitType_s ."_".$hwUnitId_s }{'HWTriggerSource'} =
                                $signal_h->{'TriggerSource'};
                        }
                    }

                    # Check that all channels that connected to each ADC device should be of same Software TriggerSource.
                    elsif ( (!defined( $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{ $hwUnitType_s."_".$hwUnitId_s }{'SWTriggerSource'} )
                            || ( $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{ $hwUnitType_s."_".$hwUnitId_s }{'SWTriggerSource'} eq
                            $signal_h->{'TriggerSource'} ) ) && ( $signal_h->{'TriggerSource'} eq 'Software' ) )
                    {
                        $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{ $hwUnitType_s . "_" . $hwUnitId_s }{'SWTriggerSource'} =
                            $signal_h->{'TriggerSource'};

                        if ( !defined( $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{ $hwUnitType_s."_".$hwUnitId_s }{'SoftwareShortName'} )
                            || ( $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{ $hwUnitType_s."_".$hwUnitId_s }{'SoftwareShortName'} eq
                            $signal_h->{'SoftwareShortName'} ) )
                        {
                            $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{ $hwUnitType_s."_".$hwUnitId_s }{'SoftwareShortName'} =
                                $signal_h->{'SoftwareShortName'};
                        }
                        else
                        {
                            conf_process::Exit(
                            "ERROR ($nameAction_s): All the analog channels connected to hardware unit ".$hwUnitType_s."_".$hwUnitId_s
                            . " \n in dataset \"$postBuildCfg_s\" are not having same Software Trigger Source."
                            . " \n Software Short name of the signal \"$signalName_s\" needs to be modified. " );
                        }
                    }

                    elsif ( $signal_h->{'TriggerSource'} ne 'Background' )
                    {
                        conf_process::Exit(
                        "ERROR ($nameAction_s): All the analog channels connected to hardware unit ".$hwUnitType_s."_".$hwUnitId_s
                            . " \n in dataset \"$postBuildCfg_s\" are not having same Hardware Trigger Source."
                            . " \n Trigger type of the signal \"$signalName_s\" needs to be modified. ");
                    }

                    # Check that all hardware units that connected to each ADC device should have one
                    # DmaSignalRequest 'ADC_RB_ACCESS_MODE_DMA'
                    if ( defined $signal_h->{'Accessmode'} )
                    {
                        if ( $signal_h->{'Accessmode'} eq 'ADC_RB_ACCESS_MODE_DMA' )
                        {
                            if(!defined ($HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{$hwUnitType_s."_".$hwUnitId_s."_DMA"}{'DmaSignalRequest'})
                                || ($HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{$hwUnitType_s."_".$hwUnitId_s."_DMA"}{'DmaSignalRequest'}
                                eq $signal_h->{'Accessmode'}) )
                            {
                                $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{$hwUnitType_s."_".$hwUnitId_s."_DMA"}{'DmaSignalRequest'} =
                                    $signal_h->{'Accessmode'};

                                $index_DmaTotal_s = $index_DmaTotal_s + 1;
                                my $temp_s = 0;
                                my $index_DmaLoc_s = 0;

                                for ( $temp_s = 0; $temp_s < $index_DmaTotal_s; $temp_s++ )
                                {
                                    if(!defined ($HWunit_Signalname_Adc_ph->
                                        {$postBuildCfg_s}{$hwUnitType_s."_".$hwUnitId_s."_DMA"}{'SignalNames'}[$temp_s]) )
                                    {
                                        $index_DmaLoc_s = $index_DmaLoc_s + 1;
                                    }
                                }

                                if($index_DmaLoc_s == 0)
                                {
                                    $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{$hwUnitType_s."_".$hwUnitId_s."_DMA"}{'SignalNames'}[$index_DmaTotal_s] =
                                    $signalName_s;
                                }
                                else
                                {
                                    $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{$hwUnitType_s."_".$hwUnitId_s."_DMA"}{'SignalNames'}[$index_DmaTotal_s -
                                    $index_DmaLoc_s] = $signalName_s;
                                }

                                my $noofSignal_s = 0;
                                $noofSignal_s =
                                    @{$HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{$hwUnitType_s."_".$hwUnitId_s."_DMA"}{'SignalNames'}}
                                    if(ref $HWunit_Signalname_Adc_ph->{$postBuildCfg_s}{$hwUnitType_s."_".$hwUnitId_s."_DMA"}{'SignalNames'} eq "ARRAY");
                                if ( $noofSignal_s > 1 )
                                {
                                    conf_process::Exit("ERROR ($nameAction_s): In one Hardware Unit one DMA transfer "
                                    . "mode is allowed.\n ".$hwUnitType_s."_".$hwUnitId_s." in dataset \"$postBuildCfg_s\" is having "
                                    . "more than one DMA transfer mode");
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

#---------------------------------------------------------------------------------------------------------------------
# GetMachineType: Subroutine to read the machine type from the MCU
#
# Returns the Machine type information
#---------------------------------------------------------------------------------------------------------------------
sub GetMachineType
{
  my $MachineFam_s;
  my $ecucMcu_ph = conf_process::Pop("Mcu");

  if ( defined($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content}) )
  {
    $MachineFam_s = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineFam}{content};
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of Adc: CPU info (machine type) not found.");
  }

  # This is a special handling for ST devices which already have machine type JDP.
  # For internal processing purpose own machine family makes sense.
  if ($MachineFam_s =~ /^MCU_RB_JDP_UC1$/)
  {
    my $MachineSubType_s = GetMachineSubType();
    if ($MachineSubType_s =~ /^MCU_RB_ST_UC1.*/)
    {
      $MachineFam_s = 'MCU_RB_ST_UC1';
    }
  }

  # Return result
  return ($MachineFam_s);
}

#---------------------------------------------------------------------------------------------------------------------
# GetMachineSubType: Subroutine to read the machine type from the MCU
#
# # Returns the Machine sub type information
#---------------------------------------------------------------------------------------------------------------------
sub GetMachineSubType
{
  my $MachineSubType_ph;
  my $MachineSubType_s;
  my $ecucMcu_ph = conf_process::Pop("Mcu");

  if ( (exists($ecucMcu_ph->{McuRbCpuInformation}))
    && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}))
    && (exists($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content}))
    && (defined($ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content})) )
  {
    $MachineSubType_s = $ecucMcu_ph->{McuRbCpuInformation}{McuRbMachineSubType}{content};
  }
  else
  {
    conf_process::Exit("ERROR in configuration script of Adc: CPU info (machine sub type) not found.");
  }

  # Return result
  return ($MachineSubType_s);
}

#---------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#---------------------------------------------------------------------------------------------------------------------
{
  1;
}

#<RBHead>
#***********************************************************************************************************************
# $History$
#***********************************************************************************************************************
#</RBHead>
