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

package rba_IoSigAdc_EcucProc;
use strict;
use warnings;
use conf_process;

#**********************************************************************************************************************
# Constants  (Software versions)
#**********************************************************************************************************************
use constant RBA_IOSIGADC_SW_MAJOR_VERSION => 6;
use constant RBA_IOSIGADC_SW_MINOR_VERSION => 17;
use constant RBA_IOSIGADC_SW_PATCH_VERSION => 0;

#*********************************************************************************************************************
# Actions
#*********************************************************************************************************************

#---------------------------------------------------------------------------------------------------------------------
# Forward: Forwards configuration data to device drivers
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#
# Return value:
# none
#---------------------------------------------------------------------------------------------------------------------
sub Forward
{

  # Store supplied information
  my $dirSources_s = $_[1][0];
  my $dirHeaders_s = $_[1][1];
  my $dirScripts_s = $_[2];

  # Create initial log entry
  my $nameAction_s = 'rba_IoSigAdc_Forward';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigAdc');

  if ( defined($ecuc_ph) )
  {
    my %ecucGeneral_h    = GetGeneral( $nameAction_s, $ecuc_ph );
    my %ecucDevices_h    = GetDevices( $nameAction_s, $ecuc_ph );

    ############################################################################################################
    # Following sub-routines are retained for backward compatibility with Older Mcal versions
    my %ecucSignalsRequests_h    = GetSignalRequest( $nameAction_s, $ecuc_ph, \%ecucGeneral_h );
    my %ecucMultiplexerRequest_h = GetMultiplexerRequest( $nameAction_s, $ecuc_ph, \%ecucGeneral_h );
    ############################################################################################################

    my %ecucConfig_h     = GetConfig( $nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucDevices_h );
    my %aliasSignals_h   = CheckingAliasSignal( $nameAction_s, \%ecucConfig_h );

    # Validate Signals Connected to External Multiplexers
    ValidateEMuxConnectedSignals( $nameAction_s, \%ecucGeneral_h, \%ecucConfig_h);

    # Push data
    ForwardToDevices( $nameAction_s, \%ecucGeneral_h, \%ecucDevices_h, \%ecucConfig_h, \%ecucMultiplexerRequest_h,
         \%ecucSignalsRequests_h, \%aliasSignals_h );
    ForwardToIoMcuPwm( $nameAction_s, \%ecucConfig_h, \%ecucGeneral_h );
  }
  else
  {
    conf_process::Log("Found empty module configuration -> suppressing forwarding");
  }

}

#----------------------------------------------------------------------------------------------------------------------
# Generate: Generates all output files of this module
#
# Parameters:
# $_[1]: Destination paths for generated files [IN]
# $_[2]: Path to this ECUC processor [IN]
#
# Return value:
# none
#----------------------------------------------------------------------------------------------------------------------
sub Generate
{

  # Store supplied information
  my $dirSources_s   = $_[1][0];
  my $dirHeaders_s   = $_[1][1];
  my $dirReports_s   = $_[1][6];
  my $dirArxmlDesc_s = $_[1][16];
  my $dirScripts_s   = $_[2];

  # Create initial log entry
  my $nameAction_s = 'rba_IoSigAdc_Generator';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module
  my $ecuc_ph = conf_process::Pop('rba_IoSigAdc');

  if ( defined($ecuc_ph) )
  {
    my %ecucGeneral_h  = GetGeneral( $nameAction_s, $ecuc_ph );
    my %ecucDevices_h  = GetDevices( $nameAction_s, $ecuc_ph );
    my %ecucConfig_h   = GetConfig( $nameAction_s, $ecuc_ph, \%ecucGeneral_h, \%ecucDevices_h );
    my %aliasSignals_h = CheckingAliasSignal( $nameAction_s, \%ecucConfig_h );

	my %calibrationData_h = GetCalibrationInfo($nameAction_s, \%ecucConfig_h);
	my %rPortGenData_h    = GetRPortGenInfo($nameAction_s, \%ecucConfig_h);

    # Get assignment list containing the assignment of unique and duplicated PB data sets
    # Note: This call must be executed AFTER the call of GetConfig, because GetConfig add Device information
    #       to ECUC values hash, which is necessary for the reduction of duplicated PB data sets.
    my $ecucAssList_ph = GetAssignmentList( $nameAction_s, $ecuc_ph );

    # Include ARXML helper routines for this action
    require( $dirScripts_s . 'rba_IoSigAdc_Arxml_Ext.pm' );

    # Invoke the actual generator methods
    GenerateCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucDevices_h, \%ecucConfig_h,
       \%calibrationData_h );
    GenerateCfgC( $nameAction_s, $dirScripts_s, $dirSources_s, \%ecucDevices_h, \%ecucConfig_h );
    GeneratePBcfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucConfig_h );
    GeneratePBcfgC( $nameAction_s, $dirScripts_s, $dirSources_s, \%ecucGeneral_h, \%ecucConfig_h, \%ecucDevices_h,
       \%aliasSignals_h, $ecucAssList_ph );
    GenerateReport( $nameAction_s, $dirReports_s, \%ecucConfig_h );
    GenerateCfgCalC( $nameAction_s, $dirScripts_s, $dirSources_s, \%calibrationData_h );
    GenerateARXML( $nameAction_s, $dirScripts_s, $dirArxmlDesc_s, \%ecucGeneral_h, \%ecucConfig_h, \%calibrationData_h,
       \%rPortGenData_h );
  }
  else
  {
    # No EcucValues present for this module -> deactivate module
    conf_process::Log("Found empty module configuration -> deactivating module");
    GenerateEmptyFiles( $nameAction_s, $dirHeaders_s, $dirSources_s, $dirArxmlDesc_s, $dirReports_s, $dirScripts_s );
  }

  # Create final log entry
  conf_process::Log("");
}

#---------------------------------------------------------------------------------------------------
# CreateDefine: Subroutine to generate a #define
#
# Parameters:
# $_[0]: Name of the define to be generated
# $_[1]: Value which should be assigned to the define
#
# Return value:
# Definite text as a scalar
#---------------------------------------------------------------------------------------------------
sub CreateDefine
{

  # Store the supplied information
  my $name_s  = $_[0];
  my $value_s = $_[1];

  return sprintf( "#define %-55s %s\n", $name_s, $value_s );
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine to create a line with an aligned comment at the end
#
# Parameters:
# $_[0]: Number of indentation (4 Spaces per indentation)
# $_[1]: String to be added
# $_[2]: Comment at the end
#
# Return value:
# Definite text as a scalar
#----------------------------------------------------------------------------------------------------------------------
sub CreateLine
{

  # Store the supplied information
  my $indent      = shift();
  my $string_s    = shift();
  my $comment_s   = shift();

  my $entry_s = "";
  for ( my $cnt=0; $cnt < $indent; $cnt++ )
  {
    $entry_s .= "    ";
  }

  return sprintf( "%-50s// %s \n", $entry_s.$string_s, $comment_s);
}

#---------------------------------------------------------------------------------------------------
#
# GenerateEmptyFiles: Generates empty template files
#
# parameters:
# $_[0]: Name of the invoking action
# $_[1]: Destination directory for the generated header files
# $_[2]: Destination directory for the generated source files
# $_[3]: Destination directory for the generated arxml files
# $_[4]: Destination directory for the generated report files
# $_[5]: Source directory of template files [IN]
#
# Return value:
# None
#---------------------------------------------------------------------------------------------------
sub GenerateEmptyFiles
{

  # Store the supplied information
  my $nameAction_s            = $_[0];
  my $dirDestinationHeader_s  = $_[1];
  my $dirDestinationSources_s = $_[2];
  my $dirDestinationArxml_s   = $_[3];
  my $dirDestinationReports_s = $_[4];
  my $dirSource_s             = $_[5];

  # Create empty file rba_IoSigAdc_PBcfg.c
  my $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  my $nameGenFile_s     = 'rba_IoSigAdc_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationSources_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoSigAdc_PBcfg.h
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoSigAdc_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationHeader_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoSigAdc_Cfg.c
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoSigAdc_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationSources_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoSigAdc_Report.txt
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoSigAdc_Report.txt';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationReports_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoSigAdc_Cfg.h
  $contentsGenFile_s = "#ifndef RBA_IOSIGADC_CFG_H\n#define RBA_IOSIGADC_CFG_H\n\n\n";
  $contentsGenFile_s .= CreateDefine( 'RBA_IOSIGADC_CFG_MODULE_ACTIVE', 'STD_OFF' );
  $contentsGenFile_s .= "\n\n #endif";
  $nameGenFile_s = 'rba_IoSigAdc_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationHeader_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoSigAdc_Cfg_Cal.c
  # Rename here only the template file
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoSigAdc_Cfg_Cal.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationSources_s . $nameGenFile_s, $contentsGenFile_s );

  # Minimum content for empty SWCD or BSWMD arxml files
  # This content is needed as minimum to prevent errors with the RTE generator
  my $arxmlMinContent_s =
    "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n"
    . "<AUTOSAR xmlns='http://autosar.org/schema/r4.0' "
    . "xmlns:xsi='http://www.w3.org/2001/XMLSchema-instance' "
    . "xsi:schemaLocation='http://autosar.org/schema/r4.0 autosar_4-0-2.xsd'>\n"
    . "</AUTOSAR>\n";

  # Create file rba_IoSigAdc_Static_BSWMD.arxml
  $contentsGenFile_s = $arxmlMinContent_s;
  $nameGenFile_s     = 'rba_IoSigAdc_Static_BSWMD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationArxml_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoSigAdc_Cfg_SWCD.arxml
  $contentsGenFile_s = $arxmlMinContent_s;
  $nameGenFile_s     = 'rba_IoSigAdc_Cfg_SWCD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestinationArxml_s . $nameGenFile_s, $contentsGenFile_s );

} ## end sub GenerateEmptyFiles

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
# $_[5]: Reference to (already prepared) Postbuild configuration information [IN]
# $_[6]: Reference to (already prepared) calibration support information [IN]
#
# Return value:
# None
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgH
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucGeneral_ph   = $_[3];
  my $ecucDevices_ph   = $_[4];
  my $ecucConfig_ph    = $_[5];
  my $calibInfo_ph     = $_[6];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigAdc_Cfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  my $numDevices_s = keys( %{$ecucDevices_ph} );

  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoSigAdc', $dirSource_s . $nameTemplateFile_s );

  # Fill out the RBA_IOSIGADC_SW_VERSIONS section
  my $swVersions_s = CreateDefine('RBA_IOSIGADC_SW_MAJOR_VERSION', RBA_IOSIGADC_SW_MAJOR_VERSION);
  $swVersions_s .= CreateDefine('RBA_IOSIGADC_SW_MINOR_VERSION', RBA_IOSIGADC_SW_MINOR_VERSION);
  $swVersions_s .= CreateDefine('RBA_IOSIGADC_SW_PATCH_VERSION', RBA_IOSIGADC_SW_PATCH_VERSION);
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_SW_VERSIONS\/>\n/$swVersions_s/;

  if ( !$numDevices_s )
  {
    # No configuration. Set RBA_IOSIGADC_CFG_MODULE_ACTIVE = STD_OFF
    my $content_s = CreateDefine('RBA_IOSIGADC_CFG_MODULE_ACTIVE', 'STD_OFF');
    $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_MODULE_ACTIVE\/>/$content_s/;
  }
  else
  {
    #Configuration available. Set Set RBA_IOSIGADC_CFG_MODULE_ACTIVE = STD_ON
    my $content_s = CreateDefine('RBA_IOSIGADC_CFG_MODULE_ACTIVE', 'STD_ON');
    $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_MODULE_ACTIVE\/>/$content_s/;
  }

  # Fill out the RBA_IOSIGADC_CFG_DEV_ERROR_DETECT setting
  my $rba_IoSigAdcDevErrorDetect_s = '';

  if ( defined $ecucGeneral_ph->{'rba_IoSigAdc_DevErrorDetect'} )
  {
    my $ecucDevErrorDetect_s = ( $ecucGeneral_ph->{'rba_IoSigAdc_DevErrorDetect'} != 0 ) ? 'STD_ON' : 'STD_OFF';
    $rba_IoSigAdcDevErrorDetect_s = CreateDefine('RBA_IOSIGADC_CFG_DEV_ERROR_DETECT', $ecucDevErrorDetect_s);
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_DEV_ERROR_DETECT\/>/$rba_IoSigAdcDevErrorDetect_s/;

  # Fill out the RBA_IOSIGADC_CFG_VERSION_INFO_API setting
  my $rba_IoSigAdcVersionInfoApi_s = '';
  if ( defined $ecucGeneral_ph->{'rba_IoSigAdc_VersionInfoApi'} )
  {
    my $ecucVersionInfoApi_s = ( $ecucGeneral_ph->{'rba_IoSigAdc_VersionInfoApi'} != 0 ) ? 'STD_ON' : 'STD_OFF';
    $rba_IoSigAdcVersionInfoApi_s = CreateDefine('RBA_IOSIGADC_CFG_VERSION_INFO_API', $ecucVersionInfoApi_s);
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_VERSION_INFO_API\/>/$rba_IoSigAdcVersionInfoApi_s/;

  # Fill out the RBA_IOSIGADC_CFG_REQUEST_COMPATIBITY setting
  my $rba_IoSigAdcReqCompatibility_s = '';
  my $ecucReqCompatibility_s = ( $ecucGeneral_ph->{'rba_IoSigAdc_RequestCompatibility'} eq 'Old') ?
      'RBA_IOSIGADC_OLD' : 'RBA_IOSIGADC_NEW';
  $rba_IoSigAdcReqCompatibility_s = CreateDefine('RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY', $ecucReqCompatibility_s);
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_REQUEST_COMPATIBILITY\/>/$rba_IoSigAdcReqCompatibility_s/;

  # Fill out the RBA_IOSIGADC_CFG_CALIBRATION_SUPPORT setting
  my $ecucCalibrationSupport_s = "STD_OFF";
  my $calSupport_s= keys(%{$calibInfo_ph});
  if( $calSupport_s > 0 )
  {
      $ecucCalibrationSupport_s = "STD_ON";
  }
  $ecucCalibrationSupport_s = CreateDefine('RBA_IOSIGADC_CFG_CALIBRATION_SUPPORT', $ecucCalibrationSupport_s);
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_CALIBRATION_SUPPORT\/>\n/$ecucCalibrationSupport_s/;

  # Fill out the RBA_IOSIGADC_CFG_DEVICE_TYPES section
  my $codeDeviceTypeDefines_s = '';
  my $numDeviceTypeDefines_s  = 0;
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    #  MUX is not an external device type, it is a part of ADC device.
    if ( uc($nameDevice_s) ne 'MUX' )
    {
      my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigAdc_DeviceCompName'};
      $codeDeviceTypeDefines_s .= CreateDefine("RBA_IOSIGADC_CFG_DEVICE_TYPE_". uc($nameDevice_s),
        "$numDeviceTypeDefines_s // Device driver name: $ecucDeviceCompName_s");
      $numDeviceTypeDefines_s += 1;
    }
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_DEVICE_TYPES\/>/$codeDeviceTypeDefines_s/;

  # Fill out the RBA_IOSIGADC_CFG_NUM_SIGNALS setting
  my $numSignals_s         = keys( %{ $ecucConfig_ph->{'SignalNames'} } );
  my $rba_IoSigAdc_NoSig_s = CreateDefine('RBA_IOSIGADC_CFG_NR_SIGNALS', $numSignals_s);
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_NUM_SIGNALS\/>/$rba_IoSigAdc_NoSig_s/;

  # Fill out RBA_IOSIGADC_CFG_SIGNAL_IDS section
  my $codeSignalNameDefines_s = '';
  my $numSignalNameDefines_s  = 0;
  foreach my $nameSignal_s ( sort( keys( %{ $ecucConfig_ph->{'SignalNames'} } ) ) )
  {
    my $nameSignalCustSpec_s = $ecucConfig_ph->{'SignalNames'}->{$nameSignal_s};
    $codeSignalNameDefines_s .= sprintf( "#define %sConf_%s_Signal_%-30s %s",
      "rba_IoSigAdc", "rba_IoSigAdc", $nameSignal_s, $numSignalNameDefines_s );
    $codeSignalNameDefines_s .=
      ( $nameSignalCustSpec_s eq $nameSignal_s ) ? "\n" : " // Customer-specific name: $nameSignalCustSpec_s\n";

    # Store assigned signal identifier in signal hash for usage for SWCD file generation
    $ecucConfig_ph->{'SignalIdentifiers'}->{$nameSignal_s} = $numSignalNameDefines_s;
    $numSignalNameDefines_s++;
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_SIGNAL_IDS\/>/$codeSignalNameDefines_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigAdc_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToDevices: Pushes configuration data to the registered device modules
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (already prepared) general information [IN]
# $_[2]: Reference to the (already prepared) registered devices information [IN]
# $_[3]: Reference to the (already prepared) Postbuild configuration [IN]
# $_[4]: Reference to the (already prepared) multiplexer request information [IN]
# $_[5]: Reference to the (already prepared) Signal request information [IN]
# $_[6]: Reference to the (already prepared) alias request information [IN]
#
# Return value:
# None
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToDevices
{

  # Store the supplied information
  my $nameAction_s              = $_[0];
  my $ecucGeneral_ph            = $_[1];
  my $ecucDevices_ph            = $_[2];
  my $ecucConfig_ph             = $_[3];
  my $ecucMultiplexerRequest_ph = $_[4];
  my $ecucSignalsRequest_ph     = $_[5];
  my $aliasSignals_ph           = $_[6];

  my %uniqueSignalname_h;
  my $localEcu_ph;
  my $general_ph;
  my $rba_IoSigAdc_RequestCompatibility_s = $ecucGeneral_ph->{'rba_IoSigAdc_RequestCompatibility'};

  # Check if configuration is available
  if ( defined $ecucDevices_ph && defined $ecucConfig_ph )
  {
    # Extract the hash containing the postbuild datasets of all Signal Configuration
    my $dataSets_h = $ecucConfig_ph->{'DataSetsSignals'};

    # To push the Signal Configuration
    # Loop over all postbuild datasets
    foreach my $nameDataSet_s ( sort( keys( %{$dataSets_h} ) ) )
    {
      # Get the post build dataset's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );

      # Extract the hash containing the signals for this postbuild dataset
      my $signals_h = $dataSets_h->{$nameDataSet_s};
      my $deviceCompName_s;

      # Loop over all signals
      foreach my $signalName_s ( sort( keys( %{$signals_h} ) ) )
      {
        my $signalName_s = ReplaceAliasSignal( $aliasSignals_ph, $signalName_s, $nameDataSet_s );

        # Extract the hash containing one signal
        my $signal_h = $signals_h->{$signalName_s};

        # Loop over all connectors for this signal
        foreach my $signalConnectedTo_h ( @{ $signal_h->{'rba_IoSigAdc_1ConnectedTo'} } )
        {
          my $deviceType_s     = $signalConnectedTo_h->{'DeviceType'};
          my $devicePortIdx_s  = $signalConnectedTo_h->{'DevicePortIdx'};
          my $devicePin_s      = $signalConnectedTo_h->{'DevicePin'};
          my $deviceCompName_s = GetDeviceComponentName( $nameAction_s, $ecucDevices_ph, $deviceType_s );

          if ( $deviceType_s eq 'MUX' )
          {
            # Get the connected-to information of the Mux unit
            my $muxConnectedTo_s = GetMuxConnectionInfo( $nameAction_s , $nameDataSet_s, $signalName_s,
              $ecucConfig_ph->{'DataSetsMuxConf'}{$nameDataSet_s}{'MultiplexerAdc'},
              $deviceType_s . "_" . $devicePortIdx_s );
            $muxConnectedTo_s =~ m/([A-Z][A-Za-z0-9]*)_([A-Za-z0-9]+)_([A-Za-z0-9]+)/;

            $deviceCompName_s = GetDeviceComponentName( $nameAction_s, $ecucDevices_ph, $1 );
          }

          # Create hash for mandatory elements of the configuration data
          my %pushData_h = (
            $deviceCompName_s . '__KEY' => { 'content' => $deviceCompName_s },
            $deviceCompName_s . '_ConfigSet' => {
              $deviceCompName_s . '_ConfigSet__KEY' =>
                { 'content' => $deviceCompName_s . '_ConfigSet' . $postBuildCfgID_s },
              $deviceCompName_s . '_SignalAdc' => {
              	$deviceCompName_s . '_SignalAdc__KEY' => { 'content' => $signalName_s },
                $deviceCompName_s . '_Connector'      =>
                  { 'content' => $deviceType_s . "_" . $devicePortIdx_s . "_" . $devicePin_s },
                                                  },
                                                },
                           );

          # Customer Specific Name (Optional Parameter)
          if ( exists ($signal_h->{'rba_IoSigAdc_0CustSpecName'}) )
          {
            $pushData_h{ $deviceCompName_s . '_ConfigSet' }{ $deviceCompName_s . '_SignalAdc' }
              { $deviceCompName_s . '_CustSpecName' } = { 'content' => $signal_h->{'rba_IoSigAdc_0CustSpecName'} };
          }

         # If Request Compatibility is set as "New", it means that rba_IoMcuAdc supports postbuild feature
         # Data is forwarded to newer versions of rba_IoMcuAdc
         if ($rba_IoSigAdc_RequestCompatibility_s eq 'New')
         {
 	        # Trigger Source (Optional Parameter)
            if ( exists ($signal_h->{'rba_IoSigAdc_1TriggerSource'}) )
            {
              $pushData_h{ $deviceCompName_s . '_ConfigSet' }{ $deviceCompName_s . '_SignalAdc' }
                { $deviceCompName_s . '_1TriggerSource' } = { 'content' => $signal_h->{'rba_IoSigAdc_1TriggerSource'} };
            }

            # Callback Function Name (Optional Parameter)
            # If R-Port generation is set to true or Callback is configured, forward a Helper Callback function,
            # rba_IoSigAdc_<SignalName>_<DatasetID>_ConvFnshd
            if ( ( $signal_h->{'rba_IoSigAdc_NotificationRPortGeneration'} == 1 ) ||
               ( exists ($signal_h->{'rba_IoSigAdc_2CallbackFunctionName'}) ) )
            {
              $pushData_h{ $deviceCompName_s . '_ConfigSet' }{ $deviceCompName_s . '_SignalAdc' }
                { $deviceCompName_s . '_2CallbackFunctionName' } =
                { 'content' => 'rba_IoSigAdc_' . $signalName_s . $postBuildCfgID_s . '_ConvFnshd'};
            }

            # Resolution (Optional Parameter)
            if ( exists ($signal_h->{'rba_IoSigAdc_4Resolution'}) )
            {
              my $resolutionDummy_s= $signal_h->{'rba_IoSigAdc_4Resolution'};
              $resolutionDummy_s =~ s/(\d+)/res$1/;
              $pushData_h{ $deviceCompName_s . '_ConfigSet' }{ $deviceCompName_s . '_SignalAdc' }
                { $deviceCompName_s . '_4Resolution' } = { 'content' => $resolutionDummy_s };
            }

            # Test Mode API (Optional Parameter)
            if ( exists ($signal_h->{'rba_IoSigAdc_5TestModeApi'}) )
            {
              $pushData_h{ $deviceCompName_s . '_ConfigSet' }{ $deviceCompName_s . '_SignalAdc' }
                { $deviceCompName_s . '_5TestModeApi' } = { 'content' => $signal_h->{'rba_IoSigAdc_5TestModeApi'} };
            }

            # Reference Voltage (Optional Parameter)
            if ( exists ($signal_h->{'rba_IoSigAdc_7ReferenceVoltage'}) )
            {
              $pushData_h{ $deviceCompName_s . '_ConfigSet' }{ $deviceCompName_s . '_SignalAdc' }
                { $deviceCompName_s . '_7ReferenceVoltage' } =
                { 'content' => $signal_h->{'rba_IoSigAdc_7ReferenceVoltage'} };
            }

            # Access Mode (Optional Parameter)
            if ( exists ($signal_h->{'rba_IoSigAdc_8AccessMode'}) )
            {
              $pushData_h{ $deviceCompName_s . '_ConfigSet' }{ $deviceCompName_s . '_SignalAdc' }
                { $deviceCompName_s . '_8AccessMode' } = { 'content' => $signal_h->{'rba_IoSigAdc_8AccessMode'} };
            }

            # DMA Short Name (Optional Parameter)
            if ( exists ($signal_h->{'rba_IoSigAdc_9DmaShortName'}) )
            {
              $pushData_h{ $deviceCompName_s . '_ConfigSet' }{ $deviceCompName_s . '_SignalAdc' }
                { $deviceCompName_s . '_9DmaShortName' } = { 'content' => $signal_h->{'rba_IoSigAdc_9DmaShortName'} };
            }

            # Unique Signal Index (Optional Parameter)
            if ( exists ($signal_h->{'rba_IoSigAdc_8UniqueSignalIndex'}) )
            {
              $pushData_h{ $deviceCompName_s . '_ConfigSet' }{ $deviceCompName_s . '_SignalAdc' }
                { $deviceCompName_s . '_8UniqueSignalIndex' } =
                { 'content' => $signal_h->{'rba_IoSigAdc_8UniqueSignalIndex'} };
            }

            # Software Shortname (Optional Parameter)
            if ( exists ($signal_h->{'rba_IoSigAdc_SoftwareShortName'}) )
            {
              $pushData_h{ $deviceCompName_s . '_ConfigSet' }{ $deviceCompName_s . '_SignalAdc' }
                { $deviceCompName_s . '_SoftwareShortName' } =
                { 'content' => $signal_h->{'rba_IoSigAdc_SoftwareShortName'} };
            }
          }

          my $devicePath_s = "/RB/RBA/" . $deviceCompName_s . "/EcucModuleDefs";

          # Push the configuration data to the module of the registered device
          conf_process::Push( "rba_IoSigAdc", [$deviceCompName_s], \%pushData_h, $devicePath_s );

          # For backward compatibility with Older Mcal versions.
          # Collect the unique signals for forwarding the Signal request info to rba_IoMcuAdc.
          if ( $deviceType_s eq 'ADC' || $deviceType_s eq 'ADC10' || $deviceType_s eq 'MUX' )
          {
            $uniqueSignalname_h{$signalName_s} = $signalName_s;
          }
        }
      }
    }

    if ($rba_IoSigAdc_RequestCompatibility_s eq 'New')
    {
      # Extract the hash containing the postbuild datasets of all Multiplexer Configuration
      my $muxConfigDataSets_h = $ecucConfig_ph->{'DataSetsMuxConf'};

      # To push the Multiplexer Configuration
      # Loop over all postbuild datasets
      foreach my $nameDataSet_s ( sort( keys( %{$muxConfigDataSets_h} ) ) )
      {
        # Get the post build dataset's ID
        my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );

        # Extract the hash containing the Multiplexer Configuration for this postbuild dataset
        my $muxConfigTotal_h = $muxConfigDataSets_h->{$nameDataSet_s}{'MultiplexerAdc'};

        # Get the Number of Configured Multiplexers
        my $numMultiplexer_s = $muxConfigDataSets_h->{$nameDataSet_s}{'numberofMultiplexer'}
          if ( defined( $muxConfigDataSets_h->{$nameDataSet_s}{'numberofMultiplexer'} ) );

        if ( defined($numMultiplexer_s) && $numMultiplexer_s > 0 )
        {
          # Loop over all Multiplexer Configurations
          foreach my $muxName_s ( sort( keys( %{$muxConfigTotal_h} ) ) )
          {
            my %pushMuxData_ph;
            my $hwindex_s = $ecucConfig_ph->
              {'DataSetsMuxConf'}{$nameDataSet_s}{'MultiplexerAdc'}{$muxName_s}{'rba_IoSigAdc_MuxHardwareIndex'};
            my $muxConn_s = $ecucConfig_ph->
              {'DataSetsMuxConf'}{$nameDataSet_s}{'MultiplexerAdc'}{$muxName_s}{'rba_IoSigAdc_MuxOutputConnectedTo'};
            $muxConn_s =~ m/([A-Z][A-Za-z0-9]*)_([A-Za-z0-9]+)_([A-Za-z0-9]+)/;
            my $deviceType_s     = $1;
            my $devicePortIdx_s  = $2;
            my $devicePin_s      = $3;
            my $deviceCompName_s = GetDeviceComponentName( $nameAction_s, $ecucDevices_ph, $deviceType_s );
            my $devicePath_s     = "/RB/RBA/" . $deviceCompName_s . "/EcucModuleDefs";

            my $muxChannels_s = $ecucConfig_ph->
              {'DataSetsMuxConf'}{$nameDataSet_s}{'MultiplexerAdc'}{$muxName_s}{'NumberofChannels'};
            if ($muxChannels_s == 4)
            {
              $muxChannels_s = 'mul4to1';
            }
            elsif( $muxChannels_s == 8 )
            {
              $muxChannels_s = 'mul8to1';
            }
            else
            {
              # This will never happen
              # Build breaks in sub-routine GetConfig() if number of Mux channels is not equal to 4 or 8.
            }

            # rba_IoMcuAdc has different shortnames for Mux configuration
            if ( $deviceType_s =~ m/^(ADC|ADC10)$/ )
            {
              %pushMuxData_ph = (
              'rba_IoMcuAdc__KEY' => { 'content' => 'rba_IoMcuAdc' },
              'rba_IoMcuAdc_ConfigSet' => {
                'rba_IoMcuAdc_ConfigSet__KEY' => { 'content' => 'rba_IoMcuAdc_ConfigSet' . $postBuildCfgID_s },
                'rba_IoMcuMultiplexerAdc_MultiplexerDevice' => {
                'rba_IoMcuMultiplexerAdc_MultiplexerDevice__KEY' => { 'content' => $muxName_s },
                'rba_IoMcuMultiplexerAdc_1HardwareIndex'     => { 'content' => $hwindex_s },
                'rba_IoMcuMultiplexerAdc_2OutputConnectedTo' => { 'content' => $muxConn_s },
                'rba_IoMcuMultiplexerAdc_NumberofChannels'   => { 'content' => $muxChannels_s },
                                                               }
                                          }
                                   );
            }
            else
            {
              %pushMuxData_ph = (
              $deviceCompName_s.'__KEY' => { 'content' => $deviceCompName_s },
              $deviceCompName_s.'_ConfigSet' => {
              $deviceCompName_s.'_ConfigSet__KEY' => { 'content' => $deviceCompName_s.'_ConfigSet' . $postBuildCfgID_s },
               $deviceCompName_s. '_MultiplexerDevice' => {
                $deviceCompName_s.'_MultiplexerDevice__KEY' => { 'content' => $muxName_s },
                $deviceCompName_s.'_1HardwareIndex'     => { 'content' => $hwindex_s },
                $deviceCompName_s.'_2OutputConnectedTo' => { 'content' => $muxConn_s },
                $deviceCompName_s.'_NumberofChannels'   => { 'content' => $muxChannels_s },
                                                          }
                                                }
                                );
            }

            # Push the configuration data to the module of the registered device
            conf_process::Push( "rba_IoSigAdc", [$deviceCompName_s], \%pushMuxData_ph, $devicePath_s );
          }
        }
      }
    }
  }

  # If Request Compatibility is set as "Old", it means that rba_IoMcuAdc will not support postbuild feature
  # Data is forwarded to older versions of rba_IoMcuAdc
  my @muxtiplexer_loc_a;
  my @mcuSignals_a;
  if ($rba_IoSigAdc_RequestCompatibility_s eq 'Old')
  {
    # To push the signal request information from IoSigAdc to IoMcuAdc layer
    {
      # Loop over unique signals present over the datasets
      foreach my $signalname_s ( sort (keys(%uniqueSignalname_h) ) )
      {
        my $callbackFunction_s = 'undef';

        # To push the call back function
        if ( exists( $ecucSignalsRequest_ph->{$signalname_s}{'rba_IoSigAdc_2CallbackFunctionName'} ) )
        {
          $callbackFunction_s = $ecucSignalsRequest_ph->{$signalname_s}{'rba_IoSigAdc_2CallbackFunctionName'};
        }
        my %pushSignalData_ph = (
          'rba_IoMcuAdc_SignalRequest__KEY' => { 'content' => $signalname_s },
          'rba_IoMcuAdc_1TriggerSource'     =>
            { 'content' => $ecucSignalsRequest_ph->{$signalname_s}{'rba_IoSigAdc_1TriggerSource'} },
          'rba_IoMcuAdc_2CallbackFunctionName' => { 'content' => $callbackFunction_s },
          'rba_IoMcuAdc_8AccessMode' =>
            { 'content' => $ecucSignalsRequest_ph->{$signalname_s}{'rba_IoSigAdc_8AccessMode'} },
          'rba_IoMcuAdc_5TestModeApi' =>
            { 'content' => $ecucSignalsRequest_ph->{$signalname_s}{'rba_IoSigAdc_5TestModeApi'} },
          'rba_IoMcuAdc_7ReferenceVoltage' =>
            { 'content' => $ecucSignalsRequest_ph->{$signalname_s}{'rba_IoSigAdc_7ReferenceVoltage'} },
          'rba_IoMcuAdc_8UniqueSignalIndex' =>
            { 'content' => $ecucSignalsRequest_ph->{$signalname_s}{'rba_IoSigAdc_8UniqueSignalIndex'} },
        );
        if ( defined( $ecucSignalsRequest_ph->{$signalname_s}{'rba_IoSigAdc_9DmaShortName'} ) )
        {
          $pushSignalData_ph{'rba_IoMcuAdc_9DmaShortName'} =
            { 'content' => $ecucSignalsRequest_ph->{$signalname_s}{'rba_IoSigAdc_9DmaShortName'} };
        }
        my $resolutionDummy_s=$ecucSignalsRequest_ph->{$signalname_s}{'rba_IoSigAdc_4Resolution'};
        $resolutionDummy_s =~ s/(\d+)/res$1/;
        $pushSignalData_ph{'rba_IoMcuAdc_4Resolution'} =$resolutionDummy_s;

        push ( @mcuSignals_a, \%pushSignalData_ph );
      }
    }

    # To push the multiplexer request information from rba_IoSigAdc to rba_IoMcuAdc layer
    {
      my $numMultiplexer_s = $ecucMultiplexerRequest_ph->{'numberofMultiplexer'}
        if ( defined( $ecucMultiplexerRequest_ph->{'numberofMultiplexer'} ) );
      if ( defined($numMultiplexer_s) && $numMultiplexer_s > 0 )
      {
        my $multiplexer_pa = $ecucMultiplexerRequest_ph->{'MultiplexerAdc'};
        my $muxId_s        = 0;

        foreach my $multiplexer_ps (@$multiplexer_pa)
        {
          my $hwindex_s     = $multiplexer_ps->{'rba_IoSigAdc_MuxHardwareIndex'}{'content'};
          my $muxConn_s     = $multiplexer_ps->{'rba_IoSigAdc_MuxOutputConnectedTo'}{'content'};
          my $muxChannels_s = $multiplexer_ps->{'NumberofChannels'}{'content'};
          if ($muxChannels_s == 4)
          {
            $muxChannels_s = 'mul4to1';
          }
          elsif( $muxChannels_s == 8 )
          {
            $muxChannels_s = 'mul8to1';
          }
          else
          {
            # This will never happen
            # Build breaks in sub-routine GetMultiplexerRequest() if number of Mux channels is not equal to 4 or 8.
          }

          my $pushData_ph = {
            'rba_IoMcuMultiplexerAdc_MultiplexerRequest__KEY' =>
              { 'content' => 'rba_IoMcuMultiplexerAdc_MultiplexerRequest_' . $muxId_s },
            'rba_IoMcuMultiplexerAdc_1HardwareIndex'     => { 'content' => $hwindex_s },
            'rba_IoMcuMultiplexerAdc_2OutputConnectedTo' => { 'content' => $muxConn_s },
            'rba_IoMcuMultiplexerAdc_NumberofChannels'   => { 'content' => $muxChannels_s },
              };
          $muxId_s++;
          push ( @muxtiplexer_loc_a, $pushData_ph );
        }
      }
    }

    $localEcu_ph = {
      'rba_IoMcuAdc__KEY' => { 'content' => 'rba_IoMcuAdc' },
      'rba_IoMcuMultiplexerAdc_MultiplexerRequest' => [@muxtiplexer_loc_a],
      'rba_IoMcuAdc_SignalRequest'                 => [@mcuSignals_a],
    };

    # Push the configuration data to rba_IoMcuAdc directly. (For backward compatibility with Older Mcal versions)
    my $DevicePath_s = "/RB/RBA/rba_IoMcuAdc/EcucModuleDefs";
    conf_process::Push( "rba_IoSigAdc", ["rba_IoMcuAdc"], $localEcu_ph, $DevicePath_s );
  }

  # To push the General Settings information from rba_IoSigAdc to rba_IoMcuAdc layer
  my %rba_IoMcuAdc_General_h;
  if ( defined $ecucGeneral_ph )
  {
    my $rba_IoSigAdc_BackgroundCallbackFun_s = $ecucGeneral_ph->{'rba_IoSigAdc_BackGroundCallbackFunctionName'};
    my $rba_IoSigAdc_EventTrig1_TrigEdge_s   = $ecucGeneral_ph->{'rba_IoSigAdc_EventTrig1_TrigEdge'};
    my $rba_IoSigAdc_EventTrig2_TrigEdge_s   = $ecucGeneral_ph->{'rba_IoSigAdc_EventTrig2_TrigEdge'};

    %rba_IoMcuAdc_General_h = (
        'rba_IoMcuAdc_General__KEY'               => { 'content' => 'rba_IoMcuAdc_General' },
        'rba_IoMcuAdc_Event_Trigger1_TriggerEdge' => { 'content' => $rba_IoSigAdc_EventTrig1_TrigEdge_s },
        'rba_IoMcuAdc_Event_Trigger2_TriggerEdge' => { 'content' => $rba_IoSigAdc_EventTrig2_TrigEdge_s }
      );

    # If Defined, Add Background Callback Function name
    if ( defined($rba_IoSigAdc_BackgroundCallbackFun_s) ||
       ( $ecucGeneral_ph->{'rba_IoSigAdc_BackGroundNotificationRPortGen'} == 1 ) )
    {
      $rba_IoMcuAdc_General_h{'rba_IoMcuAdc_BackgroundCallbackFunctionName'} =
        { 'content' => 'rba_IoSigAdc_BackgroundConversion_ConvFnshd' };
    }
  }

  $general_ph = {
    'rba_IoMcuAdc__KEY' => { 'content' => 'rba_IoMcuAdc' },
    'rba_IoMcuAdc_General' => \%rba_IoMcuAdc_General_h,
  };

  # Push the General Settings Information to the module of the registered device
  my $DevicePath_s = "/RB/RBA/rba_IoMcuAdc/EcucModuleDefs";
  conf_process::Push( "rba_IoSigAdc", ["rba_IoMcuAdc"], $general_ph, $DevicePath_s );
}

#----------------------------------------------------------------------------------------------------------------------
# ForwardToIoMcuPwm: Pushes configuration data to the MCUPWM layer
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (already prepared) Postbuild Configuration information [IN]
# $_[2]: Reference to the (already prepared) general information [IN]
#
# Return value:
# none
#----------------------------------------------------------------------------------------------------------------------
sub ForwardToIoMcuPwm
{

  # Store the supplied information
  my $nameAction_s          = $_[0];
  my $ecucConfig_ph         = $_[1];
  my $ecucGeneral_ph        = $_[2];

  my $pushData_ph;
  my %rbaIoMcuPwmrequest_h;

  # Check if configuration is available
  if ( defined $ecucConfig_ph )
  {

    # Extract the hash containing the postbuild datasets
    my $dataSets_h = $ecucConfig_ph->{'DataSetsSignals'};

    #Loop over all postbuild datasets
    foreach my $postBuildCfg_s ( sort( keys( %{$dataSets_h} ) ) )
    {

      # Get the post build dataset's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $postBuildCfg_s );

      # Extract the hash containing the signals for this postbuild dataset
      my $signals_h = $dataSets_h->{$postBuildCfg_s};

      $rbaIoMcuPwmrequest_h{$postBuildCfg_s}{'Background'}{'content'}         = 'NO';
      $rbaIoMcuPwmrequest_h{$postBuildCfg_s}{'ADC_Timer_Trigger1'}{'content'} = 'NO';
      $rbaIoMcuPwmrequest_h{$postBuildCfg_s}{'ADC_Timer_Trigger2'}{'content'} = 'NO';

      # Loop over all signals
      foreach my $signalName_s ( sort( keys( %{$signals_h} ) ) )
      {

        # Extract the hash containing one signal
        my $signal_h = $signals_h->{$signalName_s};

        # Loop over all connectors for this signal
        foreach my $signalConnectedTo_h ( @{ $signal_h->{'rba_IoSigAdc_1ConnectedTo'} } )
        {
          my $deviceType_s    = $signalConnectedTo_h->{'DeviceType'};
          my $devicePortIdx_s = $signalConnectedTo_h->{'DevicePortIdx'};
          my $triggertype_s = $signal_h->{'rba_IoSigAdc_1TriggerSource'};

          # If the signal is connected to MUX, get the Mux output-connection Info
          if ( $deviceType_s eq 'MUX' )
          {
            # Get the connected-to information of the Mux unit
            my $muxConnectedTo_s = GetMuxConnectionInfo( $nameAction_s , $postBuildCfg_s, $signalName_s,
              $ecucConfig_ph->{'DataSetsMuxConf'}{$postBuildCfg_s}{'MultiplexerAdc'},
              $deviceType_s . "_" . $devicePortIdx_s );
            $muxConnectedTo_s =~ m/([A-Z][A-Za-z0-9]*)_([A-Za-z0-9]+)_([A-Za-z0-9]+)/;

            # Update the device type based on Mux output-connection
            $deviceType_s = $1;
          }
          if ( ( $deviceType_s =~ m/^(ADC|ADC10)$/ )
             && ( ( $triggertype_s eq 'Background' )
               || ( $triggertype_s eq 'ADC_Timer_Trigger1' )
               || ( $triggertype_s eq 'ADC_Timer_Trigger2' ) ) )
          {
            $rbaIoMcuPwmrequest_h{$postBuildCfg_s}{$triggertype_s}{'content'} = 'YES';
          }
        }
      }

      # Update the hash information which needs to push to rba_IoMcuPwm Layer'
      if ( $rbaIoMcuPwmrequest_h{$postBuildCfg_s}{'Background'}{'content'} eq 'YES' )
      {
        $pushData_ph = {
          'rba_IoMcuPwm__KEY'      => { 'content' => 'rba_IoMcuPwm' },
          'rba_IoMcuPwm_ConfigSet' => [
            {
              'rba_IoMcuPwm_ConfigSet__KEY' => { 'content' => 'rba_IoMcuPwm_ConfigSet' . $postBuildCfgID_s },
              'rba_IoMcuPwm_SignalPwm'      => [
                {
                  'rba_IoMcuPwm_SignalPwm__KEY' => { 'content' => 'Adc_Trigger_Background' },
                  'rba_IoMcuPwm_ChannelClass'   => { 'content' => 'PWM_FIXED_PERIOD' },
                  'rba_IoMcuPwm_ClockBase'      => { 'content' => 'PWM_TIME' },
                  'rba_IoMcuPwm_Connector'      => { 'content' => 'NO_PORT_PIN' },
                  'rba_IoMcuPwm_IdleState'      => { 'content' => 'PWM_LOW' },
                  'rba_IoMcuPwm_InitDutyCycle'  => { 'content' => '16384' },
                  'rba_IoMcuPwm_InitPeriod'     =>
                    { 'content' => $ecucGeneral_ph->{'rba_IoSigAdc_BackgroundTriggerPeriod'} },

                  #'rba_IoMcuPwm_InitStrategy'       => {'content' => 'PwrOnReset'},
                  'rba_IoMcuPwm_MaxPeriod'          => {'content' => $ecucGeneral_ph->{
                    'rba_IoSigAdc_BackgroundTriggerPeriod'}},
                  'rba_IoMcuPwm_MinPeriod'          => {'content' => $ecucGeneral_ph->{
                    'rba_IoSigAdc_BackgroundTriggerPeriod'}},
                  #'rba_IoMcuPwm_Notification'       => {'content' => ''},
                  #'rba_IoMcuPwm_OutMinCurrent'      => {'content' => ''},
                  #'rba_IoMcuPwm_OutProtectStrategy' => {'content' => ''},
                  'rba_IoMcuPwm_Polarity' => { 'content' => 'PWM_LOW' },
                }
              ],
            }
          ],
        };
        conf_process::Push( "rba_IoSigAdc", ["rba_IoMcuPwm"], $pushData_ph, "/RB/RBA/rba_IoMcuPwm/EcucModuleDefs" );
      }

      # Check that Timer_Trigger_1 is requested, if so make the push data ready.
      if ( $rbaIoMcuPwmrequest_h{$postBuildCfg_s}{'ADC_Timer_Trigger1'}{'content'} eq 'YES' )
      {
        $pushData_ph = {
          'rba_IoMcuPwm__KEY'      => { 'content' => 'rba_IoMcuPwm' },
          'rba_IoMcuPwm_ConfigSet' => [
            {
              'rba_IoMcuPwm_ConfigSet__KEY' => { 'content' => 'rba_IoMcuPwm_ConfigSet' . $postBuildCfgID_s },
              'rba_IoMcuPwm_SignalPwm'      => [
                {
                  'rba_IoMcuPwm_SignalPwm__KEY' => { 'content' => 'Adc_Timer_Trigger_1' },
                  'rba_IoMcuPwm_ChannelClass'   => { 'content' => 'PWM_FIXED_PERIOD' },
                  'rba_IoMcuPwm_ClockBase'      => { 'content' => 'PWM_TIME' },
                  'rba_IoMcuPwm_Connector'      => { 'content' => 'NO_PORT_PIN' },
                  'rba_IoMcuPwm_IdleState'      => { 'content' => 'PWM_LOW' },
                  'rba_IoMcuPwm_InitDutyCycle'  => { 'content' => '16384' },
                  'rba_IoMcuPwm_InitPeriod'     =>
                    { 'content' => $ecucGeneral_ph->{'rba_IoSigAdc_Timer_Trigger1_Period'} },

                  #'rba_IoMcuPwm_InitStrategy'       => {'content' => 'PwrOnReset'},
                  'rba_IoMcuPwm_MaxPeriod'          => {'content' => $ecucGeneral_ph->{
                    'rba_IoSigAdc_Timer_Trigger1_Period'}},
                  'rba_IoMcuPwm_MinPeriod'          => {'content' => $ecucGeneral_ph->{
                    'rba_IoSigAdc_Timer_Trigger1_Period'}},
                  #'rba_IoMcuPwm_Notification'       => {'content' => ''},
                  #'rba_IoMcuPwm_OutMinCurrent'      => {'content' => ''},
                  #'rba_IoMcuPwm_OutProtectStrategy' => {'content' => ''},
                  'rba_IoMcuPwm_Polarity' => { 'content' => 'PWM_LOW' },
                }
              ],
            }
          ],
        };
        conf_process::Push( "rba_IoSigAdc", ["rba_IoMcuPwm"], $pushData_ph, "/RB/RBA/rba_IoMcuPwm/EcucModuleDefs" );
      }

      # Check that Timer_Trigger_2 is requested, if so make the push data ready.
      if ( $rbaIoMcuPwmrequest_h{$postBuildCfg_s}{'ADC_Timer_Trigger2'}{'content'} eq 'YES' )
      {
        $pushData_ph = {
          'rba_IoMcuPwm__KEY'      => { 'content' => 'rba_IoMcuPwm' },
          'rba_IoMcuPwm_ConfigSet' => [
            {
              'rba_IoMcuPwm_ConfigSet__KEY' => { 'content' => 'rba_IoMcuPwm_ConfigSet' . $postBuildCfgID_s },
              'rba_IoMcuPwm_SignalPwm'      => [
                {
                  'rba_IoMcuPwm_SignalPwm__KEY' => { 'content' => 'Adc_Timer_Trigger_2' },
                  'rba_IoMcuPwm_ChannelClass'   => { 'content' => 'PWM_FIXED_PERIOD' },
                  'rba_IoMcuPwm_ClockBase'      => { 'content' => 'PWM_TIME' },
                  'rba_IoMcuPwm_Connector'      => { 'content' => 'NO_PORT_PIN' },
                  'rba_IoMcuPwm_IdleState'      => { 'content' => 'PWM_LOW' },
                  'rba_IoMcuPwm_InitDutyCycle'  => { 'content' => '16384' },
                  'rba_IoMcuPwm_InitPeriod'     =>
                    { 'content' => $ecucGeneral_ph->{'rba_IoSigAdc_Timer_Trigger2_Period'} },

                  #'rba_IoMcuPwm_InitStrategy'       => {'content' => 'PwrOnReset'},
                  'rba_IoMcuPwm_MaxPeriod'          => {'content' => $ecucGeneral_ph->{
                    'rba_IoSigAdc_Timer_Trigger2_Period'}},
                  'rba_IoMcuPwm_MinPeriod'          => {'content' => $ecucGeneral_ph->{
                    'rba_IoSigAdc_Timer_Trigger2_Period'}},
                  #'rba_IoMcuPwm_Notification'       => {'content' => ''},
                  #'rba_IoMcuPwm_OutMinCurrent'      => {'content' => ''},
                  #'rba_IoMcuPwm_OutProtectStrategy' => {'content' => ''},
                  'rba_IoMcuPwm_Polarity' => { 'content' => 'PWM_LOW' },
                }
              ],
            }
          ],
        };
        conf_process::Push( "rba_IoSigAdc", ["rba_IoMcuPwm"], $pushData_ph, "/RB/RBA/rba_IoMcuPwm/EcucModuleDefs" );
      }
    }
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateARXML: In this method one or more BSWMD ARXML files and a SWCD ARXML file will be generated
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) General configuration [IN]
# $_[4]: Reference to (already prepared) Postbuild information [IN]
# $_[5]: Reference to (already prepared) calibration support information [IN]
# $_[6]: Reference to (already prepared) notification R-Port generation information [IN]
#
# Return value:
# None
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
  my $rPortGenData_ph  = $_[6];

  my $nameComponent_s    = 'rba_IoSigAdc';
  my $componentLongName_s = 'Analog to Digital Conversion signal interface';
  my $moduleId_s         = 254;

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
      my $compuMethodName_s = $nameComponent_s . "_HWSigPathCompuMethod" . GetPostBuildConfigSetID( $nameAction_s,
        $nameDataSet_s );
      my $dataTypeName_s = $nameComponent_s . "_HWSigPathType" . GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );
      my $calibVarPrefix_s = $nameComponent_s;
      my $calibVarSuffix_s = '_C';

      my @TextTableElements_a = ();
      foreach my $nameSignal_s (sort(keys ( %{$calibInfo_ph->{$nameDataSet_s}}) ) )
      {
        # Create the text string for HW signal routing, visible in A2L-File. (which must be a valid C Identifier)
        my $calibVarConnector_s = "HWSigPath_" . $calibInfo_ph->{$nameDataSet_s}{$nameSignal_s}{'Connector'};
        my $calibVarText_s;

        # Create alternate text string for HW signal routing, visible in A2L-File (which need not be a valid C Identifier)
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
            {'content' => $calibVarPrefix_s . GetPostBuildConfigSetID($nameAction_s, $nameDataSet_s )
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
  # Collect called entities
  push @ApplDatatypes_a,
  {
    'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigAdc_idSignal_appl_tu16'},
    'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
    'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
    'rba_ArxmlGen_ApplDataTypeLongName'          =>
      {'content' => "Adc signal identifier used for rba_IoSigAdc services."},
    'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
      {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
    'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
      {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
      . "rba_IoSigAdc_idSignal_tu16"},
  };
  push @ApplDatatypes_a,
  {
    'rba_ArxmlGen_ApplDataType__KEY'             => {'content' => 'rba_IoSigAdc_stSignal_appl_ts16'},
    'rba_ArxmlGen_ApplDataTypeCategory'          => {'content' => 'Simple'},
    'rba_ArxmlGen_ApplDataTypeDispFormat'        => {'content' => $displayFormat_s},
    'rba_ArxmlGen_ApplDataTypeLongName'          =>
      {'content' => "Represents the pointer to store the result of ADC Conversion."},
    'rba_ArxmlGen_ApplDataTypeCompuMethodRef' =>
      {'content' => '/RB/RBA/Common/CentralElements/CompuMethods/Identical'},
    'rba_ArxmlGen_ApplDataTypeImplOwnRef'           =>
      {'content' => "/RB/UBK/Project/EcucModuleConfigurationValuess/rba_ArxmlGen/$nameComponent_s/"
          . "rba_IoSigAdc_stSignal_ts16"},
  };

  # As we want some typedefs generated by the RTE generator, we have to map our ApplicationDataTypes
  # to own ImplementationDataTypes
  push @ImplDatatypes_a,
  {
    'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigAdc_stSignal_ts16'},
    'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
    'rba_ArxmlGen_ImplDataTypeLongName'          =>
      {'content' => "Represents the pointer to store the result of ADC Conversion."},
    'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
      {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/sint16'}
  };
  push @ImplDatatypes_a,
  {
    'rba_ArxmlGen_ImplDataType__KEY'             => {'content' => 'rba_IoSigAdc_idSignal_tu16'},
    'rba_ArxmlGen_ImplDataTypeCategory'          => {'content' => 'Simple'},
    'rba_ArxmlGen_ImplDataTypeLongName'          =>
      {'content' => "ADC signal identifier used for rba_IoSigAdc services."},
    'rba_ArxmlGen_ImplDataTypeBaseRef'           =>
      {'content' => '/AUTOSAR_Platform/ImplementationDataTypes/uint16'}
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
        'rba_ArxmlGen_ExecEntityImplEntryRef' => {'content' => "/RB/RBA/rba_IoSigAdc/BswModuleEntrys/" . $dataOperation_ph->{'EntryName'}}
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
        'rba_ArxmlGen_Comp__KEY'          => {'content' => $nameComponent_s},
        'rba_ArxmlGen_CompCategory'       => {'content' => 'BswModule'},
        'rba_ArxmlGen_CompId'             => {'content' => $moduleId_s},
        'rba_ArxmlGen_CompIsConfigurable' => {'content' => 'true'},
        'rba_ArxmlGen_CompIsStandardized' => {'content' => 'false'},
        'rba_ArxmlGen_CompIsStandalone'   => {'content' => 'false'},
        'rba_ArxmlGen_CompLongName'       => {'content' => $componentLongName_s},
        'rba_ArxmlGen_CompVersionAr'      => {'content' => $arxmlGenFileVersion_s},
        'rba_ArxmlGen_CompVersionSw'      =>
          {'content' => RBA_IOSIGADC_SW_MAJOR_VERSION . "." . RBA_IOSIGADC_SW_MINOR_VERSION
          . "." . RBA_IOSIGADC_SW_PATCH_VERSION},
        'rba_ArxmlGen_CompSwcBswMappingRef' =>  {'content' => '/RB/RBA/rba_IoSigAdc/SwcBswMappings/rba_IoSigAdc'},
        'rba_ArxmlGen_ApplDataType'       => \@ApplDatatypes_a,
        'rba_ArxmlGen_ImplDataType'       => \@ImplDatatypes_a,
        'rba_ArxmlGen_CalParam'           => \@Calibrations_a,
        'rba_ArxmlGen_CompuMethod'        => \@CompuMethods_a,
        'rba_ArxmlGen_ExecEntity'         => \@dataCalledEntities_a
      },
    },
    '/RB/RBA/rba_ArxmlGen/EcucModuleDefs'
  );

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigAdc_Static_BSWMD.xt';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigAdc', $dirSource_s . $nameTemplateFile_s);
  # No change of the contents of the xt file is intended here.
  # Write the contents of the template to the output file
  my $nameGenFile_s = 'rba_IoSigAdc_Static_BSWMD.arxml';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);


  # Summary of the contents of the BSWMD files
  # - rba_IoSigAdc_Cfg_BSWMD.arxml (generated by rba_ArxmlGen)
  #    - ApplicationDataTypes for the Calibration variables
  #    - BswImplementation including SwcBswMappingReference
  #    - BswInternalBehavior with Calibration Variables
  #    - DataTypeMapping of the ApplicationDataTypes to ImplementationDataTypes
  #    - ApplicationDataTypes for the RTE interface functions
  #    - CompuMethods for the ApplicationDataTypes
  #    - SwcBswMapping
  #    - BswCalledEntitys
  # - rba_IoSigAdc_Static_BSWMD.arxml (static content based on our template file)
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
  rba_IoSigAdc_Arxml_Ext::ArxmlFileBegin( \%arxmlContextSwcd_h, $nameAction_s, $arxmlVersion_s );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'RB' );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'RBA' );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, $nameComponent_s );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackagesBegin( \%arxmlContextSwcd_h );

  # Generate the client/server interfaces
  rba_IoSigAdc_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'PortInterfaces' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'ELEMENTS' );

  my $nameServiceInterface_s = $nameComponent_s . '_Service';
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'CLIENT-SERVER-INTERFACE' );
  rba_IoSigAdc_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'SHORT-NAME', $nameServiceInterface_s );
  rba_IoSigAdc_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'IS-SERVICE', 'true' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'OPERATIONS' );
  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {
    if ( $dataOperation_ph->{'Interface'} eq 'Service' )
    {
      rba_IoSigAdc_Arxml_Ext::ArxmlClientServerOperation( \%arxmlContextSwcd_h, $nameServiceInterface_s, $dataOperation_ph );
    }
  }
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'OPERATIONS' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'POSSIBLE-ERRORS' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'APPLICATION-ERROR' );
  rba_IoSigAdc_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'SHORT-NAME', 'E_NOT_OK' );
  rba_IoSigAdc_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'ERROR-CODE', '1' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'APPLICATION-ERROR' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'POSSIBLE-ERRORS' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'CLIENT-SERVER-INTERFACE' );

  my $nameNotificationInterface_s = $nameComponent_s . '_NotifyConvFnshd';
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'CLIENT-SERVER-INTERFACE' );
  rba_IoSigAdc_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'SHORT-NAME', $nameNotificationInterface_s );
  rba_IoSigAdc_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'IS-SERVICE', 'true' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'OPERATIONS' );
  foreach my $dataOperation_ph ( @{$dataOperations_pa} )
  {
    if ( $dataOperation_ph->{'Interface'} eq 'NotifyConvFnshd' )
    {
      rba_IoSigAdc_Arxml_Ext::ArxmlClientServerOperation( \%arxmlContextSwcd_h, $nameServiceInterface_s, $dataOperation_ph );
    }
  }
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'OPERATIONS' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'POSSIBLE-ERRORS' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'APPLICATION-ERROR' );
  rba_IoSigAdc_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'SHORT-NAME', 'E_NOT_OK' );
  rba_IoSigAdc_Arxml_Ext::ArxmlInlineElement( \%arxmlContextSwcd_h, 'ERROR-CODE', '1' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'APPLICATION-ERROR' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'POSSIBLE-ERRORS' );

  rba_IoSigAdc_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'CLIENT-SERVER-INTERFACE' );

  rba_IoSigAdc_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'ELEMENTS' );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'PortInterfaces' );

  # Generate the service component type (including internal behavior)
  my @dataPPorts_a                      = ();
  my @dataRPorts_a                      = ();
  my @dataOperationInvokedEvents_a      = ();
  my @dataPortApiOptionsP_a             = ();
  my @dataPortApiOptionsR_a             = ();
  my @dataRunnables_a                   = ();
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
    if ( defined ( $rPortGenData_ph->{$nameSignal_s} ) )
    {
      my $RPortName_s = $nameSignal_s . '_NotifyConvFnshd';
      push @dataRPorts_a,
      {
        'ShortName' => $RPortName_s,
        'Interface' => $nameNotificationInterface_s
      };

      push @dataSynchronousServerCallPoints_a,
      {
        'ShortName'          => 'SSCP_' . $nameSignal_s . '_ConvFnshd',
        'OperationInterface' => $nameNotificationInterface_s,
        'OperationName'      => 'ConvFnshd',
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
      'Type'      => 'rba_IoSigAdc_idSignal_tu16',
      'Value'     => $idSignal_s
    };
  }

  if ($ecucGeneral_ph->{'rba_IoSigAdc_BackGroundNotificationRPortGen'} == 1)
  {
    my $RPortName_s = 'BackgroundConversion_NotifyConvFnshd';
    push @dataRPorts_a,
    {
      'ShortName' => $RPortName_s,
      'Interface' => $nameNotificationInterface_s
    };

    push @dataSynchronousServerCallPoints_a,
    {
      'ShortName'          => 'SSCP_BackgroundConversion_ConvFnshd',
      'OperationInterface' => $nameNotificationInterface_s,
      'OperationName'      => 'ConvFnshd',
      'InvokedOnRPort'     => $RPortName_s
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
    elsif( $dataOperation_ph->{'Interface'} eq 'NotifyConvFnshd' )
    {
      push @dataRunnables_a,
      {
        'ShortName'                   => 'NotifyConvFnshd',
        'Symbol'                      => $nameComponent_s . '_NotifyConvFnshd',
        'IsReentrant'                 => 'true',
        'SynchronousServerCallPoints' => \@dataSynchronousServerCallPoints_a
      };
    }
  }

  rba_IoSigAdc_Arxml_Ext::ArxmlServiceComponentType(
    \%arxmlContextSwcd_h,
    {
      'ShortName'        => $nameComponent_s,
      'PPorts'           => \@dataPPorts_a,
      'RPorts'           => \@dataRPorts_a,
      'InternalBehavior' => {
        'ShortName'      => 'SwcInternalBehavior',
        'DataTypeMappingSetRef' => '/RB/RBA/rba_IoSigAdc/DataTypeMappingSets/DataTypeMappingSet',
        'Events'         => { 'OperationInvoked' => \@dataOperationInvokedEvents_a },
        'PortApiOptionsP' => \@dataPortApiOptionsP_a,
        'PortApiOptionsR' => \@dataPortApiOptionsR_a,
        'Runnables'      => \@dataRunnables_a
      }
    }
  );

  # Generate the component implementation section
  rba_IoSigAdc_Arxml_Ext::ArxmlPackageBegin( \%arxmlContextSwcd_h, 'SwcImplementations' );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockBegin( \%arxmlContextSwcd_h, 'ELEMENTS' );
  rba_IoSigAdc_Arxml_Ext::ArxmlSwcImplementation(
    \%arxmlContextSwcd_h,
    {
      'ShortName'        => $nameComponent_s,
      'Component'        => $nameComponent_s,
      'InternalBehavior' => 'SwcInternalBehavior',
      'SwcBswMappingRef' => '/RB/RBA/' . $nameComponent_s . '/SwcBswMappings/' . $nameComponent_s
    }
  );
  rba_IoSigAdc_Arxml_Ext::ArxmlBlockEnd( \%arxmlContextSwcd_h, 'ELEMENTS' );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'SwcImplementations' );

  # Generate the footer of the file and write the file contents to the output file
  rba_IoSigAdc_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, $nameComponent_s );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'RBA' );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackageEnd( \%arxmlContextSwcd_h, 'RB' );
  rba_IoSigAdc_Arxml_Ext::ArxmlPackagesEnd( \%arxmlContextSwcd_h );
  rba_IoSigAdc_Arxml_Ext::ArxmlFileEnd( \%arxmlContextSwcd_h, $nameComponent_s . '_Cfg_SWCD.arxml', $dirDestination_s );

}

#----------------------------------------------------------------------------------------------------------------------
# GenerateCfgC: Generates the pre-compile time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to the (already prepared) device information [IN]
# $_[4]: Reference to (already prepared) Postbuild Configuration information [IN]
#
# Return value:
# None
#----------------------------------------------------------------------------------------------------------------------
sub GenerateCfgC
{

  # Store supplied information
  my $nameAction_s          = $_[0];
  my $dirSource_s           = $_[1];
  my $dirDestination_s      = $_[2];
  my $ecucDevices_ph        = $_[3];
  my $ecucConfig_ph         = $_[4];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigAdc_Cfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoSigAdc', $dirSource_s . $nameTemplateFile_s );

  # Fill out the RBA_IOSIGADC_CFG_DEVICE_INCLUDES section
  my $codeDeviceIncludes_s = '';
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    if ( uc($nameDevice_s) ne 'MUX' )
    {
      my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigAdc_DeviceHeader'};
      my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigAdc_DeviceCompName'};

      $codeDeviceIncludes_s .= GenerateInclude( $ecucDeviceHeader_s, $ecucDeviceCompName_s );
    }
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

  # Fill out the RBA_IOSIGADC_CFG_DEVICE_LIST section
  my $codeDeviceList_s = '';
  my $numDevices_s     = keys( %{$ecucDevices_ph} ) - 1;

  $codeDeviceList_s .=
    "const rba_IoSigAdc_DeviceInterface_tst * const rba_IoSigAdc_Cfg_DeviceInterfaces_acpcst[$numDevices_s] =\n";
  $codeDeviceList_s .= "{\n";
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    if ( uc($nameDevice_s) ne 'MUX' )
    {
      my $ecucDeviceDescName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoSigAdc_DeviceDescName'};
      $codeDeviceList_s .= "    &$ecucDeviceDescName_s,\n";
    }
  }
  $codeDeviceList_s =~ s/,$//;    # Delete last comma
  $codeDeviceList_s .= "};";
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_DEVICE_LIST\/>/$codeDeviceList_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigAdc_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgH: Generates the post-build time header file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) General configuration [IN]
# $_[4]: Reference to (already prepared) Postbuild Configuration information [IN]
#
# Return value:
# None
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgH
{

  # Store supplied information
  my $nameAction_s      = $_[0];
  my $dirSource_s       = $_[1];
  my $dirDestination_s  = $_[2];
  my $ecucGeneral_ph    = $_[3];
  my $ecucConfig_ph     = $_[4];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigAdc_PBcfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoSigAdc', $dirSource_s . $nameTemplateFile_s );

  # Fill out the RBA_IOSIGADC_NUM_PBCFG_DATASETS section
  my $numDataSets_s = keys(%{$ecucConfig_ph->{'DataSetsSignals'}});
  my $numDataSetsDefine_s = CreateDefine('RBA_IOSIGADC_NUM_CONFIGSETS',$numDataSets_s);
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_NUM_PBCFG_DATASETS\/>\n/$numDataSetsDefine_s/;

  # Fill out the RBA_IOSIGADC_ID_PBCFG_DATA_SETS and RBA_IOSIGADC_NEWID_PBCFG_DATASETS section
  my $datasetId_s    = '';
  my $datasetNewId_s = '';
  my $nameVariant_s;
  foreach my $nameDataSet_s ( sort( keys( %{$ecucConfig_ph->{'DataSetsSignals'}} ) ) )
  {
    $datasetId_s .= "extern const rba_IoSigAdc_ConfigType " . $nameDataSet_s . ";\n";

    if ($numDataSets_s > 1)
    {
      $nameVariant_s = GetPostBuildConfigSetID($nameAction_s, $nameDataSet_s);
    }
    else
    {
      $nameVariant_s = '';
    }

    $datasetNewId_s .= CreateDefine('rba_IoSigAdc_Config'.$nameVariant_s, $nameDataSet_s);
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_NEWID_PBCFG_DATASETS\/>\n/$datasetNewId_s/;

  # Fill out the RBA_IOSIGADC_PBCFG_DATASETS section
  my $datasetTable_s = '';
  $datasetTable_s = "extern const rba_IoSigAdc_PbConfig_tst rba_IoSigAdc_PbConfigTable_ast[RBA_IOSIGADC_NUM_CONFIGSETS];\n";
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_PBCFG_DATASETS\/>\n/$datasetTable_s/;

  # Fill out the RBA_IOSIGADC_CALLBACK_DECLARATIONS section
  my $numSignals_s = keys( %{ $ecucConfig_ph->{'SignalNames'} } );
  my $callBackDeclaration_s;

  if ( $numSignals_s > 0 )
  {
    my @callback_a;
    foreach my $nameDataSet_s ( sort( keys(%{$ecucConfig_ph->{'DataSetsSignals'}}) ) )
    {

      foreach my $nameSignal_s ( sort( keys( %{ $ecucConfig_ph->{'DataSetsSignals'}->{$nameDataSet_s} } ) ) )
      {
        my $ecucSignal_ph = $ecucConfig_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};

        # If Callback function exists, create extern declarations
        if ( exists ($ecucSignal_ph->{'rba_IoSigAdc_2CallbackFunctionName'}) )
        {
          push( @callback_a, $ecucSignal_ph->{'rba_IoSigAdc_2CallbackFunctionName'} );
          my $arrayLen_s = @callback_a;
          my $callbackloc_s = 0;
          my $isCallbackPresent_s = 0;

          # Loop to avoid redeclaration of call back functions among different datasets
          for( $callbackloc_s = 0; $callbackloc_s < ( $arrayLen_s ); $callbackloc_s++ )
          {
            if ( $callback_a[$callbackloc_s] eq $ecucSignal_ph->{'rba_IoSigAdc_2CallbackFunctionName'} )
            {
              $isCallbackPresent_s += 1;
            }
          }
          if ( $isCallbackPresent_s == 1 )
          {
            $callBackDeclaration_s .= "// Callback declaration for Signal " . $nameSignal_s . "\n";
            $callBackDeclaration_s .= "extern void ".$ecucSignal_ph->{'rba_IoSigAdc_2CallbackFunctionName'}."(void);\n";
          }
        }
      }
    }
  }

  # Create extern declaration for Background Callback function
  if (exists ($ecucGeneral_ph->{'rba_IoSigAdc_BackGroundCallbackFunctionName'} ) )
  {
    $callBackDeclaration_s .= "// Callback declaration for Background Conversion\n";
    $callBackDeclaration_s .= "extern void ".
       $ecucGeneral_ph->{'rba_IoSigAdc_BackGroundCallbackFunctionName'}."(void);\n";
  }

  if ( !defined $callBackDeclaration_s )
  {
    $callBackDeclaration_s .= "// There are no Callback function or R-Port assigned for a Signal";
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CALLBACK_DECLARATIONS\/>\n/$callBackDeclaration_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigAdc_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
}

#----------------------------------------------------------------------------------------------------------------------
# Subroutine CentreAlign to align the vertical arrows in report file based on the total length of each parameter
#
# Parameters:
# @_ : $[0] : Key word to aligned
#    : $[1] : Keyword length
#
# Return value:
# Definite string with centre alignment
#----------------------------------------------------------------------------------------------------------------------
sub CentreAlign
{
  my ( $arraycol_pa, $headlength_pa ) = @_;

  my $space_s = " ";
  my ( @arrayali_a, @arrali_a );
  my $format_s = "| ";

  for ( my $i_s = 0 ; $i_s < scalar(@$arraycol_pa) ; $i_s++ )
  {
    $arrayali_a[$i_s] =
      $$headlength_pa[$i_s] > length( $$arraycol_pa[$i_s] )
      ? int( ( $$headlength_pa[$i_s] + length( $$arraycol_pa[$i_s] ) ) / 2 )
      : $$headlength_pa[$i_s];
    $arrali_a[$i_s] = $$headlength_pa[$i_s] - $arrayali_a[$i_s];
    $arrali_a[$i_s] = $space_s x $arrali_a[$i_s];
    $format_s .= "%" . $arrayali_a[$i_s] . "s " . $arrali_a[$i_s] . "| ";
  }
  $format_s .= "\n";

  sprintf $format_s, @$arraycol_pa;
}

#----------------------------------------------------------------------------------------------------------------------
# GenerateReport: Generates the report text
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Destination directory for the generated file [IN]
# $_[2]: Reference to the (already prepared) Postbuild configuration information [IN]
#
# Return value:
# None
#----------------------------------------------------------------------------------------------------------------------
sub GenerateReport
{

  # Store supplied information
  my $nameAction_s          = $_[0];
  my $dirDestination_s      = $_[1];
  my $ecucConfig_ph         = $_[2];

  my $nameGenFile_s         = 'rba_IoSigAdc_Report.txt';
  my $contentsGenFile_s     = '';
  $contentsGenFile_s .=
    "####################################################################################################\n" . "#\n"
    . "#    __   __   ___  __\n"
    . "#   /_ / /  / /__  /    /__/\n"
    . "#  /__/ /__/ __ / /__  /  /\n" . "#\n" . "#\n"
    . "####################################################################################################\n";

  # Place to add the headline keyword to printed for each dataset
  my @headline_a = (
    'Signalname', 'Customer Specific Name', 'ConnectedTo', 'Triggertype',
    'Quantisation', 'Resolution', 'RoutingFactor', 'ReferenceVoltage',
    'AccessMode', 'DmaShortName', 'SoftwareShortName'
  );
  my @headlength_a;
  my $headsum_s = 0;

  # Calculate the length of each headline keyword
  foreach my $headword_s (@headline_a)
  {
    push @headlength_a, ( length($headword_s) );
  }

  # Loop over the config datasets to calculate the maximum length of each keyword across datasets
  foreach my $nameDataset_s ( sort( keys %{ $ecucConfig_ph->{'DataSetsSignals'} } ) )
  {
    my $signals_h = $ecucConfig_ph->{'DataSetsSignals'}{$nameDataset_s};

    # Loop over signal names in each dataset
    foreach my $signalname_s ( sort( keys %{$signals_h} ) )
    {
      my $connectedTo_s;

      # Extract the hash containing one signal
      my $signal_h = $signals_h->{$signalname_s};

      my $ecucSignalConnectedTo_pa =
        $ecucConfig_ph->{'DataSetsSignals'}{$nameDataset_s}{$signalname_s}{'rba_IoSigAdc_1ConnectedTo'};
      foreach my $ecucSignalConnectedTo_ph ( @{$ecucSignalConnectedTo_pa} )
      {
        # Get the connectedTo information
        $connectedTo_s =
          $ecucSignalConnectedTo_ph->{'DeviceType'} . "_"
          . $ecucSignalConnectedTo_ph->{'DevicePortIdx'} . "_"
            . $ecucSignalConnectedTo_ph->{'DevicePin'};

        # If the signal is connected to 'MUX', get the Mux output-connection Info
        if ($ecucSignalConnectedTo_ph->{'DeviceType'} eq 'MUX')
        {
          # Get the connected-to information of the Mux unit
          my $muxConnectedTo_s = GetMuxConnectionInfo( $nameAction_s , $nameDataset_s, $signalname_s,
             $ecucConfig_ph->{'DataSetsMuxConf'}{$nameDataset_s}{'MultiplexerAdc'},
             $ecucSignalConnectedTo_ph->{'DeviceType'} . "_" . $ecucSignalConnectedTo_ph->{'DevicePortIdx'} );
          $connectedTo_s = $connectedTo_s." (".$muxConnectedTo_s.")";
        }
      }

      # Get the customer specific name for each signal
      my $customerSpecificName_s;
      my $customer_name_s = $ecucConfig_ph->{'customer_specific_name'}{$signalname_s};
      if ( defined($customer_name_s) )
      {
        $customerSpecificName_s = $customer_name_s;
      }
      else
      {
        $customerSpecificName_s = "Not defined";
      }

      # Get the signal properties from signal Config hash.
      my $triggertype_s      = $signal_h->{'rba_IoSigAdc_1TriggerSource'};
      my $Quantisation_s     = $signal_h->{'rba_IoSigAdc_3Quantisation'};
      my $Resolution_s       = $signal_h->{'rba_IoSigAdc_4Resolution'};
      my $TestModeApi_s      = $signal_h->{'rba_IoSigAdc_5TestModeApi'};
      my $RoutingFactor_s    = $signal_h->{'rba_IoSigAdc_6RoutingFactor'};
      my $ReferenceVoltage_s = $signal_h->{'rba_IoSigAdc_7ReferenceVoltage'};
      my $AccessMode_s       = $signal_h->{'rba_IoSigAdc_8AccessMode'};
      my $DmaShortName_s     = $signal_h->{'rba_IoSigAdc_9DmaShortName'};
      my $swShortName_s      = $signal_h->{'rba_IoSigAdc_SoftwareShortName'};

      if ( !defined($DmaShortName_s) )
      {
        $DmaShortName_s = "Not used";
      }

      if ( !defined($swShortName_s) )
      {
        $swShortName_s = "Not Defined";
      }

      # Update the list with keywords for each signal
      my @arrayinfo_a = (
        $signalname_s, $customerSpecificName_s, $connectedTo_s, $triggertype_s,
        $Quantisation_s, $Resolution_s, $RoutingFactor_s, $ReferenceVoltage_s,
        $AccessMode_s, $DmaShortName_s, $swShortName_s
      );

      # Update the length for each head keyword
      for ( my $i_s = 0 ; $i_s < scalar(@headlength_a) ; $i_s++ )
      {
        $headlength_a[$i_s] =
          $headlength_a[$i_s] < length( $arrayinfo_a[$i_s] ) ? length( $arrayinfo_a[$i_s] ) : $headlength_a[$i_s];
      }
    }
  }

  # Calculate the total head sum
  foreach my $count_s (@headlength_a)
  {
    $headsum_s += $count_s;
  }
  $headsum_s = $headsum_s + ( scalar(@headlength_a) * 3 ) + 1;

  # Loop over the config datasets to dump the values in report and centre align each keyword across datasets
  foreach my $nameDataset_s ( sort( keys %{ $ecucConfig_ph->{'DataSetsSignals'} } ) )
  {
    my $signals_h = $ecucConfig_ph->{'DataSetsSignals'}{$nameDataset_s};
    $contentsGenFile_s .= "-" x $headsum_s;

    # Dump the values in report only if Signal Configuration is present
    if ( keys %{ $signals_h } )
    {
      $contentsGenFile_s .= "\n Signal info configured in Dataset ### " . $nameDataset_s . " ### ";
      $contentsGenFile_s .= "\n";
      my $hypen_s = "-";
      $contentsGenFile_s .= "-" x $headsum_s . "\n";
      $contentsGenFile_s .= CentreAlign( \@headline_a, \@headlength_a );
      $contentsGenFile_s .= "-" x $headsum_s . "\n";

      # Loop over signal names in each dataset
      foreach my $signalname_s ( sort( keys %{ $signals_h } ) )
      {
        my $connectedTo_s;

        # Extract the hash containing one signal
        my $signal_h = $signals_h->{$signalname_s};

        my $ecucSignalConnectedTo_pa =
          $ecucConfig_ph->{'DataSetsSignals'}{$nameDataset_s}{$signalname_s}{'rba_IoSigAdc_1ConnectedTo'};
        foreach my $ecucSignalConnectedTo_ph ( @{$ecucSignalConnectedTo_pa} )
        {
          # Get the connectedTo information
          $connectedTo_s =
            $ecucSignalConnectedTo_ph->{'DeviceType'} . "_"
            . $ecucSignalConnectedTo_ph->{'DevicePortIdx'} . "_"
            . $ecucSignalConnectedTo_ph->{'DevicePin'};

          # If the signal is connected to 'MUX', get the Mux output-connection Info
          if ($ecucSignalConnectedTo_ph->{'DeviceType'} eq 'MUX')
          {
            my $muxConnectedTo_s = GetMuxConnectionInfo( $nameAction_s , $nameDataset_s, $signalname_s,
               $ecucConfig_ph->{'DataSetsMuxConf'}{$nameDataset_s}{'MultiplexerAdc'},
               $ecucSignalConnectedTo_ph->{'DeviceType'} . "_" . $ecucSignalConnectedTo_ph->{'DevicePortIdx'} );
            $connectedTo_s = $connectedTo_s." (".$muxConnectedTo_s.")";
          }
        }

        # Get the customer specific name for each signal
        my $customerSpecificName_s;
        my $customer_name_s = $ecucConfig_ph->{'customer_specific_name'}{$signalname_s};
        if ( defined($customer_name_s) )
        {
          $customerSpecificName_s = $customer_name_s;
        }
        else
        {
          $customerSpecificName_s = "Not defined";
        }

        # Get the signal properties from signal Config hash.
        my $triggertype_s      = $signal_h->{'rba_IoSigAdc_1TriggerSource'};
        my $Quantisation_s     = $signal_h->{'rba_IoSigAdc_3Quantisation'};
        my $Resolution_s       = $signal_h->{'rba_IoSigAdc_4Resolution'};
        my $TestModeApi_s      = $signal_h->{'rba_IoSigAdc_5TestModeApi'};
        my $RoutingFactor_s    = $signal_h->{'rba_IoSigAdc_6RoutingFactor'};
        my $ReferenceVoltage_s = $signal_h->{'rba_IoSigAdc_7ReferenceVoltage'};
        my $AccessMode_s       = $signal_h->{'rba_IoSigAdc_8AccessMode'};
        my $DmaShortName_s     = $signal_h->{'rba_IoSigAdc_9DmaShortName'};
        my $swShortName_s      = $signal_h->{'rba_IoSigAdc_SoftwareShortName'};

        if ( !defined($DmaShortName_s) )
        {
          $DmaShortName_s = "Not used";
        }

        if ( !defined($swShortName_s) )
        {
          $swShortName_s = "Not Defined";
        }

        # Update the list with keywords for each signal and do the centre alignment on each keyword
        my @arrayinfo_a = (
          $signalname_s, $customerSpecificName_s, $connectedTo_s, $triggertype_s,
          $Quantisation_s, $Resolution_s, $RoutingFactor_s, $ReferenceVoltage_s,
          $AccessMode_s, $DmaShortName_s, $swShortName_s
        );
        $contentsGenFile_s .= CentreAlign( \@arrayinfo_a, \@headlength_a );
      }
    }
    else
    {
       $contentsGenFile_s .= "\n ##### Signal configuration is empty #####\n";
    }

    $contentsGenFile_s .= "-" x $headsum_s . "\n";
    $contentsGenFile_s .= "\n";
  }

  # Write the filled out template to the output file
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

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

  my $compName_s = "rba_IoSigAdc";

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigAdc_Cfg_Cal.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent('rba_IoSigAdc', $dirSource_s . $nameTemplateFile_s);

  my $code_s = "";
  my $calSupport_s = keys(%{$calInfo_ph});
  if( $calSupport_s > 0)
  {
    my $loopCntr_s = 0;
    foreach my $nameDataSet_s (sort(keys( %{$calInfo_ph}) ) )
    {
      if( $loopCntr_s == 0 )
      {
        $code_s .= "        if( rba_IoSigAdc_Prv_idxPbConfig_u8 == " . $nameDataSet_s . " )\n";
      }
      else
      {
        $code_s .= "        else if( rba_IoSigAdc_Prv_idxPbConfig_u8 == " . $nameDataSet_s . " )\n";
      }
      $code_s .= "        {\n";
      $code_s .= "            switch( idAswSignal_u16 )\n";
      $code_s .= "            {\n";

      foreach my $nameSignal_s (sort(keys( %{$calInfo_ph->{$nameDataSet_s}} ) ) )
      {
        $code_s .= "                case( " . $calInfo_ph->{$nameDataSet_s}->{$nameSignal_s}->{'Value'} . "U ): // "
          . "function is called for signal " . $nameSignal_s . "\n";
        $code_s .= "                    idCalSignal_u16 = SchM_CData_" . $compName_s . "_" . $compName_s;
        $code_s .= GetPostBuildConfigSetID($nameAction_s, $nameDataSet_s) . "_" . $nameSignal_s;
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

  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_CALVAR_EVAL\/>\n/$code_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigAdc_Cfg_Cal.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile($dirDestination_s . $nameGenFile_s, $contentsGenFile_s);
}

#----------------------------------------------------------------------------------------------------------------------
# GeneratePBcfgC: Generates the post-build time source file
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Source directory of the template file for this generator [IN]
# $_[2]: Destination directory for the generated file [IN]
# $_[3]: Reference to (already prepared) General configuration [IN]
# $_[4]: Reference to (already prepared) Postbuild Configuration information [IN]
# $_[5]: Reference to (already prepared) device information [IN]
# $_[6]: Reference to (already prepared) alias signal information [IN]
# $_[7]: Reference to (already prepared) assignment list [IN]
#
# Return value:
# None
#----------------------------------------------------------------------------------------------------------------------
sub GeneratePBcfgC
{

  # Store supplied information
  my $nameAction_s      = $_[0];
  my $dirSource_s       = $_[1];
  my $dirDestination_s  = $_[2];
  my $ecucGeneral_ph    = $_[3];
  my $ecucConfig_ph     = $_[4];
  my $ecucDevices_ph    = $_[5];
  my $aliasSignals_ph   = $_[6];
  my $ecucAssList_ph    = $_[7];

  my $ModuleName_s = "rba_IoSigAdc";

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoSigAdc_PBcfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");

  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoSigAdc', $dirSource_s . $nameTemplateFile_s );
  my $codeDeviceIncludes_s = '';
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    if ( uc($nameDevice_s) ne 'MUX' )
    {
      my $ecucDeviceHeader_s   = $ecucDevices_ph->{$nameDevice_s}->{ $ModuleName_s . '_DeviceHeader' };
      my $ecucDeviceCompName_s = $ecucDevices_ph->{$nameDevice_s}->{ $ModuleName_s . '_DeviceCompName' };
      $codeDeviceIncludes_s .= GenerateInclude( $ecucDeviceHeader_s, $ecucDeviceCompName_s );
    }
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_PBCFG_DEVICE_INCLUDES\/>/$codeDeviceIncludes_s/;

  # Fill out the RBA_IOSIGADC_ID_PBCFG_DATASETS section
  my $datasetId_s = '';
  my $datasetIdValue_s = 0;
  foreach my $nameDataSet_s (sort(keys(%{$ecucConfig_ph->{'DataSetsSignals'}})))
  {

    # Get the post build dataset's ID
    my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );

    $datasetId_s .= "// Index of data set \"$nameDataSet_s\"\n";
    $datasetId_s .= "const rba_IoSigAdc_ConfigType rba_IoSigAdc_ConfigSet".$postBuildCfgID_s." = ".$datasetIdValue_s.";\n";

    # Increment counter variable for post-build data sets
    $datasetIdValue_s = $datasetIdValue_s + 1;
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  # Fill out the RBA_IOSIGADC_CFG_SIGNAL_LISTS section
  my $codeSignalLists_s = '';
  my $numSignals_s = keys( %{ $ecucConfig_ph->{'SignalNames'} } );

  # Fill out this session only if signals are configured
  if ( $numSignals_s > 0 )
  {
    foreach my $nameDataSet_s ( sort( keys( %{ $ecucConfig_ph->{'DataSetsSignals'} } ) ) )
    {
      # Create an array of descriptors for unique PB data sets, only
      if ( $nameDataSet_s eq $ecucAssList_ph->{$nameDataSet_s} )
      {
        $codeSignalLists_s .= "\n";
        $codeSignalLists_s .= "// Array of descriptors of all signals used in data set \"$nameDataSet_s\"\n";
        $codeSignalLists_s .= "static const rba_IoSigAdc_SignalConfig_tst "
          . $nameDataSet_s
          . "SignalDescs_acst[RBA_IOSIGADC_CFG_NR_SIGNALS] =\n";
        $codeSignalLists_s .= "{\n";
        foreach my $nameSignal_s ( sort( keys( %{ $ecucConfig_ph->{'DataSetsSignals'}->{$nameDataSet_s} } ) ) )
        {
          my $aliasSignal_s = ReplaceAliasSignal( $aliasSignals_ph, $nameSignal_s, $nameDataSet_s );

          my $ecucSignal_ph            = $ecucConfig_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$aliasSignal_s};
          my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigAdc_1ConnectedTo'};

          # Get the Connection Info
          my $ecucSignalConnectedTo_ph = $ecucSignalConnectedTo_pa->[0];
          my $ecucSignalDeviceType_s   = $ecucSignalConnectedTo_ph->{'DeviceType'};
          my $ecucSignalDevicePortIdx_s  = $ecucSignalConnectedTo_ph->{'DevicePortIdx'};
          $ecucSignalDeviceType_s = ucfirst $ecucSignalDeviceType_s;
          my $nameSignalId_s = $aliasSignal_s;
          $nameSignalId_s =~ s/_//g;
          my $nameDataSetAppend_s = $nameDataSet_s;
          $nameDataSetAppend_s =~ s/rba_IoSigAdc_ConfigSet_//g;
          my $ecucDeviceCompName_s = $ecucDevices_ph->{$ecucSignalDeviceType_s}->{'rba_IoSigAdc_DeviceCompName'};

          $codeSignalLists_s .= "    {\n";
          if ($aliasSignal_s ne $nameSignal_s)
          {
             $codeSignalLists_s .= "        // Signal \"$nameSignal_s\" is replaced with its ally Signal \"$aliasSignal_s\" \n";
          }
          else
          {
             $codeSignalLists_s .= "        // Signal \"$aliasSignal_s\"\n";
          }

          if ( $ecucSignalDeviceType_s eq 'MUX' )
          {
            # Get the connected-to information of the Mux unit
            my $muxConnectedTo_s = GetMuxConnectionInfo( $nameAction_s , $nameDataSet_s, $nameSignal_s,
               $ecucConfig_ph->{'DataSetsMuxConf'}{$nameDataSet_s}{'MultiplexerAdc'},
               $ecucSignalDeviceType_s . "_" . $ecucSignalDevicePortIdx_s );
            $muxConnectedTo_s =~ m/([A-Z][A-Za-z0-9]*)_([A-Za-z0-9]+)_([A-Za-z0-9]+)/;

            # Update the device type based on Mux output connection
            $ecucSignalDeviceType_s = $1;
            $ecucDeviceCompName_s = $ecucDevices_ph->{$ecucSignalDeviceType_s}->{'rba_IoSigAdc_DeviceCompName'};
          }
          $codeSignalLists_s .=
            "        " . $ecucDeviceCompName_s . "Conf_" . $ecucDeviceCompName_s . "_SignalAdc_" . $aliasSignal_s . ",\n";

          $codeSignalLists_s .= "        RBA_IOSIGADC_CFG_DEVICE_TYPE_" . uc($ecucSignalDeviceType_s) . ",\n";

          my $routingFactorconf_s = $ecucSignal_ph->{'rba_IoSigAdc_6RoutingFactor'};
          my $quantisationconf_s  = $ecucSignal_ph->{'rba_IoSigAdc_3Quantisation'};
          my $offsetconf_s        = 0;
          my $flagconf_s          = 0;
          my $resolutionconf_s    = $ecucSignal_ph->{'rba_IoSigAdc_4Resolution'};
          my $refVoltageconf_s    =
          int( ( ( $ecucSignal_ph->{'rba_IoSigAdc_7ReferenceVoltage'} ) / 200.0e-6 ) + 0.5 );

          $resolutionconf_s = $1 if ( $resolutionconf_s =~ m/^([0-9]+)/ );

          my $factorQuant_s = int( ( ( 200.0 * 65536 ) / ( $routingFactorconf_s * $quantisationconf_s ) ) + 0.5 );
          if ( $factorQuant_s > 0x7FFFFFFF )
          {
            conf_process::Exit( "ERROR (ADC): The amplification for signal \""
              . $aliasSignal_s
              . "\" is too large.\n"
              . " It should be: [(200 * 65536)/(routing factor * quantization)] <= 0x7FFFFFFF" );
          }
          my $factorTable_s = int( ( ( 1.0 / $routingFactorconf_s ) * 65536.0 ) + 0.5 );
          my $quantTable_s  = int( ( ( 200.0 * 65536.0 ) / $quantisationconf_s ) + 0.5 );
          my $offsetTable_s;
          if ( $offsetconf_s > 0 )
          {
            $offsetTable_s = int( -( ( $offsetconf_s / ( $routingFactorconf_s * $quantisationconf_s * 1.0e-6 ) ) + 0.5 ) );
          }
          else
          {
            $offsetTable_s = int( -( ( $offsetconf_s / ( $routingFactorconf_s * $quantisationconf_s * 1.0e-6 ) ) - 0.5 ) );
          }
          if ( $offsetTable_s > 32767 )
          {
            # overflow
            conf_process::Exit( "ERROR (ADC): The offset for signal \""
              . $aliasSignal_s
              . "\" is out of range.\n"
              . "             The effective offset is configured with "
              . ( $offsetconf_s / $routingFactorconf_s ) . "V\n"
              . "             It should be greater than "
              . ( -$quantisationconf_s * 32767 * 1.0e-6 )
              . "V\n" );
          }
          elsif ( $offsetTable_s < -32768 )
          {
            # underflow
            conf_process::Exit( "ERROR (ADC): The offset for signal \""
              . $aliasSignal_s
              . "\" is out of range.\n"
              . "             The effective offset is configured with "
              . $offsetconf_s / $routingFactorconf_s . "V\n"
              . "             It should be smaller than "
              . ( $quantisationconf_s * 32767 * 1.0e-6 )
              . "V\n" );
          }

          my $qfMultiplication = int ( ( $factorTable_s * $quantTable_s ) / 65536 );

          $codeSignalLists_s .= CreateLine ( 2, $refVoltageconf_s.",", "Reference Voltage" );
          $codeSignalLists_s .= CreateLine ( 2, $qfMultiplication.",", "Multiplication Factor" );
          $codeSignalLists_s .= CreateLine ( 2, $factorTable_s.",", "Routing Factor" );
          $codeSignalLists_s .= CreateLine ( 2, $quantTable_s.",", "Quantisation" );
          $codeSignalLists_s .= CreateLine ( 2, $offsetTable_s.",", "Offset Value" );
          $codeSignalLists_s .= CreateLine ( 2, $flagconf_s.",", "Flags" );
          $codeSignalLists_s .= CreateLine ( 2, $resolutionconf_s, "Resolution" );
          $codeSignalLists_s .= "    },\n";
        }
        $codeSignalLists_s =~ s/,$//;    # Delete last comma
        $codeSignalLists_s .= "};\n";
      }
    }
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CFG_SIGNAL_LISTS\/>/$codeSignalLists_s/;

  # Fill out the RBA_IOSIGADC_PBCFG_DATASETS section
  my $codeDataSets_s = '';
  $codeDataSets_s .= "// Array with all configured postbuild datasets\n";
  $codeDataSets_s .= "const rba_IoSigAdc_PbConfig_tst rba_IoSigAdc_PbConfigTable_ast[RBA_IOSIGADC_NUM_CONFIGSETS] =\n";
  $codeDataSets_s .= "{\n";

  foreach my $nameDataSet_s ( sort( keys( %{$ecucConfig_ph->{'DataSetsSignals'}} ) ) )
  {
    $codeDataSets_s .= "    {\n";
    # Check for existence of signal configuration
    if ( $numSignals_s > 0)
    {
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
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_PBCFG_DATASETS\/>/$codeDataSets_s/;

  # Fill out the RBA_IOSIGADC_CALLBACK_DEFINITIONS section
  my $codeCallBackDef_s;

  if ( $numSignals_s > 0 )
  {
    foreach my $nameDataSet_s ( sort( keys(%{$ecucConfig_ph->{'DataSetsSignals'}}) ) )
    {

      # Get the post build dataset's ID
      my $postBuildCfgID_s = GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );

      # Create function definition for rba_IoSigAdc_<SignalName>_<DatasetID>_ConvFnshd
      foreach my $nameSignal_s ( sort( keys( %{ $ecucConfig_ph->{'DataSetsSignals'}->{$nameDataSet_s} } ) ) )
      {
        my $ecucSignal_ph = $ecucConfig_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$nameSignal_s};
        my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigAdc_1ConnectedTo'};

        # Get the Device type from the connectedTo info
        my $ecucSignalConnectedTo_ph = $ecucSignalConnectedTo_pa->[0];
        my $ecucSignalDeviceType_s   = $ecucSignalConnectedTo_ph->{'DeviceType'};
        $ecucSignalDeviceType_s = ucfirst $ecucSignalDeviceType_s;

        # If Device Type is NULL, skip the definitions for Callback
        if ( $ecucSignalDeviceType_s ne 'NULL' )
        {
          # If R-Port generation is set to true, create a Notification function call via RTE
          if ( $ecucSignal_ph->{'rba_IoSigAdc_NotificationRPortGeneration'} == 1 )
          {
            $codeCallBackDef_s .= "// Callback definition for Signal " . $nameSignal_s . "\n";
            $codeCallBackDef_s .= "void rba_IoSigAdc_" . $nameSignal_s . $postBuildCfgID_s . "_ConvFnshd(void)\n";
            $codeCallBackDef_s .= "{\n";

            # Create a call if C-Function is also present
            if ( exists ($ecucSignal_ph->{'rba_IoSigAdc_2CallbackFunctionName'}) )
            {
              $codeCallBackDef_s .= "    ".$ecucSignal_ph->{'rba_IoSigAdc_2CallbackFunctionName'}."();\n";
            }

            $codeCallBackDef_s .= "    (void) Rte_Call_" . $nameSignal_s . "_NotifyConvFnshd_ConvFnshd();\n";
            $codeCallBackDef_s .= "}\n\n";
          }
          else
          {
            # If only C-function is configured for Notification, create a call in the definition of the function,
            # rba_IoSigAdc_<SignalName>_<DatasetID>_ConvFnshd
            if ( exists ($ecucSignal_ph->{'rba_IoSigAdc_2CallbackFunctionName'}) )
            {
              $codeCallBackDef_s .= "// Callback definition for Signal " . $nameSignal_s . "\n";
              $codeCallBackDef_s .= "void rba_IoSigAdc_" . $nameSignal_s . $postBuildCfgID_s . "_ConvFnshd(void)\n";
              $codeCallBackDef_s .= "{\n";
              $codeCallBackDef_s .= "    ".$ecucSignal_ph->{'rba_IoSigAdc_2CallbackFunctionName'}."();\n";
              $codeCallBackDef_s .= "}\n\n";
            }
          }
        }
      }
    }
  }

  # If R-Port generation is set to true for Background Conversion, create a Notification function call via RTE
  if ( $ecucGeneral_ph->{'rba_IoSigAdc_BackGroundNotificationRPortGen'} == 1 )
  {
    $codeCallBackDef_s .= "// Callback definition for Background Conversion\n";
    $codeCallBackDef_s .= "void rba_IoSigAdc_BackgroundConversion_ConvFnshd(void)\n";
    $codeCallBackDef_s .= "{\n";

    # Create a call if C-Function is also present
    if (exists ($ecucGeneral_ph->{'rba_IoSigAdc_BackGroundCallbackFunctionName'} ) )
    {
       $codeCallBackDef_s .= "    ".$ecucGeneral_ph->{'rba_IoSigAdc_BackGroundCallbackFunctionName'}."();\n";
    }
    $codeCallBackDef_s .= "    (void) Rte_Call_BackgroundConversion_NotifyConvFnshd_ConvFnshd();\n";
    $codeCallBackDef_s .= "}\n\n";
  }
  else
  {
    # If only C-function is configured for Notification, create a call in the definition of the function,
    # rba_IoSigAdc_<SignalName>_<DatasetID>_ConvFnshd
    if (exists ($ecucGeneral_ph->{'rba_IoSigAdc_BackGroundCallbackFunctionName'} ) )
    {
      $codeCallBackDef_s .= "// Callback definition for Background Conversion\n";
      $codeCallBackDef_s .= "void rba_IoSigAdc_BackgroundConversion_ConvFnshd(void)\n";
      $codeCallBackDef_s .= "{\n";
      $codeCallBackDef_s .= "    ".$ecucGeneral_ph->{'rba_IoSigAdc_BackGroundCallbackFunctionName'}."();\n";
      $codeCallBackDef_s .= "}\n\n";
    }
  }

  if ( !defined $codeCallBackDef_s )
  {
    $codeCallBackDef_s .= "// There are no Callback function or R-Port assigned for a Signal";
  }
  $contentsGenFile_s =~ s/<\/RBA_IOSIGADC_CALLBACK_DEFINITIONS\/>\n/$codeCallBackDef_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoSigAdc_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
}

#**********************************************************************************************************************
# Helper methods
#**********************************************************************************************************************

#----------------------------------------------------------------------------------------------------------------------
# GetGeneral: Checks the validity of the general configuration data and stores it in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
#
# Return value:
# Reference to the general configuration information
#----------------------------------------------------------------------------------------------------------------------
sub GetGeneral
{

  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my %result_h;
  my $ReturnError_s = '';

  # Get the ECUC values
  if ( !defined($ecuc_ph) )
  {
    $ReturnError_s .=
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
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoSigAdc_General'};
  if ( !defined($ecucGeneral_ph) )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#   No general section found in ECU configuration parameters!\n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }

  # Validate and store the Background callback function
  my $ecucBackGroundCallbackfunction_ph = $ecucGeneral_ph->{'rba_IoSigAdc_BackGroundCallbackFunctionName'};
  if ( defined($ecucBackGroundCallbackfunction_ph) )
  {
    $result_h{'rba_IoSigAdc_BackGroundCallbackFunctionName'} = $ecucBackGroundCallbackfunction_ph->{'content'};
  }

  # Validate and store Notification R-port generation setting
  my $rba_IoSigAdc_Background_R_PortGen_s = 0;          #default from paramdef
  my $ecucBackGroundRPortGen_ph = $ecucGeneral_ph->{'rba_IoSigAdc_BackGroundNotificationRPortGen'};
  if ( defined($ecucBackGroundRPortGen_ph) )
  {
    $rba_IoSigAdc_Background_R_PortGen_s = conf_process::GetBoolean($ecucBackGroundRPortGen_ph->{'content'});
  }
  $result_h{'rba_IoSigAdc_BackGroundNotificationRPortGen'} = $rba_IoSigAdc_Background_R_PortGen_s;

  # Validate and store rba_IoSigAdc_BackgroundTriggerPeriod
  my $rba_IoSigAdc_BackgroundTriggerPeriod_s = 1000;    #default from paramdef
  my $rba_IoSigAdc_BackgroundTriggerPeriod_ph = $ecucGeneral_ph->{'rba_IoSigAdc_BackGroundTriggerPeriod'};
  if ( defined($rba_IoSigAdc_BackgroundTriggerPeriod_ph) )
  {
    $rba_IoSigAdc_BackgroundTriggerPeriod_s = $rba_IoSigAdc_BackgroundTriggerPeriod_ph->{'content'};
    if( ($rba_IoSigAdc_BackgroundTriggerPeriod_s < 0) || ($rba_IoSigAdc_BackgroundTriggerPeriod_s > 32768) )
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   Background trigger period \"$rba_IoSigAdc_BackgroundTriggerPeriod_s\" is out of range 0-32768 !\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
  }
  $result_h{'rba_IoSigAdc_BackgroundTriggerPeriod'} = $rba_IoSigAdc_BackgroundTriggerPeriod_s;

  #Validate and store rba_IoSigAdc_Timer_Trigger1_Period
  my $rba_IoSigAdc_Timer_Trigger1_Period_s = 100;       #default from paramdef
  my $rba_IoSigAdc_Timer_Trigger1_Period_ph = $ecucGeneral_ph->{'rba_IoSigAdc_Timer_Trigger1_Period'};
  if ( defined($rba_IoSigAdc_Timer_Trigger1_Period_ph) )
  {
    $rba_IoSigAdc_Timer_Trigger1_Period_s = $rba_IoSigAdc_Timer_Trigger1_Period_ph->{'content'};
    if( ($rba_IoSigAdc_Timer_Trigger1_Period_s < 0) || ($rba_IoSigAdc_Timer_Trigger1_Period_s > 32768) )
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   Timer trigger1 period \"$rba_IoSigAdc_Timer_Trigger1_Period_s\" is out of range 0-32768 !\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
  }
  $result_h{'rba_IoSigAdc_Timer_Trigger1_Period'} = $rba_IoSigAdc_Timer_Trigger1_Period_s;

  #Validate and store rba_IoSigAdc_Timer_Trigger2_Period
  my $rba_IoSigAdc_Timer_Trigger2_Period_s = 100;       #default from paramdef
  my $rba_IoSigAdc_Timer_Trigger2_Period_ph = $ecucGeneral_ph->{'rba_IoSigAdc_Timer_Trigger2_Period'};
  if ( defined($rba_IoSigAdc_Timer_Trigger2_Period_ph) )
  {
    $rba_IoSigAdc_Timer_Trigger2_Period_s = $rba_IoSigAdc_Timer_Trigger2_Period_ph->{'content'};
    if( ($rba_IoSigAdc_Timer_Trigger2_Period_s < 0 ) || ($rba_IoSigAdc_Timer_Trigger2_Period_s > 32768) )
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   Timer trigger2 period \"$rba_IoSigAdc_Timer_Trigger2_Period_s\" is out of range 0-32768 !\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
  }
  $result_h{'rba_IoSigAdc_Timer_Trigger2_Period'} = $rba_IoSigAdc_Timer_Trigger2_Period_s;

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoSigAdc_DevErrorDetect'};
  if ( !defined($ecucDevErrorDetect_ph) )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#   General Settings - Development error detection setting not found!\n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }
  $result_h{'rba_IoSigAdc_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );

  # Validate and store the signal request handling switch
  my $ecucRequestHandling_ph = $ecucGeneral_ph->{'rba_IoSigAdc_RequestHandling'};
  if ( !defined($ecucRequestHandling_ph) )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#   General Settings - Signal request handling setting not found! \n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }
  my $ecucRequestHandling_s = $ecucRequestHandling_ph->{'content'};
  if ( ( $ecucRequestHandling_s ne 'Ignore' ) && ( $ecucRequestHandling_s ne 'Strict' ) )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#   General Settings - Signal request handling parameter is invalid!\n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }
  $result_h{'rba_IoSigAdc_RequestHandling'} = $ecucRequestHandling_s;

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoSigAdc_VersionInfoApi'};
  if ( !defined($ecucVersionInfoApi_ph) )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#   General Settings - No version info API setting found!\n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }
  $result_h{'rba_IoSigAdc_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'} );

  # Validate and store the arxml version selection
  my $ecucArxmlVersion_ph = $ecucGeneral_ph->{'rba_IoSigAdc_GenArxmlVersion'};
  my $ecucArxmlVersion_s  = $ecucArxmlVersion_ph->{'content'};
  if ( !defined($ecucArxmlVersion_s) )
  {
    $ecucArxmlVersion_s = 'GEN_ARXML_VERSION_402';
  }
  if ( $ecucArxmlVersion_s ne 'GEN_ARXML_VERSION_402' )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#    General Settings - Invalid setting of the arxml version parameter!\n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }
  $result_h{'rba_IoSigAdc_GenArxmlVersion'} = $ecucArxmlVersion_s;

  # Validate and store the Request Compatibility
  my $ecucRequestCompatibility_ph = $ecucGeneral_ph->{'rba_IoSigAdc_RequestCompatibility'};
  if ( !defined($ecucRequestCompatibility_ph) )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#   General Settings - No Compatibility setting found.!\n" .
    "#   Select 'New' if BC Mcal greater than or equal to 1.12.0;0 is used, else select 'Old' !\n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }
  my $ecucRequestCompatibility_s  = $ecucRequestCompatibility_ph->{'content'};
  if ( ( $ecucRequestCompatibility_s ne 'New' ) && ( $ecucRequestCompatibility_s ne 'Old' ) )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#   General Settings - Invalid entry for Compatibility Setting parameter!\n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }
  $result_h{'rba_IoSigAdc_RequestCompatibility'} = $ecucRequestCompatibility_s;

  # Validate and Store the Trigger Edge selection for Event Trigger 1
  my $rba_IoSigAdc_EventTrig1_TrigEdge_s = 'ADC_HW_TRIG_RISING_EDGE';         #default from paramdef
  my $ecucEventTrig1_TrigEdge_ph         = $ecucGeneral_ph->{'rba_IoSigAdc_Event_Trigger1_TriggerEdge'};
  if ( defined $ecucEventTrig1_TrigEdge_ph )
  {
    my @EventTrig1_TrigEdge_a = $ecucEventTrig1_TrigEdge_ph->{'content'};
    my @EventTrig1_TrigEdge_Val_a = grep {
                 /^ADC_HW_TRIG_BOTH_EDGES\b/
              || /^ADC_HW_TRIG_FALLING_EDGE\b/
              || /^ADC_HW_TRIG_RISING_EDGE\b/
          } @EventTrig1_TrigEdge_a;
    $rba_IoSigAdc_EventTrig1_TrigEdge_s  = $ecucEventTrig1_TrigEdge_ph->{'content'};
    if ( !scalar(@EventTrig1_TrigEdge_Val_a) )
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   General Settings - The Trigger Edge selection \"$rba_IoSigAdc_EventTrig1_TrigEdge_s\" \n".
      "#   for Event Trigger1 is configured with an invalid value!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
  }
  $result_h{'rba_IoSigAdc_EventTrig1_TrigEdge'} = $rba_IoSigAdc_EventTrig1_TrigEdge_s;

  # Validate and Store the Trigger Edge selection for Event Trigger 2
  my $rba_IoSigAdc_EventTrig2_TrigEdge_s = 'ADC_HW_TRIG_RISING_EDGE';         #default from paramdef
  my $ecucEventTrig2_TrigEdge_ph         = $ecucGeneral_ph->{'rba_IoSigAdc_Event_Trigger2_TriggerEdge'};
  if ( defined $ecucEventTrig2_TrigEdge_ph )
  {
    my @EventTrig2_TrigEdge_a = $ecucEventTrig2_TrigEdge_ph->{'content'};
    my @EventTrig2_TrigEdge_Val_a = grep {
                 /^ADC_HW_TRIG_BOTH_EDGES\b/
              || /^ADC_HW_TRIG_FALLING_EDGE\b/
              || /^ADC_HW_TRIG_RISING_EDGE\b/
          } @EventTrig2_TrigEdge_a;
    $rba_IoSigAdc_EventTrig2_TrigEdge_s  = $ecucEventTrig2_TrigEdge_ph->{'content'};
    if ( !scalar(@EventTrig2_TrigEdge_Val_a) )
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   General Settings - The Trigger Edge selection \"$rba_IoSigAdc_EventTrig2_TrigEdge_s\" \n".
      "#   for Event Trigger2 is configured with an invalid value!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
  }
  $result_h{'rba_IoSigAdc_EventTrig2_TrigEdge'} = $rba_IoSigAdc_EventTrig2_TrigEdge_s;

  if ($ReturnError_s)
  {
    conf_process::Exit("$ReturnError_s");
  }
  else
  {
    # Return result
    return %result_h;
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GetMultiplexerRequest: Checks the multiplexer request configuration of the device.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to the (already prepared) general configuration [IN]
#
# Return value:
# Reference to the Multiplexer Request information
#----------------------------------------------------------------------------------------------------------------------
sub GetMultiplexerRequest
{

  # Store supplied information and declare result hash
  my $nameAction_s   = $_[0];
  my $ecuc_ph        = $_[1];
  my $ecucGeneral_ph = $_[2];
  my %result_h;

  my $ReturnError_s = '';

  if ( !defined($ecuc_ph) )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#   No ECU configuration values found!\n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }

  # Get the Request Compatibility Info from General Settings
  my $requestCompatibility_s = $ecucGeneral_ph->{'rba_IoSigAdc_RequestCompatibility'};

  # Multiplexer request is stored in a separate hash in the scripts for backward-compatibility with older Mcal versions.
  if ( $requestCompatibility_s eq 'Old')
  {
    my $ecucMuxdevice_pa = $ecuc_ph->{'rba_IoSigAdc_MultiplexerRequest'};
    if ( defined($ecucMuxdevice_pa) )
    {
      foreach my $muxDevice_ps (@$ecucMuxdevice_pa)
      {

        # Validate device name rba_IoSigAdc_MuxHardwareIndex
        my $muxHardwareindex_s = $muxDevice_ps->{'rba_IoSigAdc_MuxHardwareIndex'}{'content'};
        if ( ( length($muxHardwareindex_s) == 0 ) || ( $muxHardwareindex_s !~ /^(MUX)_([0-9]+)\b/ ) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The Multiplexer device name \"$muxHardwareindex_s\" in Multiplexer request \n".
          "#   contains invalid characters or is empty! It is required for the selected Mcal package. \n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }

        # Validate Multiplexer OutputConnection Info
        my $muxOutputConnected_s = $muxDevice_ps->{'rba_IoSigAdc_MuxOutputConnectedTo'}{'content'};
        if ( length($muxOutputConnected_s) == 0 )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The connected to info \"$muxOutputConnected_s\" of the Multiplexer device \"$muxHardwareindex_s\" in \n".
          "#   Multiplexer request contains invalid characters or is empty! It is required for selected Mcal package. \n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
         }

        # Validate no of Channels of Multiplexer
        my $no_ofChannels_s = $muxDevice_ps->{'rba_IoSigAdc_NumberofSignals'}{'content'};
        $no_ofChannels_s =~ s/mux(\d+)/$1/;
        if ( $no_ofChannels_s != 4 && $no_ofChannels_s != 8 )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   Number of Channels for the Mutliplexer \"$muxHardwareindex_s\" in Multiplexer request is not found!\n".
          "#   It should be 4 or 8 for the selected Mcal package! \n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }

        push ( ( @{ $result_h{'MultiplexerAdc'} } ),
          (
            {
              'rba_IoSigAdc_MuxHardwareIndex'     => { 'content' => $muxHardwareindex_s },
              'rba_IoSigAdc_MuxOutputConnectedTo' => { 'content' => $muxOutputConnected_s },
              'NumberofChannels'                  => { 'content' => $no_ofChannels_s },
            }
          )
        );
      }

      $result_h{'numberofMultiplexer'} = scalar( @{ $result_h{MultiplexerAdc} } );
    }
  }

  if ($ReturnError_s)
  {
    conf_process::Exit("$ReturnError_s");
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
#
# Return value:
# Reference to the registered devices information
#----------------------------------------------------------------------------------------------------------------------
sub GetDevices
{

  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my %result_h;

  my $ReturnError_s = '';

  # Get the ECUC values
  if ( !defined($ecuc_ph) )
  {
    $ReturnError_s .=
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
  my $ecucDevice_pa = $ecuc_ph->{'rba_IoSigAdc_Device'};
  if ( !defined($ecucDevice_pa) )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#   No device information found in ECU configuration parameters!\n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }
  %result_h = GetHashFromKeyedArray( $nameAction_s, $ecucDevice_pa, 'rba_IoSigAdc_Device', 'rba_IoSigAdc_Device__KEY' );
  my $numDevices_s = keys(%result_h);
  if ( $numDevices_s < 1 )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#   At least one device must be defined in the ECU configuration parameterss!\n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }
  foreach my $nameDevice_s ( sort( keys(%result_h) ) )
  {
    my $ecucDevice_ph = $result_h{$nameDevice_s};
    my %resultDevice_h;

    # Validate device short name
    if ( ( length($nameDevice_s) == 0 ) || ( $nameDevice_s =~ /[^A-Za-z0-9_]/ ) )
    {
      $ReturnError_s .=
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
    my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoSigAdc_DeviceCompName'};
    if ( !defined($ecucDeviceCompName_ph) )
    {
      $ReturnError_s .=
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
    if ( ( length($ecucDeviceCompName_s) == 0 ) || ( $ecucDeviceCompName_s =~ /[^A-Za-z0-9_]/ ) )
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   The drive component name for device \"$nameDevice_s\" contains invalid characters or is empty!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    $resultDevice_h{'rba_IoSigAdc_DeviceCompName'} = $ecucDeviceCompName_s;

    # Validate and store device descriptor name
    my $ecucDeviceDescName_ph = $ecucDevice_ph->{'rba_IoSigAdc_DeviceDescName'};
    if ( !defined($ecucDeviceDescName_ph) )
    {
      $ReturnError_s .=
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
    if ( ( length($ecucDeviceDescName_s) == 0 ) || ( $ecucDeviceDescName_s =~ /[^A-Za-z0-9_]/ ) )
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   The descriptor name for device \"$nameDevice_s\" contains invalid characters or is empty!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    $resultDevice_h{'rba_IoSigAdc_DeviceDescName'} = $ecucDeviceDescName_s;

    # Validate and store device header file name
    my $ecucDeviceHeader_ph = $ecucDevice_ph->{'rba_IoSigAdc_DeviceHeader'};
    if ( !defined($ecucDeviceHeader_ph) )
    {
      $ReturnError_s .=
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
    if ( ( length($ecucDeviceHeader_s) == 0 ) || ( $ecucDeviceHeader_s =~ /[^A-Za-z0-9_.]/ ) )
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   The header file name for device \"$nameDevice_s\" contains invalid characters or is empty!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    $resultDevice_h{'rba_IoSigAdc_DeviceHeader'} = $ecucDeviceHeader_s;

    # Validate and Store device Multiplexer support feature (Optional Parameter)
    my $ecucDeviceMuxSupport_ph = $ecucDevice_ph->{'rba_IoSigAdc_DeviceMuxSupport'};
    my $ecucDeviceMuxSupport_s  = 1;   # Default from EcucParamDef
    if ( defined ( $ecucDeviceMuxSupport_ph ) )
    {
      $ecucDeviceMuxSupport_s = conf_process::GetBoolean($ecucDeviceMuxSupport_ph->{'content'});
    }
    $resultDevice_h{'rba_IoSigAdc_DeviceMuxSupport'} = $ecucDeviceMuxSupport_s;

    # Validation of this device is finished
    # -> replace the original device data structure with the simplified structure prepared above
    $result_h{$nameDevice_s} = \%resultDevice_h;
  }

  if ($ReturnError_s)
  {
      conf_process::Exit("$ReturnError_s");
  }
  else
  {
      # Return result
      return %result_h;
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GetConfig: Checks the validity of the Postbuild parameters of Signals/Multiplexers Configuration and stores them
# them in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to (already prepared) general configuration [IN]
# $_[3]: Reference to (already prepared) device information [IN]
#
# Return value:
# Reference to thr postbuild configuration information
#----------------------------------------------------------------------------------------------------------------------
sub GetConfig
{

  # Store supplied information
  my $nameAction_s      = $_[0];
  my $ecuc_ph           = $_[1];
  my $ecucGeneral_ph    = $_[2];
  my $ecucDevices_ph    = $_[3];
  my $ReturnError_s     = '';

  # Get the Request Compatibility Info from General Settings
  my $requestCompatibility_s = $ecucGeneral_ph->{'rba_IoSigAdc_RequestCompatibility'};

  # Get the ECUC values
  if ( !defined($ecuc_ph) )
  {
    $ReturnError_s .=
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
  my $ecucDataSets_pa = $ecuc_ph->{'rba_IoSigAdc_ConfigSet'};
  if ( !defined($ecucDataSets_pa) )
  {
    $ReturnError_s .=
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
  %ecucDataSetsSignals_h =
    GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoSigAdc_ConfigSet', 'rba_IoSigAdc_ConfigSet__KEY' );
  my $numDataSets_s = keys(%ecucDataSetsSignals_h);
  if ( $numDataSets_s < 1 )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#   At least one configuration data set must be defined in the ECU configuration parameters!\n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }
  foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
  {
    # Validate data set short name
    if ( ( length($nameDataSet_s) == 0 ) || ( $nameDataSet_s =~ /[^A-Za-z0-9_]/ ) )
    {
      $ReturnError_s .=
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
    my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoSigAdc_Signal'};
    my %ecucSignals_h  =
      GetHashFromKeyedArray( $nameAction_s, $ecucSignals_pa, 'rba_IoSigAdc_Signal', 'rba_IoSigAdc_Signal__KEY' );
    $ecucDataSetsSignals_h{$nameDataSet_s} = \%ecucSignals_h;
  }

  # Verify that all configuration data sets contain exactly the same set of valid signal names
  my %dataSetsPerSignal_h;
  foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucDataSetsSignals_h{$nameDataSet_s} } ) ) )
    {

      # Validate signal short name
      if ( ( length($nameSignal_s) == 0 ) || ( $nameSignal_s =~ /[^A-Za-z0-9_]/ ) )
      {
        $ReturnError_s .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   The signal name \"$nameSignal_s\" in data set \"$nameDataSet_s\" contains \n".
        "#   invalid characters or is empty!" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
      }

      # To avoid redundant R-Port generation, Check if Signal name is "BackgroundConversion" and abort the build
      if( $nameSignal_s eq 'BackgroundConversion' )
      {
        $ReturnError_s .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   The signal name \"$nameSignal_s\" in dataset \"$nameDataSet_s\" is not allowed. \n".
        "#   \"BackgroundConversion\" is the default R-Port for Background Conversion Notification via RTE !\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
      }

      # Store the data set name which contains this signal
      $dataSetsPerSignal_h{$nameSignal_s} = () unless ( defined( $dataSetsPerSignal_h{$nameSignal_s} ) );
      push ( @{ $dataSetsPerSignal_h{$nameSignal_s} }, $nameDataSet_s );
    }
  }
  foreach my $nameSignal_s ( sort( keys(%dataSetsPerSignal_h) ) )
  {
    if ( @{ $dataSetsPerSignal_h{$nameSignal_s} } != $numDataSets_s )
    {
       $ReturnError_s .=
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
  foreach my $nameSignal_s ( sort( keys(%dataSetsPerSignal_h) ) )
  {

    # The value of the hash element will be filled below with the effective signal name
    # (which is potentially customer-specific)
    $nameSignals_h{$nameSignal_s} = undef;
  }

  # Validate signal requests (moved into separate method to keep this method readable)
  ValidateSignalRequests( $nameAction_s,
                          $ecucGeneral_ph->{'rba_IoSigAdc_RequestHandling'},
                          $ecuc_ph->{'rba_IoSigAdc_SignalRequest'},
                          \%ecucDataSetsSignals_h, \%nameSignals_h, $requestCompatibility_s
                        );

  my %ecucDataSetMuxConf_h;
  my $ecucMuxConf_pa;
  %ecucDataSetMuxConf_h =
    GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoSigAdc_ConfigSet', 'rba_IoSigAdc_ConfigSet__KEY' );
  foreach my $nameDataSet_s ( sort( keys(%ecucDataSetMuxConf_h) ) )
  {
    # Get the External Mux Info of this data set from ECUC values and store them in normalized form
    $ecucMuxConf_pa = $ecucDataSetMuxConf_h{$nameDataSet_s}->{'rba_IoSigAdc_MultiplexerDevice'};
    if ($ecucMuxConf_pa)
    {
      my %ecucMuxConf_h  = GetHashFromKeyedArray( $nameAction_s, $ecucMuxConf_pa,
      'rba_IoSigAdc_MultiplexerDevice', 'rba_IoSigAdc_MultiplexerDevice__KEY' );
      $ecucDataSetMuxConf_h{$nameDataSet_s} = \%ecucMuxConf_h;
    }
  }

  # Verify that all configuration data sets contain exactly the same set of valid Multiplexer Info
  my %dataSetsPerMuxInfo_h;
  if ($ecucMuxConf_pa)
  {
    foreach my $nameDataSet_s ( sort( keys(%ecucDataSetMuxConf_h) ) )
    {
      foreach my $muxName_s ( sort( keys( %{ $ecucDataSetMuxConf_h{$nameDataSet_s} } ) ) )
      {

        # Validate Multiplexer short name
        if ( ( length($muxName_s) == 0 ) || ( $muxName_s =~ /[^A-Za-z0-9_]/ ) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The Multiplexer Configuration \"$muxName_s\" in data set \"$nameDataSet_s\" contains \n".
          "#   invalid characters or is empty!" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }

        # Store the data set name which contains this Mux Info
        $dataSetsPerMuxInfo_h{$muxName_s} = () unless ( defined( $dataSetsPerMuxInfo_h{$muxName_s} ) );
        push ( @{ $dataSetsPerMuxInfo_h{$muxName_s} }, $nameDataSet_s );
      }
    }
    foreach my $muxName_s ( sort( keys(%dataSetsPerMuxInfo_h) ) )
    {
      if ( @{ $dataSetsPerMuxInfo_h{$muxName_s} } != $numDataSets_s )
      {
        $ReturnError_s .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   Multiplexer \"$muxName_s\" is not defined in all data sets!\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
      }
    }

    # Store the Multiplexer names in the corresponding global hash
    my %muxConf_h;
    foreach my $muxName_s ( sort( keys(%dataSetsPerMuxInfo_h) ) )
    {

      # The value of the hash element will be filled below with the effective Multiplexer name
      # (which is potentially customer-specific)
      $muxConf_h{$muxName_s} = undef;
    }

    # Validate External Multiplexer Configuration
    ValidateMuxRequest( $nameAction_s,
                     $ecucGeneral_ph->{'rba_IoSigAdc_RequestHandling'},
                     $ecuc_ph->{'rba_IoSigAdc_MultiplexerRequest'},
                     \%ecucDataSetMuxConf_h, \%muxConf_h
                   );
  }

  # Validate Multiplexer-specific settings
  if ($ecucMuxConf_pa)
  {
    foreach my $nameDataSet_s ( sort( keys(%ecucDataSetMuxConf_h) ) )
    {
      my $noOfMuxDevices_s = 0;
      foreach my $muxConf_s ( sort( keys( %{ $ecucDataSetMuxConf_h{$nameDataSet_s} } ) ) )
      {
        my $ecucMuxConf_ph = $ecucDataSetMuxConf_h{$nameDataSet_s}->{$muxConf_s};
        my %ecucMuxConf_h;

        # Get the Name of the Multiplexer
        my $ecucMuxHardwareindex_s = $ecucMuxConf_ph->{'rba_IoSigAdc_MuxHardwareIndex'}{'content'};
        if ( ( length($ecucMuxHardwareindex_s) == 0 ) || ( $ecucMuxHardwareindex_s !~ /^(MUX)_([0-9]+)\b/ ) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The Multiplexer device name \"$ecucMuxHardwareindex_s\" in dataset \n".
          "#   \"$nameDataSet_s\" contains invalid characters or is empty! \n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
        $ecucMuxConf_h{'rba_IoSigAdc_MuxHardwareIndex'} = $ecucMuxHardwareindex_s;

        # Get the Multiplexer OutputConnected Info
        my $ecucMuxOutputConnected_s = $ecucMuxConf_ph->{'rba_IoSigAdc_MuxOutputConnectedTo'}{'content'};
        if ( length($ecucMuxOutputConnected_s) == 0 )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The connected to info \"$ecucMuxOutputConnected_s\" of the Multiplexer device \n".
          "#   \"$ecucMuxHardwareindex_s\" in dataset \"$nameDataSet_s\" contains invalid characters or is empty! \n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }

        $ecucMuxOutputConnected_s =~ m/([A-Z][A-Za-z0-9]*)_([A-Za-z0-9]+)_([A-Za-z0-9]+)/;

        # Check whether the Mux output connection has a registered device
        if ( !exists ($ecucDevices_ph->{$1}) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The Multiplexer device \"$ecucMuxHardwareindex_s\" in dataset \"$nameDataSet_s\" is connected to \n".
          "#   \"$ecucMuxOutputConnected_s\". The Device type \"$1\" does not exist in the project! \n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
        else
        {
          # Check if the registered device supports Mux Configuration
          my $device_h = $ecucDevices_ph->{$1};
          if ( $device_h->{'rba_IoSigAdc_DeviceMuxSupport'} == 0 )
          {
            my $deviceName_s = $device_h->{'rba_IoSigAdc_DeviceCompName'};

            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Multiplexer device \"$ecucMuxHardwareindex_s\" in dataset \"$nameDataSet_s\" is connected to \n".
            "#   \"$ecucMuxOutputConnected_s\". The registered device \"$deviceName_s\" for the above connection \n".
            "#    does not support MUX configuration \n".
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
        }
        $ecucMuxConf_h{'rba_IoSigAdc_MuxOutputConnectedTo'} = $ecucMuxOutputConnected_s;

        # Get the no of Channels of Multiplexer
        my $ecucNoOfChannels_s = $ecucMuxConf_ph->{'rba_IoSigAdc_NumberofSignals'}{'content'};
        $ecucNoOfChannels_s =~ s/mux(\d+)/$1/;
        if ( $ecucNoOfChannels_s != 4 && $ecucNoOfChannels_s != 8 )
        {
           $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   Multiplexer Channels for \"$ecucMuxHardwareindex_s\" in dataset \n".
          "#   \"$nameDataSet_s\" is not found! It should be 4 or 8! \n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
        $ecucMuxConf_h{'NumberofChannels'} = $ecucNoOfChannels_s;

        # Validation of this Mux Configuration is finished
        # -> replace the original Mux Configuration data structure with the simplified structure prepared above
        $ecucDataSetMuxConf_h{$nameDataSet_s}{'MultiplexerAdc'}->{$muxConf_s} = \%ecucMuxConf_h;

        $noOfMuxDevices_s++;
      }
      $ecucDataSetMuxConf_h{$nameDataSet_s}{'numberofMultiplexer'} = $noOfMuxDevices_s;
    }
  }

  # Validate signal-specific settings (also across data sets where necessary)
  my $isFirstDataSet_s = 1;
  foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
  {
    my $ecucSignalindex_s = 0;
    foreach my $nameSignal_s ( sort( keys( %{ $ecucDataSetsSignals_h{$nameDataSet_s} } ) ) )
    {
      my $ecucSignal_ph = $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s};
      my %ecucSignal_h;

      # Validate and store customer-specific name
      my $ecucSignalCustSpecName_ph = $ecucSignal_ph->{'rba_IoSigAdc_0CustSpecName'};
      if ( !defined($ecucSignalCustSpecName_ph) )
      {

        # No customer-specific name defined in this data set
        # -> verify that no other data set defined a customer specific name for this signal
        if ( defined( $nameSignals_h{$nameSignal_s} ) )
        {
           $ReturnError_s .=
           "#\n" .
           "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
           "#\n" .
           "#   The customer-specific name of signal \"$nameSignal_s\" is missing in data set\n".
           "#   \"$nameDataSet_s\"!\n" .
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
        if ( ( ( length($nameSignalCustSpec_s) < 1 ) || (length($nameSignalCustSpec_s) > 60 ) )
             || !( $nameSignalCustSpec_s =~ /^[A-Za-z_][A-Za-z0-9_]*/ ) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The customer-specific name of signal \"$nameSignal_s\" defined in data set\n".
          "#   \"$nameDataSet_s\" contains invalid characters or is empty!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
        if ( defined( $nameSignals_h{$nameSignal_s} ) )
        {
          # Also defined in the already seen data sets
          # -> verify that it is identical
          if ( $nameSignals_h{$nameSignal_s} cmp $nameSignalCustSpec_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The customer-specific name of signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"\n ".
            "#   is different from the customer-specific name in other data sets!\n" .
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
          if ( !$isFirstDataSet_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The customer-specific name of signal \"$nameSignal_s\" defined in data set \n".
            "#   \"$nameDataSet_s\" is not present in every other data set!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
          $nameSignals_h{$nameSignal_s} = $nameSignalCustSpec_s;
        }
        $ecucSignal_h{'rba_IoSigAdc_0CustSpecName'} = $nameSignalCustSpec_s
      }

      # Validate and store connectors
      my $ecucSignalConnectedTo_ph = $ecucSignal_ph->{'rba_IoSigAdc_1ConnectedTo'};
      if ( !defined($ecucSignalConnectedTo_ph) )
      {
        $ReturnError_s .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   No connection information is available for the signal \"$nameSignal_s\" \n".
        "#   in the dataset \"$nameDataSet_s\" !\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
      }
      else
      {

        # Get the Connection info
        my $ecucSignalConnectedTo_s = $ecucSignalConnectedTo_ph->{'content'};
        $ecucSignalConnectedTo_s =~ m/([A-Z][A-Za-z0-9]*)_([A-Za-z0-9]+)_([A-Za-z0-9]+)/;
        %{$ecucSignalConnectedTo_ph} = (
            'DeviceType'    => $1,                # ADC, NULL, ADC10....
            'DevicePortIdx' => $2,                # B, 1, 2....
            'DevicePin'     => $3                 # 1, 2, AN1, AN2....
          );

        # Get the decoded Connection Info
        my $ecucSignalDeviceType_s    = $ecucSignalConnectedTo_ph->{'DeviceType'};
        my $ecucSignalDevicePortIdx_s = $ecucSignalConnectedTo_ph->{'DevicePortIdx'};
        my $ecucSignalDevicePin_s     = $ecucSignalConnectedTo_ph->{'DevicePin'};

        if ( !exists( $ecucDevices_ph->{$ecucSignalDeviceType_s} ) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The device type \"$ecucSignalDeviceType_s\" configured for signal \"$nameSignal_s\" \n".
          "#   in dataset \"$nameDataSet_s\" does not exist in the project!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }

        # Stores the ConnectedTo Info as a hash containing the Keys
        # DeviceType(ADC/NULL), DevicePortIndex and DevicePin
        $ecucSignal_h{'rba_IoSigAdc_1ConnectedTo'} = [$ecucSignalConnectedTo_ph];

        ############################################################################################################
        # Add the device information of each signal to the array supplied by the configuration framework.
        # The device information is used for the analysis of duplicated postbuild data sets and
        # is extracted from the connector string of each signal.
        ############################################################################################################
        # If the signal is connected to Mux, get the device type of the Mux connection
        if ( $ecucSignalDeviceType_s eq 'MUX' )
        {
          # Get the connected-to information of the Mux unit
          my $muxConnectedTo_s = GetMuxConnectionInfo( $nameAction_s , $nameDataSet_s, $nameSignal_s,
               $ecucDataSetMuxConf_h{$nameDataSet_s}{'MultiplexerAdc'},
               $ecucSignalDeviceType_s . "_" . $ecucSignalDevicePortIdx_s );

          $muxConnectedTo_s =~ m/([A-Z][A-Za-z0-9]*)_([A-Za-z0-9]+)_([A-Za-z0-9]+)/;

          $ecucSignal_ph->{'Device'} = $1;
        }
        else
        {
          $ecucSignal_ph->{'Device'} = $ecucSignalDeviceType_s;
        }
      }

      # Get the trigger source (Optional Parameter)
      my $ecucTriggersource_ph = $ecucSignal_ph->{'rba_IoSigAdc_1TriggerSource'};
      my $ecucTriggersource_s  = "Background";                  # default from paramdef
      if ( defined($ecucTriggersource_ph) )
      {
        my @trigSourceReq_a = $ecucTriggersource_ph->{'content'};
        my @trigSourceVal_a = grep {
               /^ADC_Timer_Trigger1\b/
            || /^ADC_Timer_Trigger2\b/
            || /^ADC_Event_Trigger1\b/
            || /^ADC_Event_Trigger2\b/
            || /^Background\b/
            || /^Software\b/
        } @trigSourceReq_a;
        $ecucTriggersource_s = $ecucTriggersource_ph->{'content'};
        if ( !scalar(@trigSourceVal_a) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The Trigger type \"$ecucTriggersource_s\" of signal \"$nameSignal_s\" in dataset\n".
          "#   \"$nameDataSet_s\" is configured with an invalid value which is undefined for the project!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
      }

      # Exit if Software Trigger is configured for the Signal (If Mcal is not supporting Software Trigger)
      if ($requestCompatibility_s eq 'Old')
      {
        if ($ecucTriggersource_s eq 'Software')
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The Signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" \n".
          "#   is configured with Software Trigger Type. This is not allowed for the selected MCAL package!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
      }
      $ecucSignal_h{'rba_IoSigAdc_1TriggerSource'} = $ecucTriggersource_s;

      # Get the Call back function name (Optional Parameter)
      my $ecuccallbackname_ph = $ecucSignal_ph->{'rba_IoSigAdc_2CallbackFunctionName'};
      my $ecuccallbackname_s;
      if ( defined($ecuccallbackname_ph) )
      {
        $ecuccallbackname_s = $ecuccallbackname_ph->{'content'};
        if ( ( (length($ecuccallbackname_s) < 1) || (length($ecuccallbackname_s) > 64))
                 || !( $ecuccallbackname_s =~ /^[A-Za-z_][A-Za-z0-9_]*/) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The call back function name \"$ecuccallbackname_s\" of Signal \"$nameSignal_s\" \n".
          "#   in dataset \"$nameDataSet_s\" has not followed C function name terminology!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
      }
      $ecucSignal_h{'rba_IoSigAdc_2CallbackFunctionName'} = $ecuccallbackname_s if ( defined($ecuccallbackname_s) );

      # Get the quantisation (Optional Parameter)
      my $ecucquantisation_ph = $ecucSignal_ph->{'rba_IoSigAdc_3Quantisation'};
      my $ecucquantisation_s  = "200";                          # default from paramdef
      if ( defined($ecucquantisation_ph) )
      {
        $ecucquantisation_s = $ecucquantisation_ph->{'content'};
        if( $ecucquantisation_s < 1 )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The Quantisation Value \"$ecucquantisation_s\" of Signal \"$nameSignal_s\" \n".
          "#   in dataset \"$nameDataSet_s\" is negative or zero!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
      }
      $ecucSignal_h{'rba_IoSigAdc_3Quantisation'} = $ecucquantisation_s;

      # Get the resolution (Optional Parameter)
      my $ecucresolution_ph = $ecucSignal_ph->{'rba_IoSigAdc_4Resolution'};
      my $ecucresolution_s  = "res12";                          # default from paramdef
      if ( defined($ecucresolution_ph) )
      {
        $ecucresolution_s = $ecucresolution_ph->{'content'};
        if( ($ecucresolution_s ne 'res8') && ($ecucresolution_s ne 'res10') && ($ecucresolution_s ne 'res12')
             && ($ecucresolution_s ne 'res15') )
          {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The resolution value \"$ecucresolution_s\" of signal \"$nameSignal_s\" \n".
          "#   in dataset \"$nameDataSet_s\" is not equal to the expected values!\n" .
          "#   It should be 15 or 12 or 10 or 8!!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
      }
      $ecucresolution_s =~ s/res(\d+)/$1/;
      $ecucSignal_h{'rba_IoSigAdc_4Resolution'} = $ecucresolution_s;

      # Get the Testmode API (Optional Parameter)
      my $ecuctestmode_ph = $ecucSignal_ph->{'rba_IoSigAdc_5TestModeApi'};
      my $ecuctestmode_s  = "0";                                # default from paramdef
      if ( defined($ecuctestmode_ph) )
      {
        $ecuctestmode_s = conf_process::GetBoolean($ecuctestmode_ph->{'content'});
      }
      $ecucSignal_h{'rba_IoSigAdc_5TestModeApi'} = $ecuctestmode_s;

      # Get the routing factor (Optional Parameter)
      my $ecucroutingfactor_ph = $ecucSignal_ph->{'rba_IoSigAdc_6RoutingFactor'};
      my $ecucroutingfactor_s  = "1";                           # default from paramdef
      if ( defined($ecucroutingfactor_ph) )
      {
        $ecucroutingfactor_s = $ecucroutingfactor_ph->{'content'};
      }
      $ecucSignal_h{'rba_IoSigAdc_6RoutingFactor'} = $ecucroutingfactor_s;

      # Get the reference voltage (Optional Parameter)
      my $ecucreferencevoltage_ph = $ecucSignal_ph->{'rba_IoSigAdc_7ReferenceVoltage'};
      my $ecucreferencevoltage_s  = "5";                        # default from paramdef
      if ( defined($ecucreferencevoltage_ph) )
      {
        $ecucreferencevoltage_s = $ecucreferencevoltage_ph->{'content'};
      }
      $ecucSignal_h{'rba_IoSigAdc_7ReferenceVoltage'} = $ecucreferencevoltage_s;

      # Get Access mode (Optional Parameter)
      my $ecuc_accessmode_ph = $ecucSignal_ph->{'rba_IoSigAdc_8AccessMode'};
      my $ecuc_accessmode_s  = "ADC_RB_ACCESS_MODE_NORMAL";
      if ( defined($ecuc_accessmode_ph) )
      {
        my @accessmode_a = $ecuc_accessmode_ph->{'content'};
        my @accessmodeVal_a = grep {
               /^ADC_RB_ACCESS_MODE_NORMAL\b/
            || /^ADC_RB_ACCESS_MODE_REGISTER\b/
            || /^ADC_RB_ACCESS_MODE_DMA\b/
        } @accessmode_a;
        $ecuc_accessmode_s  = $ecuc_accessmode_ph->{'content'};
        if ( !scalar(@accessmodeVal_a) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The access mode \"$ecuc_accessmode_s\" of Signal \"$nameSignal_s\" \n".
          "#   in dataset \"$nameDataSet_s\" is configured with an invalid value!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
      }
      $ecucSignal_h{'rba_IoSigAdc_8AccessMode'} = $ecuc_accessmode_s;

      # Checking the presence of Call back function for normal mode and crushing the build
      my $ecucSignalDeviceType_s = $ecucSignalConnectedTo_ph->{'DeviceType'};
      if ( $ecucSignalDeviceType_s ne "NULL" )
      {
        if ( $ecuc_accessmode_s ne "ADC_RB_ACCESS_MODE_NORMAL" && defined($ecuccallbackname_ph))
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The Signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" is having \n".
          "#   Call back Function. It is not allowed for DMA access and Direct register access Mode!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
      }

      # Checking if Software Trigger is configured for Direct Register access mode/ Dma mode and Crushing the build
      if ( $ecuc_accessmode_s ne "ADC_RB_ACCESS_MODE_NORMAL" && ( $ecucTriggersource_s eq "Software" ) )
      {
        $ReturnError_s .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   Trigger Source for the Signal \"$nameSignal_s\ in the dataset \"$nameDataSet_s\" is \n".
        "#   \"$ecucTriggersource_s\". Software Trigger will not be supported for \n" .
        "#   Register Access mode and DMA access Mode! \n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
      }

      # Get the DMA Short name and Checking
      if ( $ecuc_accessmode_s eq "ADC_RB_ACCESS_MODE_DMA" )
      {
        my $ecuc_DmaShortName_ph = $ecucSignal_ph->{'rba_IoSigAdc_9DmaShortName'};
        my $ecuc_DmaShortName_s;
        if ( defined($ecuc_DmaShortName_ph) )
        {
          $ecuc_DmaShortName_s = $ecuc_DmaShortName_ph->{'content'};

          # Check if the DMA Shortname is valid according to the naming Convention
          if( !($ecuc_DmaShortName_s =~ m/^rba_Dma_[A-Za-z][A-Za-z0-9_]*\b/) )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" is having \n".
            "#   an unspecified DMA Shortname. It has to start with rba_Dma_[A-Za-z_][A-Za-z0-9_]* !\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
          $ecucSignal_h{'rba_IoSigAdc_9DmaShortName'} = $ecuc_DmaShortName_s;
        }

        # Exit if DMA Short name is not configured for DMA mode
        else
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" \n".
          "#   is not having Dma short name. It is required for \"$ecuc_accessmode_s\" mode.!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
      }

      # Exit if DMA Short name is configured for Normal mode or Direct Register Access Mode
      else
      {
        my $ecuc_DmaShortName_ph = $ecucSignal_ph->{'rba_IoSigAdc_9DmaShortName'};
        if ( defined($ecuc_DmaShortName_ph) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" \n".
          "#   is having Dma short name. It is not allowed for \"$ecuc_accessmode_s\" mode. !\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
      }

      # Validate and store calibration support text string (Optional parameter)
      my $ecucSignalCalibSupport_ph = $ecucSignal_ph->{'rba_IoSigAdc_Calibratable'};
      my $ecucSignalCalibSupport_s = 0; # default value from EcucParamDef
      if (defined($ecucSignalCalibSupport_ph))
      {
        $ecucSignalCalibSupport_s = conf_process::GetBoolean($ecucSignalCalibSupport_ph->{'content'});
      }
      $ecucSignal_h{'rba_IoSigAdc_Calibratable'} = $ecucSignalCalibSupport_s;

      # Validate and store calibration alternate text setting (Optional parameter)
      my $ecucSignalCalibAlterText_ph = $ecucSignal_ph->{'rba_IoSigAdc_CalibAlterText'};
      if (defined($ecucSignalCalibAlterText_ph))
      {
        my $ecucSignalCalibAlterText_s = $ecucSignalCalibAlterText_ph->{'content'};
        $ecucSignal_h{'rba_IoSigAdc_CalibAlterText'} = $ecucSignalCalibAlterText_s;
      }

      # Validate and store Notification R-port generation setting (Optional parameter)
      my $ecucSignal_R_PortGen_ph = $ecucSignal_ph->{'rba_IoSigAdc_NotificationRPortGeneration'};
      my $ecucSignal_R_PortGen_s  = 0; # default value from EcucParamDef
      if (defined($ecucSignal_R_PortGen_ph))
      {
        $ecucSignal_R_PortGen_s = conf_process::GetBoolean($ecucSignal_R_PortGen_ph->{'content'});
      }
      $ecucSignal_h{'rba_IoSigAdc_NotificationRPortGeneration'} = $ecucSignal_R_PortGen_s;

      # Get the Software Short name and Checking
      if ( $ecucTriggersource_s eq "Software" )
      {
        my $ecuc_SwShortName_ph = $ecucSignal_ph->{'rba_IoSigAdc_SoftwareShortName'};
        my $ecuc_SwShortName_s;
        if ( defined($ecuc_SwShortName_ph) )
        {
          $ecuc_SwShortName_s = $ecuc_SwShortName_ph->{'content'};

          # Check if the Software Shortname is valid according to the naming Convention
          if( !( $ecuc_SwShortName_s =~ /^[A-Za-z_][A-Za-z0-9_]*/) )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" \n".
            "#   is having an unspecified Software Shortname!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
          $ecucSignal_h{'rba_IoSigAdc_SoftwareShortName'} = $ecuc_SwShortName_s;
        }

        # If Software Short name is not configured for Software Triggered Signals,
        # Use a Default Short name "Std_Software_Call"
        else
        {
          $ecucSignal_h{'rba_IoSigAdc_SoftwareShortName'} = "Std_Software_Call";
        }
      }

      # Exit if Software Short name is configured for Trigger types other than Software Trigger
      else
      {
        my $ecuc_SwShortName_ph = $ecucSignal_ph->{'rba_IoSigAdc_SoftwareShortName'};
        if ( defined($ecuc_SwShortName_ph) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" \n".
          "#   is having Software short name. It is not allowed for the Trigger Type - \"$ecucTriggersource_s\" ! \n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
         "#\n";
        }
      }

      # Update the unique signal index for both the datasets
      $ecucSignal_h{'rba_IoSigAdc_8UniqueSignalIndex'} = $ecucSignalindex_s;
      $ecucSignalindex_s++;

      # Validation of this signal is finished
      # -> replace the original signal data structure with the simplified structure prepared above
      $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s} = \%ecucSignal_h;
    }
    $isFirstDataSet_s = 0;
  }

  # Store the Existing Customer Specific Names of Signals in a separate Hash
  my %customer_specific_name_h = %nameSignals_h;

  # Set the effective name of each signal which does not have a customer-specific name
  # to the signal (short) name for easier handling
  my %nameSignalsId_h;
  my $nameSignalsId_s=0;
  foreach my $nameSignal_s ( sort( keys(%nameSignals_h) ) )
  {
    $nameSignalsId_h{$nameSignal_s} = $nameSignalsId_s++;
    if ( !defined( $nameSignals_h{$nameSignal_s} ) )
    {
      $nameSignals_h{$nameSignal_s} = $nameSignal_s;
    }
  }

  # Create and return result hash
  my %result_h = (
    'DataSetsSignals'        => \%ecucDataSetsSignals_h,
    'DataSetsMuxConf'        => \%ecucDataSetMuxConf_h,
    'SignalNames'            => \%nameSignals_h,
    'customer_specific_name' => \%customer_specific_name_h,
    'SignalId'               => \%nameSignalsId_h,
  );

  if ($ReturnError_s)
  {
    conf_process::Exit("$ReturnError_s");
  }
  else
  {
    # Return result
    return %result_h;
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GetSignalRequest: Checks the validity of the configured signals and stores them in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (complete) configuration hash [IN]
# $_[2]: Reference to the (already prepared) general configuration [IN]
#
# Return value
# Reference to the signal request configuration information
#----------------------------------------------------------------------------------------------------------------------
sub GetSignalRequest
{

  # Store supplied information and declare result Hash
  my $nameAction_s   = $_[0];
  my $ecuc_ph        = $_[1];
  my $ecucGeneral_ph = $_[2];
  my %result_h;

  my $ReturnError_s  = '';

  # Get the ECUC values
  if ( !defined($ecuc_ph) )
  {
    $ReturnError_s .=
    "#\n" .
    "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
    "#\n" .
    "#   No ECU configuration values found!\n" .
    "#\n" .
    "#   configuration file: FileRef\n" .
    "#   module description: Module\n" .
    "#\n";
  }

  # Get the Request Compatibility Info from General Settings
  my $requestCompatibility_s = $ecucGeneral_ph->{'rba_IoSigAdc_RequestCompatibility'};

  # Get device information from ECUC values and store them in normalized form
  my $ecucSignalsRequest_pa = $ecuc_ph->{'rba_IoSigAdc_SignalRequest'};

  %result_h =
    GetHashFromKeyedArray( $nameAction_s, $ecucSignalsRequest_pa, 'rba_IoSigAdc_SignalRequest',
    'rba_IoSigAdc_SignalRequest__KEY' );
  my $numSignal_s = keys(%result_h);

  my $ecucSignalindex_s = 0;
  foreach my $nameSignal_s ( sort( keys(%result_h) ) )
  {
    my $ecucSignal_ph = $result_h{$nameSignal_s};
    my %resultDevice_h;

    # Validate channel short name
    if ( ( length($nameSignal_s) == 0 ) || ( $nameSignal_s =~ /[^A-Za-z0-9_]/ ) )
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   The Signal name \"$nameSignal_s\" in Signal Request contains invalid characters or is empty!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }

    # Validate and store signal request configuration parameters
    # Get the trigger source
    my $ecucTriggersource_ph = $ecucSignal_ph->{'rba_IoSigAdc_1TriggerSource'};
    my $ecucTriggersource_s  = "Background";                      # default from paramdef

    $ecucTriggersource_s = $ecucTriggersource_ph->{'content'} if ( defined($ecucTriggersource_ph) );

    # Exit if Software Trigger is configured for the Signal (If Mcal is not supporting Software Trigger)
    if ($requestCompatibility_s eq 'Old')
    {
      if ($ecucTriggersource_s eq 'Software')
      {
                $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   The Signal \"$nameSignal_s\" in Signal Request is configured with Software Trigger Type. \n" .
      "#   This is not allowed for the selected MCAL package!\n" .
            "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
      }
    }
    $resultDevice_h{'rba_IoSigAdc_1TriggerSource'} = $ecucTriggersource_s;

    # Get the Call back function name
    my $ecuccallbackname_ph = $ecucSignal_ph->{'rba_IoSigAdc_2CallbackFunctionName'};
    my $ecuccallbackname_s = $ecuccallbackname_ph->{'content'} if ( defined($ecuccallbackname_ph) );
    $resultDevice_h{'rba_IoSigAdc_2CallbackFunctionName'} = $ecuccallbackname_s if ( defined($ecuccallbackname_s) );

    # Get the quantisation
    my $ecucquantisation_ph = $ecucSignal_ph->{'rba_IoSigAdc_3Quantisation'};
    my $ecucquantisation_s  = "200";                              # default from paramdef
    $ecucquantisation_s = $ecucquantisation_ph->{'content'} if ( defined($ecucquantisation_ph) );
    $resultDevice_h{'rba_IoSigAdc_3Quantisation'} = $ecucquantisation_s;

    # Get the resolution
    my $ecucresolution_ph = $ecucSignal_ph->{'rba_IoSigAdc_4Resolution'};
    my $ecucresolution_s  = "12";                                 # default from paramdef
    $ecucresolution_s = $ecucresolution_ph->{'content'} if ( defined($ecucresolution_ph) );

    $ecucresolution_s =~ s/res(\d+)/$1/;

    $resultDevice_h{'rba_IoSigAdc_4Resolution'} = $ecucresolution_s;

    # Get the Testmode API
    my $ecuctestmode_ph = $ecucSignal_ph->{'rba_IoSigAdc_5TestModeApi'};
    my $ecuctestmode_s  = "0";                                    # default from paramdef
    $ecuctestmode_s = $ecuctestmode_ph->{'content'} if ( defined($ecuctestmode_ph) );
    $resultDevice_h{'rba_IoSigAdc_5TestModeApi'} = $ecuctestmode_s;

    # Get the routing factor
    my $ecucroutingfactor_ph = $ecucSignal_ph->{'rba_IoSigAdc_6RoutingFactor'};
    my $ecucroutingfactor_s  = "1";                               # default from paramdef
    $ecucroutingfactor_s = $ecucroutingfactor_ph->{'content'} if ( defined($ecucroutingfactor_ph) );
    $resultDevice_h{'rba_IoSigAdc_6RoutingFactor'} = $ecucroutingfactor_s;

    # Get the reference voltage
    my $ecucreferencevoltage_ph = $ecucSignal_ph->{'rba_IoSigAdc_7ReferenceVoltage'};
    my $ecucreferencevoltage_s  = "5";                            # default from paramdef
    $ecucreferencevoltage_s = $ecucreferencevoltage_ph->{'content'} if ( defined($ecucreferencevoltage_ph) );
    $resultDevice_h{'rba_IoSigAdc_7ReferenceVoltage'} = $ecucreferencevoltage_s;

    # Get Access mode
    my $ecuc_accessmode_ph = $ecucSignal_ph->{'rba_IoSigAdc_8AccessMode'};
    my $ecuc_accessmode_s  = "ADC_RB_ACCESS_MODE_NORMAL";         # default from paramdef
    $ecuc_accessmode_s = $ecuc_accessmode_ph->{'content'} if ( defined($ecuc_accessmode_ph) );
    $resultDevice_h{'rba_IoSigAdc_8AccessMode'} = $ecuc_accessmode_s;

    # Checking the presence of Call back funtion for normal mode and crushing the build
    my $ecucDataSets_pa = $ecuc_ph->{'rba_IoSigAdc_ConfigSet'};
    my %ecucDataSetsSignals_h;
    %ecucDataSetsSignals_h =
    GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoSigAdc_ConfigSet', 'rba_IoSigAdc_ConfigSet__KEY');
    foreach my $nameDataSet_s ( sort( keys(%ecucDataSetsSignals_h) ) )
    {
        my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoSigAdc_Signal'};
        my %ecucSignals_h  =
            GetHashFromKeyedArray( $nameAction_s, $ecucSignals_pa, 'rba_IoSigAdc_Signal', 'rba_IoSigAdc_Signal__KEY');
        $ecucDataSetsSignals_h{$nameDataSet_s} = \%ecucSignals_h;
        my $ecucSignalcmp_ph = $ecucDataSetsSignals_h{$nameDataSet_s}->{$nameSignal_s};
        my $ecucSignalConnectedTo_s = $ecucSignalcmp_ph->{'rba_IoSigAdc_1ConnectedTo'};
        $ecucSignalConnectedTo_s =~ m/([A-Z][A-Za-z0-9]*)_([A-Za-z0-9]+)_([A-Za-z0-9]+)/;

        if ( $1 ne "NULL" )
        {
            if ( $ecuc_accessmode_s ne "ADC_RB_ACCESS_MODE_NORMAL" && defined($ecuccallbackname_ph))
            {
              $ReturnError_s .=
             "#\n" .
             "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
             "#\n" .
             "#   The Signal \"$nameSignal_s\" in Signal Request is having \n".
             "#   Call back Function. It is not allowed for DMA access and Direct register access Mode!\n" .
             "#\n" .
             "#   configuration file: FileRef\n" .
             "#   module description: Module\n" .
             "#\n";
            }
        }
    }

    # Checking if Software Trigger is configured for Direct Register mode/ DMA mode and Crushing the build
    if ( $ecuc_accessmode_s ne "ADC_RB_ACCESS_MODE_NORMAL" && ( $ecucTriggersource_s eq "Software" ) )
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   Trigger Source for the Signal \"$nameSignal_s\ in the Signal Request is \n".
      "#   \"$ecucTriggersource_s\". Software Trigger will not be supported for \n" .
      "#   Direct Register access Mode and DMA access Mode! \n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }

    # Get the DMA Short name and Checking
    if ( $ecuc_accessmode_s eq "ADC_RB_ACCESS_MODE_DMA" )
    {
      my $ecuc_DmaShortName_ph = $ecucSignal_ph->{'rba_IoSigAdc_9DmaShortName'};
      my $ecuc_DmaShortName_s;
      if ( defined($ecuc_DmaShortName_ph) )
      {
        $ecuc_DmaShortName_s = $ecuc_DmaShortName_ph->{'content'} if ( defined($ecuc_DmaShortName_ph) );
        $resultDevice_h{'rba_IoSigAdc_9DmaShortName'} = $ecuc_DmaShortName_s;
      }

      # Exit if DMA Short name is not configured for DMA mode
      else
      {
        $ReturnError_s .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   The signalrequest of Signal \"$nameSignal_s\" is not having DMA short name. \n".
        "#   It is required for \"$ecuc_accessmode_s\" mode.!\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
        conf_process::Exit( "ERROR ($nameAction_s): The signal request of \"$nameSignal_s\" is not having "
            . "Dma short name. \n It is required for $ecuc_accessmode_s mode. !" );
      }
    }

    # Exit if DMA Short name is configured for Normal mode or Direct Register Access Mode
    else
    {
        my $ecuc_DmaShortName_ph = $ecucSignal_ph->{'rba_IoSigAdc_9DmaShortName'};
        if ( defined($ecuc_DmaShortName_ph) )
        {
           $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The signal request of \"$nameSignal_s\" is having Dma short name. \n".
          "#   It is not allowed for \"$ecuc_accessmode_s\" mode.!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
    }

    # Update the unique signal index for both the datasets
    $resultDevice_h{'rba_IoSigAdc_8UniqueSignalIndex'} = $ecucSignalindex_s;
    $ecucSignalindex_s++;

    # Validation of this channel is finished
    # -> replace the original device data structure with the simplified structure prepared above
    $result_h{$nameSignal_s} = \%resultDevice_h;
  }

  if ($ReturnError_s)
  {
    conf_process::Exit("$ReturnError_s");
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
# $_[5]: Request Compatibility info from general Settings [IN]
#
# Return value:
# None
#----------------------------------------------------------------------------------------------------------------------
sub ValidateSignalRequests
{
  # Store supplied information
  my $nameAction_s            = $_[0];
  my $ecucValidationMode_s    = $_[1];
  my $ecucSignalRequests_pa   = $_[2];
  my $ecucDataSetsSignals_ph  = $_[3];
  my $nameSignals_ph          = $_[4];
  my $ecucReqCompatibility_s  = $_[5];
  my $ReturnError_s           = '';

  # Do the validation based on the configured validation mode
  if ( $ecucValidationMode_s eq 'Ignore' )
  {
    # Signal requests shall be ignored completely
    # -> do nothing
  }
  elsif ( $ecucValidationMode_s eq 'Strict' )
  {

    # Strict request handling enabled, this means:
    # - each requested signal must be configured in the data sets
    # - each signal configured in the data sets must be requested
    # - all signal properties specified in the request must be configured
    #   identically to this specification in all data sets

    my $numSignals_s = keys( %{$nameSignals_ph} );
    if ( !defined($ecucSignalRequests_pa) && ( $numSignals_s > 0 ) )
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No signal requests found in ECU configuration parameters!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    my %ecucSignalRequests_h =
      GetHashFromKeyedArray( $nameAction_s, $ecucSignalRequests_pa, 'rba_IoSigAdc_SignalRequest',
      'rba_IoSigAdc_SignalRequest__KEY' );
    foreach my $nameSignal_s ( sort( keys(%ecucSignalRequests_h) ) )
    {

      # Verify that each requested signal is configured in the data sets
      if ( !exists( $nameSignals_ph->{$nameSignal_s} ) )
      {
        $ReturnError_s .=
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
    foreach my $nameSignal_s ( sort( keys( %{$nameSignals_ph} ) ) )
    {

      # Verify that each configured signal is also requested
      if ( !exists( $ecucSignalRequests_h{$nameSignal_s} ) )
      {
        $ReturnError_s .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   Signal \"$nameSignal_s\" is configured in the data sets but there is no corresponding signal request!\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
      }
    }
    foreach my $nameSignal_s ( sort( keys(%ecucSignalRequests_h) ) )
    {

      # Verify that all requested signal properties are validating over here.
      my $ecucSignalrequest_ph = $ecucSignalRequests_h{$nameSignal_s};

      # Validate the trigger source.
      my $trigSourceReq_ph = $ecucSignalrequest_ph->{'rba_IoSigAdc_1TriggerSource'};
      my $trigSourceReq_s;
      if ( defined($trigSourceReq_ph) )
      {
        my @trigSourceReq_a = $trigSourceReq_ph->{'content'};
        my @trigSourceVal_a = grep {
               /^ADC_Timer_Trigger1\b/
            || /^ADC_Timer_Trigger2\b/
            || /^ADC_Event_Trigger1\b/
            || /^ADC_Event_Trigger2\b/
            || /^Background\b/
            || /^Software\b/
        } @trigSourceReq_a;
        $trigSourceReq_s = $trigSourceReq_ph->{'content'};
        if ( !scalar(@trigSourceVal_a) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The Trigger type \"$trigSourceReq_s\" of signal \"$nameSignal_s\" in Signal Request\n".
          "#   is configured with an invalid value which is undefined for the project!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }

        # Exit if Software Trigger is configured for the Signal (If Mcal is not supporting Software Trigger)
        if ($ecucReqCompatibility_s eq 'Old')
        {
          if ($trigSourceReq_s eq 'Software')
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Signal Request of the Signal \"$nameSignal_s\" is configured \n".
            "#   with Software Trigger Type. This is not allowed for the selected MCAL package!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
        }

        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsSignals_ph}) ) )
        {
          my $ecucTrigSource_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                         ->{$nameSignal_s}
                                                         ->{'rba_IoSigAdc_1TriggerSource'};
          my $ecucTrigSource_s  = "Background";                   # default from Paramdef
          if ( defined($ecucTrigSource_ph) )
          {
            $ecucTrigSource_s = $ecucTrigSource_ph->{'content'};
          }
          if ( $ecucTrigSource_s ne $trigSourceReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Trigger type of signal \"$nameSignal_s\" has been configured as \"$ecucTrigSource_s\"\n".
            "#   in data set \"$nameDataSet_s\" but has been requested to be \"$trigSourceReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate the Callback Function name.
      my $callBacknameReq_ph = $ecucSignalrequest_ph->{'rba_IoSigAdc_2CallbackFunctionName'};
      if ( defined($callBacknameReq_ph) )
      {
        my $callBacknameReq_s = $callBacknameReq_ph->{'content'};
        if ( ( (length($callBacknameReq_s) < 1) || (length($callBacknameReq_s) > 64))
                   || !( $callBacknameReq_s =~ /^[A-Za-z_][A-Za-z0-9_]*/) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The call back function name in Signal request of the signal \n" .
          "#   \"$nameSignal_s\" \n has not followed C function name terminology!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }

        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsSignals_ph}) ) )
        {
          my $ecucCallBackName_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                           ->{$nameSignal_s}
                                                           ->{'rba_IoSigAdc_2CallbackFunctionName'};
          if ( !defined($ecucCallBackName_ph) )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#    Callback information for signal \"$nameSignal_s\" is requested \n \n" .
            "#    but not configured in data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
          my $ecucCallBackName_s = $ecucCallBackName_ph->{'content'};
          if ( $ecucCallBackName_s ne $callBacknameReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Callback function name of signal \"$nameSignal_s\" has been configured as \"$ecucCallBackName_s\"\n".
            "#   in data set \"$nameDataSet_s\" but has been requested to be \"$callBacknameReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate the Quantization.
      my $quantisationReq_ph = $ecucSignalrequest_ph->{'rba_IoSigAdc_3Quantisation'};
      if ( defined($quantisationReq_ph) )
      {
        my $quantisationReq_s = $quantisationReq_ph->{'content'};
        if( $quantisationReq_s < 1 )
        {
           $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The Quantisation Value \"$quantisationReq_s\" of Signal \"$nameSignal_s\" \n".
          "#   in Signal Request is negative or zero!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }

        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsSignals_ph}) ) )
        {
          my $ecucQuantisation_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                           ->{$nameSignal_s}
                                                           ->{'rba_IoSigAdc_3Quantisation'};
          my $ecucQuantisation_s = "200";                         # default from Paramdef
          if ( defined($ecucQuantisation_ph) )
          {
            $ecucQuantisation_s = $ecucQuantisation_ph->{'content'};
          }
          if ( $ecucQuantisation_s ne $quantisationReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Quantisation of signal \"$nameSignal_s\" has been configured as \"$ecucQuantisation_s\"\n".
            "#   in data set \"$nameDataSet_s\" but has been requested to be \"$quantisationReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate the Resolution.
      my $resolutionReq_ph = $ecucSignalrequest_ph->{'rba_IoSigAdc_4Resolution'};
      if ( defined($resolutionReq_ph) )
      {
        my $resolutionReq_s = $resolutionReq_ph->{'content'};
        if( ($resolutionReq_s ne 'res8') && ($resolutionReq_s ne 'res10') && ($resolutionReq_s ne 'res12')
             && ($resolutionReq_s ne 'res15') )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The resolution value \"$resolutionReq_s\" of signal \"$nameSignal_s\" \n".
          "#   in Signal Request is not equal to the expected values!\n" .
          "#   It should be 15 or 12 or 10 or 8!!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }

        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsSignals_ph}) ) )
        {
          my $ecucResolution_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                         ->{$nameSignal_s}
                                                         ->{'rba_IoSigAdc_4Resolution'};
          my $ecucResolution_s = 'res12';                         # default from Paramdef
          if ( defined($ecucResolution_ph) )
          {
            $ecucResolution_s = $ecucResolution_ph->{'content'};
          }
          if ( $ecucResolution_s ne $resolutionReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Resolution of signal \"$nameSignal_s\" has been configured as \"$ecucResolution_s\"\n".
            "#   in data set \"$nameDataSet_s\" but has been requested to be \"$resolutionReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate the Testmode API
      my $testmodeReq_ph = $ecucSignalrequest_ph->{'rba_IoSigAdc_5TestModeApi'};
      if ( defined($testmodeReq_ph) )
      {
        my $testmodeReq_s = conf_process::GetBoolean($testmodeReq_ph->{'content'});

        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsSignals_ph}) ) )
        {
          my $ecucTestMode_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                       ->{$nameSignal_s}
                                                       ->{'rba_IoSigAdc_5TestModeApi'};
          my $ecucTestMode_s = "0";                               # default from paramdef
          if ( defined($ecucTestMode_ph) )
          {
            $ecucTestMode_s = conf_process::GetBoolean($ecucTestMode_ph->{'content'});
          }
          if ( $ecucTestMode_s != $testmodeReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Test Mode of signal \"$nameSignal_s\" has been configured as \"$ecucTestMode_s\"\n".
            "#   in data set \"$nameDataSet_s\" but has been requested to be \"$testmodeReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate the Routing factor
      my $routingFactorReq_ph = $ecucSignalrequest_ph->{'rba_IoSigAdc_6RoutingFactor'};
      if ( defined($routingFactorReq_ph) )
      {
        my $routingFactorReq_s = $routingFactorReq_ph->{'content'};

        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsSignals_ph}) ) )
        {
          my $ecucRoutingFactor_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                            ->{$nameSignal_s}
                                                            ->{'rba_IoSigAdc_6RoutingFactor'};
          my $ecucRoutingFactor_s = "1";                          # default from paramdef
          if ( defined($ecucRoutingFactor_ph) )
          {
            $ecucRoutingFactor_s = $ecucRoutingFactor_ph->{'content'};
          }
          if ( $ecucRoutingFactor_s ne $routingFactorReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Routing Factor of signal \"$nameSignal_s\" has been configured as \"$ecucRoutingFactor_s\"\n".
            "#   in data set \"$nameDataSet_s\" but has been requested to be \"$routingFactorReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate the Reference voltage
      my $referenceVoltageReq_ph = $ecucSignalrequest_ph->{'rba_IoSigAdc_7ReferenceVoltage'};
      if ( defined($referenceVoltageReq_ph) )
      {
        my $referenceVoltageReq_s = $referenceVoltageReq_ph->{'content'};

        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsSignals_ph}) ) )
        {
          my $ecucReferenceVoltage_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                               ->{$nameSignal_s}
                                                               ->{'rba_IoSigAdc_7ReferenceVoltage'};
          my $ecucReferenceVoltage_s = "5";                       # default from paramdef
          if ( defined($ecucReferenceVoltage_ph) )
          {
            $ecucReferenceVoltage_s = $ecucReferenceVoltage_ph->{'content'};
          }
          if ( $ecucReferenceVoltage_s ne $referenceVoltageReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Reference Voltage of signal \"$nameSignal_s\" has been configured as \"$ecucReferenceVoltage_s\"\n".
            "#   in data set \"$nameDataSet_s\" but has been requested to be \"$referenceVoltageReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate the Access Mode
      my $accessModeReq_ph = $ecucSignalrequest_ph->{'rba_IoSigAdc_8AccessMode'};
      my $accessModeReq_s;
      if ( defined($accessModeReq_ph) )
      {
         my @accessmode_a = $accessModeReq_ph->{'content'};
         my @accessmodeVal_a = grep {
               /^ADC_RB_ACCESS_MODE_NORMAL\b/
            || /^ADC_RB_ACCESS_MODE_REGISTER\b/
            || /^ADC_RB_ACCESS_MODE_DMA\b/
         } @accessmode_a;
         $accessModeReq_s  = $accessModeReq_ph->{'content'};
         if ( !scalar(@accessmodeVal_a) )
         {
           $ReturnError_s .=
           "#\n" .
           "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
           "#\n" .
           "#   The access mode \"$accessModeReq_s\" of Signal \"$nameSignal_s\" \n".
           "#   in Signal Request is configured with an invalid value!\n" .
           "#\n" .
           "#   configuration file: FileRef\n" .
           "#   module description: Module\n" .
           "#\n";
         }

        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsSignals_ph}) ) )
        {
          my $ecucAccessMode_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                         ->{$nameSignal_s}
                                                         ->{'rba_IoSigAdc_8AccessMode'};
          my $ecucAccessMode_s = "ADC_RB_ACCESS_MODE_NORMAL";     # default from paramdef
          if ( defined($ecucAccessMode_ph) )
          {
            $ecucAccessMode_s = $ecucAccessMode_ph->{'content'};
          }
          if ( $ecucAccessMode_s ne $accessModeReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Access Mode of signal \"$nameSignal_s\" has been configured as \"$ecucAccessMode_s\"\n".
            "#   in data set \"$nameDataSet_s\" but has been requested to be \"$accessModeReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate the DMA Short Name
      my $dmaShortNameReq_s;
      my $dmaShortNameReq_ph = $ecucSignalrequest_ph->{'rba_IoSigAdc_9DmaShortName'};
      if ( defined($dmaShortNameReq_ph) )
      {
        $dmaShortNameReq_s = $dmaShortNameReq_ph->{'content'};

        # Check if the DMA Shortname is valid according to the naming Convention
        if( !($dmaShortNameReq_s =~ m/^rba_Dma_[A-Za-z][A-Za-z0-9_]*\b/) )
        {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The signal \"$nameSignal_s\" in Signal Request is having \n".
            "#   an unspecified DMA Shortname. It has to start with rba_Dma_[A-Za-z_][A-Za-z0-9_]* !\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
        }

        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsSignals_ph}) ) )
        {
          my $ecucDmaShortName_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                           ->{$nameSignal_s}
                                                           ->{'rba_IoSigAdc_9DmaShortName'};
          my $ecucDmaShortName_s;
          if ( defined($ecucDmaShortName_ph) )
          {
            $ecucDmaShortName_s = $ecucDmaShortName_ph->{'content'};
          }
          if ( $ecucDmaShortName_s ne $dmaShortNameReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The DMA Short Name of signal \"$nameSignal_s\" has been configured as \"$ecucDmaShortName_s\"\n".
            "#   in data set \"$nameDataSet_s\" but has been requested to be \"$dmaShortNameReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate the Software Short Name
      my $swShortNameReq_ph = $ecucSignalrequest_ph->{'rba_IoSigAdc_SoftwareShortName'};
      if ( defined($swShortNameReq_ph) )
      {
        my $swShortNameReq_s = $swShortNameReq_ph->{'content'};
        if ( ( (length($swShortNameReq_s) < 1) || (length($swShortNameReq_s) > 32))
                   || !( $swShortNameReq_s =~ /^[A-Za-z_][A-Za-z0-9_]*/) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The signal \"$nameSignal_s\" in Signal Request \n".
          "#   is having an unspecified Software Shortname!\n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }

        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsSignals_ph}) ) )
        {
          my $ecucSwShortName_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}
                                                          ->{$nameSignal_s}
                                                          ->{'rba_IoSigAdc_SoftwareShortName'};
          if ( !defined($ecucSwShortName_ph) )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Software Shortname of signal \"$nameSignal_s\" is requested \n".
            "#   but not configured in data set \"$nameDataSet_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
          my $ecucSwShortName_s = $ecucSwShortName_ph->{'content'};
          if ( $ecucSwShortName_s ne $swShortNameReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   Software Shortname of signal \"$nameSignal_s\" has been configured as \"$ecucSwShortName_s\"\n".
            "#   in data set \"$nameDataSet_s\" but has been requested to be \"$swShortNameReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }
    }
    if ($ReturnError_s)
    {
      conf_process::Exit("$ReturnError_s");
    }
  }

  else
  {
    # Unexpected request validation mode
    conf_process::Exit(
      "ERROR ($nameAction_s): The signal request validation mode \"$ecucValidationMode_s\" is not supported!");
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ValidateMuxRequest: Validates Multiplexer requests against Multiplexer configurations in each dataset
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Validation mode [IN]
# $_[2]: Reference to an array of Multiplexer requests (in the format delivered by conf_process::Pop) [IN]
# $_[3]: Reference to a hash of data sets containing hashes of Multiplexer Configuration (but everything below
#        is expected to be in the format delivered by conf_process::Pop) [IN]
# $_[4]: Reference to a hash where the keys are the names of all configured Multiplexers [IN]
#
# Return value:
# None
#----------------------------------------------------------------------------------------------------------------------
sub ValidateMuxRequest
{
  # Store supplied information
  my $nameAction_s           = $_[0];
  my $ecucValidationMode_s   = $_[1];
  my $ecucMuxConf_pa         = $_[2];
  my $ecucDataSetsMuxConf_ph = $_[3];
  my $muxNames_ph            = $_[4];

  my $ReturnError_s          = '';

  # Do the validation based on the configured validation mode
  if ( $ecucValidationMode_s eq 'Ignore' )
  {
    # Signal requests shall be ignored completely
    # -> do nothing
  }
  elsif ( $ecucValidationMode_s eq 'Strict' )
  {

    # Strict Request handling enabled, this means:
    # - each requested Multiplexer must be configured in the data sets
    # - each Multiplexer configured in the data sets must be requested
    # - all Multiplexer properties specified in the request must be configured
    #   identically to this specification in all data sets
    if ( !defined($ecucMuxConf_pa) )
    {
      $ReturnError_s .=
      "#\n" .
      "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
      "#\n" .
      "#   No Multiplexer requests found in ECU configuration parameters!\n" .
      "#\n" .
      "#   configuration file: FileRef\n" .
      "#   module description: Module\n" .
      "#\n";
    }
    my %ecucMuxRequest_h =
      GetHashFromKeyedArray( $nameAction_s, $ecucMuxConf_pa, 'rba_IoSigAdc_MultiplexerRequest',
      'rba_IoSigAdc_MultiplexerRequest__KEY' );
    foreach my $muxName_s ( sort( keys(%ecucMuxRequest_h) ) )
    {

      # Verify that each requested Multiplexer is configured in the data sets
      if ( !exists( $muxNames_ph->{$muxName_s} ) )
      {
        $ReturnError_s .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   Multiplexer \"$muxName_s\" has been requested but is not configured in the data sets!\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
      }
    }
    foreach my $muxName_s ( sort( keys( %{$muxNames_ph} ) ) )
    {

      # Verify that each configured Multiplexer is also requested
      if ( !exists( $ecucMuxRequest_h{$muxName_s} ) )
      {
         $ReturnError_s .=
        "#\n" .
        "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
        "#\n" .
        "#   Multiplexer \"$muxName_s\" is configured in datasets. But there is no corresponding Multiplexer request!\n" .
        "#\n" .
        "#   configuration file: FileRef\n" .
        "#   module description: Module\n" .
        "#\n";
      }
    }
    foreach my $muxName_s ( sort( keys(%ecucMuxRequest_h) ) )
    {

      # Verify that all requested Multiplexer properties are validating over here.
      my $ecucMuxRequest_ph = $ecucMuxRequest_h{$muxName_s};

      # Validate device name rba_IoSigAdc_MuxHardwareIndex
      my $muxHardwareindexReq_ph = $ecucMuxRequest_ph->{'rba_IoSigAdc_MuxHardwareIndex'};

      if ( defined $muxHardwareindexReq_ph )
      {
        my $muxHardwareindexReq_s = $muxHardwareindexReq_ph->{'content'};
        if ( ( length($muxHardwareindexReq_s) == 0 ) || ( $muxHardwareindexReq_s !~ /^(MUX)_([0-9]+)\b/ ) )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The Multiplexer device name \"$muxHardwareindexReq_s\" in Multiplexer request of \"$muxName_s\"\n".
          "#   contains invalid characters or is empty! \n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsMuxConf_ph}) ) )
        {
          my $ecucMuxHardwareIndex_ph = $ecucDataSetsMuxConf_ph->{$nameDataSet_s}
                                                               ->{$muxName_s}
                                                               ->{'rba_IoSigAdc_MuxHardwareIndex'};
          my $ecucMuxHardwareIndex_s = $ecucMuxHardwareIndex_ph->{'content'};
          if ( $ecucMuxHardwareIndex_s ne $muxHardwareindexReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Hardware Index of Multiplexer \"$muxName_s\" has been configured as \"$ecucMuxHardwareIndex_s\"\n".
            "#   in data set \"$nameDataSet_s\" but has been requested to be \"$muxHardwareindexReq_s\"!\n" .
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate Multiplexer OutputConnection Info
      my $muxOutputConnectedReq_ph = $ecucMuxRequest_ph->{'rba_IoSigAdc_MuxOutputConnectedTo'};

      if ( defined $muxOutputConnectedReq_ph )
      {
        my $muxOutputConnectedReq_s = $muxOutputConnectedReq_ph->{'content'};
        if ( length ( $muxOutputConnectedReq_s ) == 0 )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   The connected to info \"$muxOutputConnectedReq_s\" of the Multiplexer device \n".
          "#   \"$muxName_s\" in Multiplexer request contains invalid characters or is empty! \n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }

        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsMuxConf_ph}) ) )
        {
          my $ecucmuxOutputConnected_ph = $ecucDataSetsMuxConf_ph->{$nameDataSet_s}
                                                                 ->{$muxName_s}
                                                                 ->{'rba_IoSigAdc_MuxOutputConnectedTo'};
          my $ecucmuxOutputConnected_s = $ecucmuxOutputConnected_ph->{'content'};
          if ( $ecucmuxOutputConnected_s ne $muxOutputConnectedReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# The Connected to Info of Multiplexer \"$muxName_s\" has been configured as \"$ecucmuxOutputConnected_s\"\n".
            "# in data set \"$nameDataSet_s\" but has been requested to be \"$muxOutputConnectedReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }

      # Validate no of Channels of Multiplexer
      my $noOfChannelsReq_ph = $ecucMuxRequest_ph->{'rba_IoSigAdc_NumberofSignals'};

      if (defined $noOfChannelsReq_ph)
      {
        my $noOfChannelsReq_s = $noOfChannelsReq_ph->{'content'};
        my $muxChannels_s     = $noOfChannelsReq_s;
        $muxChannels_s        =~ s/mux(\d+)/$1/;
        if ( $muxChannels_s != 4 && $muxChannels_s != 8 )
        {
          $ReturnError_s .=
          "#\n" .
          "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
          "#\n" .
          "#   Number of Channels for the Mutliplexer \"$muxName_s\" in \n".
          "#   Multiplexer request is not found! It should be 4 or 8! \n" .
          "#\n" .
          "#   configuration file: FileRef\n" .
          "#   module description: Module\n" .
          "#\n";
        }
        foreach my $nameDataSet_s ( sort( keys(%{$ecucDataSetsMuxConf_ph}) ) )
        {
          my $ecucnoOfChannels_ph = $ecucDataSetsMuxConf_ph->{$nameDataSet_s}
                                                           ->{$muxName_s}
                                                           ->{'rba_IoSigAdc_NumberofSignals'};
          my $ecucnoOfChannels_s = $ecucnoOfChannels_ph->{'content'};
          if ( $ecucnoOfChannels_s ne $noOfChannelsReq_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "# No of channels for Multiplexer \"$muxName_s\"  has been configured as \"$ecucnoOfChannels_s\"\n".
            "# in data set \"$nameDataSet_s\" but has been requested to be \"$noOfChannelsReq_s\"!\n" .
            "#\n" .
            "# configuration file: FileRef\n" .
            "# module description: Module\n" .
            "#\n";
          }
        }
      }
    }
    if ($ReturnError_s)
    {
        conf_process::Exit("$ReturnError_s");
    }
  }
  else
  {
    # Unexpected request validation mode
    conf_process::Exit( "ERROR ($nameAction_s): The signal/Multiplexer request validation mode"
           . " \"$ecucValidationMode_s\" is not supported!" );
  }
}

#----------------------------------------------------------------------------------------------------------------------
# ValidateEMuxConnectedsignals: Validate the signals connected to External Multiplexers
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to (already prepared) general configuration [IN]
# $_[2]: Reference to (already prepared) Postbuild configuration [IN]
#
# Return Value:
# None
#----------------------------------------------------------------------------------------------------------------------
sub ValidateEMuxConnectedSignals
{
  # Store supplied information
  my $nameAction_s      = $_[0];
  my $ecucGeneral_ph    = $_[1];
  my $ecucConfig_ph     = $_[2];
  my $ReturnError_s     = '';

  my $ecucDataSetsSignals_ph = $ecucConfig_ph->{'DataSetsSignals'};
  my $HWunit_Signalname_ph;
  my $HWunit_Signalname_Adc_ph;

  # Get the Request Compatibility Info from General Settings
  my $requestCompatibility_s = $ecucGeneral_ph->{'rba_IoSigAdc_RequestCompatibility'};

  # Get the signal names that connected to external multiplexer.
  foreach my $nameDataSet_s ( sort( keys(%$ecucDataSetsSignals_ph) ) )
  {
    my $index_DmaTotal_s = -1;

    foreach my $nameSignal_s ( sort( keys( %{ $ecucDataSetsSignals_ph->{$nameDataSet_s} } ) ) )
    {
      my $ecucSignal_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}{$nameSignal_s};

      # Get channel connectors
      my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigAdc_1ConnectedTo'};
      foreach my $ecucSignalConnectedTo_ph ( @{$ecucSignalConnectedTo_pa} )
      {

        # Check whether each connection matches the connection pattern
        my $ecucSignalConnectedTo_s =
          $ecucSignalConnectedTo_ph->{'DeviceType'} . "_"
          . $ecucSignalConnectedTo_ph->{'DevicePortIdx'} . "_"
          . $ecucSignalConnectedTo_ph->{'DevicePin'};
        if ( $ecucSignalConnectedTo_s =~ m/^(MUX)_([0-9]+)_([0-9]+)\b/ )
        {

          # TODO : Hardcoded info - $multiplexer_max_s and $mux_channels_max_s shall be obtained from General settings
          # Checking whether signals are properly connected to limited hardware index and channels it can hold
          # Value of maximum multiplexer that it can support which needs to get it from General Setting.
          my $multiplexer_max_s = 8;

          # Value of maximum number of channels it can support which can be get it from General Setting
          my $mux_channels_max_s = 8;

          # Check for hardware index of multiplexer
          if($2 < 0)
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The hardware index of signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" \n".
            "#   that is connected to external Multiplexer". $1 . "_" . $2 ."\n".
            "#   should start from one (say MUX_1_0)\n".
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }

          if( $2 > $multiplexer_max_s )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The hardware index of signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" \n".
            "#   that is connected to external Multiplexer". $1 . "_" . $2 ." should be limited to\n".
            "#   maximum multiplexer it can support (say MUX_".( $multiplexer_max_s ). "_0)\n".
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }

          if ( $3 > ($mux_channels_max_s - 1))
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The hardware index of signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" \n".
            "#   that is connected to external Multiplexer". $1 . "_" . $2 ."should be limited to maximum number of ".
            "#   channels that multiplexer can support (till MUX_x_".( $mux_channels_max_s - 1 ).")\n".
            "#   where x from zero to ". ( $mux_channels_max_s - 1 )."\n".
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }

          if ( $3 < 0 )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Channel index of signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" \n".
            "#   that is connected to external Multiplexer". $1 . "_" . $2 ."\n".
            "#   should start from one (say MUX_0_0)\n".
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }

          my $index_s = $HWunit_Signalname_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'SignalNames'};
          my $match_s = 0;

          foreach my $element_s (@$index_s)
          {
            $match_s = 1 if ( $element_s eq $nameSignal_s );
          }
          $HWunit_Signalname_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'SignalNames'}[ $#$index_s + 1 ] = $nameSignal_s
            if ( $match_s == 0 );

          # Check that all channels that connected to each external multiplexer should be of same resolution.
          if ( !defined( $HWunit_Signalname_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'Resolution'} )
                    || ( $HWunit_Signalname_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'Resolution'} eq
                      $ecucSignal_ph->{'rba_IoSigAdc_4Resolution'} ) )
          {
            $HWunit_Signalname_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'Resolution'} =
              $ecucSignal_ph->{'rba_IoSigAdc_4Resolution'};
          }
          else
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   All analog channels connected to hardware unit " .$1 . "_" . $2 . "\n".
            "#   in dataset \"$nameDataSet_s\" are not having same resolution!\n".
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }

          # Check that all channels that connected to each external multiplexer should be of same reference voltage.
          if ( !defined( $HWunit_Signalname_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'ReferenceVoltage'} )
                  || ( $HWunit_Signalname_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'ReferenceVoltage'} eq
                    $ecucSignal_ph->{'rba_IoSigAdc_7ReferenceVoltage'} ) )
          {
            $HWunit_Signalname_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'ReferenceVoltage'} =
                $ecucSignal_ph->{'rba_IoSigAdc_7ReferenceVoltage'};
          }
          else
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   All analog channels connected to hardware unit " .$1 . "_" . $2 . "\n".
            "#   in dataset \"$nameDataSet_s\" are not having same reference voltage!\n".
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }

          # Check that all channels that connected to each external multiplexer should be of Background TriggerSource.
          if (
            !defined( $HWunit_Signalname_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'TriggerSource'} )
            || ( $HWunit_Signalname_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'TriggerSource'} eq
              $ecucSignal_ph->{'rba_IoSigAdc_1TriggerSource'} )
            )
          {
            if ( $ecucSignal_ph->{'rba_IoSigAdc_1TriggerSource'} ne 'Background' )
            {
              my $ecucTrigSource = $ecucSignal_ph->{'rba_IoSigAdc_1TriggerSource'};
              conf_process::Exit( "ERROR ($nameAction_s): The trigger type of signal name"
                  . " \"$nameSignal_s\"\n in dataset \"$nameDataSet_s\" is configured as"
                  . " \"$ecucTrigSource\".\n Multiplexer will support only Background Trigger." );
            }
            else
            {
              $HWunit_Signalname_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'TriggerSource'} =
                $ecucSignal_ph->{'rba_IoSigAdc_1TriggerSource'};
            }
          }
          else
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   All analog channels connected to hardware unit " .$1 . "_" . $2 . "\n".
            "#   in dataset \"$nameDataSet_s\" are not having same Trigger Source!\n".
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }

          # Check the test mode is disenabled for the signal names that connected to multiplexer.
          if ( defined( $ecucSignal_ph->{'rba_IoSigAdc_5TestModeApi'} ) )
          {
            if ( conf_process::GetBoolean( $ecucSignal_ph->{'rba_IoSigAdc_5TestModeApi'} ) eq '1' )
            {
              $ReturnError_s .=
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "#   Test mode API feature is enabled for signal name \"$nameSignal_s\" in dataset \"$nameDataSet_s\".\n".
              "#   Test mode feature should not be enabled for signals that is connected to multiplexer inputs\n".
              "#\n" .
              "#   configuration file: FileRef\n" .
              "#   module description: Module\n" .
              "#\n";
            }
          }

          # Check if access mode of Mux Connected Signal is Normal Mode
          if ( $ecucSignal_ph->{'rba_IoSigAdc_8AccessMode'} ne "ADC_RB_ACCESS_MODE_NORMAL" )
          {
            $ReturnError_s .=
            "#\n" .
            "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
            "#\n" .
            "#   The Signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" is connected to Multiplexer Input.\n".
            "#   Mulitiplexer will not support DMA transfer or Direct Register mode.\n".
            "#\n" .
            "#   configuration file: FileRef\n" .
            "#   module description: Module\n" .
            "#\n";
          }
        }
        elsif ( $ecucSignalConnectedTo_s =~ m/([A-Z][A-Za-z0-9]*)_([A-Za-z0-9]+)_([A-Za-z0-9]+)/ )
        {

          # The complete block is moved to rba_IoMcuAdc because of Hardware Dependency.
          # The block is also retained here to support Older Mcal Versions
          if ($requestCompatibility_s eq 'Old')
          {
            # Checking whether signals are properly connected to limited hardware index and channels it can hold
            my $index_s = $HWunit_Signalname_Adc_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'SignalNames'};
            my $match_s = 0;
            foreach my $element_s (@$index_s)
            {
              $match_s = 1 if ( $element_s eq $nameSignal_s );
            }
            if ( $ecucSignal_ph->{'rba_IoSigAdc_1TriggerSource'} ne 'Background' )
            {
              $HWunit_Signalname_Adc_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'SignalNames'}[ $#$index_s + 1 ] =
                $nameSignal_s if ( $match_s == 0 );
            }
            else
            {
              $HWunit_Signalname_Adc_ph->{$nameDataSet_s}{ $1 . "_" . "B" }{'SignalNames'}[ $#$index_s + 1 ] =
                  $nameSignal_s if ( $match_s == 0 );
            }

            # Check that all channels that connected to each ADC device should be of same TriggerSource.
            if ( !defined( $HWunit_Signalname_Adc_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'TriggerSource'} )
               || ( $HWunit_Signalname_Adc_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'TriggerSource'} eq
               $ecucSignal_ph->{'rba_IoSigAdc_1TriggerSource'} ) )
            {
              if ( $ecucSignal_ph->{'rba_IoSigAdc_1TriggerSource'} ne 'Background' )
              {
                $HWunit_Signalname_Adc_ph->{$nameDataSet_s}{ $1 . "_" . $2 }{'TriggerSource'} =
                  $ecucSignal_ph->{'rba_IoSigAdc_1TriggerSource'};
              }
            }
            elsif ( $ecucSignal_ph->{'rba_IoSigAdc_1TriggerSource'} ne 'Background' )
            {
              conf_process::Exit(
              "ERROR ($nameAction_s): All the analog channels that connected to hardware unit " . $1 . "_" . $2
                . " \n in dataset \"$nameDataSet_s\" are not having same TriggerSource" );
            }

            # Check that all hardware units that connected to each ADC device should have one
            # DmaSignalRequest 'ADC_RB_ACCESS_MODE_DMA'
            if ( defined $ecucSignal_ph->{'rba_IoSigAdc_8AccessMode'} )
            {
              if ( $ecucSignal_ph->{'rba_IoSigAdc_8AccessMode'} eq 'ADC_RB_ACCESS_MODE_DMA' )
              {
                if(!defined ($HWunit_Signalname_Adc_ph->{$nameDataSet_s}{$1."_".$2."_DMA"}{'DmaSignalRequest'})
                  || ($HWunit_Signalname_Adc_ph->{$nameDataSet_s}{$1."_".$2."_DMA"}{'DmaSignalRequest'}
                  eq $ecucSignal_ph->{'rba_IoSigAdc_8AccessMode'}) )
                {
                  $HWunit_Signalname_Adc_ph->{$nameDataSet_s}{$1."_".$2."_DMA"}{'DmaSignalRequest'} =
                    $ecucSignal_ph->{'rba_IoSigAdc_8AccessMode'};

                  $index_DmaTotal_s = $index_DmaTotal_s + 1;
                  my $temp_s = 0;
                  my $index_DmaLoc_s = 0;

                  for ( $temp_s = 0; $temp_s < $index_DmaTotal_s; $temp_s++ )
                  {
                    if(!defined ($HWunit_Signalname_Adc_ph->{$nameDataSet_s}{$1."_".$2."_DMA"}{'SignalNames'}[$temp_s]) )
                    {
                      $index_DmaLoc_s = $index_DmaLoc_s + 1;
                    }
                  }

                  if($index_DmaLoc_s == 0)
                  {
                    $HWunit_Signalname_Adc_ph->{$nameDataSet_s}{$1."_".$2."_DMA"}{'SignalNames'}[$index_DmaTotal_s] =
                       $nameSignal_s;
                  }
                  else
                  {
                    $HWunit_Signalname_Adc_ph->{$nameDataSet_s}{$1."_".$2."_DMA"}{'SignalNames'}[$index_DmaTotal_s -
                       $index_DmaLoc_s] = $nameSignal_s;
                  }

                  my $noofSignal_s = 0;
                  $noofSignal_s =
                      @{$HWunit_Signalname_Adc_ph->{$nameDataSet_s}{$1."_".$2."_DMA"}{'SignalNames'}}
                      if(ref $HWunit_Signalname_Adc_ph->{$nameDataSet_s}{$1."_".$2."_DMA"}{'SignalNames'} eq "ARRAY");
                  if ( $noofSignal_s > 1 )
                  {
                    conf_process::Exit("ERROR ($nameAction_s): In one Hardware Unit one DMA transfer mode is allowed"
                     . ".\n ".$1."_".$2." in dataset \"$nameDataSet_s\" is having more than one DMA transfer mode");
                  }
                }
              }
            }
          }
        }
      }
    }
  }

  # update the info ConnectedTo for mux dev's
  foreach my $dataset_s ( sort( keys( %{$HWunit_Signalname_ph} ) ) )
  {
    foreach my $Muxidex_s ( sort( keys( %{ $HWunit_Signalname_ph->{$dataset_s} } ) ) )
    {
      my $muxConfTemp_ph = $ecucConfig_ph->{'DataSetsMuxConf'}{$dataset_s}{'MultiplexerAdc'};
      foreach my $temp_s ( sort( keys( %{$muxConfTemp_ph} ) ) )
      {
        my $muxdev1_s =
          $ecucConfig_ph->{'DataSetsMuxConf'}{$dataset_s}{'MultiplexerAdc'}{$temp_s}{'rba_IoSigAdc_MuxHardwareIndex'};
        if ( $muxdev1_s eq $Muxidex_s )
        {
          $HWunit_Signalname_ph->{$dataset_s}{$Muxidex_s}{'ConnectedTo'} =
           $ecucConfig_ph->{'DataSetsMuxConf'}{$dataset_s}{'MultiplexerAdc'}{$temp_s}{'rba_IoSigAdc_MuxOutputConnectedTo'};
        }
      }
    }
  }

  # Get the signal names that connected to external multiplexer.
  foreach my $nameDataSet_s ( sort( keys(%$ecucDataSetsSignals_ph) ) )
  {

    # for signal data set
    foreach my $nameSignal_s ( sort( keys( %{ $ecucDataSetsSignals_ph->{$nameDataSet_s} } ) ) )
    {
      my $ecucSignal_ph = $ecucDataSetsSignals_ph->{$nameDataSet_s}{$nameSignal_s};

      # Get channel connectors
      my $ecucSignalConnectedTo_pa = $ecucSignal_ph->{'rba_IoSigAdc_1ConnectedTo'};
      foreach my $ecucSignalConnectedTo_ph ( @{$ecucSignalConnectedTo_pa} )
      {

        # Check whether each connection matches the connection pattern
        my $ecucSignalConnectedTo_s =
          $ecucSignalConnectedTo_ph->{'DeviceType'} . "_"
            . $ecucSignalConnectedTo_ph->{'DevicePortIdx'} . "_"
            . $ecucSignalConnectedTo_ph->{'DevicePin'};
        if ( $ecucSignalConnectedTo_s =~ m/([A-Z][A-Za-z0-9]*)_([A-Za-z0-9]+)_([A-Za-z0-9]+)/ )
        {

          foreach my $Muxidex_s ( sort( keys( %{ $HWunit_Signalname_ph->{$nameDataSet_s} } ) ) )
          {
            if ( ($ecucSignalConnectedTo_s eq ( $HWunit_Signalname_ph->{$nameDataSet_s}{$Muxidex_s}{'ConnectedTo'} ) )
             && ( defined ( $HWunit_Signalname_ph->{$nameDataSet_s}{$Muxidex_s}{'SignalNames'} ) ) )
            {
              $ReturnError_s .=
              "#\n" .
              "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
              "#\n" .
              "#   Multiplexer \"$Muxidex_s\" as well as ADC Normal Signal \"$nameSignal_s\" \n in the dataset \n".
              "#   \"$nameDataSet_s\" are connected to same ADC Channel \"$ecucSignalConnectedTo_s\". It is not allowed!\n".
              "#\n" .
              "#   configuration file: FileRef\n" .
              "#   module description: Module\n" .
              "#\n";
            }
          }
        }
      }
    }
  }

  # Check whether Multiplexers have same connectedTo Info and crush the build
  foreach my $nameDataSet_s ( sort( keys(%$HWunit_Signalname_ph) ) )
  {
    my @muxConnTot_a;
    foreach my $Muxidex_s ( sort( keys( %{ $HWunit_Signalname_ph->{$nameDataSet_s} } ) ) )
    {
      my $muxConnectedTo_s = $HWunit_Signalname_ph->{$nameDataSet_s}{$Muxidex_s}{'ConnectedTo'};
      push( @muxConnTot_a, $muxConnectedTo_s );
      my $totMuxConn_s = @muxConnTot_a;
      my $temp_s = 0;
      my $temp1_s = 0;
      for( $temp_s = 0; $temp_s < ( $totMuxConn_s ); $temp_s++ )
      {
        if ( ($muxConnTot_a[$temp_s] eq $muxConnectedTo_s) )
        {
          $temp1_s+=1;
        }
      }
      if ( $temp1_s != 1 )
      {
         $ReturnError_s .=
         "#\n" .
         "# ERROR in configuration script of " . WhoAmI() . " ($nameAction_s):\n" .
         "#\n" .
         "#   External MUX cannot have same Connected-to Info in dataset \"$nameDataSet_s\". It is not allowed!\n".
         "#\n" .
         "#   configuration file: FileRef\n" .
         "#   module description: Module\n" .
         "#\n";
      }
    }
  }

  if ($ReturnError_s)
  {
      conf_process::Exit("$ReturnError_s");
  }
}

#----------------------------------------------------------------------------------------------------------------------
# GetRteOperationsLookup: Returns a list of rba_IoSigAdc operations and their properties (as a reference to an array)
#                         (this list is independent from the chosen ARXML version and is required in several
#                         sections of the ARXML output)
#----------------------------------------------------------------------------------------------------------------------

sub GetRteOperationsLookup
{
  my @dataOperations_a = (
    {
      'ShortName' => 'Get',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'strVal_ps16',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigAdc_stSignal_appl_ts16',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GET',
      'EntryName'   => 'rba_IoSigAdc_Get',
      'EntityName'  => 'Get',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigAdc_Get'
    },
    {
      'ShortName' => 'GetRatio',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'strVal_ps16',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigAdc_stSignal_appl_ts16',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GETRATIO',
      'EntryName'   => 'rba_IoSigAdc_GetRatio',
      'EntityName'  => 'GetRatio',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigAdc_GetRatio'
    },
    {
      'ShortName' => 'GetRawRatio',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'strVal_ps16',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigAdc_stSignal_appl_ts16',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GETRAWRATIO',
      'EntryName'   => 'rba_IoSigAdc_GetRawRatio',
      'EntityName'  => 'GetRawRatio',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigAdc_GetRawRatio'
    },
    {
      'ShortName' => 'GetReference',
      'Interface' => 'Service',
      'Arguments' => [
        {
          'ShortName' => 'strVal_ps16',
          'Type'      => 'custom_int',
          'TypeName'  => 'rba_IoSigAdc_stSignal_appl_ts16',
          'Direction' => 'OUT'
        }
      ],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'GETREFERENCE',
      'EntryName'   => 'rba_IoSigAdc_GetReference',
      'EntityName'  => 'GetReference',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigAdc_GetReference'
    },
    {
      'ShortName'   => 'ForceLow',
      'Interface'   => 'Service',
      'Arguments'   => [],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'FORCELOW',
      'EntryName'   => 'rba_IoSigAdc_ForceLow',
      'EntityName'  => 'ForceLow',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigAdc_ForceLow'
    },
    {
      'ShortName'   => 'Release',
      'Interface'   => 'Service',
      'Arguments'   => [],
      'Errors'      => ['E_NOT_OK'],
      'EventPrefix' => 'RELEASE',
      'EntryName'   => 'rba_IoSigAdc_Release',
      'EntityName'  => 'Release',
      'EntityType'  => 'Called',
      'Symbol'      => 'rba_IoSigAdc_Release'
    },
    {
       'ShortName'   => 'ConvFnshd',
       'Interface'   => 'NotifyConvFnshd',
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
    }
  );

  return \@dataOperations_a;
}

#----------------------------------------------------------------------------------------------------------------------
# GetCalibrationInfo: Parses the validated hashes for calibration information and stores it
# in a more efficient structure
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (already prepared) Postbuild configuration hash [IN]
#----------------------------------------------------------------------------------------------------------------------
sub GetCalibrationInfo
{
  my $nameAction_s   = $_[0];
  my $ecucConfig_ph  = $_[1];

  # generate hash to store calibration info
  my %calibInfo_h = ();
  foreach my $nameDataSet_s (sort(keys( %{$ecucConfig_ph->{'DataSetsSignals'} }) ) )
  {
    foreach my $signalName_s (sort(keys (%{$ecucConfig_ph->{'DataSetsSignals'}->{$nameDataSet_s} })))
    {
      my $ecucSignal_ph = $ecucConfig_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$signalName_s};

      if( $ecucSignal_ph->{'rba_IoSigAdc_Calibratable'} == 1 )
      {
        # the routing for this signal shall be calibratable, so we evaluate the connector string
        my $signalConnectedTo_a = $ecucSignal_ph->{'rba_IoSigAdc_1ConnectedTo'};
        my $signalConnectedTo_h = $signalConnectedTo_a->[0];

        # Get the connectedTo information
        my $connector_s = $signalConnectedTo_h->{'DeviceType'} . "_"
                          . $signalConnectedTo_h->{'DevicePortIdx'} . "_"
                          . $signalConnectedTo_h->{'DevicePin'};

        $calibInfo_h{$nameDataSet_s}{$signalName_s}{'Connector'} = $connector_s;

        # store the signal id in the hash, it will be used as initial value for the calibration variable
        $calibInfo_h{$nameDataSet_s}{$signalName_s}{'Value'} = $ecucConfig_ph->{'SignalId'}->{$signalName_s};

        # store alternate text to calib hash
        if (exists($ecucSignal_ph->{'rba_IoSigAdc_CalibAlterText'}))
        {
          $calibInfo_h{$nameDataSet_s}{$signalName_s}{'Text'} = $ecucSignal_ph->{'rba_IoSigAdc_CalibAlterText'};
        }
      }
    }
  }
  return %calibInfo_h;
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
  my $ecucConfig_ph  = $_[1];

  # generate hash to store calibration info
  my %rPortInfo_h = ();
  foreach my $nameDataSet_s (sort(keys( %{$ecucConfig_ph->{'DataSetsSignals'} }) ) )
  {
    foreach my $signalName_s (sort(keys (%{$ecucConfig_ph->{'DataSetsSignals'}->{$nameDataSet_s} })))
    {
      # Add the signal to the result hash if Notification R-Port generation is set to true.
      if( $ecucConfig_ph->{'DataSetsSignals'}->{$nameDataSet_s}->{$signalName_s}->{'rba_IoSigAdc_NotificationRPortGeneration'} == 1 )
      {
        if ( !defined( $rPortInfo_h{$signalName_s} ) )
        {
          $rPortInfo_h{$signalName_s} = '';
        }
      }
    }
  }
  return %rPortInfo_h;
}

#----------------------------------------------------------------------------------------------------------------------
# GetPostBuildConfigSetID: Extracts the variant name from the name of a postbuild data set.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Complete name of a post build data set [IN]
#
# Example:
# $_[1]:   "rba_IoSigAdc_ConfigSet_4Cyl"
# Returns: "_4Cyl"
#----------------------------------------------------------------------------------------------------------------------

sub GetPostBuildConfigSetID
{
  # Store supplied information
  my $nameAction_s             = $_[0];
  my $namePostBuildDataSet_s   = $_[1];

  my $nameVariant_s;

  if ($namePostBuildDataSet_s =~ /^rba_IoSigAdc_ConfigSet$/)
  {
    $nameVariant_s = "";
  }
  elsif ($namePostBuildDataSet_s =~ /^rba_IoSigAdc_ConfigSet(_.+)$/)
  {
    $nameVariant_s = $1;
  }
  else
  {
    conf_process::Exit("ERROR ($nameAction_s): \"$namePostBuildDataSet_s\" ".
                       "is not a valid post-build configuration name!\n".
                       "Valid names are: rba_IoSigAdc_ConfigSet or rba_IoSigAdc_ConfigSet_<PostbuildName>.");
  }

  # Return the result
  return $nameVariant_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetDeviceComponentName: Takes the hash of registered devices and searches for the device with the
#                         given device type. Returns the name of the SW module for that device.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the registered devices hash [IN]
# $_[2]: DeviceType string [IN]
#
# Return value:
# Name of the SW module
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
    $result_s = $device_h->{'rba_IoSigAdc_DeviceCompName'};
  }
  else
  {
    conf_process::Exit(
      "ERROR ($nameAction_s): Device type \"$deviceType_s\" has no registered devices associated to it!");
  }

  return $result_s;
}

#----------------------------------------------------------------------------------------------------------------------
# GetMuxConnectionInfo : This sub-routine will return the output connection of a Multiplexer device.
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# S_[1]: Name of the Postbuild Dataset
# S_[2]: Name of the Mux Connected Signal
# $_[3]: Reference to (already prepared) Postbuild configuration [IN]
# $_[4]: Hardware Index of the multiplexer [IN]
#
# Return value:
# Multiplexer Output connection(Ex: ADC_1_0, NULL_1_0)
#----------------------------------------------------------------------------------------------------------------------
sub GetMuxConnectionInfo
{

  # Store supplied information
  my $nameAction_s    = $_[0];
  my $nameDataSet_s   = $_[1];
  my $nameSignal_s    = $_[2];
  my $muxConfig_ph    = $_[3];
  my $mux_HW_Index_s  = $_[4];
  my $muxConnectedTo_s;

  # Loop over all available Mux Configurations
  foreach my $muxConfig_s ( sort( keys( %{$muxConfig_ph} ) ) )
  {
    my $mux_HW_Index_temp_s = $muxConfig_ph->{$muxConfig_s}{'rba_IoSigAdc_MuxHardwareIndex'};
    if ( $mux_HW_Index_temp_s eq $mux_HW_Index_s )
    {
      $muxConnectedTo_s = $muxConfig_ph->{$muxConfig_s}{'rba_IoSigAdc_MuxOutputConnectedTo'};
      last;
    }
  }

  # If $muxConnectedTo_s is not yet filled, then no such Mux configuration is available
  if (!defined $muxConnectedTo_s)
  {
    conf_process::Exit(
      "ERROR ($nameAction_s): The signal \"$nameSignal_s\" in dataset \"$nameDataSet_s\" is connected to the Mux unit".
      "\"$mux_HW_Index_s\". No such Multiplexer is configured");
  }

  return $muxConnectedTo_s;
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
#
# Return value
# Hash and the respective Key values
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
  }
  return %result_h;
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
  $Include_s .= "#if (!defined("
    . uc($CompName_s)
    . "_AR_RELEASE_MAJOR_VERSION) || \\\n" . "    ("
    . uc($CompName_s)
    . "_AR_RELEASE_MAJOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MAJOR_VERSION))\n";
  $Include_s .= "# error \"AUTOSAR major version undefined or mismatched\"\n";
  $Include_s .= "#endif\n";
  $Include_s .= "#if (!defined("
    . uc($CompName_s)
    . "_AR_RELEASE_MINOR_VERSION) || \\\n" . "    ("
    . uc($CompName_s)
    . "_AR_RELEASE_MINOR_VERSION != RBA_IOSIGADC_AR_RELEASE_MINOR_VERSION))\n";
  $Include_s .= "# error \"AUTOSAR minor version undefined or mismatched\"\n";
  $Include_s .= "#endif\n";

  return $Include_s;
}

#----------------------------------------------------------------------------------------------------------------------
# CompareHashkeys: it compare the hash values
#
# Parameters:
# $_[0]: Reference to the Hash1
# $_[1]: Reference to the Hash2
#
# Returns: if both are same it return 1
#----------------------------------------------------------------------------------------------------------------------
sub CompareHashkeys
{
  my $hash1_ph = $_[0];
  my $hash2_ph = $_[1];
  foreach ( keys( %{$hash1_ph} ) )
  {
    if ( CompareKey( $_, $hash1_ph, $hash2_ph ) == 1 )
    {
      return 1;
    }
  }
}

#----------------------------------------------------------------------------------------------------------------------
# CompareKey: it compare the keys of two hashs
#
# Parameters:
# $_[0]: key name
# $_[1]: Reference to the hash1
# $_[2]: Reference to the hash2
#
# Returns: 0 or 1
#----------------------------------------------------------------------------------------------------------------------
sub CompareKey
{
  my $key_s     = $_[0];
  my $hash1_ph  = $_[1];
  my $hash2_ph  = $_[2];
  my $retvalu_s = 2;

  if ( ( $hash1_ph->{$key_s} || $hash2_ph->{$key_s} ) && ( $key_s ne 'rba_IoSigAdc_1ConnectedTo') &&
    ( $key_s ne 'rba_IoSigAdc_8UniqueSignalIndex') )
  {
     if ( $hash1_ph->{$key_s} eq $hash2_ph->{$key_s} )
     {
        $retvalu_s = 0;
     }
     else
     {
       $retvalu_s = 1;
     }
  }
  return $retvalu_s;
}

#----------------------------------------------------------------------------------------------------------------------
# CheckingAliasSignal:
#
# Parameters:
# $_[0]: Name of the invoking action [IN]
# $_[1]: Reference to the (already prepared) Postbuild configuration hash [IN]
#
# Return Value:
# Alias Signals along with the Connected to Info
#----------------------------------------------------------------------------------------------------------------------
sub CheckingAliasSignal
{

  # Store supplied information
  my $nameAction_s      = $_[0];
  my $ecucConfig_ph     = $_[1];

  my %mylocal_h;
  my %myfinal_h;
  my $dataSets_h = $ecucConfig_ph->{'DataSetsSignals'};

  foreach my $nameDataSet_s (sort( keys( %{$dataSets_h} ) ) )
  {
    # Extract the hash containing the signals for this postbuild dataset
    my $signals_h = $dataSets_h->{$nameDataSet_s};

    # Loop over all signals
    foreach my $signalName_s (sort( keys( %{$signals_h} ) ) )
    {
      # Extract the hash containing one signal
      my $Signal_h = $signals_h->{$signalName_s};

      my $count_s = -1;

      # taking the connectedTo info of signal
      my $signalConnectedTo_a = $Signal_h->{'rba_IoSigAdc_1ConnectedTo'};
      my $signalConnectedTo_h = $signalConnectedTo_a->[0];
      my $deviceType_s        = $signalConnectedTo_h->{'DeviceType'};
      my $devicePortIdx_s     = $signalConnectedTo_h->{'DevicePortIdx'};
      my $devicePin_s         = $signalConnectedTo_h->{'DevicePin'};
      my $Connectedto1_s      = $deviceType_s."_".$devicePortIdx_s."_".$devicePin_s;
      $mylocal_h{'rba_IoSigAdc_1ConnectedTo'} = $Connectedto1_s;

      # checking this info in other signals
      my @arraryloc_a;
      foreach my $signalName1_s (sort( keys( %{$signals_h} ) ) )
      {
        # Extract the hash containing one signal
        my $Signal1_h = $signals_h->{$signalName1_s};

        # taking the connectedTo info of signal
        my $signalConnectedTo_a = $Signal1_h->{'rba_IoSigAdc_1ConnectedTo'};
        my $signalConnectedTo_h = $signalConnectedTo_a->[0];
        my $deviceType_s        = $signalConnectedTo_h->{'DeviceType'};
        my $devicePortIdx_s     = $signalConnectedTo_h->{'DevicePortIdx'};
        my $devicePin_s         = $signalConnectedTo_h->{'DevicePin'};
        my $Connectedto2_s      = $deviceType_s."_".$devicePortIdx_s."_".$devicePin_s;

        if ( ($Connectedto1_s eq $Connectedto2_s) )
        {
          $count_s = $count_s + 1;
          push ( @arraryloc_a, $signalName1_s );

          if ( CompareHashkeys( $Signal_h, $Signal1_h ) == 1 )
          {
            conf_process::Exit( "\nMake sure Callback Function name, TestMode, TriggerSource, Resolution, "
              . "ReferenceVoltage and Accessmode are same for Signals  \"$signalName_s\" and \"$signalName1_s\" "
              . "connected to common channel \"$Connectedto1_s\" in the dataset \"$nameDataSet_s\"! " );
          }
        }
      }

      if ( $count_s >= 1 )
      {
        $mylocal_h{'Signals'} = \@arraryloc_a;
        $myfinal_h{$nameDataSet_s}{$Connectedto1_s} = {%mylocal_h};
      }
    }
  }

  return %myfinal_h;
}

#----------------------------------------------------------------------------------------------------------------------
# ReplaceAliasSignal: Replaces the alias Signals with a common signal
#
# Parameters:
# $_[0]: Reference to the (already prepared) alias request information [IN]
# $_[1]: Name of the alias Signal
# $_[2]: Name of the Postbuild DataSet
#
# Return Value:
# Common Signal to represent a set of alias signals
#----------------------------------------------------------------------------------------------------------------------

sub ReplaceAliasSignal
{
  my $aliasSignal_ph = $_[0];
  my $signalname_s   = $_[1];
  my $nameDataSet_s  = $_[2];

  foreach my $nameDataSet_alias_s ( sort( keys( %{$aliasSignal_ph} ) ) )
  {
    if($nameDataSet_s eq $nameDataSet_alias_s)
    {
      my $connectedTo_ph = $aliasSignal_ph->{$nameDataSet_alias_s};
      foreach my $connector_s ( sort( keys( %{$connectedTo_ph} ) ) )
      {
        my $signalName_ph = $connectedTo_ph->{$connector_s};
        foreach my $aliasSignalName_s ( @{ $signalName_ph->{'Signals'} }  )
        {
          if ( $signalname_s eq $aliasSignalName_s )
          {
            return $aliasSignal_ph->{$nameDataSet_alias_s}->{$connector_s}->{'Signals'}->[0];
          }
        }
      }
    }
  }
  return $signalname_s;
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
  # These parameters are excluded, because they are not used for the generation of rba_IoSigAdc PB data files.
  my @exList_a = ('FileRef',
                  'Module',
                  'rba_IoSigAdc_0CustSpecName',
                  'rba_IoSigAdc_1ConnectedTo',
                  'rba_IoSigAdc_1TriggerSource',
                  'rba_IoSigAdc_2CallbackFunctionName',
                  'rba_IoSigAdc_5TestModeApi',
                  'rba_IoSigAdc_8AccessMode',
                  'rba_IoSigAdc_9DmaShortName',
                  'rba_IoSigAdc_CalibAlterText',
                  'rba_IoSigAdc_Calibratable',
                  'rba_IoSigAdc_NotificationRPortGeneration',
                  'rba_IoSigAdc_SoftwareShortName' );

  # Get PB data set unique list
  my $ecucSubSetList_ph = conf_process::GetPbDataSetUniqueList ($ecuc_ph->{rba_IoSigAdc_ConfigSet},\@exList_a);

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
# WhoAmI: Return filename of current perl script
#----------------------------------------------------------------------------------------------------------------------
sub WhoAmI
{
    #available here use File::Basename;
    # return name of component file
    #return basename(__FILE__)
    return __FILE__;
}

#----------------------------------------------------------------------------------------------------------------------
# Anonymous function required at the end of any Perl module
#
# Parameters: <none>
#----------------------------------------------------------------------------------------------------------------------

{
  1;
}
