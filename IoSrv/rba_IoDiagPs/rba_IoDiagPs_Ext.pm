#
###################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
###################################################################################################
#

package rba_IoDiagPs_Ext;

use strict;
use warnings;
use conf_process;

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
# 1: Signal type
# 2: Reference to the signals hash (will be modified)
#
# return value:
# Number of entries in the configuration data array
#
#---------------------------------------------------------------------------------------------------
sub CalculateConfigDataArrayIndex
{

  # Store supplied information and declare result hash
  my $nameAction_s         = $_[0];
  my $desiredSignalClass_s = $_[1];
  my $ecucSignals_ph       = $_[2];

  my $nextFreeConfigArrayIndex_s = 1;
  my %signalTable_h;
  my $actualConfigSet_s = 1;
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{$desiredSignalClass_s} } ) ) )
    {
      my $ecucSignal_ph    = $ecucSignals_ph->{$nameDataSet_s}->{$desiredSignalClass_s}->{$nameSignal_s};
      my $ecucSignalDiag_s = $ecucSignal_ph->{'DiagnosisRequested'};

      my $isDiagnosisRelevant_s = 0;
      if ( $desiredSignalClass_s eq 'Dio' )
      {
        my $ecucSignalDirection_s           = $ecucSignal_ph->{'rba_IoDiagPs_Direction'};
        my $ecucSignalDirectionChangeable_s = $ecucSignal_ph->{'rba_IoDiagPs_DirectionChangeable'};

       # Test, if it's a output signal, direction is not changeable and powerstage diagnosis is required for this signal
        if (
          IsDioSignalDiagnosisRelevant( $ecucSignalDiag_s, $ecucSignalDirection_s, $ecucSignalDirectionChangeable_s ) ==
          1 )
        {
          $isDiagnosisRelevant_s = 1;
        }
      }

      if ( $desiredSignalClass_s eq 'Pwm' || $desiredSignalClass_s eq 'Cdrv' )
      {
        if ( defined($ecucSignalDiag_s) && $ecucSignalDiag_s == 1 )
        {
          $isDiagnosisRelevant_s = 1;
        }
      }

      if ( $isDiagnosisRelevant_s == 1 )
      {

        # Check if the same signal in an previous config sets with same configuration exists
        if ( $actualConfigSet_s > 1 )
        {

          # Look for a equal signal in the previous seen config sets
          my $actualSearchConfigSet_s = 1;
          my $similarSignalFound_s    = 0;
          foreach my $nameSearchDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
          {
            if ( $actualSearchConfigSet_s <= $actualConfigSet_s )
            {
              if ( ( $actualSearchConfigSet_s == $actualConfigSet_s ) && ( $similarSignalFound_s == 0 ) )
              {
                # no equal signal
                $ecucSignals_ph->{$nameDataSet_s}->{$desiredSignalClass_s}->{$nameSignal_s}->{'ConfigDataArrayIndex'} =
                  $nextFreeConfigArrayIndex_s;
                $nextFreeConfigArrayIndex_s++;
                last;
              } ## end if ( ( $actualSearchConfigSet_s...
              foreach my $nameSearchSignal_s (
                sort( keys( %{ $ecucSignals_ph->{$nameSearchDataSet_s}->{$desiredSignalClass_s} } ) ) )
              {
                my $compEcucSignal_ph =
                  $ecucSignals_ph->{$nameSearchDataSet_s}->{$desiredSignalClass_s}->{$nameSearchSignal_s};
                if ( $desiredSignalClass_s eq 'Cdrv' )
                {
                  if ( 1 == CompareCdrvSignals( $nameAction_s, $ecucSignal_ph, $compEcucSignal_ph ) )
                  {
                    # signal equal to previous seen signal
                    $ecucSignal_ph->{'ConfigDataArrayIndex'} = $compEcucSignal_ph->{'ConfigDataArrayIndex'};
                    $similarSignalFound_s = 1;
                    last;
                  } ## end if ( 1 == CompareCdrvSignals...
                }
                else
                {
                  if ( 1 == CompareSignals( $nameAction_s, $ecucSignal_ph, $compEcucSignal_ph ) )
                  {
                    # signal equal to previous seen signal
                    $ecucSignal_ph->{'ConfigDataArrayIndex'} = $compEcucSignal_ph->{'ConfigDataArrayIndex'};
                    $similarSignalFound_s = 1;
                    last;
                  } ## end if ( 1 == CompareSignals...
                }
              } ## end foreach my $nameSearchSignal_s...
            } ## end if ( $actualSearchConfigSet_s...
            $actualSearchConfigSet_s++;
          } ## end foreach my $nameSearchDataSet_s...
        } ## end if ( $actualConfigSet_s...
        else
        {
          $ecucSignal_ph->{'ConfigDataArrayIndex'} = $nextFreeConfigArrayIndex_s;
          $nextFreeConfigArrayIndex_s++;
        }
      } ## end if ( ( $ecucSignalDirection_s...
      else
      {

        # signal doesn't match requirements
        $ecucSignal_ph->{'ConfigDataArrayIndex'} = 0;
      } ## end else [ if ( ( $ecucSignalDirection_s...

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

  if ( $ecucSignal_1_ph->{'rba_IoDiagPs_SignalIdentifier'} ne $ecucSignal_2_ph->{'rba_IoDiagPs_SignalIdentifier'} )
  {
    $result_s = 0;
  }

  if ( $ecucSignal_1_ph->{'DiagnosisRequested'} != $ecucSignal_2_ph->{'DiagnosisRequested'} )
  {
    $result_s = 0;
  }

  if ( $ecucSignal_1_ph->{'TestPulseAvailable'} != $ecucSignal_2_ph->{'TestPulseAvailable'} )
  {
    $result_s = 0;
  }

  my @diagFaultDemEventParameters_a = (
    'rba_IoDiagPs_DiagDemEventSCB', 'rba_IoDiagPs_DiagDemEventSCG',
    'rba_IoDiagPs_DiagDemEventOL',  'rba_IoDiagPs_DiagDemEventOT'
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
    else
    {
      # do nothing here
    }
  } ## end foreach my $diagFaultDemEventParameter_s...

  if ( $ecucSignal_1_ph->{'rba_IoDiagPs_ConnectedTo'}->[0]->{'DeviceType'} ne
    $ecucSignal_2_ph->{'rba_IoDiagPs_ConnectedTo'}->[0]->{'DeviceType'} )
  {
    $result_s = 0;
  }

  if ( defined( $ecucSignal_1_ph->{'rba_IoDiagPs_Direction'} )
    && defined( $ecucSignal_2_ph->{'rba_IoDiagPs_Direction'} ) )
  {
    if ( $ecucSignal_1_ph->{'rba_IoDiagPs_Direction'} ne $ecucSignal_2_ph->{'rba_IoDiagPs_Direction'} )
    {
      $result_s = 0;
    }
  }

  if ( defined( $ecucSignal_1_ph->{'rba_IoDiagPs_DirectionChangeable'} )
    && defined( $ecucSignal_2_ph->{'rba_IoDiagPs_DirectionChangeable'} ) )
  {
    if (
      $ecucSignal_1_ph->{'rba_IoDiagPs_DirectionChangeable'} ne $ecucSignal_2_ph->{'rba_IoDiagPs_DirectionChangeable'} )
    {
      $result_s = 0;
    }
  }

  return $result_s;
} ## end sub CompareSignals

#---------------------------------------------------------------------------------------------------
#
# CompareCdrvSignals
#
# Compares two Cdrv signals for diagnostic relevant parameters.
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
sub CompareCdrvSignals
{

  # Store supplied information and declare result hash
  my $nameAction_s    = $_[0];
  my $ecucSignal_1_ph = $_[1];
  my $ecucSignal_2_ph = $_[2];
  my $result_s        = 1;

  if ( $ecucSignal_1_ph->{'rba_IoDiagPs_SignalIdentifier'} ne $ecucSignal_2_ph->{'rba_IoDiagPs_SignalIdentifier'} )
  {
    $result_s = 0;
  }

  if ( $ecucSignal_1_ph->{'TestPulseAvailable'} != $ecucSignal_2_ph->{'TestPulseAvailable'} )
  {
    $result_s = 0;
  }

  my @diagFaultDemEventParameters_a = (
    'rba_IoDiagPs_DiagDemEventSCB', 'rba_IoDiagPs_DiagDemEventSCG',
    'rba_IoDiagPs_DiagDemEventOL',  'rba_IoDiagPs_DiagDemEventOT'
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
    else
    {
      # do nothing here
    }
  } ## end foreach my $diagFaultDemEventParameter_s...

  if ( $ecucSignal_1_ph->{'rba_IoDiagPs_ConnectedTo'} ne $ecucSignal_2_ph->{'rba_IoDiagPs_ConnectedTo'})
  {
    $result_s = 0;
  }

  return $result_s;
} ## end sub CompareCdrvSignals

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
    . "_AR_RELEASE_MAJOR_VERSION) || \\\n" . "    ("
    . uc($compName_s)
    . "_AR_RELEASE_MAJOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MAJOR_VERSION))\n";
  $include_s .= "# error \"AUTOSAR major version undefined or mismatched\"\n";
  $include_s .= "#endif\n";
  $include_s .= "#if (!defined("
    . uc($compName_s)
    . "_AR_RELEASE_MINOR_VERSION) || \\\n" . "    ("
    . uc($compName_s)
    . "_AR_RELEASE_MINOR_VERSION != RBA_IODIAGPS_AR_RELEASE_MINOR_VERSION))\n";
  $include_s .= "# error \"AUTOSAR minor version undefined or mismatched\"\n";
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
        "ERROR ($nameAction_s): Key item \"$nameKeyItem_s\" inside \"$nameArray_s\" does " . "not have content data!" );
    }
    my $ecucKey_s = $ecucKeyItem_ph->{'content'};
    if ( exists( $result_h{$ecucKey_s} ) )
    {
      conf_process::Exit(
        "ERROR ($nameAction_s): The item \"$ecucKey_s\" is contained more than once " . "inside \"$nameArray_s\"!" );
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
# Input:   "rba_IoDiagPs_ConfigSet_4Cyl"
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

  if ( $nameConfigSet_s =~ /^rba_IoDiagPs_ConfigSet$/ )
  {
    $nameConfigSetID_s = '';
  }
  elsif ( $nameConfigSet_s =~ /^rba_IoDiagPs_ConfigSet(_.+)$/ )
  {
    $nameConfigSetID_s = $1;
  }
  else
  {
    conf_process::Exit( "ERROR ($nameAction_s): \"$nameConfigSet_s\" is not a valid PostBuild configuration name!" .
                        "Valid names are: rba_IoDiagPs_ConfigSet or rba_IoDiagPs_ConfigSet_<PostbuildName>" );
  }

  return $nameConfigSetID_s;
} ## end sub GetPostBuildConfigSetID

#---------------------------------------------------------------------------------------------------
#
# GetSignalCountByClass
#
# Returns a hash containing the maximum number of signals over all configsets for a required
# signal class. Considered are all signals.
#
# parameters:
# 0: Name of the invoking action
# 1: Desired signal class
# 2: Reference to the signals hash
#
# return value:
# 0: Hash containing the maximum number of signals
#
#---------------------------------------------------------------------------------------------------
sub GetSignalCountByClass
{

  # Store supplied information and declare result hash
  my $nameAction_s         = $_[0];
  my $desiredSignalClass_s = $_[1];
  my $ecucSignals_ph       = $_[2];

  my $numSignals_s = 0;
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    if(defined ($ecucSignals_ph->{$nameDataSet_s}->{$desiredSignalClass_s}) )
    {
      $numSignals_s = keys( %{ $ecucSignals_ph->{$nameDataSet_s}->{$desiredSignalClass_s} } );
    }
    else
    {
      $numSignals_s = 0;
    }
    last; # stop after the first dataset
  } ## end foreach my $nameDataSet_s (...

  return $numSignals_s;
} ## end sub GetSignalCountByClass

#---------------------------------------------------------------------------------------------------
#
# GetCalibratableCountByClass
#
# Returns the amount of signals which are calibratable.
#
# parameters:
# 0: Name of the invoking action
# 1: Desired signal class
# 2: Reference to the signals hash
#
# return value:
# 0: number of signals which are calibratable
#
#---------------------------------------------------------------------------------------------------
sub GetCalibratableCountByClass
{
  # Store supplied information and declare result hash
  my $nameAction_s         = $_[0];
  my $desiredSignalClass_s = $_[1];
  my $ecucSignals_ph       = $_[2];

  my $numSignals_s = 0;
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    if ( defined ($ecucSignals_ph->{$nameDataSet_s}->{$desiredSignalClass_s}) )
    {
      foreach my $nameSignal_s ( keys( %{$ecucSignals_ph->{$nameDataSet_s}->{$desiredSignalClass_s}}))
      {
        if ( $ecucSignals_ph->{$nameDataSet_s}->{$desiredSignalClass_s}->{$nameSignal_s}->{'Calibratable'} == 1 )
        {
          $numSignals_s += 1;
        }
      }
    }
  } ## end foreach my $nameDataSet_s (...

  return $numSignals_s;
} ## end sub GetCalibratableCountByClass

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
    $result_s = keys( %{ $ecucCdrvSignals_ph->{$nameDataSet_s}->{'Cdrv'} } );

    # skip loop after the first config set as each config set has the same number of Cdrv signals
    last;
  }

  return $result_s;
} ## end sub GetSignalCountCdrv

#---------------------------------------------------------------------------------------------------
#
# GetSignalsByClass
#
# returns a subset of the signals hash containing only signals which class matches $_[1],
# is a Output and Diagnosis is required
#
# parameters:
# 0: Name of the invoking action
# 1: Desired signal class
# 2: Reference to the signals hash
#
# return value:
# 0: Hash, containing only the signals, which class is matched
#
#---------------------------------------------------------------------------------------------------
sub GetSignalsByClass
{

  # Store supplied information and declare result hash
  my $nameAction_s         = $_[0];
  my $desiredSignalClass_s = $_[1];
  my $ecucSignals_ph       = $_[2];
  my %result_h;

  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    foreach my $nameSignal_s ( sort( keys( %{ $ecucSignals_ph->{$nameDataSet_s} } ) ) )
    {
      my $ecucSignal_ph     = $ecucSignals_ph->{$nameDataSet_s}->{$nameSignal_s};
      my $ecucSignalClass_s = $ecucSignal_ph->{'rba_IoDiagPs_SignalClass'};

      # Test, if the signal has the right signal class
      if ( $ecucSignalClass_s eq $desiredSignalClass_s )
      {
        my $ecucSignalDirection_s = $ecucSignal_ph->{'rba_IoDiagPs_Direction'};
        my $ecucSignalDiag_s      = $ecucSignal_ph->{'DiagnosisRequested'};

        # Test, if it's a output signal and powerstage diagnostic is required for this signal
        #        if ( ( $ecucSignalDirection_s eq 'Output' ) && ( $ecucSignalDiag_s == 1 ) )
        #        {

        # signal matches requirements and is saved in the result hash
        $result_h{$nameDataSet_s}->{$nameSignal_s} = $ecucSignal_ph;

        #        }
      } ## end if ( $ecucSignalClass_s...
    } ## end foreach my $nameSignal_s ( ...
  } ## end foreach my $nameDataSet_s (...

  return %result_h;
} ## end sub GetSignalsByClass

#---------------------------------------------------------------------------------------------------
#
# GetDemEventIdentifier
#
# parameters:
# 0: Name of the Dem event
#
# return value:
# 0: Dem event identifier string
#
#---------------------------------------------------------------------------------------------------
sub GetDemEventIdentifier
{
  my $eventName_s = $_[0];

  return "DemConf_DemEventParameter_" . $eventName_s;
}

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
# ReportCreateSignalTableFooter
#
#---------------------------------------------------------------------------------------------------
sub ReportCreateSignalTableFooter
{
  return "</tbody></table>\n";
}

#---------------------------------------------------------------------------------------------------
#
# ReportCreateSignalTableHeader
#
#---------------------------------------------------------------------------------------------------
sub ReportCreateSignalTableHeader
{

  # Store supplied information and declare result hash
  my $nameAction_s   = $_[0];
  my $ecucSignals_ph = $_[1];

  my $header_s = "<table border=\"1\" cellpadding=\"2\" cellspacing=\"2\" width=\"100%\">\n";
  $header_s .= "<tbody>\n";
  $header_s .= "<tr><td colspan=\"2\" rowspan=\"1\" valign=\"top\"><br></td><td valign=\"top\"><br></td>\n";

  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $header_s .= "<td colspan=\"11\" rowspan=\"1\" align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>\n";
    $header_s .= $nameDataSet_s . "\n";
    $header_s .= "</b><b><br></b></td><td valign=\"top\"><br></td>\n";
  } ## end foreach my $nameDataSet_s (...

  $header_s .= "</tr>\n";

  $header_s .= "<tr><td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>Signal ID</b></td>\n";
  $header_s .= "<td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>Signal Name</b></td>\n";

  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $header_s .= "<td valign=\"top\"><br></td>\n";
    $header_s .= "<td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>Device</b><b><br></b></td>\n";
    $header_s .= "<td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>Diagnosis</b><b><br></b></td>\n";
    $header_s .= "<td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>TestPulse</b><b><br></b></td>\n";
    $header_s .= "<td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>Calibratable</b><b><br></b></td>\n";
    $header_s .= "<td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>DemEvent SCG</b><b><br></b></td>\n";
    $header_s .= "<td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>DemEvent SCB</b><b><br></b></td>\n";
    $header_s .= "<td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>DemEvent OL</b><b><br></b></td>\n";
    $header_s .= "<td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>DemEvent OT</b><b><br></b></td>\n";
    $header_s .= "<td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>OLShtOffReq</b><b><br></b></td>\n";
    $header_s .= "<td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>idxCfg</b></td>\n";
    $header_s .= "<td align=\"center\" bgcolor=\"#cccccc\" valign=\"top\"><b>idxRam</b></td>\n";
  } ## end foreach my $nameDataSet_s (...

  $header_s .= "</tr>\n";

  return $header_s;
} ## end sub ReportCreateSignalTableHeader

#---------------------------------------------------------------------------------------------------
#
# ReportCreateSignalTableRow
#
#---------------------------------------------------------------------------------------------------
sub ReportCreateSignalTableRow
{

  # Store supplied information and declare result hash
  my $nameAction_s   = $_[0];
  my $nameSignal_s   = $_[1];
  my $ecucSignals_ph = $_[2];
  my $signalType_s   = $_[3];

  my $retVal_s = "";

  $retVal_s .= "<tr><td align=\"center\" valign=\"top\">\n";
  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    $retVal_s .= $ecucSignals_ph->{$nameDataSet_s}->{$signalType_s}->{$nameSignal_s}->{'rba_IoDiagPs_SignalIdentifier'};
    last;
  }
  $retVal_s .= "<br></td><td align=\"center\" valign=\"top\">\n";
  $retVal_s .= $nameSignal_s . "\n";
  $retVal_s .= "<br></td>\n";

  foreach my $nameDataSet_s ( sort( keys( %{$ecucSignals_ph} ) ) )
  {
    my $ecucSignal_ph = $ecucSignals_ph->{$nameDataSet_s}->{$signalType_s}->{$nameSignal_s};

    $retVal_s .= "<td valign=\"top\"><br></td><td align=\"center\" valign=\"top\">\n";
    if ( $signalType_s eq 'Cdrv' )
    {
      $retVal_s .= $ecucSignal_ph->{'rba_IoDiagPs_ConnectedTo'} . "\n";
    }
    else
    {
      $retVal_s .= $ecucSignal_ph->{'rba_IoDiagPs_ConnectedTo'}[0]->{'DeviceType'} . "\n";
    }

    $retVal_s .= "<br></td><td align=\"center\" valign=\"top\">\n";
    $retVal_s .= $ecucSignal_ph->{'DiagnosisRequested'} . "\n";

    $retVal_s .= "<br></td><td align=\"center\" valign=\"top\">\n";
    $retVal_s .= $ecucSignal_ph->{'TestPulseAvailable'} . "\n";

    $retVal_s .= "<br></td><td align=\"center\" valign=\"top\">\n";
    if ( defined( $ecucSignal_ph->{'Calibratable'} ) )
    {
      $retVal_s .= $ecucSignal_ph->{'Calibratable'} . "\n";
    }
    else
    {
      $retVal_s .= "-\n";
    }

    $retVal_s .= "</td><td align=\"center\" valign=\"top\">\n";
    if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCG'} ) )
    {
      $retVal_s .= $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCG'} . "\n";
    }
    else
    {
      $retVal_s .= "-\n";
    }

    $retVal_s .= "<br></td><td align=\"center\" valign=\"top\">\n";
    if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCB'} ) )
    {
      $retVal_s .= $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventSCB'};
    }
    else
    {
      $retVal_s .= "-";
    }

    $retVal_s .= "</td><td align=\"center\" valign=\"top\">";
    if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOL'} ) )
    {
      $retVal_s .= $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOL'};
    }
    else
    {
      $retVal_s .= "-";
    }

    $retVal_s .= "</td><td align=\"center\" valign=\"top\">";
    if ( defined( $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOT'} ) )
    {
      $retVal_s .= $ecucSignal_ph->{'rba_IoDiagPs_DiagDemEventOT'};
    }
    else
    {
      $retVal_s .= "-";
    }

    $retVal_s .= "</td><td align=\"center\" valign=\"top\">";
    $retVal_s .= "OlShtOffReq";

    $retVal_s .= "<br></td><td align=\"center\" valign=\"top\">";
    $retVal_s .= $ecucSignal_ph->{'ConfigDataArrayIndex'};

    $retVal_s .= "<br></td><td align=\"center\" valign=\"top\">";
    $retVal_s .= $ecucSignal_ph->{'ConfigDataArrayIndex'};

    $retVal_s .= "<br></td>";
  } ## end foreach my $nameDataSet_s (...

  $retVal_s .= '</tr>';

  return $retVal_s;
} ## end sub ReportCreateSignalTableRow

#-- End package
{
  1;
}
__END__
