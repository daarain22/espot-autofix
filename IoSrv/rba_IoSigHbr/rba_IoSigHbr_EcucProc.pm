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
package rba_IoSigHbr_EcucProc;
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
  # Store supplied information
  my $dirSources_s = $_[1][0];
  my $dirHeaders_s = $_[1][1];
  my $dirScripts_s = $_[2];

  my $nameAction_s = 'rba_IoSigHbr_Forward';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph       = conf_process::Pop('rba_IoSigHbr');

  if( defined($ecuc_ph))
  {
    my %ecucGeneral_h = GetGeneral( $nameAction_s, $ecuc_ph );
    my %ecucDevices_h = GetDevices( $nameAction_s, $ecuc_ph );
    my %ecucSignals_h = GetSignals( $nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucDevices_h );

    # Forward data
    ForwardToDevices( $nameAction_s, \%ecucDevices_h, \%ecucSignals_h );
    ForwardToIoDiagHbr( $nameAction_s, \%ecucSignals_h );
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
  my $ecucDevices_ph = $_[1];
  my $ecucSignals_ph = $_[2];

  my $deviceType_s;
  my $deviceCompName_s;

  # Check if configuration is available
  if ( defined $ecucDevices_ph && defined $ecucSignals_ph )
  {

    # Extract the hash containing the postbuild datasets
    my $dataSets_h = $ecucSignals_ph->{'DataSetsSignals'};

    #Loop over all postbuild datasets
    foreach my $postBuilCfg_s ( sort( keys( %{$dataSets_h} ) ) )
    {

      # Get the post build dataset's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $postBuilCfg_s );

      # Extract the hash containing the signals for this postbuild dataset
      my $signals_ph = $dataSets_h->{$postBuilCfg_s};

      # Loop over all signals
      foreach my $signalName_s ( sort( keys( %{$signals_ph} ) ) )
      {

        # Extract the hash containing one signal
        my $signal_h = $signals_ph->{$signalName_s};

        # Loop over all connectors for this signal

        my $deviceType_s = $signal_h->{'rba_IoSigHbr_ConnectedTo'}->[0]->{'content'};
        $deviceType_s =~ s/([A-Za-z][A-Za-z0-9]*)([_A-Za-z0-9]*)/$1/;
        my $signalConnector_pa = $signal_h->{'rba_IoSigHbr_ConnectedTo'};
        $deviceCompName_s = GetDeviceComponentName( $nameAction_s, $ecucDevices_ph, $deviceType_s );
        my $signalDir_s       = $signal_h->{'rba_IoSigHbr_InitDirection'};
        my $signalDutyCycle_s = $signal_h->{'rba_IoSigHbr_InitDutyCycle'};
        my $signalPeriod_s    = $signal_h->{'rba_IoSigHbr_InitPeriod'};

        # Create hash for mandatory elements of the configuration data
        my %pushData_h = (
                    $deviceCompName_s.'__KEY'      => {'content' => $deviceCompName_s},
                    $deviceCompName_s.'_ConfigSet' => {
                        $deviceCompName_s.'_ConfigSet__KEY'   => {'content' => $deviceCompName_s.'_ConfigSet'.$postBuildCfgID_s},
                        $deviceCompName_s.'_SignalHbr'        => {
                        $deviceCompName_s.'_SignalHbr__KEY'   => {'content' => $signalName_s},
                          $deviceCompName_s.'_Connector'      => [@{$signalConnector_pa}],
                          $deviceCompName_s.'_InitDirection'  => {'content' => $signalDir_s},
                          $deviceCompName_s.'_InitDutyCycle'  => {'content' => $signalDutyCycle_s},
              $deviceCompName_s . '_InitPeriod' => { 'content' => $signalPeriod_s }
              },
            },
        );
        # MinPeriod (optional parameter)
        if ( defined( $signal_h->{'rba_IoSigHbr_MinPeriod'} ) )
        {
          $pushData_h{ $deviceCompName_s . '_ConfigSet' }{ $deviceCompName_s . '_SignalHbr' }
            { $deviceCompName_s . '_MinPeriod' } = { 'content' => $signal_h->{'rba_IoSigHbr_MinPeriod'} };
        }

        # MaxPeriod (optional parameter)
        if ( defined( $signal_h->{'rba_IoSigHbr_MaxPeriod'} ) )
        {
          $pushData_h{ $deviceCompName_s . '_ConfigSet' }{ $deviceCompName_s . '_SignalHbr' }
            { $deviceCompName_s . '_MaxPeriod' } = { 'content' => $signal_h->{'rba_IoSigHbr_MaxPeriod'} };
        }

        # Push the configuration data to the module of the registered device
        conf_process::Push( 'rba_IoSigHbr', [$deviceCompName_s], \%pushData_h,
          "/RB/RBA/" . $deviceCompName_s . "/EcucModuleDefs" );
      } ## end foreach my $signalName_s ( ...
    } ## end foreach my $postBuilCfg_s (...
  } ## end if ( defined $ecucDevices_ph...
} ## end sub ForwardToDevices

#----------------------------------------------------------------------------------------------------------------------
# ForwardToIoDiagHbr: Pushes configuration data to the registered IoDiagHbr module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub ForwardToIoDiagHbr
{
  # Store supplied information
  my $nameAction_s   = $_[0];
  my $ecucSignals_ph = $_[1];

  my $ecucDeviceCompName_s = 'rba_IoDiagHbr';
  my $signalsWithDiagnosis_s = 0;

  # Loop over all post-build data sets
  foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'} } ) ) )
  {

    # Extract the variant name from the data set name
    my $nameVariant_s = GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );

    my @ecucDeviceSignals_a = ();
    my $ecucSignalId_s      = 0;

    # Loop over all signals in the current post-build data set
    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} } ) ) )
    {
      my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};

      # Note: It is pre-checked already that all ConnectedTo settings of a signal point to the same device type,
      #       so taking the device type from the first ConnectedTo instance is sufficient for the decision below
      my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigHbr_ConnectedTo'}->[0];
      my $ecucSignalConnector_s    = $ecucSignalConnectedTo_pa->{'content'};

      my %ecucSignalPushData_h = (
                $ecucDeviceCompName_s . '_Signal__KEY'  => { 'content' => $nameSignal_s },
                $ecucDeviceCompName_s . '_ConnectedTo'  => { 'content' => $ecucSignalConnector_s},

        # Note: The previous assignment should be changed to ... => \$ecucSignalConnectors_a once all IoExt* and IoMcu*
        #       support parallel connections; everything else in here is ready for parallel connections
        $ecucDeviceCompName_s . '_SignalIdentifier' => { 'content' => $ecucSignalId_s },
      );
      $ecucSignalId_s++;

      if( $ecucSignal_ph->{'rba_IoSigHbr_Diagnosis'} eq "true" )
      {
        $signalsWithDiagnosis_s++;

        my %ecucSignalDiagData_h;
        $ecucSignalDiagData_h{$ecucDeviceCompName_s . '_Diag__KEY'}{'content'} = $ecucDeviceCompName_s . '_Diag';

        my @diagFaultDemEventParameters_a =
        (
            'SCB1',
            'SCB2',
            'SCG1',
            'SCG2',
            'SCOL',
            'OL',
            'OT',
            'UV'
        );

        foreach my $diagFaultDemEventParameter_s (@diagFaultDemEventParameters_a)
        {
          my $diagFaultDemEvent_s = $ecucSignal_ph->{'rba_IoSigHbr_DiagnosisDemEvents'}
                                                  ->{'rba_IoSigHbr_DiagDemEvent' . $diagFaultDemEventParameter_s}
                                                  ->{'content'};
          if ( defined($diagFaultDemEvent_s) )
          {
            $ecucSignalDiagData_h{$ecucDeviceCompName_s .'_DiagDemEvent'. $diagFaultDemEventParameter_s}
                                 {'content'} = $diagFaultDemEvent_s;
          }
          my $dynDemEvent_s = $ecucSignal_ph->{'rba_IoSigHbr_DynCreates'}
                                            ->{'rba_IoSigHbr_DynCreate_'.$diagFaultDemEventParameter_s}
                                            ->{'content'};
          if ( defined($dynDemEvent_s) )
          {
            $ecucSignalDiagData_h{$ecucDeviceCompName_s .'_DynCreate_RBA_IODIAGHBR_'. $diagFaultDemEventParameter_s}
                                 {'content'} = $dynDemEvent_s;
          }
        }
        $ecucSignalPushData_h{$ecucDeviceCompName_s . '_Diag'} = \%ecucSignalDiagData_h;
        if (defined ($ecucSignal_ph->{'rba_IoSigHbr_DiagMonitoredCompOther'}))
        {
          $ecucSignalPushData_h{$ecucDeviceCompName_s . '_Diag'}{'rba_IoDiagHbr_DiagMonitoredCompOther'} =
                                                                $ecucSignal_ph->{'rba_IoSigHbr_DiagMonitoredCompOther'};
        }
        if(defined ($ecucSignal_ph->{'rba_IoSigHbr_DiagMonitoredComp'}))
        {
          $ecucSignalPushData_h{$ecucDeviceCompName_s . '_Diag'}{'rba_IoDiagHbr_DiagMonitoredComp'} =
                                                                    $ecucSignal_ph->{'rba_IoSigHbr_DiagMonitoredComp'};
        }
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
      conf_process::Push('rba_IoSigHbr',
                           [$ecucDeviceCompName_s],
                           \%ecucDevicePushData_h,
                           "/RB/RBA/$ecucDeviceCompName_s/EcucModuleDefs");
    }

  } ## end foreach my $nameDataSet_s (...

} ## end sub ForwardToIoDiagHbr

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
  my $nameAction_s = 'rba_IoSigHbr_Generate';

  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph           = conf_process::Pop('rba_IoSigHbr');


  if( defined($ecuc_ph))
  {
    my $assignmentList_ph = GetPbDataSetAssignmentList($ecuc_ph->{rba_IoSigHbr_ConfigSet});

    my %ecucGeneral_h = GetGeneral( $nameAction_s, $ecuc_ph );
    my %ecucDevices_h = GetDevices( $nameAction_s, $ecuc_ph );
    my %ecucSignals_h = GetSignals( $nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucDevices_h);
#    my $hash_ph = $ecucSignals_h{'SignalNames'};
#        DumpLocalHash("hashdump.txt", $hash_ph, ">>");
#    my $keys_s = keys %{$hash_ph};
#    print "\n keys =  $keys_s";
    if ( keys %{$ecucSignals_h{'SignalNames'}} )
    {
      # Invoke the actual generator methods
      GenerateCfgC( $nameAction_s, $dirScripts_s, $dirSources_s, \%ecucDevices_h );
      GenerateCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucSignals_h );
      GeneratePBcfgC( $nameAction_s, $dirScripts_s, $dirSources_s, $assignmentList_ph, \%ecucSignals_h, \%ecucDevices_h );
      GeneratePBcfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucSignals_h, \%ecucDevices_h );
    }
      else
  {
    # No EcucValues present for this module -> deactivate module
    conf_process::Log("No  Signals found -> deactivating module");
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

  # Create file rba_IoSigHbr_Cfg.h
  $contentsGenFile_s  = "/* Almost empty file due to deactivated component */\n";
  $contentsGenFile_s .= "#ifndef RBA_IOSIGHBR_CFG_H\n";
  $contentsGenFile_s .= "#define RBA_IOSIGHBR_CFG_H\n\n";
  $contentsGenFile_s .= CreateDefine( 'RBA_IOSIGHBR_CFG_MODULE_ACTIVE', 'STD_OFF' );
  $contentsGenFile_s .= "\n";
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s = 'rba_IoSigHbr_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirHDestination_s . $nameGenFile_s, $contentsGenFile_s );

  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  # Create empty file rba_IoSigHbr_Cfg.c
  $nameGenFile_s = 'rba_IoSigHbr_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirCDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoSigHbr_PBcfg.c
  $nameGenFile_s = 'rba_IoSigHbr_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirCDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoSigHbr_PBcfg.h
  $nameGenFile_s = 'rba_IoSigHbr_PBcfg.h';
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
  my $ecucDevices_ph   = $_[3];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigHbr_Cfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = '';
  open( TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s )
    or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
  {
    local $/;
    $contentsGenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  # Fill RBA_IOSIGHBR_CFG_DEVICE_INCLUDES section
  my $codeDeviceIncludes_s = '';
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigHbr_DeviceHeader'};
    my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigHbr_DeviceCompName'};
    $codeDeviceIncludes_s .= CreateInclude( $ecucDeviceHeader_s, $ecucDeviceCompName_s );
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHBR_CFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

  # Fill RBA_IOSIGHBR_CFG_DEVICE_LIST section
  my $codeDeviceList_s = '';
  my $numDevices_s     = keys( %{$ecucDevices_ph} );
  $codeDeviceList_s .=
    "const rba_IoSigHbr_DeviceInterface_tst * const rba_IoSigHbr_Cfg_DeviceInterfaces_acpcst[$numDevices_s] =\n";
  $codeDeviceList_s .= "{\n";
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $ecucDeviceDescName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigHbr_DeviceDescName'};
    $codeDeviceList_s .= "    &$ecucDeviceDescName_s,\n";
  }
  $codeDeviceList_s =~ s/,$//;
  $codeDeviceList_s .= "};";
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHBR_CFG_DEVICE_LIST\/>/$codeDeviceList_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigHbr_Cfg.c';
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
  my $ecucGeneral_ph   = $_[3];
  my $ecucSignals_ph   = $_[4];

  my $generalDefines_s = '';

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigHbr_Cfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = '';
  open( TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s )
    or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
  {
    local $/;
    $contentsGenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  # Fill RBA_IOSIGHBR_GENERAL_CONFIG settings
  $generalDefines_s .= CreateDefine( "RBA_IOSIGHBR_CFG_MODULE_ACTIVE", 'STD_ON' );
  $generalDefines_s .= CreateDefine( "RBA_IOSIGHBR_CFG_DEV_ERROR_DETECT",
                 (($ecucGeneral_ph->{'rba_IoSigHbr_DevErrorDetect'} != 0 ) ? 'STD_ON' : 'STD_OFF'));
  $generalDefines_s .= CreateDefine( "RBA_IOSIGHBR_CFG_VERSION_INFO_API",
                       (($ecucGeneral_ph->{'rba_IoSigHbr_VersionInfoApi'} != 0 ) ? 'STD_ON' : 'STD_OFF'));

  # Insert the generated configuration into template
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHBR_GENERAL_CONFIG\/>\n/$generalDefines_s/;

  # Fill RBA_IOEXTHBR_CFG_MAX_NUM_SIGNALS section
  my $numberOfSignals_s      = keys( %{ $ecucSignals_ph->{'SignalNames'} } );
  my $codeMaxNumberSignals_s = "#define RBA_IOSIGHBR_NUMMAX_SIGNALS " . $numberOfSignals_s . "\n";
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHBR_CFG_MAX_NUM_SIGNALS\/>\n/$codeMaxNumberSignals_s/;

  # Fill RBA_IOSIGHBR_CFG_SIGNAL_NAMES section
  my $codeSignalNameDefines_s = '';
  my $numSignalNameDefines_s  = 0;
  foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'SignalNames'} } ) ) )
  {
    my $nameSignalCustSpec_s = $ecucSignals_ph->{'SignalNames'}->{$nameSignal_s};
    $codeSignalNameDefines_s .= "#define rba_IoSigHbrConf_rba_IoSigHbr_Signal_$nameSignal_s $numSignalNameDefines_s";
    $codeSignalNameDefines_s .=
      ( $nameSignalCustSpec_s eq $nameSignal_s ) ? "\n" : " // Customer-specific name: $nameSignalCustSpec_s\n";
    $numSignalNameDefines_s += 1;
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHBR_CFG_SIGNAL_NAMES\/>\n/$codeSignalNameDefines_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigHbr_Cfg.h';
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
  my $assignmentList_ph = $_[3];
  my $ecucSignals_ph    = $_[4];
  my $ecucDevices_ph    = $_[5];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigHbr_PBcfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = '';
  open( TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s )
    or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
  {
    local $/;
    $contentsGenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  # eval number of signals
  my $numberOfSignals_s = keys( %{ $ecucSignals_ph->{'SignalNames'} } );

  # Fill RBA_IOSIGHBR_CFG_SIGNAL_LISTS section
  my $codeSignalLists_s = '';

  foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'} } ) ) )
  {
    if ( $nameDataSet_s eq $assignmentList_ph->{$nameDataSet_s} )
    {
        $codeSignalLists_s .= "\n";
        $codeSignalLists_s .= "// Array of descriptors of all signals used in data set \"$nameDataSet_s\"\n";
        $codeSignalLists_s .= "static const rba_IoSigHbr_SignalConfig_tst " . $nameDataSet_s . "SignalDescs_acst[";
        $codeSignalLists_s .= $numberOfSignals_s . "] =\n";
        $codeSignalLists_s .= "{\n";
        foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} } ) ) )
        {
          my $ecucSignal_ph            = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
          my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigHbr_ConnectedTo'};
             # Only first connection is relevant (parallel connections are handled on lower layers)
             $ecucSignalConnectedTo_pa->[0]->{'content'} =~ m/([A-Za-z][A-Za-z0-9]*)([_A-Za-z0-9]*)/;
          my $ecucSignalDeviceType_s = $1;
          $codeSignalLists_s .= "    {\n";
          $codeSignalLists_s .= "        // Signal \"$nameSignal_s\"\n";
          $codeSignalLists_s .= "        RBA_IOSIGHBR_CFG_DEVICE_TYPE_" . uc($ecucSignalDeviceType_s) . ",\n";

          # Generate signal id following the ext device nomeclation
          my $ShortNameDataSet_s = $nameDataSet_s;
          $ShortNameDataSet_s =~ s/rba_IoSigHbr_ConfigSet_//g;
          $ecucSignalDeviceType_s = ucfirst lc $ecucSignalDeviceType_s;

          $codeSignalLists_s .= "        rba_IoExt"
            . $ecucSignalDeviceType_s
            . "Conf_rba_IoExt"
            . $ecucSignalDeviceType_s
            . "_SignalHbr_"
            . $nameSignal_s . ",\n";

          my $codeInvertDirection_s;
          if( defined( $ecucSignal_ph->{'rba_IoSigHbr_InvertDirection'} ) )
          {
            $codeInvertDirection_s = conf_process::GetBoolean($ecucSignal_ph->{'rba_IoSigHbr_InvertDirection'});
            if(0 == $codeInvertDirection_s)
            {
              $codeInvertDirection_s = "FALSE";
            }
            else
            {
              $codeInvertDirection_s = "TRUE";
            }
          }
          else
          { # default
            $codeInvertDirection_s = "FALSE";
          }
          my $codeInvertDutyCycle_s;
          if( defined( $ecucSignal_ph->{'rba_IoSigHbr_InvertDutyCycle'} ) )
          {
            $codeInvertDutyCycle_s = conf_process::GetBoolean($ecucSignal_ph->{'rba_IoSigHbr_InvertDutyCycle'});
            if(0 == $codeInvertDutyCycle_s)
            {
              $codeInvertDutyCycle_s = "FALSE";
            }
            else
            {
              $codeInvertDutyCycle_s = "TRUE";
            }
          }
          else
          {
            $codeInvertDutyCycle_s = "FALSE";
          }

          $codeSignalLists_s .= "        " . $codeInvertDirection_s .",\n";
          $codeSignalLists_s .= "        " . $codeInvertDutyCycle_s ."\n";

          $codeSignalLists_s .= "    },\n";
        } ## end foreach my $nameSignal_s ( ...
        $codeSignalLists_s =~ s/,$//;    #Delete last commata in list
        $codeSignalLists_s .= "};\n";
    }
  } ## end foreach my $nameDataSet_s (...
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHBR_CFG_SIGNAL_LISTS\/>/$codeSignalLists_s/;

  # Fill RBA_IOSIGHBR_PBCFG_DEVICE_INCLUDES section
  my $codeDeviceIncludes_s = '';
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigHbr_DeviceHeader'};
    my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigHbr_DeviceCompName'};
    $codeDeviceIncludes_s .= CreateInclude( $ecucDeviceHeader_s, $ecucDeviceCompName_s );
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHBR_PBCFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

  # Fill RBA_IOSIGHBR_CFG_DATA_SETS section
  my $codeDataSets_s = '';
  foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph->{'DataSetsSignals'} } ) ) )
  {
    my $assignedDataSet_s = $assignmentList_ph->{$nameDataSet_s};

    $codeDataSets_s .= "\n";
    $codeDataSets_s .= "const rba_IoSigHbr_ConfigType " . $nameDataSet_s . " =\n";
    $codeDataSets_s .= "{\n";
    $codeDataSets_s .= "    &" . $assignedDataSet_s . "SignalDescs_acst[0]\n";
    $codeDataSets_s .= "};\n";

  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHBR_CFG_DATA_SETS\/>/$codeDataSets_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigHbr_PBcfg.c';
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
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucSignals_ph   = $_[3];
  my $ecucDevices_ph   = $_[4];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigHbr_PBcfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = '';
  open( TEMPLATE, '<' . $dirSource_s . $nameTemplateFile_s )
    or conf_process::Exit("ERROR ($nameAction_s): Template file \"$nameTemplateFile_s\" not found.");
  {
    local $/;
    $contentsGenFile_s = <TEMPLATE>;
  }
  close(TEMPLATE);

  # Fill RBA_IOSIGHBR_PBCFG_DEVICE_TYPES section
  my $codeDeviceTypeDefines_s = '';
  my $numDeviceTypeDefines_s  = 0;
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigHbr_DeviceCompName'};
    $codeDeviceTypeDefines_s .= "#define RBA_IOSIGHBR_CFG_DEVICE_TYPE_"
      . uc($nameDevice_s)
      . " $numDeviceTypeDefines_s // Device driver name: $ecucDeviceCompName_s\n";
    $numDeviceTypeDefines_s += 1;
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHBR_PBCFG_DEVICE_TYPES\/>/$codeDeviceTypeDefines_s/;

  # Generate declarations
  my $dataSetDeclares_s = "// Declaration of pointer to post-build data sets\n";
  my $dataSetRedefine_s = "";

  if( 1 == keys %{ $ecucSignals_ph->{'DataSetsSignals'} } )
  {
    foreach my $nameDataSet_s ( sort( keys %{ $ecucSignals_ph->{'DataSetsSignals'} } ) )
    {
      $dataSetDeclares_s .= "extern const rba_IoSigHbr_ConfigType " . $nameDataSet_s . ";\n";
      $dataSetRedefine_s .= "#define rba_IoSigHbr_Config " . $nameDataSet_s . "\n";
    }
  }
  else
  {
    foreach my $nameDataSet_s ( sort( keys %{ $ecucSignals_ph->{'DataSetsSignals'} } ) )
    {
      $dataSetDeclares_s .= "extern const rba_IoSigHbr_ConfigType " . $nameDataSet_s . ";\n";
      my $postBuildCfgID_s = GetPostBuildConfigSetID($nameAction_s, $nameDataSet_s);
      $dataSetRedefine_s .= "#define rba_IoSigHbr_Config".$postBuildCfgID_s. " ". $nameDataSet_s ."\n";
    }
  }

  $dataSetDeclares_s .= "\n". $dataSetRedefine_s;
  $contentsGenFile_s =~ s/<\/RBA_IOSIGHBR_DECLARE\/>/$dataSetDeclares_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigHbr_PBcfg.h';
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
  my %result_h;

  # Get the ECUC values
  if ( !defined($ecuc_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
  }

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoSigHbr_General'};
  if ( !defined($ecucGeneral_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
  }

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoSigHbr_DevErrorDetect'};
  if ( !defined($ecucDevErrorDetect_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
  }
  $result_h{'rba_IoSigHbr_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'},
    "ERROR ($nameAction_s): Invalid setting of the development error detection parameter!" );

  # Validate and store the signal request handling switch
  my $ecucRequestHandling_ph = $ecucGeneral_ph->{'rba_IoSigHbr_RequestHandling'};
  if ( !defined($ecucRequestHandling_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No signal request handling setting found!");
  }
  my $ecucRequestHandling_s = $ecucRequestHandling_ph->{'content'};
  if ( ( $ecucRequestHandling_s ne 'Ignore' ) && ( $ecucRequestHandling_s ne 'Strict' ) )
  {
    conf_process::Exit("ERROR ($nameAction_s): Invalid setting of the signal request handling parameter!");
  }
  $result_h{'rba_IoSigHbr_RequestHandling'} = $ecucRequestHandling_s;

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoSigHbr_VersionInfoApi'};
  if ( !defined($ecucVersionInfoApi_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
  }
  $result_h{'rba_IoSigHbr_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'},
    "ERROR ($nameAction_s): Invalid setting of the version info API parameter!" );

  # Return result
  return %result_h;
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
  my %result_h;

  # Get the ECUC values
  if ( !defined($ecuc_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
  }

  # Get device information from ECUC values and store them in normalized form
  my $ecucDevice_pa = $ecuc_ph->{'rba_IoSigHbr_Device'};
  if ( !defined($ecucDevice_pa) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No device information found in ECU configuration parameters!");
  }
  %result_h = GetHashFromKeyedArray( $nameAction_s, $ecucDevice_pa, 'rba_IoSigHbr_Device', 'rba_IoSigHbr_Device__KEY' );
  my $numDevices_s = keys(%result_h);
  if ( $numDevices_s < 1 )
  {
    conf_process::Exit(
      "ERROR ($nameAction_s): At least one device must be defined in the ECU configuration parameters!");
  }
  foreach my $nameDevice_s ( sort( keys(%result_h) ) )
  {
    my $ecucDevice_ph = $result_h{$nameDevice_s};
    my %resultDevice_h;

    # Validate device short name
    if ( ( length($nameDevice_s) == 0 ) || ( $nameDevice_s =~ /[^A-Za-z0-9_]/ ) )
    {
      conf_process::Exit(
        "ERROR ($nameAction_s): The device name \"$nameDevice_s\" contains invalid characters or is empty!");
    }

    # Validate and store device driver's component name
    my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoSigHbr_DeviceCompName'};
    if ( !defined($ecucDeviceCompName_ph) )
    {
      conf_process::Exit("ERROR ($nameAction_s): No driver component name found for device \"$nameDevice_s\"!");
    }
    my $ecucDeviceCompName_s = $ecucDeviceCompName_ph->{'content'};
    if ( ( length($ecucDeviceCompName_s) == 0 ) || ( $ecucDeviceCompName_s =~ /[^A-Za-z0-9_]/ ) )
    {
      conf_process::Exit
    (
        "ERROR ($nameAction_s): The drive component name for device \"".
        $nameDevice_s."\" contains invalid characters or is empty!"
      );
    }
    $resultDevice_h{'rba_IoSigHbr_DeviceCompName'} = $ecucDeviceCompName_s;

    # Validate and store device descriptor name
    my $ecucDeviceDescName_ph = $ecucDevice_ph->{'rba_IoSigHbr_DeviceDescName'};
    if ( !defined($ecucDeviceDescName_ph) )
    {
      conf_process::Exit("ERROR ($nameAction_s): No descriptor name found for device \"$nameDevice_s\"!");
    }
    my $ecucDeviceDescName_s = $ecucDeviceDescName_ph->{'content'};
    if ( ( length($ecucDeviceDescName_s) == 0 ) || ( $ecucDeviceDescName_s =~ /[^A-Za-z0-9_]/ ) )
    {
      conf_process::Exit
      (
        "ERROR ($nameAction_s): The descriptor name for device \"".
        $nameDevice_s."\" contains invalid characters or is empty!"
      );
    }
    $resultDevice_h{'rba_IoSigHbr_DeviceDescName'} = $ecucDeviceDescName_s;

    # Validate and store device header file name
    my $ecucDeviceHeader_ph = $ecucDevice_ph->{'rba_IoSigHbr_DeviceHeader'};
    if ( !defined($ecucDeviceHeader_ph) )
    {
      conf_process::Exit("ERROR ($nameAction_s): No header file name found for device \"$nameDevice_s\"!");
    }
    my $ecucDeviceHeader_s = $ecucDeviceHeader_ph->{'content'};
    if ( ( length($ecucDeviceHeader_s) == 0 ) || ( $ecucDeviceHeader_s =~ /[^A-Za-z0-9_.]/ ) )
    {
      conf_process::Exit
      (
        "ERROR ($nameAction_s): The header file name for device \"".
        $nameDevice_s."\" contains invalid characters or is empty!"
      );
    }
    $resultDevice_h{'rba_IoSigHbr_DeviceHeader'} = $ecucDeviceHeader_s;

    # Validation of this device is finished
    # -> replace the original device data structure with the simplified structure prepared above
    $result_h{$nameDevice_s} = \%resultDevice_h;
  } ## end foreach my $nameDevice_s ( ...

  # Return result
  return %result_h;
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
  my $nameAction_s   = $_[0];
  my $ecuc_ph        = $_[1];
  my $ecucGeneral_ph = $_[2];
  my $ecucDevices_ph = $_[3];

  # Get the ECUC values
  if ( !defined($ecuc_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
  }

  # Get the configuration data sets from ECUC values and store them in normalized form
  my $ecucDataSets_pa = $ecuc_ph->{'rba_IoSigHbr_ConfigSet'};
  if ( !defined($ecucDataSets_pa) )
  {
    conf_process::Exit(
      "ERROR ($nameAction_s): No configuration data set section found in ECU configuration parameters!");
  }
  my %ecucDataSetsSignals_h;
  %ecucDataSetsSignals_h =
    GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoSigHbr_ConfigSet', 'rba_IoSigHbr_ConfigSet__KEY' );
  my $numDataSets_s = keys(%ecucDataSetsSignals_h);
  if ( $numDataSets_s < 1 )
  {
    conf_process::Exit(
      "ERROR ($nameAction_s): At least one configuration data set must be defined in the ECU configuration parameters!"
    );
  }
  foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
  {

    # Validate data set short name
    if ( ( length($nameDataSet_s) == 0 ) || ( $nameDataSet_s =~ /[^A-Za-z0-9_]/ ) )
    {
      conf_process::Exit(
        "ERROR ($nameAction_s): The data set name \"$nameDataSet_s\" contains invalid characters or is empty!");
    }

    # Get the signals of this data set from ECUC values and store them in normalized form
    my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoSigHbr_Signal'};
    my %ecucSignals_h  =
      GetHashFromKeyedArray( $nameAction_s, $ecucSignals_pa, 'rba_IoSigHbr_Signal', 'rba_IoSigHbr_Signal__KEY' );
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
          . "Signals without functionality for one data set " );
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
      my $ecucSignal_ph = $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s};
      my %ecucSignal_h;

      # Validate and store connectors
      my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigHbr_ConnectedTo'};
      if ( !defined($ecucSignalConnectedTo_pa) || ( @{$ecucSignalConnectedTo_pa} == 0 ) )
      {
        conf_process::Exit
        (
          "ERROR ($nameAction_s): No connection information found for signal \"".
          $nameSignal_s."\" in data set \"$nameDataSet_s\"!"
        );
      }
      my %SignalConnection_h;    # Temp hash to check double connection to same device
      my @SignalConnection_a;    # Array to be pushed to device
      foreach my $ecucSignalConnectedTo_ph ( @{$ecucSignalConnectedTo_pa} )
      {

        # Check whether each connection matches the connection pattern
        my $ecucSignalConnectedTo_s = $ecucSignalConnectedTo_ph->{'content'};
        if ( $ecucSignalConnectedTo_s !~ m/([A-Za-z][A-Za-z0-9]*)([_A-Za-z0-9]*)/ )
        {
          conf_process::Exit
          (
             "ERROR ($nameAction_s): The connection specification \"$ecucSignalConnectedTo_s\" of signal \"".
             $nameSignal_s.
             "\" in data set \"$nameDataSet_s\" does not match the pattern for valid connection specifications!"
          );
        }
        else
        {    # Check whether conncetion used more than once in current data set
          if ( !defined( $SignalConnection_h{$ecucSignalConnectedTo_s} ) )
          {
              my %ecucSignalConnectedTo_h =
              (
              'DeviceType'    => $1,
            );
            $ecucSignalConnectedTo_ph = \%ecucSignalConnectedTo_h;
            push ( @SignalConnection_a, { 'content' => $ecucSignalConnectedTo_s } );
          }
          else
          {
            conf_process::Exit
            (
              "ERROR ($nameAction_s): The connection specification \"$ecucSignalConnectedTo_s\" of signal \""
              .$nameSignal_s."\" in data set \"$nameDataSet_s\" is configured more than once!"
            );
          }
        } ## end else [ if ( $ecucSignalConnectedTo_s...

        # Check each connection
        my $ecucSignalDeviceType_s    = $ecucSignalConnectedTo_ph->{'DeviceType'};
        if ( !exists( $ecucDevices_ph->{$ecucSignalDeviceType_s} ) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The device type \"$ecucSignalDeviceType_s\" configured for signal \"".
            $nameSignal_s."\" in data set \"$nameDataSet_s\" does not exist in this project!"
          );
        }
        if ( $ecucSignalDeviceType_s ne $ecucSignalConnectedTo_pa->[0]->{'DeviceType'} )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): Not all connections configured for signal \"$nameSignal_s\" in data set \"".
            $nameDataSet_s."\" specify the same device!"
          );
        }
      } ## end foreach my $ecucSignalConnectedTo_ph...
      $ecucSignal_h{'rba_IoSigHbr_ConnectedTo'} = [@SignalConnection_a];

      # Validate signal
      ValidateSignal( $nameAction_s, $ecucSignal_ph, $nameSignal_s, $nameDataSet_s );
      # Validation of this signal is finished

      # Get and validate diagnosis container
      $ecucSignal_h{'rba_IoSigHbr_Diagnosis'} = $ecucSignal_ph ->{'rba_IoSigHbr_Diagnosis'}
                                                               ->{'rba_IoSigHbr_Diagnosis__KEY'}
                                                               ->{'content'};
      if ( defined($ecucSignal_h{'rba_IoSigHbr_Diagnosis'}) )
      {
        $ecucSignal_h{'rba_IoSigHbr_Diagnosis'} = "true";

        # Validate and store electric fault assignments
        my @diagFaultDemEventParameters_a =
        (
          'SCB1',
          'SCB2',
          'SCG1',
          'SCG2',
          'SCOL',
          'OL',
          'OT',
          'UV'
        );

        foreach my $diagFaultDemEventParameter_s (@diagFaultDemEventParameters_a)
        {
          my $diagFaultDemEvent_s = $ecucSignal_ph->{'rba_IoSigHbr_Diagnosis'}
                                                  ->{'rba_IoSigHbr_DiagDemEvent'.$diagFaultDemEventParameter_s};
          if( defined($diagFaultDemEvent_s) )
          {
            $ecucSignal_h{'rba_IoSigHbr_DiagnosisDemEvents'}{'rba_IoSigHbr_DiagDemEvent'.$diagFaultDemEventParameter_s}
            = $diagFaultDemEvent_s;
          }
          my $dynDemEvent_s = $ecucSignal_ph->{'rba_IoSigHbr_Diagnosis'}
                                            ->{'rba_IoSigHbr_DynCreate_'.$diagFaultDemEventParameter_s};
          if( defined($dynDemEvent_s) )
          {
            $ecucSignal_h{'rba_IoSigHbr_DynCreates'}{'rba_IoSigHbr_DynCreate_'.$diagFaultDemEventParameter_s}
            = $dynDemEvent_s;
          }
        }
        $ecucSignal_h{'rba_IoSigHbr_DiagMonitoredCompOther'} = $ecucSignal_ph->{'rba_IoSigHbr_Diagnosis'}
                                                                               {'rba_IoSigHbr_DiagMonitoredCompOther'};
        $ecucSignal_h{'rba_IoSigHbr_DiagMonitoredComp'}      = $ecucSignal_ph->{'rba_IoSigHbr_Diagnosis'}
                                                                               {'rba_IoSigHbr_DiagMonitoredComp'};
      }
      else
      {
        $ecucSignal_h{'rba_IoSigHbr_Diagnosis'} = "false";
      }

      $ecucSignal_h{'rba_IoSigHbr_MinPeriod'}       = $ecucSignal_ph->{'rba_IoSigHbr_MinPeriod'}->{'content'};
      $ecucSignal_h{'rba_IoSigHbr_MaxPeriod'}       = $ecucSignal_ph->{'rba_IoSigHbr_MaxPeriod'}->{'content'};
      $ecucSignal_h{'rba_IoSigHbr_InitPeriod'}      = $ecucSignal_ph->{'rba_IoSigHbr_InitPeriod'}->{'content'};
      $ecucSignal_h{'rba_IoSigHbr_InitDutyCycle'}   = $ecucSignal_ph->{'rba_IoSigHbr_InitDutyCycle'}->{'content'};
      $ecucSignal_h{'rba_IoSigHbr_InitDirection'}   = $ecucSignal_ph->{'rba_IoSigHbr_InitDirection'}->{'content'};
      $ecucSignal_h{'rba_IoSigHbr_InvertDutyCycle'} = $ecucSignal_ph->{'rba_IoSigHbr_InvertDutyCycle'}->{'content'};
      $ecucSignal_h{'rba_IoSigHbr_InvertDirection'} = $ecucSignal_ph->{'rba_IoSigHbr_InvertDirection'}->{'content'};
      # -> replace the original signal data structure with the simplified structure prepared above
      $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s} = \%ecucSignal_h;
    } ## end foreach my $nameSignal_s ( ...
  } ## end foreach my $nameDataSet_s (...

  # Validate signal requests (moved into own method to keep this method readable)
  ValidateSignalRequests(
    $nameAction_s,
    $ecucGeneral_ph->{'rba_IoSigHbr_RequestHandling'},
    $ecuc_ph->{'rba_IoSigHbr_SignalRequest'},
    \%ecucDataSetsSignals_h, \%nameSignals_h
  );

  # Validate mandatory tags
  ValidateMandatoryConfiguration( $nameAction_s, \%ecucDataSetsSignals_h );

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
  return %result_h;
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
  my $ecucSignal_ph = $_[1];
  my $nameSignal_s  = $_[2];
  my $nameDataSet_s = $_[3];

  # Extract min max and init period values from signal
  my $ecucSignalMaxPeriod_s       = $ecucSignal_ph->{'rba_IoSigHbr_MaxPeriod'}->{content};
  my $ecucSignalMinPeriod_s       = $ecucSignal_ph->{'rba_IoSigHbr_MinPeriod'}->{content};
  my $ecucSignalInitPeriod_s      = $ecucSignal_ph->{'rba_IoSigHbr_InitPeriod'}->{content};
  my $ecucSignalInitDirection_s   = $ecucSignal_ph->{'rba_IoSigHbr_InitDirection'}->{content};
  my $ecucSignalInitDutyCycle_s   = $ecucSignal_ph->{'rba_IoSigHbr_InitDutyCycle'}->{content};
  my $ecucSignalInvertDirection_s = $ecucSignal_ph->{'rba_IoSigHbr_InvertDirection'}->{content};
  my $ecucSignalInvertDutyCycle_s = $ecucSignal_ph->{'rba_IoSigHbr_InvertDutyCycle'}->{content};
  if ( defined($ecucSignalInitPeriod_s) )
  {

    if ( $ecucSignalInitPeriod_s =~ /[^0-9]/ )
    {
      conf_process::Exit
      (
        "ERROR ($nameAction_s): Invalid setting (only digits allowed) of the initial period of signal \"".
        $nameSignal_s.
        "\" in data set \"$nameDataSet_s\"!\n"
      );
    }
    if ( defined($ecucSignalMinPeriod_s) )
    {
      if ( $ecucSignalMinPeriod_s =~ /[^0-9]/ )
      {
        conf_process::Exit
        (
          "ERROR ($nameAction_s): Invalid setting (only digits allowed) of the minimum period of signal \"".
          $nameSignal_s.
          "\" in data set \"$nameDataSet_s\"!\n"
        );
      }
      if ( $ecucSignalInitPeriod_s < $ecucSignalMinPeriod_s )
      {
        conf_process::Exit
        (
           "ERROR ($nameAction_s): Invalid setting of the period values of signal \"".
           $nameSignal_s.
           "\" in data set \"".
           $nameDataSet_s.
           "\"! The following is not correct (minimum = $ecucSignalMinPeriod_s) < (init = $ecucSignalInitPeriod_s))\n"
        );
      }
    }
    if ( defined($ecucSignalMaxPeriod_s) )
    {
      if ( $ecucSignalMaxPeriod_s =~ /[^0-9]/ )
      {
        conf_process::Exit
        (
          "ERROR ($nameAction_s): Invalid setting (only digits allowed) of the maximum period of signal \"".
          $nameSignal_s.
          "\" in data set \"$nameDataSet_s\"!\n"
        );
      }
      if ( $ecucSignalMaxPeriod_s < $ecucSignalInitPeriod_s )
      {
        conf_process::Exit
        (
          "ERROR ($nameAction_s): Invalid setting of the period values of signal \"".
          $nameSignal_s.
          "\" in data set \"".
          $nameDataSet_s.
          "\"! The following is not correct (minimum = $ecucSignalMinPeriod_s) < (init = $ecucSignalInitPeriod_s))\n"
        );
      }
    }
  } ## end if ( defined($ecucSignalInitPeriod_s...
  else
  {
    conf_process::Exit
    (
       "ERROR ($nameAction_s): Mandatory configuration missed initial period of signal request \"".
       $nameSignal_s.
       "\" in data set \"$nameDataSet_s\"!\n"
    );
  }
  if ( ( $ecucSignalInitDirection_s ne 'Forward' ) && ( $ecucSignalInitDirection_s ne 'Reverse' ) )
  {
    conf_process::Exit
    (
      "ERROR ($nameAction_s): Invalid setting of the direction of signal request \"".
      $nameSignal_s.
      "\" in data set \"$nameDataSet_s\"! Valid values [Forward or Reverse]\n"
    );
  }
  if ( $ecucSignalInitDutyCycle_s =~ /[^0-9]/ )
  {
    conf_process::Exit
    (
      "ERROR ($nameAction_s): Invalid setting (only digits allowed) of the initial duty cycle of signal request \"".
      $nameSignal_s.
      "\" in data set \"$nameDataSet_s\"!\n"
    );
  }
  if ( ( $ecucSignalInitDutyCycle_s < 0 ) || ( 100 < $ecucSignalInitDutyCycle_s ) )
  {
    conf_process::Exit
    (
       "ERROR ($nameAction_s): Invalid setting of the duty cycle of signal request \"$nameSignal_s\" in data set \"".
       $nameDataSet_s.
       "\"! Valid values [0-100]\n Negative value not allowed anymore due to BCT integer restrictions.\n"
    );
  }
  if( defined( $ecucSignalInvertDirection_s ) )
  {
    if ( ( uc($ecucSignalInvertDirection_s) ne 'TRUE' ) && ( uc($ecucSignalInvertDirection_s) ne 'FALSE' ) )
    {
      conf_process::Exit
      (
         "ERROR ($nameAction_s): Invalid setting of the inverting of direction of signal request \"$nameSignal_s\"".
         " in data set \"".
         $nameDataSet_s.
         "\"! Valid values True or False.\n"
      );
    }
  }
  if( defined( $ecucSignalInvertDutyCycle_s ) )
  {
    if ( ( uc($ecucSignalInvertDutyCycle_s) ne 'TRUE' ) && ( uc($ecucSignalInvertDutyCycle_s) ne 'FALSE' ) )
    {
      conf_process::Exit
      (
         "ERROR ($nameAction_s): Invalid setting of the inverting of duty cycle of signal request \"$nameSignal_s\"".
         " in data set \"".
         $nameDataSet_s.
         "\"! Valid values True or False.\n"
      );
    }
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
  my $nameAction_s           = $_[0];
  my $ecucValidationMode_s   = $_[1];
  my $ecucSignalRequests_pa  = $_[2];
  my $ecucDataSetsSignals_ph = $_[3];
  my $nameSignals_ph         = $_[4];

  # Do the validation based on the configured validation mode
  if ( $ecucValidationMode_s eq 'Ignore' )
  {

    # Signal requests shall be ignored completely
    # -> do nothing
  }
  elsif ( $ecucValidationMode_s eq 'Strict' )
  {

    # Strict signal request handling enabled, this means:
    # - each requested signal must be configured in the data sets
    # - each signal configured in the data sets must be requested
    # - all signal properties specified in the request must be configured
    #   identically to this specification in all data sets
    if ( !defined($ecucSignalRequests_pa) )
    {
      conf_process::Exit("ERROR ($nameAction_s): No signal requests found in ECU configuration parameters!\n");
    }
    my %ecucSignalRequests_h =
      GetHashFromKeyedArray( $nameAction_s, $ecucSignalRequests_pa, 'rba_IoSigHbr_SignalRequest',
      'rba_IoSigHbr_SignalRequest__KEY' );
    foreach my $nameSignal_s ( sort( keys(%ecucSignalRequests_h) ) )
    {

      # Verify that each requested signal is configured in the data sets
      if ( !exists( $nameSignals_ph->{$nameSignal_s} ) )
      {
        conf_process::Exit(
          "ERROR ($nameAction_s): Signal \"$nameSignal_s\" has been requested but is not configured in the data sets!\n"
        );
      }
    }
    foreach my $nameSignal_s ( sort( keys( %{$nameSignals_ph} ) ) )
    {

      # Verify that each configured signal is also requested
      if ( !exists( $ecucSignalRequests_h{$nameSignal_s} ) )
      {
        conf_process::Exit
        (
          "ERROR ($nameAction_s): Signal \"".
          $nameSignal_s.
          "\" is configured in the data sets but there is no corresponding signal request!\n"
        );
      }
    }
    foreach my $nameSignal_s ( sort( keys(%ecucSignalRequests_h) ) )
    {

      # Verify that all requested signal properties are identically configured in all data sets
      my $ecucSignalReq_ph = $ecucSignalRequests_h{$nameSignal_s};

      foreach my $nameDataSet_s ( sort( keys( %{$ecucDataSetsSignals_ph} ) ) )
      {

        # Validate initial periode
        my $ecucSignalInitPeriodReq_ph = $ecucSignalReq_ph->{'rba_IoSigHbr_InitPeriod'};
        my $ecucSignalInitPeriod_ph    =
          $ecucDataSetsSignals_ph->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoSigHbr_InitPeriod'};
        if ( defined($ecucSignalInitPeriod_ph) && !defined($ecucSignalInitPeriodReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The initial period information defined for signal \"".
            $nameSignal_s.
            "\" has been configured in data set \"$nameDataSet_s\" but was not requested!\n"
          );
        }
        elsif ( !defined($ecucSignalInitPeriod_ph) && defined($ecucSignalInitPeriodReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The initial period information was not defined for signal \"".
            $nameSignal_s.
            "\" has been configured in data set \"$nameDataSet_s\" but was requested!\n"
          );
        }
        elsif ( defined($ecucSignalInitPeriod_ph) && defined($ecucSignalInitPeriodReq_ph) )
        {
          my $ecucSignalInitPeriodReq_s = $ecucSignalInitPeriodReq_ph->{'content'};
          my $ecucSignalInitPeriod_s    = $ecucSignalInitPeriod_ph;
          if ( $ecucSignalInitPeriod_s ne $ecucSignalInitPeriodReq_s )
          {
            conf_process::Exit
            (
              "ERROR ($nameAction_s): Initial period = $ecucSignalInitPeriod_s of signal \"".
              $nameSignal_s."\" in \"$nameDataSet_s\"\n"
                . "                       Requested  Inital period = $ecucSignalInitPeriodReq_s\n" );
          }
        }
        else
        {
          # Initial period not requested and not configured in data set => Do nothing
        }

        # Validate minimum period
        my $ecucSignalMinPeriodReq_ph = $ecucSignalReq_ph->{'rba_IoSigHbr_MinPeriod'};
        my $ecucSignalMinPeriod_ph    =
          $ecucDataSetsSignals_ph->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoSigHbr_MinPeriod'};
        if ( defined($ecucSignalMinPeriod_ph) && !defined($ecucSignalMinPeriodReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The minimum period information defined for signal \"".
            $nameSignal_s."\" has been configured in data set \"$nameDataSet_s\" but was not requested!\n"
          );
        }
        elsif ( !defined($ecucSignalMinPeriod_ph) && defined($ecucSignalMinPeriodReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The minimum period information was not defined for signal \"".
            $nameSignal_s.
            "\" has been configured in data set \"$nameDataSet_s\" but was requested!\n"
          );
        }
        elsif ( defined($ecucSignalMinPeriod_ph) && defined($ecucSignalMinPeriodReq_ph) )
        {
          my $ecucSignalMinPeriodReq_s = $ecucSignalMinPeriodReq_ph->{'content'};
          my $ecucSignalMinPeriod_s    = $ecucSignalMinPeriod_ph;
          if ( $ecucSignalMinPeriod_s ne $ecucSignalMinPeriodReq_s )
          {
            conf_process::Exit
            (
             "ERROR ($nameAction_s): Minimum period        = ".
             $ecucSignalMinPeriod_s." of signal \"$nameSignal_s\" in \"$nameDataSet_s\"\n"
             . "                       Requested  min period = $ecucSignalMinPeriodReq_s\n" );
          }
        }
        else
        {
          # Minimum period not requested and not configured in data set => Do nothing
        }

        # Validate maximum period
        my $ecucSignalMaxPeriodReq_ph = $ecucSignalReq_ph->{'rba_IoSigHbr_MaxPeriod'};
        my $ecucSignalMaxPeriod_ph    =
          $ecucDataSetsSignals_ph->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoSigHbr_MaxPeriod'};
        if ( defined($ecucSignalMaxPeriod_ph) && !defined($ecucSignalMaxPeriodReq_ph) )
        {
          conf_process::Exit
          (
             "ERROR ($nameAction_s): The maximum period information defined for signal \"".
             $nameSignal_s.
             "\" has been configured in data set \"$nameDataSet_s\" but was not requested!\n"
          );
        }
        elsif ( !defined($ecucSignalMaxPeriod_ph) && defined($ecucSignalMaxPeriodReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The maximum period information was not defined for signal \"".
            $nameSignal_s.
            "\" has been configured in data set \"$nameDataSet_s\" but was requested!\n"
          );
        }
        elsif ( defined($ecucSignalMaxPeriod_ph) && defined($ecucSignalMaxPeriodReq_ph) )
        {
          my $ecucSignalMaxPeriodReq_s = $ecucSignalMaxPeriodReq_ph->{'content'};
          my $ecucSignalMaxPeriod_s    = $ecucSignalMaxPeriod_ph;
          if ( $ecucSignalMaxPeriod_s ne $ecucSignalMaxPeriodReq_s )
          {
            conf_process::Exit
            (
              "ERROR ($nameAction_s): The maximum period of signal \"".
              $nameSignal_s.
              "\" has been configured as \"$ecucSignalMaxPeriod_s\" in data set \"".
              $nameDataSet_s.
              "\" but has been requested to be \"$ecucSignalMaxPeriodReq_s\"!\n"
            );
          }
        }
        else
        {
          # Maximum period not requested and not configured in data set => Do nothing
        }

        # Validate initial duty cyle
        my $ecucSignalInitDutyCycleReq_ph = $ecucSignalReq_ph->{'rba_IoSigHbr_InitDutyCycle'};
        my $ecucSignalInitDutyCycle_ph    =
          $ecucDataSetsSignals_ph->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoSigHbr_InitDutyCycle'};
        if ( defined($ecucSignalInitDutyCycle_ph) && !defined($ecucSignalInitDutyCycleReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The initial duty cycle information defined for signal \"".
            $nameSignal_s.
            "\" has been configured in data set \"$nameDataSet_s\" but was not requested!\n"
          );
        }
        elsif ( !defined($ecucSignalInitDutyCycle_ph) && defined($ecucSignalInitDutyCycleReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The initial duty cycle information was not defined for signal \"".
            $nameSignal_s.
            "\" has been configured in data set \"$nameDataSet_s\" but was requested!\n"
          );
        }
        elsif ( defined($ecucSignalInitDutyCycle_ph) && defined($ecucSignalInitDutyCycleReq_ph) )
        {
          my $ecucSignalInitDutyCycleReq_s = $ecucSignalInitDutyCycleReq_ph->{'content'};
          my $ecucSignalInitDutyCycle_s    = $ecucSignalInitDutyCycle_ph;
          if ( $ecucSignalInitDutyCycle_s ne $ecucSignalInitDutyCycleReq_s )
          {
            conf_process::Exit
            (
              "ERROR ($nameAction_s): The initial duty cycle of signal \"".
              $nameSignal_s.
              "\" has been configured as \"$ecucSignalInitDutyCycle_s\" in data set \"".
              $nameDataSet_s.
              "\" but has been requested to be \"$ecucSignalInitDutyCycleReq_s\"!\n"
            );
          }
        }
        else
        {
          # Initial duty cycle not requested and not configured in data set => Do nothing
        }

        # Validate initial direction
        my $ecucSignalInitDirectionReq_ph = $ecucSignalReq_ph->{'rba_IoSigHbr_InitDirection'};
        my $ecucSignalInitDirection_ph    =
          $ecucDataSetsSignals_ph->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoSigHbr_InitDirection'};
        if ( defined($ecucSignalInitDirection_ph) && !defined($ecucSignalInitDirectionReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The initial direction information defined for signal \"".
            $nameSignal_s.
            "\" has been configured in data set \"$nameDataSet_s\" but was not requested!\n"
          );
        }
        elsif ( !defined($ecucSignalInitDirection_ph) && defined($ecucSignalInitDirectionReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The initial direction information was not defined for signal \"".
            $nameSignal_s.
            "\" has been configured in data set \"$nameDataSet_s\" but was requested!\n"
          );
        }
        elsif ( defined($ecucSignalInitDirection_ph) && defined($ecucSignalInitDirectionReq_ph) )
        {
          my $ecucSignalInitDirectionReq_s = $ecucSignalInitDirectionReq_ph->{'content'};
          my $ecucSignalInitDirection_s    = $ecucSignalInitDirection_ph;
          if ( $ecucSignalInitDirection_s ne $ecucSignalInitDirectionReq_s )
          {
            conf_process::Exit
            (
              "ERROR ($nameAction_s): The initial direction of signal \"".
              $nameSignal_s.
              "\" has been configured as \"$ecucSignalInitDirection_s\" in data set \"".
              $nameDataSet_s.
              "\" but has been requested to be \"$ecucSignalInitDirectionReq_s\"!\n"
            );
          }
        }
        else
        {
          # Initial direction not requested and not configured in data set => Do nothing
        }

        # Validate invert duty cyle
        my $ecucSignalInvertDutyCycleReq_ph = $ecucSignalReq_ph->{'rba_IoSigHbr_InvertDutyCycle'};
        my $ecucSignalInvertDutyCycle_ph    =
          $ecucDataSetsSignals_ph->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoSigHbr_InvertDutyCycle'};
        if ( defined($ecucSignalInvertDutyCycle_ph) && !defined($ecucSignalInvertDutyCycleReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The inverting duty cycle information defined for signal \"".
            $nameSignal_s.
            "\" in data set \"$nameDataSet_s\" but was not requested!\n"
          );
        }
        elsif ( !defined($ecucSignalInvertDutyCycle_ph) && defined($ecucSignalInvertDutyCycleReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The inverting duty cycle information was not defined for signal \"".
            $nameSignal_s.
            "\" in data set \"$nameDataSet_s\" but was requested!\n"
          );
        }
        elsif ( defined($ecucSignalInvertDutyCycle_ph) && defined($ecucSignalInvertDutyCycleReq_ph) )
        {
          my $ecucSignalInvertDutyCycleReq_s = $ecucSignalInvertDutyCycleReq_ph->{'content'};
          my $ecucSignalInvertDutyCycle_s    = $ecucSignalInvertDutyCycle_ph;
          if ( $ecucSignalInvertDutyCycle_s ne $ecucSignalInvertDutyCycleReq_s )
          {
            conf_process::Exit
            (
              "ERROR ($nameAction_s): The invert duty cycle of signal \"".
              $nameSignal_s.
              "\" has been configured as \"$ecucSignalInvertDutyCycle_s\" in data set \"".
              $nameDataSet_s.
              "\" but has been requested to be \"$ecucSignalInvertDutyCycleReq_s\"!\n"
            );
          }
        }
        else
        {
          # Invert duty cycle not requested and not configured in data set => Do nothing
        }

        # Validate invert direction
        my $ecucSignalInvertDirectionReq_ph = $ecucSignalReq_ph->{'rba_IoSigHbr_InvertDirection'};
        my $ecucSignalInvertDirection_ph    =
          $ecucDataSetsSignals_ph->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoSigHbr_InvertDirection'};
        if ( defined($ecucSignalInvertDirection_ph) && !defined($ecucSignalInvertDirectionReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The invert direction information defined for signal \"".
            $nameSignal_s.
            "\" in data set \"$nameDataSet_s\" but was not requested!\n"
          );
        }
        elsif ( !defined($ecucSignalInvertDirection_ph) && defined($ecucSignalInvertDirectionReq_ph) )
        {
          conf_process::Exit
          (
            "ERROR ($nameAction_s): The invert direction information was not defined for signal \"".
            $nameSignal_s.
            "\" in data set \"$nameDataSet_s\" but was requested!\n"
          );
        }
        elsif ( defined($ecucSignalInvertDirection_ph) && defined($ecucSignalInvertDirectionReq_ph) )
        {
          my $ecucSignalInvertDirectionReq_s = $ecucSignalInvertDirectionReq_ph->{'content'};
          my $ecucSignalInvertDirection_s    = $ecucSignalInvertDirection_ph;
          if ( $ecucSignalInvertDirection_s ne $ecucSignalInvertDirectionReq_s )
          {
            conf_process::Exit
            (
              "ERROR ($nameAction_s): The invert direction of signal \"".
              $nameSignal_s.
              "\" has been configured as \"$ecucSignalInvertDirection_s\" in data set \"".
              $nameDataSet_s.
              "\" but has been requested to be \"$ecucSignalInvertDirectionReq_s\"!\n"
            );
          }
        }
        else
        {
          # Invert direction not requested and not configured in data set => Do nothing
        }

        # Validate diagnosis
        if (defined($ecucSignalReq_ph->{'rba_IoSigHbr_Diagnosis'}->{'content'}))
        {
          my $ecucSignalDiagnosisReq_s = $ecucSignalReq_ph->{'rba_IoSigHbr_Diagnosis'}->{'content'};
          my $ecucSignalDiagnosis_s = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                             ->{$nameSignal_s}
                                                             ->{'rba_IoSigHbr_Diagnosis'};
          if ((uc($ecucSignalDiagnosis_s ) eq 'TRUE') && (uc($ecucSignalDiagnosisReq_s) eq 'FALSE'))
          {
            conf_process::Exit
            (
              "ERROR ($nameAction_s): The diagnosis information defined for signal \"".
              $nameSignal_s.
              "\" has been configured in data set \"$nameDataSet_s\" but was not requested!\n"
            );
          }
          elsif ((uc($ecucSignalDiagnosis_s) eq 'FALSE') && (uc($ecucSignalDiagnosisReq_s) eq 'TRUE'))
          {
            conf_process::Exit
            (
              "ERROR ($nameAction_s): The diagnosis information was not defined for signal \"".
              $nameSignal_s.
              "\" in data set \"$nameDataSet_s\" but was requested!\n"
            );
          }
          else
          {
            # diagnosis not requested and not configured in data set => Do nothing
          }
        }
      } ## end foreach my $nameDataSet_s (...
    }    #end foreach my $nameSignal_s (sort(keys(%ecucSignalRequests_h)))
  } ## end elsif ( $ecucValidationMode_s...
  else
  {
    # Unexpected request validation mode
    conf_process::Exit(
      "ERROR ($nameAction_s): The signal request validation mode \"$ecucValidationMode_s\" is not supported!");
  }
} ## end sub ValidateSignalRequests

#----------------------------------------------------------------------------------------------------------------------
# ValidateSignal: Validates mandatory configuration tags e.g. InitPeriod
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to an array of signal requests (in the format delivered by conf_process::Pop) [IN]
#----------------------------------------------------------------------------------------------------------------------

sub ValidateMandatoryConfiguration
{

  # Store supplied information
  my $nameAction_s           = $_[0];
  my $ecucDataSetsSignals_ph = $_[1];

  foreach my $nameDataSet_s ( sort( keys( %{$ecucDataSetsSignals_ph} ) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucDataSetsSignals_ph->{$nameDataSet_s} } ) ) )
    {
      my $ecucSignal_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}->{$nameSignal_s};
      if ( !defined( $ecucSignal_ph->{"rba_IoSigHbr_InitDirection"} ) )
      {
        conf_process::Exit
        (
          "ERROR ($nameAction_s): Mandatory configuration of \"rba_IoSigHbr_InitDirection\" not defined for signal \"".
          $nameSignal_s.
          "\" in data set \"$nameDataSet_s\"!\n"
        );
      }
      if ( !defined( $ecucSignal_ph->{"rba_IoSigHbr_InitDutyCycle"} ) )
      {
        conf_process::Exit
        (
          "ERROR ($nameAction_s): Mandatory configuration of \"rba_IoSigHbr_InitDutyCycle\" not defined for signal \"".
          $nameSignal_s.
          "\" in data set \"$nameDataSet_s\"!\n"
        );
      }
      if ( !defined( $ecucSignal_ph->{"rba_IoSigHbr_InitPeriod"} ) )
      {
        conf_process::Exit
        (
          "ERROR ($nameAction_s): Mandatory configuration of of \"rba_IoSigHbr_InitPeriod\" not defined for signal \"".
          $nameSignal_s.
          "\" in data set \"$nameDataSet_s\"!\n"
        );
      }
      my %ecucSignal_h;
    } ## end foreach my $nameSignal_s ( ...
  } ## end foreach my $nameDataSet_s (...

} ## end sub ValidateMandatoryConfiguration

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
    . "_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGHBR_AR_RELEASE_MAJOR_VERSION))\n";
  $Include_s .= "    #error \"AUTOSAR major version undefined or mismatched\"\n";
  $Include_s .= "#endif\n";
  $Include_s .= "#if (!defined("
    . uc($CompName_s)
    . "_AR_RELEASE_MINOR_VERSION) || ("
    . uc($CompName_s)
    . "_AR_RELEASE_MINOR_VERSION != RBA_IOSIGHBR_AR_RELEASE_MINOR_VERSION))\n";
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
# Input:   "IoSigHbr_Config_4cyl"
# Returns: "4cyl"
#----------------------------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
  my $nameAction_s         = $_[0];
  my $postBuildDataSetName = $_[1];
  my $retVal_s = "";

  if ( $postBuildDataSetName =~ /[A-Za-z_]*ConfigSet(_.+)$/ )
  {
    $retVal_s = $1;
  }
  elsif( $postBuildDataSetName =~ /[A-Za-z_]*ConfigSet$/ )
  {
    $retVal_s = "";
  }
  else
  {
    conf_process::Exit("ERROR ($nameAction_s): $postBuildDataSetName is not a valid PostBuild configuration name!");
  }

  return $retVal_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetDeviceComponentName: Takes the hash of registered devices and searches for the device with the
#                         given device type. Returns the name of the SW module for that device.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the registered devices hash [IN]
# $_[2]: DeviceType string [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetDeviceComponentName
{
  my $nameAction_s   = $_[0];
  my $ecucDevices_ph = $_[1];
  my $deviceType_s   = $_[2];
  my $result_s       = '';

  # Find the registered device that is associated to the given device type.
  my $device_h = $ecucDevices_ph->{$deviceType_s};

  # Check if a registered device exists
  if ( defined $device_h )
  {
    $result_s = $device_h->{'rba_IoSigHbr_DeviceCompName'};
  }
  else
  {
    conf_process::Exit(
      "ERROR ($nameAction_s): Device type \"$deviceType_s\" has no registered devices associated to it!");
  }

  return $result_s;
} ## end sub GetDeviceComponentName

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
    if ( exists( $result_h{$ecucKey_s} ) )
    {
      conf_process::Exit(
        "ERROR ($nameAction_s): The item \"$ecucKey_s\" is contained more than once inside \"$nameArray_s\"!");
    }
    $result_h{$ecucKey_s} = $ecucArrayInstance_ph;
  } ## end foreach my $ecucArrayInstance_ph...
  return %result_h;
} ## end sub GetHashFromKeyedArray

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
#  Function  GetPbDataSetAssignmentList
#  This function extracts assignment list from the Unique Data Set Names List
#
# Parameters:
# $_[0]: reference to Multiple configuration hash
# $_[1]: reference to optional exclusion list: list of hash keys what are to be skipped
#        (no comparison of such values is performed).
#
# return value: assignment list for data set names
#
#######################################################################################################################

sub GetPbDataSetAssignmentList
{
  my $cfgSet_ph     = $_[0];  # reference to Multiple configuration hash
  my $exList_pa     = $_[1];  # reference to exclusion list
  my $unique_ph     = ();

  # call function to generate the sub set list
  $unique_ph = conf_process::GetPbDataSetUniqueList($cfgSet_ph, $exList_pa);
  # convert the sub set list to a assignment list
  return (ConvUniqueList2AssignmentList($unique_ph));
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
  my $assignmentList_s = ();    # generated assignment list

  # loop over the config matrix hash
  foreach my $currDataSetName_s (sort keys %{$uniqueList_ph})
  {
    # copy data set name to the assignment list
    $assignmentList_s->{$currDataSetName_s} = $currDataSetName_s;

    foreach my $currSubSetName_s (@{$uniqueList_ph->{$currDataSetName_s}})
    {
      # copy data set name to the assignment list
      $assignmentList_s->{$currSubSetName_s} = $currDataSetName_s;
    }
  }

  return $assignmentList_s;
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
  #$dumper = Data::Dumper->new([\%{$hashToDump}]);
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
