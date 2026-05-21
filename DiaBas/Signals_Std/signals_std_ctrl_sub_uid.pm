package signals_std_ctrl_sub_uid;


####################################################################################################
# UID_GetMaxUID
# Returns the biggest uID
# $_[0] Ctrl object
# Returns the biggest uID
####################################################################################################
sub UID_GetMaxUID
{
  my  ($self) = @_;
  if(defined($self->{UID}->{MAXUID}))
  {
    return $self->{UID}->{MAXUID};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# UID_GetMinUID
# Returns the smallest uID
# $_[0] Ctrl object
# Returns the smallest uID
####################################################################################################
sub UID_GetMinUID
{
  my  ($self) = @_;
  if(defined($self->{UID}->{MINUID}))
  {
    return $self->{UID}->{MINUID};
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# UID_SetUsed
# Sets the usage status of a Signal in the uID list
# $_[0] Ctrl object
# $_[1] Signal name
# Returns nothing
####################################################################################################
sub UID_SetUsed
{
  my  ($self, $name)  = @_;
  if(defined($self->{UID}->{SIGNALLIST}->{$name}))
  {
    $self->{UID}->{SIGNALLIST}->{$name}->{USED} = 1;
  }
}

####################################################################################################
# UID_GetUsed
# Returns whether a configured uID was used, i.e. if the Signal that belongs to this uID exists
# $_[0] Ctrl object
# $_[1] uID
# Returns whether a configured uID was used, i.e. if the Signal that belongs to this uID exists
# Returns -1 if the uID doesn't exist at all
####################################################################################################
sub UID_GetUsed
{
  my  ($self, $uid) = @_;
  if(defined($self->{UID}->{UIDLIST}->{$uid}))
  {
    return $self->{UID}->{UIDLIST}->{$uid}->{USED};
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# UID_AddMissingUID
# Adds a Signal that doesn't have an uID to the list
# $_[0] Ctrl object
# $_[1] Signal name
# Returns nothing
####################################################################################################
sub UID_AddMissingUID
{
  my  ($self, $name)  = @_;
  $self->{UID}->{MISSING}->{$name} = "";
}

####################################################################################################
# UID_GetMissingUIDList
# Returns the list of Signals that don't have an uID
# $_[0] Ctrl object
# Returns the list of Signals that don't have an uID (empty hash if not available)
####################################################################################################
sub UID_GetMissingUIDList
{
  my  ($self) = @_;
  if(defined($self->{UID}->{MISSING}))
  {
    return $self->{UID}->{MISSING};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# UID_SetFile
# Stores the file the uIDs were configured in
# $_[0] Ctrl object
# $_[1] Filename
# Returns nothing
####################################################################################################
sub UID_SetFile
{
  my  ($self, $file)  = @_;

  if(defined($file))
  {
    $self->{UID}->{FILENAME} = $file;
  }
  else
  {
    $self->{UID}->{FILENAME} = "";
  }
}

####################################################################################################
# UID_GetFile
# Returns the file the uIDs were configured in
# $_[0] Ctrl object
# Returns the file the uIDs were configured in (Empty string if not available)
####################################################################################################
sub UID_GetFile
{
  my  ($self) = @_;
  if(defined($self->{UID}->{FILENAME}))
  {
    return $self->{UID}->{FILENAME};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# UID_SetUsage
# Sets the usage state of uIDs
# $_[0] Ctrl object
# $_[1] State
# Returns nothing
####################################################################################################
sub UID_SetUsage
{
  my  ($self, $state) = @_;
  $self->{UID}->{USEUID} = $state;
}

####################################################################################################
# UID_IsUsed
# Returns whether uIDs are used or not
# $_[0] Ctrl object
# Returns 1 if uIDs will be used, else 0
####################################################################################################
sub UID_IsUsed
{
  my  ($self) = @_;
  if(defined($self->{UID}->{USEUID}))
  {
    if($self->{UID}->{USEUID} == 1)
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
# UID_AddSignal
# Adds a Signal to the uID list
# $_[0] Ctrl object
# $_[1] Name of Signal
# $_[2] uID
####################################################################################################
sub UID_AddSignal
{
  my  ($self, $name, $uID)  = @_;
  #Store the signal in the signal list
  $self->{UID}->{SIGNALLIST}->{$name} = {
                                          NAME  =>  $name,
                                          UID   =>  $uID,
                                        };
}

####################################################################################################
# UID_GetUID
# Returns the uID of a Signal by it's name
# $_[0] Ctrl object
# $_[1] Signal name
# Returns the uID of a Signal by it's name. If the Signal doesn't exist, the return value will be -1
####################################################################################################
sub UID_GetUID
{
  my  ($self, $name)  = @_;
  if(defined($self->{UID}->{SIGNALLIST}->{$name}))
  {
    return $self->{UID}->{SIGNALLIST}->{$name}->{UID};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# UID_GetName
# Returns a Signal name by it's uID
# $_[0] Ctrl object
# $_[1] uID
# Returns a Signal name by it's uID or an empty name if the uID doesn't exist
####################################################################################################
sub UID_GetName
{
  my  ($self, $uID) = @_;
  if(defined($self->{UID}->{UIDLIST}->{$uID}))
  {
    $self->{UID}->{UIDLIST}->{$uID}->{NAME};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# UID_SignalUsage
# Returns whether an uID has an according Signal
# $_[0] Ctrl object
# $_[1] uID
# Returns whether an uID has an according Signal (-1 if something is wrong)
####################################################################################################
sub UID_SignalUsage
{
  my  ($self, $uID) = @_;
  if(defined($self->{UID}->{UIDLIST}->{$uID}))
  {
    if(defined($self->{UID}->{UIDLIST}->{$uID}->{USED}))
    {
      return $self->{UID}->{UIDLIST}->{$uID}->{USED};
    }
    else
    {
      return -1;
    }
  }
  else
  {
    return -1;
  }
}
####################################################################################################
# UID_AddFaulty
# Adds a faulty Signal
# $_[0] Ctrl object
# $_[1] Name of Signal
# $_[2] UID
# $_[3] Reason for declaring it faulty
# Returns nothing
####################################################################################################
sub UID_AddFaulty
{
  my  ($self, $name, $uid, $reason) = @_;
  $self->{UID}->{FAULTY}->{$name} = {
                                      NAME  =>  $name,
                                      REASON=>  $reason,
                                      UID   =>  $uid,
                                    };
}

####################################################################################################
# UID_GetFaulty
# Returns the list of faulty Signals
# $_[0] Ctrl object
# Returns the list of faulty Signals
####################################################################################################
sub UID_GetFaulty
{
  my  ($self) = @_;
  return $self->{UID}->{FAULTY};
}

####################################################################################################
# UID_GetUIDList
# Returns a list of all uIDs
# $_[0] Ctrl object
# Returns a list of all uIDs (or an empty hash if not available)
####################################################################################################
sub UID_GetUIDList
{
  my  ($self) = @_;
  if(defined($self->{UID}->{UIDLIST}))
  {
    return $self->{UID}->{UIDLIST};
  }
  else
  {
    return {};
  }
}

####################################################################################################
# End of uID handling
####################################################################################################


{1;}
