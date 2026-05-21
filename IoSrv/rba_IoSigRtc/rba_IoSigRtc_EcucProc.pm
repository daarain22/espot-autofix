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

package rba_IoSigRtc_EcucProc;
use strict;
use warnings;
use POSIX qw(ceil);
use conf_process;

#----------------------------------------------------------------------------------------------------------------------
# Forward: Called by the configuration framework to allow ECUC processors to forward configuration data
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
  # Create initial log entry
  my $nameAction_s = 'rba_IoSigRtc_Forward';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigRtc');

  my $config_ph;
  my $confSignalsWithDiag_ph;

  # Check if configuration is available
  if(defined $ecuc_ph)
  {
      $config_ph->{'Devices'} = GetDevices( $nameAction_s, $ecuc_ph );
    ( $config_ph->{'ConfigSet'},
      $config_ph->{'SignalIDs'} ) = GetConfigSet( $nameAction_s, $ecuc_ph );

    # Get Signals with Diag to create NvM signal hash
    $confSignalsWithDiag_ph = GetSignalsWithDiag ( $nameAction_s, $config_ph->{'ConfigSet'} );

    # Forward data
    ForwardToDevices($nameAction_s, $config_ph->{'Devices'}, $config_ph->{'ConfigSet'});
    ForwardToNvM($nameAction_s, $confSignalsWithDiag_ph);

    conf_process::Log("Forwarding finished.");
  }
  else
  {
    conf_process::Log("Found empty module configuration -> suppressing forwarding");
  }

  # Create final log entry
  conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToDem: Pushes configuration data to Dem module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the hash containing all signals which require dynamic DemEvent forwarding[IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToDem
{
  my $nameAction_s    = $_[0];
  my $signalsDynDem_s = $_[1];

  if ( defined ($signalsDynDem_s) )
  {
    # Loop over all signals
    foreach my $nameSignal_s (sort(keys(%{$signalsDynDem_s})))
    {
      # Create a DemEvent and push it to Dem
      conf_process::Push
      (
        'rba_IoSigRtc',
        ['Dem'],
        {
          'Dem__KEY'      => {'content' => 'Dem'},
          'DemConfigSet'  =>
          {
            'DemConfigSet__KEY' => {'content' => 'DemConfigSet'},
            'DemEventParameter' =>
            {
              'DemEventParameter__KEY'         => {'content' => 'rba_IoSigRtc_' . $nameSignal_s},
              'DemEventDescription'            => {'content' => 'StopCounter counts slower/faster than allowed ' .
                                                                'or no communication with counter possible'},
              'DemEventKind'                   => {'content' => 'DEM_EVENT_KIND_BSW'},
              'DemEventClass'                  =>
              {
                'DemEventClass__KEY'        => {'content' => 'DemEventClass'},
                'DemEventOBDReadinessGroup' => {'content' => 'DEM_OBD_RDY_CMPRCMPT'},
                'DemEventSignificance'      => {'content' => 'DEM_EVENT_SIGNIFICANCE_FAULT'},
                'DemDebounceAlgorithmClass' =>
                {
                  'DemDebounceAlgorithmClass__KEY' => {'content' => 'DemDebounceAlgorithmClass'},
                  'DemDebounceMonitorInternal' =>
                  {
                    'DemDebounceMonitorInternal__KEY' => {'content' => 'DemDebounceMonitorInternal'},
                    'DemCallbackGetFDC'               =>
                    {
                      'DemCallbackGetFDC__KEY'          => {'content' => 'DemCallbackGetFDC'},
                      'DemGeneralCallbackGetFDCFncUsed' => {'content' => 'true'}
                    }
                  }
                }
              },
              'DemEventClassRB'        =>
              {
                'DemEventClassRB__KEY'                    => {'content' => 'DemEventClassRB'},
                'DemShiftView'                            => {'content' => 'rba_IoSigRtc'},
              },
              'DemRbDoc'               =>
              {
                'DemRbDoc__KEY'            => {'content' => 'DemRbDoc'},
                'DemRbDocFailedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">' .
                                                            'At least one bit of the counter value in the ' .
                                                            'counter device RAM doesn\'t change it\'s value or ' .
                                                            'bit "communication error" is set by counter device or ' .
                                                            'difference between counter steps compared to ' .
                                                            'ECU system time is out of tolerance.' .
                                                            '</L-1></P></ADD-INFO-5>'},
                'DemRbDocFailedDebouncing' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
                'DemRbDocFaultReaction'    => {'content' => '<ADD-INFO-5><P><L-1 L="EN">' .
                                                            'Stopcounter will be stopped and set to save value (half range)' .
                                                            '</L-1></P></ADD-INFO-5>'},
                'DemRbDocPassedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">' .
                                                            'All bits of the counter value in the counter device RAM ' .
                                                            'are able to change their value and ' .
                                                            'bit "communication error" is not set by counter device and ' .
                                                            'difference between counter steps compared to ECU system time is in tolerance.' .
                                                            '</L-1></P></ADD-INFO-5>'},
                'DemRbDocPassedDebouncing' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
                'DemRbDocTestPrecondition' => {'content' => '<ADD-INFO-5><P><L-1 L="EN">' .
                                                            'Diagnosis is started with each new start of the stopcounter.' .
                                                            '</L-1></P></ADD-INFO-5>'},
                'DemRbFDoc' =>
                [
                  {
                    'DemRbFDoc__KEY'                               => {'content' => 'DemRbFDoc_Bitflip'},
                    'DemRbFDocApplObdLaw'                          => {'content' => 'e13_CCR_P_1968_2'},
                    'DemRbFDocApplObdLawSection'                   => {'content' => '(e)(15)'},
                    'DemRbFDocFailedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">' .
                                                                                    'At least one bit of the counter value in the ' .
                                                                                    'counter device RAM doesn\'t change it\'s value.' .
                                                                                    '</L-5></VERBATIM></COND-INFO>?>'},
                    'DemRbFDocFailedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                    'DemRbFDocMonitoringDeactivation'              => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                    'DemRbFDocMonitoringFrequency'                 => {'content' => 'multiple'},
                    'DemRbFDocMonitoringStrategyComprehensiveComp' => {'content' => 'none'},
                    'DemRbFDocPassedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">' .
                                                                                    'All bits of the counter value in the counter device RAM ' .
                                                                                    'are able to change their value. Furthermore ' .
                                                                                    'all other passed criteria of this fault ' .
                                                                                    'symptom need to be fulfilled.' .
                                                                                    '</L-5></VERBATIM></COND-INFO>?>'},
                    'DemRbFDocPassedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                    'DemRbFDocTestPrecondition'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                    'DemRbFDocMonitoredComponent'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/Engine_Off_Time'},
                    'DemRbFDocMonitoringStrategy'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/other_strategy'},
                    'DemRbFDocMonitoringStrategyOther'             => {'content' => 'RAM check'}
                  },
                  {
                    'DemRbFDoc__KEY'                               => {'content' => 'DemRbFDoc_Communication'},
                    'DemRbFDocApplObdLaw'                          => {'content' => 'e13_CCR_P_1968_2'},
                    'DemRbFDocApplObdLawSection'                   => {'content' => '(e)(15)'},
                    'DemRbFDocFailedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">' .
                                                                                    'Bit "communication error" set by counter device' .
                                                                                    '</L-5></VERBATIM></COND-INFO>?>'},
                    'DemRbFDocFailedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">' .
                                                                                    'Two communication errors in a row.' .
                                                                                    '</L-5></VERBATIM></COND-INFO>?>'},
                    'DemRbFDocMonitoringDeactivation'              => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                    'DemRbFDocMonitoringFrequency'                 => {'content' => 'multiple'},
                    'DemRbFDocMonitoringStrategyComprehensiveComp' => {'content' => 'none'},
                    'DemRbFDocPassedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">' .
                                                                                    'Bit "communication error" not set by counter device. ' .
                                                                                    'Furthermore all other passed criteria of this ' .
                                                                                    'fault symptom need to be fulfilled.' .
                                                                                    '</L-5></VERBATIM></COND-INFO>?>'},
                    'DemRbFDocPassedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">' .
                                                                                    'Two times in a row with no communication error.' .
                                                                                    '</L-5></VERBATIM></COND-INFO>?>'},
                    'DemRbFDocTestPrecondition'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                    'DemRbFDocMonitoredComponent'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/Engine_Off_Time'},
                    'DemRbFDocMonitoringStrategy'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/other_strategy'},
                    'DemRbFDocMonitoringStrategyOther'             => {'content' => 'Comparing value of bit "communication error" with expected value.'}
                  },
                  {
                    'DemRbFDoc__KEY'                               => {'content' => 'DemRbFDoc_Accuracy'},
                    'DemRbFDocApplObdLaw'                          => {'content' => 'e13_CCR_P_1968_2'},
                    'DemRbFDocApplObdLawSection'                   => {'content' => '(e)(15)'},
                    'DemRbFDocFailedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">' .
                                                                                    'Difference between counter steps compared to ' .
                                                                                    'ECU system time is out of tolerance.' .
                                                                                    '</L-5></VERBATIM></COND-INFO>?>'},
                    'DemRbFDocFailedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                    'DemRbFDocMonitoringDeactivation'              => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                    'DemRbFDocMonitoringFrequency'                 => {'content' => 'multiple'},
                    'DemRbFDocMonitoringStrategyComprehensiveComp' => {'content' => 'none'},
                    'DemRbFDocPassedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">' .
                                                                                    'Difference between counter steps compared ' .
                                                                                    'to ECU system time is in tolerance. ' .
                                                                                    'Furthermore all other passed criteria of this ' .
                                                                                    'fault symptom need to be fulfilled.' .
                                                                                    '</L-5></VERBATIM></COND-INFO>?>'},
                    'DemRbFDocPassedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                    'DemRbFDocTestPrecondition'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                    'DemRbFDocMonitoredComponent'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/Engine_Off_Time'},
                    'DemRbFDocMonitoringStrategy'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/other_strategy'},
                    'DemRbFDocMonitoringStrategyOther'             => {'content' => 'Measured value out of tolerance'}
                  }
                ] # End of array with DemRbFDoc info
              } # End of DemRbDoc hash
            } # End of DemEventParameter hash
          } # End of DemConfigSet hash
        },
        '/AUTOSAR_Dem/EcucModuleDefs'
      );
    } # End loop over all signals
  } # End if defined ($signalsDynDem_s)
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToDevices: Pushes configuration data to the registered device modules
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the registered devices hash [IN]
# $_[2]: Reference to the configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToDevices
{
  my $nameAction_s = $_[0];
  my $devices_ph   = $_[1];
  my $configSet_ph = $_[2];

  my $deviceType_s;
  my $deviceCompName_s;

  # Check if configuration is available
  if((defined $devices_ph) && (defined $configSet_ph))
  {
    # Loop over all postbuild datasets
    foreach my $nameConfigSet_s (sort(keys(%{$configSet_ph})))
    {
      my $returnError_s  = '';
      my $returnError_ps = \$returnError_s;

      # Get the post build dataset's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s, $nameConfigSet_s, $returnError_ps);

      # If $returnError_s is not empty this means one or more errors occurred. In this case we exit here and return
      # the collected error logs
      if ($returnError_s ne '')
      {
        conf_process::Exit("$returnError_s");
      }

      # Extract the hash containing the counter signals for this postbuild dataset
      my $signalsCounter_ph = $configSet_ph->{$nameConfigSet_s}{'rba_IoSigRtc_SignalsCounter'};

      # Loop over all signals
      foreach my $nameSignal_s (sort(keys(%{$signalsCounter_ph})))
      {

        # Extract the hash containing one counter signal
        my $signalCounter_ph = $signalsCounter_ph->{$nameSignal_s};

        my $connectedTo_s = $signalCounter_ph->{'rba_IoSigRtc_ConnectedTo'};

        my $nameDevice_s = GetDeviceType($nameAction_s,
                                         $connectedTo_s);

        my $deviceCompName_s  = GetDeviceParameter($nameAction_s,
                                                   $devices_ph,
                                                   $nameDevice_s,
                                                   'rba_IoSigRtc_DeviceCompName',
                                                   $returnError_ps);
        my $signalEcuOffTimeMeas_s = $signalCounter_ph->{'rba_IoSigRtc_EcuOffTimeMeas'};
        my $signalEcuSwitchOff_s   = $signalCounter_ph->{'rba_IoSigRtc_EcuSwitchOff'};
        my $signalEcuWakeUp_s      = $signalCounter_ph->{'rba_IoSigRtc_EcuWakeUp'};
        my $signalFreeRunngTimr_s  = $signalCounter_ph->{'rba_IoSigRtc_FreeRunng'};
        my $signalReqAccuracy_s    = $signalCounter_ph->{'rba_IoSigRtc_ReqAccuracy'};
        my $signalReqRange_s       = $signalCounter_ph->{'rba_IoSigRtc_ReqRange'};
        my $signalReqResolution_s  = $signalCounter_ph->{'rba_IoSigRtc_ReqResolution'};

        # Create hash for mandatory elements of the configuration data
        my %pushData_h = (
          $deviceCompName_s.'__KEY'      => {'content' => $deviceCompName_s},
          $deviceCompName_s.'_ConfigSet' =>
          {
            $deviceCompName_s.'_ConfigSet__KEY' =>
                                     {'content' => $deviceCompName_s.'_ConfigSet'.$postBuildCfgID_s},
            # ToDo change signalnaming in all modules from SignalRtc to SignalCounterRtc
            $deviceCompName_s.'_SignalRtc'    =>
            {
              $deviceCompName_s.'_SignalRtc__KEY' => {'content' => $nameSignal_s},
              $deviceCompName_s.'_Connector'      => {'content' => $connectedTo_s},
              $deviceCompName_s.'_EcuOffTimeMeas' => {'content' => $signalEcuOffTimeMeas_s},
              $deviceCompName_s.'_EcuSwitchOff'   => {'content' => $signalEcuSwitchOff_s},
              $deviceCompName_s.'_EcuWakeUp'      => {'content' => $signalEcuWakeUp_s},
              $deviceCompName_s.'_FreeRunng'      => {'content' => $signalFreeRunngTimr_s},
              $deviceCompName_s.'_ReqAccuracy'    => {'content' => $signalReqAccuracy_s},
              $deviceCompName_s.'_ReqRange'       => {'content' => $signalReqRange_s},
              $deviceCompName_s.'_ReqResolution'  => {'content' => $signalReqResolution_s}
            },
          },
        );

        # Check if customerspecific name is configured for this signal
        my $signalCustSpecName_s;
        if ( defined $signalCounter_ph->{'rba_IoSigRtc_CustSpecName'} )
        {
          $signalCustSpecName_s = $signalCounter_ph->{'rba_IoSigRtc_CustSpecName'};

          # Add Customer-specific name to configuration hash
          $pushData_h{$deviceCompName_s.'_ConfigSet'}
                     {$deviceCompName_s.'_SignalRtc'}
                     {$deviceCompName_s.'_CustSpecName'} = {'content' => $signalCustSpecName_s};
        }

        # If $returnError_s is not empty this means one or more errors occurred. In this case we exit here and return
        # the collected error logs
        if ($returnError_s ne '')
        {
          conf_process::Exit("$returnError_s");
        }

        # Push the configuration data to the module of the registered device
        conf_process::Push(
            'rba_IoSigRtc',
            [$deviceCompName_s],
            \%pushData_h,
            "/RB/RBA/".$deviceCompName_s."/EcucModuleDefs"
        );
      }
    }
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToNvM: Pushes configuration data to NvM module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to signals with diag hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToNvM
{
  my $nameAction_s        = $_[0];
  my $signalsWithDiag_ph  = $_[1];

  # Check if configuration is available
  if(defined $signalsWithDiag_ph)
  {
    # Loop over all signals
    foreach my $nameSignal_s (sort(keys(%{$signalsWithDiag_ph})))
    {
      # Since NvM module doesn't differentiate between post build datasets we only need
      # to push each signal once.

      # Push to NvM module
      conf_process::Push("rba_IoSigRtc",["NvM"],
      { NvM__KEY   => {content => "NvM"},
        NvMBlockDescriptor    => ( {NvMBlockDescriptor__KEY         => {content => "rba_IoSigRtc_" .
                                                                                   $nameSignal_s . "_Blk"},
                                    NvMBlockCrcType                 => {content => "NVM_CRC16"       },
                                    NvMBlockJobPriority             => {content => "1"               },
                                    NvMBlockManagementType          => {content => "NVM_BLOCK_REDUNDANT"},
                                    NvMBlockUseCrc                  => {content => "true"            },
                                    NvMBlockUseSyncMechanism        => {content => "false"           },
                                    NvMBlockWriteProt               => {content => "false"           },
                                    NvMCalcRamBlockCrc              => {content => "false"           },
                                    NvMMaxNumOfReadRetries          => {content => "0"               },
                                    NvMMaxNumOfWriteRetries         => {content => "0"               },
                                    NvMNvBlockLength                => {content => "1"               },
                                    NvMNvBlockNum                   => {content => "2"               },
                                    NvMNvramDeviceId                => {content => "0"               },
                                    NvMRamBlockDataAddress          => {content => "rba_IoSigRtc_" .
                                                                                   $nameSignal_s . "_NvM_RAM_Blk_u8"},
                                    NvMRbGenRteAdminPort            => {content => "false"           },
                                    NvMRbGenRteServicePort          => {content => "false"           },
                                    NvMRbSelectBlockForFirstInitAll => {content => "true"            },
                                    NvMResistantToChangedSw         => {content => "true"            },
                                    NvMRomBlockDataAddress          => {content => "rba_IoSigRtc_NvM_ROM_Blk_cu8"},
                                    NvMRomBlockNum                  => {content => "1"               },
                                    NvMSelectBlockForReadAll        => {content => "false"           },
                                    NvMSelectBlockForWriteAll       => {content => "false"           },
                                    NvMSingleBlockCallback          => {content => "NULL_PTR"        },
                                    NvMStaticBlockIDCheck           => {content => "false"           },
                                    NvMWriteBlockOnce               => {content => "false"           },
                                    NvMWriteVerification            => {content => "false"           },
                                    NvMWriteVerificationDataSize    => {content => "0"               },
                                   }
                                 )
      },
      "/AUTOSAR_NvM/EcucModuleDefs"
      );
    } # End Loop over all signals
  } # End if(defined $signalsWithDiag_ph)
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToSigRtc: Pushes state of Diag parameter back to rba_IoSigRtc itself (depending on DynCreateDemEvent parameter)
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToSigRtc
{
  my $nameAction_s = $_[0];
  my $configSet_ph = $_[1];

  # Check if configuration is available
  if (defined $configSet_ph)
  {
    # Loop over all postbuild datasets
    foreach my $nameConfigSet_s (sort(keys(%{$configSet_ph})))
    {
      # Extract the hash containing the counter signals for this postbuild dataset
      my $signalsCounter_ph = $configSet_ph->{$nameConfigSet_s}{'rba_IoSigRtc_SignalsCounter'};

      # Loop over all signals
      foreach my $nameSignal_s (sort(keys(%{$signalsCounter_ph})))
      {
        # Check if dynamic DemEvent creation is required for this signal
        if (    (defined ($signalsCounter_ph->{$nameSignal_s}{'rba_IoSigRtc_DynCreateDemEvent'}))
             && ($signalsCounter_ph->{$nameSignal_s}{'rba_IoSigRtc_DynCreateDemEvent'} eq 'Standard'))
        {
          # Forward diagnosis == true to rba_IoSigRtc itself if dynamic creation of DemEvents is requested.
          conf_process::Push
          (
            "rba_IoSigRtc",
            ["rba_IoSigRtc"],
            {
              'rba_IoSigRtc__KEY'      => {'content' => 'rba_IoSigRtc'},
              'rba_IoSigRtc_ConfigSet' =>
              {
                'rba_IoSigRtc_ConfigSet__KEY' => {'content' => $nameConfigSet_s},
                'rba_IoSigRtc_SignalCounter'  =>
                {
                  'rba_IoSigRtc_SignalCounter__KEY' => {'content' => $nameSignal_s},
                  'rba_IoSigRtc_Diag'               => {'content' => 'true'}
                }
              }
            },
            '/RB/RBA/rba_IoSigRtc/EcucModuleDefs'
          );
        }
      } # End loop over all signals
    } # End loop over all postbuild datasets
  } # End if (defined $configSet_ph)
}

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
  my $dirSources_s = $_[1][0];
  my $dirHeaders_s = $_[1][1];
  my $dirScripts_s = $_[2];

  # Create initial log entry
  my $nameAction_s = 'rba_IoSigRtc_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigRtc');
  my $config_ph;
  my $confNvM_ph;
  my $ecucSubSetList_ph;
  my $ecucAssList_ph;

  # Check if there are configuration values available
  if (defined $ecuc_ph)
  {
    #------------------------------------------------------------------------------------------------------------------
    # Get the ECUC subset list (reduced data set) and convert the assignment list from it
    #------------------------------------------------------------------------------------------------------------------
    $ecucSubSetList_ph = conf_process::GetPbDataSetUniqueList ($ecuc_ph->{rba_IoSigRtc_ConfigSet});
    $ecucAssList_ph    = ConvUniqueList2AssignmentList($ecucSubSetList_ph);

    # Get the ECUC values for this module
      $config_ph->{'General'} = GetGeneral( $nameAction_s, $ecuc_ph );
      $config_ph->{'Devices'} = GetDevices( $nameAction_s, $ecuc_ph );
    ( $config_ph->{'ConfigSet'},
      $config_ph->{'SignalIDs'} ) = GetConfigSet($nameAction_s, $ecuc_ph, $ecucSubSetList_ph);

    # Get Signals with Diag to create NvM signal hash
    $confNvM_ph = GetSignalsWithDiag ( $nameAction_s, $config_ph->{'ConfigSet'} );
  }


  # Invoke the actual generator methods
  GenerateCfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $config_ph, $confNvM_ph);
  GenerateCfgPrvH($nameAction_s, $dirScripts_s, $dirHeaders_s, $config_ph);
  GenerateCfgC($nameAction_s, $dirScripts_s, $dirSources_s, $config_ph);
  GeneratePBcfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, $config_ph, $ecucAssList_ph, $confNvM_ph);
  GeneratePBcfgC($nameAction_s, $dirScripts_s, $dirSources_s, $config_ph, $ecucSubSetList_ph, $confNvM_ph);

  conf_process::Log("File generation finished.");
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration [IN]
# $_[4]: Reference to hash containing all signals that require
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
  # Store supplied information
  my $nameAction_s       = $_[0];
  my $dirSource_s        = $_[1];
  my $dirDestination_s   = $_[2];
  my $config_ph          = $_[3];
  my $confNvM_ph         = $_[4];
  my $nameTemplateFile_s = 'rba_IoSigRtc_Cfg.ht';
  my $nameGenFile_s      = 'rba_IoSigRtc_Cfg.h';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigRtc', $dirSource_s.$nameTemplateFile_s);

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    # Replace the content of the template with just one line for the switch to deactivate the module's code
    $contentsGenFile_s  =  "#ifndef RBA_IOSIGRTC_CFG_H\n"
                          ."#define RBA_IOSIGRTC_CFG_H\n\n";
    $contentsGenFile_s .= CreateDefine( "RBA_IOSIGRTC_CFG_MODULE_ACTIVE", 'STD_OFF' );
    $contentsGenFile_s .= "\n#endif\n";
  }
  else # There is configuration data
  {
    my $signalIDs_ph = $config_ph->{'SignalIDs'};
    # Calculate number of signals (based on the number of signal IDs)
    my $numberOfSignals_s = keys(%{$signalIDs_ph});

    if ( $numberOfSignals_s > 0 )
    {
      my $general_ph       = $config_ph->{'General'};
      my $devices_ph       = $config_ph->{'Devices'};
      my $configSets_ph    = $config_ph->{'ConfigSet'};

      # Fill out the RBA_IOSIGRTC_GENERAL_CONFIG setting
      my $generalDefines_s = '';
      $generalDefines_s .= CreateDefine( "RBA_IOSIGRTC_CFG_MODULE_ACTIVE",
                                         'STD_ON' );
      $generalDefines_s .= CreateDefine( "RBA_IOSIGRTC_CFG_DEV_ERROR_DETECT",
                                        (($general_ph->{'rba_IoSigRtc_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF'));
      $generalDefines_s .= CreateDefine( "RBA_IOSIGRTC_CFG_VERSION_INFO_API",
                                        (($general_ph->{'rba_IoSigRtc_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF'));

      # Insert the general configuration into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_GENERAL_CONFIG\/>\n/$generalDefines_s/;

      # Fill out the RBA_IOSIGRTC_SIGNAL_CONFIG setting
      my $signalDefines_s   = '';

      # Create signal IDs for signals
      $signalDefines_s  = "\n".
                          "// Signal IDs\n";

      # Loop over all signal IDs
      foreach my $nameSignal_s (sort{ $signalIDs_ph->{$a}{'SignalID'}
                                      cmp
                                      $signalIDs_ph->{$b}{'SignalID'}
                                    } keys(%{$signalIDs_ph}))
      {
        # Create the define that represents the signal's ID
        $signalDefines_s .= sprintf("#define %-70s 0x%02X",
                                    'rba_IoSigRtcConf_rba_IoSigRtc_SignalCounter_'.$nameSignal_s,
                                    $signalIDs_ph->{$nameSignal_s}{'SignalID'});

        # Add Customer-specific name as comment if existing!!!
        if ( defined $signalIDs_ph->{$nameSignal_s}{'CustSpecName'})
        {
          $signalDefines_s .= " // Customer-specific name: " . $signalIDs_ph->{$nameSignal_s}{'CustSpecName'} . "\n";
        }
        else
        {
          $signalDefines_s .= "\n";
        }
      }

      $signalDefines_s .= "\n".
                           CreateDefine( "RBA_IOSIGRTC_NUM_SIGNALS", $numberOfSignals_s);

      # For NvM Block generation: Create define that represent number of signals with diagnosis requested in any
      # of the post-build sets.
      my $numSignalsWithDiag_s = 0;

      if ( defined ($confNvM_ph) )
      {
        $numSignalsWithDiag_s = keys(%{$confNvM_ph});
      }
      $signalDefines_s .= CreateDefine( "RBA_IOSIGRTC_NUM_SIGNALS_DIAG", $numSignalsWithDiag_s);

      # Insert the signal configuration into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_SIGNAL_CONFIG\/>\n/$signalDefines_s/;

      # Fill out the RBA_IOSIGRTC_CFG_DEVICE_TYPES section
      my $codeDeviceTypeDefines_s = '';
      my $numDeviceTypeDefines_s  = 0;
      my $numDevices_s = keys(%{$devices_ph});

      if ($numDevices_s > 0)
      {
        $codeDeviceTypeDefines_s = CreateDefine( "RBA_IOSIGRTC_NUM_DEVICES", $numDevices_s);

        $codeDeviceTypeDefines_s .= "\n".
                                    "// Device types\n";
        # Loop over all devices
        foreach my $nameDevice_s (sort(keys(%{$devices_ph})))
        {
          # Create the define that holds the device type number for this device
          $codeDeviceTypeDefines_s .= CreateDefine( "RBA_IOSIGRTC_CFG_DEVICE_TYPE_".uc($nameDevice_s),
                                                    $numDeviceTypeDefines_s);
          $numDeviceTypeDefines_s += 1;
        }
      }
      # Insert the generated defines into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_DEVICE_TYPES\/>\n/$codeDeviceTypeDefines_s/;
    }
    else
    {
      # Replace the content of the template with just one line for the switch to deactivate the module's code
      $contentsGenFile_s  =  "#ifndef RBA_IOSIGRTC_CFG_H\n"
                            ."#define RBA_IOSIGRTC_CFG_H\n\n";
      $contentsGenFile_s .= CreateDefine( "RBA_IOSIGRTC_CFG_MODULE_ACTIVE", 'STD_OFF' );
      $contentsGenFile_s .= "\n#endif\n";
    }
  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgPrvH: Generates the private pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgPrvH
{
  # Store supplied information
  my $nameAction_s       = $_[0];
  my $dirSource_s        = $_[1];
  my $dirDestination_s   = $_[2];
  my $config_ph          = $_[3];
  my $nameTemplateFile_s = 'rba_IoSigRtc_Cfg_Prv.ht';
  my $nameGenFile_s      = 'rba_IoSigRtc_Cfg_Prv.h';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigRtc', $dirSource_s.$nameTemplateFile_s);

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    # Make sure the generated file is empty
    $contentsGenFile_s = "\n";
  }
  else # There is configuration data
  {
    my $signalIDs_ph = $config_ph->{'SignalIDs'};
    # Calculate number of signals (based on the number of signal IDs)
    my $numberOfSignals_s = keys(%{$signalIDs_ph});

    if ($numberOfSignals_s > 0)
    {
      my $devices_ph    = $config_ph->{'Devices'};
      my $configSets_ph = $config_ph->{'ConfigSet'};

      # Fill out the RBA_IOSIGRTC_CFG_DEVICES setting
      my $codeDevicesArray_s = '';

      # Check if any devices are connected to rba_IoSigRtc
      if (keys(%{$devices_ph}) > 0)
      {
        $codeDevicesArray_s =  "// Array of device configurations\n"
                              ."extern const rba_IoSigRtc_DeviceConfig_tst "
                              ."rba_IoSigRtc_DeviceConfig_acst [RBA_IOSIGRTC_NUM_DEVICES];\n";
      }
      # Insert the generated code into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_DEVICES\/>\n/$codeDevicesArray_s/;

      # Fill out the RBA_IOSIGRTC_CFG_PB_DATA_SETS setting
      my $codePbDataSets_s = '';

      # Calculate number of post build data sets
      my $numberOfPbDataSets_s = keys(%{$configSets_ph});

      if($numberOfPbDataSets_s > 0)
      {
        # Create declaration of RAM array of post build data sets
        # Note: This array must not be created when no pb data sets are configured
        #       because some compilers have issues with arrays of the size 0!
        # ToDo Find algorithm to calculate optimal size of this RAM array
        $codePbDataSets_s = "// Declaration of array with all post-build configuration sets\n"
                           ."extern const rba_IoSigRtc_PBConfig_tst "
                           ."rba_IoSigRtc_Prv_ConfigSets_acst [RBA_IOSIGRTC_NUM_DATASETS];\n";
      }
      # Insert the generated code into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_PB_DATA_SETS\/>\n/$codePbDataSets_s/;

      # Fill out the RBA_IOSIGRTC_CFG_COUNTER_DIAG setting
      my $codeCounterDiag_s = '';

      # Create declaration of RAM array of counter diagnosis states
      # Note: This array must not be created when no signals are configured
      #       because some compilers have issues with arrays of the size 0!
      # ToDo Find algorithm to calculate optimal size of this RAM array
      $codeCounterDiag_s = "// Declaration of array for counter diagnosis variables\n".
                           "extern rba_IoSigRtc_CounterDiag_tst ".
                           "rba_IoSigRtc_CounterDiag_ast [RBA_IOSIGRTC_NUM_SIGNALS];\n";
      # Create declaration of RAM array with startvalues of stopcounter
      # This array is needed to store the correct startvalue of the stopcounter, to restore it after bitflip diagnosis.
      $codeCounterDiag_s .=   "// Declaration of array to store startvalue of stopcounter\n"
                            . "extern rba_IoSigRtc_StcStartValues_tst rba_IoSigRtc_StcStartValues_ast"
                            . " [RBA_IOSIGRTC_NUM_SIGNALS];\n";

      # Insert the generated code into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_COUNTER_DIAG\/>\n/$codeCounterDiag_s/;
    }
    else
    {
      # Make sure the generated file is empty
      $contentsGenFile_s = "\n";
    }

  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
  # Store supplied information
  my $nameAction_s       = $_[0];
  my $dirSource_s        = $_[1];
  my $dirDestination_s   = $_[2];
  my $config_ph          = $_[3];
  my $nameTemplateFile_s = 'rba_IoSigRtc_Cfg.ct';
  my $nameGenFile_s      = 'rba_IoSigRtc_Cfg.c';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigRtc', $dirSource_s . $nameTemplateFile_s);

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    # Make sure the generated file is empty
    $contentsGenFile_s = "\n";
  }
  else # There is configuration data
  {
    my $signalIDs_ph = $config_ph->{'SignalIDs'};

    # Calculate number of signals (based on the number of signal IDs)
    my $numberOfSignals_s = keys(%{$signalIDs_ph});

    if ( $numberOfSignals_s > 0 )
    {
      my $general_ph   = $config_ph->{'General'};
      my $devices_ph   = $config_ph->{'Devices'};
      my $returnError_s   = '';
      my $returnError_ps  = \$returnError_s;

      # Fill out the RBA_IOSIGRTC_NEEDED_INCLUDES section
      my $includes_s = '';
      foreach my $nameDevice_s (sort(keys(%{$devices_ph})))
      {
          # Get the name of the device driver module
          my $deviceCompName_s = GetDeviceParameter($nameAction_s,
                                                    $devices_ph,
                                                    $nameDevice_s,
                                                    'rba_IoSigRtc_DeviceCompName',
                                                    $returnError_ps);

          # Get the name of the header file of the device driver module
          my $nameHeaderFile_s = GetDeviceParameter($nameAction_s,
                                                    $devices_ph,
                                                    $nameDevice_s,
                                                    'rba_IoSigRtc_DeviceHeader',
                                                    $returnError_ps);

          # Add include for the module header of this device driver module
          $includes_s .= CreateInclude($nameHeaderFile_s, $deviceCompName_s);
      }

      # Insert the generated includes into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_NEEDED_INCLUDES\/>\n/$includes_s/;

      # Fill out the RBA_IOSIGRTC_CFG_DEVICE_LIST setting
      # Create the array of device interface pointers for one device
      my $codeDeviceList_s = "// Array of device configurations\n".
                             "const rba_IoSigRtc_DeviceConfig_tst rba_IoSigRtc_DeviceConfig_acst ["
                             .keys(%{$devices_ph})."] =\n".
                             "{\n";
      foreach my $nameDevice_s (sort(keys(%{$devices_ph})))
      {
        $codeDeviceList_s .= "    {\n".
                             "        // Device interfaces for ".$nameDevice_s."\n";
        # ToDo uncomment once calendar and clock API are supported
        #        my $deviceDescriptor_s = GetDeviceParameter($nameAction_s,
        #                                                    $devices_ph,
        #                                                    $nameDevice_s,
        #                                                    'rba_IoSigRtc_DeviceDescNameCalendarApi',
        #                                                    $returnError_ps);
        #        $codeDeviceList_s .= "        &".$deviceDescriptor_s.",\n";
        #
        #        $deviceDescriptor_s = GetDeviceParameter($nameAction_s,
        #                                                 $devices_ph,
        #                                                 $nameDevice_s,
        #                                                 'rba_IoSigRtc_DeviceDescNameClockApi',
        #                                                 $returnError_ps);
        #        $codeDeviceList_s .= "        &".$deviceDescriptor_s.",\n";

        my $deviceDescriptor_s = GetDeviceParameter($nameAction_s,
                                                    $devices_ph,
                                                    $nameDevice_s,
                                                    'rba_IoSigRtc_DeviceDescNameCounterApi',
                                                    $returnError_ps);
        $codeDeviceList_s .= "        &".$deviceDescriptor_s."\n";
        $codeDeviceList_s .= "    },\n";
      }
      $codeDeviceList_s =~ s/,$//; # Delete last comma
      $codeDeviceList_s .= "};\n";

      # Insert the generated code into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_DEVICE_LIST\/>\n/$codeDeviceList_s/;

      # Fill out the RBA_IOSIGRTC_CFG_COUNTER_DIAG setting
      my $codeCounterDiag_s = '';

      # Create definition of RAM array for counter diagnosis properties
      # Note: This array must not be created when no signals are configured
      #       because some compilers have issues with arrays of the size 0!
      $codeCounterDiag_s = "// Array for counter diagnosis variables\n".
                           "rba_IoSigRtc_CounterDiag_tst ".
                           "rba_IoSigRtc_CounterDiag_ast [RBA_IOSIGRTC_NUM_SIGNALS];\n";
      # Create definition of RAM array with startvalues of stopcounter
      # This array is needed to store the correct startvalue of the stopcounter, to restore it after bitflip diagnosis.
      $codeCounterDiag_s .=   "// Defintion of array to store startvalue of stopcounter\n"
                            . "rba_IoSigRtc_StcStartValues_tst rba_IoSigRtc_StcStartValues_ast"
                            . " [RBA_IOSIGRTC_NUM_SIGNALS];\n";

      # Insert the generated code into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_COUNTER_DIAG\/>\n/$codeCounterDiag_s/;

      # If $returnError_s is not empty this means one or more errors occurred. In this case we exit here and return the
      # collected error logs
      if ($returnError_s ne '')
      {
        conf_process::Exit("$returnError_s");
      }
    }
    else
    {
      # Make sure the generated file is empty
      $contentsGenFile_s = "\n";
    }
  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgH: Generates the post-build time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration data [IN]
# $_[4]: Reference to post-build data assignment list [IN]
# $_[5]: Reference to hash containing all names of all counter signals with diagnosis request
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgH
{
  # Store supplied information
  my $nameAction_s       = $_[0];
  my $dirSource_s        = $_[1];
  my $dirDestination_s   = $_[2];
  my $config_ph          = $_[3];
  my $ecucAssList_ph     = $_[4];
  my $confNvM_ph         = $_[5];
  my $nameTemplateFile_s = 'rba_IoSigRtc_PBcfg.ht';
  my $nameGenFile_s      = 'rba_IoSigRtc_PBcfg.h';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigRtc', $dirSource_s . $nameTemplateFile_s);

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    # Make sure the generated file is empty
    $contentsGenFile_s = "\n";
  }
  else # There is configuration data
  {
    my $signalIDs_ph = $config_ph->{'SignalIDs'};
    # Calculate number of signals (based on the number of signal IDs)
    my $numberOfSignals_s = keys(%{$signalIDs_ph});

    if ($numberOfSignals_s > 0)
    {
      my $codeDataSets_s         = '';
      my $reDefineDatasets_s     = '';
      my $dataSetDefines_s       = '';
      my $numPbDataSets_s        = '';
      my $configSets_ph          = $config_ph->{'ConfigSet'};
      my $returnError_s          = '';
      my $returnError_ps         = \$returnError_s;
      my $codeNvRamData_s        = '';

      #Fill out the RBA_IOSIGRTC_CFG_NUM_PB_DATA_SETS setting
      $numPbDataSets_s  = keys(%{$configSets_ph});
      $dataSetDefines_s = CreateDefine( "RBA_IOSIGRTC_NUM_DATASETS", $numPbDataSets_s);
      $dataSetDefines_s .= CreateDefine( "RBA_IOSIGRTC_NVM_BLOCKLENGTH", 1);
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_NUM_PB_DATA_SETS\/>\n/$dataSetDefines_s/;

      # Fill out the RBA_IOSIGRTC_CFG_DATA_SETS setting
      foreach my $nameConfigSet_s (sort(keys(%{$ecucAssList_ph})))
      {
        # Get the post build dataset's ID
        my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s, $nameConfigSet_s, $returnError_ps);
        # Create the extern declaration for the post-build dataset
        $codeDataSets_s .= "extern const rba_IoSigRtc_ConfigType rba_IoSigRtc_ConfigSet".$postBuildCfgID_s.";\n";
      }

      # Redefine postbuild set identifiers to fulfill AUTOSAR 4.2.1 naming pattern for init structures
      if ( 1 == keys(%{$ecucAssList_ph}) )
      {
        foreach my $nameConfigSet_s (sort(keys(%{$ecucAssList_ph})))
        {
          # Get the post build dataset's ID
          my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s, $nameConfigSet_s, $returnError_ps);

          # Redefine postbuild set identifier to fulfill AUTOSAR 4.2.1 naming pattern for init structures
          $reDefineDatasets_s = "#define rba_IoSigRtc_Config " . "rba_IoSigRtc_ConfigSet".$postBuildCfgID_s . "\n";
        }
      }
      else
      {
        foreach my $nameConfigSet_s (sort(keys(%{$ecucAssList_ph})))
        {
          # Get the post build dataset's ID
          my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s, $nameConfigSet_s, $returnError_ps);

          # Redefine postbuild set identifiers to fulfill AUTOSAR 4.2.1 naming pattern for init structures
          my $postBuildDefineNew_s = "rba_IoSigRtc_Config" . $postBuildCfgID_s;
          my $postBuildDefineOld_s = "rba_IoSigRtc_ConfigSet" . $postBuildCfgID_s;
          $reDefineDatasets_s .= CreateDefine($postBuildDefineNew_s,$postBuildDefineOld_s);
        }
      }

      # Fill out the RBA_IOSIGRTC_CFG_NVRAM_DATA section
      if ( !defined ($confNvM_ph) )
      {
        $codeNvRamData_s = "// No signals with diagnosis request configured.\n";
      }
      else
      {
        # Temp buffer for 8Bit NvM variables
        my $codeNvRamData8BitValues_s = '';

        $codeNvRamData_s .=  "#define  RBA_IOSIGRTC_START_SEC_POWER_ON_CLEARED_32\n"
                            ."#include RBA_IOSIGRTC_MEMMAP_H\n\n";

        foreach my $nameSignal_s (sort(keys(%{$confNvM_ph})))
        {
          $codeNvRamData_s           .=  "extern rba_IoSigRtc_StcProtRamStartValues_tu32 "
                                        ."rba_IoSigRtc_" . $nameSignal_s . "_ProtRam_Blk_u32;\n";
          $codeNvRamData8BitValues_s .=  "extern rba_IoSigRtc_StcNvRamStartValues_tu8 "
                                        ."rba_IoSigRtc_" . $nameSignal_s . "_NvM_RAM_Blk_u8;\n";
        }

        $codeNvRamData_s .=  "\n"
                            ."#define  RBA_IOSIGRTC_STOP_SEC_POWER_ON_CLEARED_32\n"
                            ."#include RBA_IOSIGRTC_MEMMAP_H\n\n";

        $codeNvRamData_s .=  "#define  RBA_IOSIGRTC_START_SEC_POWER_ON_CLEARED_8\n"
                            ."#include RBA_IOSIGRTC_MEMMAP_H\n\n";

        $codeNvRamData_s .= $codeNvRamData8BitValues_s;

        $codeNvRamData_s .=  "\n"
                            ."#define  RBA_IOSIGRTC_STOP_SEC_POWER_ON_CLEARED_8\n"
                            ."#include RBA_IOSIGRTC_MEMMAP_H\n\n";

        $codeNvRamData_s .=  "#define  RBA_IOSIGRTC_START_SEC_CONST_8\n"
                            ."#include RBA_IOSIGRTC_MEMMAP_H\n\n";
        $codeNvRamData_s .=  "// Declaration of ROM block for usage of NvM FirstInit-feature\n"
                            ."extern const rba_IoSigRtc_StcNvMFirstInitValue_tu8 rba_IoSigRtc_NvM_ROM_Blk_cu8;\n\n";
        $codeNvRamData_s .=  "#define  RBA_IOSIGRTC_STOP_SEC_CONST_8\n"
                            ."#include RBA_IOSIGRTC_MEMMAP_H\n\n";
      }

      # Insert generated NvM related declarations into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_NVRAM_DATA\/>\n/$codeNvRamData_s/;

      # Insert generated declarations into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_DATA_SETS\/>\n/$codeDataSets_s/;

      # Insert generated redefinitions into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_REDEFINE_CFG_DATA_SETS\/>\n/$reDefineDatasets_s/;

      # If $returnError_s is not empty this means one or more errors occurred. In this case we exit here and return the
      # collected error logs
      if ($returnError_s ne '')
      {
        conf_process::Exit("$returnError_s");
      }
    }
    else
    {
      # Make sure the generated file is empty
      $contentsGenFile_s = "\n";
    }

  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgC: Generates the post-build time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) configuration [IN]
# $_[4]: Reference to SubSetList which contains post-build mapping [IN]
# $_[5]: Reference to hash containing all names of all counter signals with diagnosis request
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgC
{
  # Store supplied information
  my $nameAction_s       = $_[0];
  my $dirSource_s        = $_[1];
  my $dirDestination_s   = $_[2];
  my $config_ph          = $_[3];
  my $ecucSubSetList_ph  = $_[4];
  my $confNvM_ph         = $_[5];# Pointer to hash that stores the name of all signals with diagnosis requested
                                 # in at least one of the post build configsets.
                                 # To be able to generate variables used by NvRam only once.
  my $nameTemplateFile_s = 'rba_IoSigRtc_PBcfg.ct';
  my $nameGenFile_s      = 'rba_IoSigRtc_PBcfg.c';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigRtc', $dirSource_s . $nameTemplateFile_s);

  # Check if the integrator has cleared the module configuration
  if ( !defined $config_ph )
  {
    # Make sure the generated file is empty
    $contentsGenFile_s = "\n";
  }
  else # There is configuration data
  {
    my $signalIDs_ph = $config_ph->{'SignalIDs'};
    # Calculate number of signals (based on the number of signal IDs)
    my $numberOfSignals_s = keys(%{$signalIDs_ph});

    if ($numberOfSignals_s > 0)
    {
      my $includes_s    = '';
      my $devices_ph    = $config_ph->{'Devices'};
      my $configSets_ph = $config_ph->{'ConfigSet'};
      my $returnError_s   = '';
      my $returnError_ps  = \$returnError_s;

      # Fill out the RBA_IOSIGRTC_NEEDED_INCLUDES section
      foreach my $nameDevice_s (sort(keys(%{$devices_ph})))
      {
        # Get the name of the device driver module
        my $deviceCompName_s = GetDeviceParameter($nameAction_s,
                                                  $devices_ph,
                                                  $nameDevice_s,
                                                  'rba_IoSigRtc_DeviceCompName',
                                                  $returnError_ps);

        # Get the name of the device driver module header
        my $nameHeaderFile_s = GetDeviceParameter($nameAction_s,
                                                  $devices_ph,
                                                  $nameDevice_s,
                                                  'rba_IoSigRtc_DeviceHeader',
                                                  $returnError_ps);

        # Get the C-code for header include and version check
        $includes_s .= CreateInclude($nameHeaderFile_s, $deviceCompName_s);
      }

      # Insert the generated includes into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_NEEDED_INCLUDES\/>\n/$includes_s/;

      my $signalsWithDiag_ph = undef; # pointer to hash that stores the name of all signals with diagnosis activated,
                                      # to be able to generate variables used by NvRam only once ( no matter on which
                                      #  postbuild dataset they have diagnosis activated)
      my $nameSignalArray_s        = 'NULL_PTR';
      my $nameNvRamArray_s         = 'NULL_PTR';
      my $deviceDescriptor_s       = 'NULL_PTR';
      my $codeSignalLists_s        = '';
      my $codeNvRamDataLists_s     = '';
      my $codeNvRamDataListsHead_s = '';
      my $codeNvRamData_s          = '';
      my $codePBcfg_s              = '';
      my $idNumPbDataSets_s        = 0;
      my $pbDataSetsArray_s        = '';

      # prepare array with pointers to all pb-datasets
      if (keys(%{$configSets_ph}) != 0)
      {
        $pbDataSetsArray_s = "// Array with all configured post build data sets\n" .
                             "const rba_IoSigRtc_PBConfig_tst rba_IoSigRtc_Prv_ConfigSets_acst" .
                             "[RBA_IOSIGRTC_NUM_DATASETS] =\n" .
                             "{\n";

        # Fill out the RBA_IOSIGRTC_CFG_DATA_SETS and RBA_IOSIGRTC_CFG_SIGNAL_LISTS section
        foreach my $nameConfigSet_s (sort(keys(%{$configSets_ph})))
        {
          # Get the post build dataset's ID
          my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s,
                                                         $nameConfigSet_s,
                                                         $returnError_ps);

          # Extract the hash containing the parameters of this post-build configuration
          my $configSet_ph = $configSets_ph->{$nameConfigSet_s};

          # Extract the hash containing the signals
          my $signalsCounter_ph = $configSet_ph->{'rba_IoSigRtc_SignalsCounter'};

          # Build the name of the signal array
          $nameSignalArray_s = "rba_IoSigRtc_ConfigSet".$postBuildCfgID_s."_SignalDescs_acst";

          # Build the name of the NvRam array
          $nameNvRamArray_s = "rba_IoSigRtc_SignalNvRamData".$postBuildCfgID_s."_acst";

          # Build the C code for the signal array
          $codeSignalLists_s .=  "// Array of descriptors for all signals used in data set \"$nameConfigSet_s\"\n" .
                                 "static const rba_IoSigRtc_SignalConfig_tst ".$nameSignalArray_s
                                ."[RBA_IOSIGRTC_NUM_SIGNALS] =\n" .
                                 "{\n";

          $codeNvRamDataLists_s = '';

          my $countSignalsWithDiag_s = 0;

          # Loop over all signals in this post-build configuration
          foreach my $nameSignal_s (sort(keys(%{$signalsCounter_ph})))
          {
            my $deviceType_s    = GetDeviceType($nameAction_s,
                                                $signalsCounter_ph->{$nameSignal_s}
                                                                  ->{'rba_IoSigRtc_ConnectedTo'});

            $deviceDescriptor_s = "&" . GetDeviceParameter($nameAction_s,
                                                           $devices_ph,
                                                           $deviceType_s,
                                                           'rba_IoSigRtc_DeviceDescNameCounterApi',
                                                           $returnError_ps);

            my $deviceCompName_s = GetDeviceParameter($nameAction_s,
                                                      $devices_ph,
                                                      $deviceType_s,
                                                      'rba_IoSigRtc_DeviceCompName',
                                                      $returnError_ps);

            # Get the resolution (step width) of the counter signal
            my $reqResolution_s = $signalsCounter_ph->{$nameSignal_s}{'rba_IoSigRtc_ReqResolution'};
            # Get the required accuracy of the counter signal
            my $reqAccuracy_s   = $signalsCounter_ph->{$nameSignal_s}{'rba_IoSigRtc_ReqAccuracy'};

            # Check if the diagnosis shall be enabled for this counter signal
            my $useDiag_s            = 'FALSE';
            my $timeDiagBitFlip_s    = 0;
            my $reqRange_s           = 0;
            my $tiCounterDev_s       = 0;
            my $nrCounterStepsAcc_s  = 0;
            my $idDemEvent_s         = "RBA_IOSIGRTC_CONF_NO_DEM_EVENT";
            my $idSignalNvRamId_s    = 0xFF;

            $reqRange_s = $signalsCounter_ph->{$nameSignal_s}{'rba_IoSigRtc_ReqRange'};

            if (1 == conf_process::GetBoolean($signalsCounter_ph->{$nameSignal_s}{'rba_IoSigRtc_Diag'}))
            {
              $useDiag_s = 'TRUE';

              $idSignalNvRamId_s = $countSignalsWithDiag_s;
              $countSignalsWithDiag_s++;

              if( ($reqResolution_s == 0) || ($reqAccuracy_s == 0) )
              {
                $returnError_s .= "ERROR ($nameAction_s): ".
                                "The required resolution or the required accuracy for counter \"$nameSignal_s\" ".
                                "are not allowed to be zero!\n";
              }
              else
              {
                # Minimum diagnosis interval is 1second = 1000ms. Counter with smaller resolutions are not checked
                # each counter step.
                my $tiDiagMinAccIntervalMs_s = 1000;
                # Requested accuracies smaller 5% can lead to problems due to measurement errors up to 20ms during
                # diagnosis. For small requested accuracies a multiplier for the diagnosis time is needed.
                my $possibleAccWithoutMultiplier_s = 5;

                # Determine the value for the bit flip diagnosis of this counter signal
                # Note:    The counter value for the bitflip diagnosis needs to be a number where all used bits
                #          of the counter flip when it decrements by one step. rba_IoSigRtc does not know the
                #          range of the counter hardware. But it knows the range which the caller of rba_IoSigRtc's
                #          counter signal requires. And only the bits needed to cover that range must be tested.
                #          Therefore we must determine the highest bit (MSB) needed to cover the required range.
                #          The value for bitflip diagnosis is simply the binary number with only the MSB set.
                # Example: required range = 8640000 counter steps  = 0000 0000 1000 0011 1101 0110 0000 0000
                #          MSB position   = 23
                #          bitflip value  = 2^23 = 8.388.608 = 0000 0000 1000 0000 0000 0000 0000 0000
                # reqRange has unit [s]. First convert range to counter steps
                # reqRange [countersteps] = (reqRange * 1000)[ms] / reqResolution [ms]
                my $range_s = ($reqRange_s * 1000) / $reqResolution_s;
                my $posMsb_s = -1;
                while ($range_s > 0)
                {
                  $range_s = $range_s >> 1;
                  $posMsb_s++;
                }
                $timeDiagBitFlip_s = 2 ** $posMsb_s;

                # $tiCounterDev_u32 is allowed deviation of the counter per counter step
                # e.g.: - Allowed accuracy: 5%
                #       - Allowed deviation per counter step = tiRes_u32 * 0,05 = (tiRes_u32 * 5) / 100
                # Note: - ceil() function rounds value up to next higher integer value
                $tiCounterDev_s  = ceil( ($reqResolution_s * $reqAccuracy_s) / 100 );

                # If the resolution of the counter is smaller than 1000ms the measurement error of the internal counter
                # diagnosis grows too big in comparison to allowed accuracy. Thus for small resolutions and/or for small
                # allowed accuracy deviations (smaller 5% ) it is necessary to enlarge the time between two accuracy
                # checks. This ensures that the possible measurement error is always smaller than the allowed deviation.
                # Therefore compute number of counter steps between two accuracy checks (nrCounterStepsAcc_s).
                # Note: With internal counter diagnosis running in a 10ms task, the max. measurement error is ~20ms
                if ( $reqResolution_s > 1000 )
                {
                  # Counter steps between two accuracy checks = ceil ( (1000/resolution) * (5/accuracy) )
                  # Example: Counter with resolution 2000ms and required accuracy of 2%
                  #          Counter steps between two accuracy checks = ceil ( 1000/2000 * 5/2) = ceil (5000/4000) = 2
                  #          Time between two accuracy checks = 2 * 2000ms = 4000ms
                  $nrCounterStepsAcc_s = ceil( ($tiDiagMinAccIntervalMs_s/$reqResolution_s) *
                                                                ($possibleAccWithoutMultiplier_s/$reqAccuracy_s) );
                }
                else
                {
                  # For counters with resolutions of 1000ms and smaller it is ensured, that the minimal diagnosis
                  # interval is at least 1 second, to ensure the measurement error is kept small enough in all possible
                  # cases. This is done by splitting up the formula from above.
                  # Example: Counter with resolution 100ms and required accuracy of 10%
                  #          1) With formula from if-branch above:
                  #             nrCounterStepsAcc_s = ceil ( 1000/100 * 5/10) = ceil (5000/1000) = 5
                  #             --> time between two accuracy checks = 5 * 100ms = 500ms
                  #          2) With formula for resolutions of <=1000ms
                  #             Step 1: nrCounterStepsAcc_s = ceil (1000/100) = 10
                  #             Step 2: nrCounterStepsAcc_s =  10 * ceil (5/10) = 10 * 1 = 10
                  #             Time between two accuracy checks = 10 * 100ms = 1000ms
                  $nrCounterStepsAcc_s =  ceil ( $tiDiagMinAccIntervalMs_s / $reqResolution_s );
                  $nrCounterStepsAcc_s = ( ceil($possibleAccWithoutMultiplier_s/$reqAccuracy_s) * $nrCounterStepsAcc_s );
                }
              }
              # Calculate the name of the hash define that provides the Dem event ID for this signal
              $idDemEvent_s = 'DemConf_DemEventParameter_rba_IoSigRtc_'.$nameSignal_s;

              # Fill out NvRam array for this signal
              $codeNvRamDataLists_s .= "    {\n" .
                                       "         // Signal " . $nameSignal_s . "\n" .
                                       "         &rba_IoSigRtc_" . $nameSignal_s . "_ProtRam_Blk_u32,\n" .
                                       "         &rba_IoSigRtc_" . $nameSignal_s . "_NvM_RAM_Blk_u8,\n" .
                                       "         NvMConf_NvMBlockDescriptor_rba_IoSigRtc_" . $nameSignal_s . "_Blk,\n" .
                                       "    },\n";
            }

            # Create the name of the define that provides this counter signal's ID
            my $nameSignalId_s = $deviceCompName_s.'Conf_'.$deviceCompName_s.'_SignalRtc_'.$nameSignal_s;

            $codeSignalLists_s .= "    {\n" .
                                  "        // Signal " . $nameSignal_s . "\n" .
                                  "        " . $reqResolution_s . "u,\n" .
                                  "        " . $reqRange_s . "u,\n" .
                                  "        " . sprintf( "0x%08X", $timeDiagBitFlip_s ) . "u,\n" .
                                  "        " . "MCU_RB_MS_TO_TIM3TICKS($tiCounterDev_s)" . ",\n" .
                                  "        " . $idDemEvent_s . ",\n" .
                                  "        " . $nameSignalId_s . ",\n" .
                                  "        " . $nrCounterStepsAcc_s . ",\n" .
                                  "        RBA_IOSIGRTC_CFG_DEVICE_TYPE_".uc($deviceType_s).",\n".
                                  "        " . $useDiag_s . ",\n" .
                                  "        " . $idSignalNvRamId_s . "\n" .
                                  "    },\n";
          } # End loop over all signals

          if ($countSignalsWithDiag_s > 0 )
          {
            $codeNvRamDataLists_s =~ s/,$//; # Delete last comma
            $codeNvRamDataLists_s .= "};\n" .
                                     "\n";

            # Build the Header for the the NvRam array
            $codeNvRamDataListsHead_s .=  "// Array of descriptors for NvRam data in data set \"$nameConfigSet_s\"\n" .
                                          "static const rba_IoSigRtc_SignalNvRamData_tst ".$nameNvRamArray_s
                                         ."[" . $countSignalsWithDiag_s . "] =\n" .
                                          "{\n" . $codeNvRamDataLists_s;

            $pbDataSetsArray_s .= "    {\n" .
                                  "        &" . $nameSignalArray_s ."[0],\n" .
                                  "        &" . $nameNvRamArray_s . "[0]\n" .
                                  "    },\n";
          }
          else
          {
            $pbDataSetsArray_s .= "    {\n" .
                                  "        &" . $nameSignalArray_s ."[0],\n" .
                                  "         NULL_PTR // No signals with diagnosis configured. No NvM needed.\n" .
                                  "    },\n";
          }

          $codeSignalLists_s =~ s/,$//; # Delete last comma
          $codeSignalLists_s .= "};\n" .
                                "\n";

          # Build the C code for the post-build config set
          $codePBcfg_s .= "// Index of data set \"$nameConfigSet_s\"\n";
          $codePBcfg_s .= sprintf("%-65s = $idNumPbDataSets_s;\n",
                                  'const rba_IoSigRtc_ConfigType rba_IoSigRtc_ConfigSet'.$postBuildCfgID_s);

          # Check if there exist post-build config sets that are equal to the current one and "map"
          # them to the same post-build config id.
          if(exists $ecucSubSetList_ph ->{$nameConfigSet_s})
          {
            foreach my $currSubSet_s (sort (@{$ecucSubSetList_ph ->{$nameConfigSet_s}}))
            {
              # Get the post build dataset's ID
              $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s,
                                                          $currSubSet_s,
                                                          $returnError_ps);

              $codePBcfg_s .= "// Index of data set \"$currSubSet_s\"\n";
              $codePBcfg_s .= sprintf("%-65s = $idNumPbDataSets_s;\n",
                                  'const rba_IoSigRtc_ConfigType rba_IoSigRtc_ConfigSet'.$postBuildCfgID_s);
            }
          }

          # Increment counter variable for post-build data sets
          $idNumPbDataSets_s++;

        } # End loop over all post-build datasets

        # Create Definitions of NvM blocks for all signals with diagnosis requested.
        if ( !defined ($confNvM_ph) )
        {
          $codeNvRamData_s          = "";
          $codeNvRamDataListsHead_s = "";
        }
        else
        {

          # Temp buffer for 8Bit NvM variables
          my $codeNvRamData8BitValues_s = '';

          $codeNvRamData_s .=  "#define  RBA_IOSIGRTC_START_SEC_POWER_ON_CLEARED_32\n"
                              ."#include RBA_IOSIGRTC_MEMMAP_H\n\n";

          foreach my $nameSignal_s (sort(keys(%{$confNvM_ph})))
          {
            $codeNvRamData_s           .=  "rba_IoSigRtc_StcProtRamStartValues_tu32 "
                                          ."rba_IoSigRtc_" . $nameSignal_s . "_ProtRam_Blk_u32;\n";
            $codeNvRamData8BitValues_s .=  "rba_IoSigRtc_StcNvRamStartValues_tu8 "
                                          ."rba_IoSigRtc_" . $nameSignal_s . "_NvM_RAM_Blk_u8;\n";
          }

          $codeNvRamData_s .=  "\n"
                              ."#define  RBA_IOSIGRTC_STOP_SEC_POWER_ON_CLEARED_32\n"
                              ."#include RBA_IOSIGRTC_MEMMAP_H\n\n";

          $codeNvRamData_s .=  "#define  RBA_IOSIGRTC_START_SEC_POWER_ON_CLEARED_8\n"
                              ."#include RBA_IOSIGRTC_MEMMAP_H\n\n";

          $codeNvRamData_s .= $codeNvRamData8BitValues_s;

          $codeNvRamData_s .=  "\n"
                              ."#define  RBA_IOSIGRTC_STOP_SEC_POWER_ON_CLEARED_8\n"
                              ."#include RBA_IOSIGRTC_MEMMAP_H\n\n";

          $codeNvRamData_s .=  "#define  RBA_IOSIGRTC_START_SEC_CONST_8\n"
                              ."#include RBA_IOSIGRTC_MEMMAP_H\n\n";
          $codeNvRamData_s .=  "// Definition of ROM block for usage of NvM FirstInit-feature\n"
                              ."const rba_IoSigRtc_StcNvMFirstInitValue_tu8 rba_IoSigRtc_NvM_ROM_Blk_cu8 = 0xFF;\n\n";
          $codeNvRamData_s .=  "#define  RBA_IOSIGRTC_STOP_SEC_CONST_8\n"
                              ."#include RBA_IOSIGRTC_MEMMAP_H\n\n";
        }

        $pbDataSetsArray_s =~ s/,$//; # Delete last comma
        $pbDataSetsArray_s .= "};\n" .
                              "\n";

        $pbDataSetsArray_s .= $codePBcfg_s;
      } # End if (keys(%{$configSets_ph}) != 0)

      # Insert the generated NvRam data into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_NVRAM_DATA\/>\n/$codeNvRamData_s/;

      # Insert the generated signal lists into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_SIGNAL_LISTS\/>\n/$codeSignalLists_s/;

      # Insert the generated NvRam data lists into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_NVRAM_DATA_LISTS\/>\n/$codeNvRamDataListsHead_s/;

      # Insert the generated post-build structures into template
      $contentsGenFile_s =~ s/<\/RBA_IOSIGRTC_CFG_DATA_SETS\/>\n/$pbDataSetsArray_s/;

      # If $returnError_s is not empty this means one or more errors occurred. In this case we exit here and return the
      # collected error logs
      if ($returnError_s ne '')
      {
        conf_process::Exit("$returnError_s");
      }
    } # End if ($numberOfSignals_s > 0)
    else
    {
      # Make sure the generated file is empty
      $contentsGenFile_s = "\n";
    }
  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it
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
  my $returnError_s   = '';
  my %result_h;

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoSigRtc_General'};
  if (!defined($ecucGeneral_ph))
  {
    conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
  }

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoSigRtc_DevErrorDetect'};
  if (!defined($ecucDevErrorDetect_ph))
  {
    $returnError_s .= "ERROR ($nameAction_s): No development error detection setting found!\n";
  }
  else
  {
    $result_h{'rba_IoSigRtc_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );
  }

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoSigRtc_VersionInfoApi'};
  if (!defined($ecucVersionInfoApi_ph))
  {
    $returnError_s .= "ERROR ($nameAction_s): No version info API setting found!\n";
  }
  else
  {
    $result_h{'rba_IoSigRtc_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'} );
  }

  # If $returnError_s is not empty this means one or more errors occurred. In this case we exit here and return the
  # collected error logs
  if ($returnError_s ne '')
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
# $_[2]: Reference to SubSetList which contains post-build mapping [IN]
#
# Returns:
# - Hash containing all configured signals
# - Hash containing the signal IDs
#----------------------------------------------------------------------------------------------------------------------
sub GetConfigSet
{
  # Store supplied information
  my $nameAction_s      = $_[0];
  my $ecuc_ph           = $_[1];
  my $ecucSubSetList_ph = $_[2];
  my %resultSignalIDs_h;
  my %result_h;
  my $returnError_s   = '';
  my $returnError_ps  = \$returnError_s;

  # Get post-build datasets from ECUC values
  my $ecucConfigSet_pa = $ecuc_ph->{'rba_IoSigRtc_ConfigSet'};

  # Check if at least one post-build configuration is defined
  if (!defined($ecucConfigSet_pa))
  {
    conf_process::Exit("ERROR ($nameAction_s): No post-build configuration found in ECU configuration parameters!");
  }

  # Introduce hash that is going to store all Customer-specific signal names in relation to the short name of the
  # corresponding signal
  my %custSpecName_h;
  my $isFirstDataSet_s = 1;

  # Loop over all available PostBuild configurations (in alphabetic order of their short names)
  foreach my $ecucPostBuildConfig_ph (sort{ $a->{'rba_IoSigRtc_ConfigSet__KEY'}{'content'}
                                            cmp
                                            $b->{'rba_IoSigRtc_ConfigSet__KEY'}{'content'}
                                           }(@{$ecucConfigSet_pa}))
  {
    my $ecucPbCfg_ShortName_s = $ecucPostBuildConfig_ph->{'rba_IoSigRtc_ConfigSet__KEY'}{'content'};

    if (    ( "rba_IoSigRtc_Forward" eq $nameAction_s )
         || ( "rba_IoSigRtc_Prepare" eq $nameAction_s )
         || ( defined ($ecucSubSetList_ph->{$ecucPbCfg_ShortName_s}) ) )
    {
      my %signals_h;
      # Check if this PostBuild configuration contains any signals
      if(defined($ecucPostBuildConfig_ph->{'rba_IoSigRtc_SignalCounter'}))
      {
        # Loop over all available signal configurations
        # Note: The sort is in place for the sake of good coding style
        foreach my $ecucSignal_ph (sort(@{$ecucPostBuildConfig_ph->{'rba_IoSigRtc_SignalCounter'}}))
        {
          # Extract the mandatory parameters from the signal configuration
          my $ecucSignal_ShortName_s   = $ecucSignal_ph->{'rba_IoSigRtc_SignalCounter__KEY'}{'content'};
          if (!defined ($ecucSignal_ShortName_s))
          {
            conf_process::Exit("ERROR ($nameAction_s): Shortname not defined!\n");
          }
          my $ecucSignal_ConnectedTo_s = $ecucSignal_ph->{'rba_IoSigRtc_ConnectedTo'}{'content'};
          my $deviceType_s;
          if (defined ($ecucSignal_ConnectedTo_s))
          {
            # Validate the ConnectedTo parameter by extracting the device type from it.
            $deviceType_s = GetDeviceType($nameAction_s, $ecucSignal_ConnectedTo_s);
          }
          else
          {
            $returnError_s .=  "ERROR ($nameAction_s): ConnectedTo parameter for signal "
                             . $ecucSignal_ShortName_s . " not defined!\n";
          }

          # Extract the Diagnosis parameter
          my $ecucSignal_Diag_s = $ecucSignal_ph->{'rba_IoSigRtc_Diag'};
          if (defined($ecucSignal_Diag_s))
          {
            $ecucSignal_Diag_s = conf_process::GetBoolean( $ecucSignal_ph->{'rba_IoSigRtc_Diag'}{'content'} );
          }
          else
          {
            $returnError_s .=  "ERROR ($nameAction_s): Diagnosis parameter for signal "
                             . $ecucSignal_ShortName_s . " not defined!\n";
          }

          # Extract the ECU Off-time parameter
          my $ecucSignal_EcuOffTimeMeas_s = $ecucSignal_ph->{'rba_IoSigRtc_EcuOffTimeMeas'};
          if (defined($ecucSignal_EcuOffTimeMeas_s))
          {
            $ecucSignal_EcuOffTimeMeas_s = conf_process::GetBoolean( $ecucSignal_ph->
                                                                    {'rba_IoSigRtc_EcuOffTimeMeas'}{'content'} );
          }
          else
          {
            $returnError_s .=  "ERROR ($nameAction_s): EcuOffTimeMeas parameter for signal "
                              . $ecucSignal_ShortName_s . " not defined!\n";
          }

          my $ecucSignal_EcuSwitchOff_s = $ecucSignal_ph->{'rba_IoSigRtc_EcuSwitchOff'};
          if (defined($ecucSignal_EcuSwitchOff_s))
          {
            $ecucSignal_EcuSwitchOff_s = conf_process::GetBoolean( $ecucSignal_ph->
                                                                  {'rba_IoSigRtc_EcuSwitchOff'}{'content'} );
          }
          else
          {
            $returnError_s .=  "ERROR ($nameAction_s): EcuSwitchOff parameter for signal "
                              . $ecucSignal_ShortName_s . " not defined!\n";
          }

          my $ecucSignal_EcuWakeUp_s = $ecucSignal_ph->{'rba_IoSigRtc_EcuWakeUp'};
          if (defined($ecucSignal_EcuWakeUp_s))
          {
            $ecucSignal_EcuWakeUp_s = conf_process::GetBoolean( $ecucSignal_ph->
                                                               {'rba_IoSigRtc_EcuWakeUp'}{'content'} );
          }
          else
          {
            $returnError_s .=  "ERROR ($nameAction_s): EcuWakeUp parameter for signal "
                              . $ecucSignal_ShortName_s . " not defined!\n";
          }

          my $ecucSignal_FreeRunngTimr_s = $ecucSignal_ph->{'rba_IoSigRtc_FreeRunng'};
          if (defined($ecucSignal_FreeRunngTimr_s))
          {
            $ecucSignal_FreeRunngTimr_s = conf_process::GetBoolean( $ecucSignal_ph->
                                                                   {'rba_IoSigRtc_FreeRunng'}{'content'} );
          }
          else
          {
            $returnError_s .=  "ERROR ($nameAction_s): FreeRunngTimr parameter for signal "
                              . $ecucSignal_ShortName_s . " not defined!\n";
          }

          my $ecucSignal_ReqAccuracy_s   = $ecucSignal_ph->{'rba_IoSigRtc_ReqAccuracy'}{'content'};
          if (!defined ($ecucSignal_ReqAccuracy_s))
          {
            $returnError_s .=  "ERROR ($nameAction_s): ReqAccuracy parameter for signal "
                              . $ecucSignal_ShortName_s . " not defined!\n";
          }
          my $ecucSignal_ReqRange_s      = $ecucSignal_ph->{'rba_IoSigRtc_ReqRange'}{'content'};
          if (!defined ($ecucSignal_ReqRange_s))
          {
            $returnError_s .=  "ERROR ($nameAction_s): ReqRange parameter for signal "
                              . $ecucSignal_ShortName_s . " not defined!\n";
          }
          my $ecucSignal_ReqResolution_s = $ecucSignal_ph->{'rba_IoSigRtc_ReqResolution'}{'content'};
          if (!defined ($ecucSignal_ReqResolution_s))
          {
            $returnError_s .=  "ERROR ($nameAction_s): ReqResolution parameter for signal "
                              . $ecucSignal_ShortName_s . " not defined!\n";
          }

          # Add mandatory parameters to the signal hash
          $signals_h{$ecucSignal_ShortName_s} =
          {
            'rba_IoSigRtc_ConnectedTo'    => $ecucSignal_ConnectedTo_s,
            'rba_IoSigRtc_Diag'           => $ecucSignal_Diag_s,
            'rba_IoSigRtc_EcuOffTimeMeas' => $ecucSignal_EcuOffTimeMeas_s,
            'rba_IoSigRtc_EcuSwitchOff'   => $ecucSignal_EcuSwitchOff_s,
            'rba_IoSigRtc_EcuWakeUp'      => $ecucSignal_EcuWakeUp_s,
            'rba_IoSigRtc_FreeRunng'      => $ecucSignal_FreeRunngTimr_s,
            'rba_IoSigRtc_ReqAccuracy'    => $ecucSignal_ReqAccuracy_s,
            'rba_IoSigRtc_ReqRange'       => $ecucSignal_ReqRange_s,
            'rba_IoSigRtc_ReqResolution'  => $ecucSignal_ReqResolution_s,
          };

          # After handling the mandatory parameters of the signal, now handle optional parameters:

          # If existing: Extract the dynamical DemEvent creation parameter
          my $ecucSignal_DynDemCreation_s = $ecucSignal_ph->{'rba_IoSigRtc_DynCreateDemEvent'};
          if (defined($ecucSignal_DynDemCreation_s))
          {
            $ecucSignal_DynDemCreation_s = $ecucSignal_ph->{'rba_IoSigRtc_DynCreateDemEvent'}{'content'};
            $signals_h{$ecucSignal_ShortName_s}{'rba_IoSigRtc_DynCreateDemEvent'} = $ecucSignal_DynDemCreation_s;
          }

          # If existing: Extract Customer-specific signal name
          my $ecucSignal_CustSpecName_s = $ecucSignal_ph->{'rba_IoSigRtc_CustSpecName'}{'content'};
          if(!defined $ecucSignal_CustSpecName_s)
          {
            # If no Customer-specific name is defined, it needs to be ensured, that no other post build dataset defined
            # a Customer-specific name for this signal.
            if (defined $custSpecName_h{$ecucSignal_ShortName_s})
            {
              $returnError_s .=  "ERROR ($nameAction_s): The Customer-specific name for signal "
                                .$ecucSignal_ShortName_s . " is not defined in dataset " .$ecucPbCfg_ShortName_s . "!\n";
            }
          }
          # The current dataset has defined a Customer-specific name.
          else
          {
            # Ensure that this name is existing for every post build dataset
            if (defined $custSpecName_h{$ecucSignal_ShortName_s})
            {
              if ( $custSpecName_h{$ecucSignal_ShortName_s} ne $ecucSignal_CustSpecName_s )
              {
                $returnError_s .= "ERROR ($nameAction_s): The Customer-specific name for signal "
                                 .$ecucSignal_ShortName_s . " is not the same for every post build dataset!\n";
              }
              # Add Customer-specific name to signal hash
              $signals_h{$ecucSignal_ShortName_s}{'rba_IoSigRtc_CustSpecName'} = $ecucSignal_CustSpecName_s;
            }
            else
            {
              # If a Customer-specific name is defined, but not yet registered in the %custSpecName_h, this must be the
              # first post build dataset --> store in %custSpecName_h to later able to ensure the Customer-specific name
              # is the same for every dataset
              if ( 1 == $isFirstDataSet_s )
              {
                $custSpecName_h{$ecucSignal_ShortName_s} = $ecucSignal_CustSpecName_s;
                # Add Customer-specific name to signal hash
                $signals_h{$ecucSignal_ShortName_s}{'rba_IoSigRtc_CustSpecName'} = $ecucSignal_CustSpecName_s;
              }
              # If no Customer-specific name is defined yet, and it is not the first post build dataset --> error
              else
              {
                $returnError_s .= "ERROR ($nameAction_s): The Customer-specific name for signal "
                                  .$ecucSignal_ShortName_s . " is not defined in every post build dataset!\n";
              }
            }
          } # end if(!defined $ecucSignal_CustSpecName_s)

        } # "end" foreach my $ecucSignal_ph

        # Calculate the signal's ID
        foreach my $nameSignal_s (sort(keys(%signals_h)))
        {
          # Note: If a signal exists in multiple PostBuild configurations it shall always have the same signal ID.
          #       The signal ID is simply a consecutive number which can be used as index to an array of signals.
          if (!exists($resultSignalIDs_h{$nameSignal_s}))
          {
            # Add the signal to the hash of signal IDs and assign the highest possible signal ID to it.
            $resultSignalIDs_h{$nameSignal_s}{'SignalID'} = keys(%resultSignalIDs_h);

            # If existing, add also Customer-specific name to SignalID hash
            if ( defined $signals_h{$nameSignal_s}{'rba_IoSigRtc_CustSpecName'} )
            {
              $resultSignalIDs_h{$nameSignal_s}{'CustSpecName'} = $signals_h{$nameSignal_s}{'rba_IoSigRtc_CustSpecName'};
            }
          }
        }

        $isFirstDataSet_s = 0; # at the end of the post build dataset $isFirstDataSet_s is set to 0 to indicate, that
                               # the next post build dataset that is handled can't be the first one any more.
      }

      # Add all signals for this PostBuild configuration to the result hash.
      $result_h{$ecucPbCfg_ShortName_s}{'rba_IoSigRtc_SignalsCounter'}  = \%signals_h;
    }

  };

  # If $returnError_s is not empty this means one or more errors occurred. In this case we exit here and return the
  # collected error logs
  if ($returnError_s ne '')
  {
    conf_process::Exit("$returnError_s");
  }

  # Get signal requests from ECUC values
  my $ecucSignalRequestsCounter_pa = $ecuc_ph->{'rba_IoSigRtc_SignalRequestCounter'};
  if (defined($ecucSignalRequestsCounter_pa))
  {
    # Test if any signals are configured
    if (keys(%resultSignalIDs_h) == 0)
    {
        conf_process::Exit("ERROR ($nameAction_s): Signals are missing although signal requests are configured!");
    }

    my %signalRequestsCounter_h;
    # Loop over all available signal requests
    foreach my $ecucSignalRequestCounter_ph (sort(@{$ecucSignalRequestsCounter_pa}))
    {
      # Extract the mandatory parameters from the signal request configuration
      my $ecucSigReqCnt_ShortName_s = $ecucSignalRequestCounter_ph->{'rba_IoSigRtc_SignalRequestCounter__KEY'}{'content'};

      # Add mandatory parameters to the signal request hash
      $signalRequestsCounter_h{$ecucSigReqCnt_ShortName_s} = ();

      # Extract the optional parameters from the signal request configuration
      my $ecucSigReqCnt_Diag_ph = $ecucSignalRequestCounter_ph->{'rba_IoSigRtc_Diag'};
      if (defined($ecucSigReqCnt_Diag_ph))
      {
        my $ecucSigReqCnt_Diag_s = conf_process::GetBoolean( $ecucSigReqCnt_Diag_ph->{'content'} );
        $signalRequestsCounter_h{$ecucSigReqCnt_ShortName_s}{'rba_IoSigRtc_Diag'} = $ecucSigReqCnt_Diag_s;
      }

      my $ecucSigReqCnt_EcuOffTimeMeas_ph = $ecucSignalRequestCounter_ph->{'rba_IoSigRtc_EcuOffTimeMeas'};
      if (defined($ecucSigReqCnt_EcuOffTimeMeas_ph))
      {
        my $ecucSigReqCnt_EcuOffTimeMeas_s = conf_process::GetBoolean( $ecucSigReqCnt_EcuOffTimeMeas_ph->{'content'} );
        $signalRequestsCounter_h{$ecucSigReqCnt_ShortName_s}{'rba_IoSigRtc_EcuOffTimeMeas'} = $ecucSigReqCnt_EcuOffTimeMeas_s;
      }

      my $ecucSigReqCnt_EcuSwitchOff_ph = $ecucSignalRequestCounter_ph->{'rba_IoSigRtc_EcuSwitchOff'};
      if (defined($ecucSigReqCnt_EcuSwitchOff_ph))
      {
        my $ecucSigReqCnt_EcuSwitchOff_s = conf_process::GetBoolean( $ecucSigReqCnt_EcuSwitchOff_ph->{'content'} );
        $signalRequestsCounter_h{$ecucSigReqCnt_ShortName_s}{'rba_IoSigRtc_EcuSwitchOff'} = $ecucSigReqCnt_EcuSwitchOff_s;
      }

      my $ecucSigReqCnt_EcuWakeUp_ph = $ecucSignalRequestCounter_ph->{'rba_IoSigRtc_EcuWakeUp'};
      if (defined($ecucSigReqCnt_EcuWakeUp_ph))
      {
        my $ecucSigReqCnt_EcuWakeUp_s = conf_process::GetBoolean( $ecucSigReqCnt_EcuWakeUp_ph->{'content'} );
        $signalRequestsCounter_h{$ecucSigReqCnt_ShortName_s}{'rba_IoSigRtc_EcuWakeUp'} = $ecucSigReqCnt_EcuWakeUp_s;
      }

      my $ecucSigReqCnt_FreeRunng_ph = $ecucSignalRequestCounter_ph->{'rba_IoSigRtc_FreeRunng'};
      if (defined($ecucSigReqCnt_FreeRunng_ph))
      {
        my $ecucSigReqCnt_FreeRunng_s = conf_process::GetBoolean( $ecucSigReqCnt_FreeRunng_ph->{'content'} );
        $signalRequestsCounter_h{$ecucSigReqCnt_ShortName_s}{'rba_IoSigRtc_FreeRunng'} = $ecucSigReqCnt_FreeRunng_s;
      }

      my $ecucSigReqCnt_ReqAccuracy_ph = $ecucSignalRequestCounter_ph->{'rba_IoSigRtc_ReqAccuracy'};
      if (defined($ecucSigReqCnt_ReqAccuracy_ph))
      {
        my $ecucSigReqCnt_ReqAccuracy_s = $ecucSigReqCnt_ReqAccuracy_ph->{'content'};
        $signalRequestsCounter_h{$ecucSigReqCnt_ShortName_s}{'rba_IoSigRtc_ReqAccuracy'} = $ecucSigReqCnt_ReqAccuracy_s;
      }

      my $ecucSigReqCnt_ReqRange_ph = $ecucSignalRequestCounter_ph->{'rba_IoSigRtc_ReqRange'};
      if (defined($ecucSigReqCnt_ReqRange_ph))
      {
        my $ecucSigReqCnt_ReqRange_s = $ecucSigReqCnt_ReqRange_ph->{'content'};
        $signalRequestsCounter_h{$ecucSigReqCnt_ShortName_s}{'rba_IoSigRtc_ReqRange'} = $ecucSigReqCnt_ReqRange_s;
      }

      my $ecucSigReqCnt_ReqResolution_ph = $ecucSignalRequestCounter_ph->{'rba_IoSigRtc_ReqResolution'};
      if (defined($ecucSigReqCnt_ReqResolution_ph))
      {
        my $ecucSigReqCnt_ReqResolution_s = $ecucSigReqCnt_ReqResolution_ph->{'content'};
        $signalRequestsCounter_h{$ecucSigReqCnt_ShortName_s}{'rba_IoSigRtc_ReqResolution'} = $ecucSigReqCnt_ReqResolution_s;
      }
    }

    # Validate signal requests (moved into separate subroutine to keep this subroutine readable)
    ValidateSignalRequestsCounter($nameAction_s, \%signalRequestsCounter_h, \%result_h);
  }
  else
  {
    # Test if any signals are configured
    if (keys(%resultSignalIDs_h) > 0)
    {
      conf_process::Exit("ERROR ($nameAction_s): Signal requests for counters are missing although signals are configured!");
    }
  }

  return (\%result_h, \%resultSignalIDs_h);
}

#----------------------------------------------------------------------------------------------------------------------
# GetDevices: Checks the validity of the device list and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetDevices
{
  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my %result_h;
  my $returnError_s   = '';

  # Get device information from ECUC values and store them in normalized form
  my $ecucDevices_pa = $ecuc_ph->{'rba_IoSigRtc_Device'};
  if (!defined($ecucDevices_pa))
  {
    conf_process::Exit("ERROR ($nameAction_s): No device information found in ECU configuration parameters!");
  }

  # Add all devices to the result hash
  foreach my $ecucDevice_ph (@{$ecucDevices_pa})
  {
    # Validate device short name
    my $ecucDeviceName_ph = $ecucDevice_ph->{'rba_IoSigRtc_Device__KEY'};
    if (!defined($ecucDeviceName_ph))
    {
      conf_process::Exit("ERROR ($nameAction_s): No short name found for the device!\n");
    }
    my $ecucDeviceName_s = $ecucDeviceName_ph->{'content'};
    if ((length($ecucDeviceName_s) == 0) || ($ecucDeviceName_s =~ /[^A-Za-z0-9_]/))
    {
      $returnError_s .= "ERROR ($nameAction_s): ".
                        "The device name \"$ecucDeviceName_s\" contains invalid characters or is empty!\n";
    }

    # Validate and store device driver's component name
    my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoSigRtc_DeviceCompName'};
    if (!defined($ecucDeviceCompName_ph))
    {
      $returnError_s .= "ERROR ($nameAction_s): ".
                        "No driver component name found for device \"$ecucDeviceName_s\"!\n";
    }
    my $ecucDeviceCompName_s = $ecucDeviceCompName_ph->{'content'};
    if (    (!defined ($ecucDeviceCompName_s))
         || ((length($ecucDeviceCompName_s) == 0) || ($ecucDeviceCompName_s !~ /^[A-Za-z][A-Za-z0-9_]*/)) )
    {
      $returnError_s .= "ERROR ($nameAction_s): ".
                        "The driver component name for device \"$ecucDeviceName_s\" ".
                        "contains invalid characters or is empty!\n";
    }
    $result_h{$ecucDeviceName_s}{'rba_IoSigRtc_DeviceCompName'} = $ecucDeviceCompName_s;

    # ToDo Validate and store device descriptor name for the calendar api (optional parameter)
    my $ecucDeviceDescNameCalendarApi_s = 'NULL_PTR'; # Default value for code generation
    $result_h{$ecucDeviceName_s}{'rba_IoSigRtc_DeviceDescNameCalendarApi'} = $ecucDeviceDescNameCalendarApi_s;

    # ToDo Validate and store device descriptor name for the clock api (optional parameter)
    my $ecucDeviceDescNameClockApi_s = 'NULL_PTR'; # Default value for code generation
    $result_h{$ecucDeviceName_s}{'rba_IoSigRtc_DeviceDescNameClockApi'} = $ecucDeviceDescNameClockApi_s;

    # Validate and store device descriptor name for the counter api (optional parameter)
    my $ecucDeviceDescName_ph = $ecucDevice_ph->{'rba_IoSigRtc_DeviceDescNameCounterApi'};
    my $ecucDeviceDescNameCounter_s = 'NULL_PTR'; # Default value for code generation
    if (defined($ecucDeviceDescName_ph))
    {
      $ecucDeviceDescNameCounter_s = $ecucDeviceDescName_ph->{'content'};
      if (    (!defined($ecucDeviceDescNameCounter_s))
           || ((length($ecucDeviceDescNameCounter_s) == 0) || ($ecucDeviceDescNameCounter_s =~ /[^A-Za-z0-9_]/)) )
      {
        $returnError_s .= "ERROR ($nameAction_s): ".
                          "The descriptor name for the counter API of the device \"$ecucDeviceName_s\" ".
                          "contains invalid characters or is empty!\n";
      }
    }
    $result_h{$ecucDeviceName_s}{'rba_IoSigRtc_DeviceDescNameCounterApi'} = $ecucDeviceDescNameCounter_s;

    # Check if at least one device descriptor was given
    if ($ecucDeviceDescNameCalendarApi_s eq 'NULL_PTR' &&
        $ecucDeviceDescNameClockApi_s    eq 'NULL_PTR' &&
        $ecucDeviceDescNameCounter_s     eq 'NULL_PTR')
    {
      $returnError_s .= "ERROR ($nameAction_s): No descriptor name found for device \"$ecucDeviceName_s\"!\n";
    }

    # Validate and store device header file name
    my $ecucDeviceHeader_ph = $ecucDevice_ph->{'rba_IoSigRtc_DeviceHeader'};
    if (!defined($ecucDeviceHeader_ph))
    {
      $returnError_s .= "ERROR ($nameAction_s): No header file name found for device \"$ecucDeviceName_s\"!\n";
    }
    my $ecucDeviceHeader_s = $ecucDeviceHeader_ph->{'content'};
    if (    (!defined($ecucDeviceHeader_s))
         || ((length($ecucDeviceHeader_s) == 0) || ($ecucDeviceHeader_s !~ /^[A-Za-z][A-Za-z0-9_]*\.h/)) )
    {
      $returnError_s .= "ERROR ($nameAction_s): ".
                        "The header file name for device \"$ecucDeviceName_s\" ".
                        "doesn't match to the expected format or is empty!\n";
    }
    $result_h{$ecucDeviceName_s}{'rba_IoSigRtc_DeviceHeader'} = $ecucDeviceHeader_s;

  }

  # If $returnError_s is not empty this means one or more errors occurred. In this case we exit here and return the
  # collected error logs
  if ($returnError_s ne '')
  {
    conf_process::Exit("$returnError_s");
  }

  return \%result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetDeviceParameter: Takes the hash of registered devices and searches for the device with the
#                     given device type. Returns the requested parameter of that device.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the registered devices hash [IN]
# $_[2]: DeviceType string [IN]
# $_[3]: Parameter string [IN]
# $_[4]: String containing Errormessages [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub GetDeviceParameter
{
  my $nameAction_s    = $_[0];
  my $devices_ph      = $_[1];
  my $deviceType_s    = $_[2];
  my $nameParam_s     = $_[3];
  my $returnError_ps  = $_[4];
  my $result_s        = '';

  # Find the registered device that is associated to the given device type.
  my $device_h = $devices_ph->{$deviceType_s};

  # Check if a registered device exists
  if (defined $device_h)
  {
    $result_s = $device_h->{$nameParam_s};
  }
  else
  {
    ${$returnError_ps} .= "ERROR ($nameAction_s): ".
                          "Device type \"$deviceType_s\" has no registered devices associated to it!\n";
  }

  return $result_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetDeviceType: Extracts the device type from a given ConnectedTo string.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: ConnectedTo string [IN]
#
# Example:
# Input:   "CY327_01"
# Returns: "CY327"
#----------------------------------------------------------------------------------------------------------------------
sub GetDeviceType
{
  my $nameAction_s   = $_[0];
  my $connectedTo_s  = $_[1];

  $connectedTo_s =~ m/(^[A-Z][A-Z,a-z,0-9]*?)_.*/;

  if(!defined $1)
  {
    conf_process::Exit("ERROR ($nameAction_s): \"$connectedTo_s\" is not a valid device type string!");
  }

  return $1;
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to generate a #define
#
# Parameters:
# $_[0]: Name of the define to be generated
# $_[1]: Value which should be assigned to the define
#----------------------------------------------------------------------------------------------------------------------
sub CreateDefine
{
  my $name_s  = $_[0];
  my $value_s = $_[1];

  return sprintf( "#define %-40s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# CreateInclude: Returns a string for header inclusion with AR version check.
#
# Parameters:
# $_[0]: Name of the header [IN]
# $_[1]: Name of the foreign component [IN]
#
# Returns: Include string
#----------------------------------------------------------------------------------------------------------------------
sub CreateInclude
{
  my $nameHeaderFile_s = $_[0];
  my $nameComp_s       = $_[1];
  my $include_s        = '';

  $include_s .= "#include \"".$nameHeaderFile_s."\"\n".
                "#if (!defined(".uc($nameComp_s)."_AR_RELEASE_MAJOR_VERSION) || \\\n".
                "             (".uc($nameComp_s)."_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MAJOR_VERSION))\n".
                "# error \"AUTOSAR major version undefined or mismatched\"\n".
                "#endif\n".
                "#if (!defined(".uc($nameComp_s)."_AR_RELEASE_MINOR_VERSION) || \\\n".
                "             (".uc($nameComp_s)."_AR_RELEASE_MINOR_VERSION != RBA_IOSIGRTC_AR_RELEASE_MINOR_VERSION))\n".
                "# error \"AUTOSAR minor version undefined or mismatched\"\n".
                "#endif\n".
                "\n";

  return $include_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPostBuildConfigSetID: Extracts the individual ID from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: post build dataset name [IN]
# $_[2]: String containing Errormessages [OUT]
#
# Example:
# Input:   "IoSigRtc_ConfigSet_4cyl"
# Returns: "_4cyl"
#----------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
  my $nameAction_s    = $_[0];
  my $nameConfigSet_s = $_[1];
  my $returnError_ps  = $_[2];
  my $nameConfigSetID_s = '';

  if($nameConfigSet_s =~ /^rba_IoSigRtc_ConfigSet$/)
  {
    $nameConfigSetID_s = '';
  }
  elsif ( $nameConfigSet_s =~ /^rba_IoSigRtc_ConfigSet(_.+)$/ )
  {
    $nameConfigSetID_s = $1;
  }
  else
  {
    ${$returnError_ps} .= "ERROR ($nameAction_s): \"$nameConfigSet_s\" is not a valid PostBuild configuration name!\n"
                       .  "Valid names are: rba_IoSigRtc_ConfigSet or rba_IoSigRtc_ConfigSet_<PostbuildName>\n";
  }

  return $nameConfigSetID_s;
}

#----------------------------------------------------------------------------------------------------------------------
# ValidateSignalRequestsCounter: Validates signal requests for counter signals against signal configurations
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to (already prepared) signal requests for counter signals [IN]
# $_[2]: Reference to (already prepared) configuration data [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ValidateSignalRequestsCounter
{
  # Store supplied information
  my $nameAction_s              = $_[0];
  my $signalRequestsCounter_ph  = $_[1];
  my $config_ph                 = $_[2];
  my $returnError_s             = '';
  my $returnError_ps            = \$returnError_s;

  foreach my $nameConfigSet_s (sort(keys(%{$config_ph})))
  {
    # Extract the hash containing the signals
    my $signalsCounter_ph = $config_ph->{$nameConfigSet_s}{'rba_IoSigRtc_SignalsCounter'};

    # Check if each requested signal is configured in this post-build data set
    foreach my $nameSignalRequestCounter_s (sort(keys(%{$signalRequestsCounter_ph})))
    {
      if (!exists($signalsCounter_ph->{$nameSignalRequestCounter_s}))
      {
        $returnError_s .= "ERROR ($nameAction_s): ".
                          "Signal \"$nameSignalRequestCounter_s\" has been requested but is not configured ".
                          "in the post-build data set \"$nameConfigSet_s\"!\n";
      }
      else
      {
        # Get the signal request
        my $signalRequestCounter_ph = $signalRequestsCounter_ph->{$nameSignalRequestCounter_s};
        # Get the signal in this post-build data set
        my $signal_ph = $signalsCounter_ph->{$nameSignalRequestCounter_s};

        # Validate counter diagnosis parameter (optional parameter)
        ValidateSignalRequestParameter($nameAction_s,
                                       $nameConfigSet_s,
                                       $nameSignalRequestCounter_s,
                                       'rba_IoSigRtc_Diag',
                                       $signalRequestCounter_ph,
                                       $signal_ph,
                                       $returnError_ps);

        # Validate ECU off-time measurement parameter (optional parameter)
        ValidateSignalRequestParameter($nameAction_s,
                                       $nameConfigSet_s,
                                       $nameSignalRequestCounter_s,
                                       'rba_IoSigRtc_EcuOffTimeMeas',
                                       $signalRequestCounter_ph,
                                       $signal_ph,
                                       $returnError_ps);

        # Validate ECU switch-off parameter (optional parameter)
        ValidateSignalRequestParameter($nameAction_s,
                                       $nameConfigSet_s,
                                       $nameSignalRequestCounter_s,
                                       'rba_IoSigRtc_EcuSwitchOff',
                                       $signalRequestCounter_ph,
                                       $signal_ph,
                                       $returnError_ps);

        # Validate ECU wake-up parameter (optional parameter)
        ValidateSignalRequestParameter($nameAction_s,
                                       $nameConfigSet_s,
                                       $nameSignalRequestCounter_s,
                                       'rba_IoSigRtc_EcuWakeUp',
                                       $signalRequestCounter_ph,
                                       $signal_ph,
                                       $returnError_ps);

        # Validate free running parameter (optional parameter)
        ValidateSignalRequestParameter($nameAction_s,
                                       $nameConfigSet_s,
                                       $nameSignalRequestCounter_s,
                                       'rba_IoSigRtc_FreeRunng',
                                       $signalRequestCounter_ph,
                                       $signal_ph,
                                       $returnError_ps);

        # Validate requested accuracy (optional parameter)
        ValidateSignalRequestParameter($nameAction_s,
                                       $nameConfigSet_s,
                                       $nameSignalRequestCounter_s,
                                       'rba_IoSigRtc_ReqAccuracy',
                                       $signalRequestCounter_ph,
                                       $signal_ph,
                                       $returnError_ps);

        # Validate requested range (optional parameter)
        ValidateSignalRequestParameter($nameAction_s,
                                       $nameConfigSet_s,
                                       $nameSignalRequestCounter_s,
                                       'rba_IoSigRtc_ReqRange',
                                       $signalRequestCounter_ph,
                                       $signal_ph,
                                       $returnError_ps);

        # Validate requested resolution (optional parameter)
        ValidateSignalRequestParameter($nameAction_s,
                                       $nameConfigSet_s,
                                       $nameSignalRequestCounter_s,
                                       'rba_IoSigRtc_ReqResolution',
                                       $signalRequestCounter_ph,
                                       $signal_ph,
                                       $returnError_ps);
      }
    }

    # Check if each configured signal in this post-build data set is requested
    foreach my $nameSignal_s (sort(keys(%{$signalsCounter_ph})))
    {
      if (!exists($signalRequestsCounter_ph->{$nameSignal_s}))
      {
        $returnError_s .= "ERROR ($nameAction_s): ".
                          "Signal \"$nameSignal_s\" has been configured in the post-build data set ".
                          "\"$nameConfigSet_s\" but the signal request is missing!\n\n";
      }
    }
  }

  # If $returnError_s is not empty this means one or more errors occurred. In this case we exit here and return the
  # collected error logs
  if ($returnError_s ne '')
  {
   conf_process::Exit("$returnError_s");
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GetSignalsWithDiag: Extracts signals with diagnosis activated ( used for NvM block generation)
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to (already prepared) configuration [IN]
#
# Returns:
# Hash containing all signals that require diagnosis support in at least one of the different post-build config sets.
#----------------------------------------------------------------------------------------------------------------------
sub GetSignalsWithDiag
{
  my $nameAction_s     = shift;
  my $configSets_ph    = shift;

  my $signalsDiag_ph = undef;

  # Check if there is configuration data
  if ( defined ($configSets_ph) )
  {
    foreach my $nameConfigSet_s (sort(keys(%{$configSets_ph})))
    {
      # Extract the hash containing the parameters of this post-build configuration
      my $configSet_ph = $configSets_ph->{$nameConfigSet_s};

      if ( defined ($configSet_ph->{'rba_IoSigRtc_SignalsCounter'}))
      {
        # Extract the hash containing the signals
        my $signalsCounter_ph = $configSet_ph->{'rba_IoSigRtc_SignalsCounter'};

        foreach my $nameSignal_s (sort(keys(%{$signalsCounter_ph})))
        {
          if ( 1 == conf_process::GetBoolean( $signalsCounter_ph->{$nameSignal_s}{'rba_IoSigRtc_Diag'} ) )
          {
            # If not already done: add signal to signalsWithDiag hash
            if (!defined ($signalsDiag_ph->{$nameSignal_s}))
            {
              $signalsDiag_ph->{$nameSignal_s} = $nameSignal_s;
            }
          }
        }
      }
    }
  }

  return $signalsDiag_ph;
}

#----------------------------------------------------------------------------------------------------------------------
# GetSignalsWithDynDemCreation: Extracts signals with dynamic DemEvent creation requested
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to (already prepared) configuration [IN]
#
# Returns:
# Hash containing all signals that require dynamic DemEvent creation.
#----------------------------------------------------------------------------------------------------------------------
sub GetSignalsWithDynDemCreation
{
  my $nameAction_s     = shift;
  my $configSets_ph    = shift;

  my $signalsDynDem_ph = undef;

  # Check if there is configuration data
  if ( defined ($configSets_ph) )
  {
    # Loop over all post-build datasets
    foreach my $nameConfigSet_s (sort(keys(%{$configSets_ph})))
    {
      # Extract the hash containing the parameters of this post-build configuration
      my $configSet_ph = $configSets_ph->{$nameConfigSet_s};

      if ( defined ($configSet_ph->{'rba_IoSigRtc_SignalsCounter'}))
      {
        my $signalsCounter_ph = $configSet_ph->{'rba_IoSigRtc_SignalsCounter'};

        # Loop over all signals of this post-build variant.
        foreach my $nameSignal_s (sort(keys(%{$signalsCounter_ph})))
        {
          if (    (defined ($signalsCounter_ph->{$nameSignal_s}{'rba_IoSigRtc_DynCreateDemEvent'}))
               && ($signalsCounter_ph->{$nameSignal_s}{'rba_IoSigRtc_DynCreateDemEvent'} eq 'Standard'))
          {
            # If not already done: add signal to dynamic DemEvent creation hash
            if (!defined ($signalsDynDem_ph->{$nameSignal_s}))
            {
              $signalsDynDem_ph->{$nameSignal_s} = $nameSignal_s;
            }
          }
        } # End loop over all signals
      }
    } # End loop over all post-build datasets
  } # End if defined ...

  return $signalsDynDem_ph;
}

#----------------------------------------------------------------------------------------------------------------------
# Prepare: Called by the configuration framework to allow ECUC processors to prepare configuration data
#          Here the automatic creation of the DemEvents and forwarding of rba_IoSigRtc_Diag parameter is done.
#          This is done in a prepare action since forwarding to the module itself is only allowed to be done by one
#          single action per forwarding target.
#----------------------------------------------------------------------------------------------------------------------
sub Prepare
{
  # Create initial log entry
  my $nameAction_s = 'rba_IoSigRtc_Prepare';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigRtc');

  my $config_ph;
  my $confDynDemCreation_ph;
  my $ecucSubSetList_ph;
  my $ecucAssList_ph;

  # Check if there are configuration values available
  if (defined $ecuc_ph)
  {
    # Get the ECUC values for this module
    ( $config_ph->{'ConfigSet'},
      $config_ph->{'SignalIDs'} ) = GetConfigSet($nameAction_s, $ecuc_ph);

    # Get Signals which require dynamic DemEvent creation
    $confDynDemCreation_ph = GetSignalsWithDynDemCreation ( $nameAction_s, $config_ph->{'ConfigSet'} );

    # Forward data
    ForwardToDem   ($nameAction_s, $confDynDemCreation_ph);
    ForwardToSigRtc($nameAction_s, $config_ph->{'ConfigSet'});
  }
  else
  {
    conf_process::Log("Found empty module configuration -> suppressing Dem preparation");
  }

  # Create final log entry
  conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# ValidateSignalRequestParameter: Validates one signal request parameter against the corresponding signal parameter
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Name of the post-build ConfigSet [IN]
# $_[2]: Name of the signal request[IN]
# $_[3]: Name of the signal parameter [IN]
# $_[4]: Reference to one signal request [IN]
# $_[5]: Reference to one signal [IN]
# $_[6]: String containing Errormessages [OUT]
#----------------------------------------------------------------------------------------------------------------------
sub ValidateSignalRequestParameter
{
  # Store supplied information
  my $nameAction_s        = $_[0];
  my $nameConfigSet_s     = $_[1];
  my $nameSignalRequest_s = $_[2];
  my $nameParameter_s     = $_[3];
  my $signalRequest_ph    = $_[4];
  my $signal_ph           = $_[5];
  my $returnError_ps      = $_[6];

  # Validate one signal request parameter (optional parameter)
  if (exists($signalRequest_ph->{$nameParameter_s}))
  {
    my $signalRequestParam_s = $signalRequest_ph->{$nameParameter_s};
    my $signalParam_s        = $signal_ph->{$nameParameter_s};

    # Perform a string based comparison. Perl will convert numbers to strings during comparison.
    if ($signalRequestParam_s ne $signalParam_s)
    {
      ${$returnError_ps} .= "# ERROR ($nameAction_s):\n".
                            "# Missmatching parameter between signal request and configured signal!\n".
                            "# ConfigSet       : $nameConfigSet_s\n".
                            "# Signal          : $nameSignalRequest_s\n".
                            "# Parameter       : $nameParameter_s\n".
                            "# requested value : $signalRequestParam_s\n".
                            "# configured value: $signalParam_s\n".
                            "\n";
    }
  }
}

#######################################################################################################################
#
# ConvUniqueList2AssignmentList:
# This function converts the merged matrix Unique Data Set Names List to a data set name dependent assignment list
#
# Parameters:
# $_[0]: $uniqueList_ph [IN]
#
# Returns: post build data assignment list
#
#######################################################################################################################

sub ConvUniqueList2AssignmentList
{
  my $uniqueList_ph    = $_[0]; # compare result
  my $assignmentList_ph = ();    # generated assignment list

  # loop over the config matrix hash
  foreach my $currDataSetName_s (sort keys %{$uniqueList_ph})
  {
    # copy data set name to the assignment list
    $assignmentList_ph->{$currDataSetName_s} = $currDataSetName_s;

    foreach my $currSubSetName_s (@{$uniqueList_ph->{$currDataSetName_s}})
    {
      # copy data set name to the assignment list
      $assignmentList_ph->{$currSubSetName_s} = $currDataSetName_s;
    }
  }

  return $assignmentList_ph;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
{
  1;
}
