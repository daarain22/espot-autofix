#
###################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2013. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
###################################################################################################
#

package rba_IoDiagAdapt_Ext;

use strict;
use warnings;
use conf_process;

#-- Module functionality

###################################################################################################
#   Supporting methods
###################################################################################################

#---------------------------------------------------------------------------------------------------
#
# ClearReportFile
#
# Creates a new reportfile in the reportfile directory
#
# parameters:
# 0: Path were the reportfile will be created
# 1: Filename of the reportfile
#
# return value:
# None
#
#---------------------------------------------------------------------------------------------------
sub ClearReportFile
{

  # Store supplied information
  #my @array_a = $_[1];
  my $reportfilepath_s = $_[0];
  my $reportfilename_s = $_[1];

  # open/create reportfile, overwrite if file already exists
  open( OUTFH, ">$reportfilepath_s/$reportfilename_s" );
  print OUTFH "<begin of file>\n\n";
  close(OUTFH);
} ## end sub ClearReportFile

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

  return sprintf( "#define %-55s %s\n", $name_s, $value_s );
} ## end sub CreateDefine

#---------------------------------------------------------------------------------------------------
#
# GetHashFromKeyedArray
#
# Takes an array as supplied by the configuration framework where the corresponding
# configuration data is a keyed group with an upper muliplicity greater than one.
# From this array, a hash is generated and returned with the keys of this hash being
# the contents of the key item.
#
# parameters:
# 0: Name of the invoking action
# 1: Reference to an array of keyed group instances
# 2: Name of the configuration container represented by this array
# 3: Name of the key item in this array
#
# return value:
# 0: Generated hash based on the array
#
#---------------------------------------------------------------------------------------------------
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

#---------------------------------------------------------------------------------------------------
#
# GetSignalCountCdrv
#
# Returns the number of Cdrv signals
#
# parameters:
# 0: Name of the invoking action
# 1: Reference to the Cdrv signals hash
#
# return value:
# 0: Number of Cdrv signals
#
#---------------------------------------------------------------------------------------------------
sub GetSignalCountCdrv
{

  # Store supplied information and declare result hash
  my $nameAction_s       = $_[0];
  my $ecucCdrvSignals_ph = $_[1];

  my $result_s = 0;

  foreach my $nameDataSet_s ( sort( keys( %{$ecucCdrvSignals_ph} ) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucCdrvSignals_ph->{$nameDataSet_s}->{'Cdrv'} } ) ) )
    {
      $result_s++;
    }
    last;
  } ## end foreach my $nameDataSet_s (...

  return $result_s;
} ## end sub GetSignalCountCdrv

#---------------------------------------------------------------------------------------------------
#
# IsDioSignalDiagnosisRelevant
# Checks, if a Dio signal is relevant for powerstage diagnosis
#
# parameters:
# 0: Diagnosis container configured (0/1)
# 1: Configured signal direction (Input/Output))
# 2: Direction changeable (0/1)
#
# return value:
# 0: Relevant for diagnosis (value 1), not relevant (value 0)
#
#---------------------------------------------------------------------------------------------------
sub IsDioSignalDiagnosisRelevant
{
  my $ecucSignalDiag_s                = $_[0];
  my $ecucSignalDirection_s           = $_[1];
  my $ecucSignalDirectionChangeable_s = $_[2];
  my $retVal_s                        = 0;

  # Test, if it's a output signal, direction is not changeable and powerstage diagnosis is required for this signal
  if( defined($ecucSignalDirection_s) && defined($ecucSignalDiag_s) && defined($ecucSignalDirectionChangeable_s) )
  {
    if ( ( $ecucSignalDirection_s eq 'Output' )
      && ( $ecucSignalDiag_s == 1 )
      && ( $ecucSignalDirectionChangeable_s == 0 ) )
    {
      $retVal_s = 1;
    }
  }
  else
  {
    $retVal_s = 0;
  }

  return $retVal_s;
}

#---------------------------------------------------------------------------------------------------
#
# WriteToReportFile
#
# Writes text to the reportfile, no end-of-line character will be added
#
# parameters:
# 0: Path were the reportfile will be created
# 1: Filename of the reportfile
# 2: Text, will be appended to the reportfile
#
# return value:
# none
#
#---------------------------------------------------------------------------------------------------
sub WriteToReportFile
{

  # Store supplied information
  my $reportfilepath_s = $_[0];
  my $reportfilename_s = $_[1];
  my $reportfiletext_s = $_[2];

  # open reportfile, append text
  open( OUTFH, ">>$reportfilepath_s/$reportfilename_s" );
  print OUTFH $reportfiletext_s;

  close(OUTFH);
} ## end sub WriteToReportFile

#-- End package
{
  1;
}
__END__
