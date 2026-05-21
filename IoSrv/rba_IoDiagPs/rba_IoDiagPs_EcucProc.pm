#
###################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
###################################################################################################
#

package rba_IoDiagPs_EcucProc;

use strict;
use warnings;
use conf_process;

#**********************************************************************************************************************
# Constants
#**********************************************************************************************************************
use constant RBA_IODIAGPS_SW_MAJOR_VERSION =>  6;
use constant RBA_IODIAGPS_SW_MINOR_VERSION => 17;
use constant RBA_IODIAGPS_SW_PATCH_VERSION =>  0;

use constant RBA_IODIAGPS_SIGTYPE_DIO  => 0;
use constant RBA_IODIAGPS_SIGTYPE_PWM  => 1;
use constant RBA_IODIAGPS_SIGTYPE_CDRV => 2;

#-- Module functionality

###################################################################################################
# Actions
###################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# Prepare:
#    Push information to Dem
#    Push Dem event references to own BDOM
#
# Parameters:
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------

sub Prepare
{
  my $dirScripts_s = $_[2];

  # Include additional helper routines for this action
  require( $dirScripts_s . 'rba_IoDiagPs_Ext.pm' );

  # Create initial log entry
  my $nameAction_s = 'rba_IoDiagPs_Forward';
  conf_process::Log( "Starting action \"$nameAction_s\"." );

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop( 'rba_IoDiagPs' );

  if ( defined( $ecuc_ph ))
  {
    # Get the configuration data sets from ECUC values
    my $ecucDataSets_pa = $ecuc_ph->{ 'rba_IoDiagPs_ConfigSet' };

    my %ecucDataSetsSignals_h =
      rba_IoDiagPs_Ext::GetHashFromKeyedArray( $nameAction_s,
                                               $ecucDataSets_pa,
                                               'rba_IoDiagPs_ConfigSet',
                                               'rba_IoDiagPs_ConfigSet__KEY' );

    my %forwardedDemEvents_h = ();
    my %monitoredComp_h = ();
    my %monitoredCompOther_h = ();

    # Prepare Dio, Pwm and Cdrv signals
    # loop over all signal types
    foreach my $signalType_s ( "Dio", "Pwm", "Cdrv" )
    {
      $monitoredComp_h{$signalType_s} = ();
      $monitoredCompOther_h{$signalType_s} = ();

      foreach my $nameDataSet_s ( sort( keys( %ecucDataSetsSignals_h )))
      {
        # Loop over all signal type arrays which contain the signal data set hashes
        foreach my $signalDataSet_pa ( $ecucDataSetsSignals_h{ $nameDataSet_s }->{ 'rba_IoDiagPs_Signal' . $signalType_s })
        {
          # loop over all signal data sets
          foreach my $signalDataSet_ph (@{ $signalDataSet_pa })
          {
            my $monitoredComp_s;
            my $monitoredCompOther_s;
            my $isPushNeeded = 0;

            # Validate dynamic Dem event creation parameter
            foreach my $elecFault_s ( 'SCB', 'SCG', 'OL', 'OT' )
            {
              my $dynDiagCreate_s;

              if (( $signalType_s eq 'Dio') or ( $signalType_s eq 'Pwm' ))
              {
                # It is a Dio/Pwm signal - get the diagnosis container
                if ( defined( $signalDataSet_ph->{ 'rba_IoDiagPs_Diag' }->{ 'rba_IoDiagPs_Diag__KEY' }))
                {
                  $dynDiagCreate_s =
                    $signalDataSet_ph->
                    { 'rba_IoDiagPs_Diag' }->
                    { 'rba_IoDiagPs_DynCreate_RBA_IODIAGPS_' . $elecFault_s }->{ 'content' };

                  $monitoredComp_s =
                    $signalDataSet_ph->
                    { 'rba_IoDiagPs_Diag' }->
                    { 'rba_IoDiagPs_DiagMonitoredComp' }->{ 'content' };

                  $monitoredCompOther_s =
                    $signalDataSet_ph->
                    { 'rba_IoDiagPs_Diag' }->
                    { 'rba_IoDiagPs_DiagMonitoredCompOther' }->{ 'content' };
                }
              }
              else
              {
                # it is a Cdrv signal
                $dynDiagCreate_s =
                  $signalDataSet_ph->{ 'rba_IoDiagPs_DynCreate_RBA_IODIAGPS_' . $elecFault_s }->{ 'content' };

                $monitoredComp_s =
                  $signalDataSet_ph->{ 'rba_IoDiagPs_DiagMonitoredComp' }->{ 'content' };

                $monitoredCompOther_s =
                  $signalDataSet_ph->{ 'rba_IoDiagPs_DiagMonitoredCompOther' }->{ 'content' };
              }

              # Check DynCreate parameter value
              if ( defined( $dynDiagCreate_s ))
              {
                if (( $dynDiagCreate_s ne 'Disabled' ) and
                    ( $dynDiagCreate_s ne 'Standard' ))
                {
                  conf_process::Exit( "ERROR ($nameAction_s): The value of parameter \"rba_IoDiagPs_DynCreate_RBA_IODIAGPS_$elecFault_s\""
                    . "is \"$dynDiagCreate_s\" which is not supported!" );
                }
                elsif ( $dynDiagCreate_s eq 'Standard' )
                {
                  # Name of Dem event which should be generated
                  my $signalName_s = $signalDataSet_ph->{ 'rba_IoDiagPs_Signal' .  $signalType_s . '__KEY' }->{'content'};
                  my $demEventName_s = 'RBA_IODIAGPS_' . $signalName_s . '_' . $elecFault_s;

                  # Dem event reference which has to be inserted into own BDOM
                  my %demEventRef_h = ();
                  $demEventRef_h{ 'content' } = '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemConfigSet/RBA_IODIAGPS_' . $signalName_s . '_' . $elecFault_s;

                  # insert Dem event reference into signal hash
                  if (( $signalType_s eq 'Dio') or ( $signalType_s eq 'Pwm' ))
                  {
                    # It is a Dio/Pwm signal
                    if ( defined( $signalDataSet_ph->{ 'rba_IoDiagPs_Diag' }->{ 'rba_IoDiagPs_Diag__KEY' }))
                    {
                      # diagnosis container defined - set Dem event reference
                      $signalDataSet_ph->{ 'rba_IoDiagPs_Diag' }->{ 'rba_IoDiagPs_DiagDemEvent' . $elecFault_s } = \%demEventRef_h;
                    }
                  }
                  else
                  {
                    # it is a Cdrv signal
                    $signalDataSet_ph->{ 'rba_IoDiagPs_DiagDemEvent' . $elecFault_s } = \%demEventRef_h;
                  }

                  # check if Dem event has already been forwarded to Dem before
                  if ( ! exists $forwardedDemEvents_h{ $demEventName_s })
                  {
                    # no! put it into hash
                    $forwardedDemEvents_h{ $demEventName_s } = $elecFault_s;

                    # forward it to Dem
                    PushToDem( $demEventName_s, $elecFault_s, $signalName_s, $monitoredComp_s, $monitoredCompOther_s );
                  }

                  # we have to insert a Dem reference
                  $isPushNeeded = 1;
                }
              }
            } ## end foreach my $elecFauls_s...

             # check if any Dem event references have to be pushed to own BDOM
            if ( 1 == $isPushNeeded )
            {
              # dynamic Dem event generation is needed:
              # - validate monitored comp and monitored comp other
              # - push to own BDOM necessary
              my @ecucDeviceSignals_a  = ();

              #
              # validate monitoredComp and monitoredCompOther entries
              #
              # check if $monitoredComp_s is defined
              if ( ! defined($monitoredComp_s))
              {
                # monitoredComp is not defined
                conf_process::Exit( "ERROR ($nameAction_s): The value of parameter \"rba_IoDiagPs_DiagMonitoredComp\""
                  . " is undefined but is Fxd relevant and must be entered." );
              }
              elsif ( $monitoredComp_s =~ /other_component/ )
              {
                # check for entry other_component - if found $monitoredCompOther_s has to contain a string.
                if (( ! defined($monitoredCompOther_s)) or ($monitoredCompOther_s eq ''))
                {
                  # monitoredComp is not defined or is empty
                  conf_process::Exit( "ERROR ($nameAction_s): The value of parameter \"rba_IoDiagPs_DiagMonitoredComp\""
                    . " is set to \"other_component\" but \"rba_IoDiagPs_DiagMonitoredCompOther\" is not entered." );
                }
              }
              else
              {
                # monitoredComp contains entry other than other_component => monitoredCompOther has to be undefined or empty string
                if (( defined( $monitoredCompOther_s )) and ( $monitoredCompOther_s ne '' ))
                {
                  # monitoredComp is defined as something else than other_comp but monitoredCompOther is not empty
                  conf_process::Exit( "ERROR ($nameAction_s): The value of parameter \"rba_IoDiagPs_DiagMonitoredCompOther\""
                    . " must be empty since \"rba_IoDiagPs_DiagMonitoredComp\" is set to something not \"other_component\"." );
                }
              }

              # check if monitoredComp is identical over all post build data sets
              if ( ! exists $monitoredComp_h{ $signalType_s }{$signalDataSet_ph->{'rba_IoDiagPs_Signal' . $signalType_s . '__KEY'}->{'content'}})
              {
                # signal identifier does not exist in $monitoredComp_h - enter it
                $monitoredComp_h{ $signalType_s }{$signalDataSet_ph->{'rba_IoDiagPs_Signal' . $signalType_s . '__KEY'}->{'content'}} = $monitoredComp_s;
              }
              else
              {
                # signal identifier exits - check if monitoredComp entry is same
                if ( $monitoredComp_h{ $signalType_s }{$signalDataSet_ph->{'rba_IoDiagPs_Signal' . $signalType_s . '__KEY'}->{'content'}} ne $monitoredComp_s )
                {
                  conf_process::Exit( "ERROR ($nameAction_s): The value of parameter \"rba_IoDiagPs_DiagMonitoredComp\""
                    . " for $signalType_s signal id " . $signalDataSet_ph->{'rba_IoDiagPs_Signal' . $signalType_s . '__KEY'}->{'content'}
                    . " is not the same for all post build data sets." );
                }
              }

              # check if monitoredCompOther is identical over all post build data sets
              if ( ! exists $monitoredCompOther_h{ $signalType_s }{$signalDataSet_ph->{'rba_IoDiagPs_Signal' . $signalType_s . '__KEY'}->{'content'}})
              {
                # signal identifer does not exist in $monitoredComp_h - enter it
                $monitoredCompOther_h{ $signalType_s }{$signalDataSet_ph->{'rba_IoDiagPs_Signal' . $signalType_s . '__KEY'}->{'content'}} = $monitoredCompOther_s;
              }
              else
              {
                # signal identifier exits - check if monitoredCompOther entry is same
                if ( $monitoredCompOther_h{ $signalType_s }{$signalDataSet_ph->{'rba_IoDiagPs_Signal' . $signalType_s . '__KEY'}->{'content'}} ne $monitoredCompOther_s )
                {
                  conf_process::Exit( "ERROR ($nameAction_s): The value of parameter \"rba_IoDiagPs_DiagMonitoredCompOther\""
                    . " for $signalType_s signal id " . $signalDataSet_ph->{'rba_IoDiagPs_Signal' . $signalType_s . '__KEY'}->{'content'}
                    . " is not the same for all post build data sets." );
                }
              }

              # It is a Dio/Pwm signal
              if (( $signalType_s eq 'Dio') or ( $signalType_s eq 'Pwm' ))
              {
                if ( defined( $signalDataSet_ph->{ 'rba_IoDiagPs_Diag' }->{ 'rba_IoDiagPs_Diag__KEY' }))
                {
                  # delete ConnectedTo entry to avoid merge conflicts
                  delete $signalDataSet_ph->{'rba_IoDiagPs_ConnectedTo'};
                }
              }
              else
              {
                # delete ConnectedTo entry to avoid merge conflicts
                delete $signalDataSet_ph->{'rba_IoDiagPs_ConnectedTo'};

                # delete rba_IoDiagPs_Diag entry to avoid merge conflicts
                delete $signalDataSet_ph->{'rba_IoDiagPs_Diag'};
              }

              push( @ecucDeviceSignals_a, $signalDataSet_ph );

              my %ecucDevicePushData_h = (
                'rba_IoDiagPs__KEY'      => { 'content' => 'rba_IoDiagPs' },
                'rba_IoDiagPs_ConfigSet' => { 'rba_IoDiagPs_ConfigSet__KEY' => { 'content' => $nameDataSet_s },
                'rba_IoDiagPs_Signal' . $signalType_s => \@ecucDeviceSignals_a });

              conf_process::Push( 'rba_IoDiapPs',
                                  ['rba_IoDiagPs'],
                                  [\%ecucDevicePushData_h],
                                  "/RB/RBA/rba_IoDiagPs/EcucModuleDefs");
            }
          } ## end foreach my $signalDataSet_ph...
        }
      }
    }
  }

  # Create final log entry
  conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# PushToDem: Generate a valid Dem BDOM entry and push it to Dem
#
# Parameters:
# $_[0]: Dem event name
# $_[1]: Electrical fault
#----------------------------------------------------------------------------------------------------------------------

sub PushToDem
{
  my $nameDemEvent_s       = $_[0];
  my $elecFault_s          = $_[1];
  my $nameSignal_s         = $_[2];
  my $monitoredComp_s      = $_[3];
  my $monitoredCompOther_s = $_[4];

  my %olDescription_h =
  (
    'Description' => 'Open load error at signal ' . $nameSignal_s,
    'FailCriterion' => 'Information "open load error" set by power stage device driver for signal ' . $nameSignal_s,
    'PassCriterion' => 'Information "open load error" not set by power stage device driver for signal ' . $nameSignal_s,
    'EnableCondition' => 'Information "open load error testable" set by power stage device driver for signal ' . $nameSignal_s,
    'MonitoringStrategy' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/detected_by_monitoring_power_stage_for_open_circuit',
  );

  my %scbDescription_h =
  (
    'Description' => 'Short circuit to battery error at signal ' . $nameSignal_s,
    'FailCriterion' => 'Information "short circuit to battery error" set by power stage device driver for signal ' . $nameSignal_s,
    'PassCriterion' => 'Information "short circuit to battery error" not set by power stage device driver for signal ' . $nameSignal_s,
    'EnableCondition' => 'Information "short circuit to battery error testable" set by power stage device driver for signal ' . $nameSignal_s,
    'MonitoringStrategy' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/detected_by_monitoring_power_stage_for_short_circuit_to_battery',
  );

  my %scgDescription_h =
  (
    'Description' => 'Short circuit to ground error at signal ' . $nameSignal_s,
    'FailCriterion' => 'Information "short circuit to ground error" set by power stage device driver for signal ' . $nameSignal_s,
    'PassCriterion' => 'Information "short circuit to ground error" not set by power stage device driver for signal ' . $nameSignal_s,
    'EnableCondition' => 'Information "short circuit to ground error testable" set by power stage device driver for signal ' . $nameSignal_s,
    'MonitoringStrategy' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/detected_by_monitoring_power_stage_for_short_circuit_to_ground',
  );

  my %otDescription_h =
  (
    'Description' => 'Over temperature error at signal ' . $nameSignal_s,
    'FailCriterion' => 'Information "over temperature error" set by power stage device driver for signal ' . $nameSignal_s,
    'PassCriterion' => 'Information "over temperature error" not set by power stage device driver for signal ' . $nameSignal_s,
    'EnableCondition' => 'Information "over temperature error testable" set by power stage device driver for signal ' . $nameSignal_s,
    'MonitoringStrategy' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/other_strategy',
  );

  my %elecFailDescription_h =
  (
    'OL' => \%olDescription_h,
    'SCB' => \%scbDescription_h,
    'SCG' => \%scgDescription_h,
    'OT' => \%otDescription_h
  );

  conf_process::Push
  (
      'rba_IoDiagPs',
      ['Dem'],
      {
          'Dem__KEY'      => {'content' => 'Dem'},
          'DemConfigSet'  =>
          {
              'DemConfigSet__KEY' => {'content' => 'DemConfigSet'},
              'DemEventParameter' =>
              {
                  'DemEventParameter__KEY' => {'content' => $nameDemEvent_s},
                  'DemEventDescription'    => {'content' => $elecFailDescription_h{$elecFault_s}->{'Description'}},
                  'DemEventKind'           => {'content' => 'DEM_EVENT_KIND_BSW'},
                  'DemEventClass'          =>
                  {
                      'DemEventClass__KEY'        => {'content' => 'DemEventClass'},
                      'DemEventOBDReadinessGroup' => {'content' => 'DEM_OBD_RDY_NONE'},
                      'DemEventSignificance'      => {'content' => 'DEM_EVENT_SIGNIFICANCE_FAULT'},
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
                  'DemEventClassRB'        =>
                  {
                      'DemEventClassRB__KEY' => {'content' => 'DemEventClassRB'},
                      'DemShiftView'         => {'content' => 'rba_IoDiagPs'}
                  },
                  'DemRbDoc'               =>
                  {
                      'DemRbDoc__KEY'            => {'content' => 'DemRbDoc'},
                      'DemRbDocFailedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">' . $elecFailDescription_h{$elecFault_s}->{'FailCriterion'} . '</L-1></P></ADD-INFO-5>'},
                      'DemRbDocFailedDebouncing' => {'content' => '<ADD-INFO-5><P><L-1 L="EN"></L-1></P></ADD-INFO-5>'},
                      'DemRbDocFaultReaction'    => {'content' => '<ADD-INFO-5><P><L-1 L="EN"></L-1></P></ADD-INFO-5>'},
                      'DemRbDocPassedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">' . $elecFailDescription_h{$elecFault_s}->{'PassCriterion'} . '</L-1></P></ADD-INFO-5>'},
                      'DemRbDocPassedDebouncing' => {'content' => '<ADD-INFO-5><P><L-1 L="EN"></L-1></P></ADD-INFO-5>'},
                      'DemRbDocTestPrecondition' => {'content' => '<ADD-INFO-5><P><L-1 L="EN">' . $elecFailDescription_h{$elecFault_s}->{'EnableCondition'} . '</L-1></P></ADD-INFO-5>'},
                      'DemRbFDoc' =>
                      {
                          'DemRbFDoc__KEY'                               => {'content' => 'DemRbFDoc_rba_IoDiagPs'},
                          'DemRbFDocApplObdLaw'                          => {'content' => 'e13_CCR_P_1968_2'},
                          'DemRbFDocApplObdLawSection'                   => {'content' => '(e)(15)'},
                          'DemRbFDocFailedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="en">' . $elecFailDescription_h{$elecFault_s}->{'FailCriterion'} . '</L-5></VERBATIM></COND-INFO>?>'},
                          'DemRbFDocFailedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN"></L-5></VERBATIM></COND-INFO>?>'},
                          'DemRbFDocPassedCriterion'                     => {'content' => $elecFailDescription_h{$elecFault_s}->{'PassCriterion'}},
                          'DemRbFDocPassedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN"></L-5></VERBATIM></COND-INFO>?>'},
                          'DemRbFDocMonitoredComponentOther'             => {'content' => $monitoredCompOther_s},
                          'DemRbFDocMonitoringDeactivation'              => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                          'DemRbFDocMonitoringFrequency'                 => {'content' => 'multiple'},
                          'DemRbFDocMonitoringStrategyComprehensiveComp' => {'content' => 'none'},
                          'DemRbFDocTestPrecondition'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
                          'DemRbFDocMonitoredComponent'                  => {'content' => $monitoredComp_s},
                          'DemRbFDocMonitoringStrategy'                  => {'content' => $elecFailDescription_h{$elecFault_s}->{'MonitoringStrategy'}}
                      }
                  }
              }
          }
      },
      '/AUTOSAR_Dem/EcucModuleDefs'
  );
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
  my $dirHeaders_s = $_[1][1];
  my $dirArxmlDesc_s = $_[1][16];
  my $dirScripts_s = $_[2];

  # Include additional helper routines for this action
  require( $dirScripts_s . 'rba_IoDiagPs_Ext.pm' );

  # Include ARXML helper routines for this action
  require($dirScripts_s . 'rba_IoDiagPs_Arxml_Ext.pm');

  # Create initial log entry
  my $nameAction_s = 'rba_IoDiagPs_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module and validate them
  my $ecuc_ph = conf_process::Pop('rba_IoDiagPs');

  if ( defined($ecuc_ph) )
  {
    my %ecucGeneral_h = GetGeneral( $nameAction_s, $ecuc_ph );
    my %ecucDevices_h = GetDevices( $nameAction_s, $ecuc_ph );
    my %ecucSignals_h = GetSignals( $nameAction_s, $ecuc_ph, \%ecucDevices_h );

    # Create a hash, holding several counter informations
    my %cntrHash_h = (
      "NumConfigSets", rba_IoDiagPs_Ext::GetConfigSetCount( $nameAction_s, \%ecucSignals_h ),
      "NumDioSignals",  rba_IoDiagPs_Ext::GetSignalCountByClass( $nameAction_s, 'Dio', \%ecucSignals_h ),
      "NumPwmSignals",  rba_IoDiagPs_Ext::GetSignalCountByClass( $nameAction_s, 'Pwm', \%ecucSignals_h ),
      "NumCdrvSignals", rba_IoDiagPs_Ext::GetSignalCountCdrv( $nameAction_s,    \%ecucSignals_h )
    );

    if (( $cntrHash_h{ "NumDioSignals" } > 0 ) or ( $cntrHash_h{ "NumPwmSignals" } > 0 ) or ( $cntrHash_h{ "NumCdrvSignals" } > 0 ))
    {
      # Prepare the signals by allocating an index in the configuration data array (the same signal with the same
      # parameter settings gets the same index in the config table to reduce Flash consumption)
      $cntrHash_h{'DioConfigDataArraySize'} =
        rba_IoDiagPs_Ext::CalculateConfigDataArrayIndex( $nameAction_s, 'Dio', \%ecucSignals_h );
      $cntrHash_h{'PwmConfigDataArraySize'} =
        rba_IoDiagPs_Ext::CalculateConfigDataArrayIndex( $nameAction_s, 'Pwm', \%ecucSignals_h );
      $cntrHash_h{'CdrvConfigDataArraySize'} =
        rba_IoDiagPs_Ext::CalculateConfigDataArrayIndex( $nameAction_s, 'Cdrv', \%ecucSignals_h );

      # Invoke the actual generator methods
      GeneratePBcfgC( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucDevices_h, \%cntrHash_h, \%ecucSignals_h );
      GenerateCfgC( $dirScripts_s, $dirHeaders_s, \%ecucSignals_h, \%cntrHash_h, \%ecucDevices_h );
      GenerateCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucSignals_h, \%cntrHash_h );
      GeneratePBcfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%cntrHash_h, \%ecucSignals_h );
      GenerateReport( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%cntrHash_h, \%ecucSignals_h );
      GenerateARXML( $nameAction_s, $dirScripts_s, $dirArxmlDesc_s, \%ecucGeneral_h, \%ecucSignals_h );
    }
    else
    {
      # No signals configured -> deactivate module - should not happen when BCT validation fails
      conf_process::Log("No Dio, Pwm or Cdrv signals configured for diagnosis -> deactivating module");

      GenerateEmptyFiles( $nameAction_s, $dirHeaders_s, $dirArxmlDesc_s );
    } ## end else [ if ( $cntrHash_h{ "NumDioSignals" } > 0 ) or ...
  }
  else
  {
    # No EcucValues present for this module -> deactivate module
    conf_process::Log("Found empty module configuration -> deactivating module");

    GenerateEmptyFiles( $nameAction_s, $dirHeaders_s, $dirArxmlDesc_s );
  } ## end else [ if ( defined($ecuc_ph)...

  # Create final log entry
  conf_process::Log("");
} ## end sub Generate

###################################################################################################
# Generate methods
###################################################################################################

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
  my $nameTemplateFile_s = 'rba_IoDiagPs_Cfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagPs', $dirSource_s . $nameTemplateFile_s );

  # Fill out the include section (tag: RBA_IODIAGPS_CFG_INCLUDES)
  my $cfgIncludeSection_s = "";
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $deviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagPs_DeviceHeader'};
    my $componentName_s  = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagPs_DeviceCompName'};
    my $deviceDescCdrv_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagPs_DeviceDescNameCdrv'};
    if ( defined($deviceDescCdrv_s) )
    {

      # No AUTOSAR version check for complex driver modules
      $cfgIncludeSection_s .= "#include \"$deviceHeader_s\"\n";
      $cfgIncludeSection_s .= "/* No AUTOSAR version check for the previous header due to use for Cdrv signals */\n";
    } ## end if ( defined($deviceDescCdrv_s...
    else
    {
      $cfgIncludeSection_s .= rba_IoDiagPs_Ext::CreateInclude( $deviceHeader_s, $componentName_s );
    }
  } ## end foreach my $nameDevice_s ( ...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_CFG_INCLUDES\/>\n/$cfgIncludeSection_s/;

  # Fill out the signal configuration section (tag: RBA_IODIAGPS_CFG_LIST)
  # Signal configuration arrray for Dio signals
  my $cfgSignalsSection_s .= "CONST(rba_IoDiagPs_SigCfg_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) \\\n"
    . "    rba_IoDiagPs_DiagSignalConfigDio_cast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_DIO] =" . "\n";
  $cfgSignalsSection_s .= "{" . "\n";
  my $cfgSignalsInnerSection_s .= "    { /* index 0 - entry used for call with signal w/o diagnosis configured */\n";
  $cfgSignalsInnerSection_s .= "        &rba_IoDiagPs_DummyDeviceInterfaceDio_cst," . "\n";
  $cfgSignalsInnerSection_s .= "        0," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        0x00u" . "\n";
  $cfgSignalsInnerSection_s .= "    }," . "\n";

  # Iterate over the signals and check if the assigned config array position (key 'ConfigDataArrayIndex')
  # of the signal matches the actual array position -> fill out the array position with the signal specific data
  for ( my $arrayPosition_s = 1; $arrayPosition_s < $cntrHash_ph->{'DioConfigDataArraySize'}; $arrayPosition_s++ )
  {
    my $isIndexFound_s = 0;
    foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
    {
      foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Dio'} } ) ) )
      {
        my $ecucSignal_ph          = $ecucSignals_ph->{$nameDataSet_s}->{'Dio'}->{$nameSignal_s};
        my $ecucSignalArrayIndex_s = $ecucSignal_ph->{'ConfigDataArrayIndex'};
        if ( ( $arrayPosition_s == $ecucSignalArrayIndex_s ) && ( $isIndexFound_s == 0 ) )
        {

          # signal for this entry found, set $isIndexFound_s to prevent finding the signal multiple times
          # in different config sets
          $isIndexFound_s = 1;
          $cfgSignalsInnerSection_s .= "    { /* index $arrayPosition_s - $nameSignal_s - $nameDataSet_s */" . "\n";

          my $ecucSignalConnection_ph = $ecucSignal_ph->{'rba_IoDiagPs_ConnectedTo'}[0];
          my $device_s                = $ecucSignalConnection_ph->{'DeviceType'};
          my $deviceDescriptorDio_s   = $ecucDevices_ph->{$device_s}->{'rba_IoDiagPs_DeviceDescNameDio'};
          $cfgSignalsInnerSection_s .= "        &" . "$deviceDescriptorDio_s, /* Device: $device_s */" . "\n";
          my $signalIndex_s = $ecucSignal_ph->{'rba_IoDiagPs_SignalIdentifier'};
          $signalIndex_s++;

          # create the signal macro for the device access
          my $signalMacro_s = "$ecucDevices_ph->{$device_s}->{'rba_IoDiagPs_DeviceCompName'}";
          $signalMacro_s .= "Conf_";
          $signalMacro_s .= "$ecucDevices_ph->{$device_s}->{'rba_IoDiagPs_DeviceCompName'}";
          $signalMacro_s .= "_SignalDio_";
          $signalMacro_s .= "$nameSignal_s";

          $cfgSignalsInnerSection_s .= "        " . $signalMacro_s . ",\n";
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCG'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPs_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCG'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCB'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPs_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCB'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOL'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPs_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOL'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOT'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPs_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOT'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
          }
          $cfgSignalsInnerSection_s .= "        0x00u";
          if ( $ecucSignal_ph->{'TestPulseAvailable'} == 0 )
          {
            $cfgSignalsInnerSection_s .= " | RBA_IODIAGPS_CONF_SIG_NO_TSTPLS";
          }

          # ShutOff indication with OL error?
          $cfgSignalsInnerSection_s .= " | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN";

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

  # Signal configuration arrray for Pwm signals
  $cfgSignalsSection_s .= "CONST(rba_IoDiagPs_SigCfg_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) \\\n"
    . "    rba_IoDiagPs_DiagSignalConfigPwm_cast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_PWM] =" . "\n";
  $cfgSignalsSection_s .= "{" . "\n";
  $cfgSignalsInnerSection_s .= "    { /* index 0 - entry used for call with signal w/o diagnosis configured */\n";
  $cfgSignalsInnerSection_s .= "        &rba_IoDiagPs_DummyDeviceInterfacePwm_cst," . "\n";
  $cfgSignalsInnerSection_s .= "        0," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        0x00u" . "\n";
  $cfgSignalsInnerSection_s .= "    }," . "\n";

  # Iterate over the signals and check if the assigned config array position (key 'ConfigDataArrayIndex') of the signal
  # matches the actual array position -> fill out the array position with the signal specific data
  for ( my $arrayPosition_s = 1; $arrayPosition_s < $cntrHash_ph->{'PwmConfigDataArraySize'}; $arrayPosition_s++ )
  {
    my $indexFound_s = 0;
    foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
    {
      foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Pwm'} } ) ) )
      {
        my $ecucSignal_ph          = $ecucSignals_ph->{$nameDataSet_s}->{'Pwm'}->{$nameSignal_s};
        my $ecucSignalArrayIndex_s = $ecucSignal_ph->{'ConfigDataArrayIndex'};
        if ( ( $arrayPosition_s == $ecucSignalArrayIndex_s ) && ( $indexFound_s == 0 ) )
        {

          # signal for this entry found, set $isIndexFound_s to prevent finding the signal multiple times
          # in different config sets
          $indexFound_s = 1;
          $cfgSignalsInnerSection_s .= "    { /* index $arrayPosition_s - $nameSignal_s - $nameDataSet_s */" . "\n";

          my $ecucSignalConnection_ph = $ecucSignal_ph->{'rba_IoDiagPs_ConnectedTo'}[0];
          my $device_s                = $ecucSignalConnection_ph->{'DeviceType'};
          my $deviceDescriptorPwm_s   = $ecucDevices_ph->{$device_s}->{'rba_IoDiagPs_DeviceDescNamePwm'};
          $cfgSignalsInnerSection_s .= "        &" . "$deviceDescriptorPwm_s, /* Device: $device_s */" . "\n";

          my $signalIndex_s = $ecucSignal_ph->{'rba_IoDiagPs_SignalIdentifier'};
          $signalIndex_s++;

          # create the signal macro for the device access
          my $signalMacro_s = "$ecucDevices_ph->{$device_s}->{'rba_IoDiagPs_DeviceCompName'}";
          $signalMacro_s .= "Conf_";
          $signalMacro_s .= "$ecucDevices_ph->{$device_s}->{'rba_IoDiagPs_DeviceCompName'}";
          $signalMacro_s .= "_SignalPwm_";
          $signalMacro_s .= "$nameSignal_s";

          $cfgSignalsInnerSection_s .= "        " . $signalMacro_s . ",\n";
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCG'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPs_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCG'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCB'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPs_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCB'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOL'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPs_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOL'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOT'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPs_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOT'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
          }
          $cfgSignalsInnerSection_s .= "        0x00u";
          if ( $ecucSignal_ph->{'TestPulseAvailable'} == 0 )
          {
            $cfgSignalsInnerSection_s .= " | RBA_IODIAGPS_CONF_SIG_NO_TSTPLS";
          }

          # ShutOff indication with OL error?
          $cfgSignalsInnerSection_s .= " | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN";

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
  $cfgSignalsInnerSection_s = "";
  $cfgSignalsSection_s .= "};" . "\n";

  # Signal configuration arrray for Cdrv signals
  $cfgSignalsSection_s .= "CONST(rba_IoDiagPs_SigCfgCdrv_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) \\\n"
    . "    rba_IoDiagPs_DiagSignalConfigCdrv_cast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_CDRV] =" . "\n";
  $cfgSignalsSection_s .= "{" . "\n";
  $cfgSignalsInnerSection_s .= "    { /* index 0 - entry used for call with signal w/o diagnosis configured */\n";
  $cfgSignalsInnerSection_s .= "        &rba_IoDiagPs_DummyDeviceInterfaceCdrv_cst," . "\n";
  $cfgSignalsInnerSection_s .= "        0," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        0x00u" . "\n";
  $cfgSignalsInnerSection_s .= "    }," . "\n";

  # Iterate over the signals and check if the assigned config array position (key 'ConfigDataArrayIndex') of the signal
  # matches the actual array position -> fill out the array position with the signal specific data
  for ( my $arrayPosition_s = 1; $arrayPosition_s < $cntrHash_ph->{'CdrvConfigDataArraySize'}; $arrayPosition_s++ )
  {
    my $indexFound_s = 0;
    foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
    {
      foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Cdrv'} } ) ) )
      {
        my $ecucSignal_ph          = $ecucSignals_ph->{$nameDataSet_s}->{'Cdrv'}->{$nameSignal_s};
        my $ecucSignalArrayIndex_s = $ecucSignal_ph->{'ConfigDataArrayIndex'};
        if ( ( $arrayPosition_s == $ecucSignalArrayIndex_s ) && ( $indexFound_s == 0 ) )
        {
          # signal for this entry found, set $isIndexFound_s to prevent finding the signal multiple times
          # in different config sets
          $indexFound_s = 1;
          $cfgSignalsInnerSection_s .= "    { /* index $arrayPosition_s - $nameSignal_s - $nameDataSet_s */" . "\n";

          my $device_s = $ecucSignal_ph->{'rba_IoDiagPs_ConnectedTo'};
          my $deviceDescriptorCdrv_s   = $ecucDevices_ph->{$device_s}->{'rba_IoDiagPs_DeviceDescNameCdrv'};
          $cfgSignalsInnerSection_s .= "        &" . "$deviceDescriptorCdrv_s, /* Device: $device_s */" . "\n";

          my $signalIndex_s = $ecucSignal_ph->{'rba_IoDiagPs_SignalIdentifier'};
          $signalIndex_s++;

          # create the signal macro for the device access
          my $signalMacro_s = "$ecucDevices_ph->{$device_s}->{'rba_IoDiagPs_DeviceCompName'}";
          $signalMacro_s .= "Conf_";
          $signalMacro_s .= "$ecucDevices_ph->{$device_s}->{'rba_IoDiagPs_DeviceCompName'}";
          $signalMacro_s .= "_SignalCdrv_";
          $signalMacro_s .= "$nameSignal_s";

          $cfgSignalsInnerSection_s .= "        " . $signalMacro_s . ",\n";
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCG'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPs_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCG'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCB'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPs_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCB'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOL'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPs_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOL'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
          }
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOT'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagPs_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOT'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGPS_CONF_NO_DEM_EVENT," . "\n";
          }
          $cfgSignalsInnerSection_s .= "        0x00u";
          if ( $ecucSignal_ph->{'TestPulseAvailable'} == 0 )
          {
            $cfgSignalsInnerSection_s .= " | RBA_IODIAGPS_CONF_SIG_NO_TSTPLS";
          }

          # ShutOff indication with OL error?
          $cfgSignalsInnerSection_s .= " | RBA_IODIAGPS_CONF_SIG_OL_SHTOFFINDCN";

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
  $cfgSignalsInnerSection_s = "";
  $cfgSignalsSection_s .= "};" . "\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_CFG_LIST\/>\n/$cfgSignalsSection_s/;

  # Fill out the signal variables section (tag: RBA_IODIAGPS_SIG_VAR)
  my $cfgSignalVariables_s = "";
  $cfgSignalVariables_s .= "VAR(rba_IoDiagPs_SigVal_tst, RBA_IODIAGPS_VAR_POWER_ON_CLEARED_UNSPECIFIED) "
    . "rba_IoDiagPs_DioDiagSignal_ast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_DIO];\n";
  $cfgSignalVariables_s .= "VAR(rba_IoDiagPs_SigVal_tst, RBA_IODIAGPS_VAR_POWER_ON_CLEARED_UNSPECIFIED) "
    . "rba_IoDiagPs_PwmDiagSignal_ast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_PWM];\n";
  $cfgSignalVariables_s .= "VAR(rba_IoDiagPs_SigVal_tst, RBA_IODIAGPS_VAR_POWER_ON_CLEARED_UNSPECIFIED) "
    . "rba_IoDiagPs_CdrvDiagSignal_ast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_CDRV];\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_SIG_VAR\/>\n/$cfgSignalVariables_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagPs_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateCfgC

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
  my $nameTemplateFile_s = 'rba_IoDiagPs_Cfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagPs', $dirSource_s . $nameTemplateFile_s );

  # Fill out the RBA_IODIAGPS_SW_VERSIONS section
  my $swVersions_s = rba_IoDiagPs_Ext::CreateDefine('RBA_IODIAGPS_SW_MAJOR_VERSION', RBA_IODIAGPS_SW_MAJOR_VERSION);
  $swVersions_s .= rba_IoDiagPs_Ext::CreateDefine('RBA_IODIAGPS_SW_MINOR_VERSION', RBA_IODIAGPS_SW_MINOR_VERSION);
  $swVersions_s .= rba_IoDiagPs_Ext::CreateDefine('RBA_IODIAGPS_SW_PATCH_VERSION', RBA_IODIAGPS_SW_PATCH_VERSION);
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_SW_VERSIONS\/>\n/$swVersions_s/;

  # Fill out the RBA_IODIAGPS_CFG_VERSION_INFO_API setting
  my $ecucVersionInfoApi_s = ( $ecucGeneral_ph->{'rba_IoDiagPs_VersionInfoApi'} != 0 ) ? 'STD_ON' : 'STD_OFF';
  $ecucVersionInfoApi_s = rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_VERSION_INFO_API', $ecucVersionInfoApi_s );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_CFG_VERSION_INFO_API\/>\n/$ecucVersionInfoApi_s/;

  # Fill out the RBA_IODIAGPS_CFG_DEV_ERROR_DETECT setting
  my $ecucDevErrorDetect_s = ( $ecucGeneral_ph->{'rba_IoDiagPs_DevErrorDetect'} != 0 ) ? 'STD_ON' : 'STD_OFF';
  $ecucDevErrorDetect_s = rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_DEV_ERROR_DETECT', $ecucDevErrorDetect_s );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_CFG_DEV_ERROR_DETECT\/>\n/$ecucDevErrorDetect_s/;

  # Substitute the </RBA_IODIAGPS_CFG_SIGDIO_CALIBRATION_SUPPORT/> part
  my $calDioCount_s = rba_IoDiagPs_Ext::GetCalibratableCountByClass( $nameAction_s, "Dio", $ecucSignals_ph );
  if ( $calDioCount_s > 0 )
  {
    $calDioCount_s = rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_CFG_SIGDIO_CALIBRATION_SUPPORT', 'STD_ON' );
  }
  else
  {
    $calDioCount_s = rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_CFG_SIGDIO_CALIBRATION_SUPPORT', 'STD_OFF' );
  }
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_CFG_SIGDIO_CALIBRATION_SUPPORT\/>\n/$calDioCount_s/;

  # Substitute the </RBA_IODIAGPS_CFG_SIGPWM_CALIBRATION_SUPPORT/> part
  my $calPwmCount_s = rba_IoDiagPs_Ext::GetCalibratableCountByClass( $nameAction_s, "Pwm", $ecucSignals_ph );
  if ( $calPwmCount_s > 0 )
  {
    $calPwmCount_s = rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_CFG_SIGPWM_CALIBRATION_SUPPORT', 'STD_ON' );
  }
  else
  {
    $calPwmCount_s = rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_CFG_SIGPWM_CALIBRATION_SUPPORT', 'STD_OFF' );
  }
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_CFG_SIGPWM_CALIBRATION_SUPPORT\/>\n/$calPwmCount_s/;

  # Fill out the #define section (tag: RBA_IODIAGPS_CFG_DEFINES)
  my $defineSection_s = rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_NUM_SIGNALS_PWM', $cntrHash_ph->{'NumPwmSignals'} );
  $defineSection_s .= rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_NUM_SIGNALS_DIO',  $cntrHash_ph->{'NumDioSignals'} );
  $defineSection_s .= rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_NUM_SIGNALS_CDRV', $cntrHash_ph->{'NumCdrvSignals'} );
  $defineSection_s .=
    rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_DIO', $cntrHash_ph->{'DioConfigDataArraySize'} );
  $defineSection_s .=
    rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_PWM', $cntrHash_ph->{'PwmConfigDataArraySize'} );
  $defineSection_s .=
    rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_CDRV', $cntrHash_ph->{'CdrvConfigDataArraySize'} );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_CFG_DEFINES\/>\n/$defineSection_s/;

  # Fill out the Cdrv signal identifier section (tag: RBA_IODIAGPS_CFG_CDRV_SIGNALS_DEFINES)
  my $defineCdrvSignalsSection_s = "";
  my $cdrvSignalCntr_s           = 0;
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    foreach my $nameCdrvSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Cdrv'} } ) ) )
    {
      $defineCdrvSignalsSection_s .=
        rba_IoDiagPs_Ext::CreateDefine( "rba_IoDiagPsConf_rba_IoDiagPs_SignalCdrv_" . $nameCdrvSignal_s,
        $cdrvSignalCntr_s );
      $cdrvSignalCntr_s++;
    } ## end foreach my $nameCdrvSignal_s...
    last;
  } ## end foreach my $nameDataSet_s (...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_CFG_CDRV_SIGNALS_DEFINES\/>\n/$defineCdrvSignalsSection_s/;

  # Fill out the constants section (tag: RBA_IODIAGPS_CFG_CONSTANTS)
  my $variablesSection_s .= "extern CONST(rba_IoDiagPs_SigCfg_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) "
    . "rba_IoDiagPs_DiagSignalConfigDio_cast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_DIO];" . "\n";
  $variablesSection_s .= "extern CONST(rba_IoDiagPs_SigCfg_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) "
    . "rba_IoDiagPs_DiagSignalConfigPwm_cast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_PWM];" . "\n";
  $variablesSection_s .= "extern CONST(rba_IoDiagPs_SigCfgCdrv_tst, RBA_IODIAGPS_CONST_UNSPECIFIED) "
    . "rba_IoDiagPs_DiagSignalConfigCdrv_cast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_CDRV];" . "\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_CFG_CONSTANTS\/>\n/$variablesSection_s/;

  # Fill out the signal variables section (tag: RBA_IODIAGPS_SIG_VAR)
  my $cfgSignalVariables_s = "";
  $cfgSignalVariables_s .= "extern VAR(rba_IoDiagPs_SigVal_tst, RBA_IODIAGPS_VAR_POWER_ON_CLEARED_UNSPECIFIED) "
    . "rba_IoDiagPs_DioDiagSignal_ast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_DIO];\n";
  $cfgSignalVariables_s .= "extern VAR(rba_IoDiagPs_SigVal_tst, RBA_IODIAGPS_VAR_POWER_ON_CLEARED_UNSPECIFIED) "
    . "rba_IoDiagPs_PwmDiagSignal_ast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_PWM];\n";
  $cfgSignalVariables_s .= "extern VAR(rba_IoDiagPs_SigVal_tst, RBA_IODIAGPS_VAR_POWER_ON_CLEARED_UNSPECIFIED) "
    . "rba_IoDiagPs_CdrvDiagSignal_ast[RBA_IODIAGPS_CONFIG_TABLE_ENTRIES_CDRV];\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_SIG_VAR\/>\n/$cfgSignalVariables_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagPs_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateCfgH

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
  my $dirArxmlDesc_s   = $_[2];

  # Create empty file rba_IoDiagPs_PBcfg.c
  my $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  my $nameGenFile_s     = 'rba_IoDiagPs_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagPs_PBcfg.h
  $contentsGenFile_s = "#ifndef RBA_IODIAGPS_PBCFG_H\n#define RBA_IODIAGPS_PBCFG_H\n";
  $contentsGenFile_s .= "/* Empty file due to deactivated component */\n";
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s     = 'rba_IoDiagPs_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagPs_Cfg.c
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoDiagPs_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoDiagPs_Cfg.h
  $contentsGenFile_s = "#ifndef RBA_IODIAGPS_CFG_H\n#define RBA_IODIAGPS_CFG_H\n";
  $contentsGenFile_s .= rba_IoDiagPs_Ext::CreateDefine( 'RBA_IODIAGPS_CFG_MODULE_ACTIVE', 'STD_OFF' );
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s = 'rba_IoDiagPs_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Empty arxml files
  my $arxmlEmptyContent_s = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    . "<AUTOSAR xmlns='http://autosar.org/schema/r4.0' "
    . "xmlns:xsi='http://www.w3.org/2001/XMLSchema-instance' "
    . "xsi:schemaLocation='http://autosar.org/schema/r4.0 autosar_4-0-3.xsd'>\n"
    . "</AUTOSAR>\n";

  # Create file rba_IoDiagPs_Static_BSWMD.arxml
  $nameGenFile_s = 'rba_IoDiagPs_Static_BSWMD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirArxmlDesc_s . $nameGenFile_s, $arxmlEmptyContent_s );

  # Create file rba_IoDiagPs_Cfg_SWCD.arxml
  $nameGenFile_s = 'rba_IoDiagPs_Cfg_SWCD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirArxmlDesc_s . $nameGenFile_s, $arxmlEmptyContent_s );
} ## end sub GenerateEmptyFiles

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
  my $nameTemplateFile_s = 'rba_IoDiagPs_PBcfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagPs', $dirSource_s . $nameTemplateFile_s );

  # Fill out the devices include section (tag: RBA_IODIAGPS_PBCFG_DEVICE_INCLUDES)
  my $deviceIncludeSection_s = "";
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $deviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagPs_DeviceHeader'};
    my $componentName_s  = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagPs_DeviceCompName'};
    my $deviceDescCdrv_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagPs_DeviceDescNameCdrv'};
    if ( defined($deviceDescCdrv_s) )
    {

      # No AUTOSAR version check for complex driver modules
      $deviceIncludeSection_s .= "#include \"$deviceHeader_s\"\n";
      $deviceIncludeSection_s .= "/* No AUTOSAR version check for the previous header due to use for Cdrv signals */\n";
    } ## end if ( defined($deviceDescCdrv_s...
    else
    {
      $deviceIncludeSection_s .= rba_IoDiagPs_Ext::CreateInclude( $deviceHeader_s, $componentName_s );
    }
  } ## end foreach my $nameDevice_s ( ...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_PBCFG_DEVICE_INCLUDES\/>\n/$deviceIncludeSection_s/;

  # Fill out the datasets ID section (tag: rba_IoDiagPs_ID_PBCFG_DATASETS)
  my $datasetId_s = "";
  my $datasetIdValue_s = 0;
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $datasetId_s .= "CONST( rba_IoDiagPs_ConfigType, RBA_IODIAGPS_CONST_8 ) " . $nameDataSet_s .
    " = " . $datasetIdValue_s . ";\n";

    $datasetIdValue_s = $datasetIdValue_s + 1;
  } ## end foreach my $nameDataSet_s (...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  # Fill out the postbuild selectable signal tables section
  my $signalTablesSectionDio_s = "";
  my $signalTablesSectionPwm_s = "";
  my $signalTablesSectionCdrv_s = "";
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    my $signalDataSetName_s = rba_IoDiagPs_Ext::GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );

    if ( $cntrHash_ph->{'NumDioSignals'} > 0 )
    {
      # create Dio signal tables
      $signalTablesSectionDio_s .=
        "static CONST(uint16, RBA_IODIAGPS_CONST_16) signalTableDio" . $signalDataSetName_s . "_cau16" . "[RBA_IODIAGPS_NUM_SIGNALS_DIO] =\n";
      $signalTablesSectionDio_s .= "{" . "\n";
      my $signalTablesInnerSectionDio_s = "";
      for ( my $i_s = 0; $i_s < $cntrHash_ph->{'NumDioSignals'}; $i_s++ )
      {
        my $found_s = 0;

        # loop over the signals to find the matching for this array index
        foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Dio'} } ) ) )
        {
          if ( $i_s == $ecucSignals_ph->{$nameDataSet_s}->{'Dio'}->{$nameSignal_s}->{'rba_IoDiagPs_SignalIdentifier'} )
          {

            # matching signal found
            $signalTablesInnerSectionDio_s .= "    "
              . $ecucSignals_ph->{$nameDataSet_s}->{'Dio'}->{$nameSignal_s}->{'ConfigDataArrayIndex'} . ","
              . " /* $nameSignal_s */" . "\n";
            $found_s = 1;
            last;
          } ## end if ( $i_s == $ecucDioSignals_ph...
        } ## end foreach my $nameSignal_s ( ...
        if ( 0 == $found_s )
        {
          $signalTablesInnerSectionDio_s .= "    0," . " /* index $i_s */" . "\n";
        }
      } ## end for ( my $i_s = 0; $i_s...

      # remove trailing comma (more complex due to C comment at the end)
      $signalTablesInnerSectionDio_s = reverse $signalTablesInnerSectionDio_s;
      $signalTablesInnerSectionDio_s =~ s/\*\/ ,/\*\/  /;
      $signalTablesInnerSectionDio_s = reverse $signalTablesInnerSectionDio_s;
      $signalTablesSectionDio_s .= $signalTablesInnerSectionDio_s;
      $signalTablesSectionDio_s .= "};" . "\n";
    }

    if ( $cntrHash_ph->{'NumPwmSignals'} > 0 )
    {
      # create Pwm signal tables
      $signalTablesSectionPwm_s .=
        "static CONST(uint16, RBA_IODIAGPS_CONST_16) " . "signalTablePwm" . $signalDataSetName_s . "_cau16" . "[RBA_IODIAGPS_NUM_SIGNALS_PWM] =\n";
      $signalTablesSectionPwm_s .= "{" . "\n";
      my $signalTablesInnerSectionPwm_s = "";
      for ( my $i_s = 0; $i_s < $cntrHash_ph->{'NumPwmSignals'}; $i_s++ )
      {
        my $found_s = 0;

        # loop over the signals to find the matching for this array index
        foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Pwm'} } ) ) )
        {
          if ( $i_s == $ecucSignals_ph->{$nameDataSet_s}->{'Pwm'}->{$nameSignal_s}->{'rba_IoDiagPs_SignalIdentifier'} )
          {

            # matching signal found
            $signalTablesInnerSectionPwm_s .= "    "
              . $ecucSignals_ph->{$nameDataSet_s}->{'Pwm'}->{$nameSignal_s}->{'ConfigDataArrayIndex'} . ","
              . " /* $nameSignal_s */" . "\n";
            $found_s = 1;
            last;
          } ## end if ( $i_s == $ecucPwmSignals_ph...
        } ## end foreach my $nameSignal_s ( ...
        if ( 0 == $found_s )
        {
          $signalTablesInnerSectionPwm_s .= "    0," . " /* index $i_s */" . "\n";
        }
      } ## end for ( my $i_s = 0; $i_s...

      # remove trailing comma (more complex due to C comment at the end)
      $signalTablesInnerSectionPwm_s = reverse $signalTablesInnerSectionPwm_s;
      $signalTablesInnerSectionPwm_s =~ s/\*\/ ,/\*\/  /;
      $signalTablesInnerSectionPwm_s = reverse $signalTablesInnerSectionPwm_s;
      $signalTablesSectionPwm_s .= $signalTablesInnerSectionPwm_s;
      $signalTablesSectionPwm_s .= "};" . "\n";
    }

    if ( $cntrHash_ph->{'NumCdrvSignals'} > 0 )
    {
      # create Cdrv signal tables
      $signalTablesSectionCdrv_s .=
        "static CONST(uint16, RBA_IODIAGPS_CONST_16) " . "signalTableCdrv" . $signalDataSetName_s . "_cau16" . "[RBA_IODIAGPS_NUM_SIGNALS_CDRV] =\n";
      $signalTablesSectionCdrv_s .= "{" . "\n";
      my $signalTablesInnerSectionCdrv_s = "";
      for ( my $i_s = 0; $i_s < $cntrHash_ph->{'NumCdrvSignals'}; $i_s++ )
      {
        my $found_s = 0;

        # loop over the signals to find the matching for this array index
        foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Cdrv'} } ) ) )
        {
          if ( $i_s == $ecucSignals_ph->{$nameDataSet_s}->{'Cdrv'}->{$nameSignal_s}->{'rba_IoDiagPs_SignalIdentifier'} )
          {

            # matching signal found
            $signalTablesInnerSectionCdrv_s .= "    "
              . $ecucSignals_ph->{$nameDataSet_s}->{'Cdrv'}->{$nameSignal_s}->{'ConfigDataArrayIndex'} . ","
              . " /* $nameSignal_s */" . "\n";
            $found_s = 1;
            last;
          } ## end if ( $i_s == $ecucPwmSignals_ph...
        } ## end foreach my $nameSignal_s ( ...
        if ( 0 == $found_s )
        {
          $signalTablesInnerSectionCdrv_s .= "    0," . " /* index $i_s */" . "\n";
        }
      } ## end for ( my $i_s = 0; $i_s...

      # remove trailing comma (more complex due to C comment at the end)
      $signalTablesInnerSectionCdrv_s = reverse $signalTablesInnerSectionCdrv_s;
      $signalTablesInnerSectionCdrv_s =~ s/\*\/ ,/\*\/  /;
      $signalTablesInnerSectionCdrv_s = reverse $signalTablesInnerSectionCdrv_s;
      $signalTablesSectionCdrv_s .= $signalTablesInnerSectionCdrv_s;
      $signalTablesSectionCdrv_s .= "};" . "\n";
    }
  } ## end foreach my $nameDataSet_s (...

  my $signalTablesSection_s = $signalTablesSectionDio_s . $signalTablesSectionPwm_s . $signalTablesSectionCdrv_s;
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_PBCFG_SIGNALTABLES\/>\n/$signalTablesSection_s/;

  # Fill out the postbuild selectable configuration data sets section
  my $datasetsSection_s = "";
  $datasetsSection_s .= "CONST(rba_IoDiagPs_xPbConfig_tst, RBA_IODIAGPS_CONST_UNSPECIFIED)"
  . "rba_IoDiagPs_ConfigSet_cast[ RBA_IODIAGPS_NUM_CONFIGSETS ] =\n";
  $datasetsSection_s .= "{" . "\n";
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    my $signalDataSetName_s = rba_IoDiagPs_Ext::GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );
    $datasetsSection_s .= "    {" . "\n";
    if ( $cntrHash_ph->{'NumDioSignals'} > 0 )
    {
      $datasetsSection_s .= "        signalTableDio" . $signalDataSetName_s . "_cau16" . ",\n";
    }
    else
    {
      $datasetsSection_s .= "        NULL_PTR" . ",\n";
    }
    if ( $cntrHash_ph->{'NumPwmSignals'} > 0 )
    {
      $datasetsSection_s .= "        signalTablePwm" . $signalDataSetName_s . "_cau16" . ",\n";
    }
    else
    {
      $datasetsSection_s .= "        NULL_PTR" . ",\n";
    }
    if ( $cntrHash_ph->{'NumCdrvSignals'} > 0 )
    {
      $datasetsSection_s .= "        signalTableCdrv" . $signalDataSetName_s . "_cau16" . "\n";
    }
    else
    {
      $datasetsSection_s .= "        NULL_PTR" . "\n";
    }
    $datasetsSection_s .= "    }," . "\n";
  } ## end foreach my $nameDataSet_s (...
  $datasetsSection_s .= "};" . "\n";
  $datasetsSection_s =~ s/},\n}/}\n}/ ;
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_PBCFG_CONFIGSET_DATA\/>\n/$datasetsSection_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagPs_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GeneratePBcfgC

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
  my $nameTemplateFile_s = 'rba_IoDiagPs_PBcfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagPs', $dirSource_s . $nameTemplateFile_s );

  # Fill out the #define section (tag: RBA_IODIAGPS_PBCFG_DEFINES)
  my $defineSection_s = rba_IoDiagPs_Ext::CreateDefine( "RBA_IODIAGPS_NUM_CONFIGSETS", $cntrHash_ph->{'NumConfigSets'} );
  # Fill out the post-build data set section
  my @dataSets_a = sort ( keys( %{ $ecucSignals_ph} ));

  if ( $#dataSets_a > 0 )
  {
    foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph} )))
    {
      my $configset_s = $nameDataSet_s;
      $configset_s =~ /^rba_IoDiagPs_ConfigSet(_.+)$/;
      $defineSection_s .= rba_IoDiagPs_Ext::CreateDefine( 'rba_IoDiagPs_Config'.$1, $nameDataSet_s );
    }
  }
  else
  {
    $defineSection_s .= rba_IoDiagPs_Ext::CreateDefine( 'rba_IoDiagPs_Config', $dataSets_a[0] );
  }
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_PBCFG_DEFINES\/>\n/$defineSection_s/;

  # Fill out the datasets ID section (tag: RBA_IODIAGPS_ID_PBCFG_DATASETS)
  my $datasetId_s = "";
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $datasetId_s .= "extern CONST( rba_IoDiagPs_ConfigType, RBA_IODIAGPS_CONST_8 ) " . $nameDataSet_s .
    ";\n";
  } ## end foreach my $nameDataSet_s (...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  # Fill out the datasets section (tag: RBA_IODIAGPS_PBCFG_DATASETS)
  my $datasetTable_s = "";
  $datasetTable_s = "extern CONST( rba_IoDiagPs_xPbConfig_tst, RBA_IODIAGPS_CONST_UNSPECIFIED ) rba_IoDiagPs_ConfigSet_cast[ RBA_IODIAGPS_NUM_CONFIGSETS ];\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGPS_PBCFG_DATASETS\/>\n/$datasetTable_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagPs_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GeneratePBcfgH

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
  $reportFile_s .= "<html>\n<head>\n<title>rba_IoDiagPs configuration</title>\n</head>\n<body>";

  $reportFile_s .= "<h3>Dio signals</h3>";
  $reportFile_s .= rba_IoDiagPs_Ext::ReportCreateSignalTableHeader( $nameAction_s, $ecucSignals_ph );
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Dio'} } ) ) )
    {
      my $ecucSignal_ph = $ecucSignals_ph->{$nameDataSet_s}->{'Dio'}->{$nameSignal_s};
      $reportFile_s .=
        rba_IoDiagPs_Ext::ReportCreateSignalTableRow( $nameAction_s, $nameSignal_s, $ecucSignals_ph, "Dio" );
    }
    last;
  } ## end foreach my $nameDataSet_s (...
  $reportFile_s .= rba_IoDiagPs_Ext::ReportCreateSignalTableFooter();

  $reportFile_s .= "<h3>Pwm signals</h3>";
  $reportFile_s .= rba_IoDiagPs_Ext::ReportCreateSignalTableHeader( $nameAction_s, $ecucSignals_ph );
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Pwm'} } ) ) )
    {
      my $ecucSignal_ph = $ecucSignals_ph->{$nameDataSet_s}->{'Pwm'}->{$nameSignal_s};
      $reportFile_s .=
        rba_IoDiagPs_Ext::ReportCreateSignalTableRow( $nameAction_s, $nameSignal_s, $ecucSignals_ph, "Pwm" );
    }
    last;
  } ## end foreach my $nameDataSet_s (...
  $reportFile_s .= rba_IoDiagPs_Ext::ReportCreateSignalTableFooter();

  $reportFile_s .= "<h3>Cdrv signals</h3>";
  $reportFile_s .= rba_IoDiagPs_Ext::ReportCreateSignalTableHeader( $nameAction_s, $ecucSignals_ph );
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Cdrv'} } ) ) )
    {
      my $ecucSignal_ph = $ecucSignals_ph->{$nameDataSet_s}->{'Cdrv'}->{$nameSignal_s};
      $reportFile_s .=
        rba_IoDiagPs_Ext::ReportCreateSignalTableRow( $nameAction_s, $nameSignal_s, $ecucSignals_ph, "Cdrv" );
    }
    last;
  } ## end foreach my $nameDataSet_s (...
  $reportFile_s .= rba_IoDiagPs_Ext::ReportCreateSignalTableFooter();

  # end of report file
  $reportFile_s .= "</body></html>";

  # Create the report file
  my $nameGenFile_s = 'rba_IoDiagPs_Report.html';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $reportFile_s );
} ## end sub GenerateReport

#----------------------------------------------------------------------------------------------------------------------
# GenerateARXML: Generation of BSWMD ARXML files and a SWCD ARXML file
#
# 1. rba_IoDiagPs_Cfg_Static_BSWMD.arxml is be generated based on the template rba_IoDiagPs_Cfg_Static_BSWMD.xt
#    just by renaming of the template file.
# 2. rba_IoDiagPs_Cfg_BSWMD.arxml is generated by rba_ArxmlGen component.
# 3. rba_IoDiagPs_Cfg_SWCD.arxml is generated based on configuration data set.
#
# The subroutine will not be executed when the component is deactivated.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) General configuration [IN]
# $_[4]: Reference to (already prepared) Signals information [IN]

#----------------------------------------------------------------------------------------------------------------------
sub GenerateARXML
{
  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucGeneral_ph   = $_[3];
  my $ecucSignals_ph   = $_[4];

  # General information
  my $nameComponent_s = 'rba_IoDiagPs';
  my $componentLongName_s = 'I/O Diagnosis: Electrical Power Stage Diagnosis';
  my $moduleId_s          = 254;

  # Extract the configured ARXML version
  my $ecucVersion_s = $ecucGeneral_ph->{ $nameComponent_s . '_GenArxmlVersion' };
  $ecucVersion_s =~ m/GEN_ARXML_VERSION_([0-9]+)/;
  my $arxmlVersion_s = $1;

  ##########################################################################################################
  #                               rba_IoDiagPs_Cfg_BSWMD.arxml file by rba_ArxmlGen component
  ##########################################################################################################
  # Following information is needed in rba_IoDiagPs_Cfg_BSWMD.arxml:
  # - BswModuleDescriptions
  #   . BswInternalBehavior
  #     + BswCalledEntity
  #     + DataTypeMappingRef to map ImplenmentationDataType to ApplicationDataType
  # - BswModuleDependencys
  # - BswImplementations
  # - CompMethods
  # - ImplementationDataTypes
  # - ApplicationDataTypes for service function parameter

  ## Variables used to be filled with data for rba_ArxmlGen
  my @ApplDatatypes_a = ();
  my @ImplDatatypes_a = ();
  my @CompuMethods_a = ();
  my @Calibrations_a = ();
  my $displayFormat_s = "%9.0f";

  # CompuMethod rba_IoDiagPs_xErrorType_tu8
  my @TextTableElementsCfgErrDemRepDisbl_a = ();
  push @TextTableElementsCfgErrDemRepDisbl_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGPS_ERRTYPE_SCB ' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 0 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGPS_ERRTYPE_SCB ' }
  };
  push @TextTableElementsCfgErrDemRepDisbl_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGPS_ERRTYPE_SCG' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGPS_ERRTYPE_SCG' }
  };
  push @TextTableElementsCfgErrDemRepDisbl_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGPS_ERRTYPE_OT' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 2 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGPS_ERRTYPE_OT' }
  };
  push @TextTableElementsCfgErrDemRepDisbl_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGPS_ERRTYPE_OL' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 3 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGPS_ERRTYPE_OL' }
  };

  push @CompuMethods_a,
  {
    'rba_ArxmlGen_CompuMethod__KEY'     => {'content' => 'rba_IoDiagPs_xErrorType_tu8_CompuMethod'},
    'rba_ArxmlGen_CompuMethodCategory'  => {'content' => 'TextTable'},
    'rba_ArxmlGen_CompuMethodLongName'  => {'content' => "CompuMethod for type of error"},
    'rba_ArxmlGen_CompuMethodTextEntry' => \@TextTableElementsCfgErrDemRepDisbl_a
  };

  ## ImplementationDataTypes
  # DataTypes rba_IoDiagPs_xErrorType_tu8
  push @ImplDatatypes_a,
  {
    'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoDiagPs_xErrorType_tu8'},
    'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
    'rba_ArxmlGen_ImplDataTypeLongName'          =>
      {'content' => "Represents error types"},
    'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
      {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
  };

  ## ApplicationDataTypes
  # ApplicationDataType rba_IoDiagPs_xErrorType_appl_tu8
  push @ApplDatatypes_a,
  {
    'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoDiagPs_xErrorType_appl_tu8'},
    'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
    'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
    'rba_ArxmlGen_ApplDataTypeLongName'          =>
      {'content' => "Represents error types"},
    'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' =>
      {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
      . "rba_IoDiagPs_xErrorType_tu8_CompuMethod"},
    'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
      {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
      . "rba_IoDiagPs_xErrorType_tu8"}
  };

  ## BswCalledEntity
  my @dataBswCalledEntities_a      = ();
  my $dataOperations_pa = GetRteOperationsLookup();
  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {
    # Collect called entities
    if ( $dataOperation_ph->{'EntityType'} eq 'Called' )
    {
      push @dataBswCalledEntities_a,
      {
         'rba_ArxmlGen_ExecEntity__KEY'        => {'content' => $dataOperation_ph->{'EntityName'}},
         'rba_ArxmlGen_ExecEntityCategory'     => {'content' => 'Called'},
         'rba_ArxmlGen_ExecEntityImplEntryRef' => {'content' => "/RB/RBA/rba_IoDiagPs/BswModuleEntrys/" . $dataOperation_ph->{'EntryName'}}
      };
    }
  }

  # Push to ArxmlGen to generate a BSWMD file
  my $arxmlGenFileVersion_s = "";
  if($arxmlVersion_s eq "403")
  {
    $arxmlGenFileVersion_s = "4.0.3";
  }

  conf_process::Log("$nameComponent_s pushes arxml configuration to rba_ArxmlGen component");

  conf_process::Push
  (
    $nameComponent_s,
    ['rba_ArxmlGen'],
    {
      'rba_ArxmlGen__KEY'  => {'content' => 'rba_ArxmlGen'},
      'rba_ArxmlGen_Comp' =>
      {
        'rba_ArxmlGen_Comp__KEY'            => {'content' => $nameComponent_s},
        'rba_ArxmlGen_CompCategory'         => {'content' => 'BswModule'},
        'rba_ArxmlGen_CompIsStandalone'     => {'content' => 'false'},
        'rba_ArxmlGen_CompId'               => {'content' => $moduleId_s},
        'rba_ArxmlGen_CompIsConfigurable'   => {'content' => 'true'},
        'rba_ArxmlGen_CompIsStandardized'   => {'content' => 'false'},
        'rba_ArxmlGen_CompLongName'         => {'content' => $componentLongName_s},
        'rba_ArxmlGen_CompVersionAr'        => {'content' => $arxmlGenFileVersion_s},
        'rba_ArxmlGen_CompVersionSw'        =>
          {'content' => RBA_IODIAGPS_SW_MAJOR_VERSION . "." . RBA_IODIAGPS_SW_MINOR_VERSION
          . "." . RBA_IODIAGPS_SW_PATCH_VERSION},
        'rba_ArxmlGen_CompSwcBswMappingRef' =>  {'content' => '/RB/RBA/rba_IoDiagPs/SwcBswMappings/rba_IoDiagPs'},
        'rba_ArxmlGen_ApplDataType'         => \@ApplDatatypes_a,
        'rba_ArxmlGen_ImplDataType'         => \@ImplDatatypes_a,
        'rba_ArxmlGen_CalParam'             => \@Calibrations_a,
        'rba_ArxmlGen_CompuMethod'          => \@CompuMethods_a,
        'rba_ArxmlGen_ExecEntity'           => \@dataBswCalledEntities_a
      }
    },
    '/RB/RBA/rba_ArxmlGen/EcucModuleDefs'
  );

  ##########################################################################################################
  #                               rba_IoDiagPs_Static_BSWMD.arxml file by template
  ##########################################################################################################
  # Following information is needed in rba_IoDiagPs_Static_BSWMD.arxml:
  # - BswModuleEntrys
  # Reason: rba_ArxmlGen component does not support for BswModuleEntrys currently

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagPs_Static_BSWMD.xt';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoDiagPs', $dirSource_s . $nameTemplateFile_s);

  # No change of the contents of the xt file is intended here.

  # Write the contents of the template to the output file
  my $nameGenFile_s = 'rba_IoDiagPs_Static_BSWMD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);

  ##########################################################################################################
  #                                             SWCD file
  ##########################################################################################################
  # Following information is needed in the SWCD file:
  # - SwcBswMapping
  # - ClientServerInterfaces with description of operations and errors
  # - SwcImplementation
  # - Ports
  # - Events
  # - PortApiOptions with PortDefinedArgumentValues
  #   - RunnableEntitys
  # Note: the SWCD file is generated by own Perl library functions because rba_ArxmlGen does not support for it
  my $nameInterface_s        = $nameComponent_s . '_Service';
  my $nameBswInternalBehavior_s = 'BswInternalBehavior';
  my $nameSwcInternalBehavior_s = 'SwcInternalBehavior';

  my @dataSwCalledEntities_a      = ();
  my @dataSwSchedulableEntities_a = ();

  ####################################################################################################################
  # Generate the header of the file
  ####################################################################################################################
  my %arxmlContext_h;
  rba_IoDiagPs_Arxml_Ext::ArxmlFileBegin( \%arxmlContext_h, $nameAction_s, $arxmlVersion_s );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContext_h );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackageBegin( \%arxmlContext_h, 'RB' );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContext_h );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackageBegin( \%arxmlContext_h, 'RBA' );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContext_h );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackageBegin( \%arxmlContext_h, $nameComponent_s );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContext_h );

  ####################################################################################################################
  # Generate the SwcBswMapping: <SHORT-NAME>SwcBswMappings</SHORT-NAME>
  ####################################################################################################################
  @dataSwCalledEntities_a      = ();
  @dataSwSchedulableEntities_a = ();
  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {

    # Collect called entities
    if ( $dataOperation_ph->{'EntityType'} eq 'Called' )
    {
      push @dataSwCalledEntities_a,
        {
        'ShortName' => $dataOperation_ph->{'EntityName'},
        'Runnable'  => $dataOperation_ph->{'ShortName'}
        };
    }

    # Collect schedulable entities
    if ( $dataOperation_ph->{'EntityType'} eq 'Schedulable' )
    {
      push @dataSwSchedulableEntities_a,
        {
        'ShortName' => $dataOperation_ph->{'EntityName'},
        'Runnable'  => $dataOperation_ph->{'ShortName'}
        };
    }
  }
  rba_IoDiagPs_Arxml_Ext::ArxmlSwcBswMapping(
    \%arxmlContext_h,
    {
      'ShortName'        => $nameComponent_s,
      'InternalBehavior' => {
        'BSW' => {
          'ShortName'       => $nameBswInternalBehavior_s,
          'DescriptionName' => $nameComponent_s
        },
        'SWC' => {
          'ShortName'         => $nameSwcInternalBehavior_s,
          'ComponentTypeName' => $nameComponent_s
        }
      },
      'CalledEntities'      => \@dataSwCalledEntities_a,
      'SchedulableEntities' => \@dataSwSchedulableEntities_a
    }
  );

  ####################################################################################################################
  # Generate the client/server interfaces: <SHORT-NAME>PortInterfaces</SHORT-NAME>
  ####################################################################################################################
  rba_IoDiagPs_Arxml_Ext::ArxmlPackageBegin( \%arxmlContext_h, 'PortInterfaces' );
  rba_IoDiagPs_Arxml_Ext::ArxmlBlockBegin( \%arxmlContext_h, 'ELEMENTS' );

  rba_IoDiagPs_Arxml_Ext::ArxmlBlockBegin( \%arxmlContext_h, 'CLIENT-SERVER-INTERFACE' );
  rba_IoDiagPs_Arxml_Ext::ArxmlInlineElement( \%arxmlContext_h, 'SHORT-NAME', $nameInterface_s );
  rba_IoDiagPs_Arxml_Ext::ArxmlInlineElement( \%arxmlContext_h, 'IS-SERVICE', 'true' );
  rba_IoDiagPs_Arxml_Ext::ArxmlBlockBegin( \%arxmlContext_h, 'OPERATIONS' );
  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {
    if ( $dataOperation_ph->{'Interface'} eq 'Service' )
    {
      rba_IoDiagPs_Arxml_Ext::ArxmlClientServerOperation( \%arxmlContext_h, $nameInterface_s, $dataOperation_ph );
    }
  }
  rba_IoDiagPs_Arxml_Ext::ArxmlBlockEnd( \%arxmlContext_h, 'OPERATIONS' );
  rba_IoDiagPs_Arxml_Ext::ArxmlBlockBegin( \%arxmlContext_h, 'POSSIBLE-ERRORS' );
  rba_IoDiagPs_Arxml_Ext::ArxmlBlockBegin( \%arxmlContext_h, 'APPLICATION-ERROR' );
  rba_IoDiagPs_Arxml_Ext::ArxmlInlineElement( \%arxmlContext_h, 'SHORT-NAME', 'E_NOT_OK' );
  rba_IoDiagPs_Arxml_Ext::ArxmlInlineElement( \%arxmlContext_h, 'ERROR-CODE', '1' );
  rba_IoDiagPs_Arxml_Ext::ArxmlBlockEnd( \%arxmlContext_h, 'APPLICATION-ERROR' );
  rba_IoDiagPs_Arxml_Ext::ArxmlBlockEnd( \%arxmlContext_h, 'POSSIBLE-ERRORS' );
  rba_IoDiagPs_Arxml_Ext::ArxmlBlockEnd( \%arxmlContext_h, 'CLIENT-SERVER-INTERFACE' );

  rba_IoDiagPs_Arxml_Ext::ArxmlBlockEnd( \%arxmlContext_h, 'ELEMENTS' );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackageEnd( \%arxmlContext_h, 'PortInterfaces' );

  ####################################################################################################################
  # Generate the service component type (including internal behavior): <SHORT-NAME>SwComponentTypes</SHORT-NAME>
  ####################################################################################################################
  my @dataRunnables_a = ();
  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {
    if ( $dataOperation_ph->{'Interface'} eq 'Service' )
    {
      push @dataRunnables_a,
        {
        'ShortName'   => $dataOperation_ph->{'ShortName'},
        'Symbol'      => $dataOperation_ph->{'Symbol'},
        'IsReentrant' => 'true'
        };
    }
  }

  my @dataPPorts_a                      = ();
  my @dataRPorts_a                      = ();
  my @dataPortApiOptions_a              = ();
  my @dataOperationInvokedEvents_a      = ();
  my @dataSynchronousServerCallPoints_a = ();
  my @signalTypes_a = ( "Dio", "Pwm", "Cdrv" );

  # create module specific ports
  my %dataSignal_h;
  foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph } ) ) )
  {
    foreach my $signalType_s ( @signalTypes_a )
    {
      foreach my $nameSignal_s ( sort ( keys( %{ $ecucSignals_ph->{ $nameDataSet_s }->{ $signalType_s }})))
      {
        my %signalAttribute_h = %{ $ecucSignals_ph->{$nameDataSet_s}->{ $signalType_s }->{ $nameSignal_s }};

        if( (!defined( $dataSignal_h{ $nameSignal_s } ) ) &&
          ( $signalAttribute_h{'DiagnosisRequested'} != 0 ) )
        {
          $dataSignal_h{ $nameSignal_s } = [ $signalType_s, $signalAttribute_h{ 'rba_IoDiagPs_SignalIdentifier' }];
        }
      }
    }
  }

  foreach my $nameSignal_s ( sort( keys( %dataSignal_h )))
  {
    push @dataPPorts_a,
      {
      'ShortName' => $nameSignal_s,
      'Interface' => $nameInterface_s
      };

    foreach my $dataOperation_ph ( @{ $dataOperations_pa })
    {
      my $isOperationEnabled_s = 0;
      if ( $dataOperation_ph->{ 'Interface' } eq 'Service' )
      {
        $isOperationEnabled_s = 1;
      }
      if ($isOperationEnabled_s)
      {
        my $nameOperationInvokedEvent_s = "OIE_" . $dataOperation_ph->{ 'EventPrefix' } . '_' . $nameSignal_s;
        push @dataOperationInvokedEvents_a,
          {
          'ShortName'          => $nameOperationInvokedEvent_s,
          'OperationInterface' => $nameInterface_s,
          'OperationName'      => $dataOperation_ph->{ 'ShortName' },
          'InvokedOnPPort'     => $nameSignal_s,
          'StartRunnable'      => $dataOperation_ph->{ 'ShortName' }
          };
      }
    }

    my $typeIndex_s;
    if ($dataSignal_h{$nameSignal_s}[ 0 ] eq 'Dio' )
    {
      $typeIndex_s = 0;
    }
    elsif ($dataSignal_h{$nameSignal_s}[ 0 ] eq 'Pwm' )
    {
      $typeIndex_s = 1;
    }
    else
    {
      # Cdrv signal
      $typeIndex_s = 2;
    }

    push @dataPortApiOptions_a,
    {
      'ShortName' => 'PDA_' . $nameSignal_s,
      'PPort'     => $nameSignal_s,
      #############################
      # 1st port defined argument
      #############################
      'Type'      => 'uint16',
      'Typename'  => \@dataPortApiOptions_a,
      'Value'     => $dataSignal_h{ $nameSignal_s }[ 1 ],
      #############################
      # 2nd port defined argument
      #############################
      'Type_2'    => 'uint8',
      'Typename_2'=> \@dataPortApiOptions_a,
      'Value_2'   => $typeIndex_s
    };
  }
  rba_IoDiagPs_Arxml_Ext::ArxmlServiceComponentTypeWith2PortDefArgs(
    \%arxmlContext_h,
    {
      'ShortName'        => $nameComponent_s,
      'PPorts'           => \@dataPPorts_a,
      'RPorts'           => \@dataRPorts_a,
      'InternalBehavior' => {
         'ShortName'        => $nameSwcInternalBehavior_s,
         'DataTypeMappingSetRef' => '/RB/RBA/rba_IoDiagPs/DataTypeMappingSets/DataTypeMappingSet',
         'Events'           => { 'OperationInvoked' => \@dataOperationInvokedEvents_a },
         'PortApiOptions'   => \@dataPortApiOptions_a,
         'Runnables'        => \@dataRunnables_a
      }
    }
  );

  ####################################################################################################################
  # Generate the component implementation section: <SHORT-NAME>SwcImplementations</SHORT-NAME>
  ####################################################################################################################
  rba_IoDiagPs_Arxml_Ext::ArxmlPackageBegin( \%arxmlContext_h, 'SwcImplementations' );
  rba_IoDiagPs_Arxml_Ext::ArxmlBlockBegin( \%arxmlContext_h, 'ELEMENTS' );
  rba_IoDiagPs_Arxml_Ext::ArxmlSwcImplementation(
    \%arxmlContext_h,
    {
      'ShortName'        => $nameComponent_s,
      'Component'        => $nameComponent_s,
      'InternalBehavior' => $nameSwcInternalBehavior_s,
      'VendorId'         => '6',
      'SwcBswMappingRef' => '/RB/RBA/' . $nameComponent_s . '/SwcBswMappings/' . $nameComponent_s
    }
  );
  rba_IoDiagPs_Arxml_Ext::ArxmlBlockEnd( \%arxmlContext_h, 'ELEMENTS' );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackageEnd( \%arxmlContext_h, 'SwcImplementations' );

  ####################################################################################################################
  # Generate the footer of the file and write the file contents to the output file
  ####################################################################################################################
  rba_IoDiagPs_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContext_h );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackageEnd( \%arxmlContext_h, $nameComponent_s );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContext_h );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackageEnd( \%arxmlContext_h, 'RBA' );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContext_h );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackageEnd( \%arxmlContext_h, 'RB' );
  rba_IoDiagPs_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContext_h );
  rba_IoDiagPs_Arxml_Ext::ArxmlFileEnd( \%arxmlContext_h, $nameComponent_s . '_Cfg_SWCD.arxml', $dirDestination_s );
}

#----------------------------------------------------------------------------------------------------------------------
# GetRteOperationsLookup: Returns a list of rba_IoDiagPs operations and their properties (as a reference to an array)
#                      (this list is independent from the chosen ARXML version and is required in several
#                      sections of the ARXML output)
#  Function parameters, which are realised as port defined argument values are not listed here.
#
# Parameters:
# -
#----------------------------------------------------------------------------------------------------------------------

sub GetRteOperationsLookup
{
  my @dataOperations_a = (
    {
      'ShortName' => 'GetDiagInfo',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'stDiagInfo_cpu32',
          'Type'      => 'uint32',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GETDIAGINFO',
      'EntryName'   => 'rba_IoDiagPs_GetDiagInfo',
      'EntityName'  => 'GetDiagInfo',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagPs_GetDiagInfo'
    },
    {
      'ShortName' => 'ExeTstPls',
      'Interface' => 'Service',
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'EXETSTPLS',
      'EntryName'   => 'rba_IoDiagPs_ExeTstPls',
      'EntityName'  => 'ExeTstPls',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagPs_ExeTstPls'
    },
    {
      'ShortName' => 'CfgSigDiagDisbl',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'xCfgSigDiagDisbl_cb',
          'Type'      => 'boolean',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'CFGSIGDIAGDISBL',
      'EntryName'   => 'rba_IoDiagPs_CfgSigDiagDisbl',
      'EntityName'  => 'CfgSigDiagDisbl',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagPs_CfgSigDiagDisbl'
    },
    {
      'ShortName' => 'CfgSigDiagDemRepDisbl',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'xCfgSigDiagDemRepDisbl_cb',
          'Type'      => 'boolean',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'CfgSigDiagDemRepDisbl',
      'EntryName'   => 'rba_IoDiagPs_CfgSigDiagDemRepDisbl',
      'EntityName'  => 'CfgSigDiagDemRepDisbl',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagPs_CfgSigDiagDemRepDisbl'
    },
    {
      'ShortName' => 'ExeElecDiag',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'pLstPsInfo_cpu32',
          'Type'      => 'uint32',
          'Direction' => 'OUT'
        },
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'EXEELECDIAG',
      'EntryName'   => 'rba_IoDiagPs_ExeElecDiag',
      'EntityName'  => 'ExeElecDiag',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagPs_ExeElecDiag'
    },
    {
      'ShortName' => 'CfgSigDiagTstPlsDisbl',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'xCfgSigDiagTstPlsDisbl_cb',
          'Type'      => 'boolean',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'CFGSIGDIAGTSTPLSDISBL',
      'EntryName'   => 'rba_IoDiagPs_CfgSigDiagTstPlsDisbl',
      'EntityName'  => 'CfgSigDiagTstPlsDisbl',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagPs_CfgSigDiagTstPlsDisbl'
    },
    {
      'ShortName' => 'CfgDgnsCrnt',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'stDiagCrnt_cu8',
          'Type'      => 'uint8',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'CFGDGNSCRNT',
      'EntryName'   => 'rba_IoDiagPs_CfgDgnsCrnt',
      'EntityName'  => 'CfgDgnsCrnt',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagPs_CfgDgnsCrnt'
    },
    {
      'ShortName' => 'CfgErrDiagDemRepDisbl',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'xErrType_cu8',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoDiagPs_xErrorType_appl_tu8',
          'Direction' => 'IN'
        },
        {
          'ShortName' => 'xCfgErrDiagDemRepDisbl_cb',
          'Type'      => 'boolean',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'CfgErrDiagDemRepDisbl',
      'EntryName'   => 'rba_IoDiagPs_CfgErrDiagDemRepDisbl',
      'EntityName'  => 'CfgErrDiagDemRepDisbl',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagPs_CfgErrDiagDemRepDisbl'
    }
  );
  return \@dataOperations_a;
}

###################################################################################################
# Methods for validating
###################################################################################################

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
  my $ecucDevice_pa = $ecuc_ph->{'rba_IoDiagPs_Device'};
  if ( !defined($ecucDevice_pa) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No device information found in ECU configuration parameters!");
  }
  %result_h =
    rba_IoDiagPs_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDevice_pa, 'rba_IoDiagPs_Device',
    'rba_IoDiagPs_Device__KEY' );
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
    my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoDiagPs_DeviceCompName'};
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
    $resultDevice_h{'rba_IoDiagPs_DeviceCompName'} = $ecucDeviceCompName_s;

    # Validate and store Dio device descriptor name
    my $ecucDeviceDescNameDio_ph = $ecucDevice_ph->{'rba_IoDiagPs_DeviceDescNameDio'};
    if ( defined($ecucDeviceDescNameDio_ph) )
    {
      my $ecucDeviceDescNameDio_s = $ecucDeviceDescNameDio_ph->{'content'};
      if ( ( length($ecucDeviceDescNameDio_s) == 0 ) || !( $ecucDeviceDescNameDio_s =~ /^[A-Za-z_][A-Za-z0-9_]*$/ ) )
      {
        conf_process::Exit( "ERROR ($nameAction_s): The Dio descriptor name for device \"$nameDevice_s\" contains "
            . "invalid characters or is empty!" );
      }
      $resultDevice_h{'rba_IoDiagPs_DeviceDescNameDio'} = $ecucDeviceDescNameDio_s;
    } ## end if ( defined($ecucDeviceDescNameDio_ph...

    # Validate and store Pwm device descriptor name
    my $ecucDeviceDescNamePwm_ph = $ecucDevice_ph->{'rba_IoDiagPs_DeviceDescNamePwm'};
    if ( defined($ecucDeviceDescNamePwm_ph) )
    {
      my $ecucDeviceDescNamePwm_s = $ecucDeviceDescNamePwm_ph->{'content'};
      if ( ( length($ecucDeviceDescNamePwm_s) == 0 ) || !( $ecucDeviceDescNamePwm_s =~ /^[A-Za-z_][A-Za-z0-9_]*$/ ) )
      {
        conf_process::Exit( "ERROR ($nameAction_s): The Pwm descriptor name for device \"$nameDevice_s\" contains "
            . "invalid characters or is empty!" );
      }
      $resultDevice_h{'rba_IoDiagPs_DeviceDescNamePwm'} = $ecucDeviceDescNamePwm_s;
    } ## end if ( defined($ecucDeviceDescNamePwm_ph...

    # Validate and store Cdrv device descriptor name
    my $ecucDeviceDescNameCdrv_ph = $ecucDevice_ph->{'rba_IoDiagPs_DeviceDescNameCdrv'};
    if ( defined($ecucDeviceDescNameCdrv_ph) )
    {
      my $ecucDeviceDescNameCdrv_s = $ecucDeviceDescNameCdrv_ph->{'content'};
      if ( ( length($ecucDeviceDescNameCdrv_s) == 0 ) || !( $ecucDeviceDescNameCdrv_s =~ /^[A-Za-z_][A-Za-z0-9_]*$/ ) )
      {
        conf_process::Exit( "ERROR ($nameAction_s): The Cdrv descriptor name for device \"$nameDevice_s\" contains "
            . "invalid characters or is empty!" );
      }
      $resultDevice_h{'rba_IoDiagPs_DeviceDescNameCdrv'} = $ecucDeviceDescNameCdrv_s;
    } ## end if ( defined($ecucDeviceDescNameCdrv_ph...

    # Validate and store device header file name
    my $ecucDeviceHeader_ph = $ecucDevice_ph->{'rba_IoDiagPs_DeviceHeader'};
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
    $resultDevice_h{'rba_IoDiagPs_DeviceHeader'} = $ecucDeviceHeader_s;

    # Validation of this device is finished
    # -> replace the original device data structure with the simplified structure prepared above
    $result_h{$nameDevice_s} = \%resultDevice_h;
  } ## end foreach my $nameDevice_s ( ...

  # Return result
  return %result_h;
} ## end sub GetDevices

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
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoDiagPs_General'};
  if ( !defined($ecucGeneral_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
  }

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoDiagPs_VersionInfoApi'};
  if ( !defined($ecucVersionInfoApi_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
  }
  $result_h{'rba_IoDiagPs_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'} );

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoDiagPs_DevErrorDetect'};
  if ( !defined($ecucDevErrorDetect_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
  }
  $result_h{'rba_IoDiagPs_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );

  # Validate and store the arxml version selection
  my $ecucArxmlVersion_ph = $ecucGeneral_ph->{'rba_IoDiagPs_GenArxmlVersion'};
  my $ecucArxmlVersion_s;
  if ( !defined( $ecucArxmlVersion_ph ))
  {
    $ecucArxmlVersion_s = 'GEN_ARXML_VERSION_403';
  }
  else
  {
    $ecucArxmlVersion_s  = $ecucArxmlVersion_ph->{'content'};
  }

  if ( $ecucArxmlVersion_s ne 'GEN_ARXML_VERSION_403' )
  {
    conf_process::Exit("ERROR ($nameAction_s): Invalid setting of the arxml version parameter!");
  }
  $result_h{'rba_IoDiagPs_GenArxmlVersion'} = $ecucArxmlVersion_s;

  return %result_h;
} ## end sub GetGeneral

#---------------------------------------------------------------------------------------------------
#
# GetSignals
#
# Checks the validity of the forwarded signals and stores them in a more efficient structure
# It also adds the parameter DiagnosisRequested to a specific signal to indicate
# if a diagnosis container is present at the signals configuration (set to 1, 0 otherwise)
# It also adds the parameter TestPulseAvailable to a specific signal to indicate
# if test pulses should be permanently deactivated for this signal (set to 0, 1 otherwise)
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
  my $ecucDataSets_pa = $ecuc_ph->{'rba_IoDiagPs_ConfigSet'};

  my %ecucDataSetsSignals_h =
    rba_IoDiagPs_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoDiagPs_ConfigSet',
    'rba_IoDiagPs_ConfigSet__KEY' );
  my $numDataSets_s = keys(%ecucDataSetsSignals_h);
  if ( $numDataSets_s > 0 )
  {

    my @signalTypes_a = ( "Dio", "Pwm", "Cdrv" );
    my %ecucConfig_h;

    # Store the signal information in a hash based structure
    foreach my $signalType_s (@signalTypes_a)
    {
      foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
      {
        my %ecucSignals_h = rba_IoDiagPs_Ext::GetHashFromKeyedArray(
          $nameAction_s,
          $ecucDataSetsSignals_h{$nameDataSet_s}->{ 'rba_IoDiagPs_Signal' . $signalType_s },
          'rba_IoDiagPs_Signal' . $signalType_s,
          'rba_IoDiagPs_Signal' . $signalType_s . '__KEY'
        );
        $ecucConfig_h{$nameDataSet_s}->{ 'rba_IoDiagPs_Signal' . $signalType_s } = \%ecucSignals_h;
      }
    }

    @signalTypes_a = ( "Dio", "Pwm" );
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

        foreach my $nameSignal_s (
          sort( keys( %{ $ecucConfig_h{$nameDataSet_s}->{ 'rba_IoDiagPs_Signal' . $signalType_s } } ) ) )
        {
          my $ecucSignal_ph = $ecucConfig_h{$nameDataSet_s}->{ 'rba_IoDiagPs_Signal' . $signalType_s }->{$nameSignal_s};
          my %ecucSignal_h;

          # Validate signal short names
          if ( ( length($nameSignal_s) == 0 ) || ( $nameSignal_s =~ /[^A-Za-z0-9_]/ ) )
          {
            conf_process::Exit( "ERROR ($nameAction_s): The \"$signalType_s\" signal name \"$nameSignal_s\" in data "
                . "set \"$nameDataSet_s\" contains invalid characters or is empty!" );
          }

          # Get and validate diagnosis container
          if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_Diag'}->{'rba_IoDiagPs_Diag__KEY'} ) )
          {
            $ecucSignal_h{'DiagnosisRequested'} = 1;

            # Validate and store diagnostic test pulse support (optional parameter with default value "true")
            my $ecucSignalDiagTestPulseSupport_s =
              $ecucSignal_ph->{'rba_IoDiagPs_Diag'}->{'rba_IoDiagPs_DiagTestPulse'}->{'content'};
            if ( defined($ecucSignalDiagTestPulseSupport_s) )
            {
              $ecucSignalDiagTestPulseSupport_s = conf_process::GetBoolean($ecucSignalDiagTestPulseSupport_s);
            }
            else
            {
              $ecucSignalDiagTestPulseSupport_s = 1;    # default value: test pulses active
            }
            $ecucSignal_h{'TestPulseAvailable'} = $ecucSignalDiagTestPulseSupport_s;

            # Validate and store electric fault assignments
            my @diagFaultDemEventParameters_a = (
              'rba_IoDiagPs_DiagDemEventSCB', 'rba_IoDiagPs_DiagDemEventSCG',
              'rba_IoDiagPs_DiagDemEventOL',  'rba_IoDiagPs_DiagDemEventOT'
            );

            foreach my $diagFaultDemEventParameter_s (@diagFaultDemEventParameters_a)
            {
              my $diagFaultDemEvent_s;
              $diagFaultDemEvent_s =
                $ecucSignal_ph->{'rba_IoDiagPs_Diag'}->{$diagFaultDemEventParameter_s}->{'content'};
              if ( defined($diagFaultDemEvent_s) )
              {
                $diagFaultDemEvent_s =~ /.*\/([^\/]+$)/;
                $ecucSignal_h{$diagFaultDemEventParameter_s} = $1;
              }
            } ## end foreach my $diagFaultDemEventParameter_s...
          } ## end if ( defined( $ecucSignal_ph...
          else
          {

            # No diagnosis container for this signal -> don't store it in the result hash
            #          next;
            $ecucSignal_h{'DiagnosisRequested'} = 0;
            $ecucSignal_h{'TestPulseAvailable'} = 0;
          } ## end else [ if ( defined( $ecucSignal_ph...

          # Validate and store connectors
          my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoDiagPs_ConnectedTo'};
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

            # Check only if diagnostic support is requested
            if ( $ecucSignal_h{'DiagnosisRequested'} == 1 )
            {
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
                !defined( $devices_ph->{$ecucSignalDeviceType_s}->{ 'rba_IoDiagPs_DeviceDescName' . $signalType_s } ) )
              {
                conf_process::Exit( "ERROR ($nameAction_s): The device type \"$ecucSignalDeviceType_s\" "
                    . "configured for \"$signalType_s\" signal \"$nameSignal_s\" in " . "data set \"$nameDataSet_s\" does not provide "
                    . "a device descriptor for \"$signalType_s\" signals!" );
              } ## end if ( !defined( $devices_ph...
            } ## end if ( $ecucSignal_h{'DiagnosisRequested'...
          } ## end foreach my $ecucSignalConnectedTo_ph...
          $ecucSignal_h{'rba_IoDiagPs_ConnectedTo'} = $ecucSignalConnectedTo_pa;

          if ( $signalType_s eq "Dio" )
          {

            # Validate and store direction setting
            my $ecucSignalDirection_ph = $ecucSignal_ph->{'rba_IoDiagPs_Direction'};
            my $ecucSignalDirection_s;
            if ( defined($ecucSignalDirection_ph) )
            {
              $ecucSignalDirection_s = $ecucSignalDirection_ph->{'content'};
              if ( ( $ecucSignalDirection_s ne 'Input' ) && ( $ecucSignalDirection_s ne 'Output' ) )
              {
                conf_process::Exit(
                  "ERROR ($nameAction_s): Invalid setting of the direction parameter of \"$signalType_s\" "
                    . "signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!" );
              }
            } ## end if ( defined($ecucSignalDirection_ph...
            else
            {
              conf_process::Exit( "ERROR ($nameAction_s): No direction information found for \"$signalType_s\" "
                  . "signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!" );
            }
            $ecucSignal_h{'rba_IoDiagPs_Direction'} = $ecucSignalDirection_s;

            # Validate and store direction changeable setting
            my $ecucSignalDirectionChangeable_ph = $ecucSignal_ph->{'rba_IoDiagPs_DirectionChangeable'};
            my $ecucSignalDirectionChangeable_s;
            if ( !defined($ecucSignalDirectionChangeable_ph) )
            {
              conf_process::Exit(
                "ERROR ($nameAction_s): No direction changeable information found for \"$signalType_s\" "
                  . "signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!" );
            }
            $ecucSignalDirectionChangeable_s =
              conf_process::GetBoolean( $ecucSignalDirectionChangeable_ph->{'content'} );
            $ecucSignal_h{'rba_IoDiagPs_DirectionChangeable'} = $ecucSignalDirectionChangeable_s;

            # Break with an error message in the following cases:
            # - diagnosis is requested AND it's an input signal
            # - diagnosis is requested AND direction is changeable
            if ( ( $ecucSignal_h{'DiagnosisRequested'} == 1 ) && ( $ecucSignalDirection_s eq 'Input' ) )
            {
              conf_process::Exit( "ERROR ($nameAction_s): Diagnosis requested AND \"$signalType_s\" input "
                  . "signal \"$nameSignal_s\" in data set \"$nameDataSet_s\". This is not supported!" );
            }

            if ( ( $ecucSignal_h{'DiagnosisRequested'} == 1 ) && ($ecucSignalDirectionChangeable_s) )
            {
              conf_process::Exit( "ERROR ($nameAction_s): Diagnosis requested AND direction is changeable for "
                  . "\"$signalType_s\" signal \"$nameSignal_s\" in data set \"$nameDataSet_s\". This is not supported!"
              );
            }
          }

          # Validate and store signal identifier setting
          my $ecucSignalIdentifier_ph = $ecucSignal_ph->{'rba_IoDiagPs_SignalIdentifier'};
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
            $ecucSignal_h{'rba_IoDiagPs_SignalIdentifier'} = $ecucSignalIdentifier_s;
          }

          # Check if signal is calibratable
          my $ecucSignalCalibratable_ph = $ecucSignal_ph->{'rba_IoDiagPs_Calibratable'};
          if ( defined($ecucSignalCalibratable_ph) )
          {
            my $ecucSignalCalibratable_s = $ecucSignalCalibratable_ph->{'content'};
            if ( defined($ecucSignalCalibratable_s) )
            {
              $ecucSignalCalibratable_s = conf_process::GetBoolean($ecucSignalCalibratable_s);
            }
            else
            {
              $ecucSignalCalibratable_s = 0;    # default value: calibratable is false
            }
            if ( 1 == $ecucSignalCalibratable_s )
            {
              # signal is calibratable - set calibratable flag to true
              $ecucSignal_h{'Calibratable'} = 1;
            }
            else
            {
              # signal is not calibratable - set calibratable flag to false
              $ecucSignal_h{'Calibratable'} = 0;
            }
          }
          else
          {
            # calibratable undefined - set calibratable flag to false (default)
            $ecucSignal_h{'Calibratable'} = 0;
          }

          # Ensure that all configuration data sets contain exactly the same set of valid signal names
          # by looping over all data sets and check for the signal, if it is missing create the signal with
          # diagnosis deactivated
          foreach my $nameConfigSet_s ( sort( keys(%ecucConfig_h) ) )
          {
            if (
              !defined( $ecucConfig_h{$nameConfigSet_s}->{ 'rba_IoDiagPs_Signal' . $signalType_s }->{$nameSignal_s} ) )
            {
              $result_h{$nameConfigSet_s}->{$signalType_s}->{$nameSignal_s}->{'rba_IoDiagPs_SignalIdentifier'} = $ecucSignalIdentifier_s;
              $result_h{$nameConfigSet_s}->{$signalType_s}->{$nameSignal_s}->{'DiagnosisRequested'} = 0;
              $result_h{$nameConfigSet_s}->{$signalType_s}->{$nameSignal_s}->{'TestPulseAvailable'} = 0;
              $result_h{$nameConfigSet_s}->{$signalType_s}->{$nameSignal_s}->{'Calibratable'} = 0;
              $result_h{$nameConfigSet_s}->{$signalType_s}->{$nameSignal_s}->{'rba_IoDiagPs_ConnectedTo'}[0]->{'DeviceType'} = '-';
            }
          }

          # Validation of this signal is finished
          # -> replace the original signal data structure with the simplified structure prepared above
          $result_h{$nameDataSet_s}->{$signalType_s}->{$nameSignal_s} = \%ecucSignal_h;
        } ## end foreach my $nameSignal_s ( ...
      } ## end foreach my $nameDataSet_s (...
    }

    # Validate Cdrv signals
    foreach my $nameDataSet_s ( sort( keys(%ecucConfig_h) ) )
    {
      foreach my $nameSignal_s ( sort( keys( %{ $ecucConfig_h{$nameDataSet_s}->{'rba_IoDiagPs_SignalCdrv'} } ) ) )
      {
        my $ecucSignal_ph = $ecucConfig_h{$nameDataSet_s}->{'rba_IoDiagPs_SignalCdrv'}->{$nameSignal_s};
        my %ecucSignal_h;

        # Validate signal short name
        if ( ( length($nameSignal_s) == 0 ) || ( $nameSignal_s =~ /[^A-Za-z0-9_]/ ) )
        {
          conf_process::Exit( "ERROR ($nameAction_s): The Cdrv signal name \"$nameSignal_s\" in data "
              . "set \"$nameDataSet_s\" contains invalid characters or is empty!" );
        }

        # Validate and store connector
        my $ecucSignalConnectedTo_s = $ecucSignal_ph->{'rba_IoDiagPs_ConnectedTo'}->{'content'};
        if ( !defined($ecucSignalConnectedTo_s) )
        {
          conf_process::Exit( "ERROR ($nameAction_s): No connection information found for Cdrv "
              . "signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!" );
        }
        if ( $ecucSignalConnectedTo_s !~ m/(^[A-Z][A-Z,a-z,0-9]*?)_.*/ )
        {
          conf_process::Exit( "ERROR ($nameAction_s): The connection specification \"$ecucSignalConnectedTo_s\" "
              . "of Cdrv signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" does not match the pattern for "
              . "valid connection specifications!" );
        } ## end if ( $ecucSignalConnectedTo_s...
        my $ecucSignalDeviceType_s = $1;
        if ( !exists( $devices_ph->{$ecucSignalDeviceType_s} ) )
        {
          conf_process::Exit( "ERROR ($nameAction_s): The device type \"$ecucSignalDeviceType_s\" "
              . "configured for Cdrv signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" does not exist "
              . "in this project!" );
        } ## end if ( !exists( $devices_ph...
        if ( !defined( $devices_ph->{$ecucSignalDeviceType_s}->{'rba_IoDiagPs_DeviceDescNameCdrv'} ) )
        {
          conf_process::Exit( "ERROR ($nameAction_s): The device type \"$ecucSignalDeviceType_s\" configured "
              . "for Cdrv signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" does not provide a device descriptor "
              . "for Cdrv signals!" );
        } ## end if ( !defined( $devices_ph...
        $ecucSignal_h{'rba_IoDiagPs_ConnectedTo'} = $ecucSignalDeviceType_s;

        # Validate and store diagnostic test pulse support (optional parameter with default value "true")
        my $ecucSignalDiagTestPulseSupport_s =
          $ecucSignal_ph->{'rba_IoDiagPs_DiagTestPulse'}->{'content'};
        if ( defined($ecucSignalDiagTestPulseSupport_s) )
        {
          $ecucSignalDiagTestPulseSupport_s = conf_process::GetBoolean($ecucSignalDiagTestPulseSupport_s);
        }
        else
        {
          $ecucSignalDiagTestPulseSupport_s = 1;    # default value: test pulses active
        }
        $ecucSignal_h{'TestPulseAvailable'} = $ecucSignalDiagTestPulseSupport_s;

        # Validate and store electric fault assignments
        my @diagFaultDemEventParameters_a = (
          'rba_IoDiagPs_DiagDemEventSCB', 'rba_IoDiagPs_DiagDemEventSCG',
          'rba_IoDiagPs_DiagDemEventOL',  'rba_IoDiagPs_DiagDemEventOT'
        );

        foreach my $diagFaultDemEventParameter_s (@diagFaultDemEventParameters_a)
        {
          my $diagFaultDemEvent_s = $ecucSignal_ph->{$diagFaultDemEventParameter_s}->{'content'};
          if ( defined($diagFaultDemEvent_s) )
          {
            $diagFaultDemEvent_s =~ /.*\/([^\/]+$)/;
            $ecucSignal_h{$diagFaultDemEventParameter_s} = $1;
          }
        } ## end foreach my $diagFaultDemEventParameter_s...

        # diagnosis is always requested for Cdrv signals
        $ecucSignal_h{'DiagnosisRequested'} = 1;

        # Store signal in result hash
        $result_h{$nameDataSet_s}->{'Cdrv'}->{$nameSignal_s} = \%ecucSignal_h;

        # Ensure that all configuration data sets contain exactly the same set of valid signal names
        foreach my $nameDataSet2_s ( sort( keys(%ecucConfig_h) ) )
        {
          if ( $nameDataSet_s ne $nameDataSet2_s )
          {
            my $signalFound_s = 0;
            foreach
              my $nameSignal2_s ( sort( keys( %{ $ecucConfig_h{$nameDataSet2_s}->{'rba_IoDiagPs_SignalCdrv'} } ) ) )
            {
              if ( $nameSignal_s eq $nameSignal2_s )
              {
                # $nameSignal is present in this configset
                $signalFound_s = 1;
                last;
              }
            }
            if ( 0 == $signalFound_s )
            {
              # $nameSignal is not present in DataSet2, create it with default values
              $result_h{$nameDataSet2_s}->{'Cdrv'}->{$nameSignal_s}->{'DiagnosisRequested'} = 0;
              $result_h{$nameDataSet2_s}->{'Cdrv'}->{$nameSignal_s}->{'TestPulseAvailable'} = 0;
              $result_h{$nameDataSet2_s}->{'Cdrv'}->{$nameSignal_s}->{'rba_IoDiagPs_ConnectedTo'} = '-';
            }
          }
        }
      }
    }

    # add the signal identifier to each Cdrv signal
    foreach my $nameDataSet_s ( sort( keys( %result_h ) ) )
    {
      my $cdrvSignalCntr_s = 0;
      foreach my $nameCdrvSignal_s ( sort( keys( %{ $result_h{$nameDataSet_s}->{ 'Cdrv' }})))
      {
        $result_h{$nameDataSet_s}->{'Cdrv'}->{ $nameCdrvSignal_s }->{ 'rba_IoDiagPs_SignalIdentifier' }
          = $cdrvSignalCntr_s;
        $cdrvSignalCntr_s++;
      } ## end foreach my $nameCdrvSignal_s...
    } ## end foreach my $nameDataSet_s (...

    # Check that there are no Dio and Pwm signals with the same name
    foreach my $nameDataSet_s ( sort( keys(%result_h) ) )
    {
      foreach my $nameDioSignal_s ( sort( keys( %{ $result_h{$nameDataSet_s}->{'Dio'} } ) ) )
      {
        foreach my $namePwmSignal_s ( sort( keys( %{ $result_h{$nameDataSet_s}->{'Pwm'} } ) ) )
        {
          if ( $nameDioSignal_s eq $namePwmSignal_s )
          {
            conf_process::Exit( "ERROR ($nameAction_s): A Dio signal and a Pwm signal have the same "
                . "name \"$nameDioSignal_s\""
                . " This is not supported!" );
          }
        }
      }
    } ## end foreach my $nameDataSet_s (...

    # Check that there are no Dio and Cdrv signals with the same name
    foreach my $nameDataSet_s ( sort( keys(%ecucConfig_h) ) )
    {
      foreach my $nameDioSignal_s ( sort( keys( %{ $ecucConfig_h{$nameDataSet_s}->{'Dio'} } ) ) )
      {
        foreach my $nameCdrvSignal_s ( sort( keys( %{ $ecucConfig_h{$nameDataSet_s}->{'Cdrv'} } ) ) )
        {
          if ( $nameDioSignal_s eq $nameCdrvSignal_s )
          {
            conf_process::Exit( "ERROR ($nameAction_s): A Dio signal and a Cdrv signal have the same "
                . "name \"$nameDioSignal_s\""
                . " This is not supported!" );
          }
        }
      }
    } ## end foreach my $nameDataSet_s (...

    # Check that there are no Pwm and Cdrv signals with the same name
    foreach my $nameDataSet_s ( sort( keys(%ecucConfig_h) ) )
    {
      foreach my $namePwmSignal_s ( sort( keys( %{ $ecucConfig_h{$nameDataSet_s}->{'Pwm'} } ) ) )
      {
        foreach my $nameCdrvSignal_s ( sort( keys( %{ $ecucConfig_h{$nameDataSet_s}->{'Cdrv'} } ) ) )
        {
          if ( $namePwmSignal_s eq $nameCdrvSignal_s )
          {
            conf_process::Exit( "ERROR ($nameAction_s): A Pwm signal and a Cdrv signal have the same "
                . "name \"$namePwmSignal_s\""
                . " This is not supported!" );
          }
        }
      }
    } ## end foreach my $nameDataSet_s (...
  } ## end if ( $numDataSets_s > ...

  return %result_h;

} ## end sub GetSignals

#-- End package
{
  1;
}
__END__
