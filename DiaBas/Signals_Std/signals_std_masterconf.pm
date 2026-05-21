#
####################################################################################################
#
# (C) All rights reserved by ROBERT BOSCH GMBH, STUTTGART
#
####################################################################################################
#
#   __   __   ___  ___
#  /_ / /  / /__  /   /__/
# /__/ /__/ __ / /__ /  /
#
# C O R E
#
####################################################################################################
#

package signals_masterconf;

use strict;

####################################################################################################
# SwitchOff_GetUsage
# Checks whether the switch off mechanism is switched on or not
# $_[0] MasterConf object
# Returns 1 if the switch off mechanism is switched on, else 0
####################################################################################################
sub SwitchOff_GetUsage
{
  my  ($self) = @_;
  if(defined($self->{SIGNALS_MASTER_SWITCHOFF}->{SIGNALS_MASTER_SWITCHOFF_USAGE}))
  {
    if(defined($self->{SIGNALS_MASTER_SWITCHOFF}->{SIGNALS_MASTER_SWITCHOFF_USAGE}->{content}) and
        uc($self->{SIGNALS_MASTER_SWITCHOFF}->{SIGNALS_MASTER_SWITCHOFF_USAGE}->{content}) eq "YES"
      )
    {
      return 1;
    }
    else
    {
      return 0;
    }
  }
  else
  {
    return 0;
  }
}


####################################################################################################
# SwitchOff_GetSignalList
# Returns the list of Signals that is configured to be switched off
# $_[0] MasterConf object
# Returns the list of Signals that is configured to be switched off
####################################################################################################
sub SwitchOff_GetSignalList
{
  my  ($self) = @_;
  my  $loop;
  my  $retHash  = {};

  foreach $loop (@{$self->{SIGNALS_MASTER_SWITCHOFF}->{SIGNALS_MASTER_SWITCHOFFLIST}->{SIGNALS_MASTER_SWITCHOFF_SIGNAL}})
  {
    $retHash->{$loop->{SIGNALS_MASTER_SWITCHOFF_SIGNALNAME}->{content}} = "";
  }
  return $retHash;
}

####################################################################################################
# SwitchOff_CheckValidity
# Checks whether the switch off configuration is valid
# $_[0] MasterConf object
# Returns 1 if it's valid, else 0
####################################################################################################
sub SwitchOff_CheckValidity
{
  my  ($self) = @_;
  my  $loop;

  #Check beforehand whether the switch off configuration exists at all...
  if(!defined($self->{SIGNALS_MASTER_SWITCHOFF}->{SIGNALS_MASTER_SWITCHOFFLIST}))
  {
    return 0;
  }

  foreach $loop (@{$self->{SIGNALS_MASTER_SWITCHOFF}->{SIGNALS_MASTER_SWITCHOFFLIST}->
                                                      {SIGNALS_MASTER_SWITCHOFF_SIGNAL}})
  {
    if(!defined($self->{ConfigFile}) or ($self->{ConfigFile} eq ""))
    {
      #Init of file variable
      $self->{ConfigFile} = $loop->{FileRef};
    }

    #Check whether the FileRef of the actual Signals is the same as the stored one
    if($self->{ConfigFile} ne $loop->{FileRef})
    {
      #On, it's not -> exit and return 0;
      $self->{ConfigFile} = "";
      return 0;
    }
  }
  #All Signals are configured in the same file - good.
  return 1;
}

####################################################################################################
# SwitchOff_GetConfigFile
# Returns the file were the SwitchOff configuration was done in
# $_[0] MasterConf object
# Returns the file were the SwitchOff configuration was done in
####################################################################################################
sub SwitchOff_GetConfigFile
{
  my  ($self) = @_;
  if(defined($self->{ConfigFile}))
  {
    return $self->{ConfigFile};
  }
  else
  {
    return "";
  }
}

{
  1;
}
