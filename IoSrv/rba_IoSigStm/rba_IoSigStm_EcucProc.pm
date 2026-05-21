#<BASDKey>
#**********************************************************************************************************************
#
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2012. All rights reserved.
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

package rba_IoSigStm_EcucProc;
use strict;
use warnings;
use Switch;
use conf_process;

#**********************************************************************************************************************
# Actions
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# Forward: Forwards the required information to connected modules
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

    my $isDioAvailableContr_s = 0;
    # Create initial log entry
    my $nameAction_s = 'rba_IoSigStm_Forward';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoSigStm');

    my %ecucGeneral_h = ();
    my %ecucConfigSet_h = ();

    # Check if configuration is available
    if ( defined $ecuc_ph )
    {
        # Collect each container in separate hash variables
        %ecucGeneral_h = GetGeneral($nameAction_s, $ecuc_ph);
        my %ecucPsDevices_h = GetDevices($nameAction_s, $ecuc_ph);

        # Collect Signal container in respective signal hashes
        my %ecucPowerStages_h = GetPowerStages($nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucPsDevices_h);
        my %ecucIoSignals_h = GetSignals($nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucPsDevices_h,
                                            \$isDioAvailableContr_s, 'rba_IoSigStm_IoSignal');
        my %ecucControlSignals_h = GetSignals($nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucPsDevices_h,
                                            \$isDioAvailableContr_s, 'rba_IoSigStm_ControlSignal');
        # Merge the signal container hashes into a single hash variable
        %ecucConfigSet_h = GetConfigSet($nameAction_s, \%ecucPowerStages_h, \%ecucIoSignals_h,
                                            \%ecucControlSignals_h);
    }

    my @signalsConfigured_a = sort(keys(%{$ecucConfigSet_h{'SignalNames'}}));

    # If module is enabled, Forward data to devices
    if((defined($ecuc_ph)) && ($ecucGeneral_h{'rba_IoSigStm_DioApi'}) && ($#signalsConfigured_a >= 0 ))
    {
        # Forward data
        ForwardToDevices($nameAction_s, \%ecucConfigSet_h, \%ecucGeneral_h);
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
    my $dirSources_s = $_[1][0];
    my $dirHeaders_s = $_[1][1];
    my $dirScripts_s = $_[2];

    my $isDioAvailableContr_s = 0;
    # Create initial log entry
    my $nameAction_s = 'rba_IoSigStm_Generate';
    conf_process::Log("Starting action \"$nameAction_s\".");

    # Get the ECUC values for this module
    my $ecuc_ph = conf_process::Pop('rba_IoSigStm');

    my %ecucGeneral_h = ();
    my %ecucConfigSet_h = ();
    my %ecucDevice_h = ();
    $ecucDevice_h{'SIGDIO'} = {'rba_IoSigStm_DeviceCompName' => 'rba_IoSigDio',
                               'rba_IoSigStm_DeviceHeader'   => 'rba_IoSigDio.h'};
    if( defined($ecuc_ph) )
    {
        # Collect each container in separate hash variables
        %ecucGeneral_h = GetGeneral($nameAction_s, $ecuc_ph);
        my %ecucPsDevices_h = GetDevices($nameAction_s, $ecuc_ph);

        my %ecucPowerStages_h = GetPowerStages($nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucPsDevices_h);
        my %ecucIoSignals_h = GetSignals($nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucPsDevices_h,
                                            \$isDioAvailableContr_s, 'rba_IoSigStm_IoSignal');
        my %ecucControlSignals_h = GetSignals($nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucPsDevices_h,
                                            \$isDioAvailableContr_s, 'rba_IoSigStm_ControlSignal');
        # Merge the signal container hashes into single hash
        %ecucConfigSet_h = GetConfigSet($nameAction_s, \%ecucPowerStages_h, \%ecucIoSignals_h,
                                            \%ecucControlSignals_h);
    }

    my @signalsConfigured_a = sort(keys(%{$ecucConfigSet_h{'SignalNames'}}));

    # If module is enabled, call the generator methods
    if((defined($ecuc_ph)) && ($ecucGeneral_h{'rba_IoSigStm_DioApi'}) && ($#signalsConfigured_a >= 0 ))
    {
        # Invoke the actual generator methods
        GenerateCfgH($nameAction_s,  $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucConfigSet_h);
        GeneratePBcfgC($nameAction_s, $dirScripts_s, $dirSources_s, \%ecucDevice_h, \%ecucConfigSet_h);
        GeneratePBcfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucConfigSet_h);
    }
    else
    {
        # No EcucValues present for this module -> deactivate module
        conf_process::Log("Found empty module configuration -> deactivating module");

        # Generate Empty files when No Ecucvalues are present
        GenerateEmptyFiles( $nameAction_s, $dirHeaders_s );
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
# $_[1]: Reference to the signal configuration hash [IN]
# $_[2]: Reference to General configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------

sub ForwardToDevices
{
    # Store supplied information
    my $nameAction_s   = $_[0];
    my $ecucSignals_ph = $_[1];
    my $ecucGeneral_ph = $_[2];

    # rba_IoSigStm pushes the STM signal information to rba_IoSigDio Signal
    # and SignalRequest containers
    # Push happens only if rba_IoSigDio is enabled (From General container)
    if($ecucGeneral_ph->{'rba_IoSigStm_DioApi'})
    {
        my $ecucDeviceCompName_s = 'rba_IoSigDio';

        my %signalDirType_h;
        my $isFirstDataSet = 0;
        # Loop over all post-build data sets
        foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
        {
            # Extract the variant name from the data set name
            my $nameVariant_s = GetPostBuildVariantName($nameAction_s, $nameDataSet_s);

            # Loop over all signals in the current post-build data set
            my @ecucDeviceSignals_a  = ();
            my @ecucPowerStage_a = ();
            my @ecucStartSignals_a = ();
            my @ecucControlSignals_a = ();
            foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}})))
            {
                # Get the signal Id to differentiate the signals
                # (0,1) - PowerStages
                # (2,3) - IO Signals
                # (4-8) - Control Signals
                my $signalId_s = $ecucSignals_ph->{'SignalId'}->{$nameSignal_s};

                # Get the ConnectedTo information of the signal
                my $ecucSignalConnectedTo_pa;
                my $ecucSignalConnectedTo_s;
                my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
                # "ConnectedTo" information will be an array reference for PowerStage signals and
                # Scalar value for IO and Control Signals
                if($signalId_s <= 1)
                {
                    $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigStm_1ConnectedTo'};
                }
                else
                {
                    $ecucSignalConnectedTo_s = $ecucSignal_ph->{'rba_IoSigStm_1ConnectedTo'};
                }

                my @ecucSignalConnectors_a;
                # Create a hash to push it to rba_IoSigDio_Signal container
                my %ecucSignalPushData_h = (
                    $ecucDeviceCompName_s . '_Signal__KEY'  => { 'content' => $nameSignal_s }
                );

                # Form an array for the Connector information
                if(defined($ecucSignalConnectedTo_pa))
                {
                    for (my $idxConnector_s = 0; $idxConnector_s < @{$ecucSignalConnectedTo_pa};
                            $idxConnector_s++)
                    {
                        my %ecucSignalConnector_h = ( 'content' =>
                                                       $ecucSignalConnectedTo_pa->[$idxConnector_s]);
                        push(@ecucSignalConnectors_a, \%ecucSignalConnector_h);
                    }
                }
                else
                {
                    my %ecucSignalConnector_h = ( 'content' => $ecucSignalConnectedTo_s);
                    push(@ecucSignalConnectors_a, \%ecucSignalConnector_h);
                }
                $ecucSignalPushData_h{$ecucDeviceCompName_s . '_1ConnectedTo'}  = \@ecucSignalConnectors_a;

                # If the parameter exists in the container, collect and forward it to the respective modules
                # Else, update the parameters with default values
                if ( exists ($ecucSignal_ph->{'rba_IoSigStm_InitState'}))
                {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_InitState'} =
                        { 'content' => $ecucSignal_ph->{'rba_IoSigStm_InitState'} };
                }
                else
                {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_InitState'} = { 'content' => 'Idle' };
                }
                if ( exists ($ecucSignal_ph->{'rba_IoSigStm_1Invert'}))
                {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_1Invert'} =
                        { 'content' => $ecucSignal_ph->{'rba_IoSigStm_1Invert'} };
                }
                else
                {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_1Invert'} = { 'content' => 0 };
                }
                if (exists($ecucSignal_ph->{'rba_IoSigStm_0CustSpecName'}))
                {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_0CustSpecName'} =
                        { 'content' => $ecucSignal_ph->{'rba_IoSigStm_0CustSpecName'} };
                }
                else
                {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_0CustSpecName'} = { 'content' => $nameSignal_s };
                }
                if (exists($ecucSignal_ph->{'rba_IoSigStm_OutProtectStrategy'}))
                {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_OutProtectStrategy'} =
                        { 'content' => $ecucSignal_ph->{'rba_IoSigStm_OutProtectStrategy'} };
                }
                else
                {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_OutProtectStrategy'} = { 'content' => 'NoProtect' };
                }
                # If Out Diagnostic current is defined, forward the value. Else this parameter is not forwarded.
                if (defined($ecucSignal_ph->{'rba_IoSigStm_OutDiagCurrent'}))
                {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_OutDiagCurrent'} =
                        { 'content' => $ecucSignal_ph->{'rba_IoSigStm_OutDiagCurrent'} };
                }

                # Set Init strategy for STM power stage signals always as "PowerOn Reset" to avoid
                # power stage reset during cranking
                if($signalId_s <= 1)
                {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_InitStrategy'} = { 'content' => 'PwrOnReset' };
                }

                # Set Direction Changeable to always false for all STM signals
                $ecucSignalPushData_h{$ecucDeviceCompName_s . '_1DirectionChangeable'} = { 'content' => 'false' };

                # Based on the signal type, set the direction for the signals
                # For PowerStage, StartLatch and HTO - Output
                # For other Control signals - Input
                if (exists($ecucSignal_ph->{'rba_IoSigStm_0SignalType'}))
                {
                    if (($ecucSignal_ph->{'rba_IoSigStm_0SignalType'} =~ /StartLatch/) ||
                        ($ecucSignal_ph->{'rba_IoSigStm_0SignalType'} =~ /HTO/))
                    {
                        $ecucSignalPushData_h{$ecucDeviceCompName_s . '_1Direction'} = { 'content' => 'Output' };
                    }
                    else
                    {
                        $ecucSignalPushData_h{$ecucDeviceCompName_s . '_1Direction'} = { 'content' => 'Input' };
                    }
                }
                else
                {
                    $ecucSignalPushData_h{$ecucDeviceCompName_s . '_1Direction'} = { 'content' => 'Output' };
                }

                if(!$isFirstDataSet)
                {
                    $signalDirType_h{$nameSignal_s} = $ecucSignalPushData_h{$ecucDeviceCompName_s . '_1Direction'}
                                                                                                         {'content'};
                }

                # Collect the Diagnosis information for Power Stage signals
                if (!exists($ecucSignal_ph->{'rba_IoSigStm_0SignalType'}))
                {
                    if($ecucSignal_ph->{'rba_IoSigStm_Diagnosis'})
                    {
                        my %ecucSignalDiagData_h;
                        $ecucSignalDiagData_h{$ecucDeviceCompName_s . '_Diagnosis__KEY'} = $ecucDeviceCompName_s .
                                                                                               '_Diagnosis';

                        # DiagTestPulse is not required for power stages. So it is always set to false
                        $ecucSignalDiagData_h{$ecucDeviceCompName_s . '_DiagTestPulse'} = { 'content' => 'false' };

                        $ecucSignalDiagData_h{$ecucDeviceCompName_s . '_DiagTestPulseDurActive'} = { 'content' =>
                                                                $ecucSignal_ph->{'rba_IoSigStm_DiagnosisProperties'}
                                                              ->{'rba_IoSigStm_DiagTestPulseDurActive'} };

                        $ecucSignalDiagData_h{$ecucDeviceCompName_s . '_DiagTestPulseDurIdle'} = { 'content' =>
                                                                $ecucSignal_ph->{'rba_IoSigStm_DiagnosisProperties'}
                                                              ->{'rba_IoSigStm_DiagTestPulseDurIdle'} };

                        # Other monitored component setting (optional parameter without default)
                        my $diagOtherMonitoredComp_s = $ecucSignal_ph->{'rba_IoSigStm_DiagnosisProperties'}
                                                                     ->{'rba_IoSigStm_DiagMonitoredCompOther'};
                        if (defined ($diagOtherMonitoredComp_s) )
                        {
                            $ecucSignalDiagData_h{$ecucDeviceCompName_s . '_DiagMonitoredCompOther'}{'content'} =
                                $diagOtherMonitoredComp_s;
                        }

                        # Monitored component setting (optional parameter without default)
                        my $diagMonitoredComp_s = $ecucSignal_ph->{'rba_IoSigStm_DiagnosisProperties'}
                                                                   ->{'rba_IoSigStm_DiagMonitoredComp'};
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
                            $diagDynDemEvent_s = $ecucSignal_ph->{'rba_IoSigStm_DiagnosisProperties'}
                                                               ->{'rba_IoSigStm' . $diagDynDemEventParameter_s};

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
                          $diagFaultDemEvent_s = $ecucSignal_ph->{'rba_IoSigStm_DiagnosisProperties'}
                                                              ->{'rba_IoSigStm' . $diagFaultDemEventParameter_s}
                                                              ->{'content'};
                          if ( defined($diagFaultDemEvent_s) )
                          {
                              $ecucSignalDiagData_h{$ecucDeviceCompName_s . $diagFaultDemEventParameter_s} =
                                  $diagFaultDemEvent_s;
                          }
                      }
                      $ecucSignalPushData_h{$ecucDeviceCompName_s . '_Diagnosis'} = \%ecucSignalDiagData_h;
                    }
                }
                push (@ecucDeviceSignals_a, \%ecucSignalPushData_h);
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
                                                                                 $nameVariant_s }
                }
            );
            $ecucDevicePushData_h {$ecucDeviceCompName_s . '_ConfigSet'}
                    {$ecucDeviceCompName_s . '_Signal' }                = \@ecucDeviceSignals_a;

            conf_process::Push('rba_IoSigStm',
                                [$ecucDeviceCompName_s],
                                [\%ecucDevicePushData_h],
                                "/RB/RBA/$ecucDeviceCompName_s/EcucModuleDefs");
            $isFirstDataSet = 1;
        }

        # For rba_IoSigDio_SignalRequest container, Collect the Direction for all STM signals
        # and push it to rba_IoSigDio
        my @ecucDeviceSignalReq_a;
        foreach my $signalName_s (sort(keys(%signalDirType_h)))
        {
            my %ecucSignalReqPushData_h = (
                $ecucDeviceCompName_s . '_SignalRequest__KEY'  => { 'content' => $signalName_s });

            $ecucSignalReqPushData_h{$ecucDeviceCompName_s . '_1Direction'} =
                                                          {'content' => $signalDirType_h{$signalName_s}};
            $ecucSignalReqPushData_h{$ecucDeviceCompName_s . '_1DirectionChangeable'} = {'content' => 'false'};

            push (@ecucDeviceSignalReq_a, \%ecucSignalReqPushData_h);
        }
        my %ecucDevicePushDataReq_h = (
                $ecucDeviceCompName_s . '__KEY'      => { 'content' => $ecucDeviceCompName_s },
                $ecucDeviceCompName_s . '_SignalRequest' => \@ecucDeviceSignalReq_a
        );

        conf_process::Push('rba_IoSigStm',
                            [$ecucDeviceCompName_s],
                            [\%ecucDevicePushDataReq_h],
                            "/RB/RBA/$ecucDeviceCompName_s/EcucModuleDefs");
    }

    # rba_IoSigStm pushes PowerStage signal name and Signal Id to rba_IoSigIfAdapt_Stm
    # Push happens only if rba_IoSigIfAdapt_Stm is enabled (From General container)
    if($ecucGeneral_ph->{'rba_IoSigStm_IoSigIfAdapt_StmApi'})
    {
        my $ecucIfAdaptCompName_s = 'rba_IoSigIfAdapt_Stm';

        my @ecucIfAdaptSignal_a;
        foreach my $signalNameIfAdapt_s (sort(keys(%{$ecucSignals_ph->{'SignalId'}})))
        {
            my $signalId_s = $ecucSignals_ph->{'SignalId'}->{$signalNameIfAdapt_s};

            if($signalId_s <= 1)
            {
                my %ecucPowerStagePushData_h = (
                    $ecucIfAdaptCompName_s . '_Ps__KEY'  => { 'content' => $signalNameIfAdapt_s });
                $ecucPowerStagePushData_h{$ecucIfAdaptCompName_s . '_SignalId'} = { 'content' => $signalId_s };
                push (@ecucIfAdaptSignal_a, \%ecucPowerStagePushData_h);
            }
        }
        my %ecucIfAdaptPushData_h = (
                $ecucIfAdaptCompName_s . '__KEY'      => { 'content' => $ecucIfAdaptCompName_s },
                $ecucIfAdaptCompName_s . '_Ps' => \@ecucIfAdaptSignal_a
        );

       conf_process::Push('rba_IoSigStm',
                           [$ecucIfAdaptCompName_s],
                           [\%ecucIfAdaptPushData_h],
                          "/RB/RBA/$ecucIfAdaptCompName_s/EcucModuleDefs");
    }
}

#**********************************************************************************************************************
# Generator methods
#**********************************************************************************************************************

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

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigStm_Cfg.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigStm', $dirSource_s . $nameTemplateFile_s);

    # Fill out the RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT setting
    my $ecucDevErrorDetect_s = ($ecucGeneral_ph->{'rba_IoSigStm_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF';
    $ecucDevErrorDetect_s = CreateDefine('RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT',$ecucDevErrorDetect_s);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_CFG_DEV_ERROR_DETECT\/>\n/$ecucDevErrorDetect_s/;

    # Fill out the RBA_IOSIGSTM_CFG_VERSION_INFO_API setting
    my $ecucVersionInfoApi_s = ($ecucGeneral_ph->{'rba_IoSigStm_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF';
    $ecucVersionInfoApi_s = CreateDefine('RBA_IOSIGSTM_CFG_VERSION_INFO_API',$ecucVersionInfoApi_s);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_CFG_VERSION_INFO_API\/>\n/$ecucVersionInfoApi_s/;

    # Fill out the RBA_IOSIGDIO_MODULE_ACTIVE setting
    my $ecucSigDioApi_s = ($ecucGeneral_ph->{'rba_IoSigStm_DioApi'} != 0) ? 'STD_ON' : 'STD_OFF';
    $ecucSigDioApi_s = CreateDefine('RBA_IOSIGSTM_SIGDIO_CFG_MODULE_ACTIVE',$ecucSigDioApi_s);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_SIGDIO_CFG_MODULE_ACTIVE\/>\n/$ecucSigDioApi_s/;

    # Fill out the RBA_IOSIGSTM_CFG_DEVICE_TYPES section with 'RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED'
    my $codeDeviceTypeDefines_s = '';
    my $numDeviceTypeDefines_s  = 0xFFFF;

    $codeDeviceTypeDefines_s .= CreateDefine("RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED", $numDeviceTypeDefines_s. "U" .
                                              " // Max value to avoid signal Id mismatch issues");

    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_CFG_DEVICE_TYPES\/>\n/$codeDeviceTypeDefines_s/;

    # Fill out the RBA_IOSIGSTM_CFG_NUM_SIGNALS setting
    # Total number of signals is always 9
    my $maxSignals_s = 9;
    my $numSignals_s = CreateDefine('RBA_IOSIGSTM_CFG_NUM_SIGNALS', $maxSignals_s);

    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_CFG_NUM_SIGNALS\/>\n/$numSignals_s/;

    # Fill out the RBA_IOSIGSTM_CFG_SIGNAL_NAMES section
    # There is no dynamic numbering of signals.
    my $codeSignalNameDefines_s ='#define rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1           0
#define rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2           1
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Start              2
#define rba_IoSigStmConf_rba_IoSigStm_Signal_tHold              3
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Lock               4
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Wda                5
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Kl15               6
#define rba_IoSigStmConf_rba_IoSigStm_Signal_StartLatch         7
#define rba_IoSigStmConf_rba_IoSigStm_Signal_Hto                8';

#    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_CFG_SIGNAL_NAMES\/>\n/$codeSignalNameDefines_s/;
    $codeSignalNameDefines_s .= "\n\n";
    $codeSignalNameDefines_s .= '//Defines for call from the Application'."\n";
    my %sortSigName_h = %{$ecucSignals_ph->{'SignalId'}};
    my @sortedSigNames_a = sort { $sortSigName_h{$a} <=> $sortSigName_h{$b} } keys %sortSigName_h;

    # For the call from Application, the defines are used with the signal names configured
    # This will be used only for application call
    foreach my $nameSignal_s (@sortedSigNames_a)
    {
        my $nameSignalCustSpec_s   = $ecucSignals_ph->{'SignalNames'}->{$nameSignal_s}; # Get customer-specific name
        my $numSignalNameDefines_s = $ecucSignals_ph->{'SignalId'}->{$nameSignal_s};    # Get signal identifier
        my $definedSignalName_s;
        # Based on the signal Id, respective defines of static signal numbering are assigned
        switch($numSignalNameDefines_s)
        {
            case 0
            {
                $definedSignalName_s = "rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_1";
            }
            case 1
            {
                $definedSignalName_s = "rba_IoSigStmConf_rba_IoSigStm_Signal_PwrStg_2";
            }
            case 2
            {
                $definedSignalName_s = "rba_IoSigStmConf_rba_IoSigStm_Signal_Start";
            }
            case 3
            {
                $definedSignalName_s = "rba_IoSigStmConf_rba_IoSigStm_Signal_tHold";
            }
            case 4
            {
                $definedSignalName_s = "rba_IoSigStmConf_rba_IoSigStm_Signal_Lock";
            }
            case 5
            {
                $definedSignalName_s = "rba_IoSigStmConf_rba_IoSigStm_Signal_Wda";
            }
            case 6
            {
                $definedSignalName_s = "rba_IoSigStmConf_rba_IoSigStm_Signal_Kl15";
            }
            case 7
            {
                $definedSignalName_s = "rba_IoSigStmConf_rba_IoSigStm_Signal_StartLatch";
            }
            case 8
            {
                $definedSignalName_s = "rba_IoSigStmConf_rba_IoSigStm_Signal_Hto";
            }
            default
            {
                # Cannot have any id other than 0 - 8
                # Do Nothing.
                ;
            }
        }
        my $sigNameComp_s = "rba_IoSigStmConf_rba_IoSigStm_Signal_".$nameSignal_s;

        if ( $sigNameComp_s ne $definedSignalName_s )
        {
            $codeSignalNameDefines_s .= "// Customer-specific name: $nameSignalCustSpec_s"."\n";
            $codeSignalNameDefines_s .= CreateDefine("rba_IoSigStmConf_rba_IoSigStm_Signal_".$nameSignal_s,
                                        $definedSignalName_s);
        }
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_CFG_SIGNAL_NAMES\/>\n/$codeSignalNameDefines_s/;

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigStm_Cfg.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#---------------------------------------------------------------------------------------------------
# GenerateEmptyFiles: Generates empty template files
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Destination directory for the generated file [IN]
#---------------------------------------------------------------------------------------------------

sub GenerateEmptyFiles
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirDestination_s = $_[1];

    # Create empty file rba_IoSigStm_PBcfg.c
    my $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
    my $nameGenFile_s = 'rba_IoSigStm_PBcfg.c';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

    # Create empty file rba_IoSigStm_PBcfg.h
    $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
    $nameGenFile_s = 'rba_IoSigStm_PBcfg.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

    # Create file rba_IoSigStm_Cfg.h
    $contentsGenFile_s = "#ifndef RBA_IOSIGSTM_CFG_H\n";
    $contentsGenFile_s .= "#define RBA_IOSIGSTM_CFG_H\n";
    $contentsGenFile_s .= "\n";
    $contentsGenFile_s .= CreateDefine( 'RBA_IOSIGSTM_CFG_MODULE_ACTIVE', 'STD_OFF' );
    $contentsGenFile_s .= "\n#endif";
    $nameGenFile_s = 'rba_IoSigStm_Cfg.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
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
#----------------------------------------------------------------------------------------------------------------------

sub GeneratePBcfgC
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $ecucDevices_ph   = $_[3];
    my $ecucSignals_ph   = $_[4];

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigStm_PBcfg.ct';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigStm', $dirSource_s . $nameTemplateFile_s);

    # Fill out the RBA_IOSIGSTM_CFG_DEVICE_INCLUDES section
    my $codeDeviceIncludes_s = '';
    foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
    {
        my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigStm_DeviceHeader'};
        my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigStm_DeviceCompName'};
        $codeDeviceIncludes_s .= "#include \"$ecucDeviceHeader_s\"\n";
        $codeDeviceIncludes_s .= "#if (!defined(" . uc($ecucDeviceCompName_s) .
                                 "_AR_RELEASE_MAJOR_VERSION) || \\\n    (" . uc($ecucDeviceCompName_s) .
                                 "_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGSTM_AR_RELEASE_MAJOR_VERSION))\n";
        $codeDeviceIncludes_s .= "# error \"AUTOSAR major version undefined or mismatched\"\n";
        $codeDeviceIncludes_s .= "#endif\n";
        $codeDeviceIncludes_s .= "#if (!defined(" . uc($ecucDeviceCompName_s) .
                                 "_AR_RELEASE_MINOR_VERSION) || \\\n    (" . uc($ecucDeviceCompName_s) .
                                 "_AR_RELEASE_MINOR_VERSION != RBA_IOSIGSTM_AR_RELEASE_MINOR_VERSION))\n";
        $codeDeviceIncludes_s .= "# error \"AUTOSAR minor version undefined or mismatched\"\n";
        $codeDeviceIncludes_s .= "#endif\n";
        $codeDeviceIncludes_s .= "\n";
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_CFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

    # Fill out the RBA_IOSIGSTM_ID_PBCFG_DATASETS section
    my $datasetId_s = '';
    my $datasetIdValue_s = 0;
    foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
    {
        $datasetId_s .= "// Index of data set \"$nameDataSet_s\"\n";
        $datasetId_s .= "const rba_IoSigStm_ConfigType ".$nameDataSet_s." = ".$datasetIdValue_s.";\n";

        $datasetIdValue_s = $datasetIdValue_s + 1;
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

    # Fill out the RBA_IOSIGSTM_CFG_SIGNAL_LISTS section
    my $codeSignalLists_s = '';
    my $numSignals_s = keys(%{$ecucSignals_ph->{'SignalNames'}});

    # Check for existence of signal configuration
    if ( $numSignals_s > 0)
    {
        # Sort the signals based on the the signal ids
        my %sortSigName_h = %{ $ecucSignals_ph->{ 'SignalId' } };
        my @sortedSigNames_a = sort { $sortSigName_h{$a} <=> $sortSigName_h{$b} } keys %sortSigName_h;
        my @sort_a;
        my @signalNames_a;

        my $ecucDeviceCompName_s = $ecucDevices_ph->{'SIGDIO'}->{'rba_IoSigStm_DeviceCompName'};
        # For each signal configured, create a structure with signal Id, Device Id and Inversion value
        foreach my $nameSignal_s (@sortedSigNames_a)
        {
            # Form the signal name as defined in rba_IoSigDio module
            my $signalNameLists_s = $ecucDeviceCompName_s . "Conf_" .
                                      $ecucDeviceCompName_s . "_Signal_" . $nameSignal_s;

            my $signalLoc_s = $sortSigName_h{$nameSignal_s};
            #push @signalNames_a, $signalNameLists_s;
            $signalNames_a[$signalLoc_s] = $signalNameLists_s;
            $sort_a[$signalLoc_s] = $nameSignal_s;
        }
        # Collect the structure names, which can be used in header file
        $codeSignalLists_s .= "\n";
        $codeSignalLists_s .= "// Array of all signals names used\n";
        $codeSignalLists_s .= "static const rba_IoSigStm_idSignal_tu16 rba_IoSigStm_ConfigSet_" .
                              "SignalNames_au16[RBA_IOSIGSTM_CFG_NUM_SIGNALS] =\n";
        $codeSignalLists_s .= "{\n";

        my $lastValidValue_s;
        my $maxSignals_s = 9;
        for ( my $count = 0; $count< $maxSignals_s; $count++)
        {
            if(!defined ($signalNames_a[$count]))
            {
                $signalNames_a[$count] = 'RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED';
                $codeSignalLists_s .= "    RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED".",\n";
            }
            else
            {
                my $strLength_s = length ($signalNames_a[$count]);
                my $spaceLength_s = " " x (63 - $strLength_s);
                $codeSignalLists_s .= "    ".$signalNames_a[$count].",".$spaceLength_s.
                                      "// Signal \"$sort_a[$count]\""."\n";
            }
            $lastValidValue_s = $signalNames_a[$count];
        }

        $codeSignalLists_s .= "};\n";
        # Delete last comma
        if($lastValidValue_s ne 'RBA_IOSIGSTM_SIGNAL_NOT_CONFIGURED')
        {
            $codeSignalLists_s =~ s/$lastValidValue_s,/$lastValidValue_s /s;
        }
        else
        {
            $codeSignalLists_s =~ s/$lastValidValue_s,\n\}/$lastValidValue_s\n\}/s;
        }
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_CFG_SIGNAL_LISTS\/>/$codeSignalLists_s/;

    # Fill out the RBA_IOSIGSTM_CFG_DATA_SETS section
    my $codeDataSets_s = '';
    $codeDataSets_s .= "\n";
    $codeDataSets_s .= "const rba_IoSigStm_PbConfig_tst rba_IoSigStm_PbConfigTable_st" . " =\n";
    $codeDataSets_s .= "{\n";
    # Check for existence of signal configuration
    if ( $numSignals_s > 0)
    {
        $codeDataSets_s .= "    rba_IoSigStm_ConfigSet_SignalNames_au16";
    }
    else
    {
        # Create Nullpointer to avoid declaration of array with size zero
        $codeDataSets_s .= "    NULL_PTR";
    }
    $codeDataSets_s .= "\n};\n";

    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_CFG_DATA_SETS\/>/$codeDataSets_s/;

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigStm_PBcfg.c';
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
    my $nameTemplateFile_s = 'rba_IoSigStm_PBcfg.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigStm', $dirSource_s . $nameTemplateFile_s);

    my $numDataSet_s = keys(%{$ecucSignals_ph->{'DataSetsSignals'}});
    # Fill out the RBA_IOSIGSTM_CFG_DATA_SETS section
    my $codeDataSets_s = '';
    my $nameVariant_s;
    my $datasetNewId_s;
    foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
    {
        $codeDataSets_s .= "\n";
        $codeDataSets_s .= "extern const rba_IoSigStm_ConfigType " . $nameDataSet_s . ";\n";

        if ($numDataSet_s > 1)
        {
            $nameVariant_s = GetPostBuildVariantName($nameAction_s, $nameDataSet_s);
        }
        else
        {
            $nameVariant_s = '';
        }
        $datasetNewId_s .= CreateDefine('rba_IoSigStm_Config'.$nameVariant_s, $nameDataSet_s);
    }

    $codeDataSets_s .= "\n";
    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_ID_PBCFG_DATASETS\/>\n/$codeDataSets_s/;

    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_NEWID_PBCFG_DATASETS\/>\n/$datasetNewId_s/;

    my $numCodeData_s = CreateDefine('RBA_IOSIGSTM_NUM_CONFIGSETS', $numDataSet_s);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_NUM_PBCFG_DATASETS\/>\n/$numCodeData_s/;

    # Fill out the RBA_IOSIGSTM_PBCFG_DATASETS section
    my $datasetTable_s = '';
    $datasetTable_s = "extern const rba_IoSigStm_PbConfig_tst rba_IoSigStm_PbConfigTable_st;\n";
    $contentsGenFile_s =~ s/<\/RBA_IOSIGSTM_PBCFG_DATASETS\/>\n/$datasetTable_s/;

    # Write the filled out template to the output file
    my $nameGenFile_s = 'rba_IoSigStm_PBcfg.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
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
    my $ecucPsDevice_pa = $ecuc_ph->{'rba_IoSigStm_PsDevice'};

    %result_h = GetHashFromKeyedArray($nameAction_s, $ecucPsDevice_pa, 'rba_IoSigStm_PsDevice',
                                      'rba_IoSigStm_PsDevice__KEY');
    my $numDevices_s = keys(%result_h);

    if($numDevices_s)
    {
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
            my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoSigStm_DeviceCompName'};
            if (!defined($ecucDeviceCompName_ph))
            {
                conf_process::Exit("ERROR ($nameAction_s):".
                                   "No driver component name found for device \"$nameDevice_s\"!");
            }
            my $ecucDeviceCompName_s = $ecucDeviceCompName_ph->{'content'};
            if ((length($ecucDeviceCompName_s) == 0) || ($ecucDeviceCompName_s !~ /[A-Za-z][A-Za-z0-9_]*/))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "The driver component name for device \"$nameDevice_s\" ".
                                   "contains invalid characters or is empty!");
            }

            # Validate and store device Connector pin information
            my $ecucPsConnector_pa = $ecucDevice_ph->{'rba_IoSigStm_PsConnector'};
            if (!defined($ecucPsConnector_pa))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                     "No Connector pin information found for device \"$nameDevice_s\"!");
            }

            if (ref($ecucPsConnector_pa) ne 'ARRAY')
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                     "Connector pin information found for device \"$nameDevice_s\" is an Array!");
            }

            my @psConnectors_a = ();
            foreach my $psConnectorPin_ph (@{$ecucPsConnector_pa})
            {
                push ( @psConnectors_a, $psConnectorPin_ph->{'content'} );
            }

              delete $result_h{$nameDevice_s};

            # Validation of this device is finished
            # -> replace the original device data structure with the simplified structure prepared above
            $result_h{$ecucDeviceCompName_s} = \@psConnectors_a;
        }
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
    if (!defined($ecuc_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
    }

    # Validate whether General container is present
    if (!exists($ecuc_ph->{'rba_IoSigStm_General'}))
    {
        conf_process::Exit("ERROR ($nameAction_s): No General Container found!");
    }

    # Get general information from ECUC values
    my $ecucGeneral_ph = $ecuc_ph->{'rba_IoSigStm_General'};

    # Validate and store the development error detection switch
    my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoSigStm_DevErrorDetect'};
    if (!defined($ecucDevErrorDetect_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
    }
    $result_h{'rba_IoSigStm_DevErrorDetect'} = conf_process::GetBoolean($ecucDevErrorDetect_ph->{'content'});

    # Validate and store the IoSigDio API switch
    my $ecucDioApi_ph = $ecucGeneral_ph->{'rba_IoSigStm_DioApi'};
    if (!defined($ecucDioApi_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No IoSigDio setting found!");
    }
    $result_h{'rba_IoSigStm_DioApi'} = conf_process::GetBoolean($ecucDioApi_ph->{'content'});

    # Validate and store the IoSigIfAdapt_Stm switch
    my $ecucSigIfAdapt_StmApi_ph = $ecucGeneral_ph->{'rba_IoSigStm_IoSigIfAdapt_StmApi'};
    if (!defined($ecucSigIfAdapt_StmApi_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No IoSigIfAdapt_Stm setting found!");
    }
    $result_h{'rba_IoSigStm_IoSigIfAdapt_StmApi'} = conf_process::GetBoolean($ecucSigIfAdapt_StmApi_ph->{'content'});

    # Validate and store the version info API switch
    my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoSigStm_VersionInfoApi'};
    if (!defined($ecucVersionInfoApi_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
    }
    $result_h{'rba_IoSigStm_VersionInfoApi'} = conf_process::GetBoolean($ecucVersionInfoApi_ph->{'content'});

    # Return result
    return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPowerStages: Checks the validity of the configured Power Stages and stores them in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
# $_[3]: Reference to (already prepared) device information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetPowerStages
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
    my $ecucDataSets_pa = $ecuc_ph->{'rba_IoSigStm_ConfigSet'};
    my %ecucDataSetsSignals_h;
    %ecucDataSetsSignals_h = GetHashFromKeyedArray($nameAction_s,
                                                   $ecucDataSets_pa,
                                                   'rba_IoSigStm_ConfigSet',
                                                   'rba_IoSigStm_ConfigSet__KEY');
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

        # Get the Power Stages of this data set from ECUC values and store them in normalized form
        my $ecucPowerStages_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoSigStm_PowerStageSignal'};
        my %ecucPowerStages_h = GetHashFromKeyedArray($nameAction_s,
                                                  $ecucPowerStages_pa,
                                                  'rba_IoSigStm_PowerStageSignal',
                                                  'rba_IoSigStm_PowerStageSignal__KEY');
        my $numPowerStages_s = keys(%ecucPowerStages_h);
        # Maximum of 2 power stages can only be configured.
        if ($numPowerStages_s > 2)
        {
            conf_process::Exit("ERROR ($nameAction_s): ".
                           "The data set name \"$nameDataSet_s\" contains more than 2 power stages configured!");
        }
        $ecucDataSetsSignals_h{$nameDataSet_s} = \%ecucPowerStages_h;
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
    my %signalId_h;
    foreach my $nameSignal_s (sort(keys(%dataSetsPerSignal_h)))
    {
        # The value of the hash element will be filled below with the effective signal name
        # (which is potentially customer-specific)
        $nameSignals_h{$nameSignal_s} = undef;
    }

    # Validate signal-specific settings (also across data sets where necessary)
    my $isFirstDataSet_s = 1;
    foreach my $nameDataSet_s (sort(keys(%ecucDataSetsSignals_h)))
    {
        foreach my $nameSignal_s (sort(keys(%{$ecucDataSetsSignals_h{$nameDataSet_s}})))
        {
            my $ecucPowerStage_ph = $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s};
            my %ecucPowerStage_h;

            # Validate and store customer-specific name
            my $ecucSignalCustSpecName_ph = $ecucPowerStage_ph->{'rba_IoSigStm_0CustSpecName'};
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
                if ((length($nameSignalCustSpec_s) == 0) || ($nameSignalCustSpec_s =~ /[^A-Za-z0-9_]/))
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
                $ecucPowerStage_h{'rba_IoSigStm_0CustSpecName'} = $nameSignalCustSpec_s;
            }

            # Validate and store connectors
            my $ecucSignalConnectedTo_pa = $ecucPowerStage_ph->{'rba_IoSigStm_1ConnectedTo'};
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

                # Validation of ConnectedTo information for PowerStages, if the PowerStage signal is
                # not connected to NULL
                if($ecucSignalDeviceType_s ne 'NULL')
                {
                    # Check whether a device exists for each device type
                    if (!exists($ecucDevices_ph->{$ecucSignalDeviceType_s}))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): ".
                                           "The device type \"$ecucSignalDeviceType_s\" ".
                                           "configured for signal \"$nameSignal_s\" ".
                                           "in data set \"$nameDataSet_s\" does not exist in this project!");
                    }

                    # Connector pin validation
                    if($ecucSignalConnectedTo_s =~ /($ecucSignalDeviceType_s)_.*_(.*)/)
                    {
                        my $connectorPin_s = $2;
                        my $pinsConnected_pa = $ecucDevices_ph->{$ecucSignalDeviceType_s};
                        my $setFlag_s = 0;

                        foreach my $i (@{$pinsConnected_pa})
                        {
                            if($i == $connectorPin_s)
                            {
                                $setFlag_s = 1;
                            }
                        }

                        if(!$setFlag_s)
                        {
                            conf_process::Exit("ERROR ($nameAction_s): ".
                                               "The ConnectedTo information of device type \"$ecucSignalDeviceType_s\"".
                                               "is not matching to the Device pin information in DevicePs container!");
                        }
                    }
                    else
                    {
                        conf_process::Exit("ERROR ($nameAction_s): ".
                                           "The ConnectedTo information of device type \"$ecucSignalDeviceType_s\" ".
                                           "is not in proper format!");
                    }
                }

                push(@signalConnectors_a, $ecucSignalConnectedTo_s);

                # Check whether all connections for a signal specify the same device
                if ($ecucSignalDeviceType_s ne GetDeviceType($nameAction_s, $signalConnectors_a[0]))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "Not all connections configured for signal \"$nameSignal_s\" ".
                                       "in data set \"$nameDataSet_s\" specify the same device!");
                }
            }
            $ecucPowerStage_h{'rba_IoSigStm_1ConnectedTo'} = \@signalConnectors_a;

            # Validate and store inversion setting
            my $ecucSignalInvert_ph = $ecucPowerStage_ph->{'rba_IoSigStm_1Invert'};
            my $ecucSignalInvert_s = 0; # default value from ParamDef
            if (defined($ecucSignalInvert_ph))
            {
                $ecucSignalInvert_s = conf_process::GetBoolean($ecucSignalInvert_ph->{'content'});
            }
            $ecucPowerStage_h{'rba_IoSigStm_1Invert'} = $ecucSignalInvert_s;

            # Validate and store init state setting
            my $ecucSignalInitState_ph = $ecucPowerStage_ph->{'rba_IoSigStm_InitState'};
            # Idle: default value from ParamDef
            my $ecucSignalInitState_s = 'Idle';

            if (defined($ecucSignalInitState_ph))
            {
                $ecucSignalInitState_s = $ecucSignalInitState_ph->{'content'};
            }
            $ecucPowerStage_h{'rba_IoSigStm_InitState'} = $ecucSignalInitState_s;

            # Validate and store output diagnostic current setting
            my $ecucSignalOutDiagCurrent_ph = $ecucPowerStage_ph->{'rba_IoSigStm_OutDiagCurrent'};
            my $ecucSignalOutDiagCurrent_s;
            if (defined($ecucSignalOutDiagCurrent_ph))
            {
                $ecucSignalOutDiagCurrent_s = conf_process::GetBoolean($ecucSignalOutDiagCurrent_ph->{'content'});
            }
            $ecucPowerStage_h{'rba_IoSigStm_OutDiagCurrent'} = $ecucSignalOutDiagCurrent_s;

            # Validate and store output protection strategy setting (optional parameter without default)
            my $ecucSignalOutProtStrategy_ph = $ecucPowerStage_ph->{'rba_IoSigStm_OutProtectStrategy'};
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
                $ecucPowerStage_h{'rba_IoSigStm_OutProtectStrategy'} = $ecucSignalOutProtStrategy_s;
            }

            # Validate and store Signal Id
            my $ecucSignalId_ph = $ecucPowerStage_ph->{'rba_IoSigStm_SignalId'};
            my $ecucSignalId_s = 0; # default value from ParamDef
            if (defined($ecucSignalId_ph))
            {
                $ecucSignalId_s = $ecucSignalId_ph->{'content'};

                # Check whether signal id is valid
                if ((length($ecucSignalId_s) == 0) ||
                    ($ecucSignalId_s > 1) || ($ecucSignalId_s < 0))
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "Invalid signal id ".
                                       "of power stage \"$nameSignal_s\"!");
                }
            }
            else
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "No Signal Id found for Power stage \"$nameSignal_s\" ".
                                   "in data set \"$nameDataSet_s\"!");
            }

            if (defined($signalId_h{$nameSignal_s}))
            {
                # Also defined in the already seen data sets
                # -> verify that it is identical
                if ($signalId_h{$nameSignal_s} cmp $ecucSignalId_s)
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "The signal id of signal \"$nameSignal_s\" ".
                                       "in data set \"$nameDataSet_s\" ".
                                       "is different from the signal id in other data sets!");
                }
            }
            else
            {
                # Not defined in the already seen data sets
                # -> this may only happen in the first data set
                if (!$isFirstDataSet_s)
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "The signal \"$nameSignal_s\" with signal id \"$ecucSignalId_s\" ".
                                       "defined in data set \"$nameDataSet_s\" ".
                                       "is not present in every other data set!");
                }
                $signalId_h{$nameSignal_s} = $ecucSignalId_s;
            }
            $ecucPowerStage_h{'rba_IoSigStm_SignalId'} = $ecucSignalId_s;

            # Get and validate diagnosis container
            my $ModuleName_s = "rba_IoSigStm";

            if ( defined($ecucPowerStage_ph->{$ModuleName_s . '_Diagnosis'}) )
            {
                $ecucPowerStage_h{$ModuleName_s . '_Diagnosis'} = "1";

                # Collect and Validate Diagnostic Test pulse Active and Idle durations
                if (defined ($ecucPowerStage_ph->{$ModuleName_s . '_Diagnosis'}
                                                 ->{$ModuleName_s . '_DiagTestPulseDurActive'}->{'content'}))
                {
                    my $activeDuration_s = $ecucPowerStage_ph->{$ModuleName_s . '_Diagnosis'}
                                                  ->{$ModuleName_s . '_DiagTestPulseDurActive'}->{'content'};

                    if(($activeDuration_s !~ /\d+/) || ($activeDuration_s == 0))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): DiagTestPulseDurActive is not having ".
                                       "proper value for the signal \"$nameSignal_s\" ".
                                       "in data set \"$nameDataSet_s\"! ");
                    }

                    $ecucPowerStage_h{$ModuleName_s . '_DiagnosisProperties'}
                                                   {$ModuleName_s . '_DiagTestPulseDurActive'} = $activeDuration_s;
                }
                else
                {
                    conf_process::Exit("ERROR ($nameAction_s): DiagTestPulseDurActive is not defined for ".
                                       "the signal \"$nameSignal_s\" ".
                                       "in data set \"$nameDataSet_s\"! ");
                }

                if (defined ($ecucPowerStage_ph->{$ModuleName_s . '_Diagnosis'}
                                                     ->{$ModuleName_s . '_DiagTestPulseDurIdle'}->{'content'}))
                {
                    my $idleDuration_s = $ecucPowerStage_ph->{$ModuleName_s . '_Diagnosis'}
                                                       ->{$ModuleName_s . '_DiagTestPulseDurIdle'}->{'content'};

                    if(($idleDuration_s !~ /\d+/) || ($idleDuration_s == 0))
                    {
                        conf_process::Exit("ERROR ($nameAction_s): DiagTestPulseDurIdle is not having ".
                                       "proper value for the signal \"$nameSignal_s\" ".
                                       "in data set \"$nameDataSet_s\"! ");
                    }

                    $ecucPowerStage_h{$ModuleName_s . '_DiagnosisProperties'}
                                                        {$ModuleName_s . '_DiagTestPulseDurIdle'} = $idleDuration_s;
                }
                else
                {
                    conf_process::Exit("ERROR ($nameAction_s): DiagTestPulseDurIdle is not defined for ".
                                       "the signal \"$nameSignal_s\" ".
                                       "in data set \"$nameDataSet_s\"! ");
                }

                # Validate and store other monitored component setting (optional parameter without default)
                my $diagOtherMonitoredComp_ph;
                $diagOtherMonitoredComp_ph = $ecucPowerStage_ph->{$ModuleName_s . '_Diagnosis'}
                                                           ->{$ModuleName_s . '_DiagMonitoredCompOther'};
                if ( defined($diagOtherMonitoredComp_ph) )
                {
                    $ecucPowerStage_h{$ModuleName_s . '_DiagnosisProperties'}
                         {$ModuleName_s . '_DiagMonitoredCompOther'} = $diagOtherMonitoredComp_ph->{'content'};
                }

                # Validate and store monitored component setting (optional parameter without default)
                my $diagMonitoredComp_ph;
                $diagMonitoredComp_ph = $ecucPowerStage_ph->{$ModuleName_s . '_Diagnosis'}
                                                      ->{$ModuleName_s . '_DiagMonitoredComp'};
                if ( defined($diagMonitoredComp_ph) )
                {
                    $ecucPowerStage_h{$ModuleName_s . '_DiagnosisProperties'}
                         {$ModuleName_s . '_DiagMonitoredComp'} = $diagMonitoredComp_ph->{'content'};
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
                    my $diagDynDemEvent_ph = $ecucPowerStage_ph->{$ModuleName_s . '_Diagnosis'}
                                                           ->{$diagDynDemEventParameter_s};

                    # default value from EcucParamDef
                    $ecucPowerStage_h{$ModuleName_s . '_DiagnosisProperties'}{$diagDynDemEventParameter_s} = 'Disabled';

                    if ( defined($diagDynDemEvent_ph) )
                    {
                        $ecucPowerStage_h{$ModuleName_s . '_DiagnosisProperties'}
                                                     {$diagDynDemEventParameter_s} = $diagDynDemEvent_ph->{'content'};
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
                    my $diagFaultDemEvent_s;
                    $diagFaultDemEvent_s =
                        $ecucPowerStage_ph->{$ModuleName_s . '_Diagnosis'}->{$diagFaultDemEventParameter_s};
                    if ( defined($diagFaultDemEvent_s) )
                    {
                        $ecucPowerStage_h{$ModuleName_s . '_DiagnosisProperties'}{$diagFaultDemEventParameter_s} =
                            $diagFaultDemEvent_s;
                    }
                }
            }
            else
            {
                $ecucPowerStage_h{$ModuleName_s . '_Diagnosis'} = "0";
            }

            # Validation of this signal is finished
            # -> replace the original signal data structure with the simplified structure prepared above
            $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s} = \%ecucPowerStage_h;
        }
        $isFirstDataSet_s = 0;
    }

    # Power Stages configured are sorted with ASCII values and Identifiers are assigned
    # That is, power stage with lowest ASCII value gets the lowest value identifier
    foreach my $nameSignal_s (sort(keys(%nameSignals_h)))
    {
        if (!defined($nameSignals_h{$nameSignal_s}))
        {
            $nameSignals_h{$nameSignal_s} = $nameSignal_s;
        }
    }

    # Create and return result hash
    my %result_h = (
        'DataSetsPowerStages' => \%ecucDataSetsSignals_h,
        'SignalNames'         => \%nameSignals_h,
        'SignalId'            => \%signalId_h
    );

    return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetSignals: Checks the validity of the configured Signals and stores them in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
# $_[3]: Reference to (already prepared) device information [IN]
# $_[4]: Reference to (already prepared) power stage information [IN]
# $_[5]: Signal Key to differentiate between IO and Control Signals [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetSignals
{
    # Store supplied information
    my $nameAction_s       = $_[0];
    my $ecuc_ph            = $_[1];
    my $ecucGeneral_ph     = $_[2];
    my $ecucDevices_ph     = $_[3];
    my $isDioAvailable_ps  = $_[4];
    my $nameKey_s          = $_[5];

    # Get the ECUC values
    if (!defined($ecuc_ph))
    {
        conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
    }

    # Get the configuration data sets from ECUC values and store them in normalized form
    my $ecucDataSets_pa = $ecuc_ph->{'rba_IoSigStm_ConfigSet'};
    my %ecucDataSetsSignals_h;
    %ecucDataSetsSignals_h = GetHashFromKeyedArray($nameAction_s,
                                                   $ecucDataSets_pa,
                                                   'rba_IoSigStm_ConfigSet',
                                                   'rba_IoSigStm_ConfigSet__KEY');
    my $numDataSets_s = keys(%ecucDataSetsSignals_h);

    my $maxIoSignals_s = 2;
    my $maxControlSignals_s = 5;
    foreach my $nameDataSet_s (sort(keys(%ecucDataSetsSignals_h)))
    {
        # Get the Signals of this data set from ECUC values and store them in normalized form
        my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameKey_s};
        my %ecucSignals_h = GetHashFromKeyedArray($nameAction_s,
                                                  $ecucSignals_pa,
                                                  $nameKey_s,
                                                  $nameKey_s.'__KEY');
        my $numSignals_s = keys(%ecucSignals_h);

        if ( $nameKey_s eq 'rba_IoSigStm_IoSignal' )
        {
            # Maximum of 2 Start signals can only be configured (HTO and StartLatch).
            if ($numSignals_s > $maxIoSignals_s)
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                               "The data set name \"$nameDataSet_s\" contains more than 2 Start signals configured!");
            }
        }
        elsif ( $nameKey_s eq 'rba_IoSigStm_ControlSignal' )
        {
            # Maximum of 5 Control signals can only be configured (Start, KL15, Lock, WDA and tHold).
            if ($numSignals_s > $maxControlSignals_s)
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                               "The data set name \"$nameDataSet_s\" contains more than 5 Control signals configured!");
            }
        }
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
    my %signalsType_h;
    foreach my $nameSignal_s (sort(keys(%dataSetsPerSignal_h)))
    {
        # The value of the hash element will be filled below with the effective signal name
        # (which is potentially customer-specific)
        $nameSignals_h{$nameSignal_s} = undef;
        $signalsType_h{$nameSignal_s} = undef;
    }

    # Validate signal-specific settings (also across data sets where necessary)
    my $isFirstDataSet_s = 1;
    my $wakeFlagSet_s = 0;
    my $isDioAvailableStart_s = 0;
    my $isDioAvailableControl_s = 0;
    foreach my $nameDataSet_s (sort(keys(%ecucDataSetsSignals_h)))
    {
        my @signalType_a;
        foreach my $nameSignal_s (sort(keys(%{$ecucDataSetsSignals_h{$nameDataSet_s}})))
        {
            my $ecucSignal_ph = $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s};
            my %ecucSignal_h;

            #Validate and store the signal type
            my $ecucSignalType_ph = $ecucSignal_ph->{'rba_IoSigStm_0SignalType'};
            if ( !defined ($ecucSignalType_ph))
            {
                # No signal type defined for the signal
                conf_process::Exit("ERROR ($nameAction_s): ".
                                       "The signal type of signal \"$nameSignal_s\" ".
                                       "is not defined!");
            }
            my $nameSignaltype_s = $ecucSignalType_ph->{'content'};

            # Check whether the signal type is within the enum list
            if (($nameSignaltype_s ne 'Start') && ($nameSignaltype_s ne 'StartLatch')
               && ($nameSignaltype_s ne 'Lock') && ($nameSignaltype_s ne 'KL15')
               && ($nameSignaltype_s ne 'WDA') && ($nameSignaltype_s ne 'tHold')
               && ($nameSignaltype_s ne 'HTO'))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                       "Invalid setting for signal type of ".
                                       "signal \"$nameSignal_s\"!");
            }

            # Validate and store customer-specific name
            if( defined($signalsType_h{$nameSignal_s}))
            {
                # Also defined in the already seen data sets
                # -> verify that it is identical
                if ($signalsType_h{$nameSignal_s} ne $nameSignaltype_s)
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "The signal type of signal \"$nameSignal_s\" ".
                                       "is not same in all data sets!");
                }
            }
            else
            {
                # Validation for same signal type configured for more than one signal in the same dataset
                my @grepSignalType_a = grep (/\b$nameSignaltype_s\b/, @signalType_a);
                if($#grepSignalType_a >= 0)
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "The signal type \"$nameSignaltype_s\" ".
                                       "is configured for more than one signal in \"$nameDataSet_s\" data set!");
                }
                else
                {
                    push(@signalType_a, $nameSignaltype_s);
                }

                $signalsType_h{$nameSignal_s} = $nameSignaltype_s;
            }

            $ecucSignal_h{'rba_IoSigStm_0SignalType'} = $nameSignaltype_s;

            # Validate and store customer-specific name
            my $ecucSignalCustSpecName_ph = $ecucSignal_ph->{'rba_IoSigStm_1CustSpecName'};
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
                $ecucSignal_h{'rba_IoSigStm_0CustSpecName'} = $nameSignalCustSpec_s;
            }

            # Validate and store connectors
            my $ecucSignalConnectedTo_ph = $ecucSignal_ph->{'rba_IoSigStm_2ConnectedTo'};
            if (!defined($ecucSignalConnectedTo_ph))
            {
                conf_process::Exit("ERROR ($nameAction_s): ".
                                   "No connection information found for signal \"$nameSignal_s\" ".
                                   "in data set \"$nameDataSet_s\"!");
            }

            my $ecucSignalConnectedTo_s = $ecucSignalConnectedTo_ph->{'content'};

            $ecucSignal_h{'rba_IoSigStm_1ConnectedTo'} = $ecucSignalConnectedTo_s;

            # Validate and store inversion setting
            my $ecucSignalInvert_ph = $ecucSignal_ph->{'rba_IoSigStm_Invert'};
            my $ecucSignalInvert_s = 0; # default value from ParamDef
            if (defined($ecucSignalInvert_ph))
            {
                $ecucSignalInvert_s = conf_process::GetBoolean($ecucSignalInvert_ph->{'content'});
            }
            $ecucSignal_h{'rba_IoSigStm_1Invert'} = $ecucSignalInvert_s;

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
    my $nameSignalsId_s;

    # Signals configured are assigned Identifiers based on the signals enum
    # (Start, StartLatch, HTO, KL15, Lock, WDA, tHold)
    foreach my $nameSignal_s (keys(%signalsType_h))
    {
        switch ( $signalsType_h{$nameSignal_s} )
        {
            case /HTO/i
            {
                $nameSignalsId_h{$nameSignal_s} = 8;
            }
            case /StartLatch/i
            {
                $nameSignalsId_h{$nameSignal_s} = 7;
            }
            case /\bStart\b/i
            {
                $nameSignalsId_h{$nameSignal_s} = 2;
            }
            case /Kl15/i
            {
                $nameSignalsId_h{$nameSignal_s} = 6;
            }
            case /Lock/i
            {
                $nameSignalsId_h{$nameSignal_s} = 4;
            }
            case /Wda/i
            {
                $nameSignalsId_h{$nameSignal_s} = 5;
            }
            case /tHold/i
            {
                $nameSignalsId_h{$nameSignal_s} = 3;
            }
        }
        if (!defined($nameSignals_h{$nameSignal_s}))
        {
            $nameSignals_h{$nameSignal_s} = $nameSignal_s;
        }
    }

    # Create and return result hash
    my %result_h = (
        'DataSetsSignals' => \%ecucDataSetsSignals_h,
        'SignalNames'     => \%nameSignals_h,
        'SignalId'        => \%nameSignalsId_h
    );

    return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetConfigSet: Combines the power stage, start signals and control signals hash into a single hash
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to (already prepared) power stage information [IN]
# $_[2]: Reference to (already prepared) start signal information [IN]
# $_[3]: Reference to (already prepared) control signal information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GetConfigSet
{
    # Store supplied information
    my $nameAction_s          = $_[0];
    my $ecucPowerStage_ph     = $_[1];
    my $ecucStartSignals_ph   = $_[2];
    my $ecucControlSignals_ph = $_[3];

    my %powerSignals_h = CombineHash ($ecucPowerStage_ph, $ecucStartSignals_ph, 'DataSetsPowerStages');
    my %result_h = CombineHash (\%powerSignals_h, $ecucControlSignals_ph, 'DataSetsSignals');

    # Connector validation for Start and Start Latch signals
    foreach my $nameDataSet_s (sort(keys(%{$result_h{'DataSetsSignals'}})))
    {
        my $PinStart_s = undef;
        my $PinSLatch_s = undef;
        my $dataSet_ph = \%{$result_h{'DataSetsSignals'}};
        foreach my $nameSignal_s (sort(keys(%{$dataSet_ph->{$nameDataSet_s}})))
        {
            my $signalInfo_ph = \%{$dataSet_ph->{$nameDataSet_s}};
            my $ecucSignal_ph = $signalInfo_ph->{$nameSignal_s};
            my %ecucSignal_h;

            #Validate and store the signal type
            my $ecucSignalType_s = $ecucSignal_ph->{'rba_IoSigStm_0SignalType'};
            if (defined ($ecucSignalType_s))
            {
               if(($ecucSignalType_s =~ /\bStart\b/))
               {
                    $PinStart_s = GetDeviceType($nameAction_s, $ecucSignal_ph->{'rba_IoSigStm_1ConnectedTo'});
               }
               elsif(($ecucSignalType_s =~ /StartLatch/))
               {
                    $PinSLatch_s = GetDeviceType($nameAction_s, $ecucSignal_ph->{'rba_IoSigStm_1ConnectedTo'});
               }
            }
        }
        if(defined($PinStart_s) && (defined($PinSLatch_s)))
        {
            if(!(($PinStart_s eq 'NULL') || ($PinSLatch_s eq 'NULL')))
            {
                if($PinStart_s ne $PinSLatch_s)
                {
                    conf_process::Exit("ERROR ($nameAction_s): ".
                                       "Start and StartLatch are connected to ".
                                       "differnet devices \"$nameDataSet_s\"!");
                }
            }
        }
    }
    return %result_h;
}

#----------------------------------------------------------------------------------------------------------------------
# CombineHash: Combines 2 hashes into a single hash
#
# Parameters:
# $_[0]: Reference to (already prepared) power stage information [IN]
# $_[1]: Reference to (already prepared) start/control signal information [IN]
# $_[2]: Name Key of the final combined hash
#----------------------------------------------------------------------------------------------------------------------

sub CombineHash
{
    # Store supplied information
    my $ecucSignals1_ph  = $_[0];
    my $ecucSignals2_ph  = $_[1];
    my $nameKey_s        = $_[2];

    my $signals_h     = $ecucSignals2_ph->{'DataSetsSignals'};
    my $powerStages_h = $ecucSignals1_ph->{$nameKey_s};

    foreach my $keyInfo_s (sort(keys(%$signals_h)))
    {
        foreach my $powerStage_s (sort(keys(%{$powerStages_h->{$keyInfo_s}})))
        {
            $signals_h->{$keyInfo_s}->{$powerStage_s} = $powerStages_h->{$keyInfo_s}->{$powerStage_s};
        }
    }

    $signals_h     = $ecucSignals2_ph->{'SignalNames'};
    $powerStages_h = $ecucSignals1_ph->{'SignalNames'};

    foreach my $keyInfo_s (sort(keys(%$powerStages_h)))
    {
        $signals_h->{$keyInfo_s} = $powerStages_h->{$keyInfo_s};
    }

    $signals_h     = $ecucSignals2_ph->{'SignalId'};
    $powerStages_h = $ecucSignals1_ph->{'SignalId'};

    foreach my $keyInfo_s (sort(keys(%$powerStages_h)))
    {
        $signals_h->{$keyInfo_s} = $powerStages_h->{$keyInfo_s};
    }
    my %result_h = %$ecucSignals2_ph;

    return %result_h;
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

    $connectedTo_s =~ m/(^[A-Z][A-Z,a-z,0-9]*?)_(.*)/;

    if(!defined $1)
    {
        conf_process::Exit("ERROR ($nameAction_s): $connectedTo_s is not a valid device type string!");
    }
    if(!defined $2)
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
# $_[1]:   "rba_IoSigStm_ConfigSet_4cyl"
# Returns: "_4cyl"
#----------------------------------------------------------------------------------------------------------------------

sub GetPostBuildVariantName
{
    # Store supplied information
    my $nameAction_s             = $_[0];
    my $namePostBuildDataSet_s   = $_[1];

    my $nameVariant_s;

    if ($namePostBuildDataSet_s =~ /^rba_IoSigStm_ConfigSet$/)
    {
        $nameVariant_s = "";
    }
    elsif ($namePostBuildDataSet_s =~ /^rba_IoSigStm_ConfigSet(_.+)$/)
    {
        $nameVariant_s = $1;
    }
    else
    {
        conf_process::Exit("ERROR ($nameAction_s): \"$namePostBuildDataSet_s\" ".
                           "is not a valid post-build configuration name!\n".
                           "Valid names are: rba_IoSigStm_ConfigSet or rba_IoSigStm_ConfigSet_<PostbuildName>.");
    }
    # Return the result
    return $nameVariant_s;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
    1;
}