#! /usr/bin/perl -w
#
########################################################################################################################
# COPYRIGHT RESERVED, Robert Bosch GmbH, 2014. All rights reserved.
# The reproduction, distribution and utilization of this document as well as the communication
# of its contents to others without explicit authorization is prohibited. Offenders will be held
# liable for the payment of damages. All rights reserved in the event of the grant of a patent,
# utility model or design.
########################################################################################################################
#

package rba_IoExtFscHlfBr_EcucProc;

use conf_process;
use strict;
use warnings;

my %rba_IoExtFscHlfBr_Report_h;

sub ForwardDevInfo
{
  my %loDir_h;
  $loDir_h{'scripts'}     = $_[2];

  # Require all used units to have access to their public functions
  require $loDir_h{'scripts'}.'rba_IoExtFscHlfBr_Forward_ext.pm';

  # Get ECUC values for this component
  my $loEcuc_ph = conf_process::Pop('rba_IoExtFscHlfBr');

  # Only execute forwarding of device information if component is not deactivated
  if (defined $loEcuc_ph)
  {
    rba_IoExtFscHlfBr_Forward::ForwardDevInfo($loEcuc_ph, $loDir_h{'scripts'}, \%rba_IoExtFscHlfBr_Report_h);
  }
}

sub Forward
{
  my %loDir_h;
  $loDir_h{'scripts'}     = $_[2];

  # Require all used units to have access to their public functions
  require $loDir_h{'scripts'}.'rba_IoExtFscHlfBr_Forward_ext.pm';

  # Get ECUC values for this component
  my $loEcuc_ph = conf_process::Pop('rba_IoExtFscHlfBr');

  # Only execute forwarding of device information if component is not deactivated
  if (defined $loEcuc_ph)
  {
    rba_IoExtFscHlfBr_Forward::Forward($loEcuc_ph, $loDir_h{'scripts'}, \%rba_IoExtFscHlfBr_Report_h);
  }
}

sub Generate
{
  my %loDir_h;
  my $loSrcDir_ph = $_[1];
  $loDir_h{'scripts'}     = $_[2];

  # Require all used units to have access to their public functions
  require $loDir_h{'scripts'}.'rba_IoExtFscHlfBr_Generate_ext.pm';

  # Get ECUC values for this component
  my $loEcuc_ph = conf_process::Pop('rba_IoExtFscHlfBr');

  # Only execute forwarding of device information if component is not deactivated
  if (defined $loEcuc_ph)
  {
    rba_IoExtFscHlfBr_Generate::Generate($loEcuc_ph, $loDir_h{'scripts'}, $loSrcDir_ph, \%rba_IoExtFscHlfBr_Report_h);
  }
  else
  {
    rba_IoExtFscHlfBr_Generate::GenerateEmpty($loEcuc_ph, $loDir_h{'scripts'}, $loSrcDir_ph, \%rba_IoExtFscHlfBr_Report_h);
  }
}

#=======================================================================================================================
# anonymous function
#=======================================================================================================================
{
  return(1);
}

