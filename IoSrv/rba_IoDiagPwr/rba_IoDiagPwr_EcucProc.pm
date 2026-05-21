#
###################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
###################################################################################################
#
package rba_IoDiagPwr_EcucProc;

use strict;
use warnings;
use conf_process;

#-- Module functionality

#**********************************************************************************************************************
# Constants
#**********************************************************************************************************************
use constant RBA_IODIAGPWR_SW_MAJOR_VERSION =>  6;
use constant RBA_IODIAGPWR_SW_MINOR_VERSION =>  7;
use constant RBA_IODIAGPWR_SW_PATCH_VERSION =>  0;

###################################################################################################
# Actions
###################################################################################################

#---------------------------------------------------------------------------------------------------
#
# Prepare
#
# Prepare for Dem dynamic creation:
# - Evaluate Dem dynamic creation switch
# - If enabled, forward the configuration data of Dem event to Dem module, and
# - self-forward the reference of Dem events to rba_IoDiagPwr
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub Prepare
{
  # Store supplied information
  my $dirSources_s = $_[1][0];
  my $dirHeaders_s = $_[1][1];
  my $dirReports_s = $_[1][6];
  my $dirScripts_s = $_[2];

  # Include additional helper routines for this action
  require( $dirScripts_s . 'rba_IoDiagPwr_Ext.pm' );

  # Create initial log entry
  my $nameAction_s = 'rba_IoDiagPwr_Prepare';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module and validate them
  my $ecuc_ph = conf_process::Pop('rba_IoDiagPwr');

  if ( defined($ecuc_ph) )
  {
    # Signal array with Dem creation enabled
    my %signalDemEnabled_h;

    # Get the configuration data sets from ECUC values and store them in normalized form
    my $ecucDataSets_pa = $ecuc_ph->{'rba_IoDiagPwr_ConfigSet'};

    # Get config data set
    my %ecucDataSetsSignals_h =
      rba_IoDiagPwr_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoDiagPwr_ConfigSet',
      'rba_IoDiagPwr_ConfigSet__KEY' );
    my $numDataSets_s = keys(%ecucDataSetsSignals_h);

    # Proceed only if the number of data set is bigger than zero
    if ( $numDataSets_s > 0 )
    {
      # Loop for each data set
      foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
      {
        # Array to be pushed back to rba_IoDiagPwr for each data set
        my @signalPushBackVltSply_a = ();
        my @signalPushBackMainRelay_a = ();

        # Get signal array of this data set
        my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoDiagPwr_SignalVltSply'};

        my $signalNum_s = 1;

        # Loop for each VltSply signal
        foreach my $signalData_ph ( @{$ecucSignals_pa} )
        {

          # Store the signal name
          my $signalName_s = $signalData_ph->{'rba_IoDiagPwr_SignalVltSply__KEY'}->{'content'};

          # Hash of Dem event references to be pushed back for each signal
          my %diagDataPushed_h = (
          'rba_IoDiagPwr_SignalVltSply__KEY' => {'content' =>
              $signalData_ph->{'rba_IoDiagPwr_SignalVltSply__KEY'}->{'content'}}
          );

          # Array of error type
          my @errList_a = ('OT', 'OV', 'SCG', 'UV', 'CollErr');

          # Loop for each error type
          foreach my $errType_s ( @errList_a)
          {
            if( defined($signalData_ph->{'rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_'.$errType_s}->{'content'} ) )
            {
              my $dynCreateSwitch = $signalData_ph->
              {'rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_'.$errType_s}->{'content'};

              # Proceed only if the switch is Standard
              if ($dynCreateSwitch eq "Standard")
              {
                if($errType_s eq 'CollErr')
                {
                  @diagDataPushed_h{keys %$_} = values %$_ for
                  {
                    'rba_IoDiagPwr_DiagDemEvent'.$errType_s =>
                    {
                      'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemConfigSet/'.
                      'SSpMon'.$signalNum_s
                    }
                  };
                }
                else
                {
                  @diagDataPushed_h{keys %$_} = values %$_ for
                  {
                    'rba_IoDiagPwr_DiagDemEvent'.$errType_s =>
                    {
                      'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemConfigSet/'.
                      'SSpMon'.$signalNum_s.$errType_s
                    }
                  };
                }

                if(! exists $signalDemEnabled_h{$signalName_s.$errType_s} )
                {
                  # Store the data with a key that is the combination of signal name and error type
                  # so that the evaluation for duplicated Dem event is not needed.
                  if($errType_s eq 'CollErr')
                  {
                    $signalDemEnabled_h{$signalName_s.$errType_s} =
                    {
                      "SignalName" => $signalName_s,
                      "ErrorType" => $errType_s,
                      "DemEventName" => 'SSpMon'.$signalNum_s,
                      "DemEventNr" => $signalNum_s,
                      "Type"       => 'VltSply'
                    };
                  }
                  else
                  {
                    $signalDemEnabled_h{$signalName_s.$errType_s} =
                    {
                      "SignalName" => $signalName_s,
                      "ErrorType" => $errType_s,
                      "DemEventName" => 'SSpMon'.$signalNum_s.$errType_s,
                      "DemEventNr" => $signalNum_s,
                      "Type"       => 'VltSply'
                    };
                  }
                }
              } # end if ($dynCreateSwitch eq...
              # Throw an error when the switch is configured as an invalid value
              elsif ($dynCreateSwitch ne "Disabled")
              {
                conf_process::Exit("ERROR ($nameAction_s): The signal \"$signalName_s\" in ".
                "the data set \"$nameDataSet_s\" contains invalid "."value \"$dynCreateSwitch\" ".
                 "for the parameter \"rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_VLTSPLY_$errType_s\"");
              }
            } # end if( defined ( $signalData_ph->{
          } # end foreach my $errorType_s ( ...

          push (@signalPushBackVltSply_a,
              \%diagDataPushed_h
           );

          $signalNum_s++;
        } # end foreach my $signalData_ph...

        # Get MainRelay signal array of this data set
        my $ecucSignalsMainRelay_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoDiagPwr_SignalMrly'};
        foreach my $signalData_ph ( @{$ecucSignalsMainRelay_pa} )
        {

          # Store the signal name
          my $signalName_s = $signalData_ph->{'rba_IoDiagPwr_SignalMrly__KEY'}->{'content'};

          # Hash of Dem event references to be pushed back for each signal
          my %diagDataPushed_h = (
          'rba_IoDiagPwr_SignalMrly__KEY' => {'content' =>
              $signalData_ph->{'rba_IoDiagPwr_SignalMrly__KEY'}->{'content'}}
          );

          # Array of error type
          my @errList_a = ('OL', 'SCB', 'SCG');

          # Loop for each error type
          foreach my $errType_s ( @errList_a)
          {
            if( defined($signalData_ph->{'rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_MRLY_'.$errType_s}->{'content'} ) )
            {
              my $dynCreateSwitch = $signalData_ph->
              {'rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_MRLY_'.$errType_s}->{'content'};

              # Proceed only if the switch is Standard
              if ($dynCreateSwitch eq "Standard")
              {
                @diagDataPushed_h{keys %$_} = values %$_ for
                {
                  'rba_IoDiagPwr_DiagDemEvent'.$errType_s =>
                  {
                    'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemConfigSet/'.
                    'MRly'.$errType_s
                  }
                };

                if(! exists $signalDemEnabled_h{$signalName_s.$errType_s} )
                {
                  # Store the data with a key that is the combination of signal name and error type
                  # so that the evaluation for duplicated Dem event is not needed.
                  $signalDemEnabled_h{$signalName_s.$errType_s} =
                  {
                    "SignalName" => $signalName_s,
                    "ErrorType" => $errType_s,
                    "DemEventName" => 'MRly'.$errType_s,
                    "Type"       => 'MRly'
                  };
                }
              } # end if ($dynCreateSwitch eq...
              # Throw an error when the switch is configured as an invalid value
              elsif ($dynCreateSwitch ne "Disabled")
              {
                conf_process::Exit("ERROR ($nameAction_s): The signal \"$signalName_s\" in ".
                "the data set \"$nameDataSet_s\" contains invalid "."value \"$dynCreateSwitch\" ".
                 "for the parameter \"rba_IoDiagPwr_DynCreate_RBA_IODIAGPWR_MRLY_$errType_s\"");
              }
            } # end if( defined ( $signalData_ph->{
          } # end foreach my $errorType_s ( ...

          push (@signalPushBackMainRelay_a,
              \%diagDataPushed_h
           );

        } # end foreach my $signalData_ph...

        # push data back to rba_IoDiagPwr after adding Dem event reference
        if ($#signalPushBackVltSply_a >= 0 && $#signalPushBackMainRelay_a >= 0)
        {
          conf_process::Push
          (
            'rba_IoDiagPwr',
             [ 'rba_IoDiagPwr' ],
             {
               'rba_IoDiagPwr__KEY' => { 'content' => 'rba_IoDiagPwr' },
               'rba_IoDiagPwr_ConfigSet' =>
               {
                 'rba_IoDiagPwr_ConfigSet__KEY' => { 'content' => $nameDataSet_s },
                 'rba_IoDiagPwr_SignalVltSply'  => \@signalPushBackVltSply_a,
                 'rba_IoDiagPwr_SignalMrly'     => \@signalPushBackMainRelay_a
               },
             },
             '/RB/RBA/rba_IoDiagPwr/EcucModuleDefs'
          );
        }
        elsif($#signalPushBackVltSply_a >= 0)
        {
          conf_process::Push
          (
            'rba_IoDiagPwr',
             [ 'rba_IoDiagPwr' ],
             {
               'rba_IoDiagPwr__KEY' => { 'content' => 'rba_IoDiagPwr' },
               'rba_IoDiagPwr_ConfigSet' =>
               {
                 'rba_IoDiagPwr_ConfigSet__KEY' => { 'content' => $nameDataSet_s },
                 'rba_IoDiagPwr_SignalVltSply'  => \@signalPushBackVltSply_a
               },
             },
             '/RB/RBA/rba_IoDiagPwr/EcucModuleDefs'
          );
        }
        elsif($#signalPushBackMainRelay_a >= 0)
        {
          conf_process::Push
          (
            'rba_IoDiagPwr',
             [ 'rba_IoDiagPwr' ],
             {
               'rba_IoDiagPwr__KEY' => { 'content' => 'rba_IoDiagPwr' },
               'rba_IoDiagPwr_ConfigSet' =>
               {
                 'rba_IoDiagPwr_ConfigSet__KEY' => { 'content' => $nameDataSet_s },
                 'rba_IoDiagPwr_SignalMrly'     => \@signalPushBackMainRelay_a
               },
             },
             '/RB/RBA/rba_IoDiagPwr/EcucModuleDefs'
          );
        }
        else
        {
            # no DemEvent references to be created
        }

      } # end foreach my $nameDataSet_s ...
    } # end if ( $numDataSets_s...

    # push to Dem module
    if( (keys(%signalDemEnabled_h) ) > 0 )
    {
      my @demEventData_a = ();
      foreach my $signalDem_s (sort ( keys (%signalDemEnabled_h) ) )
      {
          if($signalDemEnabled_h{$signalDem_s}->{'Type'} eq 'VltSply')
          {
            my %demEventConfig_h = PrepareVltSplyDemEvent( $nameAction_s, $signalDemEnabled_h{$signalDem_s} );
            push (@demEventData_a, \%demEventConfig_h);
          }
          else
          {
            my %demEventConfig_h = PrepareMRlyDemEvent( $nameAction_s, $signalDemEnabled_h{$signalDem_s} );
            push (@demEventData_a, \%demEventConfig_h);
          }
      }

      # forward data to Dem module
      conf_process::Push
      (
        'rba_IoDiagPwr',
        ['Dem'],
        {
          'Dem__KEY'      => {'content' => 'Dem'},
          'DemConfigSet'  =>
          {
            'DemConfigSet__KEY' => {'content' => 'DemConfigSet'},
            'DemEventParameter' => \@demEventData_a
          }
        },
        '/AUTOSAR_Dem/EcucModuleDefs'
       );
    } # end if ( (keys(%signalDemEnabled_h ...

  } # end  if ( defined($ecuc_ph)...
}


#---------------------------------------------------------------------------------------------------
#
# PrepareMRlyDemEvent
#
# Prepare the Dem configuration for a MRly signal to be forwarded to Dem module
#
# parameters:
# 0: action name
# 1: hash that stores:
#         - signal name
#         - error type (OL, SCB, SCG )
#         - Dem event name
#
# return value:
# Dem configuration data for specific error of the signal
#
#---------------------------------------------------------------------------------------------------
sub PrepareMRlyDemEvent
{
  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $signalDem_ph = $_[1];

  my $nameSignal_s          = $signalDem_ph->{'SignalName'};
  my $errType_s             = $signalDem_ph->{'ErrorType'};
  my $demName_s             = $signalDem_ph->{'DemEventName'};

  # Prepare for filling the parameters
  my %longErrType_h =
  (
    'OL' => 'Open load error',
    'SCB' => 'Short circuit to battery error',
    'SCG' => 'Short circuit to ground error'
  );

  my %MonitoringStrategy_h =
  (
    'OL' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/detected_by_monitoring_power_stage_for_open_circuit',
    'SCB' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/detected_by_monitoring_power_stage_for_short_circuit_to_battery',
    'SCG' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/detected_by_monitoring_power_stage_for_short_circuit_to_ground'
  );

  my %demRbFDoc_h =
  (
    'DemRbFDoc__KEY'                               => {'content' => 'DemRbFDoc'},
    'DemRbFDocFailedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">Information \"'
         . $longErrType_h{$errType_s} . '\" and information \"'
         . $longErrType_h{$errType_s}
         . ' testable\" received from power stage device for main relay power stage.</L-5></VERBATIM></COND-INFO>?>'},
    'DemRbFDocFailedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
    'DemRbFDocMonitoringDeactivation'              => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
    'DemRbFDocMonitoringFrequency'                 => {'content' => 'continuous'},
    'DemRbFDocApplObdLaw'                          => {'content' => 'none'},
    'DemRbFDocMonitoringStrategyComprehensiveComp' => {'content' => 'none'},
    'DemRbFDocPassedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">Information \"no '
         . $longErrType_h{$errType_s} . '\" and information \"'
         . $longErrType_h{$errType_s}
         . ' testable\" received from power stage device for main relay power stage.</L-5></VERBATIM></COND-INFO>?>'},
    'DemRbFDocPassedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
    'DemRbFDocTestPrecondition'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
    'DemRbFDocMonitoredComponent'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/Main_Relay'},
    'DemRbFDocMonitoringStrategy'                  => {'content' => $MonitoringStrategy_h{$errType_s}}
   );

  my %result_h =
  (
    'DemEventParameter__KEY' => {'content' => $demName_s},
    'DemEventDescription'    => {'content' => $longErrType_h{$errType_s} . " on the main relay"},
    'DemEventKind'           => {'content' => 'DEM_EVENT_KIND_BSW'},

    # Dem class
    'DemEventClass'          =>
    {
      'DemEventClass__KEY'        => {'content' => 'DemEventClass'},
      'DemEventSignificance'      => {'content' => 'DEM_EVENT_SIGNIFICANCE_FAULT'},
      'DemEventOBDReadinessGroup' => {'content' => 'DEM_OBD_RDY_NONE'},
      'DemDebounceAlgorithmClass' =>
      {
        'DemDebounceAlgorithmClass__KEY' => {'content' => 'DemDebounceAlgorithmClass'},
        'DemDebounceTimeBase' =>
        {
          'DemDebounceTimeBase__KEY'       => {'content' => 'DemDebounceTimeBase'},
          'DemDebounceTimeFailedThreshold' => {'content' => 0.01},
          'DemDebounceTimePassedThreshold' => {'content' => 0.01}
        }
      }
    },

    # Dem RB class
    'DemEventClassRB' =>
    {
      'DemEventClassRB__KEY' => {'content' => 'DemEventClassRB'},
      'DemShiftView'         => {'content' => 'rba_IoDiagPwr'}
    },

    # Dem Rb Document
    'DemRbDoc' =>
    {
      'DemRbDoc__KEY'            => {'content' => 'DemRbDoc'},
      'DemRbDocFailedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">Information \"'
         . $longErrType_h{$errType_s} . '\" and information \"'
         . $longErrType_h{$errType_s}
         . ' testable\" received from power stage device for main relay power stage.</L-1></P></ADD-INFO-5>'},
      'DemRbDocFailedDebouncing' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
      'DemRbDocFaultReaction'    => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
      'DemRbDocPassedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">Information \"no '
         . $longErrType_h{$errType_s} . '\" and information \"'
         . $longErrType_h{$errType_s}
         . ' testable\" received from power stage device for main relay power stage.</L-1></P></ADD-INFO-5>'},
      'DemRbDocPassedDebouncing' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
      'DemRbDocTestPrecondition' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},

      # Formalized description
      'DemRbFDoc' => \%demRbFDoc_h

     }
   );

  return %result_h;
}


#---------------------------------------------------------------------------------------------------
#
# PrepareVltSplyDemEvent
#
# Prepare the Dem configuration for a VltSply signal to be forwarded to Dem module
#
# parameters:
# 0: action name
# 1: hash that stores:
#         - signal name
#         - error type (CollErr, OT, OV, SCG, UV)
#         - Dem event name
#
# return value:
# Dem configuration data for specific error of the signal
#
#---------------------------------------------------------------------------------------------------
sub PrepareVltSplyDemEvent
{
  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $signalDem_ph = $_[1];

  my $nameSignal_s          = $signalDem_ph->{'SignalName'};
  my $errType_s             = $signalDem_ph->{'ErrorType'};
  my $demName_s             = $signalDem_ph->{'DemEventName'};
  my $demEventNr_s          = $signalDem_ph->{'DemEventNr'};

  # Prepare for filling the parameters
  my %longErrType_h =
  (
    'CollErr' => 'Collective error',
    'OT' => 'Over temperature error',
    'OV' => 'Overvoltage error',
    'SCG' => 'Short circuit to ground error',
    'UV' => 'Undervoltage error',
  );
  my %fillWord_h =
  (
    'CollErr' => 'for',
    'OT' => 'at',
    'OV' => 'at',
    'SCG' => 'at',
    'UV' => 'at',
  );
  my %OBDReadinessGroup_h =
  (
    'CollErr' => 'DEM_OBD_RDY_NONE',
    'OT' => 'DEM_OBD_RDY_CMPRCMPT',
    'OV' => 'DEM_OBD_RDY_CMPRCMPT',
    'SCG' => 'DEM_OBD_RDY_CMPRCMPT',
    'UV' => 'DEM_OBD_RDY_CMPRCMPT',
  );
  my %MonitoringStrategyOther_h =
  (
    'CollErr' => 'Collective error check',
    'OT' => 'internal_hardware_check_(electrical_adjustment_communication,_voltage_supply',
    'OV' => 'detected_by_monitoring_supply_voltage_source_for_over_voltage',
    'SCG' => 'detected_by_monitoring_supply_voltage_source_for_short_circuit_to_ground',
    'UV' => 'detected_by_monitoring_supply_voltage_source_for_under_voltage',
  );
  my %MonitoringStrategyCmprComp_h =
  (
    'CollErr' => 'none',
    'OT' => 'Output_Functional',
    'OV' => 'Output_Shorted_High',
    'SCG' => 'Output_Shorted_Low',
    'UV' => 'Output_Shorted_Low',
  );

  my %demRbFDoc_h =
  (
    'DemRbFDoc__KEY'                               => {'content' => 'DemRbFDoc'},
    'DemRbFDocFailedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
    'DemRbFDocMonitoringDeactivation'              => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
    'DemRbFDocMonitoringFrequency'                 => {'content' => 'multiple'},
    'DemRbFDocMonitoringStrategyComprehensiveComp' => {'content' => $MonitoringStrategyCmprComp_h{$errType_s}},
    'DemRbFDocPassedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
    'DemRbFDocMonitoredComponent'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/other_component'},
    'DemRbFDocMonitoringStrategy'                  => {'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/other_strategy'},
    'DemRbFDocMonitoringStrategyOther'             => {'content' => $MonitoringStrategyOther_h{$errType_s}}
   );

   if($errType_s eq 'CollErr')
   {
       $demRbFDoc_h{'DemRbFDocApplObdLaw'}              = {'content' => 'none'};
       $demRbFDoc_h{'DemRbFDocMonitoredComponentOther'} = {'content' => 'Collective error for sensor voltage supply '
         . $demEventNr_s . ', consists of the fault symptoms SSpMon'.$demEventNr_s
         .'SCG, SSpMon'.$demEventNr_s.'OV and SSpMon'.$demEventNr_s.'UV.'};
       $demRbFDoc_h{'DemRbFDocFailedCriterion'}         = {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'};
       $demRbFDoc_h{'DemRbFDocPassedCriterion'}         = {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'};
       $demRbFDoc_h{'DemRbFDocTestPrecondition'}         = {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'};
   }
   else
   {
       $demRbFDoc_h{'DemRbFDocApplObdLaw'}              = {'content' => 'e13_CCR_P_1968_2'};
       $demRbFDoc_h{'DemRbFDocApplObdLawSection'}       = {'content' => '(e)(15)'};
       $demRbFDoc_h{'DemRbFDocMonitoredComponentOther'} = {'content' => 'Sensor voltage supply ' . $demEventNr_s};
       $demRbFDoc_h{'DemRbFDocFailedCriterion'}         = {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">Information \"'
         . $longErrType_h{$errType_s} . '\" set by sensor supply device for sensor supply '
         . $demEventNr_s . '</L-5></VERBATIM></COND-INFO>?>'};
       $demRbFDoc_h{'DemRbFDocPassedCriterion'}         = {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">Information \"'
         . $longErrType_h{$errType_s} . '\" not set by sensor supply device for sensor supply '
         . $demEventNr_s . '</L-5></VERBATIM></COND-INFO>?>'};
       $demRbFDoc_h{'DemRbFDocTestPrecondition'}         = {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">Information \"'
         . $longErrType_h{$errType_s} . ' testable\" set by sensor supply device for sensor supply '
         . $demEventNr_s . '</L-5></VERBATIM></COND-INFO>?>'};
   }

  my %result_h =
  (
    'DemEventParameter__KEY' => {'content' => $demName_s},
    'DemEventDescription'    => {'content' => $longErrType_h{$errType_s} . " " . $fillWord_h{$errType_s} . " sensor supply " . $demEventNr_s},
    'DemEventKind'           => {'content' => 'DEM_EVENT_KIND_BSW'},

    # Dem class
    'DemEventClass'          =>
    {
      'DemEventClass__KEY'        => {'content' => 'DemEventClass'},
      'DemEventSignificance'      => {'content' => 'DEM_EVENT_SIGNIFICANCE_FAULT'},
      'DemEventOBDReadinessGroup' => {'content' => $OBDReadinessGroup_h{$errType_s}},
      'DemDebounceAlgorithmClass' =>
      {
        'DemDebounceAlgorithmClass__KEY' => {'content' => 'DemDebounceAlgorithmClass'},
        'DemDebounceTimeBase' =>
        {
          'DemDebounceTimeBase__KEY'       => {'content' => 'DemDebounceTimeBase'},
          'DemDebounceTimeFailedThreshold' => {'content' => 0.1},
          'DemDebounceTimePassedThreshold' => {'content' => 0.1}
        }
      }
    },

    # Dem RB class
    'DemEventClassRB' =>
    {
      'DemEventClassRB__KEY' => {'content' => 'DemEventClassRB'},
      'DemShiftView'         => {'content' => 'rba_IoDiagPwr'}
    },

    # Dem Rb Document
    'DemRbDoc' =>
    {
      'DemRbDoc__KEY'            => {'content' => 'DemRbDoc'},
      'DemRbDocFailedDebouncing' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
      'DemRbDocFaultReaction'    => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},
      'DemRbDocPassedDebouncing' => {'content' => '<ADD-INFO-5></ADD-INFO-5>'},

      # Formalized description
      'DemRbFDoc' => \%demRbFDoc_h

     }
   );

   if($errType_s eq 'CollErr')
   {
     $result_h{'DemRbDoc'}->{'DemRbDocFailedCriteria'} = {'content' => '<ADD-INFO-5></ADD-INFO-5>'};
     $result_h{'DemRbDoc'}->{'DemRbDocPassedCriteria'} = {'content' => '<ADD-INFO-5></ADD-INFO-5>'};
     $result_h{'DemRbDoc'}->{'DemRbDocTestPrecondition'} = {'content' => '<ADD-INFO-5></ADD-INFO-5>'};
   }
   else
   {
     $result_h{'DemRbDoc'}->{'DemRbDocFailedCriteria'} = {'content' => '<ADD-INFO-5><P><L-1 L="EN">Information \"'
         . $longErrType_h{$errType_s} . '\" set by sensor supply device for sensor supply '
         . $demEventNr_s . '</L-1></P></ADD-INFO-5>'};
     $result_h{'DemRbDoc'}->{'DemRbDocPassedCriteria'} = {'content' => '<ADD-INFO-5><P><L-1 L="EN">Information \"'
         . $longErrType_h{$errType_s} . '\" not set by sensor supply device for sensor supply '
         . $demEventNr_s . '</L-1></P></ADD-INFO-5>'};
     $result_h{'DemRbDoc'}->{'DemRbDocTestPrecondition'} = {'content' => '<ADD-INFO-5><P><L-1 L="EN">Information \"'
         . $longErrType_h{$errType_s} . ' testable\" set by sensor supply device for sensor supply '
         . $demEventNr_s . '</L-1></P></ADD-INFO-5>'};
   }

  return %result_h;
}


#---------------------------------------------------------------------------------------------------
#
# Generate
#
# This action generates all output files of this module
#
# parameters:
# 0: Destination paths for generated files
# 1: Path to this ECUC processor
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub Generate
{
  # Store supplied information
  my $dirSources_s = $_[1][0];
  my $dirHeaders_s = $_[1][1];
  my $dirReports_s = $_[1][6];
  my $dirScripts_s = $_[2];

  # Include additional helper routines for this action
  require( $dirScripts_s . 'rba_IoDiagPwr_Ext.pm' );

  # Create initial log entry
  my $nameAction_s = 'rba_IoDiagPwr_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module and validate them
  my $ecuc_ph = conf_process::Pop('rba_IoDiagPwr');

  if ( defined($ecuc_ph) )
  {
    my %ecucGeneral_h = GetGeneral( $nameAction_s, $ecuc_ph );
    my %ecucDevices_h = GetDevices( $nameAction_s, $ecuc_ph );
    my %ecucSignals_h = GetSignals( $nameAction_s, $ecuc_ph, \%ecucDevices_h );

    # Create a hash, holding several counter informations
    my %cntrHash_h = (
      "NumConfigSets", rba_IoDiagPwr_Ext::GetConfigSetCount( $nameAction_s, \%ecucSignals_h ),
      "NumMrlySignals",  rba_IoDiagPwr_Ext::GetSignalCountByClass( $nameAction_s, 'Mrly', \%ecucSignals_h ),
      "NumVltSplySignals",  rba_IoDiagPwr_Ext::GetSignalCountByClass( $nameAction_s, 'VltSply', \%ecucSignals_h ),
    );

    # Prepare the signals by allocating an index in the configuration data array (the same signal with the same
    # parameter settings gets the same index in the config table to reduce Flash consumption)
    $cntrHash_h{'MrlyConfigDataArraySize'} =
      rba_IoDiagPwr_Ext::CalculateConfigDataArrayIndex( $nameAction_s, 'Mrly', \%ecucSignals_h );
    $cntrHash_h{'VltSplyConfigDataArraySize'} =
      rba_IoDiagPwr_Ext::CalculateConfigDataArrayIndex( $nameAction_s, 'VltSply', \%ecucSignals_h );

    # Invoke the actual generator methods
    GeneratePBcfgC( $nameAction_s, $dirScripts_s, $dirSources_s, \%ecucDevices_h, \%cntrHash_h, \%ecucSignals_h );
    GenerateCfgC( $dirScripts_s, $dirSources_s, \%ecucSignals_h, \%cntrHash_h, \%ecucDevices_h );
    GenerateCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucSignals_h, \%cntrHash_h );
    GeneratePBcfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%cntrHash_h, \%ecucSignals_h );
    GenerateReport( $nameAction_s, $dirScripts_s, $dirReports_s, \%ecucGeneral_h, \%cntrHash_h, \%ecucSignals_h );
  }
  else
  {

    # No EcucValues present for this module -> deactivate module
    conf_process::Log("Found empty module configuration -> deactivating module");

    GenerateEmptyFiles( $nameAction_s, $dirHeaders_s );
  } ## end else [ if ( defined($ecuc_ph)...

  # Create final log entry
  conf_process::Log("");
}

#---------------------------------------------------------------------------------------------------
#
# GenerateReport
#
# Generates the report file
#
# parameters:
# 0: Name of the invoking action
# 1: Source directory of the template file for this generator
# 2: Destination directory for the generated file
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GenerateReport
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucGeneral_ph   = $_[3];
  my $cntrHash_ph      = $_[4];
  my $ecucSignals_ph   = $_[5];

  my $reportFile_s = "";

  # header of report file
  $reportFile_s .= "<!DOCTYPE HTML PUBLIC \"-//W3C//DTD HTML 4.01//EN\" \"http://www.w3.org/TR/html4/strict.dtd\">";
  $reportFile_s .= "<html>\n<head>\n<title>rba_IoDiagPwr configuration</title>\n</head>\n<body>";

  $reportFile_s .= "<h3>Mrly signals</h3>";
  $reportFile_s .= rba_IoDiagPwr_Ext::ReportCreateSignalTableHeader( $nameAction_s, $ecucSignals_ph, 'Mrly' );
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Mrly'} } ) ) )
    {
      my $ecucSignal_ph = $ecucSignals_ph->{$nameDataSet_s}->{'Mrly'}->{$nameSignal_s};
      $reportFile_s .=
        rba_IoDiagPwr_Ext::ReportCreateSignalTableRow( $nameAction_s, $nameSignal_s, $ecucSignals_ph, "Mrly" );
    }
    last;
  } ## end foreach my $nameDataSet_s (...
  $reportFile_s .= rba_IoDiagPwr_Ext::ReportCreateSignalTableFooter();

  $reportFile_s .= "<h3>VltSply signals</h3>";
  $reportFile_s .= rba_IoDiagPwr_Ext::ReportCreateSignalTableHeader( $nameAction_s, $ecucSignals_ph, 'VltSply' );
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'VltSply'} } ) ) )
    {
      my $ecucSignal_ph = $ecucSignals_ph->{$nameDataSet_s}->{'VltSply'}->{$nameSignal_s};
      $reportFile_s .=
        rba_IoDiagPwr_Ext::ReportCreateSignalTableRow( $nameAction_s, $nameSignal_s, $ecucSignals_ph, "VltSply" );
    }
    last;
  } ## end foreach my $nameDataSet_s (...
  $reportFile_s .= rba_IoDiagPwr_Ext::ReportCreateSignalTableFooter();

  # end of report file
  $reportFile_s .= "</body></html>";

  # Create the report file
  my $nameGenFile_s = 'rba_IoDiagPwr_Report.html';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $reportFile_s );
}

#---------------------------------------------------------------------------------------------------
#
# GeneratePBcfgH
#
# Generates the pre-compile time header file containing post build data
#
# parameters:
# 0: Name of the invoking action
# 1: Source directory of the template file for this generator
# 2: Destination directory for the generated file
# 3: Reference to (already prepared) general information
# 4: Reference to (already prepared) counter information
# 5: Reference to (already prepared) signal information
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GeneratePBcfgH
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucGeneral_ph   = $_[3];
  my $cntrHash_ph      = $_[4];
  my $ecucSignals_ph   = $_[5];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagPwr_PBcfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagPwr', $dirSource_s . $nameTemplateFile_s );

  # Fill out the #define section (tag: RBA_IODIAGPWR_PBCFG_DEFINES)
  my $defineSection_s = rba_IoDiagPwr_Ext::CreateDefine( "RBA_IODIAGPWR_NUM_CONFIGSETS", $cntrHash_ph->{'NumConfigSets'} );
  # Fill out the post-build data set section
  my @dataSets_a = sort ( keys( %{ $ecucSignals_ph} ));

  if ( $#dataSets_a > 0 )
  {
    foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph} )))
    {
      my $configset_s = $nameDataSet_s;
      $configset_s =~ /^rba_IoDiagPwr_ConfigSet(_.+)$/;
      $defineSection_s .= rba_IoDiagPwr_Ext::CreateDefine( 'rba_IoDiagPwr_Config'.$1, $nameDataSet_s );
    }
  }
  else
  {
    $defineSection_s .= rba_IoDiagPwr_Ext::CreateDefine( 'rba_IoDiagPwr_Config', $dataSets_a[0] );
  }
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_PBCFG_DEFINES\/>\n/$defineSection_s/;

  # Fill out the datasets ID section (tag: RBA_IODIAGPWR_ID_PBCFG_DATASETS)
  my $datasetId_s = "";
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $datasetId_s .= "extern CONST( rba_IoDiagPwr_ConfigType, RBA_IODIAGPWR_CONST_8 ) " . $nameDataSet_s .
    ";\n";
  } ## end foreach my $nameDataSet_s (...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  # Fill out the datasets section (tag: RBA_IODIAGPWR_PBCFG_DATASETS)
  my $datasetsSection_s = "";
  $datasetsSection_s = "extern CONST( rba_IoDiagPwr_xPbConfig_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED ) rba_IoDiagPwr_ConfigSet_cast[ RBA_IODIAGPWR_NUM_CONFIGSETS ];\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_PBCFG_DATASETS\/>\n/$datasetsSection_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagPwr_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
}

#---------------------------------------------------------------------------------------------------
#
# GenerateCfgH
#
# Generates the pre-compile time header file
#
# parameters:
# 0: Name of the invoking action
# 1: Source directory of the template file for this generator
# 2: Destination directory for the generated file
# 3: Reference to (already prepared) general information
# 4: Reference to (already prepared) signal information
# 5: Reference to (already prepared) counter information

#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GenerateCfgH
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucGeneral_ph   = $_[3];
  my $ecucSignals_ph   = $_[4];
  my $cntrHash_ph      = $_[5];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagPwr_Cfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagPwr', $dirSource_s . $nameTemplateFile_s );

  # Fill out the RBA_IODIAGPWR_SW_VERSIONS section
  my $swVersions_s = rba_IoDiagPwr_Ext::CreateDefine('RBA_IODIAGPWR_SW_MAJOR_VERSION', RBA_IODIAGPWR_SW_MAJOR_VERSION);
  $swVersions_s .= rba_IoDiagPwr_Ext::CreateDefine('RBA_IODIAGPWR_SW_MINOR_VERSION', RBA_IODIAGPWR_SW_MINOR_VERSION);
  $swVersions_s .= rba_IoDiagPwr_Ext::CreateDefine('RBA_IODIAGPWR_SW_PATCH_VERSION', RBA_IODIAGPWR_SW_PATCH_VERSION);
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_SW_VERSIONS\/>\n/$swVersions_s/;

  # Fill out the RBA_IODIAGPWR_CFG_VERSION_INFO_API setting
  my $ecucVersionInfoApi_s = ( $ecucGeneral_ph->{'rba_IoDiagPwr_VersionInfoApi'} != 0 ) ? 'STD_ON' : 'STD_OFF';
  $ecucVersionInfoApi_s = rba_IoDiagPwr_Ext::CreateDefine( 'RBA_IODIAGPWR_VERSION_INFO_API', $ecucVersionInfoApi_s );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_CFG_VERSION_INFO_API\/>\n/$ecucVersionInfoApi_s/;

  # Fill out the RBA_IODIAGPWR_CFG_DEV_ERROR_DETECT setting
  my $ecucDevErrorDetect_s = ( $ecucGeneral_ph->{'rba_IoDiagPwr_DevErrorDetect'} != 0 ) ? 'STD_ON' : 'STD_OFF';
  $ecucDevErrorDetect_s = rba_IoDiagPwr_Ext::CreateDefine( 'RBA_IODIAGPWR_DEV_ERROR_DETECT', $ecucDevErrorDetect_s );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_CFG_DEV_ERROR_DETECT\/>\n/$ecucDevErrorDetect_s/;

  # Fill out the #define section (tag: RBA_IODIAGPWR_CFG_DEFINES)
  my $defineSection_s = rba_IoDiagPwr_Ext::CreateDefineUnsigned( 'RBA_IODIAGPWR_NUM_SIGNALS_VLTSPLY', $cntrHash_ph->{'NumVltSplySignals'} );
  $defineSection_s .= rba_IoDiagPwr_Ext::CreateDefineUnsigned( 'RBA_IODIAGPWR_NUM_SIGNALS_MRLY',  $cntrHash_ph->{'NumMrlySignals'} );
  $defineSection_s .=
    rba_IoDiagPwr_Ext::CreateDefine( 'RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_MRLY', $cntrHash_ph->{'MrlyConfigDataArraySize'} );
  $defineSection_s .=
    rba_IoDiagPwr_Ext::CreateDefine( 'RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_VLTSPLY', $cntrHash_ph->{'VltSplyConfigDataArraySize'} );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_CFG_DEFINES\/>\n/$defineSection_s/;

  # Fill out the constants section (tag: RBA_IODIAGPWR_CFG_CONSTANTS)
  my $variablesSection_s .= "extern CONST(rba_IoDiagPwr_SigCfgMrly_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED) "
    . "rba_IoDiagPwr_DiagSignalConfigMrly_cast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_MRLY];" . "\n";
  $variablesSection_s .= "extern CONST(rba_IoDiagPwr_SigCfgVltSply_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED) "
    . "rba_IoDiagPwr_DiagSignalConfigVltSply_cast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_VLTSPLY];" . "\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_CFG_CONSTANTS\/>\n/$variablesSection_s/;

  # Fill out the signal variables section (tag: RBA_IODIAGPWR_SIG_VAR)
  my $cfgSignalVariables_s = "";
  $cfgSignalVariables_s .= "extern VAR(rba_IoDiagPwr_SigValMrly_tst, RBA_IODIAGPWR_VAR_POWER_ON_CLEARED_UNSPECIFIED) "
    . "rba_IoDiagPwr_MrlyDiagSignal_ast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_MRLY];\n";
  $cfgSignalVariables_s .= "extern VAR(rba_IoDiagPwr_SigValVltSply_tst, RBA_IODIAGPWR_VAR_POWER_ON_CLEARED_UNSPECIFIED) "
    . "rba_IoDiagPwr_VltSplyDiagSignal_ast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_VLTSPLY];\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_SIG_VAR\/>\n/$cfgSignalVariables_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagPwr_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateCfgH

#---------------------------------------------------------------------------------------------------
#
# GeneratePBcfgC
#
# Generates the post-build time source file
#
# parameters:
# 0: Name of the invoking action
# 1: Source directory of the template file for this generator
# 2: Destination directory for the generated file
# 3: Reference to (already prepared) devices information
# 4: Reference to (already prepared) counter information
# 5: Reference to (already prepared) signal information

#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GeneratePBcfgC
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucDevices_ph   = $_[3];
  my $cntrHash_ph      = $_[4];
  my $ecucSignals_ph   = $_[5];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagPwr_PBcfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagPwr', $dirSource_s . $nameTemplateFile_s );

  # Fill out the datasets ID section (tag: RBA_IODIAGPWR_ID_PBCFG_DATASETS)
  my $datasetId_s = "";
  my $datasetIdValue_s = 0;
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $datasetId_s .= "CONST( rba_IoDiagPwr_ConfigType, RBA_IODIAGPWR_CONST_8 ) " . $nameDataSet_s .
    " = " . $datasetIdValue_s . ";\n";

    $datasetIdValue_s = $datasetIdValue_s + 1;
  } ## end foreach my $nameDataSet_s (...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  # Fill out the postbuild selectable signal tables section
  my $signalTablesSectionMrly_s = "";
  my $signalTablesSectionVltSply_s = "";
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    my $signalDataSetName_s = rba_IoDiagPwr_Ext::GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );

    if ( $cntrHash_ph->{'NumMrlySignals'} > 0 )
    {
      # create Mrly signal tables
      $signalTablesSectionMrly_s .=
        "static CONST(uint16, RBA_IODIAGPWR_CONST_16) signalTableMrly" . $signalDataSetName_s . "_cau16" . "[RBA_IODIAGPWR_NUM_SIGNALS_MRLY] =\n";
      $signalTablesSectionMrly_s .= "{" . "\n";
      my $signalTablesInnerSectionMrly_s = "";
      for ( my $i_s = 0; $i_s < $cntrHash_ph->{'NumMrlySignals'}; $i_s++ )
      {
        my $found_s = 0;

        # loop over the signals to find the matching for this array index
        foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Mrly'} } ) ) )
        {
          if ( $i_s == $ecucSignals_ph->{$nameDataSet_s}->{'Mrly'}->{$nameSignal_s}->{'rba_IoDiagPwr_SignalIdentifier'} )
          {

            # matching signal found
            $signalTablesInnerSectionMrly_s .= "    "
              . $ecucSignals_ph->{$nameDataSet_s}->{'Mrly'}->{$nameSignal_s}->{'ConfigDataArrayIndex'} . ","
              . " /* $nameSignal_s */" . "\n";
            $found_s = 1;
            last;
          } ## end if ( $i_s == $ecucMrlySignals_ph...
        } ## end foreach my $nameSignal_s ( ...
        if ( 0 == $found_s )
        {
          $signalTablesInnerSectionMrly_s .= "    0," . " /* index $i_s */" . "\n";
        }
      } ## end for ( my $i_s = 0; $i_s...

      # remove trailing comma (more complex due to C comment at the end)
      $signalTablesInnerSectionMrly_s = reverse $signalTablesInnerSectionMrly_s;
      $signalTablesInnerSectionMrly_s =~ s/\*\/ ,/\*\/  /;
      $signalTablesInnerSectionMrly_s = reverse $signalTablesInnerSectionMrly_s;
      $signalTablesSectionMrly_s .= $signalTablesInnerSectionMrly_s;
      $signalTablesSectionMrly_s .= "};" . "\n";
    }

    if ( $cntrHash_ph->{'NumVltSplySignals'} > 0 )
    {

      # create VltSply signal tables
      $signalTablesSectionVltSply_s .=
        "static CONST(uint16, RBA_IODIAGPWR_CONST_16) " . "signalTableVltSply" . $signalDataSetName_s . "_cau16" . "[RBA_IODIAGPWR_NUM_SIGNALS_VLTSPLY] =\n";
      $signalTablesSectionVltSply_s .= "{" . "\n";
      my $signalTablesInnerSectionVltSply_s = "";
      for ( my $i_s = 0; $i_s < $cntrHash_ph->{'NumVltSplySignals'}; $i_s++ )
      {
        my $found_s = 0;

        # loop over the signals to find the matching for this array index
        foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'VltSply'} } ) ) )
        {
          if ( $i_s == $ecucSignals_ph->{$nameDataSet_s}->{'VltSply'}->{$nameSignal_s}->{'rba_IoDiagPwr_SignalIdentifier'} )
          {

            # matching signal found
            $signalTablesInnerSectionVltSply_s .= "    "
              . $ecucSignals_ph->{$nameDataSet_s}->{'VltSply'}->{$nameSignal_s}->{'ConfigDataArrayIndex'} . ","
              . " /* $nameSignal_s */" . "\n";
            $found_s = 1;
            last;
          } ## end if ( $i_s == $ecucVltSplySignals_ph...
        } ## end foreach my $nameSignal_s ( ...
        if ( 0 == $found_s )
        {
          $signalTablesInnerSectionVltSply_s .= "    0," . " /* index $i_s */" . "\n";
        }
      } ## end for ( my $i_s = 0; $i_s...

      # remove trailing comma (more complex due to C comment at the end)
      $signalTablesInnerSectionVltSply_s = reverse $signalTablesInnerSectionVltSply_s;
      $signalTablesInnerSectionVltSply_s =~ s/\*\/ ,/\*\/  /;
      $signalTablesInnerSectionVltSply_s = reverse $signalTablesInnerSectionVltSply_s;
      $signalTablesSectionVltSply_s .= $signalTablesInnerSectionVltSply_s;
      $signalTablesSectionVltSply_s .= "};" . "\n";
    }
  } ## end foreach my $nameDataSet_s (...
  my $signalTablesSection_s = $signalTablesSectionMrly_s . $signalTablesSectionVltSply_s;
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_PBCFG_SIGNALTABLES\/>\n/$signalTablesSection_s/;

  # Fill out the postbuild selectable configuration data sets section
  my $datasetsSection_s = "";
  $datasetsSection_s .= "CONST(rba_IoDiagPwr_xPbConfig_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED)"
  . "rba_IoDiagPwr_ConfigSet_cast[ RBA_IODIAGPWR_NUM_CONFIGSETS ] =\n";
  $datasetsSection_s .= "{" . "\n";
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    my $signalDataSetName_s = rba_IoDiagPwr_Ext::GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );
    $datasetsSection_s .= "    {" . "\n";
    if ( $cntrHash_ph->{'NumMrlySignals'} > 0 )
    {
      $datasetsSection_s .= "        signalTableMrly" . $signalDataSetName_s . "_cau16" . ",\n";
    }
    else
    {
      $datasetsSection_s .= "        NULL_PTR" . ",\n";
    }
    if ( $cntrHash_ph->{'NumVltSplySignals'} > 0 )
    {
      $datasetsSection_s .= "        signalTableVltSply" . $signalDataSetName_s . "_cau16" . "\n";
    }
    else
    {
      $datasetsSection_s .= "        NULL_PTR" . "\n";
    }
    $datasetsSection_s .= "    }," . "\n";
  } ## end foreach my $nameDataSet_s (...
  $datasetsSection_s .= "};" . "\n";
  $datasetsSection_s =~ s/},\n}/}\n}/ ;
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_PBCFG_CONFIGSET_DATA\/>\n/$datasetsSection_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagPwr_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
}

#---------------------------------------------------------------------------------------------------
#
# GenerateCfgC
#
# Generates the pre-compile time source file
#
# parameters:
# 0: Source directory of the template file for this generator
# 1: Destination directory for the generated file
# 2: Reference to (already prepared) signal information
# 3: Reference to (already prepared) counter information
# 4: Reference to (already prepared) devices information
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GenerateCfgC
{

  # Store supplied information
  my $dirSource_s      = $_[0];
  my $dirDestination_s = $_[1];
  my $ecucSignals_ph   = $_[2];
  my $cntrHash_ph      = $_[3];
  my $ecucDevices_ph   = $_[4];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagPwr_Cfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagPwr', $dirSource_s . $nameTemplateFile_s );

  # Fill out the include section (tag: RBA_IODIAGPWR_CFG_INCLUDES)
  my $cfgIncludeSection_s = "";
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $deviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagPwr_DeviceHeader'};
    my $componentName_s  = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagPwr_DeviceCompName'};
    $cfgIncludeSection_s .= rba_IoDiagPwr_Ext::CreateInclude( $deviceHeader_s, $componentName_s );
  } ## end foreach my $nameDevice_s ( ...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_CFG_INCLUDES\/>\n/$cfgIncludeSection_s/;

  # Fill out the signal configuration section (tag: RBA_IODIAGPWR_CFG_LIST)
  # Signal configuration arrray for Mrly signals
  my $cfgSignalsSection_s .= "CONST(rba_IoDiagPwr_SigCfgMrly_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED) \\\n"
    . "    rba_IoDiagPwr_DiagSignalConfigMrly_cast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_MRLY] =" . "\n";
  $cfgSignalsSection_s .= "{" . "\n";
  my $cfgSignalsInnerSection_s .= "    { /* index 0 - entry used for call with signal w/o diagnosis configured */\n";
  $cfgSignalsInnerSection_s .= "        &rba_IoDiagPwr_DummyDeviceInterfaceMrly_cst," . "\n";
  $cfgSignalsInnerSection_s .= "        0," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        0x00u" . "\n";
  $cfgSignalsInnerSection_s .= "    }," . "\n";

  # Iterate over the signals and check if the assigned config array position (key 'ConfigDataArrayIndex')
  # of the signal matches the actual array position -> fill out the array position with the signal specific data
  for ( my $arrayPosition_s = 1; $arrayPosition_s < $cntrHash_ph->{'MrlyConfigDataArraySize'}; $arrayPosition_s++ )
  {
    my $isIndexFound_s = 0;
    foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
    {
      foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Mrly'} } ) ) )
      {
        my $ecucSignal_ph          = $ecucSignals_ph->{$nameDataSet_s}->{'Mrly'}->{$nameSignal_s};
        my $ecucSignalArrayIndex_s = $ecucSignal_ph->{'ConfigDataArrayIndex'};
        if ( ( $arrayPosition_s == $ecucSignalArrayIndex_s ) && ( $isIndexFound_s == 0 ) )
        {

          # signal for this entry found, set $isIndexFound_s to prevent finding the signal multiple times
          # in different config sets
          $isIndexFound_s = 1;
          $cfgSignalsInnerSection_s .= "    { /* index $arrayPosition_s - $nameSignal_s - $nameDataSet_s */" . "\n";

          my $ecucSignalConnection_ph = $ecucSignal_ph->{'rba_IoDiagPwr_ConnectedTo'}[0];
          my $device_s                = $ecucSignalConnection_ph->{'DeviceType'};
          my $deviceDescriptorMrly_s   = $ecucDevices_ph->{$device_s}->{'rba_IoDiagPwr_DeviceDescNameMrly'};
          $cfgSignalsInnerSection_s .= "        &" . "$deviceDescriptorMrly_s, /* Device: $device_s */" . "\n";
          my $signalIndex_s = $ecucSignal_ph->{'rba_IoDiagPwr_SignalIdentifier'};
          $signalIndex_s++;

          # create the signal macro for the device access
          my $signalMacro_s = "$ecucDevices_ph->{$device_s}->{'rba_IoDiagPwr_DeviceCompName'}";
          $signalMacro_s .= "Conf_";
          $signalMacro_s .= "$ecucDevices_ph->{$device_s}->{'rba_IoDiagPwr_DeviceCompName'}";
          $signalMacro_s .= "_SignalMrly_";
          $signalMacro_s .= "$nameSignal_s";

          $cfgSignalsInnerSection_s .= "        " . $signalMacro_s . ",\n";
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventSCG'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPwr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventSCG'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventSCB'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPwr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventSCB'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventOL'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPwr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventOL'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
          }

          $cfgSignalsInnerSection_s .= "        0x00u";
          if ( $ecucSignal_ph->{'rba_IoDiagPwr_RtePortGeneration'} == 1 )
          {
            $cfgSignalsInnerSection_s .= " | RBA_IODIAGPWR_CONF_RTE_PORT";
          }

          $cfgSignalsInnerSection_s .= "\n";
          $cfgSignalsInnerSection_s .= "    }," . "\n";
          $isIndexFound_s = 1;
          last;
        } ## end if ( ( $arrayPosition_s...
      } ## end foreach my $nameSignal_s ( ...
    } ## end foreach my $nameDataSet_s (...
  } ## end for ( my $arrayPosition_s...
  $cfgSignalsInnerSection_s =~ s/,$//;
  $cfgSignalsSection_s .= $cfgSignalsInnerSection_s;
  $cfgSignalsInnerSection_s = "";
  $cfgSignalsSection_s .= "};" . "\n";

  # Signal configuration arrray for VltSply signals
  $cfgSignalsSection_s .= "CONST(rba_IoDiagPwr_SigCfgVltSply_tst, RBA_IODIAGPWR_CONST_UNSPECIFIED) \\\n"
    . "    rba_IoDiagPwr_DiagSignalConfigVltSply_cast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_VLTSPLY] =" . "\n";
  $cfgSignalsSection_s .= "{" . "\n";
  $cfgSignalsInnerSection_s .= "    { /* index 0 - entry used for call with signal w/o diagnosis configured */\n";
  $cfgSignalsInnerSection_s .= "        &rba_IoDiagPwr_DummyDeviceInterfaceVltSply_cst," . "\n";
  $cfgSignalsInnerSection_s .= "        0," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        0x00u" . "\n";
  $cfgSignalsInnerSection_s .= "    }," . "\n";

  # Iterate over the signals and check if the assigned config array position (key 'ConfigDataArrayIndex') of the signal
  # matches the actual array position -> fill out the array position with the signal specific data
  for ( my $arrayPosition_s = 1; $arrayPosition_s < $cntrHash_ph->{'VltSplyConfigDataArraySize'}; $arrayPosition_s++ )
  {
    my $indexFound_s = 0;
    foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
    {
      foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'VltSply'} } ) ) )
      {
        my $ecucSignal_ph          = $ecucSignals_ph->{$nameDataSet_s}->{'VltSply'}->{$nameSignal_s};
        my $ecucSignalArrayIndex_s = $ecucSignal_ph->{'ConfigDataArrayIndex'};
        if ( ( $arrayPosition_s == $ecucSignalArrayIndex_s ) && ( $indexFound_s == 0 ) )
        {

          # signal for this entry found, set $isIndexFound_s to prevent finding the signal multiple times
          # in different config sets
          $indexFound_s = 1;
          $cfgSignalsInnerSection_s .= "    { /* index $arrayPosition_s - $nameSignal_s - $nameDataSet_s */" . "\n";

          my $ecucSignalConnection_ph = $ecucSignal_ph->{'rba_IoDiagPwr_ConnectedTo'}[0];
          my $device_s                = $ecucSignalConnection_ph->{'DeviceType'};
          my $deviceDescriptorVltSply_s   = $ecucDevices_ph->{$device_s}->{'rba_IoDiagPwr_DeviceDescNameVltSply'};
          $cfgSignalsInnerSection_s .= "        &" . "$deviceDescriptorVltSply_s, /* Device: $device_s */" . "\n";

          my $signalIndex_s = $ecucSignal_ph->{'rba_IoDiagPwr_SignalIdentifier'};
          $signalIndex_s++;

          # create the signal macro for the device access
          my $signalMacro_s = "$ecucDevices_ph->{$device_s}->{'rba_IoDiagPwr_DeviceCompName'}";
          $signalMacro_s .= "Conf_";
          $signalMacro_s .= "$ecucDevices_ph->{$device_s}->{'rba_IoDiagPwr_DeviceCompName'}";
          $signalMacro_s .= "_SignalVltSply_";
          $signalMacro_s .= "$nameSignal_s";

          $cfgSignalsInnerSection_s .= "        " . $signalMacro_s . ",\n";
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventSCG'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPwr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventSCG'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventOV'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPwr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventOV'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventOT'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPwr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventOT'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventUV'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPwr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventUV'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT" . ",\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventCollErr'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPwr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPwr_DiagDemEventCollErr'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPWR_CONF_NO_DEM_EVENT," . "\n";
          }

          $cfgSignalsInnerSection_s .= "        0x00u";
          if ( $ecucSignal_ph->{'rba_IoDiagPwr_RtePortGeneration'} == 1 )
          {
            $cfgSignalsInnerSection_s .= " | RBA_IODIAGPWR_CONF_RTE_PORT";
          }

          $cfgSignalsInnerSection_s .= "\n";
          $cfgSignalsInnerSection_s .= "    }," . "\n";
          $indexFound_s = 1;
          last;
        } ## end if ( ( $arrayPosition_s...
      } ## end foreach my $nameSignal_s ( ...
    } ## end foreach my $nameDataSet_s (...
  } ## end for ( my $arrayPosition_s...
  $cfgSignalsInnerSection_s =~ s/,$//;
  $cfgSignalsSection_s .= $cfgSignalsInnerSection_s;
  $cfgSignalsSection_s .= "};" . "\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_CFG_LIST\/>\n/$cfgSignalsSection_s/;

  # Fill out the signal variables section (tag: RBA_IODIAGPWR_SIG_VAR)
  my $cfgSignalVariables_s = "";
  $cfgSignalVariables_s .= "VAR(rba_IoDiagPwr_SigValMrly_tst, RBA_IODIAGPWR_VAR_POWER_ON_CLEARED_UNSPECIFIED) "
    . "rba_IoDiagPwr_MrlyDiagSignal_ast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_MRLY];\n";
  $cfgSignalVariables_s .= "VAR(rba_IoDiagPwr_SigValVltSply_tst, RBA_IODIAGPWR_VAR_POWER_ON_CLEARED_UNSPECIFIED) "
    . "rba_IoDiagPwr_VltSplyDiagSignal_ast[RBA_IODIAGPWR_CONFIG_TABLE_ENTRIES_VLTSPLY];\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPWR_SIG_VAR\/>\n/$cfgSignalVariables_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagPwr_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateCfgC

#---------------------------------------------------------------------------------------------------
#
# GetGeneral
#
# Checks the validity of the general configuration data and stores it in a more efficient structure
#
# parameters:
# 0: Name of the invoking action
# 1: Reference to the (complete) configuration hash
#
# return value:
# 0: Hash with general information
#
#---------------------------------------------------------------------------------------------------
sub GetGeneral
{

  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my %result_h = ();

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoDiagPwr_General'};
  if ( !defined($ecucGeneral_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
  }

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoDiagPwr_VersionInfoApi'};
  if ( !defined($ecucVersionInfoApi_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
  }
  $result_h{'rba_IoDiagPwr_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'} );

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoDiagPwr_DevErrorDetect'};
  if ( !defined($ecucDevErrorDetect_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
  }
  $result_h{'rba_IoDiagPwr_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );

  return %result_h;
} ## end sub GetGeneral

#---------------------------------------------------------------------------------------------------
#
# GenerateEmptyFiles
#
# Generates empty template files
#
# parameters:
# 0: Name of the invoking action
# 1: Source directory of the template file for this generator
# 2: Destination directory for the generated file
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GenerateEmptyFiles
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirDestination_s = $_[1];

  # Create empty file rba_IoDiagPwr_PBcfg.c
  my $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  my $nameGenFile_s     = 'rba_IoDiagPwr_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagPwr_PBcfg.h
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoDiagPwr_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagPwr_Cfg.c
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoDiagPwr_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoDiagPwr_Cfg.h
  $contentsGenFile_s = "#ifndef RBA_IODIAGPWR_CFG_H\n#define RBA_IODIAGPWR_CFG_H\n";
  $contentsGenFile_s .= rba_IoDiagPwr_Ext::CreateDefine( 'RBA_IODIAGPWR_CFG_MODULE_ACTIVE', 'STD_OFF' );
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s = 'rba_IoDiagPwr_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagPwr_Report.html
  $contentsGenFile_s = "Empty file due to deactivated component\n";
  $nameGenFile_s     = 'rba_IoDiagPwr_Report.html';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

} ## end sub GenerateEmptyFiles

#---------------------------------------------------------------------------------------------------
#
# GenerateSWCD
#
# Generates the SWCD arxml file
#
# parameters:
# 0: Name of the invoking action
# 1: Source directory of the template file for this generator
# 2: Destination directory for the generated file
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GenerateSWCD
{

  # for future use
}

#---------------------------------------------------------------------------------------------------
#
# GetDevices
#
# Checks the validity of the forwarded device information and stores them in a more efficient structure
#
# parameters:
# 0: Name of the invoking action
# 1: Reference to the (complete) configuration hash
#
# return value:
# 0: Hash with device information
#
#---------------------------------------------------------------------------------------------------
sub GetDevices
{

  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my %result_h = ();

  # Get device information from ECUC values and store them in normalized form
  my $ecucDevice_pa = $ecuc_ph->{'rba_IoDiagPwr_Device'};
  if ( !defined($ecucDevice_pa) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No device information found in ECU configuration parameters!");
  }
  %result_h =
    rba_IoDiagPwr_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDevice_pa, 'rba_IoDiagPwr_Device',
    'rba_IoDiagPwr_Device__KEY' );
  my $nrDevices_s = keys(%result_h);
  if ( $nrDevices_s < 1 )
  {
    conf_process::Exit(
      "ERROR ($nameAction_s): At least one device must be defined in the " . "ECU configuration parameters!" );
  }
  foreach my $nameDevice_s ( sort( keys(%result_h) ) )
  {
    my $ecucDevice_ph = $result_h{$nameDevice_s};
    my %resultDevice_h;

    # Validate device short name
    if ( ( length($nameDevice_s) == 0 ) || !( $nameDevice_s =~ /^[A-Za-z_][A-Za-z0-9_]*$/ ) )
    {
      conf_process::Exit(
        "ERROR ($nameAction_s): The device name \"$nameDevice_s\" contains " . "invalid characters or is empty!" );
    }

    # Validate and store device driver's component name
    my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoDiagPwr_DeviceCompName'};
    if ( !defined($ecucDeviceCompName_ph) )
    {
      conf_process::Exit("ERROR ($nameAction_s): No driver component name found for device \"$nameDevice_s\"!");
    }
    my $ecucDeviceCompName_s = $ecucDeviceCompName_ph->{'content'};
    if ( ( length($ecucDeviceCompName_s) == 0 ) || !( $ecucDeviceCompName_s =~ /^[A-Za-z_][A-Za-z0-9_]*$/ ) )
    {
      conf_process::Exit( "ERROR ($nameAction_s): The drive component name for device \"$nameDevice_s\" contains "
          . "invalid characters or is empty!" );
    }
    $resultDevice_h{'rba_IoDiagPwr_DeviceCompName'} = $ecucDeviceCompName_s;

    # Validate and store Mrly device descriptor name
    my $ecucDeviceDescNameMrly_ph = $ecucDevice_ph->{'rba_IoDiagPwr_DeviceDescNameMrly'};
    if ( defined($ecucDeviceDescNameMrly_ph) )
    {
      my $ecucDeviceDescNameMrly_s = $ecucDeviceDescNameMrly_ph->{'content'};
      if ( ( length($ecucDeviceDescNameMrly_s) == 0 ) || !( $ecucDeviceDescNameMrly_s =~ /^[A-Za-z_][A-Za-z0-9_]*$/ ) )
      {
        conf_process::Exit( "ERROR ($nameAction_s): The Mrly descriptor name for device \"$nameDevice_s\" contains "
            . "invalid characters or is empty!" );
      }
      $resultDevice_h{'rba_IoDiagPwr_DeviceDescNameMrly'} = $ecucDeviceDescNameMrly_s;
    } ## end if ( defined($ecucDeviceDescNameMrly_ph...

    # Validate and store VltSply device descriptor name
    my $ecucDeviceDescNameVltSply_ph = $ecucDevice_ph->{'rba_IoDiagPwr_DeviceDescNameVltSply'};
    if ( defined($ecucDeviceDescNameVltSply_ph) )
    {
      my $ecucDeviceDescNameVltSply_s = $ecucDeviceDescNameVltSply_ph->{'content'};
      if ( ( length($ecucDeviceDescNameVltSply_s) == 0 ) || !( $ecucDeviceDescNameVltSply_s =~ /^[A-Za-z_][A-Za-z0-9_]*$/ ) )
      {
        conf_process::Exit( "ERROR ($nameAction_s): The VltSply descriptor name for device \"$nameDevice_s\" contains "
            . "invalid characters or is empty!" );
      }
      $resultDevice_h{'rba_IoDiagPwr_DeviceDescNameVltSply'} = $ecucDeviceDescNameVltSply_s;
    } ## end if ( defined($ecucDeviceDescNameVltSply_ph...

    # Validate and store device header file name
    my $ecucDeviceHeader_ph = $ecucDevice_ph->{'rba_IoDiagPwr_DeviceHeader'};
    if ( !defined($ecucDeviceHeader_ph) )
    {
      conf_process::Exit("ERROR ($nameAction_s): No header file name found for device \"$nameDevice_s\"!");
    }
    my $ecucDeviceHeader_s = $ecucDeviceHeader_ph->{'content'};
    if ( ( length($ecucDeviceHeader_s) == 0 )
      || !( $ecucDeviceHeader_s =~ /^[A-Za-z_][A-Za-z0-9_]*\.h$/ ) )
    {
      conf_process::Exit( "ERROR ($nameAction_s): The header file name for device \"$nameDevice_s\" contains "
          . "invalid characters or is empty!" );
    } ## end if ( ( length($ecucDeviceHeader_s...
    $resultDevice_h{'rba_IoDiagPwr_DeviceHeader'} = $ecucDeviceHeader_s;

    # Validation of this device is finished
    # -> replace the original device data structure with the simplified structure prepared above
    $result_h{$nameDevice_s} = \%resultDevice_h;
  } ## end foreach my $nameDevice_s ( ...

  # Return result
  return %result_h;
} ## end sub GetDevices

#---------------------------------------------------------------------------------------------------
#
# GetSignals
#
# Checks the validity of the forwarded signals and stores them in a more efficient structure
# It also adds the parameter DiagnosisRequested to a specific signal to indicate
# if a diagnosis container is present at the signals configuration (set to 1, 0 otherwise)
#
# parameters:
# 0: Name of the invoking action
# 1: Reference to the (complete) configuration hash
# 2: Reference to the hash with device information
#
# return value:
# 0: Hash with signal information
#
#---------------------------------------------------------------------------------------------------
sub GetSignals
{

  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my $devices_ph   = $_[2];
  my %result_h = ();

  # Get the configuration data sets from ECUC values and store them in normalized form
  my $ecucDataSets_pa = $ecuc_ph->{'rba_IoDiagPwr_ConfigSet'};
  if ( !defined($ecucDataSets_pa) )
  {
    conf_process::Exit(
      "ERROR ($nameAction_s): No configuration data set section found in ECU configuration parameters!");
  }

  my %ecucDataSetsSignals_h =
    rba_IoDiagPwr_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoDiagPwr_ConfigSet',
    'rba_IoDiagPwr_ConfigSet__KEY' );
  my $numDataSets_s = keys(%ecucDataSetsSignals_h);

  if ( $numDataSets_s < 1 )
  {
    conf_process::Exit(
      "ERROR ($nameAction_s): At least one configuration data set must be defined in the ECU configuration parameters!"
    );
  }

  my @signalTypes_a = ( "Mrly", "VltSply" );
  my %ecucConfig_h;

  # Store the signal information in a hash based structure
  foreach my $signalType_s (@signalTypes_a)
  {
    foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
    {
      my %ecucSignals_h = rba_IoDiagPwr_Ext::GetHashFromKeyedArray(
        $nameAction_s,
        $ecucDataSetsSignals_h{$nameDataSet_s}->{ 'rba_IoDiagPwr_Signal' . $signalType_s },
        'rba_IoDiagPwr_Signal' . $signalType_s,
        'rba_IoDiagPwr_Signal' . $signalType_s . '__KEY'
      );
      $ecucConfig_h{$nameDataSet_s}->{ 'rba_IoDiagPwr_Signal' . $signalType_s } = \%ecucSignals_h;
    }
  }

  @signalTypes_a = ( "Mrly", "VltSply" );
  foreach my $signalType_s (@signalTypes_a)
  {
    # Validate signal-specific settings (also across data sets where necessary)
    foreach my $nameDataSet_s ( sort( keys(%ecucConfig_h) ) )
    {
      # Validate data set short name
      if ( ( length($nameDataSet_s) == 0 ) || !( $nameDataSet_s =~ /^[A-Za-z_][A-Za-z0-9_]*$/ ) )
      {
        conf_process::Exit( "ERROR ($nameAction_s): The data set name \"$nameDataSet_s\" contains "
            . "invalid characters or is empty!" );
      }

      # store at least an empty hash for each signal type in result hash to avoid 0 length arrays in case no signals
      $result_h{$nameDataSet_s}->{$signalType_s} = ();

      foreach my $nameSignal_s (
        sort( keys( %{ $ecucConfig_h{$nameDataSet_s}->{ 'rba_IoDiagPwr_Signal' . $signalType_s } } ) ) )
      {
        my $ecucSignal_ph = $ecucConfig_h{$nameDataSet_s}->{ 'rba_IoDiagPwr_Signal' . $signalType_s }->{$nameSignal_s};
        my %ecucSignal_h;

        # Validate signal short names
        if ( ( length($nameSignal_s) == 0 ) || ( $nameSignal_s =~ /[^A-Za-z0-9_]/ ) )
        {
          conf_process::Exit( "ERROR ($nameAction_s): The \"$signalType_s\" signal name \"$nameSignal_s\" in data "
              . "set \"$nameDataSet_s\" contains invalid characters or is empty!" );
        }

        # Validate and store electric fault assignments
        # Depends on signalType_s
        my @diagFaultDemEventParameters_a;
        if ( $signalType_s eq 'VltSply' )
        {
          @diagFaultDemEventParameters_a = (
            'rba_IoDiagPwr_DiagDemEventOV', 'rba_IoDiagPwr_DiagDemEventSCG',
            'rba_IoDiagPwr_DiagDemEventUV', 'rba_IoDiagPwr_DiagDemEventOT',
            'rba_IoDiagPwr_DiagDemEventCollErr'
          );
        }
        else
        {
          @diagFaultDemEventParameters_a = (
            'rba_IoDiagPwr_DiagDemEventSCB', 'rba_IoDiagPwr_DiagDemEventSCG',
            'rba_IoDiagPwr_DiagDemEventOL'
          );
        }

        foreach my $diagFaultDemEventParameter_s (@diagFaultDemEventParameters_a)
        {
          my $diagFaultDemEvent_s;
          $diagFaultDemEvent_s =
            $ecucSignal_ph->{$diagFaultDemEventParameter_s}->{'content'};
          if ( defined($diagFaultDemEvent_s) )
          {
            $diagFaultDemEvent_s =~ /.*\/([^\/]+$)/;
            $ecucSignal_h{$diagFaultDemEventParameter_s} = $1;
          }
        } ## end foreach my $diagFaultDemEventParameter_s...

        # Validate and store connectors
        my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoDiagPwr_ConnectedTo'};
        if ( !defined($ecucSignalConnectedTo_pa) || ( @{$ecucSignalConnectedTo_pa} == 0 ) )
        {
          conf_process::Exit( "ERROR ($nameAction_s): No connection information found for "
              . "\"$signalType_s\" signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!" );
        }
        foreach my $ecucSignalConnectedTo_ph ( @{$ecucSignalConnectedTo_pa} )
        {
          # Check whether each connection matches the connection pattern
          my $ecucSignalConnectedTo_s = $ecucSignalConnectedTo_ph->{'content'};
          if ( $ecucSignalConnectedTo_s !~ m/(^[A-Z][A-Z,a-z,0-9]*?)_.*/ )
          {
            conf_process::Exit( "ERROR ($nameAction_s): The connection "
                . "specification \"$ecucSignalConnectedTo_s\" of \"$signalType_s\" signal \"$nameSignal_s\" in "
                . "data set \"$nameDataSet_s\" does not match the pattern for valid connection specifications!" );
          } ## end if ( $ecucSignalConnectedTo_s...
          else
          {
            my %ecucSignalConnectedTo_h = ( 'DeviceType' => $1 );
            $ecucSignalConnectedTo_ph = \%ecucSignalConnectedTo_h;
          }
        } ## end foreach my $ecucSignalConnectedTo_ph...
        foreach my $ecucSignalConnectedTo_ph ( @{$ecucSignalConnectedTo_pa} )
        {
          # Check each connection
          my $ecucSignalDeviceType_s = $ecucSignalConnectedTo_ph->{'DeviceType'};
          if ( !exists( $devices_ph->{$ecucSignalDeviceType_s} ) )
          {
            conf_process::Exit( "ERROR ($nameAction_s): The device type \"$ecucSignalDeviceType_s\" "
                . "configured for \"$signalType_s\" signal \"$nameSignal_s\" in " . "data set \"$nameDataSet_s\" does not exist in this project!"
            );
          } ## end if ( !exists( $devices_ph...
          if ( $ecucSignalDeviceType_s ne $ecucSignalConnectedTo_pa->[0]->{'DeviceType'} )
          {
            conf_process::Exit( "ERROR ($nameAction_s): Not all connections configured for \"$signalType_s\" "
                . "signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" specify the same device!" );
          }
          if (
            !defined( $devices_ph->{$ecucSignalDeviceType_s}->{ 'rba_IoDiagPwr_DeviceDescName' . $signalType_s } ) )
          {
            conf_process::Exit( "ERROR ($nameAction_s): The device type \"$ecucSignalDeviceType_s\" "
                . "configured for \"$signalType_s\" signal \"$nameSignal_s\" in " . "data set \"$nameDataSet_s\" does not provide "
                . "a device descriptor for \"$signalType_s\" signals!" );
          } ## end if ( !defined( $devices_ph...
        } ## end foreach my $ecucSignalConnectedTo_ph...
        $ecucSignal_h{'rba_IoDiagPwr_ConnectedTo'} = $ecucSignalConnectedTo_pa;

        # Validate and store signal identifier setting
        my $ecucSignalIdentifier_ph = $ecucSignal_ph->{'rba_IoDiagPwr_SignalIdentifier'};
        if ( !defined($ecucSignalIdentifier_ph) )
        {
          conf_process::Exit( "ERROR ($nameAction_s): No signal identifier setting found "
              . "for \"$signalType_s\" signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!" );
        }
        my $ecucSignalIdentifier_s = $ecucSignalIdentifier_ph->{'content'};
        if ( $ecucSignalIdentifier_s !~ m/^\d+$/ )
        {
          conf_process::Exit( "ERROR ($nameAction_s): The signal identifier "
              . "specification \"$ecucSignalIdentifier_s\" of signal \"$nameSignal_s\" in "
              . "data set \"$nameDataSet_s\" does not match the pattern for valid identifier specifications!" );
        } ## end if ( $ecucSignalIdentifier_s...
        else
        {
          $ecucSignal_h{'rba_IoDiagPwr_SignalIdentifier'} = $ecucSignalIdentifier_s;
        }

        # Validate and store Rte port generation setting
        my $ecucSignalRtePortGeneration_s =
          $ecucSignal_ph->{'rba_IoDiagPwr_RtePortGeneration'}->{'content'};
        if ( defined($ecucSignalRtePortGeneration_s) )
        {
          $ecucSignalRtePortGeneration_s = conf_process::GetBoolean($ecucSignalRtePortGeneration_s);
        }
        else
        {
          $ecucSignalRtePortGeneration_s = 0;    # default value: no Rte port is generated
        }
        $ecucSignal_h{'rba_IoDiagPwr_RtePortGeneration'} = $ecucSignalRtePortGeneration_s;

        # Ensure that all configuration data sets contain exactly the same set of valid signal names
        # by looping over all data sets and check for the signal, if it is missing create the signal with
        # diagnosis deactivated
        foreach my $nameConfigSet_s ( sort( keys(%ecucConfig_h) ) )
        {
          if (
            !defined( $ecucConfig_h{$nameConfigSet_s}->{ 'rba_IoDiagPwr_Signal' . $signalType_s }->{$nameSignal_s} ) )
          {
            $result_h{$nameConfigSet_s}->{$signalType_s}->{$nameSignal_s}->{'rba_IoDiagPwr_SignalIdentifier'} = $ecucSignalIdentifier_s;
            $result_h{$nameConfigSet_s}->{$signalType_s}->{$nameSignal_s}->{'rba_IoDiagPwr_RtePortGeneration'} = 0;
            $result_h{$nameConfigSet_s}->{$signalType_s}->{$nameSignal_s}->{'rba_IoDiagPwr_ConnectedTo'}[0]->{'DeviceType'} = '-';
          }
        }

        # Validation of this signal is finished
        # -> replace the original signal data structure with the simplified structure prepared above
        $result_h{$nameDataSet_s}->{$signalType_s}->{$nameSignal_s} = \%ecucSignal_h;
      } ## end foreach my $nameSignal_s ( ...
    } ## end foreach my $nameDataSet_s (...
  }

  # Check that there are no Mrly and VltSply signals with the same name
  foreach my $nameDataSet_s ( sort( keys(%result_h) ) )
  {
    foreach my $nameMrlySignal_s ( sort( keys( %{ $result_h{$nameDataSet_s}->{'Mrly'} } ) ) )
    {
      foreach my $nameVltSplySignal_s ( sort( keys( %{ $result_h{$nameDataSet_s}->{'VltSply'} } ) ) )
      {
        if ( $nameMrlySignal_s eq $nameVltSplySignal_s )
        {
          conf_process::Exit( "ERROR ($nameAction_s): A Mrly signal and a VltSply signal have the same "
              . "name \"$nameMrlySignal_s\""
              . " This is not supported!" );
        }
      }
    }
  } ## end foreach my $nameDataSet_s (...

  return %result_h;

} ## end sub GetSignals

#-- End package
{
1;
}
__END__
