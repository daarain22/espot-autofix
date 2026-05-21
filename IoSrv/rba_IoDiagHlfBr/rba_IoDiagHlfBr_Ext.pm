#
###################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
###################################################################################################
#

package rba_IoDiagHlfBr_Ext;

use strict;
use conf_process;

our $VERSION = '1.00';

#-- Module functionality

###################################################################################################
#   Supporting methods
###################################################################################################

#---------------------------------------------------------------------------------------------------
#
# CalculateConfigDataArrayIndex
#
# Modifies the hash containing the signals by adding their corresponding configuration data array entry.
# With this information the Look-Up-Table for specific signals could be build up.
# It adds the parameter ConfigDataArrayIndex to a specific signal, which specifies the referenced
# entry in the configuration data array
#
# parameters:
# 0: Name of the invoking action
# 1: Reference to the signals hash (will be modified)
#
# return value:
# Number of entries in the configuration data array
#
#---------------------------------------------------------------------------------------------------
sub CalculateConfigDataArrayIndex
{

  # Store supplied information and declare result hash
  my $nameAction_s   = $_[0];
  my $ecucSignals_ph = $_[1];

  my $nextFreeConfigArrayIndex_s = 1;
  my %signalTable_h;
  my $actualConfigSet_s = 1;
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s} } ) ) )
    {
      my $ecucSignal_ph    = $ecucSignals_ph->{$nameDataSet_s}->{$nameSignal_s};
      my $ecucSignalDiag_s = $ecucSignal_ph->{'DiagnosisRequested'};

      # Test, if diagnostic is required for this signal
      if ( $ecucSignalDiag_s eq '1' )
      {

        # Check if the same signal in an previous config sets with same configuration exists
        if ( $actualConfigSet_s > 1 )
        {
          my $actualSearchConfigSet_s = 1;
          my $similarSignalFound_s    = 0;
          foreach my $nameSearchDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
          {
            if ( $actualSearchConfigSet_s <= $actualConfigSet_s )
            {
              if ( ( $actualSearchConfigSet_s == $actualConfigSet_s ) && ( $similarSignalFound_s == 0 ) )
              {

                # no equal signal found
                $ecucSignal_ph->{'ArrayIndex'} = $nextFreeConfigArrayIndex_s;
                $nextFreeConfigArrayIndex_s++;
                last;
              } ## end if ( ( $actualSearchConfigSet_s...
              foreach my $nameSearchSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameSearchDataSet_s} } ) ) )
              {
                my $compEcucSignal_ph = $ecucSignals_ph->{$nameSearchDataSet_s}->{$nameSearchSignal_s};
                if ( 1 == CompareSignals( $nameAction_s, $ecucSignal_ph, $compEcucSignal_ph ) )
                {

                  # signal equal to previous seen signal
                  $ecucSignal_ph->{'ArrayIndex'} = $compEcucSignal_ph->{'ArrayIndex'};
                  $similarSignalFound_s = 1;
                  last;
                } ## end if ( 1 == CompareSignals...
              } ## end foreach my $nameSearchSignal_s...
            } ## end if ( $actualSearchConfigSet_s...
            $actualSearchConfigSet_s++;
          } ## end foreach my $nameSearchDataSet_s...
        } ## end if ( $actualConfigSet_s...
        else
        {

          #set array index for a signal of the first configset
          $ecucSignal_ph->{'ArrayIndex'} = $nextFreeConfigArrayIndex_s;
          $nextFreeConfigArrayIndex_s++;
        } ## end else [ if ( $actualConfigSet_s...
      } ## end if ( $ecucSignalDiag_s...
      else
      {

        # signal doesn't match requirements (Diag == 0)
        $ecucSignal_ph->{'ArrayIndex'} = 0;
      } ## end else [ if ( $ecucSignalDiag_s...
    } ## end foreach my $nameSignal_s ( ...
    $actualConfigSet_s++;
  } ## end foreach my $nameDataSet_s (...

  return $nextFreeConfigArrayIndex_s;

} ## end sub CalculateConfigDataArrayIndex

#---------------------------------------------------------------------------------------------------
#
# CompareSignals
#
# Compares two signals for diagnostic relevant parameters.
# See code for parameters.
#
# parameters:
# 0: Name of the invoking action
# 1: Reference to signal 1
# 2: Reference to signal 2
#
# return value:
# 0: Returns 1 if they are equal at diagnostic relevant parameters, else 0
#
#---------------------------------------------------------------------------------------------------
sub CompareSignals
{

  # Store supplied information and declare result hash
  my $nameAction_s    = $_[0];
  my $ecucSignal_1_ph = $_[1];
  my $ecucSignal_2_ph = $_[2];
  my $result_s        = 1;

  if ( $ecucSignal_1_ph->{'rba_IoDiagHlfBr_SignalIdentifier'} ne
       $ecucSignal_2_ph->{'rba_IoDiagHlfBr_SignalIdentifier'} )
  {
    $result_s = 0;
  }

  if ( $ecucSignal_1_ph->{'DiagnosisRequested'} ne $ecucSignal_2_ph->{'DiagnosisRequested'} )
  {
    $result_s = 0;
  }

  my @diagFaultDemEventParameters_a = (
    'rba_IoDiagHlfBr_DiagDemEventSCB1', 'rba_IoDiagHlfBr_DiagDemEventSCG1',
    'rba_IoDiagHlfBr_DiagDemEventSCB2', 'rba_IoDiagHlfBr_DiagDemEventSCG2',
    'rba_IoDiagHlfBr_DiagDemEventSCOL', 'rba_IoDiagHlfBr_DiagDemEventOL',
    'rba_IoDiagHlfBr_DiagDemEventOT',   'rba_IoDiagHlfBr_DiagDemEventUV'
  );
  foreach my $diagFaultDemEventParameter_s (@diagFaultDemEventParameters_a)
  {
    if ( defined( $ecucSignal_1_ph->{$diagFaultDemEventParameter_s} )
      && defined( $ecucSignal_2_ph->{$diagFaultDemEventParameter_s} ) )
    {
      if ( $ecucSignal_1_ph->{$diagFaultDemEventParameter_s} ne $ecucSignal_2_ph->{$diagFaultDemEventParameter_s} )
      {
        $result_s = 0;
      }
    } ## end if ( defined( $ecucSignal_1_ph...
    elsif ( defined( $ecucSignal_1_ph->{$diagFaultDemEventParameter_s} )
      && !defined( $ecucSignal_2_ph->{$diagFaultDemEventParameter_s} ) )
    {
      $result_s = 0;
    }
    elsif ( !defined( $ecucSignal_1_ph->{$diagFaultDemEventParameter_s} )
      && defined( $ecucSignal_2_ph->{$diagFaultDemEventParameter_s} ) )
    {
      $result_s = 0;
    }
  } ## end foreach my $diagFaultDemEventParameter_s...

#  if ( $ecucSignal_1_ph->{'rba_IoDiagHlfBr_ConnectedTo'}->[0]->{'DeviceType'} ne
#    $ecucSignal_2_ph->{'rba_IoDiagHlfBr_ConnectedTo'}->[0]->{'DeviceType'} )
  if ( $ecucSignal_1_ph->{'rba_IoDiagHlfBr_ConnectedTo'} ne
    $ecucSignal_2_ph->{'rba_IoDiagHlfBr_ConnectedTo'} )
  {
    $result_s = 0;
  }

  return $result_s;
} ## end sub CompareSignals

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
# CreateInclude
#
# Returns a string for header inclusion with AUTOSAR version checks.
#
# parameters:
# 0: Name of the header
# 1: Name of the component
#
# return value:
# 0: Include string as a scalar
#
#---------------------------------------------------------------------------------------------------
sub CreateInclude
{
  my $header_s   = $_[0];
  my $compName_s = $_[1];

  my $include_s = '';
  $include_s .= "#include \"$header_s\"\n";
  $include_s .= "#if (!defined("
    . uc($compName_s)
    . "_AR_RELEASE_MAJOR_VERSION) || ("
    . uc($compName_s)
    . "_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGHLFBR_AR_RELEASE_MAJOR_VERSION))\n";
  $include_s .= "    #error \"AUTOSAR major version undefined or mismatched\"\n";
  $include_s .= "#endif\n";
  $include_s .= "#if (!defined("
    . uc($compName_s)
    . "_AR_RELEASE_MINOR_VERSION) || ("
    . uc($compName_s)
    . "_AR_RELEASE_MINOR_VERSION != RBA_IODIAGHLFBR_AR_RELEASE_MINOR_VERSION))\n";
  $include_s .= "    #error \"AUTOSAR minor version undefined or mismatched\"\n";
  $include_s .= "#endif\n";

  return $include_s;
} ## end sub CreateInclude


#---------------------------------------------------------------------------------------------------
#
# GetConfigSetCount
#
# Returns the number of post build configsets
#
# parameters:
# 0: Name of the invoking action
# 1: Reference to the signals hash
#
# return value:
# 0: Number of post build configsets
#
#---------------------------------------------------------------------------------------------------
sub GetConfigSetCount
{

  # Store supplied information and declare result hash
  my $nameAction_s   = $_[0];
  my $ecucSignals_ph = $_[1];

  my $cntrConfigSets_s = 0;
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $cntrConfigSets_s++;
  }

  return $cntrConfigSets_s;
} ## end sub GetConfigSetCount

#---------------------------------------------------------------------------------------------------
#
# GetDemEventIdentifier
#
#---------------------------------------------------------------------------------------------------
sub GetDemEventIdentifier
{
  my $eventName_s = $_[0];

  return "DemConf_DemEventParameter_" . $eventName_s;
}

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
      conf_process::Exit("ERROR ($nameAction_s): Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does " .
      "not have content data!");
    }
    my $ecucKey_s = $ecucKeyItem_ph->{'content'};
    if ( exists( $result_h{$ecucKey_s} ) )
    {
      conf_process::Exit("ERROR ($nameAction_s): The item \"$ecucKey_s\" is contained more than once " .
      "inside \"$nameArray_s\"!");
    }
    $result_h{$ecucKey_s} = $ecucArrayInstance_ph;
  } ## end foreach my $ecucArrayInstance_ph...
  return %result_h;
} ## end sub GetHashFromKeyedArray

#---------------------------------------------------------------------------------------------------
#
# GetPostBuildConfigSetID
#
# Extracts the individual ID from the postbuild configuration set's name.
# Example:
# Input:   "rba_IoDiagHlfBr_ConfigSet_4Cyl"
# Returns: "_4Cyl"
#
# parameters:
# 0: Name of the invoking action
# 1: Post build dataset name
#
# return value:
# 0: Id of the configset
#
#---------------------------------------------------------------------------------------------------
sub GetPostBuildConfigSetID
{
  my $nameAction_s    = $_[0];
  my $nameConfigSet_s = $_[1];

  my $nameConfigSetID_s = '';

  if ( $nameConfigSet_s =~ /^rba_IoDiagHlfBr_ConfigSet$/ )
  {
    $nameConfigSetID_s = '';
  }
  elsif ( $nameConfigSet_s =~ /^rba_IoDiagHlfBr_ConfigSet(_.+)$/ )
  {
    $nameConfigSetID_s = $1;
  }
  else
  {
    conf_process::Exit( "ERROR ($nameAction_s): \"$nameConfigSet_s\" is not a valid PostBuild configuration name!" .
                        "Valid names are: rba_IoDiagHlfBr_ConfigSet or rba_IoDiagHlfBr_ConfigSet_<PostbuildName>" );
  }

  return $nameConfigSetID_s;
} ## end sub GetPostBuildConfigSetID

#---------------------------------------------------------------------------------------------------
#
# GetSignalCount
#
# Returns a hash containing the maximum number of signals over all configsets.
# Considered are output signals for which diagnosis is required.
#
# parameters:
# 0: Name of the invoking action
# 1: Reference to the signals hash
#
# return value:
# 0: Hash containing the maximum number of signals
#
#---------------------------------------------------------------------------------------------------
sub GetSignalCount
{

  # Store supplied information and declare result hash
  my $nameAction_s   = $_[0];
  my $ecucSignals_ph = $_[1];
  my $numSignals_s = 0;

  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $numSignals_s = scalar ( keys( %{ $ecucSignals_ph->{$nameDataSet_s} } ) );
    last;
  }

  return $numSignals_s;

} ## end sub GetSignalCount

#-- End package
{
  1;
}
__END__
