#
###################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
###################################################################################################
#

package rba_IoDiagHlfBr_EcucProc;

use strict;
use conf_process;

#**********************************************************************************************************************
# Constants
#**********************************************************************************************************************
use constant RBA_IODIAGHLFBR_SW_MAJOR_VERSION => 6;
use constant RBA_IODIAGHLFBR_SW_MINOR_VERSION => 2;
use constant RBA_IODIAGHLFBR_SW_PATCH_VERSION => 0;

###################################################################################################
# Actions
###################################################################################################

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
  my $dirArxmlDesc_s   = $_[1][16];
  my $dirScripts_s     = $_[2];

  # Include additional helper routines for this action
  require( $dirScripts_s . 'rba_IoDiagHlfBr_Ext.pm' );

  # Create initial log entry
  my $nameAction_s = 'rba_IoDiagHlfBr_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for this module and validate them
  my $ecuc_ph = conf_process::Pop('rba_IoDiagHlfBr');

  if ( defined($ecuc_ph) )
  {
    my %ecucGeneral_h = GetGeneral( $nameAction_s, $ecuc_ph );
    my %ecucDevices_h = GetDevices( $nameAction_s, $ecuc_ph );
    my %ecucSignals_h = GetSignals( $dirScripts_s, $nameAction_s, $ecuc_ph, \%ecucDevices_h );

    # Create a hash, holding several counting informations
    my %cntrHash_h = (
      "ConfigSets", rba_IoDiagHlfBr_Ext::GetConfigSetCount( $nameAction_s, \%ecucSignals_h ),
      "HlfBrSignals", rba_IoDiagHlfBr_Ext::GetSignalCount( $nameAction_s,    \%ecucSignals_h )
    );

    if ($cntrHash_h{'HlfBrSignals'} > 0)
    {
      # Prepare the signals by allocating an index in the configuration data array (the same signal with the same
      # parameter settings gets the same index in the config table to reduce Flash consumption)
      $cntrHash_h{'ConfigDataArraySize'} =
        rba_IoDiagHlfBr_Ext::CalculateConfigDataArrayIndex( $nameAction_s, \%ecucSignals_h );

      # Invoke the actual generator methods
      GeneratePBcfgC( $nameAction_s, $dirScripts_s, $dirSources_s, \%ecucDevices_h, \%ecucSignals_h, \%cntrHash_h );
      GenerateCfgC( $nameAction_s, $dirScripts_s, $dirSources_s, \%ecucGeneral_h, \%ecucSignals_h, \%cntrHash_h,
        \%ecucDevices_h );
      GenerateCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucSignals_h, \%cntrHash_h );
      GeneratePBCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucGeneral_h, \%ecucSignals_h, \%cntrHash_h );
    }
    else
    {
      # No HlfBr signal configured -> deactivate module
      conf_process::Log("Found no HlfBr signal configured for diagnosis -> deactivating module");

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
  my $nameTemplateFile_s = 'rba_IoDiagHlfBr_Cfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagHlfBr', $dirSource_s . $nameTemplateFile_s );

  # Fill out the include section (tag: RBA_IODIAGHLFBR_CFG_INCLUDES), including device headers
  my $cfgIncludeSection_s = "";
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $deviceHeader_s  = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagHlfBr_DeviceHeader'};
    my $componentName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagHlfBr_DeviceCompName'};
    $cfgIncludeSection_s .= rba_IoDiagHlfBr_Ext::CreateInclude( $deviceHeader_s, $componentName_s );
  } ## end foreach my $nameDevice_s ( ...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_CFG_INCLUDES\/>\n/$cfgIncludeSection_s/;

  # Prepare the config data for all single half bridges of HlfBr signals
  # Default configuration
  my $cfgDiagSingleHlfBr_s .= "static const rba_IoDiagHlfBr_HlfBrCfg_tst diagSinglelHlfBrDefault_cst = ". "\n";
  $cfgDiagSingleHlfBr_s .= "{". "\n";
  $cfgDiagSingleHlfBr_s .= "    RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT,". "\n";
  $cfgDiagSingleHlfBr_s .= "    RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT,".  "\n";
  $cfgDiagSingleHlfBr_s .= "    0".  "\n";
  $cfgDiagSingleHlfBr_s .= "};". "\n" ."\n";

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

          my $numHlfBr_s = $ecucSignal_ph->{'rba_IoDiagHlfBr_numHlfBr'};

          my $halfBridge_hp =  $ecucSignal_ph->{'rba_IoDiagHlfBr_DiagHalfBridge'};

          my $shortNamDataset_s = $nameDataSet_s;
          $shortNamDataset_s =~ s/rba_IoDiagHlfBr_ConfigSet//;

          my $cfgDiagSingleHlfBrInnerSection_s = "static const rba_IoDiagHlfBr_HlfBrCfg_tst ".
           "diagSinglelHlfBr".$shortNamDataset_s.'_'.$nameSignal_s."_cast[".$numHlfBr_s."] = "."\n";

          $cfgDiagSingleHlfBrInnerSection_s .= "{". "\n";

          foreach my $halfBridge_s (keys (%{$halfBridge_hp}))
          {
            $cfgDiagSingleHlfBrInnerSection_s .= "    {". "\n";

            # Index of half bridge in diagnosis array
            $cfgDiagSingleHlfBrInnerSection_s .= "        ".$halfBridge_hp->{$halfBridge_s}->{'IndexDiag'}.","."\n";

            # Dem event - SCB
            if('NONE' ne $halfBridge_hp->{$halfBridge_s}->{'rba_IoDiagHlfBr_DiagDemEventSCB'})
            {
              $cfgDiagSingleHlfBrInnerSection_s .= "        ";
              $cfgDiagSingleHlfBrInnerSection_s .= rba_IoDiagHlfBr_Ext::GetDemEventIdentifier
                  ( $halfBridge_hp->{$halfBridge_s}->{'rba_IoDiagHlfBr_DiagDemEventSCB'} ).",";
              $cfgDiagSingleHlfBrInnerSection_s .= "\n";
            }
            else
            {
              $cfgDiagSingleHlfBrInnerSection_s .= "        RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT,". "\n";
            }

            # Dem event - SCG
            if('NONE' ne $halfBridge_hp->{$halfBridge_s}->{'rba_IoDiagHlfBr_DiagDemEventSCG'})
            {
              $cfgDiagSingleHlfBrInnerSection_s .= "        ";
              $cfgDiagSingleHlfBrInnerSection_s .= rba_IoDiagHlfBr_Ext::GetDemEventIdentifier
                 ( $halfBridge_hp->{$halfBridge_s}->{'rba_IoDiagHlfBr_DiagDemEventSCG'} );
              $cfgDiagSingleHlfBrInnerSection_s .= "\n";
            }
            else
            {
              $cfgDiagSingleHlfBrInnerSection_s .= "        RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT". "\n";
            }

            $cfgDiagSingleHlfBrInnerSection_s .= "    },". "\n";
          } ## end foreach my $halfBridge_s ...

          $cfgDiagSingleHlfBrInnerSection_s =~ s/,$//;
          $cfgDiagSingleHlfBrInnerSection_s .= "};"."\n\n";
          $cfgDiagSingleHlfBr_s .= $cfgDiagSingleHlfBrInnerSection_s;
          last;
        }
      } ## foreach my $nameSignal_s ...

      if($isIndexFound_s != 0)
      {
        last;
      }
    } ## foreach my $nameDataSet_s
  } ## for ( my $idxArray_s ...

  # Fill out the signal configuration section (tag: RBA_IODIAGHLFBR_CFG_LIST)
  my $cfgSignalsSection_s .= "CONST(rba_IoDiagHlfBr_SigCfg_tst, RBA_IODIAGHLFBR_CONST_UNSPECIFIED) " .
        "rba_IoDiagHlfBr_DiagSignalConfig_cast[RBA_IODIAGHLFBR_CONFIG_TABLE_ENTRIES] =" . "\n";
  $cfgSignalsSection_s .= "{" . "\n";
  my $cfgSignalsInnerSection_s .= "    { /* index 0 - entry used for call with signal w/o diagnosis configured */\n";
  $cfgSignalsInnerSection_s .= "        0," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT," . "\n";
  $cfgSignalsInnerSection_s .= "        &diagSinglelHlfBrDefault_cst," . "\n";
  $cfgSignalsInnerSection_s .= "        &rba_IoDiagHlfBr_DummyDeviceInterface_st," . "\n";
  $cfgSignalsInnerSection_s .= "        1" . "\n";
  $cfgSignalsInnerSection_s .= "    }," . "\n";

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
          "    { /* index $idxArray_s - $nameSignal_s($ecucSignal_ph->{'rba_IoDiagHlfBr_SignalIdentifier'}) " .
          "- $nameDataSet_s */" . "\n";
          my $device_s = $ecucSignal_ph->{'rba_IoDiagHlfBr_ConnectedTo'};
          my $deviceDescriptor_s      = $ecucDevices_ph->{$device_s}->{'rba_IoDiagHlfBr_DeviceDescName'};

          # create the signal macro for the device access
          my $signalMacro_s = "$ecucDevices_ph->{$device_s}->{'rba_IoDiagHlfBr_DeviceCompName'}";
          $signalMacro_s .= "Conf_";
          $signalMacro_s .= "$ecucDevices_ph->{$device_s}->{'rba_IoDiagHlfBr_DeviceCompName'}";
          $signalMacro_s .= "_SignalHlfBr_";
          $signalMacro_s .= "$nameSignal_s";

          $cfgSignalsInnerSection_s .= "        " . $signalMacro_s . ",\n";

          if ( defined( $ecucSignal_ph->{'rba_IoDiagHlfBr_DiagDemEventOL'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagHlfBr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagHlfBr_DiagDemEventOL'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT," . "\n";
          }

          if ( defined( $ecucSignal_ph->{'rba_IoDiagHlfBr_DiagDemEventOT'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagHlfBr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagHlfBr_DiagDemEventOT'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT," . "\n";
          }

          if ( defined( $ecucSignal_ph->{'rba_IoDiagHlfBr_DiagDemEventSCOL'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagHlfBr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagHlfBr_DiagDemEventSCOL'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT," . "\n";
          }

          if ( defined( $ecucSignal_ph->{'rba_IoDiagHlfBr_DiagDemEventUV'} ) )
          {
            $cfgSignalsInnerSection_s .= "        ";
            $cfgSignalsInnerSection_s .=
              rba_IoDiagHlfBr_Ext::GetDemEventIdentifier( $ecucSignal_ph->{'rba_IoDiagHlfBr_DiagDemEventUV'} );
            $cfgSignalsInnerSection_s .= ",\n";
          } ## end if ( defined( $ecucSignal_ph...
          else
          {
            $cfgSignalsInnerSection_s .= "        RBA_IODIAGHLFBR_CONF_NO_DEM_EVENT," . "\n";
          }

          #single half bridge configuration data
          my $shortNamDataset_s = $nameDataSet_s;
          $shortNamDataset_s =~ s/rba_IoDiagHlfBr_ConfigSet//;

          $cfgSignalsInnerSection_s .= "        "."diagSinglelHlfBr".$shortNamDataset_s.'_'.$nameSignal_s."_cast," . "\n";


          #array of points to device driver functions
          $cfgSignalsInnerSection_s .= "        &" . "$deviceDescriptor_s, /* Device: $device_s */" . "\n";

          #number of single half bridges
          $cfgSignalsInnerSection_s .= "        ".$ecucSignals_ph->{$nameDataSet_s}->{$nameSignal_s}
               ->{'rba_IoDiagHlfBr_numHlfBr'}."\n";
          $cfgSignalsInnerSection_s .= "    }," . "\n";

          last;
        } ## end if ( ( $idxArray_s == ...
      } ## end foreach my $nameSignal_s ( ...
    } ## end foreach my $nameDataSet_s (...
  } ## end for ( my $idxArray_s = ...

  $cfgSignalsInnerSection_s =~ s/,$//;
  $cfgSignalsSection_s .= $cfgSignalsInnerSection_s;
  $cfgSignalsSection_s .= "};" . "\n";

  my $cfgLst_s = $cfgDiagSingleHlfBr_s.$cfgSignalsSection_s;

  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_CFG_LIST\/>\n/$cfgLst_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagHlfBr_Cfg.c';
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
  my $nameTemplateFile_s = 'rba_IoDiagHlfBr_Cfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagHlfBr', $dirSource_s . $nameTemplateFile_s );

  # Fill out the RBA_IODIAGHLFBR_SW_VERSIONS section
  my $swVersions_s = rba_IoDiagHlfBr_Ext::CreateDefine('RBA_IODIAGHLFBR_SW_MAJOR_VERSION',
                                                      RBA_IODIAGHLFBR_SW_MAJOR_VERSION);
  $swVersions_s .= rba_IoDiagHlfBr_Ext::CreateDefine('RBA_IODIAGHLFBR_SW_MINOR_VERSION',
                                                      RBA_IODIAGHLFBR_SW_MINOR_VERSION);
  $swVersions_s .= rba_IoDiagHlfBr_Ext::CreateDefine('RBA_IODIAGHLFBR_SW_PATCH_VERSION',
                                                      RBA_IODIAGHLFBR_SW_PATCH_VERSION);
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_SW_VERSIONS\/>\n/$swVersions_s/;

  # Fill out the RBA_IODIAGHLFBR_CFG_VERSION_INFO_API setting
  my $ecucVersionInfoApi_s = ( $ecucGeneral_ph->{'rba_IoDiagHlfBr_VersionInfoApi'} != 0 ) ? 'STD_ON' : 'STD_OFF';
  $ecucVersionInfoApi_s = rba_IoDiagHlfBr_Ext::CreateDefine( 'RBA_IODIAGHLFBR_VERSION_INFO_API',
                                                              $ecucVersionInfoApi_s );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_CFG_VERSION_INFO_API\/>\n/$ecucVersionInfoApi_s/;

  # Fill out the RBA_IODIAGHLFBR_CFG_DEV_ERROR_DETECT setting
  my $ecucDevErrorDetect_s = ( $ecucGeneral_ph->{'rba_IoDiagHlfBr_DevErrorDetect'} != 0 ) ? 'STD_ON' : 'STD_OFF';
  $ecucDevErrorDetect_s = rba_IoDiagHlfBr_Ext::CreateDefine( 'RBA_IODIAGHLFBR_DEV_ERROR_DETECT',
                                                              $ecucDevErrorDetect_s );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_CFG_DEV_ERROR_DETECT\/>\n/$ecucDevErrorDetect_s/;

  # Fill out the #define section (tag: RBA_IODIAGHLFBR_CFG_DEFINES)
  my $defineSection_s = rba_IoDiagHlfBr_Ext::CreateDefine( 'RBA_IODIAGHLFBR_NUM_SIGNALS',
                                                           $cntrHash_ph->{'HlfBrSignals'} );
  $defineSection_s .=
    rba_IoDiagHlfBr_Ext::CreateDefine( 'RBA_IODIAGHLFBR_CONFIG_TABLE_ENTRIES',
                                       $cntrHash_ph->{'ConfigDataArraySize'} );
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_CFG_DEFINES\/>\n/$defineSection_s/;

  # Fill out the #define section (tag: RBA_IODIAGHLFBR_CFG_VARIABLES)
  my $variablesSection_s .= "extern CONST(rba_IoDiagHlfBr_SigCfg_tst, RBA_IODIAGHLFBR_CONST_UNSPECIFIED)\n".
  "rba_IoDiagHlfBr_DiagSignalConfig_cast[RBA_IODIAGHLFBR_CONFIG_TABLE_ENTRIES];"
    . "\n";

  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_CFG_VARIABLES\/>\n/$variablesSection_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagHlfBr_Cfg.h';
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

  # Create empty file rba_IoDiagHlfBr_PBcfg.c
  my $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  my $nameGenFile_s     = 'rba_IoDiagHlfBr_PBcfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirSource_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagHlfBr_PBcfg.h
  $contentsGenFile_s = "#ifndef RBA_IODIAGHLFBR_PBCFG_H\n#define RBA_IODIAGHLFBR_PBCFG_H\n";
  $contentsGenFile_s .= "/* Empty file due to deactivated component */\n";
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s     = 'rba_IoDiagHlfBr_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirHeader_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagHlfBr_Cfg.c
  $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  $nameGenFile_s     = 'rba_IoDiagHlfBr_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirSource_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file rba_IoDiagHlfBr_Cfg.h
  $contentsGenFile_s = "#ifndef RBA_IODIAGHLFBR_CFG_H\n#define RBA_IODIAGHLFBR_CFG_H\n";
  $contentsGenFile_s .= rba_IoDiagHlfBr_Ext::CreateDefine( 'RBA_IODIAGHLFBR_CFG_MODULE_ACTIVE', 'STD_OFF' );
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s = 'rba_IoDiagHlfBr_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirHeader_s . $nameGenFile_s, $contentsGenFile_s );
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
  my $nameTemplateFile_s = 'rba_IoDiagHlfBr_PBcfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagHlfBr', $dirSource_s . $nameTemplateFile_s );

  # Fill out the devices include section (tag: RBA_IODIAGHLFBR_PBCFG_DEVICE_INCLUDES)
  my $deviceIncludeSection_s = "";
  foreach my $nameDevice_s ( sort( keys( %{$ecucDevices_ph} ) ) )
  {
    my $deviceHeader_s  = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagHlfBr_DeviceHeader'};
    my $componentName_s = $ecucDevices_ph->{$nameDevice_s}->{'rba_IoDiagHlfBr_DeviceCompName'};
    $deviceIncludeSection_s .= rba_IoDiagHlfBr_Ext::CreateInclude( $deviceHeader_s, $componentName_s );
  } ## end foreach my $nameDevice_s ( ...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_PBCFG_DEVICE_INCLUDES\/>\n/$deviceIncludeSection_s/;

  # Fill out the datasets ID section (tag: RBA_IODIAGHLFBR_ID_PBCFG_DATASETS)
  my $datasetId_s = "";
  my $datasetIdValue_s = 0;
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $datasetId_s .= "CONST(rba_IoDiagHlfBr_ConfigType, RBA_IODIAGHLFBR_CONST_8) " . $nameDataSet_s .
    " = " . $datasetIdValue_s . ";\n";

    $datasetIdValue_s = $datasetIdValue_s + 1;
  } ## end foreach my $nameDataSet_s (...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  my $signalTablesSection_s = "";
  if ( $cntrHash_ph->{'HlfBrSignals'} > 0 )
  {
    # Fill out the postbuild selectable signal tables section
    my $signalTablesInnerSection_s = "";
    foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
    {
      my $signalDataSetName_s = rba_IoDiagHlfBr_Ext::GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );
      $signalTablesSection_s .=
        "static CONST(uint16, RBA_IODIAGHLFBR_CONST_16) signalTableHlfBr" . $signalDataSetName_s . "_cau16" .
        "[RBA_IODIAGHLFBR_NUM_SIGNALS] =" . "\n";
      $signalTablesSection_s .= "{" . "\n";
      for ( my $idxLoop_s = 0; $idxLoop_s < $cntrHash_ph->{'HlfBrSignals'}; $idxLoop_s++ )
      {
        my $isSignalFound_s = 0;

        # loop over the signals to find the matching for this array index
        foreach my $nameSignal_s ( ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s} } ) ) ) )
        {
          if ( $idxLoop_s == $ecucSignals_ph->{$nameDataSet_s}->{$nameSignal_s}->{'rba_IoDiagHlfBr_SignalIdentifier'} )
          {
            # matching signal found, write the index of the signal configuration data in the file
            $signalTablesInnerSection_s .= "    " . $ecucSignals_ph->{$nameDataSet_s}->{$nameSignal_s}->{'ArrayIndex'}.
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
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_PBCFG_SIGNALTABLES\/>\n/$signalTablesSection_s/;

  # Fill out the postbuild selectable configuration data sets section
  my $datasetsSection_s = "";
  $datasetsSection_s .= "CONST(rba_IoDiagHlfBr_PbConfig_tst, RBA_IODIAGHLFBR_CONST_UNSPECIFIED)\n"
  . "rba_IoDiagHlfBr_ConfigSet_cast [RBA_IODIAGHLFBR_CONFIGSETCOUNT] =\n";
  $datasetsSection_s .= "{" . "\n";
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    my $signalDataSetName_s = rba_IoDiagHlfBr_Ext::GetPostBuildConfigSetID( $nameAction_s, $nameDataSet_s );
    $datasetsSection_s .= "    {" . "\n";
    if ( $cntrHash_ph->{'HlfBrSignals'} > 0 )
    {
      $datasetsSection_s .= "        signalTableHlfBr" . $signalDataSetName_s . "_cau16" . "\n";
    }
    else
    {
      $datasetsSection_s .= "        NULL_PTR" . "\n";
    }
    $datasetsSection_s .= "    }," . "\n";
  } ## end foreach my $nameDataSet_s (...
  $datasetsSection_s .= "};" . "\n";
  $datasetsSection_s =~ s/},\n}/}\n}/ ;
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_PBCFG_CONFIGSET_DATA\/>\n/$datasetsSection_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagHlfBr_PBcfg.c';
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
  my $nameTemplateFile_s = 'rba_IoDiagHlfBr_PBcfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagHlfBr', $dirSource_s . $nameTemplateFile_s );

  # Fill out the #define section (tag: RBA_IODIAGHLFBR_PBCFG_DEFINES)
  my $defineSection_s = "";
  $defineSection_s = rba_IoDiagHlfBr_Ext::CreateDefine( 'RBA_IODIAGHLFBR_CONFIGSETCOUNT',
    $cntrHash_ph->{'ConfigSets'} );

  my @nameDataSets_a = sort ( keys( %{$ecucSignals_ph} ) );

  if ($#nameDataSets_a > 0)
  {
    foreach my $nameDataSet_s ( sort(keys( %{$ecucSignals_ph} ) ) )
    {
      my $configset_s = $nameDataSet_s;
      $configset_s =~ s/ConfigSet/Config/;
      $defineSection_s .= rba_IoDiagHlfBr_Ext::CreateDefine( $configset_s, $nameDataSet_s );
    }
  }
  else
  {
    $defineSection_s .= rba_IoDiagHlfBr_Ext::CreateDefine( 'rba_IoDiagHlfBr_Config', $nameDataSets_a[0] );
  }

  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_PBCFG_DEFINES\/>\n/$defineSection_s/;

  # Fill out the datasets ID section (tag: RBA_IODIAGHLFBR_ID_PBCFG_DATASETS)
  my $datasetId_s = "";
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $datasetId_s .= "extern CONST(rba_IoDiagHlfBr_ConfigType, RBA_IODIAGHLFBR_CONST_8) " . $nameDataSet_s .
    ";\n";
  } ## end foreach my $nameDataSet_s (...
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_ID_PBCFG_DATASETS\/>\n/$datasetId_s/;

  # Fill out the dataset array (tag: RBA_IODIAGHLFBR_PBCFG_DATASETS)
  my $datasetTable_s = "";
  $datasetTable_s = "extern CONST(rba_IoDiagHlfBr_PbConfig_tst, RBA_IODIAGHLFBR_CONST_UNSPECIFIED)\n"
  . "rba_IoDiagHlfBr_ConfigSet_cast [RBA_IODIAGHLFBR_CONFIGSETCOUNT];\n";
  $contentsGenFile_s =~ s/<\/RBA_IODIAGHLFBR_PBCFG_DATASETS\/>\n/$datasetTable_s/;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagHlfBr_PBcfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GeneratePBCfgH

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
  my $ecucDevice_pa = $ecuc_ph->{'rba_IoDiagHlfBr_Device'};
  if ( !defined($ecucDevice_pa) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No device information found in ECU configuration parameters!");
  }
  %result_h =
    rba_IoDiagHlfBr_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDevice_pa, 'rba_IoDiagHlfBr_Device',
    'rba_IoDiagHlfBr_Device__KEY' );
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
    my $ecucDeviceCompName_ph = $ecucDevice_ph->{'rba_IoDiagHlfBr_DeviceCompName'};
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
    $resultDevice_h{'rba_IoDiagHlfBr_DeviceCompName'} = $ecucDeviceCompName_s;

    # Validate and store device descriptor name
    my $ecucDeviceDescName_ph = $ecucDevice_ph->{'rba_IoDiagHlfBr_DeviceDescName'};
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
    $resultDevice_h{'rba_IoDiagHlfBr_DeviceDescName'} = $ecucDeviceDescName_s;

    # Validate and store device header file name
    my $ecucDeviceHeader_ph = $ecucDevice_ph->{'rba_IoDiagHlfBr_DeviceHeader'};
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
    $resultDevice_h{'rba_IoDiagHlfBr_DeviceHeader'} = $ecucDeviceHeader_s;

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
  my $ecucGeneral_ph = $ecuc_ph->{'rba_IoDiagHlfBr_General'};
  if ( !defined($ecucGeneral_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No general section found in ECU configuration parameters!");
  }

  # Validate and store the version info API switch
  my $ecucVersionInfoApi_ph = $ecucGeneral_ph->{'rba_IoDiagHlfBr_VersionInfoApi'};
  if ( !defined($ecucVersionInfoApi_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No version info API setting found!");
  }
  $result_h{'rba_IoDiagHlfBr_VersionInfoApi'} = conf_process::GetBoolean( $ecucVersionInfoApi_ph->{'content'} );

  # Validate and store the development error detection switch
  my $ecucDevErrorDetect_ph = $ecucGeneral_ph->{'rba_IoDiagHlfBr_DevErrorDetect'};
  if ( !defined($ecucDevErrorDetect_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No development error detection setting found!");
  }
  $result_h{'rba_IoDiagHlfBr_DevErrorDetect'} = conf_process::GetBoolean( $ecucDevErrorDetect_ph->{'content'} );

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
  my $dirScripts_s = $_[0];
  my $nameAction_s = $_[1];
  my $ecuc_ph      = $_[2];
  my $devices_ph   = $_[3];
  my %result_h;

  # Include additional helper routines for this action
  my @xBctOwnArtefacts_a = conf_process::GetArtefacts();
  foreach my $xOwnArtefact (@xBctOwnArtefacts_a)
  {
    print $xOwnArtefact. "\n";
    if ($xOwnArtefact =~ m/rba_IoSrvLib_Ext\.pm/)
    {
      require ($xOwnArtefact);
      last;
    }
  }

  # Get the ECUC values
  if ( !defined($ecuc_ph) )
  {
    conf_process::Exit("ERROR ($nameAction_s): No ECU configuration values found!");
  }

  # Get the configuration data sets from ECUC values and store them in normalized form
  my $ecucDataSets_pa = $ecuc_ph->{'rba_IoDiagHlfBr_ConfigSet'};

  my %ecucDataSetsSignals_h =
    rba_IoDiagHlfBr_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoDiagHlfBr_ConfigSet',
    'rba_IoDiagHlfBr_ConfigSet__KEY' );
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
      my $ecucSignals_pa = $ecucDataSetsSignals_h{$nameDataSet_s}->{'rba_IoDiagHlfBr_Signal'};
      my %ecucSignals_h  =
        rba_IoDiagHlfBr_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucSignals_pa, 'rba_IoDiagHlfBr_Signal',
        'rba_IoDiagHlfBr_Signal__KEY' );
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
        my $halfBridgeConnectedTo_s = '';

        # Get and validate diagnosis container
        if ( defined( $ecucSignal_ph->{'rba_IoDiagHlfBr_Diag'}->{'rba_IoDiagHlfBr_Diag__KEY'} ) )
        {
          $ecucSignal_h{'DiagnosisRequested'} = "1";

          # Validate and store electric fault assignments
          my @diagFaultDemEventParameters_a = (
            'rba_IoDiagHlfBr_DiagDemEventSCOL', 'rba_IoDiagHlfBr_DiagDemEventOL',
            'rba_IoDiagHlfBr_DiagDemEventOT',   'rba_IoDiagHlfBr_DiagDemEventUV'
          );

          foreach my $diagFaultDemEventParameter_s (@diagFaultDemEventParameters_a)
          {
            my $diagFaultDemEvent_s;
            $diagFaultDemEvent_s = $ecucSignal_ph->{'rba_IoDiagHlfBr_Diag'}->
              {$diagFaultDemEventParameter_s}->{'content'};
            if ( defined($diagFaultDemEvent_s) )
            {
              $diagFaultDemEvent_s =~ /.*\/([^\/]+$)/;
              $ecucSignal_h{$diagFaultDemEventParameter_s} = $1;
            }
          } ## end foreach my $diagFaultDemEventParameter_s...

          # Sort array of hash of single half bridge data
          my $ecucDataSingleHlfBr_pa = $ecucSignal_ph->{'rba_IoDiagHlfBr_Diag'}->{'rba_IoDiagHlfBr_DiagHalfBridge'};
          my @ecucDataSingleHlfBr_a = rba_IoSrvLib_Ext::SortArrayOfHashesByContentValue(
          $ecucDataSingleHlfBr_pa, 'rba_IoDiagHlfBr_ConnectedTo');

          # Add the index of single half bridge in diagnosis array
          for (my $index = 0; $index <= $#ecucDataSingleHlfBr_a; $index++)
          {
            $ecucDataSingleHlfBr_a[$index]->{'IndexDiag'}->{'content'} = $index;
          }

          # Normalize the data of single half bridge to a hash
          my %ecucDataSingleHlfBr_h = rba_IoDiagHlfBr_Ext::GetHashFromKeyedArray(
          $nameAction_s, $ecucDataSingleHlfBr_pa, 'rba_IoDiagHlfBr_DiagHalfBridge',
          'rba_IoDiagHlfBr_DiagHalfBridge__KEY' );

          # Get the number of single half bridges
          my $numHlfBr = keys(%ecucDataSingleHlfBr_h);
          $ecucSignal_h{'rba_IoDiagHlfBr_numHlfBr'} = $numHlfBr;

          my %stageId_h = (); # hash to store the stage Id of single half bridges

          if( $numHlfBr > 0 )
          {
            my %halfBridge_h;
            # Validate and store electric fault assignments for each signal half bridge
            my @diagHflBrFaultDemEventParameters_a = (
            'rba_IoDiagHlfBr_DiagDemEventSCB', 'rba_IoDiagHlfBr_DiagDemEventSCG'
            );

            foreach my $dataSingleHalfBridge_s ( keys(%ecucDataSingleHlfBr_h) )
            {
              # Validate ConnectedTo of each single half bridge
              if(! defined ($ecucDataSingleHlfBr_h{$dataSingleHalfBridge_s}->
                {'rba_IoDiagHlfBr_ConnectedTo'}->{'content'}))
              {
                conf_process::Exit("ERROR ($nameAction_s): rba_IoDiagHlfBr_ConnectedTo is not configured".
                  " for the single half bridge \"$dataSingleHalfBridge_s\"".
                  " of the signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!");
              }
              else
              {
                my $connectedTo_s = $ecucDataSingleHlfBr_h{$dataSingleHalfBridge_s}->
                  {'rba_IoDiagHlfBr_ConnectedTo'}->{'content'};

                # ConnectedTo string must be in the format DevType_DevId_StageId
                if( $connectedTo_s !~ m/^[A-Z][A-Za-z0-9]*_\d{2}_\d{2}$/ )
                {
                  conf_process::Exit("ERROR ($nameAction_s): rba_IoDiagHlfBr_ConnectedTo of the single half bridge".
                    " \"$dataSingleHalfBridge_s\" of the signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"".
                    " does not match the pattern DevType_DevId_StageId! Devid and StageId must be in 2-digit format!");
                }
                else
                {
                  $connectedTo_s =~ /^([A-Z][A-Za-z0-9]*)_\d{2}_(\d{2})$/;

                  # Check DevType of all single half bridges must be the same
                  # DevId will be checked by IoExtDev
                  if( $halfBridgeConnectedTo_s eq '' )
                  {
                    $halfBridgeConnectedTo_s = $1;
                  }
                  elsif( $halfBridgeConnectedTo_s ne $1 )
                  {
                    conf_process::Exit("ERROR ($nameAction_s): DevType of all single half bridges".
                      " of the signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" are not the same!");
                  }

                  # Check stage Id must be different
                  if(! exists ( $stageId_h{$2} ) )
                  {
                    $stageId_h{$2} = $2;
                  }
                  else
                  {
                    conf_process::Exit("ERROR ($nameAction_s): the stage id of single half bridges".
                      "  of the signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" is the same!");
                  }

                  # Store the diagnosis index
                  $halfBridge_h{$dataSingleHalfBridge_s}->{'IndexDiag'} = $ecucDataSingleHlfBr_h
                  {$dataSingleHalfBridge_s}->{'IndexDiag'}->{'content'};
                }
              } ## else if(! defined ($ecucDataSingleHlfBr_h{ ...

              # Validate Dem event of SCB and SCG for each single half bridge
              foreach my $diagHlfBrFaultDemEventParameter_s (@diagHflBrFaultDemEventParameters_a)
              {
                my $diagHlfBrFaultDemEvent_s;
                $diagHlfBrFaultDemEvent_s = $ecucDataSingleHlfBr_h{$dataSingleHalfBridge_s}
                ->{$diagHlfBrFaultDemEventParameter_s}->{'content'};
                if ( defined($diagHlfBrFaultDemEvent_s) )
                {
                  $diagHlfBrFaultDemEvent_s =~ /.*\/([^\/]+$)/;
                  $halfBridge_h{$dataSingleHalfBridge_s}->{$diagHlfBrFaultDemEventParameter_s} = $1;
                }
                else
                {
                  $halfBridge_h{$dataSingleHalfBridge_s}->{$diagHlfBrFaultDemEventParameter_s} = 'NONE';
                }
              } ## end foreach my $diagHlfBrFaultDemEventParameter_s...

            } ## end foreach my $dataSingleHalfBridge_s

            # Store the validated data for all single half bridges of a bundle
            $ecucSignal_h{'rba_IoDiagHlfBr_DiagHalfBridge'} = \%halfBridge_h;

          } ## end if ( $numHlfBr ...
          else
          {
            conf_process::Exit("ERROR ($nameAction_s): the diagnostic is enabled but no single half bridge".
              " is configured for "."signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!");
          } ## end else ( $numHlfBr ...

        } ## end if ( defined( $ecucSignal_ph...
        else
        {
          $ecucSignal_h{'DiagnosisRequested'} = "0";
        }

        # Validate and store connectors
        my $ecucSignalConnectedTo_s = $ecucSignal_ph->{'rba_IoDiagHlfBr_ConnectedTo'}->{'content'};
        if ( !defined($ecucSignalConnectedTo_s) )
        {
          conf_process::Exit( "ERROR ($nameAction_s): No connection information found for " .
          "signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"!" );
        } ## end if ( !defined($ecucSignalConnectedTo_pa...

        # Check whether each connection matches the connection pattern
        my $ecuDeviceType_s = '';
        if ( $ecucSignalConnectedTo_s !~ m/(^[A-Z][A-Z,a-z,0-9]*?)_.*/ )
        {
          conf_process::Exit( "ERROR ($nameAction_s): The connection " .
            "specification \"$ecucSignalConnectedTo_s\" of signal \"$nameSignal_s\" in " .
            "data set \"$nameDataSet_s\" does not match the pattern for valid connection specifications!"  );
        } ## end if ( $ecucSignalConnectedTo_s...
        else
        {
          $ecuDeviceType_s =  $1;
        } ## end else ( $ecucSignalConnectedTo_s...

        # Check the connection only if diagnostic support is requested
        if( $ecucSignal_h{'DiagnosisRequested'} eq '1' )
        {
          if ( !exists( $devices_ph->{$ecuDeviceType_s} ) )
          {
            conf_process::Exit("ERROR ($nameAction_s): The device type \"$ecuDeviceType_s\" configured " .
              "for signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" does not exist in this project!"  );
          } ## end if ( !exists( $devices_ph...

          if( $ecuDeviceType_s ne $halfBridgeConnectedTo_s )
          {
            conf_process::Exit("ERROR ($nameAction_s): DevType and DevId of connector string".
            " \"$ecucSignalConnectedTo_s\" of HlfBr bundle signal \"$nameSignal_s\" in data set \"$nameDataSet_s\"".
            " does not match with those \"$halfBridgeConnectedTo_s\" at single half bridges!"  );
          }
        }
        $ecucSignal_h{'rba_IoDiagHlfBr_ConnectedTo'} = $ecuDeviceType_s;

        # Validate and store signal identifier setting
        my $ecucSignalIdentifier_ph = $ecucSignal_ph->{'rba_IoDiagHlfBr_SignalIdentifier'};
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
          $ecucSignal_h{'rba_IoDiagHlfBr_SignalIdentifier'} = $ecucSignalIdentifier_s;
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

