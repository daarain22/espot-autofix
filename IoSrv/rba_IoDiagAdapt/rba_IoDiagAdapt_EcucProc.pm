#
###################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
###################################################################################################
#

package rba_IoDiagAdapt_EcucProc;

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
  require( $dirScripts_s . 'rba_IoDiagAdapt_Ext.pm' );

  # Create initial log entry
  my $nameAction_s = 'rba_IoDiagAdapt_Generate';
  conf_process::Log("Starting action \"$nameAction_s\".");

  # Get the ECUC values for rba_IoDiagPs and validate them
  my $ecucPs_ph = conf_process::Pop('rba_IoDiagPs');
  if ( defined($ecucPs_ph) )
  {
    my %ecucDevices_h = GetDevices( $nameAction_s, $ecucPs_ph );
    my %ecucSignals_h = GetSignals( $nameAction_s, $ecucPs_ph, \%ecucDevices_h );

    # Invoke the actual generator methods
    GeneratePmdCfgH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucSignals_h );
    GeneratePmdCfgC( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucSignals_h );
    GeneratePmdH( $nameAction_s, $dirScripts_s, $dirHeaders_s );
    GenerateReportFile( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucSignals_h );
    GeneratePmdAutoConfH( $nameAction_s, $dirScripts_s, $dirHeaders_s, \%ecucSignals_h );
  } ## end if ( defined($ecucPs_ph...
  else
  {

    # No EcucValues present for this module -> deactivate module
    conf_process::Log("Found empty rba_IoDiagPs module configuration -> deactivating module");

    GenerateEmptyFiles( $nameAction_s, $dirHeaders_s );
  } ## end else [ if ( defined($ecucPs_ph...

  # Create final log entry
  conf_process::Log("");
} ## end sub Generate

###################################################################################################
# Generate methods
###################################################################################################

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

  # Create empty file rba_IoDiagAdapt_Pmd_Cfg.c
  my $contentsGenFile_s = "/* Empty file due to deactivated component */\n";
  my $nameGenFile_s     = 'rba_IoDiagAdapt_Pmd_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagAdapt_Pmd_Cfg.h
  $contentsGenFile_s = "#ifndef RBA_IODIAGADAPT_PMD_CFG_H\n#define RBA_IODIAGADAPT_PMD_CFG_H\n";
  $contentsGenFile_s .= "/* Empty file due to deactivated component */\n";
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s     = 'rba_IoDiagAdapt_Pmd_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create file pmd.h
  $contentsGenFile_s = "#ifndef PMD_H\n#define PMD_H\n";
  $contentsGenFile_s .= "/* Empty file due to deactivated component */\n";
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s     = 'pmd.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagAdapt_Report.txt
  $contentsGenFile_s = "Empty file due to deactivated component\n";
  $nameGenFile_s     = 'rba_IoDiagAdapt_Report.txt';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

  # Create empty file rba_IoDiagAdapt_pmd_auto_conf.h
  $contentsGenFile_s = "#ifndef RBA_IODIAGADAPT_PMD_AUTO_CONF_H\n#define RBA_IODIAGADAPT_PMD_AUTO_CONF_H\n";
  $contentsGenFile_s .= "/* Empty file due to deactivated component */\n";
  $contentsGenFile_s .= "#endif\n";
  $nameGenFile_s     = 'rba_IoDiagAdapt_pmd_auto_conf.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );

} ## end sub GenerateEmptyFiles

#---------------------------------------------------------------------------------------------------
#
# GeneratePmdCfgC
#
# Generates the output file rba_IoDiagAdapt_Pmd_Cfg.c (similar to former pmd_Auto_conf.c)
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
sub GeneratePmdCfgC
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucSignals_ph   = $_[3];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagAdapt_Pmd_Cfg.ct';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagAdapt', $dirSource_s . $nameTemplateFile_s );

  my @includeFiles_a;
  my $ecucSignalIdentifier_s;

  #-------------------------------------------------------------------------------------------
  # Make the code section
  #-------------------------------------------------------------------------------------------
  my $codeSection_s = "";
  $codeSection_s .= "CONST(Pmd_SignalInfo_t, RBA_IODIAGADAPT_CONST_UNSPECIFIED) Pmd_SignalInfo_cast[ RBA_IODIAGADAPT_PMD_SIGNAL_COUNT ] =\n";
  $codeSection_s .= "{" . "\n";
  my $innerCodeSection_s = "";
  if ( keys( %{$ecucSignals_ph} ) > 0 )
  {
    my $firstDataSet = ( sort( keys( %{$ecucSignals_ph} ) ) )[0];

    my @signalTypes_a = ( "Cdrv", "Dio", "Pwm" );
    foreach my $signalType_s (@signalTypes_a)
    {

      foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$firstDataSet}->{$signalType_s} } ) ) )
      {
        my $isSignalDiagnosisRelevant_s = 0;

        foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
        {
          my $ecucSignal_ph    = $ecucSignals_ph->{$nameDataSet_s}->{$signalType_s}->{$nameSignal_s};
          my $ecucSignalDiag_s = $ecucSignal_ph->{'DiagnosisRequested'};

          if ( $signalType_s eq 'Dio' )
          {
            my $ecucSignalDirection_s           = $ecucSignal_ph->{'rba_IoDiagPs_Direction'};
            my $ecucSignalDirectionChangeable_s = $ecucSignal_ph->{'rba_IoDiagPs_DirectionChangeable'};
            $ecucSignalIdentifier_s = $ecucSignal_ph->{'rba_IoDiagPs_SignalIdentifier'};
            if (
              rba_IoDiagAdapt_Ext::IsDioSignalDiagnosisRelevant( $ecucSignalDiag_s, $ecucSignalDirection_s,
                $ecucSignalDirectionChangeable_s ) == 1
              )
            {
              $isSignalDiagnosisRelevant_s = 1;
              last;
            }
          }
          if ( $signalType_s eq 'Pwm' || $signalType_s eq 'Cdrv' )
          {
            $ecucSignalIdentifier_s = $ecucSignal_ph->{'rba_IoDiagPs_SignalIdentifier'};
            if( defined($ecucSignal_ph->{'DiagnosisRequested'}) )
            {
              if ( $ecucSignal_ph->{'DiagnosisRequested'} == 1 )
              {
                $isSignalDiagnosisRelevant_s = 1;
                last;
              }
            }
          }

        }

        if ( $isSignalDiagnosisRelevant_s == 1 )
        {
          $innerCodeSection_s .= "    { /* $nameSignal_s */" . "\n";
          if ( $signalType_s eq 'Dio' )
          {
            $innerCodeSection_s .= "        " . $ecucSignalIdentifier_s . ",\n";
            $innerCodeSection_s .= "        RBA_IODIAGADAPT_PMD_SIGNALTYPE_DIO" . "\n";
          }
          if ( $signalType_s eq 'Pwm' )
          {
            $innerCodeSection_s .= "        " . $ecucSignalIdentifier_s . ",\n";
            $innerCodeSection_s .= "        RBA_IODIAGADAPT_PMD_SIGNALTYPE_PWM" . "\n";
          }
          if ( $signalType_s eq 'Cdrv' )
          {
            $innerCodeSection_s .= "        " . $ecucSignalIdentifier_s . ",\n";
            $innerCodeSection_s .= "        RBA_IODIAGADAPT_PMD_SIGNALTYPE_CDRV" . "\n";
          }
          $innerCodeSection_s .= "    }," . "\n";
        }
      }
    }

    $innerCodeSection_s =~ s/,$//;
  } ## end if ( keys( %{$ecucSignals_ph...
      # check for empty innerCodeSection_s
  if ( 0 == length($innerCodeSection_s) )
  {

    # innerCodeSection_s is empty - provide valid initializer
    $codeSection_s .= "  /* Provide a default initializer to avoid break in mdgb */\n";
    $codeSection_s .= "  { 0, 0 }\n";
  }
  else
  {

    # innerCodeSection_s contains something
    $codeSection_s .= $innerCodeSection_s;
  }
  $codeSection_s .= "};" . "\n";
  $contentsGenFile_s =~ s/<\/PMD_CODE_SECTION\/>\n/$codeSection_s/g;

  #-------------------------------------------------------------------------------------------
  # Make the include section
  #-------------------------------------------------------------------------------------------
  my $includeSection_s = "";

  # delete multiple entries in the array
  my %temp;
  @temp{@includeFiles_a} = ();
  @includeFiles_a = sort keys %temp;
  for ( my $loopVar_s = 0; $loopVar_s <= $#includeFiles_a; $loopVar_s++ )
  {
    $includeSection_s .= "#include \"" . $includeFiles_a[$loopVar_s] . "\"\n";
  }
  $contentsGenFile_s =~ s/<\/RBA_IODIAGADAPT_CFG_INCLUDES\/>\n/$includeSection_s/g;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagAdapt_Pmd_Cfg.c';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GeneratePmdCfgC

#---------------------------------------------------------------------------------------------------
#
# GeneratePmdCfgH
#
# Generates the output file rba_IoDiagAdapt_Pmd_Cfg.h (similar to former pmd_Auto_conf.h)
#
# parameters:
# 0: Name of the invoking action
# 1: Source directory of the template file for this generator
# 2: Destination directory for the generated file
# 3: Reference to (already prepared) signal information
# 4: Reference to (already prepared) Cdrv signal information
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GeneratePmdCfgH
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucSignals_ph   = $_[3];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagAdapt_Pmd_Cfg.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagAdapt', $dirSource_s . $nameTemplateFile_s );

  #-------------------------------------------------------------------------------------------
  # Make the signal defines
  #-------------------------------------------------------------------------------------------
  my $signalSection_s        = "";
  my $numSignalNameDefines_s = 0;

  # Pmd signal defines based on Dio and Pwm signals
  if ( keys( %{$ecucSignals_ph} ) > 0 )
  {
    my $firstDataSet = ( sort( keys( %{$ecucSignals_ph} ) ) )[0];

    my @signalTypes_a = ( "Cdrv", "Dio", "Pwm" );
    foreach my $signalType_s (@signalTypes_a)
    {

      foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$firstDataSet}->{$signalType_s} } ) ) )
      {
        my $isSignalDiagnosisRelevant_s = 0;

        foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
        {
          my $ecucSignal_ph    = $ecucSignals_ph->{$nameDataSet_s}->{$signalType_s}->{$nameSignal_s};
          my $ecucSignalDiag_s = $ecucSignal_ph->{'DiagnosisRequested'};

          if ( $signalType_s eq 'Dio' )
          {
            my $ecucSignalDirection_s           = $ecucSignal_ph->{'rba_IoDiagPs_Direction'};
            my $ecucSignalDirectionChangeable_s = $ecucSignal_ph->{'rba_IoDiagPs_DirectionChangeable'};
            if (
              rba_IoDiagAdapt_Ext::IsDioSignalDiagnosisRelevant( $ecucSignalDiag_s, $ecucSignalDirection_s,
                $ecucSignalDirectionChangeable_s ) == 1
              )
            {
              $isSignalDiagnosisRelevant_s = 1;
              last;
            }
          }
          if ( $signalType_s eq 'Pwm' || $signalType_s eq 'Cdrv' )
          {
            if( defined($ecucSignal_ph->{'DiagnosisRequested'}) )
            {
              if ( $ecucSignal_ph->{'DiagnosisRequested'} == 1 )
              {
                $isSignalDiagnosisRelevant_s = 1;
                last;
              }
            }
          }

        }

        if ( $isSignalDiagnosisRelevant_s == 1 )
        {
          $signalSection_s .= rba_IoDiagAdapt_Ext::CreateDefine( "rba_IoDiagAdapt_PmdSignal_" . "$nameSignal_s",
            $numSignalNameDefines_s );
          $numSignalNameDefines_s++;
        }

      }

    }

  } ## end if ( keys( %{$ecucSignals_ph...
  $contentsGenFile_s =~ s/<\/PMD_SIGNAL_DEFINES\/>\n/$signalSection_s/g;

  #-------------------------------------------------------------------------------------------
  # Make the signal information defines
  #-------------------------------------------------------------------------------------------
  my $signalInformationSection_s =
    rba_IoDiagAdapt_Ext::CreateDefine( "RBA_IODIAGADAPT_PMD_SIGNAL_COUNT", $numSignalNameDefines_s );
  $contentsGenFile_s =~ s/<\/PMD_SIGNAL_INFO_DEFINES\/>\n/$signalInformationSection_s/g;

  # Fill out the variable declaration section(tag: PMD_VAR_DECLARATIONS)
  my $variableSection_s = "";
  $variableSection_s .= "extern CONST( Pmd_SignalInfo_t, RBA_IODIAGADAPT_CONST_UNSPECIFIED ) Pmd_SignalInfo_cast[ RBA_IODIAGADAPT_PMD_SIGNAL_COUNT ];\n";
  $contentsGenFile_s =~ s/<\/PMD_VAR_DECLARATIONS\/>\n/$variableSection_s/g;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagAdapt_Pmd_Cfg.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GeneratePmdCfgH

#---------------------------------------------------------------------------------------------------
#
# GeneratePmdH
#
# Generates the Pmd header file
# the code developer. This section typically explains the data
# structure and algorithm that were used.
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
sub GeneratePmdH
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagAdapt_Pmd.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagAdapt', $dirSource_s . $nameTemplateFile_s );

  # This sub is only for renaming of the template file, no further actions

  # Write the filled out template to the output file
  my $nameGenFile_s = 'pmd.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GeneratePmdH

#---------------------------------------------------------------------------------------------------
#
# GenerateReportFile
#
# Generates the report file
#
# parameters:
# 0: Name of the invoking action
# 1: Source directory of the template file for this generator
# 2: Destination directory for the generated file
# 3: Reference to (already prepared) signal information
# 4: Reference to (already prepared) Cdrv signal information
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GenerateReportFile
{

  # Store supplied information
  my $nameAction_s     = $_[0];
  my $dirSource_s      = $_[1];
  my $dirDestination_s = $_[2];
  my $ecucSignals_ph   = $_[3];

  my $dirReportfiles_s = $dirDestination_s;

  # Prepare reportfile
  my @reportfile_a = ( $dirReportfiles_s, "rba_IoDiagAdapt_Report.txt" );
  rba_IoDiagAdapt_Ext::ClearReportFile(@reportfile_a);

  # Write info about PMD signals based on Dio signals
  my $firstDataSet;
  my $signalCounter_s = 0;
  rba_IoDiagAdapt_Ext::WriteToReportFile( @reportfile_a, "Generated following PMD signals based on Dio signals:\n" );
  if ( keys( %{$ecucSignals_ph} ) > 0 )
  {
    $firstDataSet = ( sort( keys( %{$ecucSignals_ph} ) ) )[0];

    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$firstDataSet}->{'Dio'} } ) ) )
    {
      my $isSignalDiagnosisRelevant_s = 0;
      foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
      {
        my $ecucSignal_ph                   = $ecucSignals_ph->{$nameDataSet_s}->{'Dio'}->{$nameSignal_s};
        my $ecucSignalDiag_s                = $ecucSignal_ph->{'DiagnosisRequested'};
        my $ecucSignalDirection_s           = $ecucSignal_ph->{'rba_IoDiagPs_Direction'};
        my $ecucSignalDirectionChangeable_s = $ecucSignal_ph->{'rba_IoDiagPs_DirectionChangeable'};
        if (
          rba_IoDiagAdapt_Ext::IsDioSignalDiagnosisRelevant( $ecucSignalDiag_s, $ecucSignalDirection_s,
            $ecucSignalDirectionChangeable_s ) == 1
          )
        {
          $isSignalDiagnosisRelevant_s = 1;
          last;
        }
      }

      if ( $isSignalDiagnosisRelevant_s == 1 )
      {
        rba_IoDiagAdapt_Ext::WriteToReportFile( @reportfile_a,
          "- rba_IoDiagAdapt_PmdSignal_" . "$nameSignal_s" . "\n" );
        $signalCounter_s++;
      }

    }
  }
  if ( 0 == $signalCounter_s )
  {
    rba_IoDiagAdapt_Ext::WriteToReportFile( @reportfile_a, "- none\n" );
  }

  # Write info about PMD signals based on Pwm signals
  $signalCounter_s = 0;
  rba_IoDiagAdapt_Ext::WriteToReportFile( @reportfile_a, "\nGenerated following PMD signals based on Pwm signals:\n" );
  if ( keys( %{$ecucSignals_ph} ) > 0 )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$firstDataSet}->{'Pwm'} } ) ) )
    {
      my $isSignalDiagnosisRelevant_s = 0;

      foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
      {
        my $ecucSignal_ph = $ecucSignals_ph->{$nameDataSet_s}->{'Pwm'}->{$nameSignal_s};
        if( defined($ecucSignal_ph->{'DiagnosisRequested'}) )
        {
        if ( $ecucSignal_ph->{'DiagnosisRequested'} == 1 )
        {
          $isSignalDiagnosisRelevant_s = 1;
          last;
        }
        }
      }

      if ( $isSignalDiagnosisRelevant_s == 1 )
      {

        rba_IoDiagAdapt_Ext::WriteToReportFile( @reportfile_a,
          "- rba_IoDiagAdapt_PmdSignal_" . "$nameSignal_s" . "\n" );
        $signalCounter_s++;
      }
    }
  }
  if ( 0 == $signalCounter_s )
  {
    rba_IoDiagAdapt_Ext::WriteToReportFile( @reportfile_a, "- none\n" );
  }

  # Write info about PMD signals based on Cdrv signals
  $signalCounter_s = 0;
  rba_IoDiagAdapt_Ext::WriteToReportFile( @reportfile_a, "\nGenerated following PMD signals based on Cdrv signals:\n" );
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{'Cdrv'} } ) ) )
    {
      rba_IoDiagAdapt_Ext::WriteToReportFile( @reportfile_a, "- rba_IoDiagAdapt_PmdSignal_" . "$nameSignal_s" . "\n" );
      $signalCounter_s++;
    }
    last;
  } ## end foreach my $nameDataSet_s (...
  if ( 0 == $signalCounter_s )
  {
    rba_IoDiagAdapt_Ext::WriteToReportFile( @reportfile_a, "- none\n" );
  }

  rba_IoDiagAdapt_Ext::WriteToReportFile( @reportfile_a, "\n<end of file>\n" );
} ## end sub GenerateReportFile

#---------------------------------------------------------------------------------------------------
#
# GeneratePmdAutoConfH
#
# Generates the output file rba_IoDiagAdapt_pmd_auto_conf.h
#
# parameters:
# 0: Name of the invoking action
# 1: Source directory of the template file for this generator
# 2: Destination directory for the generated file
# 3: Reference to (already prepared) signal information
# 4: Reference to (already prepared) Cdrv signal information
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub GeneratePmdAutoConfH
{

  # Store supplied information
  my $nameAction_s       = $_[0];
  my $dirSource_s        = $_[1];
  my $dirDestination_s   = $_[2];
  my $ecucSignals_ph     = $_[3];

  # Load the template file
  my $nameTemplateFile_s = 'rba_IoDiagAdapt_pmd_auto_conf.ht';
  conf_process::Log("Loading template file \"$nameTemplateFile_s\".");
  my $contentsGenFile_s = conf_process::GetFileContent( 'rba_IoDiagAdapt', $dirSource_s . $nameTemplateFile_s );

  # Search in MEDC17 PMD-hash for PMD_SIGNAL_NAME
  my $pmd_hash_ph = conf_process::Pop('PMD');

  # store all PMD_SIGNAL_SW names in a local hash with key PMD_SIGNAL_NAME
  my %pmdSignalNameSw_h = ();
  if ( defined( $pmd_hash_ph ) && exists $pmd_hash_ph->{ 'PMD_SIGNAL' })
  {
    my $allMedc17PmdSignals_pa = $pmd_hash_ph->{'PMD_SIGNAL'};
    my $pmdSignal_ph;
    foreach $pmdSignal_ph ( @{$allMedc17PmdSignals_pa} )
    {
      if ( exists $pmdSignal_ph->{ 'PMD_SIGNAL_NAME' } && exists $pmdSignal_ph->{ 'PMD_SIGNAL_SW' })
      {
          $pmdSignalNameSw_h{ $pmdSignal_ph->{ 'PMD_SIGNAL_NAME' }{ 'content' }}
            = $pmdSignal_ph->{ 'PMD_SIGNAL_SW' }{ 'content' };
      }
    }
  }

  my $sectionContent_s = '';
  my @signalTypes_a = ( "Dio", "Pwm", "Cdrv" );
  foreach my $signalType_s (@signalTypes_a)
  {
    # try to map signal names in SW to dio/pwm/cdrv signal names available in system
    foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
    {
      # dio signals
      foreach my $nameSignal_s ( sort( keys( %{$ecucSignals_ph->{$nameDataSet_s}->{$signalType_s}} )))
      {
        if ( exists $pmdSignalNameSw_h{ $nameSignal_s })
        {
          # enter define
          my $pmdSwSignalName_s = $pmdSignalNameSw_h{ $nameSignal_s };
          $sectionContent_s .= "#ifndef " . $pmdSwSignalName_s . "\n";
          $sectionContent_s .= "# define " . $pmdSwSignalName_s . " rba_IoDiagAdapt_PmdSignal_" . $nameSignal_s . "\n";
          $sectionContent_s .= "#endif\n\n";

          # delete this element from hash to avoid double definitions
          delete $pmdSignalNameSw_h{ $nameSignal_s };
        }
      }
    }
  }

  # insert the secionContent_s into the template file
  $contentsGenFile_s =~ s/<\/PMD_SIGNAL_SW_DEFINES\/>\n/$sectionContent_s/g;

  # Write the filled out template to the output file
  my $nameGenFile_s = 'rba_IoDiagAdapt_pmd_auto_conf.h';
  conf_process::Log("Writing generated file \"$nameGenFile_s\".");
  conf_process::GenerateFile( $dirDestination_s . $nameGenFile_s, $contentsGenFile_s );
} ## end sub GeneratePmdAutoConfH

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
    rba_IoDiagAdapt_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDevice_pa, 'rba_IoDiagPs_Device',
    'rba_IoDiagPs_Device__KEY' );
  my $nrDevices_s = keys(%result_h);
  if ( $nrDevices_s < 1 )
  {
    conf_process::Exit(
      "ERROR ($nameAction_s): At least one device must be defined in the ECU configuration parameters!" );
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
      conf_process::Exit( "ERROR ($nameAction_s): The driver component name for device \"$nameDevice_s\" contains "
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
# GetSignals
#
# Checks the configured signals in rba_IoDiagPs and returns them in an optimized form
#
# parameters:
# 0: Name of the invoking action
# 1: Reference to the (complete) configuration hash
# 2: Reference to the hash with device information
#
# return value:
# 0: Hash containing signal information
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
    rba_IoDiagAdapt_Ext::GetHashFromKeyedArray( $nameAction_s, $ecucDataSets_pa, 'rba_IoDiagPs_ConfigSet',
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
        my %ecucSignals_h = rba_IoDiagAdapt_Ext::GetHashFromKeyedArray(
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
            if ( $ecucSignal_h{'DiagnosisRequested'} )
            {
              if ( !exists( $devices_ph->{$ecucSignalDeviceType_s} ) )
              {
                conf_process::Exit( "ERROR ($nameAction_s): The device type \"$ecucSignalDeviceType_s\" "
                    . "configured for \"$signalType_s\" signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" "
                    . "does not exist in this project!"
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
                    . "configured for \"$signalType_s\" signal \"$nameSignal_s\" in data set \"$nameDataSet_s\" "
                    . "does not provide a device descriptor for \"$signalType_s\" signals!" );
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
            if ( ( $ecucSignal_h{'DiagnosisRequested'} ) && ( $ecucSignalDirection_s eq 'Input' ) )
            {
              conf_process::Exit( "ERROR ($nameAction_s): Diagnosis requested AND \"$signalType_s\" input "
                  . "signal \"$nameSignal_s\" in data set \"$nameDataSet_s\". This is not supported!" );
            }

            if ( ( $ecucSignal_h{'DiagnosisRequested'} ) && ($ecucSignalDirectionChangeable_s) )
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
