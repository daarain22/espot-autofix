#
###################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
###################################################################################################
#

package rba_IoDiagSmrtDev_EcucProc;

use strict;
use warnings;
use conf_process;


#-- Module functionality

###################################################################################################
# Actions
###################################################################################################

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
  my $dirSources_s     = $_[1][0];
  my $dirHeaders_s     = $_[1][1];
  my $dirReportfiles_s = $_[1][6];
  my $dirScripts_s     = $_[2];

  # Include additional helper routines for this action
  require( $dirScripts_s . 'rba_IoDiagSmrtDev_Ext.pm' );

  # Create initial log entry
  my $nameAction_s = 'rba_IoDiagSmrtDev_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module and validate them
  my $ecuc_ph = conf_process::Pop('rba_IoDiagSmrtDev');

  if ( defined($ecuc_ph) )
  {
    my %ecucGeneral_h = GetGeneral( $nameAction_s, $ecuc_ph );
    my %ecucSignals_h = GetSignals( $nameAction_s, $ecuc_ph );

    # Create a hash, holding several counter informations
    my %cntrHash_h = (
      "NumConfigSets", rba_IoDiagSmrtDev_Ext::GetConfigSetCount( $nameAction_s, \%ecucSignals_h )
    );

    # Invoke the actual generator methods
    GeneratePBcfgC( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%cntrHash_h, \%ecucSignals_h );
    GenerateCfgC( $nameAction_s, $dirScripts_s, $dirHeaders_s );
    GenerateCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h );
    GeneratePBcfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%cntrHash_h, \%ecucSignals_h );
  } ## end if ( defined($ecuc_ph)...
  else
  {

    # No EcucValues present for this module -> deactivate module
    conf_process::Log("Found empty module configuration -> deactivating module");

    GenerateEmptyFiles( $nameAction_s, $dirHeaders_s );
  } ## end else [ if ( defined($ecuc_ph)...

  # Create final log entry
  conf_process::Log("");
} ## end sub Generate

###################################################################################################
# Generate methods
###################################################################################################

#---------------------------------------------------------------------------------------------------
#
# GenerateBSWMD
#
# Generates the BSWMD arxml file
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
sub GenerateBSWMD
{

  # for future use
}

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

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagSmrtDev_Cfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagSmrtDev', $dirSource_s . $nameTemplateFile_s );

  # for future use

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagSmrtDev_Cfg.c';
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

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagSmrtDev_Cfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagSmrtDev', $dirSource_s . $nameTemplateFile_s );

  # Fill out the RBA_IODIAGSMRTDEV_CFG_VERSION_INFO_API setting
  my $ecucVerInfoApi_s = ( $ecucGeneral_ph->{'rba_IoDiagSmrtDev_VersionInfoApi'} != 0 ) ? 'STD_ON' : 'STD_OFF';
  $ecucVerInfoApi_s = rba_IoDiagSmrtDev_Ext::CreateDefine( 'RBA_IODIAGSMRTDEV_VERSION_INFO_API', $ecucVerInfoApi_s );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGSMRTDEV_CFG_VERSION_INFO_API\/>\n/$ecucVerInfoApi_s/;

  # Fill out the RBA_IODIAGSMRTDEV_CFG_DEV_ERROR_DETECT setting
  my $ecucDevErrDetect_s = ( $ecucGeneral_ph->{'rba_IoDiagSmrtDev_DevErrorDetect'} != 0 ) ? 'STD_ON' : 'STD_OFF';
  $ecucDevErrDetect_s =
    rba_IoDiagSmrtDev_Ext::CreateDefine( 'RBA_IODIAGSMRTDEV_DEV_ERROR_DETECT', $ecucDevErrDetect_s );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGSMRTDEV_CFG_DEV_ERROR_DETECT\/>\n/$ecucDevErrDetect_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagSmrtDev_Cfg.h';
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

  # Create empty file rba_IoDiagSmrtDev_PBcfg.c
  my $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  my $nameGenFile_s     = 'rba_IoDiagSmrtDev_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagSmrtDev_PBcfg.h
  $contentsGenFile_s = "#ifndef RBA_IODIAGSMRTDEV_PBCFG_H\n#define RBA_IODIAGSMRTDEV_PBCFG_H\n";
  $contentsGenFile_s .= "/* Empty file due to deactivated component */\n";
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s     = 'rba_IoDiagSmrtDev_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagSmrtDev_Cfg.c
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoDiagSmrtDev_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoDiagSmrtDev_Cfg.h
  $contentsGenFile_s = "#ifndef RBA_IODIAGSMRTDEV_CFG_H\n#define RBA_IODIAGSMRTDEV_CFG_H\n";
  $contentsGenFile_s .= rba_IoDiagSmrtDev_Ext::CreateDefine( 'RBA_IODIAGSMRTDEV_CFG_MODULE_ACTIVE', 'STD_OFF' );
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s = 'rba_IoDiagSmrtDev_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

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
# 3: Reference to (already prepared) signal information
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
  my $cntrHash_ph      = $_[3];
  my $ecucSignals_ph   = $_[4];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagSmrtDev_PBcfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagSmrtDev', $dirSource_s . $nameTemplateFile_s );

  # Fill out the datasets ID section (tag: RBA_IODIAGSMRTDEV_ID_PBCFG_DATASETS)
  my $datasetId_s = "";
  my $datasetIdValue_s = 0;
  if ( $cntrHash_ph->{'NumConfigSets'} == 0 )
  {
    # no datasets - add a dummy entry
    $datasetId_s .= "CONST( rba_IoDiagSmrtDev_ConfigType, RBA_IODIAGSMRTDEV_CONST_8 ) rba_IoDiagSmrtDev_ConfigSet_Dummy = 0;\n";
  }
  else
  {
    foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
    {
      $datasetId_s .= "CONST( rba_IoDiagSmrtDev_ConfigType, RBA_IODIAGSMRTDEV_CONST_8 ) " . $nameDataSet_s .
      " = " . $datasetIdValue_s . ";\n";

      $datasetIdValue_s = $datasetIdValue_s + 1;
    } ## end foreach my $nameDataSet_s (...
  }
  $contentsGenFile_s =~ s/<\/RBA_IODIAGSMRTDEV_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  # Fill out the postbuild selectable configuration data sets section
  my $datasetsSection_s = "";
  if ( $cntrHash_ph->{'NumConfigSets'} == 0 )
  {
    # no datasets - add a dummy entry
    $datasetsSection_s .= "CONST(rba_IoDiagSmrtDev_xPbConfig_tst, RBA_IODIAGSMRTDEV_CONST_UNSPECIFIED) "
    . "rba_IoDiagSmrtDev_ConfigSet_cast[ 1 ] =\n";
    $datasetsSection_s .= "{" . "\n";
    $datasetsSection_s .= "    {" . "\n";
    $datasetsSection_s .= "        NULL_PTR" . "\n";
    $datasetsSection_s .= "    }" . "\n";
    $datasetsSection_s .= "};" . "\n";
  }
  else
  {
    $datasetsSection_s .= "CONST(rba_IoDiagSmrtDev_xPbConfig_tst, RBA_IODIAGSMRTDEV_CONST_UNSPECIFIED) "
    . "rba_IoDiagSmrtDev_ConfigSet_cast[ RBA_IODIAGSMRTDEV_NUM_CONFIGSETS ] =\n";
    $datasetsSection_s .= "{" . "\n";
    foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
    {
      my $signalDataSetName_s = rba_IoDiagSmrtDev_Ext::GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );
      $datasetsSection_s .= "    {" . "\n";
        $datasetsSection_s .= "        NULL_PTR" . "\n";
      $datasetsSection_s .= "    }," . "\n";
    } ## end foreach my $nameDataSet_s (...
    $datasetsSection_s .= "};" . "\n";
    $datasetsSection_s =~ s/},\n}/}\n}/ ;
  }
  $contentsGenFile_s =~ s/<\/RBA_IODIAGSMRTDEV_PBCFG_CONFIGSET_DATA\/>\n/$datasetsSection_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagSmrtDev_PBcfg.c';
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
# 3: Reference to (already prepared) signal information
#
# return value:
# 0: None
#
#---------------------------------------------------------------------------------------------------
sub GeneratePBcfgH
{
  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $cntrHash_ph      = $_[3];
  my $ecucSignals_ph   = $_[4];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagSmrtDev_PBcfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagSmrtDev', $dirSource_s . $nameTemplateFile_s );

  # Fill out the #define section (tag: RBA_IODIAGSMRTDEV_PBCFG_DEFINES)
  my $defineSection_s = rba_IoDiagSmrtDev_Ext::CreateDefine( "RBA_IODIAGSMRTDEV_NUM_CONFIGSETS", $cntrHash_ph->{'NumConfigSets'} );

  # Fill out the datasets ID section (tag: RBA_IODIAGSMRTDEV_ID_PBCFG_DATASETS)
  my $datasetId_s = "";
  if ( $cntrHash_ph->{'NumConfigSets'} == 0 )
  {
    # no datasets - add a dummy entry
    $datasetId_s .= "extern CONST( rba_IoDiagSmrtDev_ConfigType, RBA_IODIAGSMRTDEV_CONST_8 ) rba_IoDiagSmrtDev_ConfigSet_Dummy;\n";
  }
  else
  {
    foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
    {
      $datasetId_s .= "extern CONST( rba_IoDiagSmrtDev_ConfigType, RBA_IODIAGSMRTDEV_CONST_8 ) " . $nameDataSet_s .
      ";\n";
    } ## end foreach my $nameDataSet_s (...
  }
  $contentsGenFile_s =~ s/<\/RBA_IODIAGSMRTDEV_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  # Fill out the post-build data set section
  my @dataSets_a = sort ( keys( %{ $ecucSignals_ph} ));

  if ( $#dataSets_a > 0 )
  {
    foreach my $nameDataSet_s ( sort( keys( %{ $ecucSignals_ph} )))
    {
      my $configset_s = $nameDataSet_s;
      $configset_s =~ /^rba_IoDiagSmrtDev_ConfigSet(_.+)$/;
      $defineSection_s .= rba_IoDiagSmrtDev_Ext::CreateDefine( 'rba_IoDiagSmrtDev_Config'.$1, $nameDataSet_s );
    }
  }
  else
  {
    $defineSection_s .= rba_IoDiagSmrtDev_Ext::CreateDefine( 'rba_IoDiagSmrtDev_Config', $dataSets_a[0] );
  }

  $contentsGenFile_s =~ s/<\/RBA_IODIAGSMRTDEV_PBCFG_DEFINES\/>\n/$defineSection_s/;

  # Fill out the datasets section (tag: RBA_IODIAGSMRTDEV_PBCFG_DATASETS)
  my $datasetTable_s = "";
  if ( $cntrHash_ph->{'NumConfigSets'} == 0 )
  {
    # no datasets - add a dummy entry
    $datasetTable_s = "extern CONST( rba_IoDiagSmrtDev_xPbConfig_tst, RBA_IODIAGSMRTDEV_CONST_UNSPECIFIED ) rba_IoDiagSmrtDev_ConfigSet_cast[ 1 ];\n";
  }
  else
  {
    $datasetTable_s = "extern CONST( rba_IoDiagSmrtDev_xPbConfig_tst, RBA_IODIAGSMRTDEV_CONST_UNSPECIFIED ) rba_IoDiagSmrtDev_ConfigSet_cast[ RBA_IODIAGSMRTDEV_NUM_CONFIGSETS ];\n";
  }
  $contentsGenFile_s =~ s/<\/RBA_IODIAGSMRTDEV_PBCFG_DATASETS\/>\n/$datasetTable_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagSmrtDev_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GeneratePBcfgH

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
# 0: None
#
#---------------------------------------------------------------------------------------------------
sub GenerateSWCD
{

  # for future use
}

###################################################################################################
# Methods for validating
###################################################################################################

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
# 0: Hash with general parameter information
#
#---------------------------------------------------------------------------------------------------
sub GetGeneral
{

  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];
  my %result_h;

  # Get general information from ECUC values
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoDiagSmrtDev_General'};
  if ( !defined($ecucGeneral_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
  }

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoDiagSmrtDev_VersionInfoApi'};
  if ( !defined($ecucVersionInfoApi_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
  }
  $result_h{'rba_IoDiagSmrtDev_VersionInfoApi'} =
    conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'} );

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoDiagSmrtDev_DevErrorDetect'};
  if ( !defined($ecucDevErrorDetect_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
  }
  $result_h{'rba_IoDiagSmrtDev_DevErrorDetect'} =
    conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );

  return %result_h;

} ## end sub GetGeneral

#---------------------------------------------------------------------------------------------------
#
# GetSignals
#
# Checks the validity of the configset parameters
#
# parameters:
# 0: Name of the invoking action
# 1: Reference to the (complete) configuration hash
#
# return value:
# 0: Hash containing the signal information
#
#---------------------------------------------------------------------------------------------------
sub GetSignals
{

  # Store supplied information and declare result hash
  my $nameAction_s = $_[0];
  my $ecuc_ph      = $_[1];

  # Get the configuration data sets from ECUC values and store them in normalized form
  my $ecucDataSets_pa = $ecuc_ph->{'rba_IoDiagSmrtDev_ConfigSet'};
  my %ecucDataSets_h  =
    rba_IoDiagSmrtDev_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoDiagSmrtDev_ConfigSet',
    'rba_IoDiagSmrtDev_ConfigSet__KEY' );
  my $numDataSets_s = keys(%ecucDataSets_h);
  if ( $numDataSets_s > 0 )
  {
    foreach my $nameDataSet_s ( sort( keys(%ecucDataSets_h) ) )
    {

      # Validate data set short name
      if ( ( length($nameDataSet_s) == 0 ) || !( $nameDataSet_s =~ /^[A-Za-z_][A-Za-z0-9_]*$/ ) )
      {
        conf_process::Exit(
          "ERROR ($nameAction_s): The data set name \"$nameDataSet_s\" contains invalid characters or is empty!");
      }
    } ## end foreach my $nameDataSet_s (...
  } ## end if ( $numDataSets_s > ...

  return %ecucDataSets_h;

} ## end sub GetSignals

#-- End package
{
  1;
}
__END__
