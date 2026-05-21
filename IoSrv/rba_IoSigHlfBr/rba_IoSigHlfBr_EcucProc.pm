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
package rba_IoSigHlfBr_EcucProc;
use strict;
use warnings;
use conf_process;
use Data::Dumper;

#**********************************************************************************************************************
# Actions
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# Forward: Generates all output files of this module
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#----------------------------------------------------------------------------------------------------------------------
sub Forward
{
  # Create initial log entry

  my $nameAction_s = 'rba_IoSigHlfBr_Forward';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigHlfBr');

  # To generate initial runRapid Input file activate next three lines
  # my $dump_s = $_[1][7]; # path to _out folder
  # print $dump_s. "\n";
  # DumpLocalHash($dump_s.'test_dumper.txt',$ecuc_ph,">");

  my %parameter_h;
  if (defined $ecuc_ph)
  {
    $parameter_h{'General'} = GetGeneral( $nameAction_s, $ecuc_ph );
    $parameter_h{'Devices'} = GetDevices( $nameAction_s, $ecuc_ph );
    $parameter_h{'Signals'} = GetSignals( $nameAction_s, $ecuc_ph, \%parameter_h);
    # Forward data
    if(0 < keys(%{$parameter_h{'Signals'}{'SignalNames'}}))
    {
      ForwardToDevices( $nameAction_s,\%parameter_h);
      ForwardToIoDiagHlfBr( $nameAction_s, \%parameter_h );
    }
  }
  # Create final log entry
  conf_process::Log("");
} ## end sub Forward

#----------------------------------------------------------------------------------------------------------------------
# ForwardToDevices: Pushes configuration data to the registered device modules
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the registered devices hash [IN]
# $_[2]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToDevices
{
  my $nameAction_s   = $_[0];
  my $parameter_ph   = $_[1];

  my $ecucDevices_ph = $parameter_ph->{'Devices'};
  my $ecucSignals_ph = $parameter_ph->{'Signals'};

  my $deviceType_s;
  my $deviceCompName_s;

  # Check if configuration is available
  if ( defined $ecucDevices_ph && defined $ecucSignals_ph )
  {
    # Extract the hash containing the postbuild datasets
    my $dataSets_ph = $ecucSignals_ph->{'DataSetsSignals'};

    #Loop over all postbuild datasets
    foreach my $postBuilCfg_s ( sort( keys( %{$dataSets_ph} ) ) )
    {

      # Get the post build dataset's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $postBuilCfg_s );

      # Extract the hash containing the signals for this postbuild dataset
      my $signals_ph = $dataSets_ph->{$postBuilCfg_s};

      # Loop over all signals
      foreach my $signalName_s ( sort( keys( %{$signals_ph} ) ) )
      {
        # Extract the hash containing one signal
        my $signal_h = $signals_ph->{$signalName_s};

        # Loop over all connectors for this signal
        my $deviceType_s = $signal_h->{'rba_IoSigHlfBr_Connector'};
        $deviceType_s =~ s/([A-Za-z][A-Za-z0-9]*)([_A-Za-z0-9]*)/$1/;

        # Find the registered device that is associated to the given device type.
        my $device_h = $ecucDevices_ph->{$deviceType_s};

        # Check if a registered device exists
        if ( defined $device_h )
        {
          $deviceCompName_s = $device_h->{'rba_IoSigHlfBr_DeviceCompName'};
        }
        else
        {
          conf_process::Exit(
            "ERROR ($nameAction_s): Device type \"$deviceType_s\" has no registered devices associated to it!");
        }

        # Create hash for mandatory elements of the configuration data
        my %pushData_h = (
                    $deviceCompName_s.'__KEY'      => {'content' => $deviceCompName_s},
                    $deviceCompName_s.'_ConfigSet' => {
                      $deviceCompName_s.'_ConfigSet__KEY' => {'content' => $deviceCompName_s.
                                                                           '_ConfigSet'.
                                                                           $postBuildCfgID_s},
                      $deviceCompName_s.'_SignalHlfBr'    => {
                        $deviceCompName_s.'_SignalHlfBr__KEY'   => {'content' => $signalName_s},
                      },
                    },
        );
        my @PushConfList_a = GetPushConfigElements();
        foreach my $PushConfElement_s (@PushConfList_a)
        {
          if ( defined( $signal_h->{'rba_IoSigHlfBr_'.$PushConfElement_s} ) )
          {
            $pushData_h
              {$deviceCompName_s.'_ConfigSet'}
              {$deviceCompName_s.'_SignalHlfBr'}
              {$deviceCompName_s.'_'.$PushConfElement_s}={'content'=>$signal_h->{'rba_IoSigHlfBr_'.$PushConfElement_s}};
          }
        }
        # Add half bridge duty cycle data
        my @HalfBridge_a;
        foreach my $HalfBridge_s (sort ( keys %{$signal_h->{'rba_IoSigHlfBr_HalfBridge'}}))
        {
          my $InitDuty_s = $signal_h->{'rba_IoSigHlfBr_HalfBridge'}{$HalfBridge_s}{'rba_IoSigHlfBr_InitDutyCycle'};
          my %HalfBridge_h = ($deviceCompName_s."_HalfBridge__KEY"=>{'content'=>$HalfBridge_s},
                              $deviceCompName_s."_InitDutyCycle"=>{'content'=>$InitDuty_s});

          if(exists $signal_h->{'rba_IoSigHlfBr_HalfBridge'}{$HalfBridge_s}{'rba_IoSigHlfBr_InitDHDutyCycle'})
          {
            $HalfBridge_h{$deviceCompName_s."_InitDHDutyCycle"}{'content'} = $signal_h->{'rba_IoSigHlfBr_HalfBridge'}
                                                                                        {$HalfBridge_s}
                                                                                        {'rba_IoSigHlfBr_InitDHDutyCycle'};
          }
          $HalfBridge_h{$deviceCompName_s."_Connector"}{'content'} = $signal_h->{'rba_IoSigHlfBr_HalfBridge'}
                                                                                {$HalfBridge_s}
                                                                                {'rba_IoSigHlfBr_Connector'};

          push (@HalfBridge_a, \%HalfBridge_h)
        }
          $pushData_h
            {$deviceCompName_s.'_ConfigSet'}
            {$deviceCompName_s.'_SignalHlfBr'}
            {$deviceCompName_s.'_HalfBridge'}= \@HalfBridge_a;

        # Push the configuration data to the module of the registered device
        conf_process::Push( 'rba_IoSigHlfBr', [$deviceCompName_s],
                            \%pushData_h,
                            "/RB/RBA/" . $deviceCompName_s . "/EcucModuleDefs" );
      } ## end foreach my $signalName_s ( ...
    } ## end foreach my $postBuilCfg_s (...
  } ## end if ( defined $ecucDevices_ph...
} ## end sub ForwardToDevices

#----------------------------------------------------------------------------------------------------------------------
# ForwardToIoDiagHlfBr: Pushes configuration data to the registered IoDiagHlfBr module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToIoDiagHlfBr
{
  # Store supplied information
  my $nameAction_s   = $_[0];
  my $parameter_ph   = $_[1];
  my $ecucSignals_ph = $parameter_ph->{'Signals'};

  my $ecucDeviceCompName_s = 'rba_IoDiagHlfBr';
  my $signalsWithDiagnosis_s = 0;

  # Loop over all post-build data sets
  foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'} } ) ) )
  {

    # Extract the variant name from the data set name
    my $nameVariant_s = GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );

    my @ecucDeviceSignals_a = ();
    my $ecucSignalId_s      = 0;

    # Loop over all signals in the current post-build data set
    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'}{$nameDataSet_s} } ) ) )
    {
      my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}{$nameDataSet_s}{$nameSignal_s};
      my $ecucSignalConnectedTo_s = $ecucSignal_ph->{'rba_IoSigHlfBr_Connector'};

      my %ecucSignalPushData_h = (
        $ecucDeviceCompName_s . '_Signal__KEY'  => { 'content' => $nameSignal_s },
        $ecucDeviceCompName_s . '_ConnectedTo'  => { 'content' => $ecucSignalConnectedTo_s},
        $ecucDeviceCompName_s . '_SignalIdentifier' => { 'content' => $ecucSignalId_s },
      );
      $ecucSignalId_s++;

      if( $ecucSignal_ph->{'rba_IoSigHlfBr_Diagnosis'} eq "true" )
      {
        $signalsWithDiagnosis_s++;

        my %ecucSignalDiagData_h;
        $ecucSignalDiagData_h{$ecucDeviceCompName_s . '_Diag__KEY'}{'content'} = $ecucDeviceCompName_s . '_Diag';
        my @diagFaultDemPara_a = GetDevDemList();
        my @diagFaultDemHlfBrPara_a = GetHlfBrDemList();

        foreach my $diagFaultDemPara_s (@diagFaultDemPara_a)
        {
          my $diagFaultDemEvent_s;
          $diagFaultDemEvent_s = $ecucSignal_ph->{'rba_IoSigHlfBr_DiagnosisDemEvents'}
                                               ->{'rba_IoSigHlfBr_DiagDemEvent' . $diagFaultDemPara_s}
                                               ->{'content'};
          if ( defined($diagFaultDemEvent_s) )
          {
            $ecucSignalDiagData_h{$ecucDeviceCompName_s.'_DiagDemEvent'.$diagFaultDemPara_s}
                                 {'content'} = $diagFaultDemEvent_s;
          }
          my $dynDemEvent_s = $ecucSignal_ph->{'rba_IoSigHlfBr_DynCreates'}
                                            ->{'rba_IoSigHlfBr_DynCreate_'.$diagFaultDemPara_s}
                                            ->{'content'};
          if ( defined($dynDemEvent_s) )
          {
            $ecucSignalDiagData_h{$ecucDeviceCompName_s .'_DynCreate_RBA_IODIAGHLFBR_'. $diagFaultDemPara_s}
                                 {'content'} = $dynDemEvent_s;
          }
        }

        my @HalfBridge_a;
        foreach my $HalfBridge_s (sort ( keys %{$ecucSignal_ph->{'rba_IoSigHlfBr_HalfBridge'}}))
        {
          my %HalfBridge_h = ($ecucDeviceCompName_s."_DiagHalfBridge__KEY"=>$HalfBridge_s);
          $HalfBridge_h{$ecucDeviceCompName_s.'_ConnectedTo'}{'content'} = $ecucSignal_ph->{'rba_IoSigHlfBr_HalfBridge'}
                                                                                           {$HalfBridge_s}
                                                                                           {'rba_IoSigHlfBr_Connector'};
          foreach  my $diagFaultDemHlfBrPara_s (@diagFaultDemHlfBrPara_a)
          {
            if(defined $ecucSignal_ph->{'rba_IoSigHlfBr_HalfBridge'}
                                       {$HalfBridge_s}
                                       {'rba_IoSigHlfBr_DiagDemEvent'.$diagFaultDemHlfBrPara_s}
                                       {'content'})
            {
              $HalfBridge_h{$ecucDeviceCompName_s.'_DiagDemEvent'.$diagFaultDemHlfBrPara_s} =
                                              $ecucSignal_ph->{'rba_IoSigHlfBr_HalfBridge'}
                                                              {$HalfBridge_s}
                                                              {'rba_IoSigHlfBr_DiagDemEvent'.$diagFaultDemHlfBrPara_s};
            }
            if(defined $ecucSignal_ph->{'rba_IoSigHlfBr_HalfBridge'}
                                       {$HalfBridge_s}
                                       {'rba_IoSigHlfBr_DynCreate_'.$diagFaultDemHlfBrPara_s}
                                       {'content'})
            {
              $HalfBridge_h{$ecucDeviceCompName_s.'_DynCreate_RBA_IODIAGHLFBR_'.$diagFaultDemHlfBrPara_s} =
                                              $ecucSignal_ph->{'rba_IoSigHlfBr_HalfBridge'}
                                                              {$HalfBridge_s}
                                                              {'rba_IoSigHlfBr_DynCreate_'.$diagFaultDemHlfBrPara_s};
            }
          }
          push (@HalfBridge_a, \%HalfBridge_h)
        }

        $ecucSignalDiagData_h{$ecucDeviceCompName_s.'_DiagHalfBridge'} = \@HalfBridge_a;

        $ecucSignalPushData_h{$ecucDeviceCompName_s.'_Diag'} = \%ecucSignalDiagData_h;
      }
      push ( @ecucDeviceSignals_a, \%ecucSignalPushData_h );
    } ## end foreach my $nameSignal_s ( ...

    # Push all signal info collected in the current post-build data set to the current device
    # (even if no signals are there for this device; this makes sure that all addressed devices
    # get the same collection of data sets as the IoSigIf origin)
    my %ecucDevicePushData_h = (
            $ecucDeviceCompName_s . '__KEY'      => { 'content' => $ecucDeviceCompName_s },
            $ecucDeviceCompName_s . '_ConfigSet' =>
            {
              $ecucDeviceCompName_s . '_ConfigSet__KEY' =>
                                              { 'content' =>  $ecucDeviceCompName_s . '_ConfigSet' . $nameVariant_s },
              $ecucDeviceCompName_s . '_Signal' => \@ecucDeviceSignals_a
        }
    );
    # Push only, if diagnosis is requested for at least one signal
    if( $signalsWithDiagnosis_s > 0 )
    {
      conf_process::Push('rba_IoSigHlfBr',
                           [$ecucDeviceCompName_s],
                           [\%ecucDevicePushData_h],
                           "/RB/RBA/$ecucDeviceCompName_s/EcucModuleDefs");
    }
  } ## end foreach my $nameDataSet_s (...
} ## end sub ForwardToIoDiagHlfBr

#----------------------------------------------------------------------------------------------------------------------
# Generate: Generates all output files of this module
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
  my $nameAction_s = 'rba_IoSigHlfBr_Generate';
  my %parameter_h;

  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigHlfBr');
  if( (defined($ecuc_ph) ) && ( $ecuc_ph ne "") )
  {
    $parameter_h{'uniqueList'} = conf_process::GetPbDataSetUniqueList( $ecuc_ph->{rba_IoSigHlfBr_ConfigSet} );
    $parameter_h{'assigList'}  = ConvUniqueList2AssignmentList($parameter_h{'uniqueList'});

    $parameter_h{'General'} = GetGeneral( $nameAction_s, $ecuc_ph );
    $parameter_h{'Devices'} = GetDevices( $nameAction_s, $ecuc_ph );
    $parameter_h{'Signals'} = GetSignals( $nameAction_s, $ecuc_ph, \%parameter_h);

    my $numDevices_s = keys( %{ $parameter_h{'Devices'} } );
    my $numSignals_s = keys( %{ $parameter_h{'Signals'}{'SignalNames'} } );
    if( ( 0 < $numDevices_s ) && ( 0 < $numSignals_s ) )
    {
      # Invoke the actual generator methods
      GenerateCfgC(   $nameAction_s,
                      $dirScripts_s,
                      $dirSources_s,
                      \%parameter_h);
      GenerateCfgH(   $nameAction_s,
                      $dirScripts_s,
                      $dirHeaders_s,
                      \%parameter_h);
      GeneratePBcfgC( $nameAction_s,
                      $dirScripts_s,
                      $dirSources_s,
                      \%parameter_h);
      GeneratePBcfgH( $nameAction_s,
                      $dirScripts_s,
                      $dirHeaders_s,
                      \%parameter_h);
    }
    else
    {
      # No Signals nor devices present for this module -> deactivate module
      conf_process::Log("No Signal nor no device found module configuration -> deactivating module");
      GenerateEmptyFiles( $nameAction_s, $dirHeaders_s, $dirSources_s );
    }
  }
  else
  {
    # No EcucValues present for this module -> deactivate module
    conf_process::Log("Found empty module configuration -> deactivating module");
    GenerateEmptyFiles( $nameAction_s, $dirHeaders_s, $dirSources_s );
  }
  # Create final log entry
  conf_process::Log("");
} ## end sub Generate

#**********************************************************************************************************************
# Generator methods
#**********************************************************************************************************************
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
  my $nameAction_s      = $_[0];
  my $dirHDestination_s = $_[1];
  my $dirCDestination_s = $_[2];

  my $nameGenFile_s;
  my $contentsGenFile_s;

  # Create file rba_IoSigHlfBr_Cfg.h
  $contentsGenFile_s  = "/* Almost empty file due to deactivated component */\n";
  $contentsGenFile_s .= "#ifndef RBA_IOSIGHLFBR_CFG_H\n";
  $contentsGenFile_s .= "#define RBA_IOSIGHLFBR_CFG_H\n\n";
  $contentsGenFile_s .= CreateDefine( 'RBA_IOSIGHLFBR_CFG_MODULE_ACTIVE', 'STD_OFF' );
  $contentsGenFile_s .= "\n";
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s = 'rba_IoSigHlfBr_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirHDestination_s . $nameGenFile_s, $contentsGenFile_s );

  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  # Create empty file rba_IoSigHlfBr_Cfg.c
  $nameGenFile_s = 'rba_IoSigHlfBr_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirCDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoSigHlfBr_PBcfg.c
  $nameGenFile_s = 'rba_IoSigHlfBr_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirCDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoSigHlfBr_PBcfg.h
  $nameGenFile_s = 'rba_IoSigHlfBr_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirHDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateEmptyFiles

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) device information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{
  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $parameter_ph     = $_[3];

  my $ecucDevices_ph   = $parameter_ph->{'Devices'};

  # Load the template file


  my $nameTemplateFile_s = 'rba_IoSigHlfBr_Cfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigHlfBr', $dirSource_s . $nameTemplateFile_s);

  # Fill RBA_IOSIGHLFBR_CFG_DEVICE_INCLUDES section
  my $codeDeviceIncludes_s = '';
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}{'rba_IoSigHlfBr_DeviceHeader'};
    my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}{'rba_IoSigHlfBr_DeviceCompName'};
    $codeDeviceIncludes_s .= CreateInclude( $ecucDeviceHeader_s, $ecucDeviceCompName_s );
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHLFBR_CFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

  # Fill RBA_IOSIGHLFBR_CFG_DEVICE_LIST section
  my $codeDeviceList_s = '';
  my $numDevices_s     = keys( %{$ecucDevices_ph} );
  $codeDeviceList_s .=
    "const rba_IoSigHlfBr_DeviceInterface_tst * const rba_IoSigHlfBr_Cfg_DeviceInterfaces_acpcst[$numDevices_s] =\n";
  $codeDeviceList_s .= "{\n";
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $ecucDeviceDescName_s = $ecucDevices_ph->{$nameDevice_s}{'rba_IoSigHlfBr_DeviceDescName'};
    $codeDeviceList_s .= "    &$ecucDeviceDescName_s,\n";
  }
  $codeDeviceList_s =~ s/,$//;
  $codeDeviceList_s .= "};";
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHLFBR_CFG_DEVICE_LIST\/>/$codeDeviceList_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigHlfBr_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateCfgC

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
# $_[4]: Reference to (already prepared) signal information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{
  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $parameter_ph     = $_[3];

  my $ecucGeneral_ph   = $parameter_ph->{'General'};
  my $ecucSignals_ph   = $parameter_ph->{'Signals'};

  my $generalDefines_s = '';

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigHlfBr_Cfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigHlfBr', $dirSource_s . $nameTemplateFile_s);

  # Fill RBA_IOSIGHLFBR_GENERAL_CONFIG settings
  $generalDefines_s .= CreateDefine( "RBA_IOSIGHLFBR_CFG_MODULE_ACTIVE", 'STD_ON' );
  $generalDefines_s .= CreateDefine( "RBA_IOSIGHLFBR_CFG_DEV_ERROR_DETECT",
                 (($ecucGeneral_ph->{'rba_IoSigHlfBr_DevErrorDetect'} != 0 ) ? 'STD_ON' : 'STD_OFF'));
  $generalDefines_s .= CreateDefine( "RBA_IOSIGHLFBR_CFG_VERSION_INFO_API",
                       (($ecucGeneral_ph->{'rba_IoSigHlfBr_VersionInfoApi'} != 0 ) ? 'STD_ON' : 'STD_OFF'));

  # Insert the generated configuration into template
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHLFBR_GENERAL_CONFIG\/>\n/$generalDefines_s/;

  # Fill RBA_IOSIGHLFBR_CFG_MAX_NUM_SIGNALS section
  my $numberOfSignals_s      = keys( %{ $ecucSignals_ph->{'SignalNames'} } );
  my $codeMaxNumberSignals_s = CreateDefine( "RBA_IOSIGHLFBR_NUMMAX_SIGNALS", $numberOfSignals_s );
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHLFBR_CFG_MAX_NUM_SIGNALS\/>\n/$codeMaxNumberSignals_s/;

  # Fill RBA_IOSIGHLFBR_CFG_SIGNAL_NAMES section
  my $codeSignalNameDefines_s = '';
  my $numSignalNameDefines_s  = 0;
  foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'SignalNames'} } ) ) )
  {
    my $nameSignalCustSpec_s = $ecucSignals_ph->{'SignalNames'}{$nameSignal_s};
    $codeSignalNameDefines_s .= CreateDefine("rba_IoSigHlfBrConf_rba_IoSigHlfBr_Signal_$nameSignal_s",
                                             $numSignalNameDefines_s );
    $codeSignalNameDefines_s .=
      ( $nameSignalCustSpec_s eq $nameSignal_s ) ? "\n" : " // Customer-specific name: $nameSignalCustSpec_s\n";
    $numSignalNameDefines_s += 1;
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHLFBR_CFG_SIGNAL_NAMES\/>\n/$codeSignalNameDefines_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigHlfBr_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GenerateCfgH

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgC: Generates the post-build time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) signal information [IN]
# $_[4]: Reference to (already prepared) device information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgC
{
  # Store supplied information
  my $nameAction_s      = $_[0];
  my $dirSource_s       = $_[1];
  my $dirDestination_s  = $_[2];
  my $parameter_ph      = $_[3];

  my $ecucSignals_ph    = $parameter_ph->{'Signals'};
  my $ecucDevices_ph    = $parameter_ph->{'Devices'};
  my $assignmentList_ph = $parameter_ph->{'assigList'};

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigHlfBr_PBcfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigHlfBr', $dirSource_s . $nameTemplateFile_s);

  # Fill RBA_IOSIGHLFBR_CFG_SIGNAL_LISTS section
  my $codeSignalLists_s = '';

  foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'} } ) ) )
  {
    if ( $nameDataSet_s eq $assignmentList_ph->{$nameDataSet_s} )
    {
      $codeSignalLists_s .= "\n";
      $codeSignalLists_s .= "// Array of descriptors of all signals used in data set \"$nameDataSet_s\"\n";
      $codeSignalLists_s .= "static const rba_IoSigHlfBr_SignalConfig_tst " . $nameDataSet_s . "_SignalDescs_acst[";
      $codeSignalLists_s .= "RBA_IOSIGHLFBR_NUMMAX_SIGNALS] =\n";
      $codeSignalLists_s .= "{\n";
      foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'}{$nameDataSet_s} } ) ) )
      {
        my $Signal_ph       = $ecucSignals_ph->{'DataSetsSignals'}{$nameDataSet_s}{$nameSignal_s};
        my $ConnectedTo_s   = $Signal_ph->{'rba_IoSigHlfBr_Connector'};
        $ConnectedTo_s      =~ m/(^[A-Za-z][A-Za-z0-9]*?)_.*/;
        my $SigDeviceType_s = $1;
        $codeSignalLists_s .= "    {\n";
        $codeSignalLists_s .= "        // Signal \"$nameSignal_s\"\n";
        $codeSignalLists_s .= "        RBA_IOSIGHLFBR_CFG_DEVICE_TYPE_" . uc($SigDeviceType_s) . ",\n";

        # Generate signal id following the ext device nomenclature
        my $ShortNameDataSet_s = $nameDataSet_s;
        $ShortNameDataSet_s =~ s/rba_IoSigHlfBr_ConfigSet_//g;
        $SigDeviceType_s = $ecucDevices_ph->{$SigDeviceType_s}->{'rba_IoSigHlfBr_DeviceCompName'};
        $codeSignalLists_s .= "        ".$SigDeviceType_s."Conf_".$SigDeviceType_s."_SignalHlfBr_".$nameSignal_s."\n"
                           .  "    },\n";
      } ## end foreach my $nameSignal_s ( ...
      $codeSignalLists_s =~ s/,$//;    #Delete last semi-colon in list
      $codeSignalLists_s .= "};\n";
    }
  } ## end foreach my $nameDataSet_s (...
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHLFBR_PBCFG_SIGNAL_LISTS\/>/$codeSignalLists_s/;

  # Fill RBA_IOSIGHLFBR_PBCFG_DEVICE_INCLUDES section
  my $codeDeviceIncludes_s = '';
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}{'rba_IoSigHlfBr_DeviceHeader'};
    my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}{'rba_IoSigHlfBr_DeviceCompName'};
    $codeDeviceIncludes_s .= CreateInclude( $ecucDeviceHeader_s, $ecucDeviceCompName_s );
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHLFBR_PBCFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

  # Fill RBA_IOSIGHLFBR_CFG_DATA_SETS and RBA_IOSIGHLFBR_CFG_DATA_IDX sections
  my $codeDataSets_s  = "\n";
     $codeDataSets_s .= "const rba_IoSigHlfBr_PbConfig_tst rba_IoSigHlfBr_ConfigSets_cast[RBA_IOSIGHLFBR_NUM_DATASETS] =\n";
     $codeDataSets_s .= "{\n";
  my $codeDataIdx_s  = '';
  my $cntDataSet_s = 0;
  my %DataIdx_h;
  foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'} } ) ) )
  {
    if ( $nameDataSet_s eq $assignmentList_ph->{$nameDataSet_s} )
    {
      $codeDataSets_s .= "    {\n";
      $codeDataSets_s .= "        &" . $nameDataSet_s . "_SignalDescs_acst[0]\n";
      $codeDataSets_s .= "    },\n";
      $codeDataIdx_s  .= "const uint8 " .$nameDataSet_s." = $cntDataSet_s;\n";
      # store current Idx for possible later usage
      $DataIdx_h{$nameDataSet_s} = $cntDataSet_s;
      $cntDataSet_s ++;
    }
    else
    {
      # reuse of stored Idx in case of identical PB configs
      $codeDataIdx_s .= "const uint8 ".$nameDataSet_s." = ".$DataIdx_h{$assignmentList_ph->{$nameDataSet_s}} . ";\n";
    }
  }
  $codeDataSets_s =~ s/,$//;    #Delete last semi-colon in list
  $codeDataSets_s .= "};\n";
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHLFBR_PBCFG_DATA_SETS\/>/$codeDataSets_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHLFBR_PBCFG_DATA_IDX\/>/$codeDataIdx_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigHlfBr_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GeneratePBcfgC

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) signal configuration [IN]
# $_[4]: Reference to (already prepared) device information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgH
{
  # Store supplied information
  my $nameAction_s      = $_[0];
  my $dirSource_s       = $_[1];
  my $dirDestination_s  = $_[2];
  my $parameter_ph      = $_[3];
  my $ecucSignals_ph    = $parameter_ph->{'Signals'};
  my $ecucDevices_ph    = $parameter_ph->{'Devices'};
  my $ecucUniqueList_ph = $parameter_ph->{'uniqueList'};

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigHlfBr_PBcfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigHlfBr', $dirSource_s . $nameTemplateFile_s);

  # Generate DEVICE_TYPES
  my $codeDeviceTypeDefines_s = '';
  my $numDeviceTypeDefines_s  = 0;
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}{'rba_IoSigHlfBr_DeviceCompName'};
    $codeDeviceTypeDefines_s .= "#define RBA_IOSIGHLFBR_CFG_DEVICE_TYPE_"
      . uc($nameDevice_s)
      . " $numDeviceTypeDefines_s // Device driver name: $ecucDeviceCompName_s\n";
    $numDeviceTypeDefines_s += 1;
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHLFBR_PBCFG_DEVICE_TYPES\/>/$codeDeviceTypeDefines_s/;

  # Generate max. number of data sets
  my $codeNumberDataSets_s  = "#define RBA_IOSIGHLFBR_NUM_DATASETS ";
     $codeNumberDataSets_s .= keys %{ $ecucUniqueList_ph };
     $codeNumberDataSets_s .= "\n";
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHLFBR_PBCFG_NUMDATASETS\/>/$codeNumberDataSets_s/;

  # Generate declarations
  my $dataSetDeclares_s = "// Declaration of pointer to post-build data sets\n";
  my $dataRedefines_s = "";
  foreach my $nameDataSet_s ( sort( keys %{ $ecucSignals_ph->{'DataSetsSignals'} } ) )
  {
    $dataSetDeclares_s .= "extern const uint8 " . $nameDataSet_s . ";\n";
    my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );
    if (1 == keys %{ $ecucSignals_ph->{'DataSetsSignals'} } )
    {
      $dataRedefines_s = "#define rba_IoSigHlfBr_Config $nameDataSet_s\n";
    }
    else
    {
       $dataRedefines_s .= "#define rba_IoSigHlfBr_Config". $postBuildCfgID_s." $nameDataSet_s\n";
    }
  }
  $dataSetDeclares_s .= "\n".$dataRedefines_s;
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHLFBR_DECLARE\/>/$dataSetDeclares_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigHlfBr_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GeneratePBcfgH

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
  my $Error_s      = "";

  my $ecucGeneral_ph;

  my %result_h;

  # Get general information from ECUC values
  if ( !exists($ecuc_ph->{'rba_IoSigHlfBr_General'}))
  {
    conf_process::Exit("ERROR ($nameAction_s): \"rba_IoSigHlfBr_General\" not found!");
  }
  else
  {
    $ecucGeneral_ph = $ecuc_ph->{'rba_IoSigHlfBr_General'};
  }
  # Validate and store the development error detection switch
  if ( !exists($ecucGeneral_ph->{'rba_IoSigHlfBr_DevErrorDetect'}) )
  {
    $Error_s .= "ERROR ($nameAction_s): \"rba_IoSigHlfBr_DevErrorDetect\" not found!\n";
  }
  else
  {
    $result_h{'rba_IoSigHlfBr_DevErrorDetect'} =
      conf_process::GetBoolean(lc($ecucGeneral_ph->{'rba_IoSigHlfBr_DevErrorDetect'}{'content'}),
                               "ERROR ($nameAction_s): \"rba_IoSigHlfBr_DevErrorDetect\"!" );
  }

  # Validate and store the version info API switch
  if ( !exists($ecucGeneral_ph->{'rba_IoSigHlfBr_VersionInfoApi'}) )
  {
    $Error_s .= "ERROR ($nameAction_s): \"rba_IoSigHlfBr_VersionInfoApi\" not found!\n";
  }
  else
  {
    $result_h{'rba_IoSigHlfBr_VersionInfoApi'} =
      conf_process::GetBoolean(lc($ecucGeneral_ph->{'rba_IoSigHlfBr_VersionInfoApi'}{'content'}),
                               "ERROR ($nameAction_s): \"rba_IoSigHlfBr_VersionInfoApi\" !" );
  }

  # Validate and store the signal request handling switch
  if ( !exists($ecucGeneral_ph->{'rba_IoSigHlfBr_RequestHandling'}) )
  {
    $Error_s .= "ERROR ($nameAction_s): \"rba_IoSigHlfBr_RequestHandling\" not found!\n";
  }
  else
  {
    my $ecucRequestHandling_s = $ecucGeneral_ph->{'rba_IoSigHlfBr_RequestHandling'}{'content'};
    if ( ( $ecucRequestHandling_s ne 'Ignore' ) && ( $ecucRequestHandling_s ne 'Strict' ) )
    {
      $Error_s .="ERROR ($nameAction_s): Invalid \"rba_IoSigHlfBr_RequestHandling\" = \"".$ecucRequestHandling_s."\"\n";
    }
  else
  {
      $result_h{'rba_IoSigHlfBr_RequestHandling'} = $ecucRequestHandling_s;
  }
  }
  if ($Error_s ne "")
  {
    conf_process::Exit($Error_s);
  }
  # Return result
  return \%result_h;
} ## end sub GetGeneral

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
  my $Error_s      = "";
  my %result_h;

  # Get device information from ECUC values and store them in normalized form
  my $ecucDevice_pa = $ecuc_ph->{'rba_IoSigHlfBr_Device'};
  if ( !defined($ecucDevice_pa) )
  {
    conf_process::Exit("ERROR ($nameAction_s): \"rba_IoSigHlfBr_Device\" not found!");
  }
  %result_h = GetHashFromKeyedArray($nameAction_s, $ecucDevice_pa,
                                    'rba_IoSigHlfBr_Device',
                                    'rba_IoSigHlfBr_Device__KEY');
  my $numDevices_s = keys(%result_h);
  if ( $numDevices_s < 1 )
  {
    conf_process::Exit(
      "ERROR ($nameAction_s): At least one device must be defined in \"rba_IoSigHlfBr_Device\"!");
  }
  foreach my $nameDevice_s ( sort( keys(%result_h) ) )
  {
    my $ecucDevice_ph = $result_h{$nameDevice_s};
    my %resultDevice_h;

    # Validate device short name
    if ( ( length($nameDevice_s) == 0 ) || ( $nameDevice_s =~ /[^A-Za-z0-9_]/ ) )
    {
      $Error_s .= "ERROR ($nameAction_s): \"rba_IoSigHlfBr_Device__KEY\" = \"$nameDevice_s\"".
                  " contains invalid characters or is empty!\n\n";
    }

    # Validate and store device driver's component name
    my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoSigHlfBr_DeviceCompName'};
    if ( !defined($ecucDeviceCompName_ph) )
    {
      conf_process::Exit("ERROR ($nameAction_s): \"rba_IoSigHlfBr_DeviceCompName\"".
                         " not found for device \"$nameDevice_s\"!\n\n");
    }
    my $ecucDeviceCompName_s = $ecucDeviceCompName_ph->{'content'};
    if ( ( length($ecucDeviceCompName_s) == 0 ) || ( $ecucDeviceCompName_s =~ /[^A-Za-z0-9_]/ ) )
    {
      $Error_s .= "ERROR ($nameAction_s): \"rba_IoSigHlfBr_DeviceCompName\" = \"".
                  $ecucDeviceCompName_s."\"  for device \"".
                  $nameDevice_s."\" contains invalid characters or is empty!\n\n";
    }
    $resultDevice_h{'rba_IoSigHlfBr_DeviceCompName'} = $ecucDeviceCompName_s;

    # Validate and store device descriptor name
    my $ecucDeviceDescName_ph = $ecucDevice_ph->{'rba_IoSigHlfBr_DeviceDescName'};
    if ( !defined($ecucDeviceDescName_ph) )
    {
            conf_process::Exit("ERROR ($nameAction_s): \"rba_IoSigHlfBr_DeviceDescName\"".
                               " not found for device \"$nameDevice_s\"!\n\n");
    }
    my $ecucDeviceDescName_s = $ecucDeviceDescName_ph->{'content'};
    if ( ( length($ecucDeviceDescName_s) == 0 ) || ( $ecucDeviceDescName_s =~ /[^A-Za-z0-9_]/ ) )
    {
      $Error_s .= "ERROR ($nameAction_s): \"rba_IoSigHlfBr_DeviceDescName\" = \"".$ecucDeviceDescName_s."\"  for device \"".
                  $nameDevice_s."\" contains invalid characters or is empty!\n\n";
    }
    $resultDevice_h{'rba_IoSigHlfBr_DeviceDescName'} = $ecucDeviceDescName_s;

    # Validate and store device header file name
    my $ecucDeviceHeader_ph = $ecucDevice_ph->{'rba_IoSigHlfBr_DeviceHeader'};
    if ( !defined($ecucDeviceHeader_ph) )
    {
      conf_process::Exit("ERROR ($nameAction_s): \"rba_IoSigHlfBr_DeviceHeader\"".
                         " not found for device \"$nameDevice_s\"!\n\n");
    }
    my $ecucDeviceHeader_s = $ecucDeviceHeader_ph->{'content'};
    if ( ( length($ecucDeviceHeader_s) == 0 ) || ( $ecucDeviceHeader_s !~ /^[A-Za-z][A-Za-z0-9_]*\.h/ ) )
    {
      $Error_s .= "ERROR ($nameAction_s): \"rba_IoSigHlfBr_DeviceHeader\" = \"".$ecucDeviceHeader_s."\" for device \"".
                   $nameDevice_s."\" contains invalid characters or is empty!\n\n";
    }
    $resultDevice_h{'rba_IoSigHlfBr_DeviceHeader'} = $ecucDeviceHeader_s;
    if( $Error_s ne "")
    {
      conf_process::Exit($Error_s);
    }
    # Validation of this device is finished
    # -> replace the original device data structure with the simplified structure prepared above
    $result_h{$nameDevice_s} = \%resultDevice_h;
  } ## end foreach my $nameDevice_s ( ...

  # Return result
  return \%result_h;
} ## end sub GetDevices

#----------------------------------------------------------------------------------------------------------------------
# GetSignals: Checks the validity of the configured signals and stores them in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
# $_[3]: Reference to (already prepared) device information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetSignals
{
  # Store supplied information
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my $parameter_ph = $_[2];

  my $General_ph    = $parameter_ph->{'General'};
  my $Devices_ph    = $parameter_ph->{'Devices'};
  my $Error_s = "";

  # Get the configuration data sets from ECUC values and store them in normalized form
  my $ecucDataSets_pa = $ecuc_ph->{'rba_IoSigHlfBr_ConfigSet'};
  my %ecucDataSetsSignals_h =
    GetHashFromKeyedArray($nameAction_s,
                          $ecucDataSets_pa,
                          'rba_IoSigHlfBr_ConfigSet',
                          'rba_IoSigHlfBr_ConfigSet__KEY');
  my $numDataSets_s = keys(%ecucDataSetsSignals_h);
  foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
  {
    # Validate data set short name
    if ( ( length($nameDataSet_s) == 0 ) || ( $nameDataSet_s =~ /[^A-Za-z0-9_]/ ) )
    {
      conf_process::Exit(
        "ERROR ($nameAction_s): \"rba_IoSigHlfBr_ConfigSet__KEY\" = \"$nameDataSet_s\"".
        " contains invalid characters or is empty!");
    }
    # Get the signals of this data set from ECUC values and store them in normalized form
    my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoSigHlfBr_Signal'};
    my %ecucSignals_h  =
    GetHashFromKeyedArray( $nameAction_s, $ecucSignals_pa, 'rba_IoSigHlfBr_Signal', 'rba_IoSigHlfBr_Signal__KEY' );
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
        conf_process::Exit
        (
          "ERROR ($nameAction_s): The signal name \"".
          $nameSignal_s."\" in data set \"$nameDataSet_s\" contains invalid characters or is empty!"
        );
      }

      # Store the data set name which contains this signal
      $dataSetsPerSignal_h{$nameSignal_s} = () unless ( defined( $dataSetsPerSignal_h{$nameSignal_s} ) );
      push ( @{ $dataSetsPerSignal_h{$nameSignal_s} }, $nameDataSet_s );
    }
  } ## end foreach my $nameDataSet_s (...
  foreach my $nameSignal_s ( sort( keys(%dataSetsPerSignal_h) ) )
  {
    if ( @{ $dataSetsPerSignal_h{$nameSignal_s} } != $numDataSets_s )
    {
      conf_process::Exit( "ERROR ($nameAction_s): Signal \"$nameSignal_s\" is not defined in all data sets!"
          . " Signals without routing for one data set " );
    }
  }

  # Store the signal names in the corresponding global hash
  my %nameSignals_h;
  foreach my $nameSignal_s ( sort( keys(%dataSetsPerSignal_h) ) )
  {
    # The value of the hash element will be filled below with the effective signal name
    # (which is potentially customer-specific)
    $nameSignals_h{$nameSignal_s} = undef;
  }

  # Evaluation of the signal routing
  foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucDataSetsSignals_h{$nameDataSet_s} } ) ) )
    {
      my $Signal_ph = $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s};
      my %Signal_h;

      if (!(exists $Signal_ph->{'rba_IoSigHlfBr_HalfBridge'}))
      {
        $Error_s = "ERROR ($nameAction_s):".
               "\"rba_IoSigHlfBr_HalfBridge\" does not exist\n".
               "DataSet: $nameDataSet_s\n".
           "Signal : $nameSignal_s\n\n";
      }

      if ($Error_s ne "")
      {
        conf_process::Exit( $Error_s );
      }

      # Validate simple signal content
      ValidateSignal( $nameAction_s, $Signal_ph, $nameSignal_s, $nameDataSet_s );
      #Store simple signal content
      $Signal_h{'rba_IoSigHlfBr_InitPeriod'}  = $Signal_ph->{'rba_IoSigHlfBr_InitPeriod'}{'content'};
      $Signal_h{'rba_IoSigHlfBr_MaxPeriod'}   = $Signal_ph->{'rba_IoSigHlfBr_MaxPeriod'}{'content'};
      $Signal_h{'rba_IoSigHlfBr_MinPeriod'}   = $Signal_ph->{'rba_IoSigHlfBr_MinPeriod'}{'content'};
      $Signal_h{'rba_IoSigHlfBr_SynMode'}     = $Signal_ph->{'rba_IoSigHlfBr_SynMode'}{'content'};

      # Validate and store half bridge content
      my %HalfBridge_h;
      my %ConnectedDevType_h;
      my $SignalConnectedTo_s;
      foreach my $HalfBridge_ph ( sort ( @{$Signal_ph->{'rba_IoSigHlfBr_HalfBridge'} } ) )
      {
        if (defined ($HalfBridge_ph->{'rba_IoSigHlfBr_HalfBridge__KEY'}{'content'}))
        {
          my $nameHalfBridge_s = $HalfBridge_ph->{'rba_IoSigHlfBr_HalfBridge__KEY'}{'content'};
          # Validate and store connectors
          my $ConnectedTo_s = $HalfBridge_ph->{'rba_IoSigHlfBr_ConnectedTo'}{'content'};
          if ( !defined($ConnectedTo_s))
          {
            $Error_s .= "ERROR ($nameAction_s): Missed connection information \"".
                        "DataSet   : $nameDataSet_s\n".
                        "Signal    : $nameSignal_s\n".
                        "Halfbridge: $nameHalfBridge_s\n\n";
          }
          if ( $ConnectedTo_s !~ m/^([A-Z][A-Za-z0-9]*)_(\d{2})_(\d{2})$/ )
          {
            $Error_s .= "ERROR ($nameAction_s): \"rba_IoSigHlfBr_ConnectedTo\" = \"$ConnectedTo_s\" ".
                        "does not match the pattern for valid connection specifications!\n\n".
                        "DataSet   : $nameDataSet_s\n".
                        "Signal    : $nameSignal_s\n".
                        "Halfbridge: $nameHalfBridge_s\n\n";
          }
          else
          {
            if ( !exists( $Devices_ph->{$1} ) )
            {
              $Error_s .= "ERROR ($nameAction_s): The device type \"$1\" does not exist in this project!\n\n".
                          "DataSet   : $nameDataSet_s\n".
                          "Signal    : $nameSignal_s\n".
                          "Halfbridge: $nameHalfBridge_s\n\n";
            }
            else
            {
              $HalfBridge_h{$HalfBridge_ph->{'rba_IoSigHlfBr_HalfBridge__KEY'}{'content'}}
                                            {'rba_IoSigHlfBr_Connector'} = $ConnectedTo_s;

              # store the signal connection DevTyp_Dev e.g. Cj260_01
              $SignalConnectedTo_s = $ConnectedTo_s;
              $SignalConnectedTo_s =~ m/^([A-Z][A-Za-z0-9]*)_(\d{2})_(\d{2})$/;
              $SignalConnectedTo_s = "$1_$2";
              # store the DevTyp e.g. Cj260 for consistency check all half bridges contain same device type
              if( !defined ($ConnectedDevType_h{$1}))
              {
                $ConnectedDevType_h{$1} = $1;
              }
            }
          }
          if ($Error_s ne "")
          {
            conf_process::Exit( $Error_s );
          }
          if (defined ($HalfBridge_ph->{'rba_IoSigHlfBr_InitDutyCycle'}{'content'}))
          {
            $HalfBridge_h{$HalfBridge_ph->{'rba_IoSigHlfBr_HalfBridge__KEY'}{'content'}}
                                          {'rba_IoSigHlfBr_InitDutyCycle'} =
                          $HalfBridge_ph->{'rba_IoSigHlfBr_InitDutyCycle'}{'content'};
          }
          else
          {
            conf_process::Exit( "ERROR ($nameAction_s):".
                                "\"rba_IoSigHlfBr_InitDutyCycle\" does not exist\n".
                                "DataSet: $nameDataSet_s\n".
                                "Signal    : $nameSignal_s\n".
                                "Halfbridge: $nameHalfBridge_s\n\n" );
          }

          if (defined ($HalfBridge_ph->{'rba_IoSigHlfBr_InitDHDutyCycle'}{'content'}))
          {
                      $HalfBridge_h{$HalfBridge_ph->{'rba_IoSigHlfBr_HalfBridge__KEY'}{'content'}}
                                                    {'rba_IoSigHlfBr_InitDHDutyCycle'} =
                                    $HalfBridge_ph->{'rba_IoSigHlfBr_InitDHDutyCycle'}{'content'};
          }
          my @HlfBrDemPara_a = GetHlfBrDemList();
          foreach my $HlfBrDemPara_s (@HlfBrDemPara_a)
          {
            if (defined ($HalfBridge_ph->{'rba_IoSigHlfBr_DiagDemEvent'.$HlfBrDemPara_s}{'content'}))
            {
              $HalfBridge_h{$HalfBridge_ph->{'rba_IoSigHlfBr_HalfBridge__KEY'}{'content'}}
                                            {'rba_IoSigHlfBr_DiagDemEvent'.$HlfBrDemPara_s} =
                            $HalfBridge_ph->{'rba_IoSigHlfBr_DiagDemEvent'.$HlfBrDemPara_s};
            }
            if (defined ($HalfBridge_ph->{'rba_IoSigHlfBr_DynCreate_'.$HlfBrDemPara_s}{'content'}))
            {
              $HalfBridge_h{$HalfBridge_ph->{'rba_IoSigHlfBr_HalfBridge__KEY'}{'content'}}
                                            {'rba_IoSigHlfBr_DynCreate_'.$HlfBrDemPara_s} =
                            $HalfBridge_ph->{'rba_IoSigHlfBr_DynCreate_'.$HlfBrDemPara_s};
            }
          }
        }
        else
        {
          conf_process::Exit( "ERROR ($nameAction_s):".
                              "\"rba_IoSigHlfBr_HalfBridge__KEY\" does not exist\n".
                              "DataSet: $nameDataSet_s\n".
                              "Signal : $nameSignal_s\n\n" );
        }
      }# end of half bridge loop
      my $numofDevTypes_s = keys %ConnectedDevType_h;
      if( $numofDevTypes_s != 1)
      { # half bridges are connected to different device types
        conf_process::Exit( "ERROR ($nameAction_s):".
                            "\"rba_IoSigHlfBr_ConnectedTo\" contains different devices\n".
                            "DataSet: $nameDataSet_s\n".
                            "Signal : $nameSignal_s\n\n" );
      }
      # Store signal connector e.g. Cj260_02 NOT Cj260_02_XX
      $Signal_h{'rba_IoSigHlfBr_Connector'} = $SignalConnectedTo_s;
      $Signal_h{'rba_IoSigHlfBr_HalfBridge'}  = \%HalfBridge_h;

      # Get and validate diagnosis container
      $Signal_h{'rba_IoSigHlfBr_Diagnosis'} = $Signal_ph ->{'rba_IoSigHlfBr_Diagnosis'}
                                                               ->{'rba_IoSigHlfBr_Diagnosis__KEY'}
                                                               ->{'content'};
      if ( defined($Signal_h{'rba_IoSigHlfBr_Diagnosis'}) )
      {
        $Signal_h{'rba_IoSigHlfBr_Diagnosis'} = "true";

        # Validate and store electric fault assignments
        my $TestPulseDurActive = $Signal_ph->{'rba_IoSigHlfBr_Diagnosis'}
                                           ->{'rba_IoSigHlfBr_DiagTestPulseDurActive'}
                                           ->{'content'};
        my $TestPulseDurIdle = $Signal_ph->{'rba_IoSigHlfBr_Diagnosis'}
                                           ->{'rba_IoSigHlfBr_DiagTestPulseDurIdle'}
                                           ->{'content'};
        if ( defined ($TestPulseDurActive) && ($TestPulseDurActive ne "") )
        {
            $Signal_h{'rba_IoSigHlfBr_DiagTestPulseDurActive'} = $TestPulseDurActive;
        }
        if (defined ($TestPulseDurIdle) && ($TestPulseDurIdle ne "") )
        {
            $Signal_h{'rba_IoSigHlfBr_DiagTestPulseDurIdle'} = $TestPulseDurIdle;
        }
        my @DevDemList_a = GetDevDemList();
        foreach my $DevDemPara_s (@DevDemList_a)
        {
          my $diagFaultDemEvent_s = $Signal_ph->{'rba_IoSigHlfBr_Diagnosis'}
                                              ->{'rba_IoSigHlfBr_DiagDemEvent'.$DevDemPara_s};
          if( defined($diagFaultDemEvent_s) )
          {
            $Signal_h{'rba_IoSigHlfBr_DiagnosisDemEvents'}
                     {'rba_IoSigHlfBr_DiagDemEvent'.$DevDemPara_s} = $diagFaultDemEvent_s;
          }
          my $dynDemEvent_s = $Signal_ph->{'rba_IoSigHlfBr_Diagnosis'}
                                        ->{'rba_IoSigHlfBr_DynCreate_'.$DevDemPara_s};
          if( defined($dynDemEvent_s) )
          {
            $Signal_h{'rba_IoSigHlfBr_DynCreates'}{'rba_IoSigHlfBr_DynCreate_'.$DevDemPara_s} = $dynDemEvent_s;
          }
        }
      }
      else
      {
        $Signal_h{'rba_IoSigHlfBr_Diagnosis'} = "false";
      }

      # -> replace the original signal data structure with the simplified structure prepared above
      $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s} = \%Signal_h;
    } ## end foreach my $nameSignal_s ( ...
  } ## end foreach my $nameDataSet_s (...
  # Validate signal requests (moved into own method to keep this method readable)
    # Do the validation based on the configured validation mode
  if ( $General_ph->{'rba_IoSigHlfBr_RequestHandling'} eq 'Ignore' )
  {
    # Signal requests shall be ignored completely
    # -> do nothing
  }
  elsif ( $General_ph->{'rba_IoSigHlfBr_RequestHandling'} eq 'Strict' )
  {
    # Strict signal request handling enabled, this means:
    # - each requested signal must be configured in the data sets
    # - each signal configured in the data sets must be requested
    # - all signal properties specified in the request must be configured
    #   identically to this specification in all data set
    ValidateSignalRequests( $nameAction_s,
                            $ecuc_ph->{'rba_IoSigHlfBr_SignalRequest'},
                            \%ecucDataSetsSignals_h,
                            \%nameSignals_h
                          );
  }
  else
  {
    # Unexpected request validation mode
    conf_process::Exit(
      "ERROR ($nameAction_s): The signal request validation mode \"$General_ph->{'rba_IoSigHlfBr_RequestHandling'}\"".
      " is not supported!");
  }
  foreach my $nameSignal_s ( sort( keys(%nameSignals_h) ) )
  {
    if ( !defined( $nameSignals_h{$nameSignal_s} ) )
    {
      $nameSignals_h{$nameSignal_s} = $nameSignal_s;
    }
  }
  # Create and return result hash
  my %result_h =
  (
    'DataSetsSignals' => \%ecucDataSetsSignals_h,
    'SignalNames'     => \%nameSignals_h
  );
  return \%result_h;
} ## end sub GetSignals

#----------------------------------------------------------------------------------------------------------------------
# ValidateSignal: Validates signal content validation
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to an array of signal requests (in the format delivered by conf_process::Pop) [IN]
# $_[2]: Reference to a hash of data sets containing hashes of signals (but everything below
#        is expected to be in the format delivered by conf_process::Pop) [IN]
# $_[3]: Reference to a hash where the keys are the names of all configured signals [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ValidateSignal
{
  # Store supplied information
  my $nameAction_s  = $_[0];
  my $Signal_ph     = $_[1];
  my $nameSignal_s  = $_[2];
  my $nameDataSet_s = $_[3];

  my $Error_s = "";

  # Extract min max and init period values from signal
  my $InitPeriod_s = $Signal_ph->{'rba_IoSigHlfBr_InitPeriod'}{content};
  my $MaxPeriod_s  = $Signal_ph->{'rba_IoSigHlfBr_MaxPeriod'}{content};
  my $MinPeriod_s  = $Signal_ph->{'rba_IoSigHlfBr_MinPeriod'}{content};
  if ( defined($MinPeriod_s) )
  {
    if ( $InitPeriod_s < $MinPeriod_s )
    {
      $Error_s  .=
     "ERROR ($nameAction_s): Invalid setting of the period values of signal \"".
         $nameSignal_s.
         "\" in data set \"".
         $nameDataSet_s."\"!\n".
         "         (Init = $InitPeriod_s) smaller than (Minimum = $MinPeriod_s) \n";
    }
  }
  if ( defined($MaxPeriod_s) )
  {
    if ( $MaxPeriod_s < $InitPeriod_s )
    {
        $Error_s .=
        "ERROR ($nameAction_s): Invalid setting of the period values of signal \"".
        $nameSignal_s.
        "\" in data set \"".
        $nameDataSet_s."\"!\n".
        "     (Maximum = $MaxPeriod_s) smaller than (Init = $InitPeriod_s) \n";
    }
  }
  if ($Error_s ne "")
  {
    conf_process::Exit( $Error_s );
  }
} ## end sub ValidateSignal

#----------------------------------------------------------------------------------------------------------------------
# ValidateSignalRequests: Validates signal requests against signal configurations. No content validation
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Validation mode [IN]
# $_[2]: Reference to an array of signal requests (in the format delivered by conf_process::Pop) [IN]
# $_[3]: Reference to a hash of data sets containing hashes of signals (but everything below
#        is expected to be in the format delivered by conf_process::Pop) [IN]
# $_[4]: Reference to a hash where the keys are the names of all configured signals [IN]
#----------------------------------------------------------------------------------------------------------------------
sub ValidateSignalRequests
{

  # Store supplied information
  my $nameAction_s       = $_[0];
  my $SignalRequests_pa  = $_[1];
  my $DataSetsSignals_ph = $_[2];
  my $nameSignals_ph     = $_[3]; # Contains all routed signal names

  my $Error_s = "";


  if ( !defined($SignalRequests_pa) )
  {
    conf_process::Exit("ERROR ($nameAction_s): \"rba_IoSigHlfBr_RequestHandling\" = Strict\n".
                     "                               But no signal requests found in ECU configuration parameters!\n");
  }
  my %SignalRequests_h = GetHashFromKeyedArray( $nameAction_s, $SignalRequests_pa, 'rba_IoSigHlfBr_SignalRequest',
                                                'rba_IoSigHlfBr_SignalRequest__KEY' );
  foreach my $nameSignal_s ( sort( keys(%SignalRequests_h) ) )
  {
    # Verify that each requested signal is configured in the data sets
    if ( !exists( $nameSignals_ph->{$nameSignal_s} ) )
    {
      $Error_s .= "ERROR ($nameAction_s): Signal \"$nameSignal_s\"".
                  " has been requested but is not configured in the data sets!\n";
    }
  }
  foreach my $nameSignal_s ( sort( keys( %{$nameSignals_ph} ) ) )
  {
    # Verify that each configured signal is also requested
    if ( !exists( $SignalRequests_h{$nameSignal_s} ) )
    {
      $Error_s .=
        "ERROR ($nameAction_s): Signal \"".
        $nameSignal_s.
        "\" is configured in the data sets but there is no corresponding signal request!\n";
    }
  }
  if ($Error_s ne "")
  {
    conf_process::Exit($Error_s);
  }
  foreach my $nameSignal_s ( sort( keys(%SignalRequests_h) ) )
  {
    # Verify that all requested signal properties are identically configured in all data sets
    my $SignalReq_ph = $SignalRequests_h{$nameSignal_s};
    my @CompareList_a = GetBaseConfElements();

    foreach my $nameDataSet_s ( sort( keys( %{$DataSetsSignals_ph} ) ) )
    {
      # Compare mandatory content without extracting it out of its subhash structure {'content'}
      foreach my $Compare_s (@CompareList_a)
      {
        $Compare_s = "rba_IoSigHlfBr_".$Compare_s;
        my $SignalReqContent_s = "";
        my $SignalContent_s = "";
        if(defined $SignalReq_ph->{$Compare_s}{'content'})
        {
          $SignalReqContent_s = $SignalReq_ph->{$Compare_s}{'content'};
        }
        if(defined $DataSetsSignals_ph->{$nameDataSet_s}{$nameSignal_s}{$Compare_s})
        {
          $SignalContent_s = $DataSetsSignals_ph->{$nameDataSet_s}{$nameSignal_s}{$Compare_s};
        }
        if(($SignalContent_s eq "") && ($SignalReqContent_s ne ""))
        {
          $Error_s .=
            "ERROR ($nameAction_s): The $Compare_s information for signal \"".
            $nameSignal_s.
            "\"  has NOT been configured in data set \"$nameDataSet_s\" but was requested!\n";
        }
        elsif(($SignalContent_s ne "") && ($SignalReqContent_s eq ""))
        {
          $Error_s .=
            "ERROR ($nameAction_s): The $Compare_s information was for signal \"".
            $nameSignal_s.
            "\" has been configured in data set \"$nameDataSet_s\" but was NOT requested!\n";
        }
        elsif(($SignalContent_s ne "") && ($SignalReqContent_s ne ""))
        {
          if($SignalContent_s ne $SignalReqContent_s)
          {
            $Error_s .= "ERROR ($nameAction_s): $Compare_s = $SignalContent_s of signal \"".
                        $nameSignal_s."\" in \"$nameDataSet_s\"\n".
                       "                     Requested  $Compare_s = $SignalReqContent_s\n";
          }
        }
        else
        {
          # Initial period not requested and not configured in data set => Do nothing
        }
      }
      if ($Error_s ne "")
      {
        conf_process::Exit($Error_s);
      }
      # Validate half bridge config in name and InitDutyCycle
      foreach my $nameSignalReq_s ( sort( keys(%SignalRequests_h) ) )
      {
        my $HalfBridgesReq_pa = $SignalRequests_h{$nameSignalReq_s}{'rba_IoSigHlfBr_HalfBridge'};
        my %HalfBridgesReq_h = GetHashFromKeyedArray( $nameAction_s, $HalfBridgesReq_pa, 'rba_IoSigHlfBr_HalfBridge',
                                            'rba_IoSigHlfBr_HalfBridge__KEY' );
        foreach my $HalfBridgeReq_s ( sort ( keys (%HalfBridgesReq_h)))
        {
          # Check is requested half bridge is routed
          if(! defined($DataSetsSignals_ph->{$nameDataSet_s}
                                            {$nameSignalReq_s}
                                            {'rba_IoSigHlfBr_HalfBridge'}
                                            {$HalfBridgeReq_s}))
          {
            conf_process::Exit
            (
              "ERROR ($nameAction_s): Requested half bridge = $HalfBridgeReq_s of signal \"".
              $nameSignalReq_s."\" in \"$nameDataSet_s\ does not exist in the routing\n" );
          }
          # check mandatory half bridge content
          my $SignalDuty_s = $DataSetsSignals_ph->{$nameDataSet_s}
                                                  {$nameSignalReq_s}
                                                  {'rba_IoSigHlfBr_HalfBridge'}
                                                  {$HalfBridgeReq_s}
                                                  {'rba_IoSigHlfBr_InitDutyCycle'};
          my $ReqDuty_s    = $HalfBridgesReq_h{$HalfBridgeReq_s}
                                              {'rba_IoSigHlfBr_InitDutyCycle'}
                                              {'content'};
          if($SignalDuty_s ne $ReqDuty_s)
          {
            conf_process::Exit
            (
              "ERROR ($nameAction_s): Duty cycle = \"$SignalDuty_s\" of half bridge \" $HalfBridgeReq_s\" in signal \"".
              $nameSignalReq_s."\" in \"$nameDataSet_s\"\n"
                . "                       Requested duty cycle = \"$ReqDuty_s\"\n" );
          }
          else
          {
            # Initial period not requested and not configured in data set => Do nothing
          }
          # check half bridge content
          my $SignalDHState_s = $DataSetsSignals_ph->{$nameDataSet_s}
                                                     {$nameSignalReq_s}
                                                     {'rba_IoSigHlfBr_HalfBridge'}
                                                     {$HalfBridgeReq_s}
                                                     {'rba_IoSigHlfBr_InitDHDutyCycle'};
          my $ReqDHState_s    = $HalfBridgesReq_h{$HalfBridgeReq_s}
                                                 {'rba_IoSigHlfBr_InitDHDutyCycle'}
                                                 {'content'};
          if(    (defined($ReqDHState_s) )
              && ($SignalDHState_s ne $ReqDHState_s))
          {
            conf_process::Exit
            (
              "ERROR ($nameAction_s): DH State = \"$SignalDHState_s\" of half bridge \" $HalfBridgeReq_s\" in signal \"".
              $nameSignal_s."\" in \"$nameDataSet_s\"\n"
                . "                       Requested duty cycle = \"$ReqDHState_s\"\n" );
          }
          else
          {
            # Initial period not requested and not configured in data set => Do nothing
          }
        }
      }
    } ## end foreach my $nameDataSet_s (...
  }    #end foreach my $nameSignal_s (sort(keys(%SignalRequests_h)))
} ## end sub ValidateSignalRequests

#----------------------------------------------------------------------------------------------------------------------
# CreateInclude: Returns a string for header inclusion.
#
# Parameters:
# $_[0]: Name of the header [IN]
# $_[1]: Name of the component [IN]
#
# Returns: Include string
#----------------------------------------------------------------------------------------------------------------------
sub CreateInclude
{
  my $Header_s   = $_[0];
  my $CompName_s = $_[1];

  my $Include_s = '';
  $Include_s .= "#include \"$Header_s\"\n";
  $Include_s .= "#if (!defined("
    . uc($CompName_s)
    . "_AR_RELEASE_MAJOR_VERSION) || ("
    . uc($CompName_s)
    . "_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGHLFBR_AR_RELEASE_MAJOR_VERSION))\n";
  $Include_s .= "    #error \"AUTOSAR major version undefined or mismatched\"\n";
  $Include_s .= "#endif\n";
  $Include_s .= "#if (!defined("
    . uc($CompName_s)
    . "_AR_RELEASE_MINOR_VERSION) || ("
    . uc($CompName_s)
    . "_AR_RELEASE_MINOR_VERSION != RBA_IOSIGHLFBR_AR_RELEASE_MINOR_VERSION))\n";
  $Include_s .= "    #error \"AUTOSAR minor version undefined or mismatched\"\n";
  $Include_s .= "#endif\n";

  return $Include_s;
} ## end sub CreateInclude

#----------------------------------------------------------------------------------------------------------------------
# GetPostBuildConfigSetID: Extracts the individual ID from the postbuild configuration set's name.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: post build dataset name [IN]
#
# Example:
# Input:   "IoSigHlfBr_Config_4cyl"
# Returns: "4cyl"
#----------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
  my $nameAction_s           = $_[0];
  my $postBuildDataSetName_s = $_[1];
  my $retVal_s = "";
  if ( $postBuildDataSetName_s =~ /^rba_IoSigHlfBr_ConfigSet(_.+)$/ )
  {
    $retVal_s = $1;
  }
  elsif( $postBuildDataSetName_s =~ /^rba_IoSigHlfBr_ConfigSet$/ )
  {
    $retVal_s = "";
  }
  else
  {
    conf_process::Exit("ERROR ($nameAction_s): $postBuildDataSetName_s is not a valid PostBuild configuration name!");
  }
  return $retVal_s;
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
  foreach my $ecucArrayInstance_ph ( @{$ecucArray_pa} )
  {
    if ( !exists( $ecucArrayInstance_ph->{$nameKeyItem_s} ) )
    {
      conf_process::Exit("ERROR ($nameAction_s): Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not exist!");
    }
    my $ecucKeyItem_ph = $ecucArrayInstance_ph->{$nameKeyItem_s};
    if ( !exists( $ecucKeyItem_ph->{'content'} ) )
    {
      conf_process::Exit(
        "ERROR ($nameAction_s): Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not have content data!");
    }
    my $ecucKey_s = $ecucKeyItem_ph->{'content'};
    $result_h{$ecucKey_s} = $ecucArrayInstance_ph;
  } ## end foreach my $ecucArrayInstance_ph...
  return %result_h;
} ## end sub GetHashFromKeyedArray


#----------------------------------------------------------------------------------------------------------------------
# Subroutine to get the elements which need to be pushed to the devices
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
sub GetPushConfigElements
{
  my @PushConfList_a = GetBaseConfElements();
  # Add push Elements
  push (@PushConfList_a, 'DiagTestPulseDurActive', 'DiagTestPulseDurIdle' );
  return @PushConfList_a;
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to get the intersection of the elements which need to be pushed to the devices and the mandatory elements
# of the IoSigHlfBr
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
sub GetBaseConfElements
{
  my @BaseConfigList_a = ( 'SynMode',
                           'MinPeriod',
                           'MaxPeriod',
                           'InitPeriod'
                         );
  return @BaseConfigList_a;
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to get the DemEventList
# of the IoSigHlfBr
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
sub GetDevDemList
{
  my @DevDemList_a =
  (
    'OL',
    'OT',
    'SCOL',
    'UV'
  );
  return @DevDemList_a;
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to get the DemEventList
# of the IoSigHlfBr
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------
sub GetHlfBrDemList
{
  my @HlfBrDemList_a =
  (
    'SCB',
    'SCG'
  );
  return @HlfBrDemList_a;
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

  return sprintf( "#define %-35s %s\n", $name_s, $value_s );
}

#######################################################################################################################
#
#  Function  ConvUniqueList2AssignmentList
#  This function converts the merged matrix Unique Data Set List to a data set name dependent assignment list
#
#  lib::ConvUniqueList2AssignmentList($unique_ph);
#
# Parameters:
# $_[0]  $uniqueList_ph
#
# return value: assignment list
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
# DumpLocalHash
#
# This routine creates a dump of any hash (referenced by pointer $hashToDump)
# and writes it to the file with name $DumpFile.
#
# Parameters:
# $_[0]:  Dump-file
# $_[1]:  Hash to dump
#----------------------------------------------------------------------------------------------------------------------
sub DumpLocalHash
{
  # formal parameters
  my $DumpFile   = $_[0];          # file to generate
  my $hashToDump = $_[1];
  my $openMode =   $_[2];
  # local parameters
  my $dumper;
  my $dump;
  open (DUMP, $openMode . $DumpFile) or die("# Can't create dump file ".$DumpFile);
  $dumper = Data::Dumper->new([\%{$hashToDump}], ['$Var']);
  $dumper->Sortkeys(1);
  $dumper->Indent(3);
  $dump = $dumper->Dump;
  print DUMP $dump;
  close DUMP;
}
########################################################################################################################
#
# DumpLocalHash
#
# This routine creates a dump of any hash (referenced by pointer $hashToDump)
# and writes it to the file with name $DumpFile.
#
# \param   [0]  dump-file
#          [1]  hash to dump
#
########################################################################################################################
sub DumpPrint
{

  # formal parameters
  my $hashToDump = $_[0];

  # local parameters
  my $dumper;
  my $dump;

  $dumper = Data::Dumper->new([\%{$hashToDump}]);
  $dumper->Sortkeys(1);
  $dumper->Indent(3);
  $dump = $dumper->Dump;
  print $dump."\n";
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
  1;
}
