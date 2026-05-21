package signals_std_ctrl_sub_switchoff;


####################################################################################################
# SwitchOff_SetConfFile
# Sets the config file of the switched off Signals
# $_[0] CTRL object
# $_[1] Name of config file
# Returns nothing
####################################################################################################
sub SwitchOff_SetConfFile
{
  my  ($self, $fileName)  = @_;
  if(defined($fileName))
  {
    $self->{CTRL}->{SWITCHOFF}->{CONFFILE}  = $fileName;
  }
  else
  {
    $self->{CTRL}->{SWITCHOFF}->{CONFFILE}  = "";
  }
}

####################################################################################################
# SwitchOff_GetConfFile
# Returns the name of the config file of the switched off Signals
# $_[0] CTRL object
# Returns the name of the config file of the switched off Signals
####################################################################################################
sub SwitchOff_GetConfFile
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{SWITCHOFF}->{CONFFILE}))
  {
    return $self->{CTRL}->{SWITCHOFF}->{CONFFILE};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# SwitchOff_GetNumSwitchedOff
# Returns the number of Signals that were actually switched off
# $_[0] CTRL object
# Returns the number of Signals that were actually switched off
####################################################################################################
sub SwitchOff_GetNumSwitchedOff
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{SWITCHOFF}->{NUMBERS}->{OFF}))
  {
    return $self->{CTRL}->{SWITCHOFF}->{NUMBERS}->{OFF};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# SwitchOff_SetSignalState
# Sets the switch off state of a Signal in the list
# $_[0] CTRL object
# $_[1] Signal name
# $_[2] State
# Returns nothing
####################################################################################################
sub SwitchOff_SetSignalState
{
  my  ($self, $sigName, $state) = @_;
  if(defined($sigName) and defined($state))
  {
    $self->{CTRL}->{SWITCHOFF}->{SIGNALLIST}->{$sigName}->{STATE} = $state;
  }
  if($state == signals_constants->SWITCHOFF_ISSWITCHEDOFF)
  {
    $self->{CTRL}->{SWITCHOFF}->{NUMBERS}->{OFF}++;
  }
}


####################################################################################################
# SwitchOff_SetUsage
# Sets the usage status of the switch off mechanism
# $_[0] CTRL object
# $_[1] Usage - 1 or 0
# Returns nothing
####################################################################################################
sub SwitchOff_SetUsage
{
  my  ($self, $usage) = @_;
  if(defined($usage))
  {
    $self->{CTRL}->{SWITCHOFF}->{USAGE} = $usage;
  }
  else
  {
    $self->{CTRL}->{SWITCHOFF}->{USAGE} = 0;
  }
}

####################################################################################################
# SwitchOff_GetUsage
# Returns the usage status of the switchoff mechanism
# $_[0] CTRL object
# Returns the usage status of the switchoff mechanism
####################################################################################################
sub SwitchOff_GetUsage
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{SWITCHOFF}->{USAGE}))
  {
    return $self->{CTRL}->{SWITCHOFF}->{USAGE};
  }
  else
  {
    return 0;
  }
}



####################################################################################################
# SwitchOff_CheckSignal
# Checks whether a Signal was switched off or not
## $_[0] Ctrl object
# $_[1] Signal name
# Returns 1 if the Signal was switched off and 0 if not
####################################################################################################
sub SwitchOff_CheckSignal
{
  my  ($self, $sigName) = @_;
  if(defined($self->{CTRL}->{SWITCHOFF}->{SIGNALLIST}->{$sigName}))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}


####################################################################################################
# SwitchOff_AddSignal
# Adds a Signal to the list of switched off Signals
# $_[0] Ctrl object
# $_[1] Signal name
# Returns nothing
####################################################################################################
sub SwitchOff_AddSignal
{
  my  ($self, $sigName) = @_;
  $self->{CTRL}->{SWITCHOFF}->{SIGNALLIST}->{$sigName} =  {
                                                            STATE =>  signals_constants->SWITCHOFF_TOBESWITCHEDOFF,
                                                          };
}

####################################################################################################
# SwitchOff_GetList
# Returns the list of switched off Signals
# $_[0] Ctrl object
# $_[1] State - if not given, ALL Signals in the list will be returned
# Returns the list of switched off Signals
####################################################################################################
sub SwitchOff_GetList
{
  my  ($self, $state) = @_;
  my  $loop;
  my  $retHash  = {};

  if(defined($self->{CTRL}->{SWITCHOFF}->{SIGNALLIST}))
  {
    if(defined($state))
    {
      foreach $loop (keys %{$self->{CTRL}->{SWITCHOFF}->{SIGNALLIST}})
      {
        if($self->{CTRL}->{SWITCHOFF}->{SIGNALLIST}->{$loop}->{STATE} == $state)
        {
          #State matches - put Signal into return hash
          $retHash->{$loop} = "";
        }
      }
      return $retHash;
    }
    else
    {
      return $self->{CTRL}->{SWITCHOFF}->{SIGNALLIST};
    }
  }
  else
  {
    return {};
  }
}

####################################################################################################
# SwitchOff_AddSignalNotFound
# Adds a Signal that was in the switchoff list but in the configuration
# $_[0] Ctrl object
# $_[1] Signal name
# Returns nothing
####################################################################################################
sub SwitchOff_AddSignalNotFound
{
  my  ($self, $sigName) = @_;
  $self->{CTRL}->{SWITCHOFF}->{SIGNALNOTFOUND}->{$sigName} = "";
}

####################################################################################################
# SwitchOff_GetListNotFound
# Returns the list of switched off Signals that were not found
# $_[0] Ctrl object
#
# Returns the list of switched off Signals that were not found
####################################################################################################
sub SwitchOff_GetListNotFound
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{SWITCHOFF}->{SIGNALNOTFOUND}))
  {
    return $self->{CTRL}->{SWITCHOFF}->{SIGNALNOTFOUND};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# SwitchOff_AddWarning
# Adds a warning
# $_[0] CTRL object
# $_[1] Warning text
# Returns nothing
####################################################################################################
sub SwitchOff_AddWarning
{
  my  ($self, $warning) = @_;
  push @{$self->{CTRL}->{SWITCHOFF}->{WARNINGS}}, $warning;
  #Also add the warning to conf_process.log
  signals_common::Warn( " Warning from SwitchOff configuration: " .
                        signals_constants->SIGNALS_MAPTEXT->{$warning});
}

####################################################################################################
# SwitchOff_GetWarnings
# Returns the list of warnings
# $_[0] CTRL object
# Returns the list of warnings
####################################################################################################
sub SwitchOff_GetWarnings
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{SWITCHOFF}->{WARNINGS}))
  {
    return $self->{CTRL}->{SWITCHOFF}->{WARNINGS};
  }
  else
  {
    return [];
  }
}





{1;}
