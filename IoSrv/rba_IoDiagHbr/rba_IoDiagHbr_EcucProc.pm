#
###################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
###################################################################################################
#

package rba_IoDiagHbr_EcucProc;

use strict;
use conf_process;

#**********************************************************************************************************************
# Constants
#**********************************************************************************************************************
use constant RBA_IODIAGHBR_SW_MAJOR_VERSION => 6;
use constant RBA_IODIAGHBR_SW_MINOR_VERSION => 14;
use constant RBA_IODIAGHBR_SW_PATCH_VERSION => 0;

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
# - self-forward the reference of Dem events to rba_IoDiagHbr
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub Prepare
{
  my $dirScripts_s     = $_[2];
  # Create initial log entry
  my $nameAction_s = 'rba_IoDiagHbr_Prepare';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Include additional helper routines for this action
  require( $dirScripts_s . 'rba_IoDiagHbr_Ext.pm' );

  # Get the ECUC values for this module and validate them
  my $ecuc_ph = conf_process::Pop('rba_IoDiagHbr');

  if ( defined($ecuc_ph) )
  {
    # Signal array with Dem creation enabled
    my %signalDemEnabled_h;

    # Get the configuration data sets from ECUC values and store them in normalized form
    my $ecucDataSets_pa = $ecuc_ph->{'rba_IoDiagHbr_ConfigSet'};

    # Get config data set
    my %ecucDataSetsSignals_h =
      rba_IoDiagHbr_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoDiagHbr_ConfigSet',
      'rba_IoDiagHbr_ConfigSet__KEY' );
    my $numDataSets_s = keys(%ecucDataSetsSignals_h);

    # Hash of signal with Monitored Comp and Other Monitored Comp to check the consistency
    my %signalMonitoredDem;

    # Proceed only if the number of data set is bigger than zero
    if ( $numDataSets_s > 0 )
    {
      # Loop for each data set
      foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
      {
        # Array to be pushed back to rba_IoDiagHbr for each data set
        my @signalPushBack_a = ();

        # Get signal array of this data set
        my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoDiagHbr_Signal'};

        # Loop for each signal
        foreach my $signalData_ph ( @{$ecucSignals_pa} )
        {
          # Proceed only if diagnosis is requested for the signal
          if( exists ( $signalData_ph->{'rba_IoDiagHbr_Diag'}->{'rba_IoDiagHbr_Diag__KEY'} ) )
          {
            # Store the signal name
            my $signalName_s = $signalData_ph->{'rba_IoDiagHbr_Signal__KEY'}->{'content'};

            # Hash of Dem event references to be pushed back for each signal
            my %diagDataPushed_h = (
            'rba_IoDiagHbr_Diag__KEY' => {'content' =>
                $signalData_ph->{'rba_IoDiagHbr_Diag'}->{'rba_IoDiagHbr_Diag__KEY'}->{'content'}}
            );

            # Get monitored component and other monitor component
            my $monitoredComp_s = '';
            my $otherMonitoredComp_s = '';
            my $errMsg_st;
            if (exists $signalData_ph->{'rba_IoDiagHbr_Diag'}->{'rba_IoDiagHbr_DiagMonitoredCompOther'}->{'content'})
            {
              $otherMonitoredComp_s = $signalData_ph->{'rba_IoDiagHbr_Diag'}->
                    {'rba_IoDiagHbr_DiagMonitoredCompOther'}->{'content'};
            }

            if (exists $signalData_ph->{'rba_IoDiagHbr_Diag'}->{'rba_IoDiagHbr_DiagMonitoredComp'}->{'content'})
            {
              $monitoredComp_s = $signalData_ph->{'rba_IoDiagHbr_Diag'}->
                {'rba_IoDiagHbr_DiagMonitoredComp'}->{'content'};

              my $tempMonitoredComp_s = $monitoredComp_s;
              $tempMonitoredComp_s =~ /.*\/([^\/]+$)/;

              if ( ($1 eq 'other_component') &&
                 ( (! defined $otherMonitoredComp_s) || ($otherMonitoredComp_s eq '') ) )
              {
                $errMsg_st = "ERROR ($nameAction_s): Other Monitored Component ".
                 "is missing for the signal \"$signalName_s\" when Monitored Component is \"other_component\"";
              }
            }

            # Array of error type
            my @errList_a = ('SCB1', 'SCB2', 'SCG1', 'SCG2', 'SCOL', 'OL',
            'OT', 'UV');

            # Loop for each error type
            foreach my $errType_s ( @errList_a)
            {
              if( defined ( $signalData_ph->{'rba_IoDiagHbr_Diag'}->
                {'rba_IoDiagHbr_DynCreate_RBA_IODIAGHBR_'.$errType_s}->{'content'} ) )
              {
                my $dynCreateSwitch = $signalData_ph->{'rba_IoDiagHbr_Diag'}->
                {'rba_IoDiagHbr_DynCreate_RBA_IODIAGHBR_'.$errType_s}->{'content'};

                # Proceed only if the switch is Standard
                if ($dynCreateSwitch eq "Standard")
                {
                   # Check the consistency for (other) monitored component
                   if(! exists $signalMonitoredDem{$signalName_s})
                   {
                      $signalMonitoredDem{$signalName_s} =
                      {
                       'MonitoredComp' =>  $monitoredComp_s,
                       'OtherMonitoredComp' => $otherMonitoredComp_s
                      };
                  }
                  else
                  {
                    if ( ($signalMonitoredDem{$signalName_s}->{'MonitoredComp'} ne $monitoredComp_s )
                    || ($signalMonitoredDem{$signalName_s}->{'OtherMonitoredComp'} ne $otherMonitoredComp_s) )
                    {
                      $errMsg_st = "ERROR ($nameAction_s): Other Monitored Component or Monitored Component ".
                      "of the signal \"$signalName_s\" is not the same in all data sets";
                    }
                  }

                  # Monitored comp must be configured
                  if ($monitoredComp_s eq '')
                  {
                    conf_process::Exit("ERROR ($nameAction_s): Diagnosis Monitored Component".
                         " is missing for the signal \"$signalName_s\"".
                         "when one of Dem dynamic creation is Standard");
                  }
                  # Check the consistency for (other) monitored comp
                  # Other monitored comp must be configured in case that monitored comp is other_component
                  elsif (defined $errMsg_st)
                  {
                    conf_process::Exit($errMsg_st);
                  }

                  @diagDataPushed_h{keys %$_} = values %$_ for
                  {
                    'rba_IoDiagHbr_DiagDemEvent'.$errType_s =>
                    {
                      'content' => '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemConfigSet/'.
                      'RBA_IODIAGHBR_'.$signalName_s.'_'.$errType_s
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
                      "DemEventName" => 'RBA_IODIAGHBR_'.$signalName_s.'_'.$errType_s,
                      "MonitoredComp" => $monitoredComp_s,
                      "OtherMonitoredComp" => $otherMonitoredComp_s
                    };
                  }
                } # end f ($dynCreateSwitch eq...
                # Throw an error when the switch is configured as an invalid value
                elsif ($dynCreateSwitch ne "Disabled")
                {
                  conf_process::Exit("ERROR ($nameAction_s): The signal \"$signalName_s\" in ".
                  "the data set \"$nameDataSet_s\" contains invalid "."value \"$dynCreateSwitch\" ".
                   "for the parameter \"rba_IoDiagHbr_DynCreate_RBA_IODIAGHBR_$errType_s\"");
                }
              } # end if( defined ( $signalData_ph->{
            } # end foreach my $errorType_s ( ...

            push (@signalPushBack_a, {
                'rba_IoDiagHbr_Signal__KEY' => {'content' => $signalName_s},
                'rba_IoDiagHbr_Diag' => \%diagDataPushed_h
            } );

          } # end if( exists ( ...
        } # end foreach my $signalData_ph...

        # push data back to rba_IoDiagHbr after adding Dem event reference
        if ($#signalPushBack_a >= 0)
        {
          conf_process::Push
          (
            'rba_IoDiagHbr',
             [ 'rba_IoDiagHbr' ],
             {
               'rba_IoDiagHbr__KEY' => { 'content' => 'rba_IoDiagHbr' },
               'rba_IoDiagHbr_ConfigSet' =>
               {
                 'rba_IoDiagHbr_ConfigSet__KEY' => { 'content' => $nameDataSet_s },
                 'rba_IoDiagHbr_Signal'=> \@signalPushBack_a
               },
             },
             '/RB/RBA/rba_IoDiagHbr/EcucModuleDefs'
          );
        }
      } # end foreach my $nameDataSet_s ...
    } # end if ( $numDataSets_s...

    # push to Dem module
    if( (keys(%signalDemEnabled_h) ) > 0 )
    {
      my @demEventData_a = ();
      foreach my $signalDem_hp (sort ( keys (%signalDemEnabled_h) ) )
      {
        my %demEventConfig_h = PrepareDemEvent( $nameAction_s, $signalDemEnabled_h{$signalDem_hp} );
        push (@demEventData_a, \%demEventConfig_h);
      }

      # forward data to  module
      conf_process::Push
      (
        'rba_IoDiagHbr',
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
# PrepareDemEvent
#
# Prepare the Dem configuration to be forwarded to Dem module
#
# parameters:
# 0: action name
# 1: hash that stores:
#         - signal name
#         - error type (SCB1, SCB2, SCG1, SCG2, SCOL, OL, OT, UV)
#         - Dem event name
#         - monitored component
#         - other monitored component (it is possibly empty)
#
# return value:
# Dem configuration data for specific error of the signal
#
#---------------------------------------------------------------------------------------------------
sub PrepareDemEvent
{
  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $signalDem_hp = $_[1];

  my $nameSignal_s          = $signalDem_hp->{'SignalName'};
  my $errType_s             = $signalDem_hp->{'ErrorType'};
  my $demName_s             = $signalDem_hp->{'DemEventName'};
  my $monitoredComp_s       = $signalDem_hp->{'MonitoredComp'};
  my $otherMonitoredComp_s  = $signalDem_hp->{'OtherMonitoredComp'};

  # Prepare for DemRbFDocMonitoringStrategyOther
  my %longErrType_h =
  (
    'OL' => 'Open load error',
    'OT' => 'Over temperature error',
    'UV' => 'Under voltage error',
    'SCB1' => 'Short circuit to battery error on output 1',
    'SCB2' => 'Short circuit to battery error on output 2',
    'SCG1' => 'Short circuit to ground error on output 1',
    'SCG2' => 'Short circuit to ground error on output 2',
    'SCOL' => 'Short circuit over load error'
  );

  # Prepare for DemRbFDocMonitoringStrategyComprehensiveComp
  my %cmprComp_h =
  (
    'OL' => 'Output_Open_Circuit',
    'OT' => 'Output_Functional',
    'UV' => 'Output_Functional',
    'SCB1' => 'Output_Shorted_High',
    'SCB2' => 'Output_Shorted_High',
    'SCG1' => 'Output_Shorted_Low',
    'SCG2' => 'Output_Shorted_Low',
    'SCOL' => 'Output_Functional'
  );

  # Prepare for containter DemRbFDoc
  my %demRbFDoc_h =
  (
    'DemRbFDoc__KEY'                               => {'content' => 'DemRbFDoc'},
    'DemRbFDocApplObdLaw'                          => {'content' => 'e13_CCR_P_1968_2'},
    'DemRbFDocApplObdLawSection'                   => {'content' => '(e)(15)'},
    'DemRbFDocFailedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">'.
        "Information \"".lc($longErrType_h{$errType_s})."\" is set by H-bridge device for signal ".$nameSignal_s.
        '</L-5></VERBATIM></COND-INFO>?>'},
    'DemRbFDocFailedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
    'DemRbFDocMonitoringDeactivation'              => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
    'DemRbFDocMonitoringFrequency'                 => {'content' => 'multiple'},
    'DemRbFDocMonitoringStrategyComprehensiveComp' => {'content' => $cmprComp_h{$errType_s} },
    'DemRbFDocPassedCriterion'                     => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">'.
        "Information \"".lc($longErrType_h{$errType_s})."\" is not set by H-bridge device for signal ".$nameSignal_s.
        '</L-5></VERBATIM></COND-INFO>?>'},
    'DemRbFDocPassedDebouncing'                    => {'content' => '<?COND-INFO <COND-INFO></COND-INFO>?>'},
    'DemRbFDocTestPrecondition'                    => {'content' => '<?COND-INFO <COND-INFO><VERBATIM><L-5 L="EN">'.
        "Information \"".lc($longErrType_h{$errType_s})." testable\" is set by H-bridge device for signal ".$nameSignal_s.
        '</L-5></VERBATIM></COND-INFO>?>'},
    'DemRbFDocMonitoredComponent'                  => {'content' => $monitoredComp_s},
    'DemRbFDocMonitoringStrategy'                  => {'content' =>
        '/RB/UBK/Project/EcucModuleConfigurationValuess/Dem/DemGeneral/DemRbGDoc/other_strategy'},
    'DemRbFDocMonitoringStrategyOther'             => {'content' =>
        'Detected by monitoring H-bridge for '.lc($longErrType_h{$errType_s})}
    );

  # Push Other monitored comp only if monitored comp is other_component
  my $tempMonitoredComp_s = $monitoredComp_s;
  $tempMonitoredComp_s =~ /.*\/([^\/]+$)/;

  if ( $1 eq 'other_component')
  {
    @demRbFDoc_h {keys %$_} = values %$_ for
    {
      'DemRbFDocMonitoredComponentOther' => $otherMonitoredComp_s
    };
  }

  my %result_h =
  (
    'DemEventParameter__KEY' => {'content' => $demName_s},
    'DemEventDescription'    => {'content' => $longErrType_h{$errType_s}.' of H-Bridge signal '.$nameSignal_s},
    'DemEventKind'           => {'content' => 'DEM_EVENT_KIND_BSW'},

    # Dem class
    'DemEventClass'          =>
    {
      'DemEventClass__KEY'     => {'content' => 'DemEventClass'},
      'DemEventSignificance'   => {'content' => 'DEM_EVENT_SIGNIFICANCE_FAULT'},
      'DemEventOBDReadinessGroup' => {'content' => 'DEM_OBD_RDY_CMPRCMPT'},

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
      'DemShiftView'         => {'content' => 'rba_IoDiagHbr'}
    },

    # Dem Rb Document - FXD relevant
    'DemRbDoc' =>
    {
      'DemRbDoc__KEY'            => {'content' => 'DemRbDoc'},
      'DemRbDocFailedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">'
          ."Information \"".lc($longErrType_h{$errType_s})."\" is set by H-bridge device for signal ".$nameSignal_s.
          '</L-1></P></ADD-INFO-5>'},
      'DemRbDocFailedDebouncing' => {'content' => '<ADD-INFO-5><P><L-1 L="EN"></L-1></P></ADD-INFO-5>'},
      'DemRbDocFaultReaction'    => {'content' => '<ADD-INFO-5><P><L-1 L="EN"></L-1></P></ADD-INFO-5>'},
      'DemRbDocPassedCriteria'   => {'content' => '<ADD-INFO-5><P><L-1 L="EN">'
          ."Information \"".lc($longErrType_h{$errType_s})."\" is not set by H-bridge device for signal ".$nameSignal_s.
          '</L-1></P></ADD-INFO-5>'},
      'DemRbDocPassedDebouncing' => {'content' => '<ADD-INFO-5><P><L-1 L="EN"></L-1></P></ADD-INFO-5>'},
      'DemRbDocTestPrecondition' => {'content' => '<ADD-INFO-5><P><L-1 L="EN">'
          ."Information \"".lc($longErrType_h{$errType_s})." testable\" is set by H-bridge device for signal ".
          $nameSignal_s.'</L-1></P></ADD-INFO-5>'},

      # Formalized description
      'DemRbFDoc' => \%demRbFDoc_h

     }
   );

  return %result_h;
}

#---------------------------------------------------------------------------------------------------
#
# Generate
#
# Generates all output files of this module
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
  my $dirSources_s     = $_[1][0];
  my $dirHeaders_s     = $_[1][1];
  my $dirReportfiles_s = $_[1][6];
  my $dirArxmlDesc_s = $_[1][16];
  my $dirScripts_s     = $_[2];

  # Include additional helper routines for this action
  require( $dirScripts_s . 'rba_IoDiagHbr_Ext.pm' );

  # Include ARXML helper routines for this action
  require($dirScripts_s . 'rba_IoDiagHbr_Arxml_Ext.pm');

  # Create initial log entry
  my $nameAction_s = 'rba_IoDiagHbr_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module and validate them
  my $ecuc_ph = conf_process::Pop('rba_IoDiagHbr');

  if ( defined($ecuc_ph) )
  {
    my %ecucGeneral_h = GetGeneral( $nameAction_s, $ecuc_ph );
    my %ecucDevices_h = GetDevices( $nameAction_s, $ecuc_ph );
    my %ecucSignals_h = GetSignals( $nameAction_s, $ecuc_ph, \%ecucDevices_h );

    # Create a hash, holding several counting informations
    my %cntrHash_h = (
      "ConfigSets", rba_IoDiagHbr_Ext::GetConfigSetCount( $nameAction_s, \%ecucSignals_h ),
      "HbrSignals", rba_IoDiagHbr_Ext::GetSignalCount( $nameAction_s,    \%ecucSignals_h )
    );

    if ($cntrHash_h{'HbrSignals'} > 0)
    {
      # Prepare the signals by allocating an index in the configuration data array (the same signal with the same
      # parameter settings gets the same index in the config table to reduce Flash consumption)
      $cntrHash_h{'ConfigDataArraySize'} =
        rba_IoDiagHbr_Ext::CalculateConfigDataArrayIndex( $nameAction_s, \%ecucSignals_h );

      # Invoke the actual generator methods
      GeneratePBcfgC( $nameAction_s, $dirScripts_s, $dirSources_s, \%ecucDevices_h, \%ecucSignals_h, \%cntrHash_h );
      GenerateCfgC( $nameAction_s, $dirScripts_s, $dirSources_s, \%ecucGeneral_h, \%ecucSignals_h, \%cntrHash_h,
        \%ecucDevices_h );
      GenerateCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucSignals_h, \%cntrHash_h );
      GeneratePBCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucSignals_h, \%cntrHash_h );
      GenerateARXML( $nameAction_s, $dirScripts_s, $dirArxmlDesc_s, \%ecucGeneral_h, \%ecucSignals_h );
    }
    else
    {
      # No Hbr signal configured -> deactivate module
      conf_process::Log("Found no Hbr signal configured for diagnosis -> deactivating module");

      GenerateEmptyFiles( $nameAction_s, $dirHeaders_s, $dirSources_s, $dirArxmlDesc_s );
    }

  } ## end if ( defined($ecuc_ph)...
  else
  {

    # No EcucValues present for this module -> deactivate module
    conf_process::Log("Found empty module configuration -> deactivating module");

    GenerateEmptyFiles( $nameAction_s, $dirHeaders_s, $dirSources_s, $dirArxmlDesc_s );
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
# 0: Name of the invoking action
# 1: Source directory of the template file for this generator
# 2: Destination directory for the generated file
# 3: Reference to (already prepared) general information
# 4: Reference to (already prepared) signal information
# 5: Reference to (already prepared) counter information
# 6: Reference to (already prepared) devices information
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GenerateCfgC
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucGeneral_ph   = $_[3];
  my $ecucSignals_ph   = $_[4];
  my $cntrHash_ph      = $_[5];
  my $ecucDevices_ph   = $_[6];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagHbr_Cfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagHbr', $dirSource_s . $nameTemplateFile_s );

  # Fill out the include section (tag: RBA_IODIAGHBR_CFG_INCLUDES), including device headers
  my $cfgIncludeSection_s = "";
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $deviceHeader_s  = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagHbr_DeviceHeader'};
    my $componentName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagHbr_DeviceCompName'};
    $cfgIncludeSection_s .= rba_IoDiagHbr_Ext::CreateInclude( $deviceHeader_s, $componentName_s );
  } ## end foreach my $nameDevice_s ( ...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_CFG_INCLUDES\/>\n/$cfgIncludeSection_s/;

  # Fill out the signal configuration section (tag: RBA_IODIAGHBR_CFG_LIST)
  my $cfgSignalsSection_s .= "CONST(rba_IoDiagHbr_SigCfg_tst, RBA_IODIAGHBR_CONST_UNSPECIFIED) " .
        "rba_IoDiagHbr_DiagSignalConfig_cast[RBA_IODIAGHBR_CONFIG_TABLE_ENTRIES] =" . "\n";
  $cfgSignalsSection_s .= "{" . "\n";
  my $cfgSignalsInnerSection_s .= "    { /* index 0 - entry used for call with signal w/o diagnosis configured */\n";
  $cfgSignalsInnerSection_s .= "        &rba_IoDiagHbr_DummyDeviceInterface_st," . "\n";
  $cfgSignalsInnerSection_s .= "        0," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        0x00" . "\n";
  $cfgSignalsInnerSection_s .= "    }," . "\n";

  # Fill out the diagnosis data for integrated diagnosis (tag: RBA_IODIAGHBR_DIAG_DATA)
  my $cfgDiagData_s = "rba_IoDiagHbr_SigDiagData_tst rba_IoDiagHbr_SigDiagData_ast " .
        "[RBA_IODIAGHBR_CONFIG_TABLE_ENTRIES];" . "\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_DIAG_DATA\/>\n/$cfgDiagData_s/;

  # Iterate over the signals and check if the assigned config array position (key 'ArrayIndex') of the signal matches
  # the actual array position -> fill out the array position with the signal specific data
  for ( my $idxArray_s = 1; $idxArray_s < $cntrHash_ph->{'ConfigDataArraySize'}; $idxArray_s++ )
  {
    my $isIndexFound_s = 0;
    foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
    {
      foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s} } ) ) )
      {
        my $ecucSignal_ph          = $ecucSignals_ph->{$nameDataSet_s}->{$nameSignal_s};
        my $ecucSignalArrayIndex_s = $ecucSignal_ph->{'ArrayIndex'};
        if ( ( $idxArray_s == $ecucSignalArrayIndex_s ) && ( $isIndexFound_s == 0 ) )
        {
          # signal for this entry found, set $isIndexFound_s to prevent finding the signal multiple times
          # in different config sets
          $isIndexFound_s = 1;
          $cfgSignalsInnerSection_s .=
          "    { /* index $idxArray_s - $nameSignal_s($ecucSignal_ph->{'rba_IoDiagHbr_SignalIdentifier'}) " .
          "- $nameDataSet_s */" . "\n";
          my $ecucSignalConnection_ph = $ecucSignal_ph->{'rba_IoDiagHbr_ConnectedTo'}[0];
          my $device_s                = $ecucSignalConnection_ph->{'DeviceType'};
          my $deviceDescriptor_s      = $ecucDevices_ph->{$device_s}->{'rba_IoDiagHbr_DeviceDescName'};
          $cfgSignalsInnerSection_s .= "        &" . "$deviceDescriptor_s, /* Device: $device_s */" . "\n";

          # create the signal macro for the device access
          my $signalMacro_s = "$ecucDevices_ph->{$device_s}->{'rba_IoDiagHbr_DeviceCompName'}";
          $signalMacro_s .= "Conf_";
          $signalMacro_s .= "$ecucDevices_ph->{$device_s}->{'rba_IoDiagHbr_DeviceCompName'}";
          $signalMacro_s .= "_SignalHbr_";
          $signalMacro_s .= "$nameSignal_s";

          $cfgSignalsInnerSection_s .= "        " . $signalMacro_s . ",\n";

          if ( defined( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventSCG1'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagHbr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventSCG1'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
          }

          if ( defined( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventSCB1'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagHbr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventSCB1'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
          }

          if ( defined( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventSCG2'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagHbr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventSCG2'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
          }

          if ( defined( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventSCB2'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagHbr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventSCB2'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
          }

          if ( defined( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventSCOL'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagHbr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventSCOL'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
          }

          if ( defined( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventOL'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagHbr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventOL'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
          }

          if ( defined( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventOT'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagHbr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventOT'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
          }

          if ( defined( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventUV'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagHbr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagHbr_DiagDemEventUV'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGHBR_CONF_NO_DEM_EVENT," . "\n";
          }

          $cfgSignalsInnerSection_s .= "        0x00" . "\n";
          $cfgSignalsInnerSection_s .= "    }," . "\n";

          last;
        } ## end if ( ( $idxArray_s == ...
      } ## end foreach my $nameSignal_s ( ...
    } ## end foreach my $nameDataSet_s (...
  } ## end for ( my $idxArray_s = ...

  $cfgSignalsInnerSection_s =~ s/,$//;
  $cfgSignalsSection_s .= $cfgSignalsInnerSection_s;
  $cfgSignalsSection_s .= "};" . "\n";

  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_CFG_LIST\/>\n/$cfgSignalsSection_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagHbr_Cfg.c';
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
# 1: Destination directory for the generated file
# 1: Reference to (already prepared) general information
# 1: Reference to (already prepared) signal information
# 1: Reference to (already prepared) counter information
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
  my $nameTemplateFile_s = 'rba_IoDiagHbr_Cfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagHbr', $dirSource_s . $nameTemplateFile_s );

  # Fill out the RBA_IODIAGHBR_SW_VERSIONS section
  my $swVersions_s = rba_IoDiagHbr_Ext::CreateDefine('RBA_IODIAGHBR_SW_MAJOR_VERSION', RBA_IODIAGHBR_SW_MAJOR_VERSION);
  $swVersions_s .= rba_IoDiagHbr_Ext::CreateDefine('RBA_IODIAGHBR_SW_MINOR_VERSION', RBA_IODIAGHBR_SW_MINOR_VERSION);
  $swVersions_s .= rba_IoDiagHbr_Ext::CreateDefine('RBA_IODIAGHBR_SW_PATCH_VERSION', RBA_IODIAGHBR_SW_PATCH_VERSION);
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_SW_VERSIONS\/>\n/$swVersions_s/;

  # Fill out the RBA_IODIAGHBR_CFG_VERSION_INFO_API setting
  my $ecucVersionInfoApi_s = ( $ecucGeneral_ph->{'rba_IoDiagHbr_VersionInfoApi'} != 0 ) ? 'STD_ON' : 'STD_OFF';
  $ecucVersionInfoApi_s = rba_IoDiagHbr_Ext::CreateDefine( 'RBA_IODIAGHBR_VERSION_INFO_API', $ecucVersionInfoApi_s );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_CFG_VERSION_INFO_API\/>\n/$ecucVersionInfoApi_s/;

  # Fill out the RBA_IODIAGHBR_CFG_DEV_ERROR_DETECT setting
  my $ecucDevErrorDetect_s = ( $ecucGeneral_ph->{'rba_IoDiagHbr_DevErrorDetect'} != 0 ) ? 'STD_ON' : 'STD_OFF';
  $ecucDevErrorDetect_s = rba_IoDiagHbr_Ext::CreateDefine( 'RBA_IODIAGHBR_DEV_ERROR_DETECT', $ecucDevErrorDetect_s );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_CFG_DEV_ERROR_DETECT\/>\n/$ecucDevErrorDetect_s/;

  # Fill out the #define section (tag: RBA_IODIAGHBR_CFG_DEFINES)
  my $defineSection_s = rba_IoDiagHbr_Ext::CreateDefine( 'RBA_IODIAGHBR_NUM_SIGNALS', $cntrHash_ph->{'HbrSignals'} );
  $defineSection_s .=
    rba_IoDiagHbr_Ext::CreateDefine( 'RBA_IODIAGHBR_CONFIG_TABLE_ENTRIES', $cntrHash_ph->{'ConfigDataArraySize'} );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_CFG_DEFINES\/>\n/$defineSection_s/;

  # Fill out the #define section (tag: RBA_IODIAGHBR_CFG_VARIABLES)
  my $variablesSection_s .= "extern CONST(rba_IoDiagHbr_SigCfg_tst, RBA_IODIAGHBR_CONST_UNSPECIFIED)\n".
  "rba_IoDiagHbr_DiagSignalConfig_cast[RBA_IODIAGHBR_CONFIG_TABLE_ENTRIES];"
    . "\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_CFG_VARIABLES\/>\n/$variablesSection_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagHbr_Cfg.h';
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
  my $dirHeader_s      = $_[1];
  my $dirSource_s      = $_[2];
  my $dirArxmlDesc_s   = $_[3];

  # Create empty file rba_IoDiagHbr_PBcfg.c
  my $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  my $nameGenFile_s     = 'rba_IoDiagHbr_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirSource_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagHbr_PBcfg.h
  $contentsGenFile_s = "#ifndef RBA_IODIAGHBR_PBCFG_H\n#define RBA_IODIAGHBR_PBCFG_H\n";
  $contentsGenFile_s .= "/* Empty file due to deactivated component */\n";
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s     = 'rba_IoDiagHbr_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirHeader_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagHbr_Cfg.c
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoDiagHbr_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirSource_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoDiagHbr_Cfg.h
  $contentsGenFile_s = "#ifndef RBA_IODIAGHBR_CFG_H\n#define RBA_IODIAGHBR_CFG_H\n";
  $contentsGenFile_s .= rba_IoDiagHbr_Ext::CreateDefine( 'RBA_IODIAGHBR_CFG_MODULE_ACTIVE', 'STD_OFF' );
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s = 'rba_IoDiagHbr_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirHeader_s . $nameGenFile_s, $contentsGenFile_s );

  # Empty arxml files
  my $arxmlEmptyContent_s = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    . "<AUTOSAR xmlns='http://autosar.org/schema/r4.0' "
    . "xmlns:xsi='http://www.w3.org/2001/XMLSchema-instance' "
    . "xsi:schemaLocation='http://autosar.org/schema/r4.0 autosar_4-0-3.xsd'>\n"
    . "</AUTOSAR>\n";

  # Create file rba_IoDiagHbr_Static_BSWMD.arxml
  $nameGenFile_s = 'rba_IoDiagHbr_Static_BSWMD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirArxmlDesc_s . $nameGenFile_s, $arxmlEmptyContent_s );

  # Create file rba_IoDiagHbr_Cfg_SWCD.arxml
  $nameGenFile_s = 'rba_IoDiagHbr_Cfg_SWCD.arxml';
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
# 4: Reference to (already prepared) signal information
# 5: Reference to (already prepared) counter information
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
  my $ecucSignals_ph   = $_[4];
  my $cntrHash_ph      = $_[5];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagHbr_PBcfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagHbr', $dirSource_s . $nameTemplateFile_s );

  # Fill out the devices include section (tag: RBA_IODIAGHBR_PBCFG_DEVICE_INCLUDES)
  my $deviceIncludeSection_s = "";
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $deviceHeader_s  = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagHbr_DeviceHeader'};
    my $componentName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagHbr_DeviceCompName'};
    $deviceIncludeSection_s .= rba_IoDiagHbr_Ext::CreateInclude( $deviceHeader_s, $componentName_s );
  } ## end foreach my $nameDevice_s ( ...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_PBCFG_DEVICE_INCLUDES\/>\n/$deviceIncludeSection_s/;

  # Fill out the datasets ID section (tag: RBA_IODIAGHBR_ID_PBCFG_DATASETS)
  my $datasetId_s = "";
  my $datasetIdValue_s = 0;
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $datasetId_s .= "CONST(rba_IoDiagHbr_ConfigType, RBA_IODIAGHBR_CONST_8) " . $nameDataSet_s .
    " = " . $datasetIdValue_s . ";\n";

    $datasetIdValue_s = $datasetIdValue_s + 1;
  } ## end foreach my $nameDataSet_s (...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  my $signalTablesSection_s = "";
  if ( $cntrHash_ph->{'HbrSignals'} > 0 )
  {
    # Fill out the postbuild selectable signal tables section
    my $signalTablesInnerSection_s = "";
    foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
    {
      my $signalDataSetName_s = rba_IoDiagHbr_Ext::GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );
      $signalTablesSection_s .=
        "static CONST(uint16, RBA_IODIAGHBR_CONST_16) signalTableHbr" . $signalDataSetName_s . "_cau16" .
        "[RBA_IODIAGHBR_NUM_SIGNALS] =" . "\n";
      $signalTablesSection_s .= "{" . "\n";
      for ( my $idxLoop_s = 0; $idxLoop_s < $cntrHash_ph->{'HbrSignals'}; $idxLoop_s++ )
      {
        my $isSignalFound_s = 0;

        # loop over the signals to find the matching for this array index
        foreach my $nameSignal_s ( ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s} } ) ) ) )
        {
          if ( $idxLoop_s == $ecucSignals_ph->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoDiagHbr_SignalIdentifier'} )
          {
            # matching signal found, write the index of the signal configuration data in the file
            $signalTablesInnerSection_s .= "    " . $ecucSignals_ph->{$nameDataSet_s}->{$nameSignal_s}->{'ArrayIndex'} .
            ",";
            if ( $ecucSignals_ph->{$nameDataSet_s}->{$nameSignal_s}->{'ArrayIndex'} eq '0' )
            {
              $signalTablesInnerSection_s .= " /* $nameSignal_s - no diagnosis requested */" . "\n";
            }
            else
            {
              $signalTablesInnerSection_s .= " /* $nameSignal_s */" . "\n";
            }
            $isSignalFound_s = 1;
            last;
          } ## end if ( $idxLoop_s == $ecucSignals_ph...
        } ## end foreach my $nameSignal_s ( ...
        if ( 0 == $isSignalFound_s )
        {
          # No signal (e.g. no diagnosis request for this signal)
          $signalTablesInnerSection_s .= "    0," . "\n";
        } ## end if ( 0 == $isSignalFound_s...
      } ## end for ( my $idxLoop_s = 0...
      $signalTablesInnerSection_s = reverse $signalTablesInnerSection_s;
      $signalTablesInnerSection_s =~ s/\*\/ ,/\*\/  /;
      $signalTablesInnerSection_s = reverse $signalTablesInnerSection_s;
      $signalTablesSection_s .= $signalTablesInnerSection_s;
      $signalTablesInnerSection_s = "";
      $signalTablesSection_s .= "};" . "\n";
    } ## end foreach my $nameDataSet_s (...
  }
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_PBCFG_SIGNALTABLES\/>\n/$signalTablesSection_s/;

  # Fill out the postbuild selectable configuration data sets section
  my $datasetsSection_s = "";
  $datasetsSection_s .= "CONST(rba_IoDiagHbr_PbConfig_tst, RBA_IODIAGHBR_CONST_UNSPECIFIED)\n"
  . "rba_IoDiagHbr_ConfigSet_cast [RBA_IODIAGHBR_CONFIGSETCOUNT] =\n";
  $datasetsSection_s .= "{" . "\n";
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    my $signalDataSetName_s = rba_IoDiagHbr_Ext::GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );
    $datasetsSection_s .= "    {" . "\n";
    if ( $cntrHash_ph->{'HbrSignals'} > 0 )
    {
      $datasetsSection_s .= "        signalTableHbr" . $signalDataSetName_s . "_cau16" . "\n";
    }
    else
    {
      $datasetsSection_s .= "        NULL_PTR" . "\n";
    }
    $datasetsSection_s .= "    }," . "\n";
  } ## end foreach my $nameDataSet_s (...
  $datasetsSection_s .= "};" . "\n";
  $datasetsSection_s =~ s/},\n}/}\n}/ ;
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_PBCFG_CONFIGSET_DATA\/>\n/$datasetsSection_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagHbr_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GeneratePBcfgC

#---------------------------------------------------------------------------------------------------
#
# GeneratePBCfgH
#
# Generates the pre-compile time header file containing post build data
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
sub GeneratePBCfgH
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucGeneral_ph   = $_[3];
  my $ecucSignals_ph   = $_[4];
  my $cntrHash_ph      = $_[5];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagHbr_PBcfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagHbr', $dirSource_s . $nameTemplateFile_s );

  # Fill out the #define section (tag: RBA_IODIAGHBR_PBCFG_DEFINES)
  my $defineSection_s = "";
  $defineSection_s = rba_IoDiagHbr_Ext::CreateDefine( 'RBA_IODIAGHBR_CONFIGSETCOUNT', $cntrHash_ph->{'ConfigSets'} );

  my @nameDataSets_a = sort ( keys( %{$ecucSignals_ph} ) );

  if ($#nameDataSets_a > 0)
  {
    foreach my $nameDataSet_s ( sort(keys( %{$ecucSignals_ph} ) ) )
    {
      my $configset_s = $nameDataSet_s;
      $configset_s =~ s/ConfigSet/Config/;
      $defineSection_s .= rba_IoDiagHbr_Ext::CreateDefine( $configset_s, $nameDataSet_s );
    }
  }
  else
  {
    $defineSection_s .= rba_IoDiagHbr_Ext::CreateDefine( 'rba_IoDiagHbr_Config', $nameDataSets_a[0] );
  }

  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_PBCFG_DEFINES\/>\n/$defineSection_s/;

  # Fill out the datasets ID section (tag: RBA_IODIAGHBR_ID_PBCFG_DATASETS)
  my $datasetId_s = "";
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $datasetId_s .= "extern CONST(rba_IoDiagHbr_ConfigType, RBA_IODIAGHBR_CONST_8) " . $nameDataSet_s .
    ";\n";
  } ## end foreach my $nameDataSet_s (...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  # Fill out the dataset array (tag: RBA_IODIAGHBR_PBCFG_DATASETS)
  my $datasetTable_s = "";
  $datasetTable_s = "extern CONST(rba_IoDiagHbr_PbConfig_tst, RBA_IODIAGHBR_CONST_UNSPECIFIED)\n"
  . "rba_IoDiagHbr_ConfigSet_cast [RBA_IODIAGHBR_CONFIGSETCOUNT];\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHBR_PBCFG_DATASETS\/>\n/$datasetTable_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagHbr_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GeneratePBCfgH

#----------------------------------------------------------------------------------------------------------------------
# GenerateARXML: Generation of BSWMD ARXML files and a SWCD ARXML file
#
# 1. rba_IoDiagHbr_Cfg_Static_BSWMD.arxml is be generated based on the template rba_IoDiagHbr_Cfg_Static_BSWMD.xt
#    just by renaming of the template file.
# 2. rba_IoDiagHbr_Cfg_BSWMD.arxml is generated by rba_ArxmlGen component.
# 3. rba_IoDiagHbr_Cfg_SWCD.arxml is generated based on configuration data set.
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
  my $nameComponent_s = 'rba_IoDiagHbr';
  my $componentLongName_s = 'I/O Diagnosis: H-Bridge Diagnosis';
  my $moduleId_s          = 254;

  # Extract the configured ARXML version
  my $ecucVersion_s = $ecucGeneral_ph->{ $nameComponent_s . '_GenArxmlVersion' };
  $ecucVersion_s =~ m/GEN_ARXML_VERSION_([0-9]+)/;
  my $arxmlVersion_s = $1;

  ##########################################################################################################
  #                               rba_IoDiagHbr_Cfg_BSWMD.arxml file by rba_ArxmlGen component
  ##########################################################################################################
  # Following information is needed in rba_IoDiagHbr_Cfg_BSWMD.arxml:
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

  ## CompuMethods
  # CompuMethod rba_IoDiagHbr_stDiagMode_tu8
  my @TextTableElementsDiagMode_a = ();
  push @TextTableElementsDiagMode_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGHBR_DIAGMODE_NORMAL' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 0 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGHBR_DIAGMODE_NORMAL' }
  };
  push @TextTableElementsDiagMode_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGHBR_DIAGMODE_TESTPULSE' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGHBR_DIAGMODE_TESTPULSE' }
  };

  push @CompuMethods_a,
  {
    'rba_ArxmlGen_CompuMethod__KEY'     => {'content' => 'rba_IoDiagHbr_stDiagMode_tu8_CompuMethod'},
    'rba_ArxmlGen_CompuMethodCategory'  => {'content' => 'TextTable'},
    'rba_ArxmlGen_CompuMethodLongName'  => {'content' => "CompuMethod for modes of getting diagnosis information"},
    'rba_ArxmlGen_CompuMethodTextEntry' => \@TextTableElementsDiagMode_a
  };

  # CompuMethod rba_IoDiagHbr_SwtOffDiagCtrl_tu8
  my @TextTableElementsSwtOffDiagCtrl_a = ();
  push @TextTableElementsSwtOffDiagCtrl_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_IDLE' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 0 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_IDLE' }
  };
  push @TextTableElementsSwtOffDiagCtrl_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_ACTIVE' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_ACTIVE' }
  };

  push @CompuMethods_a,
  {
    'rba_ArxmlGen_CompuMethod__KEY'     => {'content' => 'rba_IoDiagHbr_SwtOffDiagCtrl_tu8_CompuMethod'},
    'rba_ArxmlGen_CompuMethodCategory'  => {'content' => 'TextTable'},
    'rba_ArxmlGen_CompuMethodLongName'  => {'content' => "CompuMethod for switch-off mode diagnosis activation/deactivation"},
    'rba_ArxmlGen_CompuMethodTextEntry' => \@TextTableElementsSwtOffDiagCtrl_a
  };

  # CompuMethod rba_IoDiagHbr_SwtOffDiagSts_tu8
  my @TextTableElementsSwtOffDiagSts_a = ();
  push @TextTableElementsSwtOffDiagSts_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_NOTREQ' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 0 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_NOTREQ' }
  };
  push @TextTableElementsSwtOffDiagSts_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_REQD' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_REQD' }
  };
  push @TextTableElementsSwtOffDiagSts_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_RUNNG' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 2 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_RUNNG' }
  };
  push @TextTableElementsSwtOffDiagSts_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_ABORTED' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 3 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_ABORTED' }
  };
  push @TextTableElementsSwtOffDiagSts_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_FINSHD' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 4 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IODIAGHBR_SWTOFFDIAG_FINSHD' }
  };

  push @CompuMethods_a,
  {
    'rba_ArxmlGen_CompuMethod__KEY'     => {'content' => 'rba_IoDiagHbr_SwtOffDiagSts_tu8_CompuMethod'},
    'rba_ArxmlGen_CompuMethodCategory'  => {'content' => 'TextTable'},
    'rba_ArxmlGen_CompuMethodLongName'  => {'content' => "CompuMethod for state of switch-off mode diagnosis"},
    'rba_ArxmlGen_CompuMethodTextEntry' => \@TextTableElementsSwtOffDiagSts_a
  };

  ## ImplementationDataTypes
  # DataTypes rba_IoDiagHbr_stDiagMode_tu8
  push @ImplDatatypes_a,
  {
    'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoDiagHbr_stDiagMode_tu8'},
    'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
    'rba_ArxmlGen_ImplDataTypeLongName'          =>
      {'content' => "Represents the mode of getting diagnosis information"},
    'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
      {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
  };

  # DataTypes rba_IoDiagHbr_SwtOffDiagCtrl_tu8
  push @ImplDatatypes_a,
  {
    'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoDiagHbr_SwtOffDiagCtrl_tu8'},
    'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
    'rba_ArxmlGen_ImplDataTypeLongName'          =>
      {'content' => "Represents switch-off mode diagnosis activation/deactivation"},
    'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
      {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
  };

  # DataTypes rba_IoDiagHbr_SwtOffDiagSts_tu8
  push @ImplDatatypes_a,
  {
    'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoDiagHbr_SwtOffDiagSts_tu8'},
    'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
    'rba_ArxmlGen_ImplDataTypeLongName'          =>
      {'content' => "Represents the state of switch-off mode diagnosis"},
    'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
      {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
  };

  ## ApplicationDataTypes
  # ApplicationDataType rba_IoDiagHbr_stDiagMode_appl_tu8
  push @ApplDatatypes_a,
  {
    'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoDiagHbr_stDiagMode_appl_tu8'},
    'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
    'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
    'rba_ArxmlGen_ApplDataTypeLongName'          =>
      {'content' => "Represents the mode of getting diagnosis information"},
    'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' =>
      {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
      . "rba_IoDiagHbr_stDiagMode_tu8_CompuMethod"},
    'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
      {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
      . "rba_IoDiagHbr_stDiagMode_tu8"}
  };

  # ApplicationDataType rba_IoDiagHbr_SwtOffDiagCtrl_appl_tu8
  push @ApplDatatypes_a,
  {
    'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoDiagHbr_SwtOffDiagCtrl_appl_tu8'},
    'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
    'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
    'rba_ArxmlGen_ApplDataTypeLongName'          =>
      {'content' => "Represents switch-off mode diagnosis activation/deactivation"},
    'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' =>
      {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
      . "rba_IoDiagHbr_SwtOffDiagCtrl_tu8_CompuMethod"},
    'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
      {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
      . "rba_IoDiagHbr_SwtOffDiagCtrl_tu8"}
  };

  # ApplicationDataType rrba_IoDiagHbr_SwtOffDiagSts_appl_tu8
  push @ApplDatatypes_a,
  {
    'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoDiagHbr_SwtOffDiagSts_appl_tu8'},
    'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
    'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
    'rba_ArxmlGen_ApplDataTypeLongName'          =>
      {'content' => "Represents the state of switch-off mode diagnosis"},
    'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' =>
      {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
      . "rba_IoDiagHbr_SwtOffDiagSts_tu8_CompuMethod"},
    'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
      {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
      . "rba_IoDiagHbr_SwtOffDiagSts_tu8"}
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
         'rba_ArxmlGen_ExecEntityImplEntryRef' => {'content' => "/RB/RBA/rba_IoDiagHbr/BswModuleEntrys/" . $dataOperation_ph->{'EntryName'}}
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
          {'content' => RBA_IODIAGHBR_SW_MAJOR_VERSION . "." . RBA_IODIAGHBR_SW_MINOR_VERSION
          . "." . RBA_IODIAGHBR_SW_PATCH_VERSION},
        'rba_ArxmlGen_CompSwcBswMappingRef' =>  {'content' => '/RB/RBA/rba_IoDiagHbr/SwcBswMappings/rba_IoDiagHbr'},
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
  #                               rba_IoDiagHbr_Static_BSWMD.arxml file by template
  ##########################################################################################################
  # Following information is needed in rba_IoDiagHbr_Static_BSWMD.arxml:
  # - BswModuleEntrys
  # Reason: rba_ArxmlGen component does not support for BswModuleEntrys currently

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagHbr_Static_BSWMD.xt';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoDiagHbr', $dirSource_s . $nameTemplateFile_s);

  # No change of the contents of the xt file is intended here.

  # Write the contents of the template to the output file
  my $nameGenFile_s = 'rba_IoDiagHbr_Static_BSWMD.arxml';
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

  # Generate the header of the file
  my %arxmlContext_h;
  rba_IoDiagHbr_Arxml_Ext::ArxmlFileBegin( \%arxmlContext_h, $nameAction_s, $arxmlVersion_s );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContext_h );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackageBegin( \%arxmlContext_h, 'RB' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContext_h );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackageBegin( \%arxmlContext_h, 'RBA' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContext_h );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackageBegin( \%arxmlContext_h, $nameComponent_s );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContext_h );

  # Generate the SwcBswMapping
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
  rba_IoDiagHbr_Arxml_Ext::ArxmlSwcBswMapping(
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

  # Generate the client/server interfaces
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackageBegin( \%arxmlContext_h, 'PortInterfaces' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlBlockBegin( \%arxmlContext_h, 'ELEMENTS' );

  rba_IoDiagHbr_Arxml_Ext::ArxmlBlockBegin( \%arxmlContext_h, 'CLIENT-SERVER-INTERFACE' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlInlineElement( \%arxmlContext_h, 'SHORT-NAME', $nameInterface_s );
  rba_IoDiagHbr_Arxml_Ext::ArxmlInlineElement( \%arxmlContext_h, 'IS-SERVICE', 'true' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlBlockBegin( \%arxmlContext_h, 'OPERATIONS' );
  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {
    if ( $dataOperation_ph->{'Interface'} eq 'Service' )
    {
      rba_IoDiagHbr_Arxml_Ext::ArxmlClientServerOperation( \%arxmlContext_h, $nameInterface_s, $dataOperation_ph );
    }
  }
  rba_IoDiagHbr_Arxml_Ext::ArxmlBlockEnd( \%arxmlContext_h, 'OPERATIONS' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlBlockBegin( \%arxmlContext_h, 'POSSIBLE-ERRORS' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlBlockBegin( \%arxmlContext_h, 'APPLICATION-ERROR' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlInlineElement( \%arxmlContext_h, 'SHORT-NAME', 'E_NOT_OK' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlInlineElement( \%arxmlContext_h, 'ERROR-CODE', '1' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlBlockEnd( \%arxmlContext_h, 'APPLICATION-ERROR' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlBlockEnd( \%arxmlContext_h, 'POSSIBLE-ERRORS' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlBlockEnd( \%arxmlContext_h, 'CLIENT-SERVER-INTERFACE' );

  rba_IoDiagHbr_Arxml_Ext::ArxmlBlockEnd( \%arxmlContext_h, 'ELEMENTS' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackageEnd( \%arxmlContext_h, 'PortInterfaces' );

  # Generate the service component type (including internal behavior)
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

  # create module specific ports
  my %dataSignal_h;
  foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph } ) ) )
  {
    foreach my $nameSignal_s ( sort ( keys( %{ $ecucSignals_ph->{$nameDataSet_s} } ) ) )
    {
      my %signalAttribute_h = %{ $ecucSignals_ph->{$nameDataSet_s}->{$nameSignal_s} };

      if( (!defined( $dataSignal_h{ $nameSignal_s } ) ) &&
        ( $signalAttribute_h{'DiagnosisRequested'} != 0 ) )
      {
        $dataSignal_h{$signalAttribute_h{'rba_IoDiagHbr_SignalIdentifier'}} = "$nameSignal_s";
      }
    }
  }

  foreach my $signalId_s ( sort( keys( %dataSignal_h ) ) )
  {
    push @dataPPorts_a,
      {
      'ShortName' => $dataSignal_h{$signalId_s},
      'Interface' => $nameInterface_s
      };

    foreach my $dataOperation_ph ( @{$dataOperations_pa} )
    {
      my $isOperationEnabled_s = 0;
      if ( $dataOperation_ph->{'Interface'} eq 'Service' )
      {
        $isOperationEnabled_s = 1;
      }
      if ($isOperationEnabled_s)
      {
        my $nameOperationInvokedEvent_s = "OIE_" . $dataOperation_ph->{'EventPrefix'} . '_' . $dataSignal_h{$signalId_s};
        push @dataOperationInvokedEvents_a,
          {
          'ShortName'          => $nameOperationInvokedEvent_s,
          'OperationInterface' => $nameInterface_s,
          'OperationName'      => $dataOperation_ph->{'ShortName'},
          'InvokedOnPPort'     => $dataSignal_h{$signalId_s},
          'StartRunnable'      => $dataOperation_ph->{'ShortName'}
          };
      }
    }

    push @dataPortApiOptions_a,
    {
      'ShortName' => 'PDA_' . $dataSignal_h{$signalId_s},
      'PPort'     => $dataSignal_h{$signalId_s},
      'Type'      => 'uint16',
      'Typename'  => \@dataPortApiOptions_a,
      'Value'     => $signalId_s
    };
  }
  rba_IoDiagHbr_Arxml_Ext::ArxmlServiceComponentType(
    \%arxmlContext_h,
    {
      'ShortName'        => $nameComponent_s,
      'PPorts'           => \@dataPPorts_a,
      'RPorts'           => \@dataRPorts_a,
      'InternalBehavior' => {
         'ShortName'        => $nameSwcInternalBehavior_s,
         'DataTypeMappingSetRef' => '/RB/RBA/rba_IoDiagHbr/DataTypeMappingSets/DataTypeMappingSet',
         'Events'           => { 'OperationInvoked' => \@dataOperationInvokedEvents_a },
         'PortApiOptions'   => \@dataPortApiOptions_a,
         'Runnables'        => \@dataRunnables_a
      }
    }
  );

  # Generate the component implementation section
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackageBegin( \%arxmlContext_h, 'SwcImplementations' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlBlockBegin( \%arxmlContext_h, 'ELEMENTS' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlSwcImplementation(
    \%arxmlContext_h,
    {
      'ShortName'        => $nameComponent_s,
      'Component'        => $nameComponent_s,
      'InternalBehavior' => $nameSwcInternalBehavior_s,
      'VendorId'         => '6',
      'SwcBswMappingRef' => '/RB/RBA/' . $nameComponent_s . '/SwcBswMappings/' . $nameComponent_s
    }
  );
  rba_IoDiagHbr_Arxml_Ext::ArxmlBlockEnd( \%arxmlContext_h, 'ELEMENTS' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackageEnd( \%arxmlContext_h, 'SwcImplementations' );

  # Generate the footer of the file and write the file contents to the output file
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContext_h );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackageEnd( \%arxmlContext_h, $nameComponent_s );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContext_h );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackageEnd( \%arxmlContext_h, 'RBA' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContext_h );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackageEnd( \%arxmlContext_h, 'RB' );
  rba_IoDiagHbr_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContext_h );
  rba_IoDiagHbr_Arxml_Ext::ArxmlFileEnd( \%arxmlContext_h, $nameComponent_s . '_Cfg_SWCD.arxml', $dirDestination_s );

}

#----------------------------------------------------------------------------------------------------------------------
# GetRteOperationsLookup: Returns a list of rba_IoDiagHbr operations and their properties (as a reference to an array)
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
          'ShortName' => 'stDiagMode_cu8',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoDiagHbr_stDiagMode_appl_tu8',
          'Direction' => 'IN'
        },
        {
          'ShortName' => 'stDiagInfo_cpu32',
          'Type'      => 'uint32',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GETDIAGINFO',
      'EntryName'   => 'rba_IoDiagHbr_GetDiagInfo',
      'EntityName'  => 'GetDiagInfo',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagHbr_GetDiagInfo'
    },
    {
      'ShortName' => 'ReqTstPls',
      'Interface' => 'Service',
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'REQTSTPLS',
      'EntryName'   => 'rba_IoDiagHbr_ReqTstPls',
      'EntityName'  => 'ReqTstPls',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagHbr_ReqTstPls'
    },
    {
      'ShortName' => 'SwtOffModeDiagReqd',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'stSwtOffModeDiagReqd_cpu8',
          'Type'      => 'uint8',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'SWTOFFMODEDIAGREQD',
      'EntryName'   => 'rba_IoDiagHbr_SwtOffModeDiagReqd',
      'EntityName'  => 'SwtOffModeDiagReqd',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagHbr_SwtOffModeDiagReqd'
    },
    {
      'ShortName' => 'ReqSwtOffModeDiag',
      'Interface' => 'Service',
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'REQSWTOFFMODEDIAG',
      'EntryName'   => 'rba_IoDiagHbr_ReqSwtOffModeDiag',
      'EntityName'  => 'ReqSwtOffModeDiag',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagHbr_ReqSwtOffModeDiag'
    },
    {
      'ShortName' => 'ExeElecDiag',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'pHbrDiagInfo_cpu32',
          'Type'      => 'uint32',
          'Direction' => 'OUT'
        },
        {
          'ShortName' => 'stSwtOffDiag_cpu8',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoDiagHbr_SwtOffDiagSts_appl_tu8',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'EXEELECDIAG',
      'EntryName'   => 'rba_IoDiagHbr_ExeElecDiag',
      'EntityName'  => 'ExeElecDiag',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagHbr_ExeElecDiag'
    },
    {
      'ShortName' => 'SetSwtOffDiag',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'stSwtOffDiagCtrl_cu8',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoDiagHbr_SwtOffDiagCtrl_appl_tu8',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'SETSWTOFFDIAG',
      'EntryName'   => 'rba_IoDiagHbr_SetSwtOffDiag',
      'EntityName'  => 'SetSwtOffDiag',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagHbr_SetSwtOffDiag'
    },
    {
      'ShortName' => 'SetDiagDisbl',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'stDiagDisbl_cb',
          'Type'      => 'boolean',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'SETDIAGDISBL',
      'EntryName'   => 'rba_IoDiagHbr_SetDiagDisbl',
      'EntityName'  => 'SetDiagDisbl',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoDiagHbr_SetDiagDisbl'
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
  my %result_h;

  # Get the ECUC values
  if ( !defined($ecuc_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
  }

  # Get device information from ECUC values and store them in normalized form
  my $ecucDevice_pa = $ecuc_ph->{'rba_IoDiagHbr_Device'};
  if ( !defined($ecucDevice_pa) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No device information found in ECU configuration parameters!");
  }
  %result_h =
    rba_IoDiagHbr_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDevice_pa, 'rba_IoDiagHbr_Device',
    'rba_IoDiagHbr_Device__KEY' );
  my $nrDevices_s = keys(%result_h);
  if ( $nrDevices_s < 1 )
  {
    conf_process::Exit(
      "ERROR ($nameAction_s): At least one device must be defined in the ECU configuration parameters!");
  }
  foreach my $nameDevice_s ( sort( keys(%result_h) ) )
  {
    my $ecucDevice_ph = $result_h{$nameDevice_s};
    my %resultDevice_h;

    # Validate device short name
    if ( ( length($nameDevice_s) == 0 ) || !( $nameDevice_s =~ /^[A-Za-z][A-Za-z0-9_]*$/ ) )
    {
      conf_process::Exit(
        "ERROR ($nameAction_s): The device name \"$nameDevice_s\" contains invalid characters or is empty!");
    }

    # Validate and store device driver's component name
    my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoDiagHbr_DeviceCompName'};
    if ( !defined($ecucDeviceCompName_ph) )
    {
      conf_process::Exit("ERROR ($nameAction_s): No driver component name found for device \"$nameDevice_s\"!");
    }
    my $ecucDeviceCompName_s = $ecucDeviceCompName_ph->{'content'};
    if ( ( length($ecucDeviceCompName_s) == 0 ) || !( $ecucDeviceCompName_s =~ /^[A-Za-z][A-Za-z0-9_]*$/ ) )
    {
      conf_process::Exit( "ERROR ($nameAction_s): The drive component name for " .
      "device \"$nameDevice_s\" contains invalid characters or is empty!"  );
    } ## end if ( ( length($ecucDeviceCompName_s...
    $resultDevice_h{'rba_IoDiagHbr_DeviceCompName'} = $ecucDeviceCompName_s;

    # Validate and store device descriptor name
    my $ecucDeviceDescName_ph = $ecucDevice_ph->{'rba_IoDiagHbr_DeviceDescName'};
    if ( !defined($ecucDeviceDescName_ph) )
    {
      conf_process::Exit("ERROR ($nameAction_s): No descriptor name found for device \"$nameDevice_s\"!");
    }
    my $ecucDeviceDescName_s = $ecucDeviceDescName_ph->{'content'};
    if ( ( length($ecucDeviceDescName_s) == 0 ) || !( $ecucDeviceDescName_s =~ /^[A-Za-z][A-Za-z0-9_]*$/ ) )
    {
      conf_process::Exit("ERROR ($nameAction_s): The descriptor name for device \"$nameDevice_s\" contains " .
      "invalid characters or is empty!" );
    } ## end if ( ( length($ecucDeviceDescName_s...
    $resultDevice_h{'rba_IoDiagHbr_DeviceDescName'} = $ecucDeviceDescName_s;

    # Validate and store device header file name
    my $ecucDeviceHeader_ph = $ecucDevice_ph->{'rba_IoDiagHbr_DeviceHeader'};
    if ( !defined($ecucDeviceHeader_ph) )
    {
      conf_process::Exit("ERROR ($nameAction_s): No header file name found for device \"$nameDevice_s\"!");
    }
    my $ecucDeviceHeader_s = $ecucDeviceHeader_ph->{'content'};
    if ( ( length($ecucDeviceHeader_s) == 0 )
      || !( $ecucDeviceHeader_s =~ /^[A-Za-z][A-Za-z0-9_]*\.h$/ ) )
    {
      conf_process::Exit("ERROR ($nameAction_s): The header file name for device \"$nameDevice_s\" contains " .
      "invalid characters or is empty!"      );
    } ## end if ( ( length($ecucDeviceHeader_s...
    $resultDevice_h{'rba_IoDiagHbr_DeviceHeader'} = $ecucDeviceHeader_s;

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
  my %result_h;

  # Get the ECUC values
  if ( !defined($ecuc_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
  }

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoDiagHbr_General'};
  if ( !defined($ecucGeneral_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
  }

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoDiagHbr_VersionInfoApi'};
  if ( !defined($ecucVersionInfoApi_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
  }
  $result_h{'rba_IoDiagHbr_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'} );

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoDiagHbr_DevErrorDetect'};
  if ( !defined($ecucDevErrorDetect_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
  }
  $result_h{'rba_IoDiagHbr_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );

  # Validate and store the arxml version selection
  my $ecucArxmlVersion_ph = $ecucGeneral_ph->{'rba_IoDiagHbr_GenArxmlVersion'};
  my $ecucArxmlVersion_s  = $ecucArxmlVersion_ph->{'content'};
  if ( !defined($ecucArxmlVersion_s) )
  {
    $ecucArxmlVersion_s = 'GEN_ARXML_VERSION_403';
  }
  if ( $ecucArxmlVersion_s ne 'GEN_ARXML_VERSION_403' )
  {
    conf_process::Exit("ERROR ($nameAction_s): Invalid setting of the arxml version parameter!");
  }
  $result_h{'rba_IoDiagHbr_GenArxmlVersion'} = $ecucArxmlVersion_s;

  return %result_h;
} ## end sub GetGeneral

#---------------------------------------------------------------------------------------------------
#
# GetSignals
#
# Checks the validity of the forwarded signals and stores them in a more efficient structure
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
  my %result_h;

  # Get the ECUC values
  if ( !defined($ecuc_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
  }

  # Get the configuration data sets from ECUC values and store them in normalized form
  my $ecucDataSets_pa = $ecuc_ph->{'rba_IoDiagHbr_ConfigSet'};

  my %ecucDataSetsSignals_h =
    rba_IoDiagHbr_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoDiagHbr_ConfigSet',
    'rba_IoDiagHbr_ConfigSet__KEY' );
  my $numDataSets_s = keys(%ecucDataSetsSignals_h);
  if ( $numDataSets_s > 0 )
  {
    foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
    {

      # Validate data set short name
      if ( ( length($nameDataSet_s) == 0 ) || !( $nameDataSet_s =~ /^[A-Za-z_][A-Za-z0-9_]*$/ ) )
      {
        conf_process::Exit("ERROR ($nameAction_s): The data set name \"$nameDataSet_s\" contains invalid " .
        "characters or is empty!");
      }

      # Get the signals of this data set from ECUC values and store them in normalized form
      my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoDiagHbr_Signal'};
      my %ecucSignals_h  =
        rba_IoDiagHbr_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucSignals_pa, 'rba_IoDiagHbr_Signal',
        'rba_IoDiagHbr_Signal__KEY' );
      $ecucDataSetsSignals_h{$nameDataSet_s} = \%ecucSignals_h;
    } ## end foreach my $nameDataSet_s (...

    # Verify that all configuration data sets contain exactly the same set of valid signal names
    my %dataSetsPerSignal_h;
    foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
    {
      foreach my $nameSignal_s ( sort( keys( %{ $ecucDataSetsSignals_h{$nameDataSet_s} } ) ) )
      {

        # Validate signal short name
        if ( ( length($nameSignal_s) == 0 ) || ( $nameSignal_s =~ /[^A-Za-z0-9_]/ ) )
        {
          conf_process::Exit( "ERROR ($nameAction_s): The signal name \"$nameSignal_s\" in " .
          "data set \"$nameDataSet_s\" contains invalid characters or is empty!"  );
        } ## end if ( ( length($nameSignal_s...

        # Store the data set name which contains this signal
        $dataSetsPerSignal_h{$nameSignal_s} = () unless ( defined( $dataSetsPerSignal_h{$nameSignal_s} ) );
        push ( @{ $dataSetsPerSignal_h{$nameSignal_s} }, $nameDataSet_s );
      } ## end foreach my $nameSignal_s ( ...
    } ## end foreach my $nameDataSet_s (...
    foreach my $nameSignal_s ( sort( keys(%dataSetsPerSignal_h) ) )
    {
      if ( @{ $dataSetsPerSignal_h{$nameSignal_s} } != $numDataSets_s )
      {
        conf_process::Exit("ERROR ($nameAction_s): Signal \"$nameSignal_s\" is not defined in all data sets!");
      }
    } ## end foreach my $nameSignal_s ( ...

    # Validate signal-specific settings (also across data sets where necessary)
    foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
    {
      foreach my $nameSignal_s ( sort( keys( %{ $ecucDataSetsSignals_h{$nameDataSet_s} } ) ) )
      {
        my $ecucSignal_ph = $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s};
        my %ecucSignal_h;

        # Get and validate diagnosis container
        if ( defined( $ecucSignal_ph->{'rba_IoDiagHbr_Diag'}->{'rba_IoDiagHbr_Diag__KEY'} ) )
        {
          $ecucSignal_h{'DiagnosisRequested'} = "1";

          # Validate and store electric fault assignments
          my @diagFaultDemEventParameters_a = (
            'rba_IoDiagHbr_DiagDemEventSCB1', 'rba_IoDiagHbr_DiagDemEventSCG1',
            'rba_IoDiagHbr_DiagDemEventSCB2', 'rba_IoDiagHbr_DiagDemEventSCG2',
            'rba_IoDiagHbr_DiagDemEventSCOL', 'rba_IoDiagHbr_DiagDemEventOL',
            'rba_IoDiagHbr_DiagDemEventOT',   'rba_IoDiagHbr_DiagDemEventUV'
          );

          foreach my $diagFaultDemEventParameter_s (@diagFaultDemEventParameters_a)
          {
            my $diagFaultDemEvent_s;
            $diagFaultDemEvent_s = $ecucSignal_ph->{'rba_IoDiagHbr_Diag'}->{$diagFaultDemEventParameter_s}->{'content'};
            if ( defined($diagFaultDemEvent_s) )
            {
              $diagFaultDemEvent_s =~ /.*\/([^\/]+$)/;
              $ecucSignal_h{$diagFaultDemEventParameter_s} = $1;
            }
          } ## end foreach my $diagFaultDemEventParameter_s...
        } ## end if ( defined( $ecucSignal_ph...
        else
        {
          $ecucSignal_h{'DiagnosisRequested'} = "0";
        }

        # Validate and store connectors
        my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoDiagHbr_ConnectedTo'};
        if ( !defined($ecucSignalConnectedTo_pa) || ( @{$ecucSignalConnectedTo_pa} == 0 ) )
        {
          conf_process::Exit( "ERROR ($nameAction_s): No connection information found for " .
          "signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!" );
        } ## end if ( !defined($ecucSignalConnectedTo_pa...
        foreach my $ecucSignalConnectedTo_ph ( @{$ecucSignalConnectedTo_pa} )
        {

          # Check whether each connection matches the connection pattern
          my $ecucSignalConnectedTo_s = $ecucSignalConnectedTo_ph->{'content'};
          if ( $ecucSignalConnectedTo_s !~ m/(^[A-Z][A-Z,a-z,0-9]*?)_.*/ )
          {
            conf_process::Exit( "ERROR ($nameAction_s): The connection " .
            "specification \"$ecucSignalConnectedTo_s\" of signal \"$nameSignal_s\" in " .
            "data set \"$nameDataSet_s\" does not match the pattern for valid connection specifications!"  );
          } ## end if ( $ecucSignalConnectedTo_s...
          else
          {
            my %ecucSignalConnectedTo_h = ( 'DeviceType' => $1 );
            $ecucSignalConnectedTo_ph = \%ecucSignalConnectedTo_h;
          }
          ## end foreach my $ecucSignalConnectedTo_ph...

          # Check only if diagnostic support is requested
          if ( $ecucSignal_h{'DiagnosisRequested'} eq '1' )
          {
            foreach my $ecucSignalConnectedTo_ph ( @{$ecucSignalConnectedTo_pa} )
            {

              # Check each connection
              my $ecucSignalDeviceType_s = $ecucSignalConnectedTo_ph->{'DeviceType'};
              if ( !exists( $devices_ph->{$ecucSignalDeviceType_s} ) )
              {
                conf_process::Exit("ERROR ($nameAction_s): The device type \"$ecucSignalDeviceType_s\" configured " .
                "for signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" does not exist in this project!"  );
              } ## end if ( !exists( $devices_ph...
              if ( $ecucSignalDeviceType_s ne $ecucSignalConnectedTo_pa->[0]->{'DeviceType'} )
              {
                conf_process::Exit("ERROR ($nameAction_s): Not all connections configured for " .
                "signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" specify the same device!"  );
              } ## end if ( $ecucSignalDeviceType_s...
            } ## end foreach my $ecucSignalConnectedTo_ph...
          } ## end if ( $ecucSignal_h{'DiagnosisRequested'...
        } ## end foreach my $ecucSignalConnectedTo_ph...
        $ecucSignal_h{'rba_IoDiagHbr_ConnectedTo'} = $ecucSignalConnectedTo_pa;

        # Validate and store signal identifier setting
        my $ecucSignalIdentifier_ph = $ecucSignal_ph->{'rba_IoDiagHbr_SignalIdentifier'};
        if ( !defined($ecucSignalIdentifier_ph) )
        {
          conf_process::Exit("ERROR ($nameAction_s): No signal identifier setting found!");
        }
        my $ecucSignalIdentifier_s = $ecucSignalIdentifier_ph->{'content'};
        if ( $ecucSignalIdentifier_s !~ m/^\d+$/ )
        {
          conf_process::Exit("ERROR ($nameAction_s): The signal identifier " .
          "specification \"$ecucSignalIdentifier_s\" of signal \"$nameSignal_s\" in " .
          "data set \"$nameDataSet_s\" does not match the pattern for valid identifier specifications!"   );
        } ## end if ( $ecucSignalIdentifier_s...
        else
        {
          $ecucSignal_h{'rba_IoDiagHbr_SignalIdentifier'} = $ecucSignalIdentifier_s;
        }

        # Validation of this signal is finished
        # -> replace the original signal data structure with the simplified structure prepared above
        $result_h{$nameDataSet_s}->{$nameSignal_s} = \%ecucSignal_h;
      } ## end foreach my $nameSignal_s ( ...
    } ## end foreach my $nameDataSet_s (...
  } ## end if ( $numDataSets_s > ...

  return %result_h;

} ## end sub GetSignals

#-- End package
{
  1;
}
__END__

