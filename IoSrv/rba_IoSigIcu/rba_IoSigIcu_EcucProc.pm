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

package rba_IoSigIcu_EcucProc;
use strict;
use warnings;
use conf_process;

# Constants
#**********************************************************************************************************************
use constant RBA_IOSIGICU_SW_MAJOR_VERSION => 6;
use constant RBA_IOSIGICU_SW_MINOR_VERSION => 17;
use constant RBA_IOSIGICU_SW_PATCH_VERSION => 0;

#**********************************************************************************************************************

#**********************************************************************************************************************
# Actions
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# Forward: Generates all Input files of this module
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
  my $nameAction_s = 'rba_IoSigIcu_Forward';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigIcu');

  # Check if configuration is available
  if(defined $ecuc_ph)
  {
    my %ecucGeneral_h = GetGeneral($nameAction_s, $ecuc_ph);
    my %ecucDevices_h = GetDevices($nameAction_s, $ecuc_ph);
    my %ecucSignals_h = GetSignals($nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucDevices_h);
    # Push data
    ForwardToDevices($nameAction_s, \%ecucDevices_h, \%ecucSignals_h);

    conf_process::Log("Forwarding data finished.");
  }
  else
  {
    conf_process::Log("Found empty module configuration -> suppressing forwarding");
  }
  # Create final log entry
  conf_process::Log("");
}

#----------------------------------------------------------------------------------------------------------------------
# Generate: Generates all Input files of this module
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
  my $nameAction_s = 'rba_IoSigIcu_Generator';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigIcu');

  # Check if there are configuration values available
  if (defined $ecuc_ph)
  {
    # Post build dataset reduction
    my $ecucUniqueList_ph = conf_process::GetPbDataSetUniqueList($ecuc_ph->{rba_IoSigIcu_ConfigSet});
    my %ecucGeneral_h = GetGeneral($nameAction_s, $ecuc_ph);
    my %ecucDevices_h = GetDevices($nameAction_s, $ecuc_ph);
    my %ecucSignals_h = GetSignals($nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucDevices_h);
    my %RPortGen_h    = GetRPortGenInfo($nameAction_s, \%ecucSignals_h);

    my %calibrationData_h = GetCalibrationInfo($nameAction_s, \%ecucSignals_h);

    # Include ARXML helper routines for this action
    require($dirScripts_s . 'rba_IoSigIcu_Arxml_Ext.pm');

    # Invoke the actual generator methods
    GenerateCfgH($nameAction_s,  $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucDevices_h, \%ecucSignals_h,
                 \%calibrationData_h );
    GenerateCfgC($nameAction_s, $dirScripts_s, $dirSources_s, \%ecucDevices_h);
    GeneratePBcfgH($nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucSignals_h);
    GenerateCfgCbkH($nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucSignals_h);
    GeneratePBcfgC($nameAction_s, $dirScripts_s, $dirSources_s, \%ecucSignals_h, \%ecucDevices_h, $ecucUniqueList_ph);
    GenerateCfgCalC( $nameAction_s, $dirScripts_s, $dirSources_s, \%calibrationData_h );
    GenerateARXML( $nameAction_s, $dirScripts_s, $dirArxmlDesc_s, \%ecucGeneral_h, \%ecucSignals_h,
                   \%calibrationData_h, \%RPortGen_h );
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
# $_[4]: Reference to (already prepared) device information [IN]
# $_[5]: Reference to (already prepared) signal information [IN]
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
  my $nameTemplateFile_s = 'rba_IoSigIcu_Cfg.ht';
  my $nameGenFile_s = 'rba_IoSigIcu_Cfg.h';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIcu', $dirSource_s.$nameTemplateFile_s);

  # Fill out the RBA_IOSIGICU_SW_VERSIONS section
  my $swVersions_s = CreateDefine('RBA_IOSIGICU_SW_MAJOR_VERSION', RBA_IOSIGICU_SW_MAJOR_VERSION);
  $swVersions_s .= CreateDefine('RBA_IOSIGICU_SW_MINOR_VERSION', RBA_IOSIGICU_SW_MINOR_VERSION);
  $swVersions_s .= CreateDefine('RBA_IOSIGICU_SW_PATCH_VERSION', RBA_IOSIGICU_SW_PATCH_VERSION);
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_SW_VERSIONS\/>\n/$swVersions_s/;

  # Fill In the RBA_IOSIGICU_CFG_DEV_ERROR_DETECT setting
  my $ecucDevErrorDetect_s = ($ecucGeneral_ph->{'rba_IoSigIcu_DevErrorDetect'} != 0) ? 'STD_ON' : 'STD_OFF';
  my $contentsTempFile_s = CreateDefine('RBA_IOSIGICU_CFG_DEV_ERROR_DETECT',$ecucDevErrorDetect_s);
  $contentsTempFile_s =~ s/\n$//; # Delete extra new line
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_CFG_DEV_ERROR_DETECT\/>/$contentsTempFile_s/;

  # Fill In the RBA_IOSIGICU_CFG_VERSION_INFO_API setting
  my $ecucVersionInfoApi_s = ($ecucGeneral_ph->{'rba_IoSigIcu_VersionInfoApi'} != 0) ? 'STD_ON' : 'STD_OFF';
  my $contentsTempGenFile_s = CreateDefine('RBA_IOSIGICU_CFG_VERSION_INFO_API',$ecucVersionInfoApi_s);
  $contentsTempGenFile_s =~ s/\n$//; # Delete extra new line
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_CFG_VERSION_INFO_API\/>/$contentsTempGenFile_s/;

  # Fill out the RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT setting
  my $ecucCalibrationSupport_s = "STD_OFF";
  my $calSupport_s= keys(%{$calibInfo_ph});
  if( $calSupport_s > 0 )
  {
      $ecucCalibrationSupport_s = "STD_ON";
  }
  $ecucCalibrationSupport_s = CreateDefine('RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT', $ecucCalibrationSupport_s);
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_CFG_CALIBRATION_SUPPORT\/>\n/$ecucCalibrationSupport_s/;

  # Fill In the RBA_IOSIGICU_CFG_NUM_DEVICE_TYPES setting
  my $numDevices_s = keys(%{$ecucDevices_ph});
  my $contentsNumDevFile_s = CreateDefine('RBA_IOSIGICU_CFG_NUM_DEVICES',$numDevices_s);
  $contentsNumDevFile_s =~ s/\n$//; # Delete extra new line
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_CFG_NUM_DEVICE_TYPES\/>/$contentsNumDevFile_s/;

  # Fill In the RBA_IOSIGICU_CFG_DEVICE_TYPES section
  my $codeDeviceTypeDefines_s = '';
  my $numDeviceTypeDefines_s  = 0;
  foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
  {
    my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigIcu_DeviceCompName'};
    $codeDeviceTypeDefines_s .= CreateDefine('RBA_IOSIGICU_CFG_DEVICE_TYPE_'. uc($nameDevice_s),
                                $numDeviceTypeDefines_s);
    $codeDeviceTypeDefines_s  =~ s/\n$//; # Delete extra new line
    $codeDeviceTypeDefines_s .= " // Device driver name: $ecucDeviceCompName_s\n";
    $numDeviceTypeDefines_s += 1;
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_CFG_DEVICE_TYPES\/>/$codeDeviceTypeDefines_s/;

  # Fill In the RBA_IOSIGICU_CFG_NUM_SIGNALS setting
  my $numSignals_s = keys(%{$ecucSignals_ph->{'SignalNames'}});
  $numSignals_s = CreateDefine('RBA_IOSIGICU_CFG_NUM_SIGNALS',$numSignals_s);
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_CFG_NUM_SIGNALS\/>\n/$numSignals_s/;

  # Fill In the RBA_IOSIGICU_CFG_SIGNAL_NAMES section
  my $codeSignalNameDefines_s = '';
  my $codeSignalNameDefinesLeg_s = '';
  my $numSignalNameDefines_s  = 0;

  foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'SignalNames'}})))
  {
    my $nameSignalCustSpec_s = $ecucSignals_ph->{'SignalNames'}->{$nameSignal_s};
    my $numSignalNameDefines_s = $ecucSignals_ph->{'SignalId'}->{$nameSignal_s};    # Get signal identifier
    $codeSignalNameDefines_s .= CreateDefine('rba_IoSigIcuConf_rba_IoSigIcu_Signal_'. $nameSignal_s,$numSignalNameDefines_s);
    $codeSignalNameDefines_s  =~ s/\n$//; # Delete extra new line
    $codeSignalNameDefines_s .= ($nameSignalCustSpec_s eq $nameSignal_s) ?
                                "\n" : " // Customer-specific name: $nameSignalCustSpec_s\n";
  }
  $codeSignalNameDefines_s =~ s/\n$//; # Delete extra new line
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_CFG_SIGNAL_NAMES\/>/$codeSignalNameDefines_s/;

  # Write the filled In template to the Input file
  conf_process::Log("Writing generated file \"$dirDestination_s . $nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# PushToDevices: Pushes configuration data to the registered device modules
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
  if(defined $ecucDevices_ph && defined $ecucSignals_ph)
  {
     # Loop over all registered devices
     foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
     {
       # Loop over all post-build data sets
       foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
       {
         # Extract the variant name from the data set name
         # Get the post build dataset's ID
         my $nameVariant_s = GetPostBuildVariantName($nameAction_s,$nameDataSet_s);

         # Loop over all signals in the current post-build data set
         my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigIcu_DeviceCompName'};
         my @ecucDeviceSignals_a  = ();
         foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}})))
         {
           my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
           my $ecucSignalConnectedTo_s = $ecucSignal_ph->{'rba_IoSigIcu_ConnectedTo'};
           # Note: It is pre-checked already that all ConnectedTo settings of a signal point to the same device type,
           # so taking the device type from the first ConnectedTo instance is sufficient for the decision below
           my $ecucSignalDeviceType_s = GetDeviceType($nameAction_s, $ecucSignalConnectedTo_s);
           if ($ecucSignalDeviceType_s eq $nameDevice_s)
           {
             my %ecucSignalPushData_h = (
             $ecucDeviceCompName_s . '_SignalIcu__KEY'      => { 'content' => $nameSignal_s },
             $ecucDeviceCompName_s . '_Connector'           => { 'content' => $ecucSignalConnectedTo_s },
             );


             #DefaultStartEdge
             $ecucSignalPushData_h{$ecucDeviceCompName_s.'_DefaultStartEdge'} =
                                                       {'content' => $ecucSignal_ph->{'rba_IoSigIcu_DefaultStartEdge'}};

             # Filter Time
             $ecucSignalPushData_h{$ecucDeviceCompName_s.'_FilterTime'} =
                                                             {'content' => $ecucSignal_ph->{'rba_IoSigIcu_FilterTime'}};

             #  Maximum Period(optional parameter)
             if (exists ($ecucSignal_ph->{'rba_IoSigIcu_MaxPeriod'}))
             {
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_MaxPeriod'} =
                                                              {'content' => $ecucSignal_ph->{'rba_IoSigIcu_MaxPeriod'}};
             }
             #  Measurement mode
             $ecucSignalPushData_h{$ecucDeviceCompName_s.'_MeasurementMode'} =
                                                        {'content' => $ecucSignal_ph->{'rba_IoSigIcu_MeasurementMode'}};

             #  Minimum Period(optional parameter)
             if (exists ($ecucSignal_ph->{'rba_IoSigIcu_MinPeriod'}))
             {
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_MinPeriod'} =
                                                              {'content' => $ecucSignal_ph->{'rba_IoSigIcu_MinPeriod'}};
             }
             # Edge Notification (optional parameter)
             if(($ecucSignal_ph->{'rba_IoSigIcu_CallbackNotificationRPortGen'} == 1 ) &&
                 defined ($ecucSignal_ph->{'rba_IoSigIcu_EdgeNotification'}))
             {
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_EdgeDetection'}{$ecucDeviceCompName_s.'_EdgeNotification'}
               = { 'content' =>'rba_IoSigIcu_'. $nameSignal_s.$nameVariant_s.'_Notification' };
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_EdgeDetection'}
                                    {$ecucDeviceCompName_s.'_EdgeDetection__KEY'}
                                                    = { 'content' => $ecucDeviceCompName_s.'_EdgeDetection' };
             }
             elsif(($ecucSignal_ph->{'rba_IoSigIcu_CallbackNotificationRPortGen'} == 0 ) &&
                 defined ($ecucSignal_ph->{'rba_IoSigIcu_EdgeNotification'}))
             {
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_EdgeDetection'}{$ecucDeviceCompName_s.'_EdgeNotification'}
               = { 'content' =>'rba_IoSigIcu_'. $nameSignal_s.$nameVariant_s.'_Notification' };
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_EdgeDetection'}
                                    {$ecucDeviceCompName_s.'_EdgeDetection__KEY'}
                                                    = { 'content' => $ecucDeviceCompName_s.'_EdgeDetection' };
             }

             # Time stamp Notification (Notification optional parameter)
             if( ($ecucSignal_ph->{'rba_IoSigIcu_CallbackNotificationRPortGen'} == 1 ) &&
                  defined ($ecucSignal_ph->{'rba_IoSigIcu_TimestampNotification'}))
             {
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_TimestampMeasurement'}
                                    {$ecucDeviceCompName_s.'_TimestampNotification'}
                                 = { 'content' =>'rba_IoSigIcu_'. $nameSignal_s.$nameVariant_s.'_Notification' };
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_TimestampMeasurement'}
                                    {$ecucDeviceCompName_s.'_TimestampMeasurement__KEY'}
                                               = { 'content' => $ecucDeviceCompName_s.'_TimestampMeasurement' };
             }
             elsif( ($ecucSignal_ph->{'rba_IoSigIcu_CallbackNotificationRPortGen'} == 0 ) &&
                  defined ($ecucSignal_ph->{'rba_IoSigIcu_TimestampNotification'}))
             {
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_TimestampMeasurement'}
                                    {$ecucDeviceCompName_s.'_TimestampNotification'}
                                 = { 'content' =>'rba_IoSigIcu_'. $nameSignal_s.$nameVariant_s.'_Notification' };
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_TimestampMeasurement'}
                                    {$ecucDeviceCompName_s.'_TimestampMeasurement__KEY'}
                                               = { 'content' => $ecucDeviceCompName_s.'_TimestampMeasurement' };
             }

             # CustSpec Name (optional parameter)
             if (exists($ecucSignal_ph->{'rba_IoSigIcu_0CustSpecName'}))
             {
               $ecucSignalPushData_h{$ecucDeviceCompName_s . '_CustSpecName'} =
                                                       { 'content' => $ecucSignal_ph->{'rba_IoSigIcu_0CustSpecName'} };
             }

             #  Signal Measure  Property(optional parameter)
             if (exists ($ecucSignal_ph->{'rba_IoSigIcu_SignalMeasureProperty'}))
             {
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_SignalMeasurement'}
                                    {$ecucDeviceCompName_s.'_SignalMeasurementProperty'}
                                               = { 'content' => $ecucSignal_ph->{'rba_IoSigIcu_SignalMeasureProperty'}};
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_SignalMeasurement'}
                                    {$ecucDeviceCompName_s.'_SignalMeasurement__KEY'}
                                               = { 'content' => $ecucDeviceCompName_s.'_SignalMeasurement' };
             }
             #  TimeStamp Measure property(optional parameter)
             if (exists ($ecucSignal_ph->{'rba_IoSigIcu_TimeStampMeasureproperty'}))
             {
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_TimestampMeasurement'}
                                    {$ecucDeviceCompName_s.'_TimestampMeasurementProperty'}
                                            = { 'content' => $ecucSignal_ph->{'rba_IoSigIcu_TimeStampMeasureproperty'}};
               $ecucSignalPushData_h{$ecucDeviceCompName_s.'_TimestampMeasurement'}
                                    {$ecucDeviceCompName_s.'_TimestampMeasurement__KEY'}
                                            = { 'content' => $ecucDeviceCompName_s.'_TimestampMeasurement'};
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
           $ecucDeviceCompName_s . '_ConfigSet__KEY' => { 'content'
                                                     =>  $ecucDeviceCompName_s . '_ConfigSet' . $nameVariant_s },
           $ecucDeviceCompName_s . '_SignalIcu'      => \@ecucDeviceSignals_a
         }
         );
         conf_process::Push('rba_IoSigIcu', [$ecucDeviceCompName_s], [\%ecucDevicePushData_h],
                            "/RB/RBA/$ecucDeviceCompName_s/EcucModuleDefs");
       }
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
# $_[6]: Reference to (already prepared) R-Port Generation information [IN]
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
  my $RPortGen_ph      = $_[6];

  # general data definition
  my $nameComponent_s     = 'rba_IoSigIcu';
  my $componentLongName_s = 'Input Capture Unit signal interface';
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
      my $displayFormat_s = "%9.0f";
      my $calibVarPrefix_s = $nameComponent_s;
      my $calibVarSuffix_s = '_C';

      my @TextTableElements_a = ();
      foreach my $nameSignal_s (sort(keys ( %{$calibInfo_ph->{$nameDataSet_s}}) ) )
      {

          # create the text string for HW signal routing visible in A2L-File, which must be valid C Identifier.
          my $calibVarConnector_s = "HWSigPath_" . $calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Connector'};
          my $textentryKey_s;

          # create alternate text string for HW signal routing visible in A2L-File, which need not valid C Identifier.
          if (exists($calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Text'}))
          {
              $textentryKey_s = $calibInfo_ph->
                                         {$nameDataSet_s}{$nameSignal_s}{'Text'} . " (" . $calibVarConnector_s . ")";
          }
          else
          {
              $textentryKey_s = $calibVarConnector_s;
          }

        push @TextTableElements_a,
        {
          'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => $calibVarConnector_s },
          'rba_ArxmlGen_CompuMethodTEIntVal'       =>
            {'content' => $calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Value'}  },
          'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
          'rba_ArxmlGen_CompuMethodTEText'         => {'content' => $textentryKey_s },
          'rba_ArxmlGen_CompuMethodTESymbol'       => {'content' => $calibVarConnector_s}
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
            .GetPostBuildVariantName($nameAction_s, $nameDataSet_s)
            . "_" . $nameSignal_s  . $calibVarSuffix_s},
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
    # specify ApplicationDataTypes for RTE interface functions for forwarding to rba_ArxmlGen
    my @TextTableElementsActivation_a =();
    push @TextTableElementsActivation_a,
    {
        'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IOSIGICU_INVALID_EDGE' },
        'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 0 },
        'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
        'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IOSIGICU_INVALID_EDGE' }
    };
    push @TextTableElementsActivation_a,
    {
        'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IOSIGICU_RISING_EDGE' },
        'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 1 },
        'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
        'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IOSIGICU_RISING_EDGE' }
    };
    push @TextTableElementsActivation_a,
    {
        'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IOSIGICU_FALLING_EDGE' },
        'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 2 },
        'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
        'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IOSIGICU_FALLING_EDGE' }
    };
    push @TextTableElementsActivation_a,
    {
        'rba_ArxmlGen_CompuMethodTextEntry__KEY' => {'content' => 'RBA_IOSIGICU_BOTH_EDGES' },
        'rba_ArxmlGen_CompuMethodTEIntVal'       => {'content' => 3 },
        'rba_ArxmlGen_CompuMethodTENumVals'      => {'content' => 1 },
        'rba_ArxmlGen_CompuMethodTEText'         => {'content' => 'RBA_IOSIGICU_BOTH_EDGES' }
    };
    push @CompuMethods_a,
    {
        'rba_ArxmlGen_CompuMethod__KEY'     => {'content' => 'rba_IoSigIcu_ActivationType_tu8_CompuMethod'},
        'rba_ArxmlGen_CompuMethodCategory'  => {'content' => 'TextTable'},
        'rba_ArxmlGen_CompuMethodLongName'  => {'content' => "CompuMethod for activation edge of the signal"},
        'rba_ArxmlGen_CompuMethodTextEntry' => \@TextTableElementsActivation_a
    };

    push @ApplDatatypes_a,
    # Collect called entities
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigIcu_stSignal_appl_tu8'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents the state of a Input Capture Unit signal."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
          {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
        {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigIcu_stSignal_tu8"},
    };
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigIcu_idSignal_appl_tu16'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Icu signal identifier used for rba_IoSigIcu services."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
          {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigIcu_idSignal_tu16"},
    };
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigIcu_tiValue_appl_tu32'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents the time elapsed from last measurement of a Input Capture Unit signal."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
          {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigIcu_tiValue_tu32"},
    };
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigIcu_ValueType_appl_tu32'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents the active time and period time of duty cycle in an Icu signal."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
          {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplRef'           =>
          {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'},
    };
    my @ApplDatatypessub_a= ();
    push @ApplDatatypessub_a,
    {
        'rba_ArxmlGen_ApplDataTypeSub__KEY' =>{'content' => 'ActiveTime_u32' },
        'rba_ArxmlGen_ApplDataTypeSubOwnRef'         =>
        {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
        . "rba_IoSigIcu_ValueType_appl_tu32"},
    };
    push @ApplDatatypessub_a,
    {
        'rba_ArxmlGen_ApplDataTypeSub__KEY'          =>{'content' => 'PeriodTime_u32' },
        'rba_ArxmlGen_ApplDataTypeSubOwnRef'         =>
        {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
        . "rba_IoSigIcu_ValueType_appl_tu32"},
    };
    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigIcu_DutyCycle_appl_tst'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Struct'},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents the duty cycle (active time and period time) of a Icu signal."},
         'rba_ArxmlGen_ApplDataTypeImplOwnRef'       =>
         {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
         ."rba_IoSigIcu_DutyCycleType_tst"},
         'rba_ArxmlGen_ApplDataTypeSub' => \@ApplDatatypessub_a,
    };

    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigIcu_ActivationType_appl_tu8'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents the Activation edge of Input Capture Unit signal."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodOwnRef' =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigIcu_ActivationType_tu8_CompuMethod"},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigIcu_ActivationType_tu8"},
    };

    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigIcu_Buffer_appl_tu32'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents the Pointer to buffer array where time stamp values should be placed."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
          {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigIcu_Buffer_tu32"},
    };

     push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigIcu_BufferSize_appl_u16'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents size of the buffer."},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
          {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigIcu_BufferSize_u16"},
    };

    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigIcu_NotifyInterval_appl_u16'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents notification interval between events"},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
          {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigIcu_NotifyInterval_u16"},
    };

    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigIcu_idTimestamp_appl_tu16'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents time stamp index value of Icu signal"},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
          {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigIcu_idTimestamp_tu16"},
    };

    push @ApplDatatypes_a,
    {
        'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigIcu_stLevel_appl_tu8'},
        'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
        'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
        'rba_ArxmlGen_ApplDataTypeLongName'          =>
          {'content' => "Represents the input level of Icu signal"},
        'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
          {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
        'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigIcu_stLevel_tu8"},
    };

    # As we want some typedefs generated by the RTE generator, we have to map our ApplicationDataTypes
    # to own ImplementationDataTypes
       push @ImplDatatypes_a,
       {
           'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigIcu_stSignal_tu8'},
           'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
           'rba_ArxmlGen_ImplDataTypeLongName'          =>
             {'content' => "Represents the state of Input Capture Unit signal."},
           'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
             {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
       };
       push @ImplDatatypes_a,
       {
           'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigIcu_idSignal_tu16'},
           'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
           'rba_ArxmlGen_ImplDataTypeLongName'          =>
             {'content' => "Icu signal identifier used for rba_IoSigIcu services."},
           'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
             {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
      };
      push @ImplDatatypes_a,
      {
          'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigIcu_tiValue_tu32'},
          'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
          'rba_ArxmlGen_ImplDataTypeLongName'          =>
            {'content' => "Represents the time elapsed from last measurement of a Input Capture Unit signal."},
          'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
            {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'}
      };
      push @ImplDatatypes_a,
      {
          'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigIcu_ActivationType_tu8'},
          'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
          'rba_ArxmlGen_ImplDataTypeLongName'          =>
            {'content' => "Represents the Activation edge of Input Capture Unit signal."},
          'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
            {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
      };
      push @ImplDatatypes_a,
      {
          'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigIcu_Buffer_tu32'},
          'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
          'rba_ArxmlGen_ImplDataTypeLongName'          =>
            {'content' => "Represents the Pointer to buffer array where time stamp values should be placed."},
          'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
            {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'}
      };
      push @ImplDatatypes_a,
      {
          'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigIcu_BufferSize_u16'},
          'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
          'rba_ArxmlGen_ImplDataTypeLongName'          =>
            {'content' => "Represents size of the buffer."},
          'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
            {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
      };
      push @ImplDatatypes_a,
      {
          'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigIcu_NotifyInterval_u16'},
          'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
          'rba_ArxmlGen_ImplDataTypeLongName'          =>
            {'content' => "Represents notification interval between events."},
          'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
            {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
      };
      push @ImplDatatypes_a,
      {
          'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigIcu_idTimestamp_tu16'},
          'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
          'rba_ArxmlGen_ImplDataTypeLongName'          =>
            {'content' => "Represents time stamp index value of Icu signal."},
          'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
            {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
      };
      push @ImplDatatypes_a,
      {
          'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigIcu_stLevel_tu8'},
          'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
          'rba_ArxmlGen_ImplDataTypeLongName'          =>
            {'content' => "Represents the input level of Icu signal."},
          'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
            {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint8'}
      };
      push @ImplDatatypes_a,
      {
          'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigIcu_ValueType_tu32'},
          'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
          'rba_ArxmlGen_ImplDataTypeLongName'          =>
            {'content' => "Represents the duty cycle (active time and period time) of a Icu signal."},
          'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
            {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint32'}
      };
      my @ImplDatatypessub_a = ();

      push @ImplDatatypessub_a,
      {
          'rba_ArxmlGen_ImplDataTypeSub__KEY'          => {'content' => 'ActiveTime_u32' },
          'rba_ArxmlGen_ImplDataTypeSubOwnRef'         =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigIcu_ValueType_tu32" }
      };

      push @ImplDatatypessub_a,
      {
       'rba_ArxmlGen_ImplDataTypeSub__KEY'         => {'content' => 'PeriodTime_u32'},
       'rba_ArxmlGen_ImplDataTypeSubOwnRef'        =>
          {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigIcu_ValueType_tu32" }
      };
      push @ImplDatatypes_a,
      {
          'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigIcu_DutyCycleType_tst'},
          'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Struct'},
          'rba_ArxmlGen_ImplDataTypeLongName'          =>
          {'content' => "Represents the duty cycle (active time and period time) of a Icu signal."},
          'rba_ArxmlGen_ImplDataTypeSub'               => \@ImplDatatypessub_a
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
        'rba_ArxmlGen_ExecEntityImplEntryRef' => {'content' => "/RB/RBA/rba_IoSigIcu/BswModuleEntrys/" . $dataOperation_ph->{'EntryName'}}
        };
    }
  }


  # Push to rba_ArxmlGen to generate a BSWMD file named <moduleName>_Cfg_BSWMD.arxml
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
        'rba_ArxmlGen_Comp__KEY'          => {'content' => $nameComponent_s},
        'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
        'rba_ArxmlGen_CompId'             => {'content' => $moduleId_s},
        'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'true'},
        'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
        'rba_ArxmlGen_CompIsStandalone'   => {'content' => 'false'},
        'rba_ArxmlGen_CompLongName'       => {'content' => $componentLongName_s},
        'rba_ArxmlGen_CompVersionAr'      => {'content' => $arxmlGenFileVersion_s},
        'rba_ArxmlGen_CompVersionSw'      =>
          {'content' => RBA_IOSIGICU_SW_MAJOR_VERSION . "." . RBA_IOSIGICU_SW_MINOR_VERSION
          . "." . RBA_IOSIGICU_SW_PATCH_VERSION},
        'rba_ArxmlGen_CompSwcBswMappingRef' =>  {'content' => '/RB/RBA/rba_IoSigIcu/SwcBswMappings/rba_IoSigIcu'},
        'rba_ArxmlGen_ApplDataType'       => \@ApplDatatypes_a,
        'rba_ArxmlGen_ImplDataType'       => \@ImplDatatypes_a,
        'rba_ArxmlGen_CalParam'           => \@Calibrations_a,
        'rba_ArxmlGen_CompuMethod'        => \@CompuMethods_a,
        'rba_ArxmlGen_ExecEntity'           => \@dataCalledEntities_a
      },
    },
    '/RB/RBA/rba_ArxmlGen/EcucModuleDefs'
  );

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigIcu_Static_BSWMD.xt';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIcu', $dirSource_s . $nameTemplateFile_s);
  # No change of the contents of the xt file is intended here.
  # Write the contents of the template to the output file
  my $nameGenFile_s = 'rba_IoSigIcu_Static_BSWMD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);

  # Summary of the contents of the BSWMD files
  # - rba_IoSigIcu_Cfg_BSWMD.arxml (generated by rba_ArxmlGen)
  #    - ApplicationDataTypes for the Calibration variables
  #    - BswImplementation including SwcBswMappingReference
  #    - BswInternalBehavior with Calibration Variables
  #    - DataTypeMapping of the ApplicationDataTypes to ImplementationDataTypes
  #    - ApplicationDataTypes for the RTE interface functions
  #    - CompuMethods for the ApplicationDataTypes
  #    - SwcBswMapping
  #    - BswCalledEntitys
  # - rba_IoSigIcu_Static_BSWMD.arxml (static content based on our template file)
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




  # Generate the header of the file
  my %arxmlContextSwcd_h;
  rba_IoSigIcu_Arxml_Ext::ArxmlFileBegin( \%arxmlContextSwcd_h, $nameAction_s, $arxmlVersion_s );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'RB' );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'RBA' );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, $nameComponent_s );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );

  # Generate the client/server interfaces
  rba_IoSigIcu_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'PortInterfaces' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'ELEMENTS' );

  my $nameServiceInterface_s = $nameComponent_s . '_Service';
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'CLIENT-SERVER-INTERFACE' );
  rba_IoSigIcu_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'SHORT-NAME', $nameServiceInterface_s );
  rba_IoSigIcu_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'IS-SERVICE', 'true' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'OPERATIONS' );

  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {
    if ( $dataOperation_ph->{'Interface'} eq 'Service' )
    {
      rba_IoSigIcu_Arxml_Ext::ArxmlClientServerOperation( \%arxmlContextSwcd_h, $nameServiceInterface_s, $dataOperation_ph );
    }
  }
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'OPERATIONS' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'POSSIBLE-ERRORS' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'APPLICATION-ERROR' );
  rba_IoSigIcu_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'SHORT-NAME', 'E_NOT_OK' );
  rba_IoSigIcu_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'ERROR-CODE', '1' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'APPLICATION-ERROR' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'POSSIBLE-ERRORS' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'CLIENT-SERVER-INTERFACE' );

  my $nameNotificationInterface_s  = $nameComponent_s . '_Notification';
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'CLIENT-SERVER-INTERFACE' );
  rba_IoSigIcu_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'SHORT-NAME', $nameNotificationInterface_s );
  rba_IoSigIcu_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'IS-SERVICE', 'true' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'OPERATIONS' );

  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {
    if ( $dataOperation_ph->{'Interface'} eq 'Notification' )
    {
      rba_IoSigIcu_Arxml_Ext::ArxmlClientServerOperation( \%arxmlContextSwcd_h, $nameServiceInterface_s, $dataOperation_ph );
    }
  }
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'OPERATIONS' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'POSSIBLE-ERRORS' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'APPLICATION-ERROR' );
  rba_IoSigIcu_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'SHORT-NAME', 'E_NOT_OK' );
  rba_IoSigIcu_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'ERROR-CODE', '1' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'APPLICATION-ERROR' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'POSSIBLE-ERRORS' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'CLIENT-SERVER-INTERFACE' );


  rba_IoSigIcu_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'ELEMENTS' );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'PortInterfaces' );

  # Generate the service component type (including internal behavior)

  my @dataPPorts_a                      = ();
  my @dataRPorts_a                      = ();
  my @dataRunnables_a                   = ();
  my @dataOperationInvokedEvents_a      = ();
  my @dataPortApiOptionsP_a             = ();
  my @dataPortApiOptionsR_a             = ();
  my @dataSynchronousServerCallPoints_a = ();

  # create module specific ports
  foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{'SignalId'} } ) ) )
  {
    my $idSignal_s = $ecucSignals_ph->{'SignalId'}->{$nameSignal_s};

    # Prepare P-Ports
    push @dataPPorts_a,
    {
      'ShortName' => $nameSignal_s,
      'Interface' => $nameServiceInterface_s
    };

    # Prepare R-Ports only if Notification R-port Generation is enabled for the signal
    if ( defined ( $RPortGen_ph->{$nameSignal_s} ) )
    {
        my $RPortName_s = $nameSignal_s . '_Notification';
        push @dataRPorts_a,
        {
            'ShortName' => $RPortName_s,
            'Interface' => $nameNotificationInterface_s
        };

      push @dataSynchronousServerCallPoints_a,
      {
          'ShortName'          => 'SSCP_' . $nameSignal_s . '_Notification',
          'OperationInterface' => $nameNotificationInterface_s,
          'OperationName'      => 'Notification',
          'InvokedOnRPort'     => $RPortName_s
      };
    }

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
          'OperationInterface' => $nameServiceInterface_s,
          'OperationName'      => $dataOperation_ph->{'ShortName'},
          'InvokedOnPPort'     => $nameSignal_s,
          'StartRunnable'      => $dataOperation_ph->{'ShortName'}
        };
      }
    }
    push @dataPortApiOptionsP_a,
    {
      'ShortName' => 'PDA_' . $nameSignal_s,
      'PPort'     => $nameSignal_s,
      'Type'      => 'rba_IoSigIcu_idSignal_tu16',
      'Value'     => $idSignal_s
    };
  }

  # Prepare runnables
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
    elsif( $dataOperation_ph->{'Interface'} eq 'Notification' )
    {
      push @dataRunnables_a,
      {
        'ShortName'                   => 'Notification',
        'Symbol'                      => $nameComponent_s . '_Notification',
        'IsReentrant'                 => 'true',
        'SynchronousServerCallPoints' => \@dataSynchronousServerCallPoints_a
      };
    }
  }

  rba_IoSigIcu_Arxml_Ext::ArxmlServiceComponentType(
    \%arxmlContextSwcd_h,
    {
      'ShortName'        => $nameComponent_s,
      'PPorts'           => \@dataPPorts_a,
      'RPorts'           => \@dataRPorts_a,
      'InternalBehavior' => {
        'ShortName'      => 'SwcInternalBehavior',
        'DataTypeMappingSetRef' => '/RB/RBA/rba_IoSigIcu/DataTypeMappingSets/DataTypeMappingSet',
        'Events'         => { 'OperationInvoked' => \@dataOperationInvokedEvents_a },
        'PortApiOptionsP' => \@dataPortApiOptionsP_a,
        'PortApiOptionsR' => \@dataPortApiOptionsR_a,
        'Runnables'      => \@dataRunnables_a
      }
    }
  );

  # Generate the component implementation section
  rba_IoSigIcu_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'SwcImplementations' );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'ELEMENTS' );
  rba_IoSigIcu_Arxml_Ext::ArxmlSwcImplementation(
    \%arxmlContextSwcd_h,
    {
      'ShortName'        => $nameComponent_s,
      'Component'        => $nameComponent_s,
      'InternalBehavior' => 'SwcInternalBehavior',
      'SwcBswMappingRef' => '/RB/RBA/' . $nameComponent_s . '/SwcBswMappings/' . $nameComponent_s
    }
  );
  rba_IoSigIcu_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'ELEMENTS' );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'SwcImplementations' );


  # Generate the footer of the file and write the file contents to the output file
  rba_IoSigIcu_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, $nameComponent_s );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'RBA' );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'RB' );
  rba_IoSigIcu_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigIcu_Arxml_Ext::ArxmlFileEnd( \%arxmlContextSwcd_h, $nameComponent_s . '_Cfg_SWCD.arxml', $dirDestination_s );
}

#---------------------------------------------------------------------------------------------------
#
# GenerateEmptyFiles
#
# Generates empty template files
#
# parameters:
# $_[0]: Name of the invoking action
# $_[1]: Destination directory for the generated file
# $_[2]: Destination directory for the generated source files [IN]
# $_[3]: Destination directory for the generated arxml files [IN]
# $_[4]: Source directory of template files [IN]
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GenerateEmptyFiles
{
    # Store supplied information
    my $nameAction_s            = $_[0];
    my $dirDestination_s        = $_[1];
    my $dirDestinationSources_s = $_[2];
    my $dirDestinationArxml_s   = $_[3];
    my $dirSource_s             = $_[4];

    # Create empty file rba_IoSigIcu_PBcfg.c
    my $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
    my $nameGenFile_s = 'rba_IoSigIcu_PBcfg.c';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

    # Create empty file rba_IoSigIcu_PBcfg.h
    $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
    $nameGenFile_s = 'rba_IoSigIcu_PBcfg.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

    # Create empty file rba_IoSigIcu_Cfg_Cbk.h
    $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
    $nameGenFile_s = 'rba_IoSigIcu_Cfg_Cbk.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

    # Create empty file rba_IoSigIcu_Cfg.c
    $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
    $nameGenFile_s = 'rba_IoSigIcu_Cfg.c';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

    # Create file rba_IoSigIcu_Cfg.h
    $contentsGenFile_s ="/* IoSigIcu Component is Deactivated*/\n"
                       . "\n#ifndef RBA_IOSIGICU_CFG_H"
                       . "\n#define RBA_IOSIGICU_CFG_H\n\n";
    $contentsGenFile_s .= CreateDefine( 'RBA_IOSIGICU_CFG_MODULE_ACTIVE', 'STD_OFF' );
    $contentsGenFile_s .= "\n#endif";
    $nameGenFile_s = 'rba_IoSigIcu_Cfg.h';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

    # Create file rba_IoSigIcu_Cfg_Cal.c
    $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
    $nameGenFile_s     = 'rba_IoSigIcu_Cfg_Cal.c';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestinationSources_s . $nameGenFile_s, $contentsGenFile_s );

    # Minimum content for empty SWCD or BSWMD arxml files
    # This content is needed as minimum to prevent errors with the RTE generator
    my $arxmlMinContent_s = "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    . "<AUTOSAR xmlns='http://autosar.org/schema/r4.0' "
    . "xmlns:xsi='http://www.w3.org/2001/XMLSchema-instance' "
    . "xsi:schemaLocation='http://autosar.org/schema/r4.0 autosar_4-0-2.xsd'>\n"
    . "</AUTOSAR>\n";

    # Create file rba_IoSigIcu_Static_BSWMD.arxml
    $contentsGenFile_s = $arxmlMinContent_s;
    $nameGenFile_s     = 'rba_IoSigIcu_Static_BSWMD.arxml';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestinationArxml_s . $nameGenFile_s, $contentsGenFile_s );

    # Create file rba_IoSigIcu_Cfg_SWCD.arxml
    $contentsGenFile_s = $arxmlMinContent_s;
    $nameGenFile_s     = 'rba_IoSigIcu_Cfg_SWCD.arxml';
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile( $dirDestinationArxml_s . $nameGenFile_s, $contentsGenFile_s );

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
  my $nameTemplateFile_s = 'rba_IoSigIcu_Cfg.ct';
  my $nameGenFile_s = 'rba_IoSigIcu_Cfg.c';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIcu', $dirSource_s.$nameTemplateFile_s);

  # Fill In the RBA_IOSIGICU_CFG_DEVICE_INCLUDES section
  my $codeDeviceIncludes_s = '';
  foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
  {
    my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigIcu_DeviceHeader'};
    my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigIcu_DeviceCompName'};
    $codeDeviceIncludes_s .= "#include \"$ecucDeviceHeader_s\"\n";
    $codeDeviceIncludes_s .= "#if (!defined(" . uc($ecucDeviceCompName_s) .
                             "_AR_RELEASE_MAJOR_VERSION) || (" . uc($ecucDeviceCompName_s) .
                             "_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION))\n";
    $codeDeviceIncludes_s .= "#error \"AUTOSAR major version undefined or mismatched\"\n";
    $codeDeviceIncludes_s .= "#endif\n";
    $codeDeviceIncludes_s .= "#if (!defined(" . uc($ecucDeviceCompName_s) .
                             "_AR_RELEASE_MINOR_VERSION) || (" . uc($ecucDeviceCompName_s) .
                             "_AR_RELEASE_MINOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION))\n";
    $codeDeviceIncludes_s .= "#error \"AUTOSAR minor version undefined or mismatched\"\n";
    $codeDeviceIncludes_s .= "#endif\n";
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_CFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

  # Fill In the RBA_IOSIGICU_CFG_DEVICE_LIST section
  my $codeDeviceList_s = '';
  $codeDeviceList_s .= "const rba_IoSigIcu_DeviceInterface_tst * const rba_IoSigIcu_Cfg_DeviceInterfaces_cpcast";
  $codeDeviceList_s .= "[RBA_IOSIGICU_CFG_NUM_DEVICES] =\n";
  $codeDeviceList_s .= "{\n";
  foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
  {
    my $ecucDeviceDescName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigIcu_DeviceDescName'};
    $codeDeviceList_s .= "    &$ecucDeviceDescName_s,\n";
  }
  $codeDeviceList_s =~ s/,$//; # Delete last comma
  $codeDeviceList_s .= "};";

  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_CFG_DEVICE_LIST\/>/$codeDeviceList_s/;

  # Write the filled In template to the Input file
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
# $_[3]: Reference to (already prepared) signal information [IN]
# $_[4]: Reference to (already prepared) device information [IN]
# $_[5]: Reference to unique dataset information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GeneratePBcfgC
{
  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucSignals_ph   = $_[3];
  my $ecucDevices_ph   = $_[4];
  my $uniqueList_ph    = $_[5];
  my $nameTemplateFile_s = 'rba_IoSigIcu_PBcfg.ct';
  my $nameGenFile_s = 'rba_IoSigIcu_PBcfg.c';

  # Load the template file
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIcu', $dirSource_s.$nameTemplateFile_s);

  # Convert PB data set unique list into PB data assignment list
  my $assignmentsubList_ph = ();

  # loop over the PB data set unique list
  foreach my $currDataSetName_s (sort keys %{$uniqueList_ph})
  {
      # copy data set name to the assignment list
      $assignmentsubList_ph->{$currDataSetName_s} = $currDataSetName_s;

      foreach my $currSubSetName_s (@{$uniqueList_ph->{$currDataSetName_s}})
      {
          # copy data set name to the assignment list
          $assignmentsubList_ph->{$currSubSetName_s} = $currDataSetName_s;
      }
  }
  # Fill out the RBA_IOSIGICU_ID_PBCFG_DATASETS section
  my $datasetId_s = '';
  my $datasetIdValue_s = 0;
  foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
  {
      $datasetId_s .= "// Index of data set \"$nameDataSet_s\"\n";
      $datasetId_s .= "const rba_IoSigIcu_ConfigType ".$nameDataSet_s." = ".$datasetIdValue_s.";\n";
      $datasetIdValue_s = $datasetIdValue_s + 1;
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  # Fill In the RBA_IOSIGICU_CFG_SIGNAL_LISTS section
  my $numSignals_s = keys(%{$ecucSignals_ph->{'SignalNames'}});
  my $codeSignalLists_s = '';
  # Check for existence of signal configuration
  if ( $numSignals_s > 0)
  {
    foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
    {
        if ( $nameDataSet_s eq $assignmentsubList_ph->{$nameDataSet_s} )
        {
            $codeSignalLists_s .= "\n";
            $codeSignalLists_s .= "// Array of descriptors of all signals used in data set \"$nameDataSet_s\"\n";
            $codeSignalLists_s .= "static const rba_IoSigIcu_SignalConfig_tst " . $nameDataSet_s . "SignalDescs_acst";
            $codeSignalLists_s .= "[RBA_IOSIGICU_CFG_NUM_SIGNALS] =\n";
            $codeSignalLists_s .= "{\n";
            foreach my $nameSignal_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}})))
            {
                my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
                my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigIcu_ConnectedTo'};
                # Only first connection is relevant (parallel connections are handled on lower layers)
                my $ecucSignalDeviceType_s = GetDeviceType($nameAction_s, $ecucSignalConnectedTo_pa);
                my $ecucDeviceCompName_s   =  $ecucDevices_ph->{$ecucSignalDeviceType_s}
                                                             ->{'rba_IoSigIcu_DeviceCompName'};
                my $ecuSignalId_s          = $ecucDeviceCompName_s ."Conf_".$ecucDeviceCompName_s .
                                             "_SignalIcu_" .$nameSignal_s;
                $codeSignalLists_s .= "    {\n";
                $codeSignalLists_s .= "        // Signal \"$nameSignal_s\"\n";
                $codeSignalLists_s .= "        RBA_IOSIGICU_CFG_DEVICE_TYPE_" . uc($ecucSignalDeviceType_s) . ",\n";
                $codeSignalLists_s .= "        $ecuSignalId_s\n";
                $codeSignalLists_s .= "    },\n";
            }
            $codeSignalLists_s =~ s/,$//; # Delete last comma
            $codeSignalLists_s .= "};\n";
        }
    }
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_CFG_SIGNAL_LISTS\/>/$codeSignalLists_s/;

  # Fill In the RBA_IOSIGICU_PBCFG_DEVICE_INCLUDES section
  my $codeDeviceIncludes_s = '';
  foreach my $nameDevice_s (sort(keys(%{$ecucDevices_ph})))
  {
    my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigIcu_DeviceHeader'};
    my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigIcu_DeviceCompName'};
    $codeDeviceIncludes_s   .= GenerateInclude($ecucDeviceHeader_s,$ecucDeviceCompName_s);
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_PBCFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

  # Fill In the RBA_IOSIGICU_PBCFG_DATASETS section
  my $codeDataSets_s = '';
  $codeDataSets_s .= "// Array with all configured post build data sets\n";
  $codeDataSets_s .= "const rba_IoSigIcu_PbConfig_tst rba_IoSigIcu_PbConfigTable_ast[RBA_IOSIGICU_NUM_CONFIGSETS] =\n";
  $codeDataSets_s .= "{\n";
  foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
  {
    $codeDataSets_s .= "    {\n";
    # Check for existence of signal configuration
    if ( $numSignals_s > 0)
    {
        # Add unique PB data sets to the array, only
        $codeDataSets_s .= "        ".$assignmentsubList_ph->{$nameDataSet_s}."SignalDescs_acst\n";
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
  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_PBCFG_DATASETS\/>/$codeDataSets_s/;

  # Fill out the RBA_IOSIGICU_CALLBACK_DEFINITIONS section
  my $codeCallBackDef_s;

  if ( $numSignals_s > 0 )
  {
      foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
      {
          # Get the post build dataset's ID
          my $postBuildCfgID_s = GetPostBuildVariantName($nameAction_s,$nameDataSet_s);

          # Create function definition for rba_IoSigIcu_<SignalName>_<DatasetID>_Notification
          foreach my $signalName_s (sort(keys (%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} })))
          {
              my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$signalName_s};
              my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigIcu_ConnectedTo'};

              # Get the Device type from the connectedTo info
              my $ecucSignalDeviceType_s   = GetDeviceType($nameAction_s, $ecucSignalConnectedTo_pa);

              # If Device Type is NULL, skip the definitions for Callback
              if ( $ecucSignalDeviceType_s ne 'NULL' )
              {
                  # If R-Port generation is set to true, create a Notification function call via RTE
                  if ( $ecucSignal_ph->{'rba_IoSigIcu_CallbackNotificationRPortGen'} == 1 )
                  {
                      $codeCallBackDef_s .= "// Callback definition for Signal " . $signalName_s . "\n";
                      $codeCallBackDef_s .=
                           "void rba_IoSigIcu_" . $signalName_s . $postBuildCfgID_s . "_Notification(void)\n";
                      $codeCallBackDef_s .= "{\n";

                      # Create a call if C-Function is also present
                      if ( exists ($ecucSignal_ph->{'rba_IoSigIcu_Notification'}) )
                      {
                          $codeCallBackDef_s .= "    ".$ecucSignal_ph->{'rba_IoSigIcu_Notification'}."();\n";
                      }

                      $codeCallBackDef_s .=
                      "    (void) Rte_Call_" . $signalName_s . "_Notification_Notification();\n";
                      $codeCallBackDef_s .= "}\n\n";
                  }
                  else
                  {
                      # If only C-function is configured for Notification, create a call in the definition of the function,
                      # rba_IoSigIcu_<SignalName>_<DatasetID>_Notification
                      if ( exists ($ecucSignal_ph->{'rba_IoSigIcu_Notification'}) )
                      {
                          $codeCallBackDef_s .= "// Callback definition for Signal " . $signalName_s . "\n";
              $codeCallBackDef_s .=
                           "void rba_IoSigIcu_" . $signalName_s . $postBuildCfgID_s . "_Notification(void)\n";
              $codeCallBackDef_s .= "{\n";
              $codeCallBackDef_s .= "    ".$ecucSignal_ph->{'rba_IoSigIcu_Notification'}."();\n";
              $codeCallBackDef_s .= "}\n\n";
            }
          }
        }
      }
    }
  }
  if (!defined ($codeCallBackDef_s))
  {
      $codeCallBackDef_s .= "// There is no Callback function" ;
  }

  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_CALLBACK_DEFINITIONS\/>\n/$codeCallBackDef_s/;
  # Write the filled In template to the Input file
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
# $_[3]: Reference to (already prepared) signal information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GeneratePBcfgH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $ecucSignals_ph   = $_[3];

    my $ExternDeclaration_s ;
    my $SearchString_s      ;
    my $PrintExternDeclaration_s;

    # Load the template file
    my $nameTemplateFile_s = 'rba_IoSigIcu_PBcfg.ht';
    conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

    my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIcu', $dirSource_s . $nameTemplateFile_s);

    # Fill out the RBA_IOSIGICU_NUM_PBCFG_DATASETS section
    my $numDataSets_s = keys(%{$ecucSignals_ph->{'DataSetsSignals'}});
    my $numDataSetsDefine_s = CreateDefine('RBA_IOSIGICU_NUM_CONFIGSETS',$numDataSets_s);
    $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_NUM_PBCFG_DATASETS\/>\n/$numDataSetsDefine_s/;

    # Fill In the RBA_IOSIGICU_NEWID_PBCFG_DATASETS and RBA_IOSIGICU_ID_PBCFG_DATASETS section
    my $datasetId_s = '';
    my $datasetNewId_s = '';
    my $nameVariant_s;
    foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
    {
        $datasetId_s .= "extern const rba_IoSigIcu_ConfigType " . $nameDataSet_s . ";\n";
        if ($numDataSets_s > 1)
        {
            $nameVariant_s = GetPostBuildVariantName($nameAction_s, $nameDataSet_s);
        }
        else
        {
            $nameVariant_s = '';
        }
        $datasetNewId_s .= CreateDefine('rba_IoSigIcu_Config'.$nameVariant_s, $nameDataSet_s);
    }
    $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_NEWID_PBCFG_DATASETS\/>\n/$datasetNewId_s/;
    $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

    # Fill out the RBA_IOSIGICU_PBCFG_DATASETS section
    my $datasetTable_s = '';
    $datasetTable_s = "extern const rba_IoSigIcu_PbConfig_tst rba_IoSigIcu_PbConfigTable_ast[RBA_IOSIGICU_NUM_CONFIGSETS];\n";
    $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_PBCFG_DATASETS\/>\n/$datasetTable_s/;

    # Write the filled In template to the output file
    my $nameGenFile_s = 'rba_IoSigIcu_PBcfg.h';
    ;
    conf_process::Log("Writing generated file \"$nameGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);

}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgCbkH: Generates the prototypes for callback function
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) signal information [IN]
#----------------------------------------------------------------------------------------------------------------------

sub GenerateCfgCbkH
{
    # Store supplied information
    my $nameAction_s     = $_[0];
    my $dirSource_s      = $_[1];
    my $dirDestination_s = $_[2];
    my $ecucSignals_ph   = $_[3];

    my $ExternDeclaration_s ;
    my $SearchString_s      ;
    my $PrintExternDeclaration_s;

    # Load the template file
    my $nameCbkTemplateFile_s = 'rba_IoSigIcu_Cfg_Cbk.ht';
    conf_process::Log("Loading template file \"$nameCbkTemplateFile_s\".");
    my $contentsGenFileCbk_s = conf_process::GetFileContent('rba_IoSigIcu', $dirSource_s . $nameCbkTemplateFile_s);

    # Fill out the RBA_IOSIGICU_CALLBACK_DECLARATIONS section
    my $numSignals_s = keys(%{$ecucSignals_ph->{'SignalNames'}});

    my %callbackFctNames_h = ();

    if ( $numSignals_s > 0)
    {
        foreach my $nameDataSet_s (sort(keys(%{$ecucSignals_ph->{'DataSetsSignals'}})))
        {
            foreach my $signalName_s (sort(keys (%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} })))
            {
                my $ecucSignal_ph = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$signalName_s};

                # If Callback function exists, create extern declarations
                if ( exists ($ecucSignal_ph->{'rba_IoSigIcu_Notification'}) )
                {
                    # Store the function name in a hash as a key, so each function name is considered only once
                    my $rba_IoSigIcu_Notification_s = $ecucSignal_ph->{'rba_IoSigIcu_Notification'};
                    $callbackFctNames_h{$rba_IoSigIcu_Notification_s} = 1;
                }
            }
        }

        # Create extern declarations for each unique function name
        my @uniqueFctNames_a = sort keys %callbackFctNames_h;
        foreach my $uniqueFctName_s ( @uniqueFctNames_a )
        {
            $PrintExternDeclaration_s .= "extern void ". $uniqueFctName_s ."(void);\n";
        }
    }


    if ( !defined $PrintExternDeclaration_s )
    {
        $PrintExternDeclaration_s .= "// There is no Callback function assigned for a Signal";
    }
    $PrintExternDeclaration_s =~ s/\n$//; # Delete extra new line
    $contentsGenFileCbk_s =~ s/<\/RBA_IOSIGICU_CALLBACK_DECLARATIONS\/>\n/$PrintExternDeclaration_s\n/;

    # Write the filled In template to the output file
    my $nameCbkGenFile_s = 'rba_IoSigIcu_Cfg_Cbk.h';

    conf_process::Log("Writing generated file \"$nameCbkGenFile_s\".");
    conf_process::GenerateFile($dirDestination_s . $nameCbkGenFile_s, $contentsGenFileCbk_s);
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

  my $compName_s = "rba_IoSigIcu";
  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigIcu_Cfg_Cal.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigIcu', $dirSource_s . $nameTemplateFile_s);

  my $code_s = "";
  my $calSupport_s = keys(%{$calInfo_ph});
  if( $calSupport_s > 0)
  {
    my $loopCntr_s = 0;
    foreach my $nameDataSet_s (sort(keys( %{$calInfo_ph}) ) )
    {
      if( $loopCntr_s == 0 )
      {
          $code_s .= "        if( rba_IoSigIcu_Prv_idxPbConfig_u8 == " . $nameDataSet_s . " )\n";
      }
      else
      {
          $code_s .= "        else if( rba_IoSigIcu_Prv_idxPbConfig_u8 == " . $nameDataSet_s . " )\n";
      }
      $code_s .= "        {\n";
      $code_s .= "            switch( idAswSignal_u16 )\n";
      $code_s .= "            {\n";

      foreach my $nameSignal_s (sort(keys( %{$calInfo_ph->{$nameDataSet_s}} ) ) )
      {
        $code_s .= "                case( " . $calInfo_ph->{$nameDataSet_s}->{$nameSignal_s}->{'Value'} . "U ): // "
          . "function is called for signal " . $nameSignal_s . "\n";
        $code_s .= "                    idCalSignal_u16 = SchM_CData_" . $compName_s . "_" . $compName_s;
        $code_s .= GetPostBuildVariantName($nameAction_s, $nameDataSet_s)
          . "_" . $nameSignal_s;
        $code_s .= "_C();\n";
        $code_s .= "                break;\n";
      }

      $code_s .= "                default:\n";
      $code_s .= "                    // invalid signal id or no calibration variable configured for this signal id,\n";
      $code_s .= "                   // so return the signal id 1:1 to the service function\n";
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

  $contentsGenFile_s =~ s/<\/RBA_IOSIGICU_CFG_CALVAR_EVAL\/>\n/$code_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigIcu_Cfg_Cal.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GetRteOperationsLookup: Returns a list of rba_IoSigIcu operations and their properties (as a reference to an array)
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
      'ShortName' => 'GetInputState',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'stSignal_pu8',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigIcu_stSignal_appl_tu8',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GETINPUTSTATE',
      'EntryName'   => 'rba_IoSigIcu_GetInPutState',
      'EntityName'  => 'GetInputState',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigIcu_GetInPutState'
    },
    {
      'ShortName' => 'GetTimeElapsed',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'tiElapsed_pu32',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigIcu_tiValue_appl_tu32',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GETTIMEELAPSED',
      'EntryName'   => 'rba_IoSigIcu_GetTimeElapsed',
      'EntityName'  => 'GetTimeElapsed',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigIcu_GetTimeElapsed'
    },
    {
      'ShortName' => 'GetDutyCycleValues',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'DutyCycle_pst',
          'Type'      => 'structure',
          'TypeName'  => 'rba_IoSigIcu_DutyCycle_appl_tst',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GETDUTYCYCLEVALUES',
      'EntryName'   => 'rba_IoSigIcu_GetDutyCycleValues',
      'EntityName'  => 'GetDutyCycleValues',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigIcu_GetDutyCycleValues'
    },
    {
      'ShortName' => 'SetActivationCondition',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'stActivationType_u8',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigIcu_ActivationType_appl_tu8',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'SETACTIVATIONCONDITION',
      'EntryName'   => 'rba_IoSigIcu_SetActivationCondition',
      'EntityName'  => 'SetActivationCondition',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigIcu_SetActivationCondition'
    },
    {
      'ShortName'   => 'EnableNotification',
      'Interface'   => 'Service',
      'Arguments'   => [],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'ENABLENOTIFICATION',
      'EntryName'   => 'rba_IoSigIcu_EnableNotification',
      'EntityName'  => 'EnableNotification',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigIcu_EnableNotification'
    },
    {
      'ShortName'   => 'DisableNotification',
      'Interface'   => 'Service',
      'Arguments'   => [],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'DISABLENOTIFICATION',
      'EntryName'   => 'rba_IoSigIcu_DisableNotification',
      'EntityName'  => 'DisableNotification',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigIcu_DisableNotification'
    },
    {
      'ShortName' => 'StartTimestamp',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'Buffer_pu32',
          'Type'      => 'uint32',
          'Direction' => 'OUT'
        },
        {
          'ShortName' => 'BufferSize_u16',
          'Type'      => 'uint16',
          'Direction' => 'IN'
        },
        {
          'ShortName' => 'NotifyInterval_u16',
          'Type'      => 'uint16',
          'Direction' => 'IN'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'STARTTIMESTAMP',
      'EntryName'   => 'rba_IoSigIcu_StartTimestamp',
      'EntityName'  => 'StartTimestamp',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigIcu_StartTimestamp'
    },
    {
      'ShortName'   => 'StopTimestamp',
      'Interface'   => 'Service',
      'Arguments'   => [],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'STOPTIMESTAMP',
      'EntryName'   => 'rba_IoSigIcu_StopTimestamp',
      'EntityName'  => 'StopTimestamp',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigIcu_StopTimestamp'
    },
    {
      'ShortName' => 'GetTimestampIndex',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'idTimestamp_pu16',
          'Type'      => 'uint16',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GETTIMESTAMPINDEX',
      'EntryName'   => 'rba_IoSigIcu_GetTimestampIndex',
      'EntityName'  => 'GetTimestampIndex',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigIcu_GetTimestampIndex'
    },
    {
      'ShortName' => 'GetChannelLevel',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'stLevel_pu8',
          'Type'      => 'uint8',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GETCHANNELLEVEL',
      'EntryName'   => 'rba_IoSigIcu_GetChannelLevel',
      'EntityName'  => 'GetChannelLevel',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigIcu_GetChannelLevel'
    },
    {
        'ShortName'   => 'Notification',
        'Interface'   => 'Notification',
        'Arguments'   => [],
        'Errors'      => ['E_NOT_OK'],
        'Enabled'     =>
        {
            'ApiClass'    => 1,
            'DatasetOnly' => 0,
            'ByStatusApi' => 0,
        },
        'EventPrefix' => '',
        'EntryName'   => '',
        'EntityName'  => '',
        'EntityType'  => '',
        'RunblSymbol' => ''
    },
  );
  return \@dataOperations_a;
}

#----------------------------------------------------------------------------------------------------------------------
# GetCalibrationInfo: Parses the validated hashes for calibration information and stores it
# in a more efficient structure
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
  my @connectors_a;
  foreach my $nameDataSet_s (sort(keys( %{$ecucSignals_ph->{'DataSetsSignals'} }) ) )
  {
    foreach my $signalName_s (sort(keys (%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} })))
    {
      if( $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$signalName_s}->{'rba_IoSigIcu_Calibratable'} == 1 )
      {
        # the routing for this signal shall be calibratable, so we evaluate the connector string
        my $calibSignal_s = $ecucSignals_ph->{'DataSetsSignals'}
                                           ->{$nameDataSet_s}
                                           ->{$signalName_s}
                                           ->{'rba_IoSigIcu_ConnectedTo'};
        $calibInfo_h{$nameDataSet_s}{$signalName_s}{'Connector'} = $calibSignal_s;
        # store the signal id in the hash, it will be used as initial value for the calibration variable
        $calibInfo_h{$nameDataSet_s}{$signalName_s}{'Value'} = $ecucSignals_ph->{'SignalId'}->{$signalName_s};

        # store the Calibration Alter text in the hash, it will be used as compumethod for the calibration variable
        if ( defined ( $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}
                                                           ->{$signalName_s}->{'rba_IoSigIcu_CalibAlterText'}))
        {
            my $calibAlterText_s = $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}
                                                  ->{$signalName_s}->{'rba_IoSigIcu_CalibAlterText'};
            $calibInfo_h{$nameDataSet_s}{$signalName_s}{'Text'} = $calibAlterText_s;
        }
      }
    }
  }

  return %calibInfo_h;
}

#----------------------------------------------------------------------------------------------------------------------

#**********************************************************************************************************************
# Helper methods
#**********************************************************************************************************************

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
  my $ReturnError = '';

  # Get the ECUC values
  if (!defined($ecuc_ph))
  {
    $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No ECU configuration values found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoSigIcu_General'};
  if (!defined($ecucGeneral_ph))
  {
    $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No general section found in ECU configuration parameters!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }

   # Validate and store the arxml version selection
    my $ecucArxmlVersion_ph = $ecucGeneral_ph->{'rba_IoSigIcu_GenArxmlVersion'};
    my $ecucArxmlVersion_s  = $ecucArxmlVersion_ph->{'content'};
    if ( !defined($ecucArxmlVersion_s) )
    {
        $ecucArxmlVersion_s = 'GEN_ARXML_VERSION_402';
    }
    if ( $ecucArxmlVersion_s ne 'GEN_ARXML_VERSION_402' )
    {
        conf_process::Exit("ERROR ($nameAction_s): Invalid setting of the arxml version parameter!");
    }
    $result_h{'rba_IoSigIcu_GenArxmlVersion'} = $ecucArxmlVersion_s;

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoSigIcu_DevErrorDetect'};
  if (!defined($ecucDevErrorDetect_ph))
  {
    $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No development error detection setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  $result_h{'rba_IoSigIcu_DevErrorDetect'} = conf_process::GetBoolean($ecucDevErrorDetect_ph->{'content'},
                                "ERROR ($nameAction_s): Invalid setting of the development error detection parameter!");

  # Validate and store the signal request handling switch
  my $ecucRequestHandling_ph = $ecucGeneral_ph->{'rba_IoSigIcu_RequestHandling'};
  if (!defined($ecucRequestHandling_ph))
  {
    $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No signal request handling setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  my $ecucRequestHandling_s = $ecucRequestHandling_ph->{'content'};
  if (($ecucRequestHandling_s ne 'Ignore') && ($ecucRequestHandling_s ne 'Strict'))
  {
    $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Invalid setting of the signal request handling parameter!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  $result_h{'rba_IoSigIcu_RequestHandling'} = $ecucRequestHandling_s;

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoSigIcu_VersionInfoApi'};
  if (!defined($ecucVersionInfoApi_ph))
  {
    $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No version info API setting found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  $result_h{'rba_IoSigIcu_VersionInfoApi'} = conf_process::GetBoolean($ecucVersionInfoApi_ph->{'content'},
                                           "ERROR ($nameAction_s): Invalid setting of the version info API parameter!");

  if ($ReturnError)
  {
    conf_process::Exit("$ReturnError");
  }
  else
  {
    # Return result
    return %result_h;
  }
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
  my $ReturnError = '';

  # Get the ECUC values
  if (!defined($ecuc_ph))
  {
    $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No ECU configuration values found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }

  # Get device information from ECUC values and store them in normalized form
  my $ecucDevice_pa = $ecuc_ph->{'rba_IoSigIcu_Device'};
  if (!defined($ecucDevice_pa))
  {
    $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No device information found in ECU configuration parameters!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  %result_h = GetHashFromKeyedArray($nameAction_s, $ecucDevice_pa, 'rba_IoSigIcu_Device', 'rba_IoSigIcu_Device__KEY');
  my $numDevices_s = keys(%result_h);
  if ($numDevices_s < 1)
  {
    $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   At least one device must be defined in the ECU configuration parameters!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  foreach my $nameDevice_s (sort(keys(%result_h)))
  {
    my $ecucDevice_ph = $result_h{$nameDevice_s};
    my %resultDevice_h;

    # Validate device short name
    if ((length($nameDevice_s) == 0) || ($nameDevice_s =~ /[^A-Za-z0-9_]/))
    {
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The device name \"$nameDevice_s\" contains invalid characters or is empty!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }

    # Validate and store device driver's component name
    my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoSigIcu_DeviceCompName'};
    if (!defined($ecucDeviceCompName_ph))
    {
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No driver component name found for device \"$nameDevice_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
    my $ecucDeviceCompName_s = $ecucDeviceCompName_ph->{'content'};
    if ((length($ecucDeviceCompName_s) == 0) || ($ecucDeviceCompName_s =~ /[^A-Za-z0-9_]/))
    {
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The drive component name for device \"$nameDevice_s\" contains invalid characters or is empty!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
    $resultDevice_h{'rba_IoSigIcu_DeviceCompName'} = $ecucDeviceCompName_s;

    # Validate and store device descriptor name
    my $ecucDeviceDescName_ph = $ecucDevice_ph->{'rba_IoSigIcu_DeviceDescName'};
    if (!defined($ecucDeviceDescName_ph))
    {
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No descriptor name found for device \"$nameDevice_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
    my $ecucDeviceDescName_s = $ecucDeviceDescName_ph->{'content'};
    if ((length($ecucDeviceDescName_s) == 0) || ($ecucDeviceDescName_s =~ /[^A-Za-z0-9_]/))
    {
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The descriptor name for device \"$nameDevice_s\" contains invalid characters or is empty!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
    $resultDevice_h{'rba_IoSigIcu_DeviceDescName'} = $ecucDeviceDescName_s;

    # Validate and store device header file name
    my $ecucDeviceHeader_ph = $ecucDevice_ph->{'rba_IoSigIcu_DeviceHeader'};
    if (!defined($ecucDeviceHeader_ph))
    {
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No header file name found for device \"$nameDevice_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
    my $ecucDeviceHeader_s = $ecucDeviceHeader_ph->{'content'};
    if ((length($ecucDeviceHeader_s) == 0) || ($ecucDeviceHeader_s =~ /[^A-Za-z0-9_.]/))
    {
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The header file name for device \"$nameDevice_s\" contains invalid characters or is empty!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
    $resultDevice_h{'rba_IoSigIcu_DeviceHeader'} = $ecucDeviceHeader_s;

    # Validation of this device is finished
    # -> replace the original device data structure with the simplified structure prepared above
    $result_h{$nameDevice_s} = \%resultDevice_h;
  }
  if ($ReturnError)
  {
    conf_process::Exit("$ReturnError");
  }
  else
  {
    # Return result
    return %result_h;
  }
}
#----------------------------------------------------------------------------------------------------------------------
# GetDeviceType: Extracts the device type from a given ConnectedTo string.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: ConnectedTo string [IN]
#
# Example:
# Input:   "ICU_1"
# Returns: "ICU"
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
  my $ReturnError = '';

  # Get the ECUC values
  if (!defined($ecuc_ph))
  {
    $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No ECU configuration values found!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }

  # Get the configuration data sets from ECUC values and store them in normalized form
  my $ecucDataSets_pa = $ecuc_ph->{'rba_IoSigIcu_ConfigSet'};
  if (!defined($ecucDataSets_pa))
  {
    $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No configuration data set section found in ECU configuration parameters!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  my %ecucDataSetsSignals_h;
  %ecucDataSetsSignals_h = GetHashFromKeyedArray($nameAction_s, $ecucDataSets_pa, 'rba_IoSigIcu_ConfigSet',
                                                 'rba_IoSigIcu_ConfigSet__KEY');
  my $numDataSets_s = keys(%ecucDataSetsSignals_h);
  if ($numDataSets_s < 1)
  {
    $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   At least one configuration data set must be defined in the ECU configuration parameters!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
  }
  foreach my $nameDataSet_s (sort(keys(%ecucDataSetsSignals_h)))
  {
    # Validate data set short name
    if ((length($nameDataSet_s) == 0) || ($nameDataSet_s =~ /[^A-Za-z0-9_]/))
    {
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The data set name \"$nameDataSet_s\" contains invalid characters or is empty!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }

    # Get the signals of this data set from ECUC values and store them in normalized form
    my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoSigIcu_Signal'};
    my %ecucSignals_h = GetHashFromKeyedArray($nameAction_s, $ecucSignals_pa, 'rba_IoSigIcu_Signal',
                                              'rba_IoSigIcu_Signal__KEY');
    $ecucDataSetsSignals_h{$nameDataSet_s} = \%ecucSignals_h;
  }

  # Verify that all configuration data sets contain exactly the same set of valid signal names
  my %dataSetsPerSignal_h;
  foreach my $nameDataSet_s (sort(keys(%ecucDataSetsSignals_h)))
  {
    foreach my $nameSignal_s (sort(keys(%{$ecucDataSetsSignals_h{$nameDataSet_s}})))
    {
      # Validate signal short name
      if ((length($nameSignal_s) == 0) || ($nameSignal_s =~ /[^A-Za-z0-9_]/))
      {
        $ReturnError .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "# The signal name \"$nameSignal_s\" in data set \"$nameDataSet_s\" contains invalid characters or is empty!\n".
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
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
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Signal \"$nameSignal_s\" is not defined in all data sets!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
  }

  # Store the signal names in the corresponding global hash
  my %nameSignals_h;
  foreach my $nameSignal_s (sort(keys(%dataSetsPerSignal_h)))
  {
    # The value of the hash element will be filled below with the effective signal name
    # (which is potentially customer-specific)
    $nameSignals_h{$nameSignal_s} = undef;
  }

  # Validate signal requests (moved into own method to keep this method readable)
  ValidateSignalRequests($nameAction_s, $ecucGeneral_ph->{'rba_IoSigIcu_RequestHandling'},
                         $ecuc_ph->{'rba_IoSigIcu_SignalRequest'}, \%ecucDataSetsSignals_h, \%nameSignals_h);

  # Validate signal-specific settings (also across data sets where necessary)
  my $isFirstDataSet_s = 1;
  foreach my $nameDataSet_s (sort(keys(%ecucDataSetsSignals_h)))
  {
    foreach my $nameSignal_s (sort(keys(%{$ecucDataSetsSignals_h{$nameDataSet_s}})))
    {
      my $ecucSignal_ph = $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s};
      my %ecucSignal_h;

      # Validate and store customer-specific name
      my $ecucSignalCustSpecName_ph = $ecucSignal_ph->{'rba_IoSigIcu_0CustSpecName'};
      if (!defined($ecucSignalCustSpecName_ph))
      {
        # No customer-specific name defined in this data set
        # -> verify that no other data set defined a customer specific name for this signal
        if (defined($nameSignals_h{$nameSignal_s}))
        {
          $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The customer-specific name of signal \"$nameSignal_s\" is missing in data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
        }
      }
      else
      {
        # The current signal has a customer-specific name defined
        # -> verify that this name is equally defined in all data sets
        my $nameSignalCustSpec_s = $ecucSignalCustSpecName_ph->{'content'};
        if ((length($nameSignalCustSpec_s) == 0) || ($nameSignalCustSpec_s =~ /[^A-Za-z0-9_]/))
        {
          $ReturnError .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "# The customer-specific name of signal \"$nameSignal_s\" defined in data set \"$nameDataSet_s\" contains".
          "# invalid characters or is empty!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
        if (defined($nameSignals_h{$nameSignal_s}))
        {
          # Also defined in the already seen data sets
          # -> verify that it is identical
          if ($nameSignals_h{$nameSignal_s} cmp $nameSignalCustSpec_s)
          {
            $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The customer-specific name of signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" is different".
            "# from the customer-specific name in other data sets!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
        }
        else
        {
          # Not defined in the already seen data sets
          # -> this may only happen in the first data set
          if (!$isFirstDataSet_s)
          {
            $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# The customer-specific name of signal \"$nameSignal_s\" defined in data set \"$nameDataSet_s\" is".
            "# not present in every other data set!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
          $nameSignals_h{$nameSignal_s} = $nameSignalCustSpec_s;
        }
        $ecucSignal_h{'rba_IoSigIcu_0CustSpecName'} = $nameSignalCustSpec_s;
      }

      # Validate and store connectors
      my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigIcu_ConnectedTo'};
      if (!defined($ecucSignalConnectedTo_pa))
      {
        $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No connection information found for signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
      }
      else
      {
         # Check whether each connection matches the connection pattern
         $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigIcu_ConnectedTo'}{'content'};
        my $ecucSignalDeviceType_s    = GetDeviceType($nameAction_s, $ecucSignalConnectedTo_pa);

        # Check whether a device exists for each device type
        if (!exists($ecucDevices_ph->{$ecucSignalDeviceType_s}))
        {
          $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The device type \"$ecucSignalDeviceType_s\" configured for signal \"$nameSignal_s\" in data set".
            "# \"$nameDataSet_s\" does not exist in this project!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
        }
        $ecucSignal_h{'rba_IoSigIcu_ConnectedTo'} = $ecucSignalConnectedTo_pa;
      }

      # Validate and store init state setting
      if (defined($ecucSignal_ph->{'rba_IoSigIcu_DefaultStartEdge'}))
      {
        $ecucSignal_h{'rba_IoSigIcu_DefaultStartEdge'} = $ecucSignal_ph->{'rba_IoSigIcu_DefaultStartEdge'}->{'content'};
      }
      else
      {
         $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Default Start Edge of signal \"$nameSignal_s\" is missing in data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
      }

      # Validate and store  Filter time setting
      if (defined($ecucSignal_ph->{'rba_IoSigIcu_FilterTime'}))
      {
        $ecucSignal_h{'rba_IoSigIcu_FilterTime'} = $ecucSignal_ph->{'rba_IoSigIcu_FilterTime'}->{'content'};
      }
      else
      {
        $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Filter Time of signal \"$nameSignal_s\" is missing in data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
      }

      # Validate and store  MaxPeriode setting (optional parameter!)
      if (defined($ecucSignal_ph->{'rba_IoSigIcu_MaxPeriod'}))
      {
        $ecucSignal_h{'rba_IoSigIcu_MaxPeriod'} = $ecucSignal_ph->{'rba_IoSigIcu_MaxPeriod'}->{'content'};
      }

      # Validate and store R port Generation for callback setting
      my $rba_IoSigIcu_CallbackNotification_R_PortGen_s = 0;  #default from paramdef
      my $ecucCallbackRPortGen_ph = $ecucSignal_ph->{'rba_IoSigIcu_CallbackNotificationRPortGen'};
      if ( defined($ecucCallbackRPortGen_ph) )
      {
          $rba_IoSigIcu_CallbackNotification_R_PortGen_s =
                                                     conf_process::GetBoolean($ecucCallbackRPortGen_ph->{'content'});
      }
      $ecucSignal_h{'rba_IoSigIcu_CallbackNotificationRPortGen'} = $rba_IoSigIcu_CallbackNotification_R_PortGen_s ;

      # Validate and store  Measurement Mode setting
      if (defined($ecucSignal_ph->{'rba_IoSigIcu_MeasurementMode'}))
      {
        #  Notification
        if (exists ($ecucSignal_ph->{'rba_IoSigIcu_Notification'}))
        {
          my $signalMeasurementMode_s = $ecucSignal_ph->{'rba_IoSigIcu_MeasurementMode'}->{'content'};
          if( $signalMeasurementMode_s eq 'ICU_MODE_SIGNAL_EDGE_DETECT')
          {
            $ecucSignal_h{'rba_IoSigIcu_EdgeNotification'} = $ecucSignal_ph->{'rba_IoSigIcu_Notification'}->{'content'};
          }
          elsif( $signalMeasurementMode_s eq 'ICU_MODE_TIMESTAMP')
          {
            $ecucSignal_h{'rba_IoSigIcu_TimestampNotification'} = $ecucSignal_ph->{'rba_IoSigIcu_Notification'}
                                                                                ->{'content'};
          }
          $ecucSignal_h{'rba_IoSigIcu_MeasurementMode'} = $signalMeasurementMode_s;
        }
        else
        {
          $ecucSignal_h{'rba_IoSigIcu_MeasurementMode'} = $ecucSignal_ph->{'rba_IoSigIcu_MeasurementMode'}->{'content'};
        }
      }
      else
      {
        $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Measurement Mode of signal \"$nameSignal_s\" is missing in data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
      }

      # Validate and store  MinPeriode setting (optional parameter!)
      if (defined($ecucSignal_ph->{'rba_IoSigIcu_MinPeriod'}))
      {
        $ecucSignal_h{'rba_IoSigIcu_MinPeriod'} = $ecucSignal_ph->{'rba_IoSigIcu_MinPeriod'}->{'content'};
      }

      # Validate and store Signal MeasureProperty
      my $ecucSignalMeasureProperty_ph = $ecucSignal_ph->{'rba_IoSigIcu_SignalMeasureProperty'};
      if (defined($ecucSignalMeasureProperty_ph))
      {
        my $ecucSignalMeasureProperty_s = $ecucSignalMeasureProperty_ph->{'content'};
        $ecucSignal_h{'rba_IoSigIcu_SignalMeasureProperty'} = $ecucSignalMeasureProperty_s;
      }

      # Validate and store TimeStamp Measure property
      my $ecucSignalTimeStampMeasureproperty_ph = $ecucSignal_ph->{'rba_IoSigIcu_TimeStampMeasureproperty'};
      if (defined($ecucSignalTimeStampMeasureproperty_ph))
      {
        my $ecucSignalTimeStampMeasureproperty_s = $ecucSignalTimeStampMeasureproperty_ph->{'content'};
        $ecucSignal_h{'rba_IoSigIcu_TimeStampMeasureproperty'} = $ecucSignalTimeStampMeasureproperty_s;
      }

      # Validate and store TimeStamp Notification
      my $ecucSignalTimeStampNotify_ph = $ecucSignal_ph->{'rba_IoSigIcu_Notification'};
      if (defined($ecucSignalTimeStampNotify_ph))
      {
        my $ecucSignalTimeStampNotify_s = $ecucSignalTimeStampNotify_ph->{'content'};
        $ecucSignal_h{'rba_IoSigIcu_Notification'} = $ecucSignalTimeStampNotify_s;
      }

      # Validate and store Calibration Alter Text setting
      my $ecucSignalCalibTextAlter_ph = $ecucSignal_ph->{'rba_IoSigIcu_CalibAlterText'};
      if (defined($ecucSignalCalibTextAlter_ph))
      {
          $ecucSignal_h{'rba_IoSigIcu_CalibAlterText'} =  $ecucSignal_ph->{'rba_IoSigIcu_CalibAlterText'}->{'content'};
      }

       # Validate and store calibration support setting
       my $ecucSignalCalibSupport_ph = $ecucSignal_ph->{'rba_IoSigIcu_Calibratable'};
       my $ecucSignalCalibSupport_s = 0; # default value from EcucParamDef
       if (defined($ecucSignalCalibSupport_ph))
       {
           $ecucSignalCalibSupport_s = conf_process::GetBoolean($ecucSignalCalibSupport_ph->{'content'});
       }
       $ecucSignal_h{'rba_IoSigIcu_Calibratable'} = $ecucSignalCalibSupport_s;

      # Validation of this signal is finished
      # -> replace the original signal data structure with the simplified structure prepared above
      $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s} = \%ecucSignal_h;
    }
    $isFirstDataSet_s = 0;
  }

  # Set the effective name of each signal which does not have a customer-specific name
  # to the signal (short) name for easier handling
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

  # Create and return result hash
  my %result_h = (
    'DataSetsSignals' => \%ecucDataSetsSignals_h,
    'SignalNames' => \%nameSignals_h,
    'SignalId' => \%nameSignalsId_h
  );
  if ($ReturnError)
  {
    conf_process::Exit("$ReturnError");
  }
  else
  {
    # Return result
    return %result_h;
  }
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
  my $ReturnError = '';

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
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   No signal requests found in ECU configuration parameters!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
    my %ecucSignalRequests_h = GetHashFromKeyedArray($nameAction_s, $ecucSignalRequests_pa,
                                                     'rba_IoSigIcu_SignalRequest', 'rba_IoSigIcu_SignalRequest__KEY');
    foreach my $nameSignal_s (sort(keys(%ecucSignalRequests_h)))
    {
      # Verify that each requested signal is configured in the data sets
      if (!exists($nameSignals_ph->{$nameSignal_s}))
      {
        $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Signal \"$nameSignal_s\" has been requested but is not configured in the data sets!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
      }
    }
    foreach my $nameSignal_s (sort(keys(%{$nameSignals_ph})))
    {
      # Verify that each configured signal is also requested
      if (!exists($ecucSignalRequests_h{$nameSignal_s}))
      {
        $ReturnError .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#  Signal \"$nameSignal_s\" is configured in the data sets but there is no corresponding signal request!\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
      }
    }
    foreach my $nameSignal_s (sort(keys(%ecucSignalRequests_h)))
    {
      # Verify that all requested signal properties are identically configured in all data sets
      my $ecucSignalReq_ph = $ecucSignalRequests_h{$nameSignal_s};

     # Validate Default Start Edge
      my $ecucDefaultStartEdgeReq_ph = $ecucSignalReq_ph->{'rba_IoSigIcu_DefaultStartEdge'};
      if (defined($ecucDefaultStartEdgeReq_ph))
      {
        my $ecucSignalDefaultStartEdgeReq_s = $ecucDefaultStartEdgeReq_ph->{'content'};
        if (($ecucSignalDefaultStartEdgeReq_s ne 'ICU_BOTH_EDGES') &&
            ($ecucSignalDefaultStartEdgeReq_s ne 'ICU_FALLING_EDGE')&&
            ($ecucSignalDefaultStartEdgeReq_s ne 'ICU_RISING_EDGE'))
        {
          $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Invalid setting of the Default Start Edge of signal request \"$nameSignal_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
        }
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalDefaultStartEdge_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                     ->{$nameSignal_s}
                                                                     ->{'rba_IoSigIcu_DefaultStartEdge'};
          if (!defined($ecucSignalDefaultStartEdge_ph))
          {
            $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Initial state for signal \"$nameSignal_s\" has been requested but is not configured in".
            "# data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
          my $ecucSignalDefaultStartEdge_s = $ecucSignalDefaultStartEdge_ph->{'content'};
          if ($ecucSignalDefaultStartEdge_s ne $ecucSignalDefaultStartEdgeReq_s)
          {
            $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Default Start Edge of signal \"$nameSignal_s\" has been configured as".
            "# \"$ecucSignalDefaultStartEdge_s\" in data set \"$nameDataSet_s\" but has been requested".
            "# to be \"$ecucSignalDefaultStartEdgeReq_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
        }
      }
      # Validate Filter time
      my $ecucFilterTimeReq_ph = $ecucSignalReq_ph->{'rba_IoSigIcu_FilterTime'};
      if (defined($ecucFilterTimeReq_ph))
      {
        my $ecucSignalFilterTimeReq_s = $ecucFilterTimeReq_ph->{'content'};
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalFilterTime_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                               ->{$nameSignal_s}
                                                               ->{'rba_IoSigIcu_FilterTime'};
          if (!defined($ecucSignalFilterTime_ph))
          {
            $ReturnError .=
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#  Filter Time for signal \"$nameSignal_s\" has been requested but is not configured in".
                "# data set \"$nameDataSet_s\"!\n" .
                "#\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
          }
          my $ecucSignalFilterTime_s = $ecucSignalFilterTime_ph->{'content'};
          if ($ecucSignalFilterTime_s ne $ecucSignalFilterTimeReq_s)
          {
            $ReturnError .=
                "#\n" .
                "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
                "#\n" .
                "#  The Filter Time of signal \"$nameSignal_s\" has been configured as \"$ecucSignalFilterTime_s\" in".
                "# data set \"$nameDataSet_s\" but has been requested to be \"$ecucSignalFilterTimeReq_s\"!\n" .
                "#\n" .
                "#   configuration file: FileRef\n" .
                "#   module description: Module\n" .
                "#\n";
          }
        }
      }

      # Validate Max Period
      my $ecucMaxPeriodReq_ph = $ecucSignalReq_ph->{'rba_IoSigIcu_MaxPeriod'};
      if (defined($ecucMaxPeriodReq_ph))
      {
        my $ecucSignalMaxPeriodReq_s = $ecucMaxPeriodReq_ph->{'content'};
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalMaxPeriod_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                              ->{$nameSignal_s}
                                                              ->{'rba_IoSigIcu_MaxPeriod'};
          if (!defined($ecucSignalMaxPeriod_ph))
          {
            $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   An Max Period for signal \"$nameSignal_s\" has been requested but is not configured in".
            "# data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
          my $ecucSignalMaxPeriod_s = $ecucSignalMaxPeriod_ph->{'content'};
          if ($ecucSignalMaxPeriod_s ne $ecucSignalMaxPeriodReq_s)
          {
            $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Max Period of signal \"$nameSignal_s\" has been configured as \"$ecucSignalMaxPeriod_s\" in".
            "# data set \"$nameDataSet_s\" but has been requested to be \"$ecucSignalMaxPeriodReq_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate Measurement Mode
      my $ecucMeasurementModeReq_ph = $ecucSignalReq_ph->{'rba_IoSigIcu_MeasurementMode'};
      if (defined($ecucMeasurementModeReq_ph))
      {
        my $ecucSignalMeasurementModeReq_s = $ecucMeasurementModeReq_ph->{'content'};
        if (($ecucSignalMeasurementModeReq_s ne 'ICU_MODE_EDGE_COUNTER') &&
            ($ecucSignalMeasurementModeReq_s ne 'ICU_MODE_SIGNAL_EDGE_DETECT')&&
            ($ecucSignalMeasurementModeReq_s ne 'ICU_MODE_SIGNAL_MEASUREMENT')&&
            ($ecucSignalMeasurementModeReq_s ne 'ICU_MODE_TIMESTAMP'))
        {
          $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Invalid setting of the Measurement Mode of signal request \"$nameSignal_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
        }
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalMeasurementMode_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                    ->{$nameSignal_s}
                                                                    ->{'rba_IoSigIcu_MeasurementMode'};
          if (!defined($ecucSignalMeasurementMode_ph))
          {
            $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Measurement Mode for signal \"$nameSignal_s\" has been requested but is not configured in".
            "# data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
          my $ecucSignalMeasurementMode_s = $ecucSignalMeasurementMode_ph->{'content'};
          if ($ecucSignalMeasurementMode_s ne $ecucSignalMeasurementModeReq_s)
          {
            $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Measurement Mode of signal \"$nameSignal_s\" has been configured as".
            "# \"$ecucSignalMeasurementMode_s\" in data set \"$nameDataSet_s\" but has been requested".
            "# to be \"$ecucSignalMeasurementModeReq_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate Min Period
      my $ecucMinPeriodReq_ph = $ecucSignalReq_ph->{'rba_IoSigIcu_MinPeriod'};
      if (defined($ecucMinPeriodReq_ph))
      {
        my $ecucSignalMinPeriodReq_s = $ecucMinPeriodReq_ph->{'content'};
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalMinPeriod_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                              ->{$nameSignal_s}
                                                              ->{'rba_IoSigIcu_MinPeriod'};
          if (!defined($ecucSignalMinPeriod_ph))
          {
            $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   An Min Period for signal \"$nameSignal_s\" has been requested".
            "# but is not configured in data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
          my $ecucSignalMinPeriod_s = $ecucSignalMinPeriod_ph->{'content'};
          if ($ecucSignalMinPeriod_s ne $ecucSignalMinPeriodReq_s)
          {
            $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Min Period of signal \"$nameSignal_s\" has been configured as \"$ecucSignalMinPeriod_s\" in".
            "# data set \"$nameDataSet_s\" but has been requested to be \"$ecucSignalMinPeriodReq_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate Notification
      my $ecucNotificationReq_ph = $ecucSignalReq_ph->{'rba_IoSigIcu_Notification'};
      if (defined($ecucNotificationReq_ph))
      {
        my $ecucSignalNotificationReq_s = $ecucNotificationReq_ph->{'content'};
        foreach my $nameDataSet_s (sort(keys(%{$ecucDataSetsSignals_ph})))
        {
          my $ecucSignalNotification_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                                 ->{$nameSignal_s}
                                                                 ->{'rba_IoSigIcu_Notification'};
          if (!defined($ecucSignalNotification_ph))
          {
            $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   An Notification for signal \"$nameSignal_s\" has been requested but is not configured in".
            "# data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
          my $ecucSignalNotification_s = $ecucSignalNotification_ph->{'content'};
          if ($ecucSignalNotification_s ne $ecucSignalNotificationReq_s)
          {
            $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Notification of signal \"$nameSignal_s\" has been configured as \"$ecucSignalNotification_s\" in".
            "# data set \"$nameDataSet_s\" but has been requested to be \"$ecucSignalNotificationReq_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
        }
      }
    }
    if ($ReturnError)
    {
        conf_process::Exit("$ReturnError");
    }
  }
  else
  {
    # Unexpected request validation mode
    conf_process::Exit("ERROR ($nameAction_s):
                        The signal request validation mode \"$ecucValidationMode_s\" is not supported!");
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GetPostBuildVariantName: Extracts the variant name from the name of a postbuild data set.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Complete name of a post build data set [IN]
#
# Example:
# $_[1]:   "rba_IoSigIcu_ConfigSet_4Cyl"
# Returns: "_4Cyl"
#----------------------------------------------------------------------------------------------------------------------

sub GetPostBuildVariantName
{
    # Store supplied information
    my $nameAction_s             = $_[0];
    my $namePostBuildDataSet_s   = $_[1];

    my $nameVariant_s;

    if ($namePostBuildDataSet_s =~ /^rba_IoSigIcu_ConfigSet$/)
    {
        $nameVariant_s = "";
    }
    elsif ($namePostBuildDataSet_s =~ /^rba_IoSigIcu_ConfigSet(_.+)$/)
    {
        $nameVariant_s = $1;
    }
    else
    {
        conf_process::Exit("ERROR ($nameAction_s): \"$namePostBuildDataSet_s\" ".
                           "is not a valid post-build configuration name!\n".
                           "Valid names are: rba_IoSigIcu_ConfigSet or rba_IoSigIcu_ConfigSet_<PostbuildName>.");
    }
    # Return the result
    return $nameVariant_s;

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
  my $ReturnError = '';

  # Create a hash from the input array
  foreach my $ecucArrayInstance_ph (@{$ecucArray_pa})
  {
    if (!exists($ecucArrayInstance_ph->{$nameKeyItem_s}))
    {
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not exist!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
    my $ecucKeyItem_ph = $ecucArrayInstance_ph->{$nameKeyItem_s};
    if (!exists($ecucKeyItem_ph->{'content'}))
    {
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not have content data!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
    my $ecucKey_s = $ecucKeyItem_ph->{'content'};
    if (exists($result_h{$ecucKey_s}))
    {
      $ReturnError .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The item \"$ecucKey_s\" is contained more than once inside \"$nameArray_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
    }
    $result_h{$ecucKey_s} = $ecucArrayInstance_ph;
  }
  if ($ReturnError)
  {
    conf_process::Exit("$ReturnError");
  }
  else
  {
    # Return result
    return %result_h;
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GetRPortGenInfo: Get the unique R-Port Generation info for each signal and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (already prepared) Postbuild configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetRPortGenInfo
{
  my $nameAction_s   = $_[0];
  my $ecucSignals_ph = $_[1];

  # generate hash to store calibration info
  my %RPortInfo_h = ();
  my $nameSignal_s = '';

  foreach my $nameDataSet_s (sort(keys( %{$ecucSignals_ph->{'DataSetsSignals'} }) ) )
  {
    foreach my $signalName_s (sort(keys (%{$ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s} })))
    {
      if( $ecucSignals_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$signalName_s}->{'rba_IoSigIcu_CallbackNotificationRPortGen'} == 1 )
      {
          if ( !defined( $RPortInfo_h{$signalName_s} ) )
          {
              $RPortInfo_h{$signalName_s} = '';
          }
      }
    }
  }
  return %RPortInfo_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateInclude: Returns a string for header inclusion.
#
# Parameters:
# $_[0]: Name of the header [IN]
# $_[1]: Name of the component [IN]
#
# Returns: Include string
#----------------------------------------------------------------------------------------------------------------------
sub GenerateInclude
{
  my $Header_s   = $_[0];
  my $CompName_s = $_[1];
  my $Include_s  = '';
  $Include_s .= "#include \"$Header_s\"\n";
  $Include_s .= "#if (!defined(" . uc($CompName_s) .
                "_AR_RELEASE_MAJOR_VERSION) || (" . uc($CompName_s) .
                "_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MAJOR_VERSION))\n";
  $Include_s .= "#error \"AUTOSAR major version undefined or mismatched\"\n";
  $Include_s .= "#endif\n";
  $Include_s .= "#if (!defined(" . uc($CompName_s) .
                "_AR_RELEASE_MINOR_VERSION) || (" . uc($CompName_s) .
                "_AR_RELEASE_MINOR_VERSION != RBA_IOSIGICU_AR_RELEASE_MINOR_VERSION))\n";
  $Include_s .= "#error \"AUTOSAR minor version undefined or mismatched\"\n";
  $Include_s .= "#endif\n";

  return $Include_s;
}

#######################################################################################################################
##################################################  Helper methods ####################################################
#######################################################################################################################

#----------------------------------------------------------------------------------------------------------------------
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    #use File::Basename;
    # return name of component file
    #return basename(__FILE__)
    return __FILE__;
}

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
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
  1;
}
