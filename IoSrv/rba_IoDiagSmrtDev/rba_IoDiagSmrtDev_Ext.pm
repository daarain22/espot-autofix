#
###################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
###################################################################################################
#

package rba_IoDiagSmrtDev_Ext;

use strict;
use warnings;
use conf_process;


#-- Module functionality

###################################################################################################
#   Supporting methods
###################################################################################################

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
    . "_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGSMRTDEV_AR_RELEASE_MAJOR_VERSION))\n";
  $include_s .= "    #error \"AUTOSAR major version undefined or mismatched\"\n";
  $include_s .= "#endif\n";
  $include_s .= "#if (!defined("
    . uc($compName_s)
    . "_AR_RELEASE_MINOR_VERSION) || ("
    . uc($compName_s)
    . "_AR_RELEASE_MINOR_VERSION != RBA_IODIAGSMRTDEV_AR_RELEASE_MINOR_VERSION))\n";
  $include_s .= "    #error \"AUTOSAR minor version undefined or mismatched\"\n";
  $include_s .= "#endif\n";

  return $include_s;
} ## end sub CreateInclude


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
      conf_process::Exit("ERROR ($nameAction_s): Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does not " .
          "have content data!");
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
# Input:   "rba_IoDiagSmrtDev_ConfigSet_4Cyl"
# Returns: "4Cyl"
# Input:   "rba_IoDiagSmrtDev_ConfigSet"
# Returns: ""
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

    if ( $nameConfigSet_s =~ /^rba_IoDiagSmrtDev_ConfigSet$/ )
    {
      $nameConfigSetID_s = '';
    }
    elsif ( $nameConfigSet_s =~ /^rba_IoDiagSmrtDev_ConfigSet(_.+)$/ )
    {
      $nameConfigSetID_s = $1;
    }
    else
    {
      conf_process::Exit( "ERROR ($nameAction_s): \"$nameConfigSet_s\" is not a valid PostBuild configuration name!" .
                          "Valid names are: rba_IoDiagSmrtDev or rba_IoDiagSmrtDev_<PostbuildName>" );
    }

    return $nameConfigSetID_s;
} ## end sub GetPostBuildConfigSetID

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

#-- End package
{
  1;
}
__END__
