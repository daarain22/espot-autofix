#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication of its contents to
# others without explicit authorization is prohibited. Offenders will be held liable for the payment of damages.
# All rights reserved in the event of the grant of a patent, utility model or design.
#
#**********************************************************************************************************************
# Administrative Information (automatically filled in)
# $Domain____:$
# $Namespace_:$
# $Class_____:$
# $Name______:$
# $Variant___:$
# $Revision__:$
#**********************************************************************************************************************
#</BASDKey>

package rba_IoSigDio_EcucProc;
use strict;
use warnings;
use conf_process;

#**********************************************************************************************************************
# Constants
#**********************************************************************************************************************
use constant RBA_IOSIGDIO_SW_MAJOR_VERSION => 6;
use constant RBA_IOSIGDIO_SW_MINOR_VERSION => 15;
use constant RBA_IOSIGDIO_SW_PATCH_VERSION => 0;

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

    # Create initial log entry
    my $nameAction_s = 'rba_IoSigDio_Forward';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoSigDio');

    # Check if configuration is available
    if ( defined $ecuc_ph )
    {
        my %ecucGeneral_h = GetGeneral($nameAction_s, $ecuc_ph);
        my %ecucDevices_h = GetDevices($nameAction_s, $ecuc_ph);
        my %ecucSignals_h = GetSignals($nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucDevices_h);


        # Forward data
        ForwardToDevices($nameAction_s, \%ecucDevices_h, \%ecucSignals_h);
        ForwardToIoDiagPs($nameAction_s, \%ecucSignals_h);
    }
    else
    {
        conf_process::Log("Found empty module configuration -> suppressing forwarding");
    }
    # Create final log entry
    conf_process::Log("");

}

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
  my $dirSources_s   = $_[1][0];
  my $dirHeaders_s   = $_[1][1];
  my $dirArxmlDesc_s = $_[1][16];
  my $dirScripts_s   = $_[2];

  # Create initial log entry
  my $nameAction_s = 'rba_IoSigDio_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigDio');

  if ( defined($ecuc_ph) )
  {
    my %ecucGeneral_h = GetGeneral( $nameAction_s, $ecuc_ph );
    my %ecucDevices_h = GetDevices( $nameAction_s, $ecuc_ph );
    my %ecucSignals_h = GetSignals( $nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucDevices_h );

    my %calibrationData_h = GetCalibrationInfo($nameAction_s, \%ecucSignals_h);

    # Get assignment list containing the assignment of unique and duplicated PB data sets
    # Note: This call must be executed AFTER the call of GetSignals, because GetSignals add Device information
    #       to ECUC values hash, which is necessary for the reduction of duplicated PB data sets.
    my $ecucAssList_ph = GetAssignmentList( $nameAction_s, $ecuc_ph );

    # Include ARXML helper routines for this action
    require($dirScripts_s . 'rba_IoSigDio_Arxml_Ext.pm');

    # Invoke the actual generator methods

    GenerateCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucDevices_h,
      \%ecucSignals_h, \%calibrationData_h );
    GenerateCfgC( $nameAction_s, $dirScripts_s, $dirSources_s, \%ecucDevices_h, \%ecucSignals_h );
    GeneratePBcfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucSignals_h );
    GeneratePBcfgC( $nameAction_s, $dirScripts_s, $dirSources_s, \%ecucDevices_h, \%ecucSignals_h, $ecucAssList_ph );
    GenerateCfgCalC( $nameAction_s, $dirScripts_s, $dirSources_s, \%calibrationData_h );
    GenerateARXML( $nameAction_s, $dirScripts_s, $dirArxmlDesc_s, \%ecucGeneral_h, \%ecucSignals_h,
      \%calibrationData_h );
  }
  else
  {

    # No EcucValues present for this module -> deactivate module
    conf_process::Log("Found empty module configuration -> deactivating module");

    GenerateEmptyFiles( $nameAction_s, $dirHeaders_s, $dirSources_s, $dirArxmlDesc_s, $dirScripts_s );
  }

    # Create final log entry
    conf_process::Log("");
}

#**********************************************************************************************************************
# Forwarder methods
#**********************************************************************************************************************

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
    # Store supplied information
    my $nameAction_s   = $_[0];
    my $ecucDevices_ph = $_[1];
    my $ecucSignals_ph = $_[2];

    # Loop over all registered devices
    foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
    {
        # ADC Device is used for DIO over ADC and shall not be forwarded
        if ($nameDevice_s eq 'ADC')
        {
            next;
        }
        # Loop over all post-build data sets
        foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
        {
            # Extract the variant name from the data set name
            my $nameVariant_s = GetPostBuildVariantName($nameAction_s, $nameDataSet_s);

            # Loop over all signals in the current post-build data set
            my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigDio_DeviceCompName'};
            my @ecucDeviceSignals_a  = ();
            foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}})))
            {
                my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
                my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigDio_1ConnectedTo'};
                # Note: It is pre-checked already that all ConnectedTo settings of a signal point to the same
                #       device type, so taking the device type from the first ConnectedTo instance is sufficient
                #       for the decision below
                my $ecucSignalDeviceType_s = GetDeviceType($nameAction_s, $ecucSignalConnectedTo_pa->[0]);
                if ($ecucSignalDeviceType_s eq $nameDevice_s)
                {
                    my @ecucSignalConnectors_a;
                    for (my $idxConnector_s = 0; $idxConnector_s < @{$ecucSignalConnectedTo_pa}; $idxConnector_s++)
                    {
                        my %ecucSignalConnector_h = ( 'content' => $ecucSignalConnectedTo_pa->[$idxConnector_s]);
                        push(@ecucSignalConnectors_a, \%ecucSignalConnector_h);
                    }
                    my $ecucSignalInitState_s = $ecucSignal_ph->{'rba_IoSigDio_InitState'};
                    if ($ecucSignal_ph->{'rba_IoSigDio_1Invert'})
                    {
                        $ecucSignalInitState_s = !$ecucSignalInitState_s;
                    }
                    my %ecucSignalPushData_h = (
                        $ecucDeviceCompName_s . '_SignalDio__KEY'      => { 'content' => $nameSignal_s },
                        $ecucDeviceCompName_s . '_Connector'           => \@ecucSignalConnectors_a,
                        $ecucDeviceCompName_s . '_Direction'           =>
                            { 'content' => $ecucSignal_ph->{'rba_IoSigDio_1Direction'} },
                        $ecucDeviceCompName_s . '_DirectionChangeable' =>
                            { 'content' => $ecucSignal_ph->{'rba_IoSigDio_1DirectionChangeable'} },
                        $ecucDeviceCompName_s . '_InitState'           =>
                            { 'content' => SetActiveIdleEnum($ecucSignalInitState_s) },
                        $ecucDeviceCompName_s . '_InitStrategy'        =>
                            { 'content' => $ecucSignal_ph->{'rba_IoSigDio_InitStrategy'} }
                    );

                    if (exists($ecucSignal_ph->{'rba_IoSigDio_0CustSpecName'}))
                    {
                        $ecucSignalPushData_h{$ecucDeviceCompName_s . '_CustSpecName'} =
                            { 'content' => $ecucSignal_ph->{'rba_IoSigDio_0CustSpecName'} };
                    }
                    if (exists($ecucSignal_ph->{'rba_IoSigDio_OutDiagCurrent'}))
                    {
                        $ecucSignalPushData_h{$ecucDeviceCompName_s . '_OutDiagCurrent'} =
                            { 'content' => $ecucSignal_ph->{'rba_IoSigDio_OutDiagCurrent'} };
                    }
                    if (exists($ecucSignal_ph->{'rba_IoSigDio_OutProtectStrategy'}))
                    {
                        $ecucSignalPushData_h{$ecucDeviceCompName_s . '_OutProtectStrategy'} =
                            { 'content' => $ecucSignal_ph->{'rba_IoSigDio_OutProtectStrategy'} };
                    }


                    if( $ecucSignal_ph->{'rba_IoSigDio_Diagnosis'} )
                    {
                        if (exists($ecucSignal_ph->{'rba_IoSigDio_DiagTestPulseDurActive'}))
                        {
                            $ecucSignalPushData_h{$ecucDeviceCompName_s . '_DiagTestPulseDurActive'} =
                                { 'content' => $ecucSignal_ph->{'rba_IoSigDio_DiagTestPulseDurActive'} };
                        }
                        if (exists($ecucSignal_ph->{'rba_IoSigDio_DiagTestPulseDurIdle'}))
                        {
                            $ecucSignalPushData_h{$ecucDeviceCompName_s . '_DiagTestPulseDurIdle'} =
                                { 'content' => $ecucSignal_ph->{'rba_IoSigDio_DiagTestPulseDurIdle'} };
                        }
                    }

                    push(@ecucDeviceSignals_a, \%ecucSignalPushData_h);
                }
            }

            # Push all signal info collected in the current post-build data set to the current device
            # (even if no signals are there for this device; this makes sure that all addressed devices
            # get the same collection of data sets as the IoSigIf origin)
            my %ecucDevicePushData_h = (
                $ecucDeviceCompName_s . '__KEY'      => { 'content' => $ecucDeviceCompName_s },
                $ecucDeviceCompName_s . '_ConfigSet' =>
                {
                    $ecucDeviceCompName_s . '_ConfigSet__KEY' => { 'content' =>  $ecucDeviceCompName_s .
                                                                                 '_ConfigSet' .
                                                                                 $nameVariant_s },
                    $ecucDeviceCompName_s . '_SignalDio'      => \@ecucDeviceSignals_a
                }
            );
            conf_process::Push('rba_IoSigDio',
                               [$ecucDeviceCompName_s],
                               [\%ecucDevicePushData_h],
                               "/RB/RBA/$ecucDeviceCompName_s/EcucModuleDefs");
        }
    }
}


#----------------------------------------------------------------------------------------------------------------------
# ForwardToIoDiagPs: Pushes configuration data to the IoDiagPs module
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub ForwardToIoDiagPs
{
    # Store supplied information
    my $nameAction_s   = $_[0];
    my $ecucSignals_ph = $_[1];

    my $ecucDeviceCompName_s = 'rba_IoDiagPs';
    my $signalsWithDiagnosis_s = 0;

    # Loop over all post-build data sets
    foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
    {
        # Extract the variant name from the data set name
        my $nameVariant_s = GetPostBuildVariantName($nameAction_s, $nameDataSet_s);

        my @ecucDeviceSignals_a  = ();
        my $ecucSignalId_s  = 0;

        # Loop over all signals in the current post-build data set
        foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}})))
        {
            my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
            my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigDio_1ConnectedTo'};

            my @ecucSignalConnectors_a;
            # Loop over multiple connectors and create a array of connectors
            for (my $idxConnector_s = 0; $idxConnector_s < @{$ecucSignalConnectedTo_pa}; $idxConnector_s++)
            {
                my %ecucSignalConnector_h = ( 'content' => $ecucSignalConnectedTo_pa->[$idxConnector_s]);
                push(@ecucSignalConnectors_a, \%ecucSignalConnector_h);
            }

            # Note: It is pre-checked already that all ConnectedTo settings of a signal point to the same device type,
            #       so taking the device type from the first ConnectedTo instance is sufficient for the decision below
            my %ecucSignalPushData_h = (
                    $ecucDeviceCompName_s . '_SignalDio__KEY'         => { 'content' => $nameSignal_s },
                    $ecucDeviceCompName_s . '_Calibratable'        => { 'content' => $ecucSignal_ph->
                        {'rba_IoSigDio_Calibratable'} },
                    $ecucDeviceCompName_s . '_ConnectedTo'         => \@ecucSignalConnectors_a,
                    $ecucDeviceCompName_s . '_Direction'           => { 'content' => $ecucSignal_ph->
                        {'rba_IoSigDio_1Direction'} },
                    $ecucDeviceCompName_s . '_DirectionChangeable' => { 'content' => $ecucSignal_ph->
                        {'rba_IoSigDio_1DirectionChangeable'} },
                    $ecucDeviceCompName_s . '_SignalIdentifier'    => { 'content' => $ecucSignalId_s},
            );
            $ecucSignalId_s += 1;

            if( $ecucSignal_ph->{'rba_IoSigDio_Diagnosis'} )
            {
                $signalsWithDiagnosis_s++;

                my %ecucSignalDiagData_h;
                $ecucSignalDiagData_h{$ecucDeviceCompName_s . '_Diag__KEY'}{'content'} =
                    $ecucDeviceCompName_s . '_Diag';
                if( $ecucSignal_ph->{'rba_IoSigDio_DiagTestPulse'} eq '0' )
                {
                    $ecucSignalDiagData_h{$ecucDeviceCompName_s . '_DiagTestPulse'}{'content'} = 'false';
                }
                else
                {
                    $ecucSignalDiagData_h{$ecucDeviceCompName_s . '_DiagTestPulse'}{'content'} = 'true';
                }

                # Other monitored component setting (optional parameter without default)
                my $diagOtherMonitoredComp_s = $ecucSignal_ph->{'rba_IoSigDio_DiagMonitoredCompOther'};
                if (defined ($diagOtherMonitoredComp_s) )
                {
                    $ecucSignalDiagData_h{$ecucDeviceCompName_s . '_DiagMonitoredCompOther'}{'content'} =
                        $diagOtherMonitoredComp_s;
                }

                # Monitored component setting (optional parameter without default)
                my $diagMonitoredComp_s = $ecucSignal_ph->{'rba_IoSigDio_DiagMonitoredComp'};
                if (defined ($diagMonitoredComp_s) )
                {
                    $ecucSignalDiagData_h{$ecucDeviceCompName_s . '_DiagMonitoredComp'}{'content'} =
                        $diagMonitoredComp_s;
                }

                # Dynamically created Dem events (optional parameters with default)
                my @diagDynDemEventParameters_a = (
                    '_DynCreate_RBA_IODIAGPS_SCB',
                    '_DynCreate_RBA_IODIAGPS_SCG',
                    '_DynCreate_RBA_IODIAGPS_OL',
                    '_DynCreate_RBA_IODIAGPS_OT'
                );

                foreach my $diagDynDemEventParameter_s (@diagDynDemEventParameters_a)
                {
                    my $diagDynDemEvent_s;
                    $diagDynDemEvent_s = $ecucSignal_ph->{'rba_IoSigDio_DiagnosisDynDemEvents'}
                                                       ->{'rba_IoSigDio' . $diagDynDemEventParameter_s};

                    $ecucSignalDiagData_h{$ecucDeviceCompName_s . $diagDynDemEventParameter_s}{'content'} =
                        $diagDynDemEvent_s;
                }

                my @diagFaultDemEventParameters_a = (
                    '_DiagDemEventSCB',
                    '_DiagDemEventSCG',
                    '_DiagDemEventOL',
                    '_DiagDemEventOT'
                );

                foreach my $diagFaultDemEventParameter_s (@diagFaultDemEventParameters_a)
                {
                    my $diagFaultDemEvent_s;
                    $diagFaultDemEvent_s = $ecucSignal_ph->{'rba_IoSigDio_DiagnosisDemEvents'}
                                                         ->{'rba_IoSigDio' . $diagFaultDemEventParameter_s};

                    if ( defined($diagFaultDemEvent_s) )
                    {
                        $ecucSignalDiagData_h{$ecucDeviceCompName_s . $diagFaultDemEventParameter_s}{'content'} =
                            $diagFaultDemEvent_s;
                    }
                }
                $ecucSignalPushData_h{$ecucDeviceCompName_s . '_Diag'} = \%ecucSignalDiagData_h;
            }

            push(@ecucDeviceSignals_a, \%ecucSignalPushData_h);
        }

        # Push all signal info collected in the current post-build data set to the current device
        # (even if no signals are there for this device; this makes sure that all addressed devices
        # get the same collection of data sets as the IoSigIf origin)
        my %ecucDevicePushData_h = (
            $ecucDeviceCompName_s . '__KEY'      => { 'content' => $ecucDeviceCompName_s },
            $ecucDeviceCompName_s . '_ConfigSet' =>
            {
                $ecucDeviceCompName_s . '_ConfigSet__KEY' => { 'content' =>  $ecucDeviceCompName_s .
                                                                             '_ConfigSet' .
                                                                             $nameVariant_s },
                $ecucDeviceCompName_s . '_SignalDio'      => \@ecucDeviceSignals_a
            }
        );

        # Push only, if diagnosis is requested for at least one signal
        if( $signalsWithDiagnosis_s > 0 )
        {
            conf_process::Push('rba_IoSigDio',
                           [$ecucDeviceCompName_s],
                           [\%ecucDevicePushData_h],
                           "/RB/RBA/$ecucDeviceCompName_s/EcucModuleDefs");
        }
    }
}


#**********************************************************************************************************************
# Generator methods
#**********************************************************************************************************************


#----------------------------------------------------------------------------------------------------------------------
# GenerateARXML: In this method one or more BSWMD ARXML files and a SWCD ARXML file will be generated
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) General configuration [IN]
# $_[4]: Reference to (already prepared) Signals information [IN]
# $_[5]: Reference to (already prepared) calibration support information [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GenerateARXML
{
  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucGeneral_ph   = $_[3];
  my $ecucSignals_ph   = $_[4];
  my $calibInfo_ph     = $_[5];

  # general data definition
  my $nameComponent_s     = 'rba_IoSigDio';
  my $componentLongName_s = 'Digital I/O signal interface';
  my $moduleId_s          = 254;

  # Extract the configured ARXML version
  my $ecucVersion_s = $ecucGeneral_ph->{ $nameComponent_s . '_GenArxmlVersion' };
  $ecucVersion_s =~ m/GEN_ARXML_VERSION_([0-9]+)/;
  my $arxmlVersion_s = $1;

  ##########################################################################################################
  #                                           BSWMD files
  ##########################################################################################################
  # Following information is needed in BSWMD files:
  # if calibration variables are requested:
  # - ApplicationDataTypes for the Calibration variables
  # - CompuMethods for the ApplicationDataTypes
  # - BswImplementation
  # - BswInternalBehavior with Calibration Variables
  # - DataTypeMapping of the ApplicationDataTypes to ImplementationDataTypes
  # In addition a BSWMD file for a BSW module with RTE interfaces contains the following:
  # - BswInternalBehavior with BswCalledEntitys
  # - SwcBswMappings
  # - BswImplementation
  # - ProvidedEntrysRefs
  # - BswModuleDependencys
  # - BswModuleEntrys
  # - CompuMethods for service function parameters
  # - ApplicationDataTypes for Service function parameters
  #
  # Unfortunately it's at the moment not possible to generate all the needed elements with the help of
  # rba_ArxmlGen, so some parts have to be provided in a static file.
  # Therefore will the following code be structured in a way that it can be in future changed to use
  # rba_ArxmlGen exclusively for ARXML file generation.
  #
  # rba_ArxmlGen is used here as a tool, so it's not intended to shift the forwarding of EcucValues to
  # rba_ArxmlGen in the "Forward" action of this Perl module.

  # Variables used to be filled with data for rba_ArxmlGen
  my @ApplDatatypes_a = ();
  my @ImplDatatypes_a = ();
  my @CompuMethods_a = ();
  my @Calibrations_a = ();
  my $displayFormat_s = "%9.0f";

  # If calibration variables are requested, the variables will be filled with the needed data
  my $calSupport_s= keys(%{$calibInfo_ph});
  if( $calSupport_s > 0 )
  {
    foreach my $nameDataSet_s (sort(keys( %{$calibInfo_ph}) ) )
    {
      # create a CompuMethod and a data type for each post build config set
      my $compuMethodName_s = $nameComponent_s . "_HWSigPathCompuMethod" . GetPostBuildVariantName($nameAction_s,
        $nameDataSet_s);
      my $dataTypeName_s = $nameComponent_s . "_HWSigPathType" . GetPostBuildVariantName($nameAction_s, $nameDataSet_s);

      my $calibVarPrefix_s = $nameComponent_s;
      my $calibVarSuffix_s = '_C';

      my @TextTableElements_a = ();
      foreach my $nameSignal_s (sort(keys ( %{$calibInfo_ph->{$nameDataSet_s}}) ) )
      {
        # create the text string for HW signal routing visible in A2L-File, which must be valid C Identifier.
        my $calibVarConnector_s = "HWSigPath_" . $calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Connector'};
        my $calibVarText_s;

        # create alternate text string for HW signal routing visible in A2L-File, which need not valid C Identifier.
        if (exists($calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Text'}))
        {
          $calibVarText_s = $calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Text'} . " (" . $calibVarConnector_s . ")";
        }
        else
        {
          $calibVarText_s = $calibVarConnector_s;
        }

        push @TextTableElements_a,
        {
          'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => $calibVarConnector_s },
          'rba_ArxmlGen_CompuMethodTEIntVal'       =>
            {'content' => $calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Value'} },
          'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
          'rba_ArxmlGen_CompuMethodTESymbol'       => {'content' => $calibVarConnector_s },
          'rba_ArxmlGen_CompuMethodTEText'         => {'content' => $calibVarText_s }
        };
      }

      push @CompuMethods_a,
      {
        'rba_ArxmlGen_CompuMethod__KEY'     => {'content' => $compuMethodName_s},
        'rba_ArxmlGen_CompuMethodCategory'  => {'content' => 'TextTable'},
        'rba_ArxmlGen_CompuMethodLongName'  =>
          {'content' => "CompuMethod used for calibration "
           . "parameters for signals in the post build data set " . $nameDataSet_s},
        'rba_ArxmlGen_CompuMethodTextEntry' => \@TextTableElements_a
      };

      push @ApplDatatypes_a,
      {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => $dataTypeName_s},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Application data type used for calibration parameters for "
          . "signals in the post build data set " . $nameDataSet_s},
        'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . $compuMethodName_s},
        'rba_ArxmlGen_ApplDataTypeImplRef'           =>
          {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
      };

      foreach my $nameSignal_s (sort(keys( %{$calibInfo_ph->{$nameDataSet_s}} ) ) )
      {
        push @Calibrations_a,
        {
          'rba_ArxmlGen_CalParam__KEY'              =>
            {'content' => $calibVarPrefix_s
            . GetPostBuildVariantName($nameAction_s, $nameDataSet_s) . "_" . $nameSignal_s . $calibVarSuffix_s},
          'rba_ArxmlGen_CalParamCategory'           => {'content' => 'Simple'},
          'rba_ArxmlGen_CalParamDispFormat'         => {'content' => $displayFormat_s},
          'rba_ArxmlGen_CalParamInitValue'          =>
            {'content' => $calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Value'} },
          'rba_ArxmlGen_CalParamLongName'           =>
            {'content' => "HW signal path for signal $nameSignal_s in the post build config set $nameDataSet_s"},
          'rba_ArxmlGen_CalParamAddrMethodRef'      =>
            {'content' => '/RB/RBA/Common/CentralElements/SwAddrMethods/CALIB'},
          'rba_ArxmlGen_CalParamApplDataTypeOwnRef' =>
            {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
            . $dataTypeName_s}
        };
      }
    }
  }

  # Apart from the calibration variables related CompuMethods we have additional ones, we also give to rba_ArxmlGen
  # Generate CompuMethod rba_IoSigDio_stDirection_tu8 (RTA-RTE will generate #defines for the elements)
  my @TextTableElementsDir_a = ();
  push @TextTableElementsDir_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IOSIGDIO_STDIRECTIONIN' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 0 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IOSIGDIO_STDIRECTIONIN' }
  };
  push @TextTableElementsDir_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IOSIGDIO_STDIRECTIONOUT' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IOSIGDIO_STDIRECTIONOUT' }
  };

  push @CompuMethods_a,
  {
    'rba_ArxmlGen_CompuMethod__KEY'     => {'content' => 'rba_IoSigDio_stDirection_tu8_CompuMethod'},
    'rba_ArxmlGen_CompuMethodCategory'  => {'content' => 'TextTable'},
    'rba_ArxmlGen_CompuMethodLongName'  => {'content' => "CompuMethod for the signal direction in/out"},
    'rba_ArxmlGen_CompuMethodTextEntry' => \@TextTableElementsDir_a
  };

  # Generate CompuMethod rba_IoSigDio_stSignal_tu8 (RTA-RTE will generate #defines for the elements)
  my @TextTableElementsStSig_a = ();
  push @TextTableElementsStSig_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IOSIGDIO_STIDLE' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 0 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IOSIGDIO_STIDLE' }
  };
  push @TextTableElementsStSig_a,
  {
    'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IOSIGDIO_STACTIVE' },
    'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
    'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IOSIGDIO_STACTIVE' }
  };

  push @CompuMethods_a,
  {
    'rba_ArxmlGen_CompuMethod__KEY'     => {'content' => 'rba_IoSigDio_stSignal_tu8_CompuMethod'},
    'rba_ArxmlGen_CompuMethodCategory'  => {'content' => 'TextTable'},
    'rba_ArxmlGen_CompuMethodLongName'  => {'content' => "CompuMethod for the signal status active/idle"},
    'rba_ArxmlGen_CompuMethodTextEntry' => \@TextTableElementsStSig_a
  };


  # specify ApplicationDataTypes for RTE interface functions for forwarding to rba_ArxmlGen
  push @ApplDatatypes_a,
      {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigDio_stSignal_appl_tu8'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents the state of a digital input/output signal."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigDio_stSignal_tu8_CompuMethod"},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigDio_stSignal_tu8"},
      };
  push @ApplDatatypes_a,
      {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigDio_idSignal_appl_tu16'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Dio signal identifier used for rba_IoSigDio services."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
          {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigDio_idSignal_tu16"},
      };
  push @ApplDatatypes_a,
      {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigDio_stDirection_appl_tu8'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents the direction of a digital input or output signal."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigDio_stDirection_tu8_CompuMethod"},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigDio_stDirection_tu8"},
      };

  # As we want some typedefs generated by the RTE generator, we have to map our ApplicationDataTypes
  # to own ImplementationDataTypes
  push @ImplDatatypes_a,
      {
        'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigDio_stSignal_tu8'},
        'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ImplDataTypeLongName'          =>
          {'content' => "Represents the state of a digital input/output signal."},
        'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
          {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
      };
  push @ImplDatatypes_a,
      {
        'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigDio_idSignal_tu16'},
        'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ImplDataTypeLongName'          =>
          {'content' => "Dio signal identifier used for rba_IoSigDio services."},
        'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
          {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
      };
  push @ImplDatatypes_a,
      {
        'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigDio_stDirection_tu8'},
        'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ImplDataTypeLongName'          =>
          {'content' => "Represents the direction of a digital input or output signal."},
        'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
          {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
      };


  # specify BswCalledEntity elements for rba_ArxmlGen
  my @dataCalledEntities_a      = ();
  my @dataBackgroundEvents_a    = ();
  my @dataTimingEvents_a        = ();
  my $dataOperations_pa = GetRteOperationsLookup();
  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {
    # Collect called entities
    if ( $dataOperation_ph->{'EntityType'} eq 'Called' )
    {
      push @dataCalledEntities_a,
      {
         'rba_ArxmlGen_ExecEntity__KEY'        => {'content' => $dataOperation_ph->{'EntityName'}},
         'rba_ArxmlGen_ExecEntityCategory'     => {'content' => 'Called'},
         'rba_ArxmlGen_ExecEntityImplEntryRef' => {'content' => "/RB/RBA/rba_IoSigDio/BswModuleEntrys/" . $dataOperation_ph->{'EntryName'}}
      };
    }
  }


  # Push to ArxmlGen to generate a BSWMD file named <moduleName>_Cfg_BSWMD.arxml
  # This will also create a BswImplementation element and DataTypeMappingSets in the file
  my $arxmlGenFileVersion_s = "";
  if($arxmlVersion_s eq "402")
  {
    $arxmlGenFileVersion_s = "4.0.2";
  }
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
        'rba_ArxmlGen_CompId'               => {'content' => $moduleId_s},
        'rba_ArxmlGen_CompIsConfigurable'   => {'content' => 'true'},
        'rba_ArxmlGen_CompIsStandardized'   => {'content' => 'false'},
        'rba_ArxmlGen_CompIsStandalone'     => {'content' => 'false'},
        'rba_ArxmlGen_CompLongName'         => {'content' => $componentLongName_s},
        'rba_ArxmlGen_CompVersionAr'        => {'content' => $arxmlGenFileVersion_s},
        'rba_ArxmlGen_CompVersionSw'        =>
          {'content' => RBA_IOSIGDIO_SW_MAJOR_VERSION . "." . RBA_IOSIGDIO_SW_MINOR_VERSION
          . "." . RBA_IOSIGDIO_SW_PATCH_VERSION},
        'rba_ArxmlGen_CompSwcBswMappingRef' =>  {'content' => '/RB/RBA/rba_IoSigDio/SwcBswMappings/rba_IoSigDio'},
        'rba_ArxmlGen_ApplDataType'         => \@ApplDatatypes_a,
        'rba_ArxmlGen_ImplDataType'         => \@ImplDatatypes_a,
        'rba_ArxmlGen_CalParam'             => \@Calibrations_a,
        'rba_ArxmlGen_CompuMethod'          => \@CompuMethods_a,
        'rba_ArxmlGen_ExecEntity'           => \@dataCalledEntities_a
      },
    },
    '/RB/RBA/rba_ArxmlGen/EcucModuleDefs'
  );


  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigDio_Static_BSWMD.xt';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigDio', $dirSource_s . $nameTemplateFile_s);
  # No change of the contents of the xt is intended here.
  # Write the contents of the template to the output file
  my $nameGenFile_s = 'rba_IoSigDio_Static_BSWMD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);


  # Summary of the contents of the BSWMD files
  # - rba_IoSigDio_Cfg_BSWMD.arxml (generated by rba_ArxmlGen)
  #    - ApplicationDataTypes for the Calibration variables
  #    - BswImplementation including SwcBswMappingReference
  #    - BswInternalBehavior with Calibration Variables
  #    - DataTypeMapping of the ApplicationDataTypes to ImplementationDataTypes
  #    - ApplicationDataTypes for the RTE interface functions
  #    - CompuMethods for the ApplicationDataTypes
  #    - SwcBswMapping
  #    - BswCalledEntitys
  # - rba_IoSigDio_Static_BSWMD.arxml (static content based on our template file)
  #    - ProvidedEntrysRefs
  #    - BswModuleDependencys
  #    - BswModuleEntrys


  ##########################################################################################################
  #                                             SWCD file
  ##########################################################################################################
  # Following information is needed in the SWCD file:
  # - ClientServerInterfaces with description of operations and errors
  # - SwcImplementation
  # - Ports
  # - Events
  # - PortApiOptions with PortDefinedArgumentValues
  #   - RunnableEntitys
  # Unfortunately it's at the moment not possible to generate the needed elements with the help of
  # rba_ArxmlGen, so the SWCD file has to be generated with own Perl library functions.

  my $nameInterface_s        = $nameComponent_s . '_Service';

  # Generate the header of the file
  my %arxmlContextSwcd_h;
  rba_IoSigDio_Arxml_Ext::ArxmlFileBegin( \%arxmlContextSwcd_h, $nameAction_s, $arxmlVersion_s );
  rba_IoSigDio_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );
  rba_IoSigDio_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'RB' );
  rba_IoSigDio_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );
  rba_IoSigDio_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'RBA' );
  rba_IoSigDio_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );
  rba_IoSigDio_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, $nameComponent_s );
  rba_IoSigDio_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );

  # Generate the client/server interfaces
  rba_IoSigDio_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'PortInterfaces' );
  rba_IoSigDio_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'ELEMENTS' );

  rba_IoSigDio_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'CLIENT-SERVER-INTERFACE' );
  rba_IoSigDio_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'SHORT-NAME', $nameInterface_s );
  rba_IoSigDio_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'IS-SERVICE', 'true' );
  rba_IoSigDio_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'OPERATIONS' );
  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {
    if ( $dataOperation_ph->{'Interface'} eq 'Service' )
    {
      rba_IoSigDio_Arxml_Ext::ArxmlClientServerOperation( \%arxmlContextSwcd_h, $nameInterface_s, $dataOperation_ph );
    }
  }
  rba_IoSigDio_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'OPERATIONS' );
  rba_IoSigDio_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'POSSIBLE-ERRORS' );
  rba_IoSigDio_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'APPLICATION-ERROR' );
  rba_IoSigDio_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'SHORT-NAME', 'E_NOT_OK' );
  rba_IoSigDio_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'ERROR-CODE', '1' );
  rba_IoSigDio_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'APPLICATION-ERROR' );
  rba_IoSigDio_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'POSSIBLE-ERRORS' );
  rba_IoSigDio_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'CLIENT-SERVER-INTERFACE' );

  rba_IoSigDio_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'ELEMENTS' );
  rba_IoSigDio_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'PortInterfaces' );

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
  my @dataOperationInvokedEvents_a      = ();
  my @dataPortApiOptions_a              = ();
  my @dataSynchronousServerCallPoints_a = ();

  # create module specific ports
  foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'SignalId'} } ) ) )
  {
    my $idSignal_s = $ecucSignals_ph->{'SignalId'}->{$nameSignal_s};
    push @dataPPorts_a,
    {
      'ShortName' => $nameSignal_s,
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
        my $nameOperationInvokedEvent_s = "OIE_" . $dataOperation_ph->{'EventPrefix'} . '_' . $nameSignal_s;
        push @dataOperationInvokedEvents_a,
        {
          'ShortName'          => $nameOperationInvokedEvent_s,
          'OperationInterface' => $nameInterface_s,
          'OperationName'      => $dataOperation_ph->{'ShortName'},
          'InvokedOnPPort'     => $nameSignal_s,
          'StartRunnable'      => $dataOperation_ph->{'ShortName'}
        };
      }
    }
    push @dataPortApiOptions_a,
    {
      'ShortName' => 'PDA_' . $nameSignal_s,
      'PPort'     => $nameSignal_s,
      'Type'      => 'rba_IoSigDio_idSignal_tu16',
      'Value'     => $idSignal_s
    };
  }
  rba_IoSigDio_Arxml_Ext::ArxmlServiceComponentType(
    \%arxmlContextSwcd_h,
    {
      'ShortName'           => $nameComponent_s,
      'PPorts'              => \@dataPPorts_a,
      'RPorts'              => \@dataRPorts_a,
      'InternalBehavior'    => {
        'ShortName'             => 'SwcInternalBehavior',
        'DataTypeMappingSetRef' => '/RB/RBA/rba_IoSigDio/DataTypeMappingSets/DataTypeMappingSet',
        'Events'                => { 'OperationInvoked' => \@dataOperationInvokedEvents_a },
        'PortApiOptions'        => \@dataPortApiOptions_a,
        'Runnables'             => \@dataRunnables_a
      }
    }
  );

  # Generate the component implementation section
  rba_IoSigDio_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'SwcImplementations' );
  rba_IoSigDio_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'ELEMENTS' );
  rba_IoSigDio_Arxml_Ext::ArxmlSwcImplementation(
    \%arxmlContextSwcd_h,
    {
      'ShortName'        => $nameComponent_s,
      'Component'        => $nameComponent_s,
      'InternalBehavior' => 'SwcInternalBehavior',
      'SwcBswMappingRef' => '/RB/RBA/' . $nameComponent_s . '/SwcBswMappings/' . $nameComponent_s
    }
  );
  rba_IoSigDio_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'ELEMENTS' );
  rba_IoSigDio_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'SwcImplementations' );

  # Generate the footer of the file and write the file contents to the output file
  rba_IoSigDio_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigDio_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, $nameComponent_s );
  rba_IoSigDio_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigDio_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'RBA' );
  rba_IoSigDio_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigDio_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'RB' );
  rba_IoSigDio_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigDio_Arxml_Ext::ArxmlFileEnd( \%arxmlContextSwcd_h, $nameComponent_s . '_Cfg_SWCD.arxml', $dirDestination_s );
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) device information [IN]
# $_[4]: Reference to (already prepared) signal information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgC
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $ecucDevices_ph   = $_[3];
    my $ecucSignals_ph   = $_[4];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigDio_Cfg.ct';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigDio', $dirSource_s . $nameTemplateFile_s);

    # Fill out the RBA_IOSIGDIO_CFG_DEVICE_INCLUDES section
    my $codeDeviceIncludes_s = '';
    foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
    {
        my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigDio_DeviceHeader'};
        my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigDio_DeviceCompName'};
        $codeDeviceIncludes_s .= "#include \"$ecucDeviceHeader_s\"\n";
        $codeDeviceIncludes_s .= "#if (!defined(" . uc($ecucDeviceCompName_s) .
                                 "_AR_RELEASE_MAJOR_VERSION) || (" . uc($ecucDeviceCompName_s) .
                                 "_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION))\n";
        $codeDeviceIncludes_s .= "# error \"AUTOSAR major version undefined or mismatched\"\n";
        $codeDeviceIncludes_s .= "#endif\n";
        $codeDeviceIncludes_s .= "#if (!defined(" . uc($ecucDeviceCompName_s) .
                                 "_AR_RELEASE_MINOR_VERSION) || (" . uc($ecucDeviceCompName_s) .
                                 "_AR_RELEASE_MINOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION))\n";
        $codeDeviceIncludes_s .= "# error \"AUTOSAR minor version undefined or mismatched\"\n";
        $codeDeviceIncludes_s .= "#endif\n";
        $codeDeviceIncludes_s .= "\n";
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

    # Fill out the RBA_IOSIGDIO_CFG_DEVICE_LIST section
    my $codeDeviceList_s = '';
    my $numDevices_s = keys(%{$ecucDevices_ph});
    $codeDeviceList_s .= "const rba_IoSigDio_DeviceInterface_tst ".
                         "* const rba_IoSigDio_Cfg_DeviceInterfaces_acpcst[$numDevices_s] =\n";
    $codeDeviceList_s .= "{\n";
    foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
    {
        my $ecucDeviceDescName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigDio_DeviceDescName'};
        $codeDeviceList_s .= "    &$ecucDeviceDescName_s,\n";
    }
    $codeDeviceList_s =~ s/,$//; # Delete last comma
    $codeDeviceList_s .= "};";
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_DEVICE_LIST\/>/$codeDeviceList_s/;

    # Fill out the RBA_IOSIGDIO_CFG_ADCSIGNAL_NAMES section
    my $codeSignalNameDefines_s = '';
    my $numSignalAdc_s = keys(%{$ecucSignals_ph->{'SignalAdcId'}});

    # Check for existence of signal configuration
    if ( $numSignalAdc_s > 0)
    {
        $codeSignalNameDefines_s .= "const rba_IoSigDio_idSignal_tu16 ".
                                    "rba_IoSigDio_DioOverAdc_ConfigSet_acst[$numSignalAdc_s] =\n";
        $codeSignalNameDefines_s .= "{\n";
        foreach my $SignalAdcId_s (sort(keys(%{$ecucSignals_ph->{'SignalAdcId'}})))
        {
            $codeSignalNameDefines_s .= "    rba_IoSigAdcConf_rba_IoSigAdc_Signal_".$SignalAdcId_s.",\n";
        }
        $codeSignalNameDefines_s =~ s/,$//; # Delete last comma
        $codeSignalNameDefines_s .= "};";
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_ADCSIGNAL_NAMES\/>/$codeSignalNameDefines_s/;


    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigDio_Cfg.c';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgH: Generates the pre-compile time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) general configuration [IN]
# $_[4]: Reference to (already prepared) device information [IN]
# $_[5]: Reference to (already prepared) signal information [IN]
# $_[6]: Reference to (already prepared) calibration support information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $ecucGeneral_ph   = $_[3];
    my $ecucDevices_ph   = $_[4];
    my $ecucSignals_ph   = $_[5];
    my $calibInfo_ph     = $_[6];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigDio_Cfg.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigDio', $dirSource_s . $nameTemplateFile_s);

    # Fill out the RBA_IOSIGDIO_SW_VERSIONS section
    my $swVersions_s = CreateDefine('RBA_IOSIGDIO_SW_MAJOR_VERSION', RBA_IOSIGDIO_SW_MAJOR_VERSION);
    $swVersions_s .= CreateDefine('RBA_IOSIGDIO_SW_MINOR_VERSION', RBA_IOSIGDIO_SW_MINOR_VERSION);
    $swVersions_s .= CreateDefine('RBA_IOSIGDIO_SW_PATCH_VERSION', RBA_IOSIGDIO_SW_PATCH_VERSION);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_SW_VERSIONS\/>\n/$swVersions_s/;

    # Fill out the RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT setting
    my $ecucDevErrorDetect_s = ($ecucGeneral_ph->{'rba_IoSigDio_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF';
    $ecucDevErrorDetect_s = CreateDefine('RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT',$ecucDevErrorDetect_s);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_DEV_ERROR_DETECT\/>\n/$ecucDevErrorDetect_s/;

    # Fill out the RBA_IOSIGDIO_CFG_VERSION_INFO_API setting
    my $ecucVersionInfoApi_s = ($ecucGeneral_ph->{'rba_IoSigDio_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF';
    $ecucVersionInfoApi_s = CreateDefine('RBA_IOSIGDIO_CFG_VERSION_INFO_API',$ecucVersionInfoApi_s);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_VERSION_INFO_API\/>\n/$ecucVersionInfoApi_s/;

    # Fill out the RBA_IOSIGDIO_CFG_CALIBRATION_SUPPORT setting
    my $ecucCalibrationSupport_s = "STD_OFF";
    my $calSupport_s= keys(%{$calibInfo_ph});
    if( $calSupport_s > 0 )
    {
        $ecucCalibrationSupport_s = "STD_ON";
    }
    $ecucCalibrationSupport_s = CreateDefine('RBA_IOSIGDIO_CFG_CALIBRATION_SUPPORT', $ecucCalibrationSupport_s);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_CALIBRATION_SUPPORT\/>\n/$ecucCalibrationSupport_s/;

    # Fill out the RBA_IOSIGDIO_CFG_DEVICE_TYPES section
    my $codeDeviceTypeDefines_s = '';
    my $numDeviceTypeDefines_s  = 0;
    foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
    {
        my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigDio_DeviceCompName'};
        $codeDeviceTypeDefines_s .= CreateDefine("RBA_IOSIGDIO_CFG_DEVICE_TYPE_".uc($nameDevice_s),
                                    $numDeviceTypeDefines_s." // Device driver name: $ecucDeviceCompName_s");
        $numDeviceTypeDefines_s += 1;
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_DEVICE_TYPES\/>\n/$codeDeviceTypeDefines_s/;

    # Fill out the RBA_IOSIGDIO_CFG_NUM_SIGNALS setting
    my $numSignals_s = keys(%{$ecucSignals_ph->{'SignalNames'}});
    $numSignals_s = CreateDefine('RBA_IOSIGDIO_CFG_NUM_SIGNALS',$numSignals_s);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_NUM_SIGNALS\/>\n/$numSignals_s/;

    # Fill out the RBA_IOSIGDIO_CFG_SIGNAL_NAMES section
    my $codeSignalNameDefines_s = '';
    foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'SignalNames'}})))
    {
        my $nameSignalCustSpec_s   = $ecucSignals_ph->{'SignalNames'}->{$nameSignal_s}; # Get customer-specific name
        my $numSignalNameDefines_s = $ecucSignals_ph->{'SignalId'}->{$nameSignal_s};    # Get signal identifier
        $codeSignalNameDefines_s .= CreateDefine("rba_IoSigDioConf_rba_IoSigDio_Signal_".$nameSignal_s,
                                    $numSignalNameDefines_s.(($nameSignalCustSpec_s eq $nameSignal_s) ?
                                    "" : " // Customer-specific name: $nameSignalCustSpec_s"));
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_SIGNAL_NAMES\/>\n/$codeSignalNameDefines_s/;

    # Fill out the RBA_IOSIGDIO_CFG_ADCSIGNAL_THRESHOLDS setting
    my $ecucThresholdAdcActive_s = $ecucGeneral_ph->{'rba_IoSigDio_ThresholdAdcActive'};
    my $ecucThresholdDefines_s  = CreateDefine('RBA_IOSIGDIO_DIOOVERADC_THRESHOLD_ACTIVE',$ecucThresholdAdcActive_s);
    my $ecucThresholdAdcIdle_s   = $ecucGeneral_ph->{'rba_IoSigDio_ThresholdAdcIdle'};
    $ecucThresholdDefines_s .= CreateDefine('RBA_IOSIGDIO_DIOOVERADC_THRESHOLD_IDLE',$ecucThresholdAdcIdle_s);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_ADCSIGNAL_THRESHOLDS\/>\n/$ecucThresholdDefines_s/;

    # Fill out the RBA_IOSIGDIO_CFG_NUM_ADCSIGNALS setting
    my $numSignalAdc_s = keys(%{$ecucSignals_ph->{'SignalAdcId'}});
    $numSignalAdc_s = CreateDefine('RBA_IOSIGDIO_DIOOVERADC_CFG_NUM_SIGNALS',$numSignalAdc_s);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_NUM_ADCSIGNALS\/>\n/$numSignalAdc_s/;

    # Fill out the RBA_IOSIGDIO_CFG_ADCSIGNAL_NAMES section
    $codeSignalNameDefines_s = '';
    foreach my $nameSignalAdc_s (sort(keys(%{$ecucSignals_ph->{'SignalAdcId'}})))
    {
        my $numSignalNameDefines_s = $ecucSignals_ph->{'SignalAdcId'}->{$nameSignalAdc_s}; # Get ADC signal identifier
        $codeSignalNameDefines_s .= CreateDefine("rba_IoSigDioConf_rba_IoSigDio_DioOverAdc_Signal_".$nameSignalAdc_s,
                                    $numSignalNameDefines_s);
    }
    if (keys(%{$ecucSignals_ph->{'SignalAdcId'}}) == 0)
    {
        $codeSignalNameDefines_s = "// There is no DioOverAdc signal configured\n";
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_ADCSIGNAL_NAMES\/>\n/$codeSignalNameDefines_s/;


    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigDio_Cfg.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#---------------------------------------------------------------------------------------------------
# GenerateEmptyFiles: Generates empty template files
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Destination directory for the generated header files [IN]
# $_[2]: Destination directory for the generated source files [IN]
# $_[3]: Destination directory for the generated arxml files [IN]
# $_[4]: Source directory of template files [IN]
#---------------------------------------------------------------------------------------------------

sub GenerateEmptyFiles
{

  # Store supplied information
  my $nameAction_s            = $_[0];
  my $dirDestinationHeader_s  = $_[1];
  my $dirDestinationSources_s = $_[2];
  my $dirDestinationArxml_s   = $_[3];
  my $dirSource_s             = $_[4];

  # Create empty file rba_IoSigDio_PBcfg.c
  my $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  my $nameGenFile_s     = 'rba_IoSigDio_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationSources_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoSigDio_PBcfg.h
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoSigDio_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationHeader_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoSigDio_Cfg.c
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoSigDio_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationSources_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoSigDio_Cfg.h
  $contentsGenFile_s = "#ifndef RBA_IOSIGDIO_CFG_H\n#define RBA_IOSIGDIO_CFG_H\n";
  $contentsGenFile_s .= CreateDefine( 'RBA_IOSIGDIO_CFG_MODULE_ACTIVE', 'STD_OFF' );
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s = 'rba_IoSigDio_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationHeader_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoSigDio_Cfg_Cal.c
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoSigDio_Cfg_Cal.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationSources_s . $nameGenFile_s, $contentsGenFile_s );

  # Minimum content for empty SWCD or BSWMD arxml files
  # This content is needed as minimum to prevent errors with the RTE generator
  my $arxmlMinContent_s = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    . "<AUTOSAR xmlns='http://autosar.org/schema/r4.0' "
    . "xmlns:xsi='http://www.w3.org/2001/XMLSchema-instance' "
    . "xsi:schemaLocation='http://autosar.org/schema/r4.0 autosar_4-0-2.xsd'>\n"
    . "</AUTOSAR>\n";

  # Create file rba_IoSigDio_Static_BSWMD.arxml
  $contentsGenFile_s = $arxmlMinContent_s;
  $nameGenFile_s     = 'rba_IoSigDio_Static_BSWMD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationArxml_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoSigDio_Cfg_SWCD.arxml
  $contentsGenFile_s = $arxmlMinContent_s;
  $nameGenFile_s     = 'rba_IoSigDio_Cfg_SWCD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationArxml_s . $nameGenFile_s, $contentsGenFile_s );

}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgC: Generates the post-build time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) device information [IN]
# $_[4]: Reference to (already prepared) signal information [IN]
# $_[5]: Reference to (already prepared) assignment list [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GeneratePBcfgC
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $ecucDevices_ph   = $_[3];
    my $ecucSignals_ph   = $_[4];
    my $ecucAssList_ph   = $_[5];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigDio_PBcfg.ct';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigDio', $dirSource_s . $nameTemplateFile_s);

    # Fill out the RBA_IOSIGDIO_CFG_DEVICE_INCLUDES section
    my $codeDeviceIncludes_s = '';
    foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
    {
        my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigDio_DeviceHeader'};
        my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigDio_DeviceCompName'};
        $codeDeviceIncludes_s .= "#include \"$ecucDeviceHeader_s\"\n";
        $codeDeviceIncludes_s .= "#if (!defined(" . uc($ecucDeviceCompName_s) .
                                 "_AR_RELEASE_MAJOR_VERSION) || (" . uc($ecucDeviceCompName_s) .
                                 "_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MAJOR_VERSION))\n";
        $codeDeviceIncludes_s .= "# error \"AUTOSAR major version undefined or mismatched\"\n";
        $codeDeviceIncludes_s .= "#endif\n";
        $codeDeviceIncludes_s .= "#if (!defined(" . uc($ecucDeviceCompName_s) .
                                 "_AR_RELEASE_MINOR_VERSION) || (" . uc($ecucDeviceCompName_s) .
                                 "_AR_RELEASE_MINOR_VERSION != RBA_IOSIGDIO_AR_RELEASE_MINOR_VERSION))\n";
        $codeDeviceIncludes_s .= "# error \"AUTOSAR minor version undefined or mismatched\"\n";
        $codeDeviceIncludes_s .= "#endif\n";
        $codeDeviceIncludes_s .= "\n";
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

    # Fill out the RBA_IOSIGDIO_ID_PBCFG_DATASETS section
    my $datasetId_s = '';
    my $datasetIdValue_s = 0;
    foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
    {
        # Create a PB data set index
        $datasetId_s .= "// Index of data set \"$nameDataSet_s\"\n";
        $datasetId_s .= "const rba_IoSigDio_ConfigType ".$nameDataSet_s." = ".$datasetIdValue_s.";\n";

        $datasetIdValue_s = $datasetIdValue_s + 1;
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

    # Fill out the RBA_IOSIGDIO_CFG_SIGNAL_LISTS section
    my $codeSignalLists_s = '';
    my $numSignals_s = keys(%{$ecucSignals_ph->{'SignalNames'}});

    # Check for existence of signal configuration
    if ( $numSignals_s > 0)
    {
        foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
        {
          # Create an array of descriptors for unique PB data sets, only
          if ( $nameDataSet_s eq $ecucAssList_ph->{$nameDataSet_s} )
          {
            $codeSignalLists_s .= "// Array of descriptors of all signals used in data set \"$nameDataSet_s\"\n";
            $codeSignalLists_s .= "static const rba_IoSigDio_SignalConfig_tst " .
                                  $nameDataSet_s . "SignalDescs_acst[RBA_IOSIGDIO_CFG_NUM_SIGNALS] =\n";
            $codeSignalLists_s .= "{\n";
            foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}})))
            {
                my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
                my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigDio_1ConnectedTo'};
                # Only first connection is relevant (parallel connections are handled on lower layers)
                my $ecucSignalDeviceType_s = GetDeviceType($nameAction_s, $ecucSignalConnectedTo_pa->[0]);
                my $ecucDeviceCompName_s =  $ecucDevices_ph->{$ecucSignalDeviceType_s}->{'rba_IoSigDio_DeviceCompName'};
                my $ecucSignalInvert_s       = ($ecucSignal_ph->{'rba_IoSigDio_1Invert'} != 0) ? 'TRUE' : 'FALSE';
                $codeSignalLists_s .= "    {\n";
                $codeSignalLists_s .= "        // Signal \"$nameSignal_s\"\n";
                # The Device ADC is reserved for usecase of digital input over ADC
                if ($ecucSignalDeviceType_s eq 'ADC')
                {
                    $codeSignalLists_s .= "        rba_IoSigDioConf_rba_IoSigDio_DioOverAdc_Signal_" .
                                          $nameSignal_s . ",\n";
                }
                else
                {
                    $codeSignalLists_s .= "        " . $ecucDeviceCompName_s .
                                          "Conf_" . $ecucDeviceCompName_s . "_SignalDio_" . $nameSignal_s . ",\n";
                }
                $codeSignalLists_s .= "        RBA_IOSIGDIO_CFG_DEVICE_TYPE_" . uc($ecucSignalDeviceType_s) . ",\n";
                $codeSignalLists_s .= "        $ecucSignalInvert_s\n";
                $codeSignalLists_s .= "    },\n";
            }
            $codeSignalLists_s =~ s/,$//; # Delete last comma
            $codeSignalLists_s .= "};\n";
          }
        }
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_SIGNAL_LISTS\/>/$codeSignalLists_s/;

    # Fill out the RBA_IOSIGDIO_PBCFG_DATASETS section
    my $codeDataSets_s = '';
    $codeDataSets_s .= "// Array with all configured post build data sets\n";
    $codeDataSets_s .= "const rba_IoSigDio_PbConfig_tst rba_IoSigDio_PbConfigTable_ast[RBA_IOSIGDIO_NUM_CONFIGSETS] =\n";
    $codeDataSets_s .= "{\n";
    foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
    {
        $codeDataSets_s .= "    {\n";
        # Check for existence of signal configuration
        if ( $numSignals_s > 0)
        {
            # Add unique PB data sets to the array, only
            $codeDataSets_s .= "        ".$ecucAssList_ph->{$nameDataSet_s}."SignalDescs_acst\n";
        }
        else
        {
            # Create Nullpointer to avoid declaration of array with size zero
            $codeDataSets_s .= "        NULL_PTR\n";
        }
        $codeDataSets_s .= "    },\n";
    }
    $codeDataSets_s =~ s/,$//; # Delete last comma
    $codeDataSets_s .= "};\n";
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_PBCFG_DATASETS\/>/$codeDataSets_s/;

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigDio_PBcfg.c';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgH: Generates the post-build time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) signal information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GeneratePBcfgH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $ecucSignals_ph   = $_[3];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigDio_PBcfg.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigDio', $dirSource_s . $nameTemplateFile_s);

    # Fill out the RBA_IOSIGDIO_NUM_PBCFG_DATASETS section
    my $numDataSets_s = keys(%{$ecucSignals_ph->{'DataSetsSignals'}});
    my $numDataSetsDefine_s = CreateDefine('RBA_IOSIGDIO_NUM_CONFIGSETS',$numDataSets_s);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_NUM_PBCFG_DATASETS\/>\n/$numDataSetsDefine_s/;

    # Fill out the RBA_IOSIGDIO_NEWID_PBCFG_DATASETS and RBA_IOSIGDIO_ID_PBCFG_DATASETS sections
    my $datasetId_s = '';
    my $datasetNewId_s = '';
    my $nameVariant_s;
    foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
    {
        $datasetId_s .= "extern const rba_IoSigDio_ConfigType " . $nameDataSet_s . ";\n";

        if ($numDataSets_s > 1)
        {
            $nameVariant_s = GetPostBuildVariantName($nameAction_s, $nameDataSet_s);
        }
        else
        {
            $nameVariant_s = '';
        }
        $datasetNewId_s .= CreateDefine('rba_IoSigDio_Config'.$nameVariant_s, $nameDataSet_s);
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_NEWID_PBCFG_DATASETS\/>\n/$datasetNewId_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

    # Fill out the RBA_IOSIGDIO_PBCFG_DATASETS section
    my $datasetTable_s = '';
    $datasetTable_s = "extern const rba_IoSigDio_PbConfig_tst rba_IoSigDio_PbConfigTable_ast[RBA_IOSIGDIO_NUM_CONFIGSETS];\n";
    $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_PBCFG_DATASETS\/>\n/$datasetTable_s/;

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigDio_PBcfg.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgCalibC: Generates code for evaluation of calibration variables
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) calibration information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgCalC
{
  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $calInfo_ph       = $_[3];

  my $compName_s = "rba_IoSigDio";
  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigDio_Cfg_Cal.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigDio', $dirSource_s . $nameTemplateFile_s);

  my $code_s = "";
  my $calSupport_s = keys(%{$calInfo_ph});
  if( $calSupport_s > 0)
  {
    my $loopCntr_s = 0;
    foreach my $nameDataSet_s (sort(keys( %{$calInfo_ph}) ) )
    {
      if( $loopCntr_s == 0 )
      {
        $code_s .= "        if( rba_IoSigDio_Prv_idxPbConfig_u8 == " . $nameDataSet_s . " )\n";
      }
      else
      {
        $code_s .= "        else if( rba_IoSigDio_Prv_idxPbConfig_u8 == " . $nameDataSet_s . " )\n";
      }
      $code_s .= "        {\n";
      $code_s .= "            switch( idAswSignal_u16 )\n";
      $code_s .= "            {\n";

      foreach my $nameSignal_s (sort(keys( %{$calInfo_ph->{$nameDataSet_s}} ) ) )
      {
        $code_s .= "                case( " . $calInfo_ph->{$nameDataSet_s}->{$nameSignal_s}->{'Value'} . "U ): // "
          . "function is called for signal " . $nameSignal_s . "\n";
        $code_s .= "                    idCalSignal_u16 = SchM_CData_" . $compName_s . "_" . $compName_s;
        $code_s .= GetPostBuildVariantName($nameAction_s, $nameDataSet_s) . "_" . $nameSignal_s;
        $code_s .= "_C();\n";
        $code_s .= "                    break;\n";
      }

      $code_s .= "                default:\n";
      $code_s .= "                    // invalid signal id or no calibration variable configured for this signal id,\n";
      $code_s .= "                    // so return the signal id 1:1 to the service function\n";
      $code_s .= "                    break;\n";

      $code_s .= "            }\n";
      $code_s .= "        }\n";

      $loopCntr_s++;
    }
    $code_s .= "        else\n";
    $code_s .= "        {\n";
    $code_s .= "            // no post build initialisation performed up to now, return the signal id 1:1\n";
    $code_s .= "            // and let the service function handle this\n";
    $code_s .= "        }\n";
  }
  else
  {
    # No change of content of template file, calibration support is disabled
  }

  $contentsGenFile_s =~ s/<\/RBA_IOSIGDIO_CFG_CALVAR_EVAL\/>\n/$code_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigDio_Cfg_Cal.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}


#----------------------------------------------------------------------------------------------------------------------
# GetRteOperationsLookup: Returns a list of rba_IoSigDio operations and their properties (as a reference to an array)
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
      'ShortName' => 'Get',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'stSignal_pu8',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigDio_stSignal_appl_tu8',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GET',
      'EntryName'   => 'rba_IoSigDio_Get',
      'EntityName'  => 'Get',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigDio_Get'
    },
    {
      'ShortName' => 'Set',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'stSignal_u8',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigDio_stSignal_appl_tu8',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'SET',
      'EntryName'   => 'rba_IoSigDio_Set',
      'EntityName'  => 'Set',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigDio_Set'
    },
    {
      'ShortName'   => 'SwitchOff',
      'Interface'   => 'Service',
      'Arguments'   => [],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'SWITCHOFF',
      'EntryName'   => 'rba_IoSigDio_SwitchOff',
      'EntityName'  => 'SwitchOff',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigDio_SwitchOff'
    },
    {
      'ShortName' => 'SetDir',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'stDirection_u8',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigDio_stDirection_appl_tu8',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'SETDIR',
      'EntryName'   => 'rba_IoSigDio_SetDir',
      'EntityName'  => 'SetDir',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigDio_SetDir'
    }
  );
  return \@dataOperations_a;
}

#----------------------------------------------------------------------------------------------------------------------
# GetCalibrationInfo: Parses the validated hashes for calibration information and stores them
#                     in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the signal configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetCalibrationInfo
{
  my $nameAction_s   = $_[0];
  my $ecucSignals_ph = $_[1];

  # generate hash to store calibration info
  my %calibInfo_h = ();
  foreach my $nameDataSet_s (sort(keys( %{$ecucSignals_ph->{'DataSetsSignals'} }) ) )
  {
    foreach my $signalName_s (sort(keys (%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} })))
    {
      my $ecucSig_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$signalName_s};

      if( $ecucSig_ph->{'rba_IoSigDio_Calibratable'} == 1 )
      {
        # the routing for this signal shall be calibratable, so we evaluate the connector string
        my @connectors_a = @{$ecucSig_ph->{'rba_IoSigDio_1ConnectedTo'}};
        my $connectorList_s = '';
        foreach my $connector_s (@connectors_a)
        {
          $connectorList_s = $connectorList_s . $connector_s . "_";
        }
        $connectorList_s =~ s/_$//;

        $calibInfo_h{$nameDataSet_s}{$signalName_s}{'Connector'} = $connectorList_s;
        # store the signal id in the hash, it will be used as initial value for the calibration variable
        $calibInfo_h{$nameDataSet_s}{$signalName_s}{'Value'} = $ecucSignals_ph->{'SignalId'}->{$signalName_s};

        # store alternate text to calib hash
        if (exists($ecucSig_ph->{'rba_IoSigDio_CalibAlterText'}))
        {
          $calibInfo_h{$nameDataSet_s}{$signalName_s}{'Text'} = $ecucSig_ph->{'rba_IoSigDio_CalibAlterText'};
        }
      }
    }
  }
  return %calibInfo_h;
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

    # Get the ECUC values
    if (!defined($ecuc_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
    }

    # Get device information from ECUC values and store them in normalized form
    my $ecucDevice_pa = $ecuc_ph->{'rba_IoSigDio_Device'};

    %result_h = GetHashFromKeyedArray($nameAction_s, $ecucDevice_pa, 'rba_IoSigDio_Device', 'rba_IoSigDio_Device__KEY');
    my $numDevices_s = keys(%result_h);
    if ($numDevices_s < 1)
    {
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "At least one device must be defined in the ECU configuration parameters!");
    }
    foreach my $nameDevice_s (sort(keys(%result_h)))
    {
        # Note: One device driver SW component may support more than one device type. Typical situations for
        # this scenario are second-source chips with different names but (almost) identical functionality, e.g.
        # Cj950 and R2S2. This is supported by allowing the device drivers to register more than one device.
        my $ecucDevice_ph = $result_h{$nameDevice_s};
        my %resultDevice_h;

        # Validate device short name
        if ((length($nameDevice_s) == 0) || ($nameDevice_s =~ /[^A-Za-z0-9_]/))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "The device name \"$nameDevice_s\" contains invalid characters or is empty!");
        }

        # Validate and store device driver's component name
        my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoSigDio_DeviceCompName'};
        if (!defined($ecucDeviceCompName_ph))
        {
            conf_process::Exit("ERROR ($nameAction_s): No driver component name found for device \"$nameDevice_s\"!");
        }
        my $ecucDeviceCompName_s = $ecucDeviceCompName_ph->{'content'};
        if ((length($ecucDeviceCompName_s) == 0) || ($ecucDeviceCompName_s !~ /[A-Za-z][A-Za-z0-9_]*/))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "The driver component name for device \"$nameDevice_s\" ".
                               "contains invalid characters or is empty!");
        }
        $resultDevice_h{'rba_IoSigDio_DeviceCompName'} = $ecucDeviceCompName_s;

        # Validate and store device descriptor name
        my $ecucDeviceDescName_ph = $ecucDevice_ph->{'rba_IoSigDio_DeviceDescName'};
        if (!defined($ecucDeviceDescName_ph))
        {
            conf_process::Exit("ERROR ($nameAction_s): No descriptor name found for device \"$nameDevice_s\"!");
        }
        my $ecucDeviceDescName_s = $ecucDeviceDescName_ph->{'content'};
        if (length($ecucDeviceDescName_s) == 0)
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "The descriptor name for device \"$nameDevice_s\" ".
                               "contains invalid characters or is empty!");
        }
        $resultDevice_h{'rba_IoSigDio_DeviceDescName'} = $ecucDeviceDescName_s;

        # Validate and store device header file name
        my $ecucDeviceHeader_ph = $ecucDevice_ph->{'rba_IoSigDio_DeviceHeader'};
        if (!defined($ecucDeviceHeader_ph))
        {
            conf_process::Exit("ERROR ($nameAction_s): No header file name found for device \"$nameDevice_s\"!");
        }
        my $ecucDeviceHeader_s = $ecucDeviceHeader_ph->{'content'};
        if ((length($ecucDeviceHeader_s) == 0) || ($ecucDeviceHeader_s !~ /[A-Za-z][A-Za-z0-9_]*\.h/))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "The header file name for device \"$nameDevice_s\" ".
                               "contains invalid characters or is empty!");
        }
        $resultDevice_h{'rba_IoSigDio_DeviceHeader'} = $ecucDeviceHeader_s;

        # Validation of this device is finished
        # -> replace the original device data structure with the simplified structure prepared above
        $result_h{$nameDevice_s} = \%resultDevice_h;
    }

    # Return result
    return %result_h;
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
    my $nameAction_s = $_[0];
    my $ecuc_ph      = $_[1];
    my %result_h;

    # Get the ECUC values
    if ( !defined($ecuc_ph) )
    {
        conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
    }
    # Get general information from ECUC values
    my $ecucGeneral_ph = $ecuc_ph->{'rba_IoSigDio_General'};

    # Validate and store the development error detection switch
    my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoSigDio_DevErrorDetect'};
    if ( !defined($ecucDevErrorDetect_ph) )
    {
        conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
    }
    $result_h{'rba_IoSigDio_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );

    # Validate and store the arxml version selection
    my $ecucArxmlVersion_ph = $ecucGeneral_ph->{'rba_IoSigDio_GenArxmlVersion'};
    my $ecucArxmlVersion_s  = $ecucArxmlVersion_ph->{'content'};
    if ( !defined($ecucArxmlVersion_s) )
    {
        $ecucArxmlVersion_s = 'GEN_ARXML_VERSION_402';
    }
    if ( $ecucArxmlVersion_s ne 'GEN_ARXML_VERSION_402' )
    {
        conf_process::Exit("ERROR ($nameAction_s): Invalid setting of the arxml version parameter!");
    }
    $result_h{'rba_IoSigDio_GenArxmlVersion'} = $ecucArxmlVersion_s;

    # Validate and store the signal request handling switch
    my $ecucRequestHandling_ph = $ecucGeneral_ph->{'rba_IoSigDio_RequestHandling'};
    if (!defined($ecucRequestHandling_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No signal request handling setting found!");
    }
    my $ecucRequestHandling_s = $ecucRequestHandling_ph->{'content'};
    if (($ecucRequestHandling_s ne 'Ignore') && ($ecucRequestHandling_s ne 'Strict'))
    {
        conf_process::Exit("ERROR ($nameAction_s): Invalid setting of the signal request handling parameter!");
    }
    $result_h{'rba_IoSigDio_RequestHandling'} = $ecucRequestHandling_s;

    # Validate and store the active threshold for digital input over ADC
    my $ecucThresholdAdcActive_ph = $ecucGeneral_ph->{'rba_IoSigDio_ThresholdAdcActive'};
    my $ecucThresholdAdcActive_s = 24576; # default value from EcucParamDef
    if (defined($ecucThresholdAdcActive_ph))
    {
        $ecucThresholdAdcActive_s = $ecucThresholdAdcActive_ph->{'content'};
    }
    $result_h{'rba_IoSigDio_ThresholdAdcActive'} = $ecucThresholdAdcActive_s;

    # Validate and store the idle threshold for digital input over ADC
    my $ecucThresholdAdcIdle_ph = $ecucGeneral_ph->{'rba_IoSigDio_ThresholdAdcIdle'};
    my $ecucThresholdAdcIdle_s = 8192; # default value from EcucParamDef
    if (defined($ecucThresholdAdcIdle_ph))
    {
        $ecucThresholdAdcIdle_s = $ecucThresholdAdcIdle_ph->{'content'};
    }
    $result_h{'rba_IoSigDio_ThresholdAdcIdle'} = $ecucThresholdAdcIdle_s;

    # Validate the idle against the active threshold for digital input over ADC
    if ($ecucThresholdAdcIdle_s > $ecucThresholdAdcActive_s )
    {
        conf_process::Exit("ERROR ($nameAction_s): Invalid setting found! ".
                           " The idle threshold for digital input over ADC is greater than active threshold.");
    }

    # Validate and store the version info API switch
    my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoSigDio_VersionInfoApi'};
    if (!defined($ecucVersionInfoApi_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
    }
    $result_h{'rba_IoSigDio_VersionInfoApi'} = conf_process::GetBoolean($ecucVersionInfoApi_ph->{'content'});

    # Return result
    return %result_h;
}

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
    if (!defined($ecuc_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
    }

    # Get the configuration data sets from ECUC values and store them in normalized form
    my $ecucDataSets_pa = $ecuc_ph->{'rba_IoSigDio_ConfigSet'};
    my %ecucDataSetsSignals_h;
    %ecucDataSetsSignals_h = GetHashFromKeyedArray($nameAction_s,
                                                   $ecucDataSets_pa,
                                                   'rba_IoSigDio_ConfigSet',
                                                   'rba_IoSigDio_ConfigSet__KEY');
    my $numDataSets_s = keys(%ecucDataSetsSignals_h);
    if ($numDataSets_s < 1)
    {
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "At least one configuration data set must be defined in the ECU configuration parameters!");
    }
    foreach my $nameDataSet_s (sort(keys(%ecucDataSetsSignals_h)))
    {
        # Validate data set short name
        if ((length($nameDataSet_s) == 0) || ($nameDataSet_s =~ /[^A-Za-z0-9_]/))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "The data set name \"$nameDataSet_s\" contains invalid characters or is empty!");
        }

        # Get the signals of this data set from ECUC values and store them in normalized form
        my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoSigDio_Signal'};
        my %ecucSignals_h = GetHashFromKeyedArray($nameAction_s,
                                                  $ecucSignals_pa,
                                                  'rba_IoSigDio_Signal',
                                                  'rba_IoSigDio_Signal__KEY');
        $ecucDataSetsSignals_h{$nameDataSet_s} = \%ecucSignals_h;
    }

    # Verify that all configuration data sets contain exactly the same set of valid signal names
    # Note:  If this constraint would not be met, then the ASW interface would depend on the selected
    #        post-build configuration data set because either the signal ID could differ between data sets
    #        or some signal IDs would not work in all data sets.
    my %dataSetsPerSignal_h;
    foreach my $nameDataSet_s (sort(keys(%ecucDataSetsSignals_h)))
    {
        foreach my $nameSignal_s (sort(keys(%{$ecucDataSetsSignals_h{$nameDataSet_s}})))
        {
            # Validate signal short name
            if ((length($nameSignal_s) == 0) || ($nameSignal_s =~ /[^A-Za-z0-9_]/))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "The signal name \"$nameSignal_s\" in data set \"$nameDataSet_s\" ".
                                   "contains invalid characters or is empty!");
            }

            # Store the data set name which contains this signal
            $dataSetsPerSignal_h{$nameSignal_s} = () unless (defined($dataSetsPerSignal_h{$nameSignal_s}));
            push (@{$dataSetsPerSignal_h{$nameSignal_s}}, $nameDataSet_s);
        }
    }
    foreach my $nameSignal_s (sort(keys(%dataSetsPerSignal_h)))
    {
        if (@{$dataSetsPerSignal_h{$nameSignal_s}} != $numDataSets_s)
        {
            conf_process::Exit("ERROR ($nameAction_s): Signal \"$nameSignal_s\" is not defined in all data sets!");
        }
    }

    # Store the signal names in the corresponding hash
    my %nameSignals_h;
    my %nameSignalsAdc_h;
    foreach my $nameSignal_s (sort(keys(%dataSetsPerSignal_h)))
    {
        # The value of the hash element will be filled below with the effective signal name
        # (which is potentially customer-specific)
        $nameSignals_h{$nameSignal_s} = undef;
        $nameSignalsAdc_h{$nameSignal_s} = undef;
    }

    # Validate signal requests (moved into separate method to keep this method readable)
    ValidateSignalRequests($nameAction_s,
                           $ecucGeneral_ph->{'rba_IoSigDio_RequestHandling'},
                           $ecuc_ph->{'rba_IoSigDio_SignalRequest'},
                           \%ecucDataSetsSignals_h,
                           \%nameSignals_h);

    # Validate signal-specific settings (also across data sets where necessary)
    my $isFirstDataSet_s = 1;
    foreach my $nameDataSet_s (sort(keys(%ecucDataSetsSignals_h)))
    {
        foreach my $nameSignal_s (sort(keys(%{$ecucDataSetsSignals_h{$nameDataSet_s}})))
        {
            my $ecucSignal_ph = $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s};
            my %ecucSignal_h;

            # Validate and store customer-specific name
            my $ecucSignalCustSpecName_ph = $ecucSignal_ph->{'rba_IoSigDio_0CustSpecName'};
            if (!defined($ecucSignalCustSpecName_ph))
            {
                # No customer-specific name defined in this data set
                # -> verify that no other data set defined a customer specific name for this signal
                if (defined($nameSignals_h{$nameSignal_s}))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "The customer-specific name of signal \"$nameSignal_s\" ".
                                       "is missing in data set \"$nameDataSet_s\"!");
                }
            }
            else
            {
                # The current signal has a customer-specific name defined
                # -> verify that this name is equally defined in all data sets
                my $nameSignalCustSpec_s = $ecucSignalCustSpecName_ph->{'content'};
                if (length($nameSignalCustSpec_s) == 0)
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "The customer-specific name of signal \"$nameSignal_s\" ".
                                       "defined in data set \"$nameDataSet_s\" ".
                                       "contains invalid characters or is empty!");
                }
                if (defined($nameSignals_h{$nameSignal_s}))
                {
                    # Also defined in the already seen data sets
                    # -> verify that it is identical
                    if ($nameSignals_h{$nameSignal_s} cmp $nameSignalCustSpec_s)
                    {
                        conf_process::Exit("ERROR ($nameAction_s): ".
                                           "The customer-specific name of signal \"$nameSignal_s\" ".
                                           "in data set \"$nameDataSet_s\" ".
                                           "is different from the customer-specific name in other data sets!");
                    }
                }
                else
                {
                    # Not defined in the already seen data sets
                    # -> this may only happen in the first data set
                    if (!$isFirstDataSet_s)
                    {
                        conf_process::Exit("ERROR ($nameAction_s): ".
                                           "The customer-specific name of signal \"$nameSignal_s\" ".
                                           "defined in data set \"$nameDataSet_s\" ".
                                           "is not present in every other data set!");
                    }
                    $nameSignals_h{$nameSignal_s} = $nameSignalCustSpec_s;
                }
                $ecucSignal_h{'rba_IoSigDio_0CustSpecName'} = $nameSignalCustSpec_s;
            }

            # Validate and store connectors
            my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigDio_1ConnectedTo'};
            if (!defined($ecucSignalConnectedTo_pa) || (@{$ecucSignalConnectedTo_pa} == 0))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "No connection information found for signal \"$nameSignal_s\" ".
                                   "in data set \"$nameDataSet_s\"!");
            }
            my @signalConnectors_a;
            # Copy each connection to internal hash
            foreach my $ecucSignalConnectedTo_ph (@{$ecucSignalConnectedTo_pa})
            {
                my $ecucSignalConnectedTo_s = $ecucSignalConnectedTo_ph->{'content'};

                # Check whether each connection matches the connection pattern
                my $ecucSignalDeviceType_s = GetDeviceType($nameAction_s, $ecucSignalConnectedTo_s);

                # Check whether a device exists for each device type
                if (!exists($ecucDevices_ph->{$ecucSignalDeviceType_s}))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "The device type \"$ecucSignalDeviceType_s\" ".
                                       "configured for signal \"$nameSignal_s\" ".
                                       "in data set \"$nameDataSet_s\" does not exist in this project!");
                }

                push(@signalConnectors_a, $ecucSignalConnectedTo_s);

                # Check whether all connections for a signal specify the same device
                if ($ecucSignalDeviceType_s ne GetDeviceType($nameAction_s, $signalConnectors_a[0]))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "Not all connections configured for signal \"$nameSignal_s\" ".
                                       "in data set \"$nameDataSet_s\" specify the same device!");
                }

                # Check for existence of ADC device and mark the signal as ADC signal
                if ($ecucSignalDeviceType_s eq 'ADC')
                {
                    $nameSignalsAdc_h{$nameSignal_s} = $ecucSignalDeviceType_s;
                }
            }
            $ecucSignal_h{'rba_IoSigDio_1ConnectedTo'} = \@signalConnectors_a;

            ############################################################################################################
            # Add the device information of each signal to the array supplied by the configuration framework.
            # The device information is used for the analysis of duplicated postbuild data sets and
            # is extracted from the connector string of each signal.
            ############################################################################################################
            my $ecucDevice_s = GetDeviceType($nameAction_s, $ecucSignalConnectedTo_pa->[0]->{'content'});
            $ecucSignal_ph->{'Device'}=$ecucDevice_s;

            # Validate and store direction setting
            my $ecucSignalDirection_ph = $ecucSignal_ph->{'rba_IoSigDio_1Direction'};
            my $ecucSignalDirection_s;
            if (defined($ecucSignalDirection_ph))
            {
                $ecucSignalDirection_s = $ecucSignalDirection_ph->{'content'};
                if (($ecucSignalDirection_s ne 'Input') && ($ecucSignalDirection_s ne 'Output'))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "Invalid setting of the direction parameter of signal \"$nameSignal_s\" ".
                                       "in data set \"$nameDataSet_s\"!");
                }
            }
            else
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "No direction information found for signal \"$nameSignal_s\" ".
                                   "in data set \"$nameDataSet_s\"!");
            }
            $ecucSignal_h{'rba_IoSigDio_1Direction'} = $ecucSignalDirection_s;

            # Validate output direction for parallel connections
            if ((@{$ecucSignalConnectedTo_pa} > 1) && ($ecucSignalDirection_s ne 'Output'))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "Invalid setting of the direction parameter of signal \"$nameSignal_s\" ".
                                   "in data set \"$nameDataSet_s\"! ".
                                   "Parallel connections are allowed only for output signals!");
            }

            # Validate and store direction changeable setting
            my $ecucSignalDirectionChangeable_ph = $ecucSignal_ph->{'rba_IoSigDio_1DirectionChangeable'};
            my $ecucSignalDirectionChangeable_s = 0; # default value from EcucParamDef
            if (defined($ecucSignalDirectionChangeable_ph))
            {
                $ecucSignalDirectionChangeable_s =
                    conf_process::GetBoolean($ecucSignalDirectionChangeable_ph->{'content'});
            }
            $ecucSignal_h{'rba_IoSigDio_1DirectionChangeable'} = $ecucSignalDirectionChangeable_s;

            # Validate and store inversion setting
            my $ecucSignalInvert_ph = $ecucSignal_ph->{'rba_IoSigDio_1Invert'};
            my $ecucSignalInvert_s = 0; # default value from EcucParamDef
            if (defined($ecucSignalInvert_ph))
            {
                $ecucSignalInvert_s = conf_process::GetBoolean($ecucSignalInvert_ph->{'content'});
            }
            $ecucSignal_h{'rba_IoSigDio_1Invert'} = $ecucSignalInvert_s;

            # Validate and store calibration alternate text setting
            my $ecucSignalCalibAlterText_ph = $ecucSignal_ph->{'rba_IoSigDio_CalibAlterText'};
            if (defined($ecucSignalCalibAlterText_ph))
            {
                my $ecucSignalCalibAlterText_s = $ecucSignalCalibAlterText_ph->{'content'};
                $ecucSignal_h{'rba_IoSigDio_CalibAlterText'} = $ecucSignalCalibAlterText_s;
            }

            # Validate and store calibration support setting
            my $ecucSignalCalibSupport_ph = $ecucSignal_ph->{'rba_IoSigDio_Calibratable'};
            my $ecucSignalCalibSupport_s = 0; # default value from EcucParamDef
            if (defined($ecucSignalCalibSupport_ph))
            {
                $ecucSignalCalibSupport_s = conf_process::GetBoolean($ecucSignalCalibSupport_ph->{'content'});
            }
            $ecucSignal_h{'rba_IoSigDio_Calibratable'} = $ecucSignalCalibSupport_s;

            # Validate and store init state setting
            my $ecucSignalInitState_ph = $ecucSignal_ph->{'rba_IoSigDio_InitState'};
            # Idle: default value from EcucParamDef
            my $ecucSignalInitState_s = GetActiveIdleEnum('Idle',"ERROR ($nameAction_s): ".
                                                          "Invalid default parameter setting");
            if (defined($ecucSignalInitState_ph))
            {
                $ecucSignalInitState_s = GetActiveIdleEnum($ecucSignalInitState_ph->{'content'},
                                         "ERROR ($nameAction_s): ".
                                         "Invalid setting of the init state parameter of signal \"$nameSignal_s\" ".
                                         "in data set \"$nameDataSet_s\"!");
            }
            $ecucSignal_h{'rba_IoSigDio_InitState'} = $ecucSignalInitState_s;

            # Validate and store init strategy setting
            my $ecucSignalInitStrategy_ph = $ecucSignal_ph->{'rba_IoSigDio_InitStrategy'};
            my $ecucSignalInitStrategy_s = 'AnyReset'; # default value from EcucParamDef
            if (defined($ecucSignalInitStrategy_ph))
            {
                $ecucSignalInitStrategy_s = $ecucSignalInitStrategy_ph->{'content'};
                if (($ecucSignalInitStrategy_s ne 'AnyReset') && ($ecucSignalInitStrategy_s ne 'PwrOnReset'))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "Invalid setting of the init strategy parameter of signal \"$nameSignal_s\" ".
                                       "in data set \"$nameDataSet_s\"!");
                }
            }
            $ecucSignal_h{'rba_IoSigDio_InitStrategy'} = $ecucSignalInitStrategy_s;

            # Validate and store output diagnostic current setting (without default value)
            my $ecucSignalOutDiagCurrent_ph = $ecucSignal_ph->{'rba_IoSigDio_OutDiagCurrent'};
            if (defined($ecucSignalOutDiagCurrent_ph))
            {
                my $ecucSignalOutDiagCurrent_s = conf_process::GetBoolean( $ecucSignalOutDiagCurrent_ph->{'content'} );
                $ecucSignal_h{'rba_IoSigDio_OutDiagCurrent'} = $ecucSignalOutDiagCurrent_s;
            }

            # Validate and store output protection strategy setting (optional parameter without default)
            my $ecucSignalOutProtStrategy_ph = $ecucSignal_ph->{'rba_IoSigDio_OutProtectStrategy'};
            if (defined($ecucSignalOutProtStrategy_ph))
            {
                my $ecucSignalOutProtStrategy_s = $ecucSignalOutProtStrategy_ph->{'content'};
                if (($ecucSignalOutProtStrategy_s ne 'SwitchOff') &&
                    ($ecucSignalOutProtStrategy_s ne 'CurrentLimit') &&
                    ($ecucSignalOutProtStrategy_s ne 'NoProtect'))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "Invalid setting of the output protection strategy parameter ".
                                       "of signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!");
                }
                $ecucSignal_h{'rba_IoSigDio_OutProtectStrategy'} = $ecucSignalOutProtStrategy_s;
            }

            # Get and validate diagnosis container
            my $ModuleName_s = "rba_IoSigDio";

            if ( defined($ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}) )
            {
                $ecucSignal_h{$ModuleName_s . '_Diagnosis'} = "1";

                # Validate and store diagnostic test pulse support (optional parameter with default)
                my $ecucSignalDiagTestPulseSupport_ph = $ecucSignal_ph->{$ModuleName_s. '_Diagnosis'}
                                                                      ->{$ModuleName_s. '_DiagTestPulse'};
                my $ecucSignalDiagTestPulseSupport_s = "1"; # default value: test pulses active
                if (defined($ecucSignalDiagTestPulseSupport_ph))
                {
                    $ecucSignalDiagTestPulseSupport_s =
                        conf_process::GetBoolean($ecucSignalDiagTestPulseSupport_ph->{'content'});
                }
                $ecucSignal_h{$ModuleName_s . '_DiagTestPulse'} = $ecucSignalDiagTestPulseSupport_s;

                # Validate and store other monitored component setting (optional parameter without default)
                my $diagOtherMonitoredComp_ph;
                $diagOtherMonitoredComp_ph = $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                                           ->{$ModuleName_s . '_DiagMonitoredCompOther'};
                if ( defined($diagOtherMonitoredComp_ph) )
                {
                    $ecucSignal_h{$ModuleName_s . '_DiagMonitoredCompOther'} = $diagOtherMonitoredComp_ph->{'content'};
                }

                # Validate and store monitored component setting (optional parameter without default)
                my $diagMonitoredComp_ph;
                $diagMonitoredComp_ph = $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                                      ->{$ModuleName_s . '_DiagMonitoredComp'};
                if ( defined($diagMonitoredComp_ph) )
                {
                    $ecucSignal_h{$ModuleName_s . '_DiagMonitoredComp'} = $diagMonitoredComp_ph->{'content'};
                }

                # Validate and store dynamically created Dem events (optional parameters with default)
                my @diagDynDemEventParameters_a = (
                    $ModuleName_s. '_DynCreate_RBA_IODIAGPS_SCB',
                    $ModuleName_s. '_DynCreate_RBA_IODIAGPS_SCG',
                    $ModuleName_s. '_DynCreate_RBA_IODIAGPS_OL',
                    $ModuleName_s. '_DynCreate_RBA_IODIAGPS_OT'
                );

                foreach my $diagDynDemEventParameter_s (@diagDynDemEventParameters_a)
                {
                    my $diagDynDemEvent_ph = $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                                           ->{$diagDynDemEventParameter_s};

                    # default value from EcucParamDef
                    $ecucSignal_h{$ModuleName_s . '_DiagnosisDynDemEvents'}{$diagDynDemEventParameter_s} = 'Disabled';

                    if ( defined($diagDynDemEvent_ph) )
                    {
                        $ecucSignal_h{$ModuleName_s . '_DiagnosisDynDemEvents'}{$diagDynDemEventParameter_s} =
                            $diagDynDemEvent_ph->{'content'};
                    }
                }

                # Validate and store electric fault assignments
                my @diagFaultDemEventParameters_a = (
                    $ModuleName_s. '_DiagDemEventSCB',
                    $ModuleName_s. '_DiagDemEventSCG',
                    $ModuleName_s. '_DiagDemEventOL',
                    $ModuleName_s. '_DiagDemEventOT'
                );

                foreach my $diagFaultDemEventParameter_s (@diagFaultDemEventParameters_a)
                {
                    my $diagFaultDemEvent_ph = $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                                             ->{$diagFaultDemEventParameter_s};

                    if ( defined($diagFaultDemEvent_ph) )
                    {
                        $ecucSignal_h{$ModuleName_s . '_DiagnosisDemEvents'}{$diagFaultDemEventParameter_s} =
                            $diagFaultDemEvent_ph->{'content'};
                    }
                }

                # Validate test pulse duration parameters
                my $TstPlsTimeActiveConfigured_s = 0;
                my $TstPlsTimeIdleConfigured_s = 0;

                if (exists($ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}->{$ModuleName_s . '_DiagTestPulseDurActive'}))
                {
                    $ecucSignal_h{$ModuleName_s . '_DiagTestPulseDurActive'} =
                         $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                       ->{$ModuleName_s . '_DiagTestPulseDurActive'}
                                       ->{'content'};
                    $TstPlsTimeActiveConfigured_s = 1;
                }
                if (exists($ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}->{$ModuleName_s . '_DiagTestPulseDurIdle'}))
                {
                    $ecucSignal_h{$ModuleName_s . '_DiagTestPulseDurIdle'} =
                         $ecucSignal_ph->{$ModuleName_s . '_Diagnosis'}
                                       ->{$ModuleName_s . '_DiagTestPulseDurIdle'}
                                       ->{'content'};
                    $TstPlsTimeIdleConfigured_s = 1;
                }

                if(($TstPlsTimeActiveConfigured_s eq 0) && ($TstPlsTimeIdleConfigured_s eq 0))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                   "No test pulse duration information found for signal \"$nameSignal_s\" ".
                                   "in data set \"$nameDataSet_s\"!");
                }
                if(($TstPlsTimeActiveConfigured_s eq 1) && ($TstPlsTimeIdleConfigured_s eq 0))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                   "Test pulse active time of signal \"$nameSignal_s\" ".
                                   "in data set \"$nameDataSet_s\" is configured, but not the test pulse idle time!");
                }
                if(($TstPlsTimeActiveConfigured_s eq 0) && ($TstPlsTimeIdleConfigured_s eq 1))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                   "Test pulse idle time of signal \"$nameSignal_s\" ".
                                   "in data set \"$nameDataSet_s\" is configured, but not the test pulse active time!");
                }
            }
            else
            {
                $ecucSignal_h{$ModuleName_s . '_Diagnosis'} = "0";
                $ecucSignal_h{$ModuleName_s . '_DiagTestPulse'} = "0";
            }

            # Validation of this signal is finished
            # -> replace the original signal data structure with the simplified structure prepared above
            $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s} = \%ecucSignal_h;
        }
        $isFirstDataSet_s = 0;
    }

    # Set the effective name of each signal which does not have a customer-specific name
    # to the signal (short) name for easier handling
    # Set and store the Signal Identifier
    my %nameSignalsId_h;
    my $nameSignalsId_s=0;
    foreach my $nameSignal_s (sort(keys(%nameSignals_h)))
    {
        $nameSignalsId_h{$nameSignal_s} = $nameSignalsId_s++;
        if (!defined($nameSignals_h{$nameSignal_s}))
        {
            $nameSignals_h{$nameSignal_s} = $nameSignal_s;
        }
    }

    # Build a new hash with all ADC signals and set the Signal Identifier for DioOverAdc processing.
    my %nameSignalsAdcId_h;
    my $nameSignalsAdcId_s=0;
    foreach my $nameSignal_s (sort(keys(%nameSignalsAdc_h)))
    {
        if ((defined($nameSignalsAdc_h{$nameSignal_s})) && ($nameSignalsAdc_h{$nameSignal_s} eq 'ADC'))
        {
            $nameSignalsAdcId_h{$nameSignal_s} = $nameSignalsAdcId_s++;
        }
    }

    # Check whether the number of DioOverAdc signals exceeds the limit of 32.
    # Limitation to max. 32 signals is required, because the state of these signal is stored
    # as a bit position in unit32 variable.
    if(keys(%nameSignalsAdcId_h) > 32)
    {
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "The number of digital inputs signals to be read by ADC exceeds the limit of 32 signals!");
    }

    # Create and return result hash
    my %result_h = (
        'DataSetsSignals' => \%ecucDataSetsSignals_h,
        'SignalNames'     => \%nameSignals_h,
        'SignalId'        => \%nameSignalsId_h,
        'SignalAdcId'     => \%nameSignalsAdcId_h
    );

    return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# ValidateSignalRequests: Validates signal requests against signal configurations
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
    if ($ecucValidationMode_s eq 'Ignore')
    {
        # Signal requests shall be ignored completely
        # -> do nothing
    }
    elsif ($ecucValidationMode_s eq 'Strict')
    {
        # Strict signal request handling enabled, this means:
        # - each requested signal must be configured in the data sets
        # - each signal configured in the data sets must be requested
        # - all signal properties specified in the request must be configured
        #   identically to this specification in all data sets


        my $numSignals_s = keys(%{$nameSignals_ph});
        if (!defined($ecucSignalRequests_pa) && ($numSignals_s > 0 ))
        {
            conf_process::Exit("ERROR ($nameAction_s): No signal requests found in ECU configuration parameters!");
        }
        my %ecucSignalRequests_h = GetHashFromKeyedArray($nameAction_s,
                                                         $ecucSignalRequests_pa,
                                                         'rba_IoSigDio_SignalRequest',
                                                         'rba_IoSigDio_SignalRequest__KEY');
        foreach my $nameSignal_s (sort(keys(%ecucSignalRequests_h)))
        {
            # Verify that each requested signal is configured in the data sets
            if (!exists($nameSignals_ph->{$nameSignal_s}))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "Signal \"$nameSignal_s\" ".
                                   "has been requested but is not configured in the data sets!");
            }
        }
        foreach my $nameSignal_s (sort(keys(%{$nameSignals_ph})))
        {
            # Verify that each configured signal is also requested
            if (!exists($ecucSignalRequests_h{$nameSignal_s}))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "Signal \"$nameSignal_s\" ".
                                   "is configured in the data sets but there is no corresponding signal request!");
            }
        }
        foreach my $nameSignal_s (sort(keys(%ecucSignalRequests_h)))
        {
            # Verify that all requested signal properties are identically configured in all data sets
            my $ecucSignalReq_ph = $ecucSignalRequests_h{$nameSignal_s};

            # Validate direction
            my $ecucSignalDirectionReq_ph = $ecucSignalReq_ph->{'rba_IoSigDio_1Direction'};
            if (!defined($ecucSignalDirectionReq_ph))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "No direction information defined for signal request \"$nameSignal_s\"!");
            }
            my $ecucSignalDirectionReq_s = $ecucSignalDirectionReq_ph->{'content'};
            if (($ecucSignalDirectionReq_s ne 'Input') && ($ecucSignalDirectionReq_s ne 'Output'))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "Invalid setting of the direction parameter of signal request \"$nameSignal_s\"!");
            }
            foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
            {
                my $ecucSignalDirection_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                    ->{$nameSignal_s}
                                                                    ->{'rba_IoSigDio_1Direction'};
                if (!defined($ecucSignalDirection_ph))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "No direction information defined for signal \"$nameSignal_s\" ".
                                       "in data set \"$nameDataSet_s\"!");
                }
                my $ecucSignalDirection_s = $ecucSignalDirection_ph->{'content'};
                if ($ecucSignalDirection_s ne $ecucSignalDirectionReq_s)
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "The direction of signal \"$nameSignal_s\" ".
                                       "has been configured as \"$ecucSignalDirection_s\" ".
                                       "in data set \"$nameDataSet_s\" ".
                                       "but has been requested to be \"$ecucSignalDirectionReq_s\"!");
                }
            }

            # Validate direction changeable
            my $ecucSignalDirectionChangeableReq_ph = $ecucSignalReq_ph->{'rba_IoSigDio_1DirectionChangeable'};
            my $ecucSignalDirectionChangeableReq_s = undef;
            if (defined($ecucSignalDirectionChangeableReq_ph))
            {
                $ecucSignalDirectionChangeableReq_s =
                    conf_process::GetBoolean($ecucSignalDirectionChangeableReq_ph->{'content'});
                foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
                {
                    my $ecucSignalDirectionChangeable_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                               ->{$nameSignal_s}
                                                                               ->{'rba_IoSigDio_1DirectionChangeable'};
                    my $ecucSignalDirectionChangeable_s = 0; # default value from EcucParamDef
                    if (defined($ecucSignalDirectionChangeable_ph))
                    {
                        $ecucSignalDirectionChangeable_s =
                            conf_process::GetBoolean($ecucSignalDirectionChangeable_ph->{'content'});
                    }
                    if ($ecucSignalDirectionChangeable_s ne $ecucSignalDirectionChangeableReq_s)
                    {
                        conf_process::Exit("ERROR ($nameAction_s): ".
                                           "The direction changeable value of signal \"$nameSignal_s\" ".
                                           "has been configured as \"$ecucSignalDirectionChangeable_s\" ".
                                           "in data set \"$nameDataSet_s\" ".
                                           "but has been requested to be \"$ecucSignalDirectionChangeableReq_s\"!");
                    }
                }
            }

            # Validate init state
            my $ecucSignalInitStateReq_ph = $ecucSignalReq_ph->{'rba_IoSigDio_InitState'};
            if (defined($ecucSignalInitStateReq_ph))
            {
                if (($ecucSignalDirectionReq_s eq 'Input') &&
                    (!defined($ecucSignalDirectionChangeableReq_s) || ($ecucSignalDirectionChangeableReq_s == 0)))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "An initial state must not be specified for signal request \"$nameSignal_s\" ".
                                       "because it has been configured to be an input signal!");
                }
                my $ecucSignalInitStateReq_s = GetActiveIdleEnum($ecucSignalInitStateReq_ph->{'content'},
                                                                 "ERROR ($nameAction_s): Invalid setting of the ".
                                                                 "init state parameter of ".
                                                                 "signal request \"$nameSignal_s\"!");
                foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
                {
                    my $ecucSignalInitState_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                        ->{$nameSignal_s}
                                                                        ->{'rba_IoSigDio_InitState'};
                    my $ecucSignalInitState_s = 0; # default value from EcucParamDef
                    if (defined($ecucSignalInitState_ph))
                    {
                        $ecucSignalInitState_s = GetActiveIdleEnum($ecucSignalInitState_ph->{'content'},
                                                                   "ERROR ($nameAction_s): Invalid setting of the ".
                                                                   "init state parameter of signal \"$nameSignal_s\" ".
                                                                   "in data set \"$nameDataSet_s\"!");
                    }
                    if ($ecucSignalInitState_s != $ecucSignalInitStateReq_s)
                    {
                        conf_process::Exit("ERROR ($nameAction_s): ".
                                           "The initial state of signal \"$nameSignal_s\" ".
                                           "has been configured as \"$ecucSignalInitState_s\" ".
                                           "in data set \"$nameDataSet_s\" ".
                                           "but has been requested to be \"$ecucSignalInitStateReq_s\"!");
                    }
                }
            }

            # Validate init strategy
            my $ecucSignalInitStrategyReq_ph = $ecucSignalReq_ph->{'rba_IoSigDio_InitStrategy'};
            if (defined($ecucSignalInitStrategyReq_ph))
            {
                if (($ecucSignalDirectionReq_s eq 'Input') &&
                    (!defined($ecucSignalDirectionChangeableReq_s) || ($ecucSignalDirectionChangeableReq_s == 0)))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "An initialization strategy must not be specified ".
                                       "for signal request \"$nameSignal_s\" ".
                                       "because it has been configured to be an input signal!");
                }
                my $ecucSignalInitStrategyReq_s = $ecucSignalInitStrategyReq_ph->{'content'};
                if (($ecucSignalInitStrategyReq_s ne 'AnyReset') && ($ecucSignalInitStrategyReq_s ne 'PwrOnReset'))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "Invalid setting of the initialization strategy ".
                                       "of signal request \"$nameSignal_s\"!");
                }
                foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
                {
                    my $ecucSignalInitStrategy_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                           ->{$nameSignal_s}
                                                                           ->{'rba_IoSigDio_InitStrategy'};
                    my $ecucSignalInitStrategy_s = 'AnyReset'; # default value from EcucParamDef
                    if (defined($ecucSignalInitStrategy_ph))
                    {
                        $ecucSignalInitStrategy_s = $ecucSignalInitStrategy_ph->{'content'};
                    }
                    if ($ecucSignalInitStrategy_s ne $ecucSignalInitStrategyReq_s)
                    {
                        conf_process::Exit("ERROR ($nameAction_s): ".
                                           "The initialization strategy of signal \"$nameSignal_s\" ".
                                           "has been configured as \"$ecucSignalInitStrategy_s\" ".
                                           "in data set \"$nameDataSet_s\" ".
                                           "but has been requested to be \"$ecucSignalInitStrategyReq_s\"!");
                    }
                }
            }

            # Validate output protection strategy
            my $ecucSignalOutProtectStrategyReq_ph = $ecucSignalReq_ph->{'rba_IoSigDio_OutProtectStrategy'};
            if (defined($ecucSignalOutProtectStrategyReq_ph))
            {
                if (($ecucSignalDirectionReq_s eq 'Input') &&
                    (!defined($ecucSignalDirectionChangeableReq_s) || ($ecucSignalDirectionChangeableReq_s == 0)))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "An output protection strategy must not be specified ".
                                       "for signal request \"$nameSignal_s\" ".
                                       "because it has been configured to be an input signal!");
                }
                my $ecucSignalOutProtectStrategyReq_s = $ecucSignalOutProtectStrategyReq_ph->{'content'};
                if (($ecucSignalOutProtectStrategyReq_s ne 'SwitchOff') &&
                    ($ecucSignalOutProtectStrategyReq_s ne 'CurrentLimit') &&
                    ($ecucSignalOutProtectStrategyReq_s ne 'NoProtect'))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "Invalid setting of the output protection strategy ".
                                       "of signal request \"$nameSignal_s\"!");
                }
                foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
                {
                    my $ecucSignalOutProtectStrategy_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                                 ->{$nameSignal_s}
                                                                                 ->{'rba_IoSigDio_OutProtectStrategy'};
                    if (!defined($ecucSignalOutProtectStrategy_ph))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): ".
                                           "An output protection strategy for signal \"$nameSignal_s\" ".
                                           "has been requested but is not configured in data set \"$nameDataSet_s\"!");
                    }
                    my $ecucSignalOutProtectStrategy_s = $ecucSignalOutProtectStrategy_ph->{'content'};
                    if ($ecucSignalOutProtectStrategy_s ne $ecucSignalOutProtectStrategyReq_s)
                    {
                        conf_process::Exit("ERROR ($nameAction_s): ".
                                           "The output protection strategy of signal \"$nameSignal_s\" ".
                                           "has been configured as \"$ecucSignalOutProtectStrategy_s\" ".
                                           "in data set \"$nameDataSet_s\" ".
                                           "but has been requested to be \"$ecucSignalOutProtectStrategyReq_s\"!");
                    }
                }
            }

            # Validate diagnostic support switch
            my $ecucSignalDiagReq_ph = $ecucSignalReq_ph->{'rba_IoSigDio_Diag'};
            if (defined($ecucSignalDiagReq_ph))
            {
                my $ecucSignalDiagReq_s = conf_process::GetBoolean($ecucSignalDiagReq_ph->{'content'});

                foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
                {
                    my $ecucSignalDiag_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                   ->{$nameSignal_s}
                                                                   ->{'rba_IoSigDio_Diagnosis'};
                    my $ecucSignalDiag_s = $ecucSignalDiag_ph->{'rba_IoSigDio_Diagnosis__KEY'};
                    if ( defined($ecucSignalDiag_s) )
                    {
                        $ecucSignalDiag_s = '1'; # Diagnosis container is configured
                    }
                    else
                    {
                        $ecucSignalDiag_s = '0'; # Diagnosis container is not configured
                    }
                    if ($ecucSignalDiag_s != $ecucSignalDiagReq_s)
                    {
                        if ($ecucSignalDiag_s == '1')
                        {
                            conf_process::Exit("ERROR ($nameAction_s): ".
                                               "The diagnostic container for signal \"$nameSignal_s\" ".
                                               "has been configured in data set \"$nameDataSet_s\" ".
                                               "but has not been requested!");
                        }
                        else
                        {
                            conf_process::Exit("ERROR ($nameAction_s): ".
                                               "The diagnostic container for signal \"$nameSignal_s\" ".
                                               "has been requested ".
                                               "but has not configured in data set \"$nameDataSet_s\"!");
                        }
                    }
                }
            }
        }
    }
    else
    {
        # Unexpected request validation mode
        conf_process::Exit("ERROR ($nameAction_s): ".
                           "The signal request validation mode \"$ecucValidationMode_s\" is not supported!");
    }
}

#**********************************************************************************************************************
# Helper methods
#**********************************************************************************************************************

#---------------------------------------------------------------------------------------------------
#
# CreateDefine
#
# Subroutine to generate a #define
#
# parameters:
# 0: Name of the define to be generated
# 1: Value which should be assigned to the define
#
# return value:
# 0: #define text as a scalar
#
#---------------------------------------------------------------------------------------------------
sub CreateDefine
{
  my $name_s  = $_[0];
  my $value_s = $_[1];

  return sprintf("#define %-55s %s\n",$name_s,$value_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GetActiveIdleEnum: Converts an enumeration parameter value only allowing the values "Idle" and "Active"
#                  (as stored in the arxml file) to the corresponding numeric values:
#                   0 for "Idle" and 1 for "Active"; all other values lead to an exit with an error message.
#
# Parameters:
# $_[0]: Enumeration parameter value as stored in arxml file [IN]
# $_[1]: Error message if conversion failed [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetActiveIdleEnum
{
    # Store supplied information
    my $ecucEnumValue_s = $_[0];
    my $strErrorMessage_s  = $_[1];

    # Validate supplied parameter value and convert into numeric value
    my $result_s = 0;
    if ($ecucEnumValue_s eq 'Active')
    {
        $result_s = 1;
    }
    elsif ($ecucEnumValue_s eq 'Idle')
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
# GetDeviceType: Extracts the device type from a given ConnectedTo string.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: ConnectedTo string [IN]
#
# Example:
# Input:   "CJ950_1"
# Returns: "CJ950"
#----------------------------------------------------------------------------------------------------------------------

sub GetDeviceType
{
    my $nameAction_s   = $_[0];
    my $connectedTo_s  = $_[1];

    $connectedTo_s =~ m/(^[A-Z][A-Z,a-z,0-9]*?)_.*/;

    if(!defined $1)
    {
        conf_process::Exit("ERROR ($nameAction_s): $connectedTo_s is not a valid device type string!");
    }

    return $1;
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
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not exist!");
        }
        my $ecucKeyItem_ph = $ecucArrayInstance_ph->{$nameKeyItem_s};
        if (!exists($ecucKeyItem_ph->{'content'}))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not have content data!");
        }
        my $ecucKey_s = $ecucKeyItem_ph->{'content'};
        if (exists($result_h{$ecucKey_s}))
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                               "The item \"$ecucKey_s\" is contained more than once inside \"$nameArray_s\"!");
        }
        $result_h{$ecucKey_s} = $ecucArrayInstance_ph;
    }
    return %result_h;
}


#----------------------------------------------------------------------------------------------------------------------
# GetPostBuildVariantName: Extracts the variant name from the name of a postbuild data set.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Complete name of a post build data set [IN]
#
# Example:
# $_[1]:   "rba_IoSigDio_ConfigSet_4Cyl"
# Returns: "_4Cyl"
#----------------------------------------------------------------------------------------------------------------------

sub GetPostBuildVariantName
{
    # Store supplied information
    my $nameAction_s             = $_[0];
    my $namePostBuildDataSet_s   = $_[1];

    my $nameVariant_s;

    if ($namePostBuildDataSet_s =~ /^rba_IoSigDio_ConfigSet$/)
    {
        $nameVariant_s = "";
    }
    elsif ($namePostBuildDataSet_s =~ /^rba_IoSigDio_ConfigSet(_.+)$/)
    {
        $nameVariant_s = $1;
    }
    else
    {
        conf_process::Exit("ERROR ($nameAction_s): \"$namePostBuildDataSet_s\" ".
                           "is not a valid post-build configuration name!\n".
                           "Valid names are: rba_IoSigDio_ConfigSet or rba_IoSigDio_ConfigSet_<PostbuildName>.");
    }
    # Return the result
    return $nameVariant_s;
}

#----------------------------------------------------------------------------------------------------------------------
# SetActiveIdleEnum: Converts a boolean value to the strings "Idle" (if the given boolean value
#                    evaluates to false) or "Active" (otherwise).
#
# Parameters:
# $_[0]: Boolean value to be converted [IN]
#----------------------------------------------------------------------------------------------------------------------

sub SetActiveIdleEnum
{
    # Store supplied information
    my $ecucBooleanValue_s = $_[0];

    # Convert into string
    if ($ecucBooleanValue_s)
    {
        return 'Active';
    }
    else
    {
        return 'Idle';
    }
}

#----------------------------------------------------------------------------------------------------------------------
# GetAssignmentList: Checks for duplicated post build data sets and returns an assignment list.
#                    This list contain an assignment of each PB data set to a duplicated or unique PB data set.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetAssignmentList
{
  # Store supplied information and declare result hash
  my $nameAction_s  = $_[0];
  my $ecuc_ph       = $_[1];

  # Create an exclusion list with parameters not included in the anlaysis of indentical PB data sets
  # These parameters are excluded, because they are not used for the generation of rba_IoSigDio PB data files.
  my @exList_a = ('FileRef',
                  'Module',
                  'rba_IoSigDio_0CustSpecName',
                  'rba_IoSigDio_1ConnectedTo',
                  'rba_IoSigDio_1Direction',
                  'rba_IoSigDio_1DirectionChangeable',
                  'rba_IoSigDio_CalibAlterText',
                  'rba_IoSigDio_Calibratable',
                  'rba_IoSigDio_Diagnosis',
                  'rba_IoSigDio_InitState',
                  'rba_IoSigDio_InitStrategy',
                  'rba_IoSigDio_OutDiagCurrent',
                  'rba_IoSigDio_OutProtectStrategy' );

  # Get PB data set unique list
  my $ecucSubSetList_ph = conf_process::GetPbDataSetUniqueList ($ecuc_ph->{rba_IoSigDio_ConfigSet},\@exList_a);

  # Convert PB data set unique list into PB data assignment list
  my $assignmentList_ph = ();

  # loop over the PB data set unique list
  foreach my $currDataSetName_s (sort keys %{$ecucSubSetList_ph})
  {
    # copy data set name to the assignment list
    $assignmentList_ph->{$currDataSetName_s} = $currDataSetName_s;

    foreach my $currSubSetName_s (@{$ecucSubSetList_ph->{$currDataSetName_s}})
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
