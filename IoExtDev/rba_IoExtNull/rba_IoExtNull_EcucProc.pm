#! /usr/bin/perl -w
#
####################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
####################################################################################################
#

package rba_IoExtNull_EcucProc;
use strict;
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# Generate: Called by the configuration framework to allow ECUC processors to generate output files
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Generate
{
  # Store supplied information
  my $path_csources_s = $_[1][0];
  my $path_headers_s  = $_[1][1];
  my $path_scripts_s  = $_[2];

  # Create initial log entry
  my $nameAction_s = 'rba_IoExtNull_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoExtNull');
  my $config_ph;

  # Check if there are configuration values available
  if ( defined $ecuc_ph )
  {
    # Get the ECUC values for this module
      $config_ph->{'General'} = GetGeneral( $nameAction_s, $ecuc_ph );
    ( $config_ph->{'ConfigSet'},
      $config_ph->{'SignalIDs'} ) = GetConfigSet( $nameAction_s, $ecuc_ph );
  }

  # Invoke the actual generator methods
  GenerateCfgH( $nameAction_s, $path_scripts_s, $path_headers_s, $config_ph );

  conf_process::Log("File generation finished.");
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
  my $nameAction_s    = $_[0];
  my $ecuc_ph         = $_[1];
  my $returnError_s   = "";
  my %result_h;

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoExtNull_General'};

  if ( !defined($ecucGeneral_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
  }

  # Validate and store the ADC API switch
  my $ecucAdcApi_ph = $ecucGeneral_ph->{'rba_IoExtNull_AdcApi'};
  if ( !defined($ecucAdcApi_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No ADC API setting found!\n";
  }
  else
  {
    $result_h{'rba_IoExtNull_AdcApi'} = conf_process::GetBoolean( $ecucAdcApi_ph->{'content'} );
  }

  # Validate and store the ADC API version compatibility switch ( TRUE = New API, FALSE = Old API )
  my $ecucAdcApiVersion_ph = $ecucGeneral_ph->{'rba_IoExtNull_AdcApiCompatibilityNew'};
  if ( !defined($ecucAdcApiVersion_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No ADC API version setting found!\n";
  }
  else
  {
    $result_h{'rba_IoExtNull_AdcApiVersion'} = conf_process::GetBoolean( $ecucAdcApiVersion_ph->{'content'} );
  }

  # Validate and store the DIO API switch
  my $ecucDioApi_ph = $ecucGeneral_ph->{'rba_IoExtNull_DioApi'};
  if ( !defined($ecucDioApi_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No DIO API setting found!\n";
  }
  else
  {
    $result_h{'rba_IoExtNull_DioApi'} = conf_process::GetBoolean( $ecucDioApi_ph->{'content'} );
  }

  # Validate and store the HBR API switch
  my $ecucHbrApi_ph = $ecucGeneral_ph->{'rba_IoExtNull_HbrApi'};
  if ( !defined($ecucHbrApi_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No HBR API setting found!\n";
  }
  else
  {
    $result_h{'rba_IoExtNull_HbrApi'} = conf_process::GetBoolean( $ecucHbrApi_ph->{'content'} );
  }

  # Validate and store the HLFBR API switch
  my $ecucHlfBrApi_ph = $ecucGeneral_ph->{'rba_IoExtNull_HlfBrApi'};
  if ( !defined($ecucHlfBrApi_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No HLFBR API setting found!\n";
  }
  else
  {
    $result_h{'rba_IoExtNull_HlfBrApi'} = conf_process::GetBoolean( $ecucHlfBrApi_ph->{'content'} );
  }

  # Validate and store the ICU API switch
  my $ecucIcuApi_ph = $ecucGeneral_ph->{'rba_IoExtNull_IcuApi'};
  if ( !defined($ecucIcuApi_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No ICU API setting found!\n";
  }
  else
  {
    $result_h{'rba_IoExtNull_IcuApi'} = conf_process::GetBoolean( $ecucIcuApi_ph->{'content'} );
  }

  # Validate and store the OBS API switch
  my $ecucObsApi_ph = $ecucGeneral_ph->{'rba_IoExtNull_ObsApi'};
  if ( !defined($ecucObsApi_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No OBS API setting found!\n";
  }
  else
  {
    $result_h{'rba_IoExtNull_ObsApi'} = conf_process::GetBoolean( $ecucObsApi_ph->{'content'} );
  }

  # Validate and store the PWM API switch
  my $ecucPwmApi_ph = $ecucGeneral_ph->{'rba_IoExtNull_PwmApi'};
  if ( !defined($ecucPwmApi_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No PWM API setting found!\n";
  }
  else
  {
    $result_h{'rba_IoExtNull_PwmApi'} = conf_process::GetBoolean( $ecucPwmApi_ph->{'content'} );
  }

  # Validate and store the RTC API switch
  my $ecucRtcApi_ph = $ecucGeneral_ph->{'rba_IoExtNull_RtcApi'};
  if ( !defined($ecucRtcApi_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No RTC API setting found!\n";
  }
  else
  {
    $result_h{'rba_IoExtNull_RtcApi'} = conf_process::GetBoolean( $ecucRtcApi_ph->{'content'} );
  }

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoExtNull_VersionInfoApi'};
  if ( !defined($ecucVersionInfoApi_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No version info API setting found!\n";
  }
  else
  {
    $result_h{'rba_IoExtNull_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'} );
  }

  # Diagnosis parameters ----------------------------------------------------------------------------------------------

  # Validate and store the IoDiagHbr API switch
  my $ecucIoDiagHbrApi_ph = $ecucGeneral_ph->{'rba_IoExtNull_IoDiagHbrApi'};
  if ( !defined($ecucIoDiagHbrApi_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No IoDiagHbr API setting found!";
  }
  else
  {
    $result_h{'rba_IoExtNull_IoDiagHbrApi'} = conf_process::GetBoolean( $ecucIoDiagHbrApi_ph->{'content'} );
  }

  # Check if HBR API is enabled
  if ( $result_h{'rba_IoExtNull_IoDiagHbrApi'} != 0 )
  {
    if ( $result_h{'rba_IoExtNull_HbrApi'} == 0 )
    {
      $returnError_s .= "ERROR ($nameAction_s): IoDiagHbr API is enabled but Hbr API is disabled!\n";
    }
  }

  # Validate and store the IoDiagHlfBr API switch
  my $ecucIoDiagHlfBrApi_ph = $ecucGeneral_ph->{'rba_IoExtNull_IoDiagHlfBrApi'};
  if ( !defined($ecucIoDiagHlfBrApi_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No IoDiagHlfBr API setting found!";
  }
  else
  {
    $result_h{'rba_IoExtNull_IoDiagHlfBrApi'} = conf_process::GetBoolean( $ecucIoDiagHlfBrApi_ph->{'content'} );
  }

  # Check if HLFBR API is enabled
  if ( $result_h{'rba_IoExtNull_IoDiagHlfBrApi'} != 0 )
  {
    if ( $result_h{'rba_IoExtNull_HlfBrApi'} == 0 )
    {
      $returnError_s .= "ERROR ($nameAction_s): IoDiagHlfBr API is enabled but HlfBr API is disabled!\n";
    }
  }

  # Validate and store the IoDiagPs API switch
  my $ecucIoDiagPsApi_ph = $ecucGeneral_ph->{'rba_IoExtNull_IoDiagPsApi'};
  if ( !defined($ecucIoDiagPsApi_ph) )
  {
    $returnError_s .= "ERROR ($nameAction_s): No IoDiagPs API setting found!\n";
  }
  else
  {
    $result_h{'rba_IoExtNull_IoDiagPsApi'} = conf_process::GetBoolean( $ecucIoDiagPsApi_ph->{'content'} );
  }

  # Check if DIO API or IoDiagPs API is enabled
  if ( $result_h{'rba_IoExtNull_IoDiagPsApi'} != 0 )
  {
    if ( ( $result_h{'rba_IoExtNull_PwmApi'} == 0 ) && ( $result_h{'rba_IoExtNull_DioApi'} == 0 ) )
    {
      $returnError_s .= "ERROR ($nameAction_s): IoDiagPs API is enabled but DIO API and PWM API is disabled!\n";
    }
  }

  # If $returnError_s is not empty this means one or more errors occured. In this case we exit here and return the
  # collected error logs
  if ($returnError_s ne "")
  {
    conf_process::Exit("$returnError_s");
  }

  return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetConfigSet: Checks the validity of the configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#
# Returns:
# - Hash containing all configured signals
# - Hash containing the signal IDs for the various signal classes (Dio, Pwm, ...)
#----------------------------------------------------------------------------------------------------------------------
sub GetConfigSet
{
  # Store supplied information and declare result hash
  my $nameAction_s      = $_[0];
  my $ecuc_ph           = $_[1];
  my %configResult_h;
  my %signalIdResult_h;
  my %adcSignalIds_h;
  my %dioSignalIds_h;
  my %hbrSignalIds_h;
  my %hlfbrSignalIds_h;
  my %icuSignalIds_h;
  my %obsSignalIds_h;
  my %pwmSignalIds_h;
  my %rtcSignalIds_h;

  # Get PostBuild configuration from ECUC values
  my $ecucConfig_pa = $ecuc_ph->{'rba_IoExtNull_ConfigSet'};

  if ( !defined $ecucConfig_pa )
  {
    conf_process::Exit("ERROR ($nameAction_s): No ConfigSet section found in ECU configuration parameters!");
  }

  # Loop over all available PostBuild configurations
  foreach my $ecucPostBuildConfig_ph (sort { $a->{'rba_IoExtNull_ConfigSet__KEY'}{'content'}
                                             cmp
                                             $b->{'rba_IoExtNull_ConfigSet__KEY'}{'content'} } ( @{$ecucConfig_pa} ) )
  {
    my $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_ph->{'rba_IoExtNull_ConfigSet__KEY'}{'content'};

    my %adcSignals_h;
    # Check if this PostBuild configuration contains any ADC signals
    if ( defined( $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalAdc'} ) )
    {
      # Loop over all available ADC signal configurations
      foreach my $ecucAdcSignal_ph ( @{ $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalAdc'} } )
      {
        # Extract the mandatory parameters from the signal configuration
        my $ecucSignal_ShortName_s = $ecucAdcSignal_ph->{'rba_IoExtNull_SignalAdc__KEY'}{'content'};
        my $ecucSignal_Connector_s = $ecucAdcSignal_ph->{'rba_IoExtNull_Connector'}{'content'};

        # Add mandatory parameters to the signal hash
        $adcSignals_h{$ecucSignal_ShortName_s} = { 'rba_IoExtNull_Connector' => $ecucSignal_Connector_s, };

        # Check if a Customer-specific name is configured for this signal
        my $ecucSignal_CustSpecName_s = $ecucAdcSignal_ph->{'rba_IoExtNull_CustSpecName'}{'content'};
        if ( defined $ecucSignal_CustSpecName_s )
        {
          $adcSignals_h{$ecucSignal_ShortName_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
        }
      }



      # Calculate the ADC signal's ID
      foreach my $adcSignal_s ( sort( keys(%adcSignals_h) ) )
      {
        # Note: If an ADC signal exists in multiple PostBuild configurations it shall always have the same ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if ( !exists( $adcSignalIds_h{$adcSignal_s} ) )
        {
          # Add the ADC signal to the hash of ADC signal IDs and assign the highest possible signal ID to it.
          $adcSignalIds_h{$adcSignal_s}{'rba_IoExtNull_SignalID'} = keys(%adcSignalIds_h);

          # If existing, add also Customer-specific name to SignalID hash
          my $ecucSignal_CustSpecName_s = $adcSignals_h{$adcSignal_s}{'rba_IoExtNull_CustSpecName'};
          if ( defined $ecucSignal_CustSpecName_s )
          {
            $adcSignalIds_h{$adcSignal_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
          }
        }
      }
    }

    my %dioSignals_h;
    # Check if this PostBuild configuration contains any DIO signals
    if ( defined( $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalDio'} ) )
    {
      # Loop over all available DIO signal configurations
      foreach my $ecucDioSignal_ph ( @{ $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalDio'} } )
      {
        # Extract the mandatory parameters from the signal configuration
        my $ecucSignal_ShortName_s = $ecucDioSignal_ph->{'rba_IoExtNull_SignalDio__KEY'}{'content'};
        my $ecucSignal_Connector_s = $ecucDioSignal_ph->{'rba_IoExtNull_Connector'}->[0]->{'content'};

        # Add mandatory parameters to the signal hash
        $dioSignals_h{$ecucSignal_ShortName_s} = { 'rba_IoExtNull_Connector' => $ecucSignal_Connector_s, };

        # Check if a Customer-specific name is configured for this signal
        my $ecucSignal_CustSpecName_s = $ecucDioSignal_ph->{'rba_IoExtNull_CustSpecName'}{'content'};
        if ( defined $ecucSignal_CustSpecName_s )
        {
          $dioSignals_h{$ecucSignal_ShortName_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
        }
      }


      # Calculate the DIO signal's ID
      foreach my $dioSignal_s ( sort( keys(%dioSignals_h) ) )
      {
        # Note: If a DIO signal exists in multiple PostBuild configurations it shall always have the same ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if ( !exists( $dioSignalIds_h{$dioSignal_s} ) )
        {
          # Add the DIO signal to the hash of Dio signal IDs and assign the highest possible signal ID to it.
          $dioSignalIds_h{$dioSignal_s}{'rba_IoExtNull_SignalID'} = keys(%dioSignalIds_h);

          # If existing, add also Customer-specific name to SignalID hash
          my $ecucSignal_CustSpecName_s = $dioSignals_h{$dioSignal_s}{'rba_IoExtNull_CustSpecName'};
          if ( defined $ecucSignal_CustSpecName_s )
          {
            $dioSignalIds_h{$dioSignal_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
          }
        }
      }
    }

    my %hbrSignals_h;
    # Check if this PostBuild configuration contains any HBR signals
    if ( defined( $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalHbr'} ) )
    {
      # Loop over all available HBR signal configurations
      foreach my $ecucHbrSignal_ph ( @{ $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalHbr'} } )
      {
        # Extract the mandatory parameters from the signal configuration
        my $ecucSignal_ShortName_s = $ecucHbrSignal_ph->{'rba_IoExtNull_SignalHbr__KEY'}{'content'};
        my $ecucSignal_Connector_s = $ecucHbrSignal_ph->{'rba_IoExtNull_Connector'}[0]->{'content'};

        # Add mandatory parameters to the signal hash
        $hbrSignals_h{$ecucSignal_ShortName_s} = { 'rba_IoExtNull_Connector' => $ecucSignal_Connector_s, };
      }

      # Calculate the HBR signal's ID
      foreach my $hbrSignal_s ( sort( keys(%hbrSignals_h) ) )
      {
        # Note: If a HBR signal exists in multiple PostBuild configurations it shall always have the same ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if ( !exists( $hbrSignalIds_h{$hbrSignal_s} ) )
        {
          # Add the HBR signal to the hash of HBR signal IDs and assign the highest possible signal ID to it.
          $hbrSignalIds_h{$hbrSignal_s} = keys(%hbrSignalIds_h);
        }
      }
    }

    my %hlfbrSignals_h;
    # Check if this PostBuild configuration contains any HLFBR signals
    if ( defined( $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalHlfBr'} ) )
    {
      # Loop over all available HLFBR signal configurations
      foreach my $ecucHlfBrSignal_ph ( @{ $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalHlfBr'} } )
      {
        # Extract the mandatory parameters from the signal configuration
        my $ecucSignal_ShortName_s = $ecucHlfBrSignal_ph->{'rba_IoExtNull_SignalHlfBr__KEY'}{'content'};
        my $ecucSignal_Connector_s = $ecucHlfBrSignal_ph->{'rba_IoExtNull_Connector'}{'content'};

        # Add mandatory parameters to the signal hash
        $hlfbrSignals_h{$ecucSignal_ShortName_s} = { 'rba_IoExtNull_Connector' => $ecucSignal_Connector_s, };

        # Check if a Customer-specific name is configured for this signal
        my $ecucSignal_CustSpecName_s = $ecucHlfBrSignal_ph->{'rba_IoExtNull_CustSpecName'}{'content'};
        if ( defined $ecucSignal_CustSpecName_s )
        {
          $hlfbrSignals_h{$ecucSignal_ShortName_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
        }
      }

      # Calculate the HLFBR signal's ID
      foreach my $hlfbrSignal_s ( sort( keys(%hlfbrSignals_h) ) )
      {
        # Note: If a HLFBR signal exists in multiple PostBuild configurations it shall always have the same ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if ( !exists( $hlfbrSignalIds_h{$hlfbrSignal_s} ) )
        {
          # Add the HLFBR signal to the hash of HLFBR signal IDs and assign the highest possible signal ID to it.
         $hlfbrSignalIds_h{$hlfbrSignal_s}{'rba_IoExtNull_SignalID'} = keys(%hlfbrSignalIds_h);

          # If existing, add also Customer-specific name to SignalID hash
          my $ecucSignal_CustSpecName_s = $hlfbrSignals_h{$hlfbrSignal_s}{'rba_IoExtNull_CustSpecName'};
          if ( defined $ecucSignal_CustSpecName_s )
          {
            $hlfbrSignalIds_h{$hlfbrSignal_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
          }
        }
      }
    }

    my %icuSignals_h;
    # Check if this PostBuild configuration contains any ICU signals
    if ( defined( $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalIcu'} ) )
    {
      # Loop over all available ICU signal configurations
      foreach my $ecucIcuSignal_ph ( @{ $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalIcu'} } )
      {
        # Extract the mandatory parameters from the signal configuration
        my $ecucSignal_ShortName_s = $ecucIcuSignal_ph->{'rba_IoExtNull_SignalIcu__KEY'}{'content'};
        my $ecucSignal_Connector_s = $ecucIcuSignal_ph->{'rba_IoExtNull_Connector'}->{'content'};

        # Add mandatory parameters to the signal hash
        $icuSignals_h{$ecucSignal_ShortName_s} = { 'rba_IoExtNull_Connector' => $ecucSignal_Connector_s, };

        # Check if a Customer-specific name is configured for this signal
        my $ecucSignal_CustSpecName_s = $ecucIcuSignal_ph->{'rba_IoExtNull_CustSpecName'}{'content'};
        if ( defined $ecucSignal_CustSpecName_s )
        {
          $icuSignals_h{$ecucSignal_ShortName_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
        }
      }

      # Calculate the ICU signal's ID
      foreach my $icuSignal_s ( sort( keys(%icuSignals_h) ) )
      {
        # Note: If an ICU signal exists in multiple PostBuild configurations it shall always have the same ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if ( !exists( $icuSignalIds_h{$icuSignal_s} ) )
        {
          # Add the ICU signal to the hash of ICU signal IDs and assign the highest possible signal ID to it.
          $icuSignalIds_h{$icuSignal_s}{'rba_IoExtNull_SignalID'} = keys(%icuSignalIds_h);

          # If existing, add also Customer-specific name to SignalID hash
          my $ecucSignal_CustSpecName_s = $icuSignals_h{$icuSignal_s}{'rba_IoExtNull_CustSpecName'};
          if ( defined $ecucSignal_CustSpecName_s )
          {
            $icuSignalIds_h{$icuSignal_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
          }
        }
      }

    }

    my %obsSignals_h;
    # Check if this PostBuild configuration contains any OBS signals
    if ( defined( $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalObs'} ) )
    {
      # Loop over all available OBS signal configurations
      foreach my $ecucObsSignal_ph ( @{ $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalObs'} } )
      {
        # Extract the mandatory parameters from the signal configuration
        my $ecucSignal_ShortName_s = $ecucObsSignal_ph->{'rba_IoExtNull_SignalObs__KEY'}{'content'};
        my $ecucSignal_Connector_s = $ecucObsSignal_ph->{'rba_IoExtNull_Connector'}->{'content'};

        # Add mandatory parameters to the signal hash
        $obsSignals_h{$ecucSignal_ShortName_s} = { 'rba_IoExtNull_Connector' => $ecucSignal_Connector_s, };

        # Check if a Customer-specific name is configured for this signal
        my $ecucSignal_CustSpecName_s = $ecucObsSignal_ph->{'rba_IoExtNull_CustSpecName'}{'content'};
        if ( defined $ecucSignal_CustSpecName_s )
        {
          $obsSignals_h{$ecucSignal_ShortName_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
        }
      }

      # Calculate the OBS signal's ID
      foreach my $obsSignal_s ( sort( keys(%obsSignals_h) ) )
      {
        # Note: If an OBS signal exists in multiple PostBuild configurations it shall always have the same signal ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if ( !exists( $obsSignalIds_h{$obsSignal_s} ) )
        {
          # Add the OBS signal to the hash of OBS signal IDs and assign the highest possible signal ID to it.
          $obsSignalIds_h{$obsSignal_s}{'rba_IoExtNull_SignalID'} = keys(%obsSignalIds_h);

          # If existing, add also Customer-specific name to SignalID hash
          my $ecucSignal_CustSpecName_s = $obsSignals_h{$obsSignal_s}{'rba_IoExtNull_CustSpecName'};
          if ( defined $ecucSignal_CustSpecName_s )
          {
            $obsSignalIds_h{$obsSignal_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
          }
        }
      }
    }

    my %pwmSignals_h;
    # Check if this PostBuild configuration contains any PWM signals
    if ( defined( $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalPwm'} ) )
    {
      # Loop over all available PWM signal configurations
      foreach my $ecucPwmSignal_ph ( @{ $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalPwm'} } )
      {
        # Extract the mandatory parameters from the signal configuration
        my $ecucSignal_ShortName_s = $ecucPwmSignal_ph->{'rba_IoExtNull_SignalPwm__KEY'}{'content'};
        my $ecucSignal_Connector_s = $ecucPwmSignal_ph->{'rba_IoExtNull_Connector'}->[0]->{'content'};

        # Add mandatory parameters to the signal hash
        $pwmSignals_h{$ecucSignal_ShortName_s} = { 'rba_IoExtNull_Connector' => $ecucSignal_Connector_s, };

        # Check if a Customer-specific name is configured for this signal
        my $ecucSignal_CustSpecName_s = $ecucPwmSignal_ph->{'rba_IoExtNull_CustSpecName'}{'content'};
        if ( defined $ecucSignal_CustSpecName_s )
        {
          $pwmSignals_h{$ecucSignal_ShortName_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
        }
      }

      # Calculate the PWM signal's ID
      foreach my $pwmSignal_s ( sort( keys(%pwmSignals_h) ) )
      {
        # Note: If a PWM signal exists in multiple PostBuild configurations it shall always have the same signal ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if ( !exists( $pwmSignalIds_h{$pwmSignal_s} ) )
        {
          # Add the PWM signal to the hash of PWM signal IDs and assign the highest possible signal ID to it.
          $pwmSignalIds_h{$pwmSignal_s}{'rba_IoExtNull_SignalID'} = keys(%pwmSignalIds_h);

          # If existing, add also Customer-specific name to SignalID hash
          my $ecucSignal_CustSpecName_s = $pwmSignals_h{$pwmSignal_s}{'rba_IoExtNull_CustSpecName'};
          if ( defined $ecucSignal_CustSpecName_s )
          {
            $pwmSignalIds_h{$pwmSignal_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
          }
        }
      }
    }

    my %rtcSignals_h;
    # Check if this PostBuild configuration contains any RTC signals
    if ( defined( $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalRtc'} ) )
    {
      # Loop over all available RTC signal configurations
      foreach my $ecucRtcSignal_ph ( @{ $ecucPostBuildConfig_ph->{'rba_IoExtNull_SignalRtc'} } )
      {
        # Extract the mandatory parameters from the signal configuration
        my $ecucSignal_ShortName_s = $ecucRtcSignal_ph->{'rba_IoExtNull_SignalRtc__KEY'}{'content'};
        my $ecucSignal_Connector_s = $ecucRtcSignal_ph->{'rba_IoExtNull_Connector'}->{'content'};

        # Add mandatory parameters to the signal hash
        $rtcSignals_h{$ecucSignal_ShortName_s} = { 'rba_IoExtNull_Connector' => $ecucSignal_Connector_s, };

        # Check if a Customer-specific name is configured for this signal
        my $ecucSignal_CustSpecName_s = $ecucRtcSignal_ph->{'rba_IoExtNull_CustSpecName'}{'content'};
        if ( defined $ecucSignal_CustSpecName_s )
        {
          $rtcSignals_h{$ecucSignal_ShortName_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
        }
      }

      # Calculate the RTC signal's ID
      foreach my $rtcSignal_s ( sort( keys(%rtcSignals_h) ) )
      {
        # Note: If a RTC signal exists in multiple PostBuild configurations it shall always have the same signal ID.
        #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
        if ( !exists( $rtcSignalIds_h{$rtcSignal_s} ) )
        {
          # Add the RTC signal to the hash of RTC signal IDs and assign the highest possible signal ID to it.
          $rtcSignalIds_h{$rtcSignal_s}{'rba_IoExtNull_SignalID'} = keys(%rtcSignalIds_h);

          # If existing, add also Customer-specific name to SignalID hash
          my $ecucSignal_CustSpecName_s = $rtcSignals_h{$rtcSignal_s}{'rba_IoExtNull_CustSpecName'};
          if ( defined $ecucSignal_CustSpecName_s )
          {
            $rtcSignalIds_h{$rtcSignal_s}{'rba_IoExtNull_CustSpecName'} = $ecucSignal_CustSpecName_s;
          }
        }
      }
    }

    # Add all signals for this PostBuild configuration to the result hash.
    $configResult_h{$ecucPbCfg_ShortName_s}{'rba_IoExtNull_AdcSignals'}   = \%adcSignals_h;
    $configResult_h{$ecucPbCfg_ShortName_s}{'rba_IoExtNull_DioSignals'}   = \%dioSignals_h;
    $configResult_h{$ecucPbCfg_ShortName_s}{'rba_IoExtNull_HbrSignals'}   = \%hbrSignals_h;
    $configResult_h{$ecucPbCfg_ShortName_s}{'rba_IoExtNull_HlfBrSignals'} = \%hlfbrSignals_h;
    $configResult_h{$ecucPbCfg_ShortName_s}{'rba_IoExtNull_IcuSignals'}   = \%icuSignals_h;
    $configResult_h{$ecucPbCfg_ShortName_s}{'rba_IoExtNull_ObsSignals'}   = \%obsSignals_h;
    $configResult_h{$ecucPbCfg_ShortName_s}{'rba_IoExtNull_PwmSignals'}   = \%pwmSignals_h;
    $configResult_h{$ecucPbCfg_ShortName_s}{'rba_IoExtNull_RtcSignals'}   = \%rtcSignals_h;
  }

  $signalIdResult_h{'adcSignalIds'}   = \%adcSignalIds_h;
  $signalIdResult_h{'dioSignalIds'}   = \%dioSignalIds_h;
  $signalIdResult_h{'hbrSignalIds'}   = \%hbrSignalIds_h;
  $signalIdResult_h{'hlfbrSignalIds'} = \%hlfbrSignalIds_h;
  $signalIdResult_h{'icuSignalIds'}   = \%icuSignalIds_h;
  $signalIdResult_h{'obsSignalIds'}   = \%obsSignalIds_h;
  $signalIdResult_h{'pwmSignalIds'}   = \%pwmSignalIds_h;
  $signalIdResult_h{'rtcSignalIds'}   = \%rtcSignalIds_h;

  return ( \%configResult_h, \%signalIdResult_h );
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardDevInfo: Pushes configuration data to the IoSigDio and IoSigPwm module
#----------------------------------------------------------------------------------------------------------------------
sub ForwardDevInfo
{
  my $general_ph;

  # Create initial log entry
  my $nameAction_s = 'rba_IoExtNull_ForwardDevInfo';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoExtNull');

  # Check if there are configuration values available
  if ( defined $ecuc_ph )
  {
    # Get the ECUC values for this module
    $general_ph = GetGeneral( $nameAction_s, $ecuc_ph );

    # Check if the ADC API is enabled
    if ( $general_ph->{'rba_IoExtNull_AdcApi'} == 1 )
    {
      conf_process::Push(
        "rba_IoExtNull",
        ["rba_IoSigAdc"],
        {
          'rba_IoSigAdc__KEY'   => { 'content' => 'rba_IoSigAdc' },
          'rba_IoSigAdc_Device' => {
            'rba_IoSigAdc_Device__KEY'      => { 'content' => 'NULL' },
            'rba_IoSigAdc_DeviceCompName'   => { 'content' => 'rba_IoExtNull' },
            'rba_IoSigAdc_DeviceDescName'   => { 'content' => 'rba_IoExtNull_AdcInterface_cst' },
            'rba_IoSigAdc_DeviceHeader'     => { 'content' => 'rba_IoExtNull_Adc.h' },
            'rba_IoSigAdc_DeviceMuxSupport' => { 'content' => 'true' },
          },
        },
        '/RB/RBA/rba_IoSigAdc/EcucModuleDefs'
      );

      conf_process::Log("Registered rba_IoExtNull as NULL device in rba_IoSigAdc.");
    }

    # Check if the DIO API is enabled
    if ( $general_ph->{'rba_IoExtNull_DioApi'} == 1 )
    {
      conf_process::Push(
        "rba_IoExtNull",
        ["rba_IoSigDio"],
        {
          'rba_IoSigDio__KEY'   => { 'content' => 'rba_IoSigDio' },
          'rba_IoSigDio_Device' => {
            'rba_IoSigDio_Device__KEY'    => { 'content' => 'NULL' },
            'rba_IoSigDio_DeviceCompName' => { 'content' => 'rba_IoExtNull' },
            'rba_IoSigDio_DeviceDescName' => { 'content' => 'rba_IoExtNull_DioInterface_cst' },
            'rba_IoSigDio_DeviceHeader'   => { 'content' => 'rba_IoExtNull_Dio.h' },
          },
        },
        '/RB/RBA/rba_IoSigDio/EcucModuleDefs'
      );

      conf_process::Log("Registered rba_IoExtNull as NULL device in rba_IoSigDio.");
    }

    # Check if the HBR API is enabled
    if ( $general_ph->{'rba_IoExtNull_HbrApi'} == 1 )
    {
      conf_process::Push(
        "rba_IoExtNull",
        ["rba_IoSigHbr"],
        {
          'rba_IoSigHbr__KEY'   => { 'content' => 'rba_IoSigHbr' },
          'rba_IoSigHbr_Device' => {
            'rba_IoSigHbr_Device__KEY'    => { 'content' => 'NULL' },
            'rba_IoSigHbr_DeviceCompName' => { 'content' => 'rba_IoExtNull' },
            'rba_IoSigHbr_DeviceDescName' => { 'content' => 'rba_IoExtNull_HbrInterface_cst' },
            'rba_IoSigHbr_DeviceHeader'   => { 'content' => 'rba_IoExtNull_Hbr.h' },
          },
        },
        '/RB/RBA/rba_IoSigHbr/EcucModuleDefs'
      );

      conf_process::Log("Registered rba_IoExtNull as NULL device in rba_IoSigHbr.");
    }

    if ( $general_ph->{'rba_IoExtNull_HlfBrApi'} == 1 )
    {
      conf_process::Push(
        "rba_IoExtNull",
        ["rba_IoSigHlfBr"],
        {
          'rba_IoSigHlfBr__KEY'   => { 'content' => 'rba_IoSigHlfBr' },
          'rba_IoSigHlfBr_Device' => {
            'rba_IoSigHlfBr_Device__KEY'    => { 'content' => 'NULL' },
            'rba_IoSigHlfBr_DeviceCompName' => { 'content' => 'rba_IoExtNull' },
            'rba_IoSigHlfBr_DeviceDescName' => { 'content' => 'rba_IoExtNull_HlfBrInterface_cst' },
            'rba_IoSigHlfBr_DeviceHeader'   => { 'content' => 'rba_IoExtNull_HlfBr.h' },
          },
        },
        '/RB/RBA/rba_IoSigHlfBr/EcucModuleDefs'
      );

      conf_process::Log("Registered rba_IoExtNull as NULL device in rba_IoSigHlfBr.");
    }

    # Check if the ICU API is enabled
    if ( $general_ph->{'rba_IoExtNull_IcuApi'} == 1 )
    {
      conf_process::Push(
        "rba_IoExtNull",
        ["rba_IoSigIcu"],
        {
          'rba_IoSigIcu__KEY'   => { 'content' => 'rba_IoSigIcu' },
          'rba_IoSigIcu_Device' => {
            'rba_IoSigIcu_Device__KEY'    => { 'content' => 'NULL' },
            'rba_IoSigIcu_DeviceCompName' => { 'content' => 'rba_IoExtNull' },
            'rba_IoSigIcu_DeviceDescName' => { 'content' => 'rba_IoExtNull_IcuInterface_cst' },
            'rba_IoSigIcu_DeviceHeader'   => { 'content' => 'rba_IoExtNull_Icu.h' },
          },
        },
        '/RB/RBA/rba_IoSigIcu/EcucModuleDefs'
      );

      conf_process::Log("Registered rba_IoExtNull as NULL device in rba_IoSigIcu.");
    }

    # Check if the IoDiagHbr API is enabled
    if ( $general_ph->{'rba_IoExtNull_IoDiagHbrApi'} == 1 )
    {
      conf_process::Push(
        "rba_IoExtNull",
        ["rba_IoDiagHbr"],
        {
          'rba_IoDiagHbr__KEY'   => { 'content' => 'rba_IoDiagHbr' },
          'rba_IoDiagHbr_Device' => {
            'rba_IoDiagHbr_Device__KEY'    => { 'content' => 'NULL' },
            'rba_IoDiagHbr_DeviceCompName' => { 'content' => 'rba_IoExtNull' },
            'rba_IoDiagHbr_DeviceDescName' => { 'content' => 'rba_IoExtNull_IoDiagHbrInterface_cst' },
            'rba_IoDiagHbr_DeviceHeader'   => { 'content' => 'rba_IoExtNull_IoDiagHbr.h' },
          },
        },
        '/RB/RBA/rba_IoDiagHbr/EcucModuleDefs'
      );
      conf_process::Log("Registered rba_IoExtNull as NULL device in rba_IoDiagHbr.");
    }

    # Check if the IoDiagHlfBr API is enabled
    if ( $general_ph->{'rba_IoExtNull_IoDiagHlfBrApi'} == 1 )
    {
      conf_process::Push(
        "rba_IoExtNull",
        ["rba_IoDiagHlfBr"],
        {
          'rba_IoDiagHlfBr__KEY'   => { 'content' => 'rba_IoDiagHlfBr' },
          'rba_IoDiagHlfBr_Device' => {
            'rba_IoDiagHlfBr_Device__KEY'    => { 'content' => 'NULL' },
            'rba_IoDiagHlfBr_DeviceCompName' => { 'content' => 'rba_IoExtNull' },
            'rba_IoDiagHlfBr_DeviceDescName' => { 'content' => 'rba_IoExtNull_IoDiagHlfBrInterface_cst' },
            'rba_IoDiagHlfBr_DeviceHeader'   => { 'content' => 'rba_IoExtNull_IoDiagHlfBr.h' },
          },
        },
        '/RB/RBA/rba_IoDiagHlfBr/EcucModuleDefs'
      );
      conf_process::Log("Registered rba_IoExtNull as NULL device in rba_IoDiagHlfBr.");
    }

    # Check if the IoDiagPs API is enabled
    if ( $general_ph->{'rba_IoExtNull_IoDiagPsApi'} == 1 )
    {
      conf_process::Push(
        "rba_IoExtNull",
        ["rba_IoDiagPs"],
        {
          'rba_IoDiagPs__KEY'   => { 'content' => 'rba_IoDiagPs' },
          'rba_IoDiagPs_Device' => {
            'rba_IoDiagPs_Device__KEY'       => { 'content' => 'NULL' },
            'rba_IoDiagPs_DeviceCompName'    => { 'content' => 'rba_IoExtNull' },
            'rba_IoDiagPs_DeviceDescNameDio' => { 'content' => 'rba_IoExtNull_IoDiagPsInterfaceDio_cst' },
            'rba_IoDiagPs_DeviceDescNamePwm' => { 'content' => 'rba_IoExtNull_IoDiagPsInterfacePwm_cst' },
            'rba_IoDiagPs_DeviceHeader'      => { 'content' => 'rba_IoExtNull_IoDiagPs.h' },
          },
        },
        '/RB/RBA/rba_IoDiagPs/EcucModuleDefs'
      );
      conf_process::Log("Registered rba_IoExtNull as NULL device in rba_IoDiagPs.");
    }

    # Check if the OBS API is enabled
    if ( $general_ph->{'rba_IoExtNull_ObsApi'} == 1 )
    {
      conf_process::Push(
        "rba_IoExtNull",
        ["rba_IoSigObs"],
        {
          'rba_IoSigObs__KEY'   => { 'content' => 'rba_IoSigObs' },
          'rba_IoSigObs_Device' => {
            'rba_IoSigObs_Device__KEY'    => { 'content' => 'NULL' },
            'rba_IoSigObs_DeviceCompName' => { 'content' => 'rba_IoExtNull' },
            'rba_IoSigObs_DeviceDescName' => { 'content' => 'rba_IoExtNull_ObsInterface_cst' },
            'rba_IoSigObs_DeviceHeader'   => { 'content' => 'rba_IoExtNull_Obs.h' },
          },
        },
        '/RB/RBA/rba_IoSigObs/EcucModuleDefs'
      );

      conf_process::Log("Registered rba_IoExtNull as NULL device in rba_IoSigObs.");
    }

    # Check if the PWM API is enabled
    if ( $general_ph->{'rba_IoExtNull_PwmApi'} == 1 )
    {
      conf_process::Push(
        "rba_IoExtNull",
        ["rba_IoSigPwm"],
        {
          'rba_IoSigPwm__KEY'   => { 'content' => 'rba_IoSigPwm' },
          'rba_IoSigPwm_Device' => {
            'rba_IoSigPwm_Device__KEY'    => { 'content' => 'NULL' },
            'rba_IoSigPwm_DeviceCompName' => { 'content' => 'rba_IoExtNull' },
            'rba_IoSigPwm_DeviceDescName' => { 'content' => 'rba_IoExtNull_PwmInterface_cst' },
            'rba_IoSigPwm_DeviceHeader'   => { 'content' => 'rba_IoExtNull_Pwm.h' },
          },
        },
        '/RB/RBA/rba_IoSigPwm/EcucModuleDefs'
      );

      conf_process::Log("Registered rba_IoExtNull as NULL device in rba_IoSigPwm.");
    }

    # Check if the RTC API is enabled
    if ( $general_ph->{'rba_IoExtNull_RtcApi'} == 1 )
    {
      conf_process::Push(
        "rba_IoExtNull",
        ["rba_IoSigRtc"],
        {
          'rba_IoSigRtc__KEY'        => { 'content' => 'rba_IoSigRtc' },
          'rba_IoSigRtc_Device' => {
            'rba_IoSigRtc_Device__KEY'              => { 'content' => 'NULL' },
            'rba_IoSigRtc_DeviceCompName'           => { 'content' => 'rba_IoExtNull' },
            'rba_IoSigRtc_DeviceDescNameCounterApi' => { 'content' => 'rba_IoExtNull_RtcInterface_cst' },
            'rba_IoSigRtc_DeviceHeader'             => { 'content' => 'rba_IoExtNull_Rtc.h' },
          },
        },
        '/RB/RBA/rba_IoSigRtc/EcucModuleDefs'
      );

      conf_process::Log("Registered rba_IoExtNull as NULL device in rba_IoSigRtc.");
    }
  }
  else
  {
    conf_process::Log("Found empty module configuration -> suppressing forwarding");
  }

  conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{

  # Store supplied information
  my $nameAction_s       = $_[0];
  my $dirSource_s        = $_[1];
  my $dirDestination_s   = $_[2];
  my $config_ph          = $_[3];
  my $nameTemplateFile_s = 'rba_IoExtNull_Cfg.ht';
  my $nameGenFile_s      = 'rba_IoExtNull_Cfg.h';
  my $contentsGenFile_s  = '';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoExtNull', $dirSource_s . $nameTemplateFile_s );

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    # Replace the content of the template with just one line for the switch to deactivate the module's code
    $contentsGenFile_s =  "#ifndef RBA_IOEXTNULL_CFG_H\n"
                         ."#define RBA_IOEXTNULL_CFG_H\n\n";
    $contentsGenFile_s .= CreateDefine( "RBA_IOEXTNULL_CFG_MODULE_ACTIVE", 'STD_OFF' );
    $contentsGenFile_s .= "\n#endif\n";
  }
  else # There is configuration data
  {
    my $generalDefines_s   = '';
    my $general_ph         = $config_ph->{'General'};
    my $adcSignalIds_ph    = $config_ph->{'SignalIDs'}->{'adcSignalIds'};
    my $dioSignalIds_ph    = $config_ph->{'SignalIDs'}->{'dioSignalIds'};
    my $hbrSignalIds_ph    = $config_ph->{'SignalIDs'}->{'hbrSignalIds'};
    my $hlfbrSignalIds_ph  = $config_ph->{'SignalIDs'}->{'hlfbrSignalIds'};
    my $icuSignalIds_ph    = $config_ph->{'SignalIDs'}->{'icuSignalIds'};
    my $obsSignalIds_ph    = $config_ph->{'SignalIDs'}->{'obsSignalIds'};
    my $pwmSignalIds_ph    = $config_ph->{'SignalIDs'}->{'pwmSignalIds'};
    my $rtcSignalIds_ph    = $config_ph->{'SignalIDs'}->{'rtcSignalIds'};

    my $adcDefines_s       = '';
    my $dioDefines_s       = '';
    my $hbrDefines_s       = '';
    my $hlfbrDefines_s     = '';
    my $icuDefines_s       = '';
    my $obsDefines_s       = '';
    my $pwmDefines_s       = '';
    my $rtcDefines_s       = '';

    # Fill out the General setting
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_MODULE_ACTIVE",
                                       'STD_ON' );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_VERSION_INFO_API",
                                     ( ( $general_ph->{'rba_IoExtNull_VersionInfoApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ));
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_ADC_API",
                                     ( ( $general_ph->{'rba_IoExtNull_AdcApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_ADC_API_VERSION",
                                     ( ( $general_ph->{'rba_IoExtNull_AdcApiVersion'} != 0 )
                                                        ? 'RBA_IOEXTNULL_ADC_API_NEW' : 'RBA_IOEXTNULL_ADC_API_OLD' ) );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_DIO_API",
                                     ( ( $general_ph->{'rba_IoExtNull_DioApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_HBR_API",
                                     ( ( $general_ph->{'rba_IoExtNull_HbrApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_HLFBR_API",
                                     ( ( $general_ph->{'rba_IoExtNull_HlfBrApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_ICU_API",
                                     ( ( $general_ph->{'rba_IoExtNull_IcuApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_IODIAGPS_API",
                                     ( ( $general_ph->{'rba_IoExtNull_IoDiagPsApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_IODIAGHBR_API",
                                     ( ( $general_ph->{'rba_IoExtNull_IoDiagHbrApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_IODIAGHLFBR_API",
                                     ( ( $general_ph->{'rba_IoExtNull_IoDiagHlfBrApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_OBS_API",
                                     ( ( $general_ph->{'rba_IoExtNull_ObsApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_PWM_API",
                                     ( ( $general_ph->{'rba_IoExtNull_PwmApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
    $generalDefines_s .= CreateDefine( "RBA_IOEXTNULL_CFG_RTC_API",
                                     ( ( $general_ph->{'rba_IoExtNull_RtcApi'} != 0 ) ? 'STD_ON' : 'STD_OFF' ) );
    $generalDefines_s .= "\n";

    # Check if ADC signal IDs are available
    if ( defined $adcSignalIds_ph )
    {
      # Create signal IDs for ADC signals
      $adcDefines_s .= "// ADC signal IDs\n";

      # Loop over all ADC signal IDs
      foreach my $nameAdcSignal_s ( sort { $adcSignalIds_ph->{$a}{'rba_IoExtNull_SignalID'}
                                           <=>
                                           $adcSignalIds_ph->{$b}{'rba_IoExtNull_SignalID'} }
                                           keys( %{$adcSignalIds_ph} ) )
      {
        # Create the define that represents the ADC signal's ID
        $adcDefines_s .= sprintf("#define %-70s %s",
                                  'rba_IoExtNullConf_rba_IoExtNull_SignalAdc_' . $nameAdcSignal_s,
                                  $adcSignalIds_ph->{$nameAdcSignal_s}{'rba_IoExtNull_SignalID'} );

        # If existing, add Customer-specific name as comment
        my $adcSignalCustSpecName_s = $adcSignalIds_ph->{$nameAdcSignal_s}{'rba_IoExtNull_CustSpecName'};
        if ( defined $adcSignalCustSpecName_s)
        {
          $adcDefines_s .= " // Customer-specific name: " . $adcSignalCustSpecName_s . "\n";
        }
        else
        {
          $adcDefines_s .= "\n";
        }
      }
      $adcDefines_s .= "\n";
    }

    # Check if DIO signal IDs are available
    if ( defined $dioSignalIds_ph )
    {
      # Create signal IDs for DIO signals
      $dioDefines_s .= "// DIO signal IDs\n";

      foreach my $nameDioSignal_s ( sort { $dioSignalIds_ph->{$a}{'rba_IoExtNull_SignalID'}
                                           <=>
                                           $dioSignalIds_ph->{$b}{'rba_IoExtNull_SignalID'} }
                                           keys( %{$dioSignalIds_ph} ) )
      {
        # Create the define that represents the DIO signal's ID
        $dioDefines_s .= sprintf("#define %-70s %s",
                                  'rba_IoExtNullConf_rba_IoExtNull_SignalDio_' . $nameDioSignal_s,
                                  $dioSignalIds_ph->{$nameDioSignal_s}{'rba_IoExtNull_SignalID'} );

        # If existing, add Customer-specific name as comment
        my $dioSignalCustSpecName_s = $dioSignalIds_ph->{$nameDioSignal_s}{'rba_IoExtNull_CustSpecName'};
        if ( defined $dioSignalCustSpecName_s)
        {
          $dioDefines_s .= " // Customer-specific name: " . $dioSignalCustSpecName_s . "\n";
        }
        else
        {
          $dioDefines_s .= "\n";
        }
      }
      $dioDefines_s .= "\n";
    }

    # Check if HBR signal IDs are available
    if ( defined $hbrSignalIds_ph )
    {
      # Create signal IDs for HBR signals
      $hbrDefines_s .= "// HBR signal IDs\n";

      # Loop over all HBR signal IDs
      foreach my $nameHbrSignal_s ( sort { $hbrSignalIds_ph->{$a}
                                           <=>
                                           $hbrSignalIds_ph->{$b} } keys( %{$hbrSignalIds_ph} ) )
      {
        # Create the define that represents the HBR signal's ID
        $hbrDefines_s .= CreateDefine( 'rba_IoExtNullConf_rba_IoExtNull_SignalHbr_' . $nameHbrSignal_s,
                                        $hbrSignalIds_ph->{$nameHbrSignal_s} );
      }
      $hbrDefines_s .= "\n";
    }

    # Check if HLFBR signal IDs are available
    if ( defined $hlfbrSignalIds_ph )
    {
      # Create signal IDs for HLFBR signals
      $hlfbrDefines_s .= "// HLFBR signal IDs\n";

      # Loop over all HLFBR signal IDs
      foreach my $nameHlfBrSignal_s ( sort { $hlfbrSignalIds_ph->{$a}{'rba_IoExtNull_SignalID'}
                                           <=>
                                           $hlfbrSignalIds_ph->{$b}{'rba_IoExtNull_SignalID'} }
                                           keys( %{$hlfbrSignalIds_ph} ) )
      {
        # Create the define that represents the HLFBR signal's ID
        $hlfbrDefines_s .= sprintf("#define %-70s %s",
                                    'rba_IoExtNullConf_rba_IoExtNull_SignalHlfBr_' . $nameHlfBrSignal_s,
                                    $hlfbrSignalIds_ph->{$nameHlfBrSignal_s}{'rba_IoExtNull_SignalID'} );

        # If existing, add Customer-specific name as comment
        my $hlfbrSignalCustSpecName_s = $hlfbrSignalIds_ph->{$nameHlfBrSignal_s}{'rba_IoExtNull_CustSpecName'};
        if ( defined $hlfbrSignalCustSpecName_s)
        {
          $hlfbrDefines_s .= " // Customer-specific name: " . $hlfbrSignalCustSpecName_s . "\n";
        }
        else
        {
          $hlfbrDefines_s .= "\n";
        }
      }
      $hlfbrDefines_s .= "\n";
    }

    # Check if ICU signal IDs are available
    if ( defined $icuSignalIds_ph )
    {
      # Create signal IDs for ICU signals
      $icuDefines_s .= "// ICU signal IDs\n";

      # Loop over all ICU signal IDs
      foreach my $nameIcuSignal_s ( sort { $icuSignalIds_ph->{$a}{'rba_IoExtNull_SignalID'}
                                           <=>
                                           $icuSignalIds_ph->{$b}{'rba_IoExtNull_SignalID'} }
                                           keys( %{$icuSignalIds_ph} ) )
      {
        # Create the define that represents the DIO signal's ID
        $icuDefines_s .= sprintf("#define %-70s %s",
                                  'rba_IoExtNullConf_rba_IoExtNull_SignalIcu_' . $nameIcuSignal_s,
                                  $icuSignalIds_ph->{$nameIcuSignal_s}{'rba_IoExtNull_SignalID'} );

        # If existing, add Customer-specific name as comment
        my $icuSignalCustSpecName_s = $icuSignalIds_ph->{$nameIcuSignal_s}{'rba_IoExtNull_CustSpecName'};
        if ( defined $icuSignalCustSpecName_s)
        {
          $icuDefines_s .= " // Customer-specific name: " . $icuSignalCustSpecName_s . "\n";
        }
        else
        {
          $icuDefines_s .= "\n";
        }
      }
      $icuDefines_s .= "\n";
    }

    # Check if OBS signal IDs are available
    if ( defined $obsSignalIds_ph )
    {
      # Create signal IDs for OBS signals
      $obsDefines_s .= "// OBS signal IDs\n";

      # Loop over all OBS signal IDs
      foreach my $nameObsSignal_s ( sort { $obsSignalIds_ph->{$a}{'rba_IoExtNull_SignalID'}
                                           <=>
                                           $obsSignalIds_ph->{$b}{'rba_IoExtNull_SignalID'} }
                                           keys( %{$obsSignalIds_ph} ) )
      {
        # Create the define that represents the OBS signal's ID
        $obsDefines_s .= sprintf("#define %-70s %s",
                                  'rba_IoExtNullConf_rba_IoExtNull_SignalObs_' . $nameObsSignal_s,
                                  $obsSignalIds_ph->{$nameObsSignal_s}{'rba_IoExtNull_SignalID'} );

        # If existing, add Customer-specific name as comment
        my $obsSignalCustSpecName_s = $obsSignalIds_ph->{$nameObsSignal_s}{'rba_IoExtNull_CustSpecName'};
        if ( defined $obsSignalCustSpecName_s)
        {
          $obsDefines_s .= " // Customer-specific name: " . $obsSignalCustSpecName_s . "\n";
        }
        else
        {
          $obsDefines_s .= "\n";
        }
      }
      $obsDefines_s .= "\n";
    }

    # Check if PWM signal IDs are available
    if ( defined $pwmSignalIds_ph )
    {
      # Create signal IDs for PWM signals
      $pwmDefines_s .= "// PWM signal IDs\n";

      # Loop over all PWM signal IDs
      foreach my $namePwmSignal_s ( sort { $pwmSignalIds_ph->{$a}{'rba_IoExtNull_SignalID'}
                                           <=>
                                           $pwmSignalIds_ph->{$b}{'rba_IoExtNull_SignalID'} }
                                           keys( %{$pwmSignalIds_ph} ) )
      {
        # Create the define that represents the PWM signal's ID
        $pwmDefines_s .= sprintf("#define %-70s %s",
                                  'rba_IoExtNullConf_rba_IoExtNull_SignalPwm_' . $namePwmSignal_s,
                                  $pwmSignalIds_ph->{$namePwmSignal_s}{'rba_IoExtNull_SignalID'} );

        # If existing, add Customer-specific name as comment
        my $pwmSignalCustSpecName_s = $pwmSignalIds_ph->{$namePwmSignal_s}{'rba_IoExtNull_CustSpecName'};
        if ( defined $pwmSignalCustSpecName_s)
        {
          $pwmDefines_s .= " // Customer-specific name: " . $pwmSignalCustSpecName_s . "\n";
        }
        else
        {
          $pwmDefines_s .= "\n";
        }
      }
      $pwmDefines_s .= "\n";
    }

    # Check if RTC signal IDs are available
    if ( defined $rtcSignalIds_ph )
    {
      # Create signal IDs for RTC signals
      $rtcDefines_s .= "// RTC signal IDs\n";

      # Loop over all RTC signal IDs
      foreach my $nameRtcSignal_s ( sort { $rtcSignalIds_ph->{$a}{'rba_IoExtNull_SignalID'}
                                           <=>
                                           $rtcSignalIds_ph->{$b}{'rba_IoExtNull_SignalID'} }
                                           keys( %{$rtcSignalIds_ph} ) )
      {
        # Create the define that represents the RTC signal's ID
        $rtcDefines_s .= sprintf("#define %-70s %s",
                                  'rba_IoExtNullConf_rba_IoExtNull_SignalRtc_' . $nameRtcSignal_s,
                                  $rtcSignalIds_ph->{$nameRtcSignal_s}{'rba_IoExtNull_SignalID'} );

        # If existing, add Customer-specific name as comment
        my $rtcSignalCustSpecName_s = $rtcSignalIds_ph->{$nameRtcSignal_s}{'rba_IoExtNull_CustSpecName'};
        if ( defined $rtcSignalCustSpecName_s)
        {
          $rtcDefines_s .= " // Customer-specific name: " . $rtcSignalCustSpecName_s . "\n";
        }
        else
        {
          $rtcDefines_s .= "\n";
        }
      }
      $rtcDefines_s .= "\n";
    }

    # Insert the generated configuration into template
    $contentsGenFile_s =~ s/<\/RBA_IOEXTNULL_GENERAL_CONFIG\/>\n/$generalDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTNULL_ADC_CONFIG\/>\n/$adcDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTNULL_DIO_CONFIG\/>\n/$dioDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTNULL_HBR_CONFIG\/>\n/$hbrDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTNULL_HLFBR_CONFIG\/>\n/$hlfbrDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTNULL_ICU_CONFIG\/>\n/$icuDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTNULL_OBS_CONFIG\/>\n/$obsDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTNULL_PWM_CONFIG\/>\n/$pwmDefines_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOEXTNULL_RTC_CONFIG\/>\n/$rtcDefines_s/;
  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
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
sub CreateDefine
{
  my $name_s  = shift();
  my $value_s = shift();

  return sprintf( "#define %-70s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
  1;
}
