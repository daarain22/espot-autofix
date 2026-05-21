package signals_std_ctrl_sub_pid;
use strict;
use warnings;
use Data::Dumper;

####################################################################################################
# SetISOConfPresence
# Stores whether a ISO configuration is present or not
# $_[0] CTRL object
# $_[1] Switch. Allowed values:
#               0:  ISO conf is not present
#               1:  ISO conf is present
# Returns nothing
####################################################################################################
sub SetISOConfPresence
{
  my  ($self, $value) = @_;
  if(signals_conf_basetypes::IsValid("VB", {content => $value}))
  {
    $self->{ISOCONF}{PRESENCE} = signals_conf_basetypes::MapBoolean($value);
  }
}
####################################################################################################
# GetISOConfPresence
# Returns whether a ISO configuration is present or not
# $_[0] CTRL object
# Returns
#  0:  ISO conf is not present
#  1:  ISO conf is present
####################################################################################################
sub GetISOConfPresence
{
  my  ($self) = @_;
  return $self->{ISOCONF}{PRESENCE};
}


####################################################################################################
# StoreISOConf
# Stores the ISO configuration
# $_[0] CTRL object
# $_[1] Pointer to ISO configuration
# Returns nothing
####################################################################################################
sub StoreISOConf
{
  my  ($self, $isoConf)  = @_;
  if(defined($isoConf))
  {
    $self->{ISOCONF}{OBJECT}   = $isoConf; 
  }
}
####################################################################################################
# GetSOConf
# Returns the ISO configuration
# $_[0] CTRL object
# Returns the ISO configuration
####################################################################################################
sub GetISOConf
{
  my  ($self)  = @_;
  if(defined($self->{ISOCONF}{OBJECT}))
  {
    return $self->{ISOCONF}{OBJECT};
  }
  else
  {
    return undef;
  }
}



####################################################################################################
# PIDArrayAddWarning
# Adds a warning test to the PID array length section
# $_[0] CTRL object
# $_[1] Warning test
#
# Returns nothing
####################################################################################################
sub PIDArrayAddWarning
{
  my  ($self, $warn)  = @_;

  push @{$self->{CTRL}->{NUMBERS}->{PID}->{WARNINGS}}, $warn;
  $self->{CTRL}->{NUMBERS}->{PID}->{DOREPORT} = 2;
  signals_common::Warn($warn);
}

####################################################################################################
# PIDArrayGetWarnings
# Returns a pointer to an array containing all warnings for the PID array as a string
# $_[0] CTRL object
#
# Returns a pointer to an array containing all warnings for the PID array as a string
####################################################################################################
sub PIDArrayGetWarnings
{
  my  ($self) = @_;

  if(defined($self->{CTRL}->{NUMBERS}->{PID}->{WARNINGS}))
  {
    return $self->{CTRL}->{NUMBERS}->{PID}->{WARNINGS};
  }
}


####################################################################################################
# PIDArrayGetNumberOfWarnings
# Returns the number of warnings that are stored for the PID array
# $_[0] CTRL object
#
# Returns the number of warnings that are stored for the PID array
####################################################################################################
sub PIDArrayGetNumberOfWarnings
{
  my  ($self) = @_;

  return scalar(@{$self->{CTRL}->{NUMBERS}->{PID}->{WARNINGS}});
}





####################################################################################################
# PIDArrayIsAdjByConf
# Returns whether the PID array length was set by the configuration
# $_[0] CTRL object
#
# Returns whether the PID array length was set by the configuration
#   0 - No, length was set by number of PID signals
#   1 - Yes, length was set manually by configuration
####################################################################################################
sub PIDArrayIsAdjByConf
{
  my  ($self) = @_;

  if(defined($self->{CTRL}->{NUMBERS}->{PID}->{ADJBYCONF}))
  {
    return $self->{CTRL}->{NUMBERS}->{PID}->{ADJBYCONF};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# PIDArraySetIsAdjByConf
# Sets whether the PID array length was set manually or not
# $_[0] CTRL object
# $_[1] Parameter whether the setting was manually
#       0 - length was taken from number of PID signals
#       1 - length was configured manually
#
# Returns nothing
####################################################################################################
sub PIDArraySetIsAdjByConf
{
  my  ($self, $par) = @_;

  if(defined($par))
  {
    if($par == 0)
    {
      #Switch off manual configuration
      $self->{CTRL}->{NUMBERS}->{PID}->{ADJBYCONF} = 0;
      if($self->{CTRL}->{NUMBERS}->{PID}->{DOREPORT} != 2)
      {
        #Switch off the report unless it's necessary to report the warnings
        $self->{CTRL}->{NUMBERS}->{PID}->{DOREPORT} = 0;
      }
    }
    elsif($par == 1)
    {
      $self->{CTRL}->{NUMBERS}->{PID}->{ADJBYCONF} = 1;
      if($self->{CTRL}->{NUMBERS}->{PID}->{DOREPORT} != 2)
      {
        #Switch off the report unless it's necessary to report the warnings
        $self->{CTRL}->{NUMBERS}->{PID}->{DOREPORT} = 1;
      }
    }
  }
}

####################################################################################################
# PIDArraySetLengthByConf
# Sets the length of the PID array given by configuration
# $_[0] CTRL object
# $_[1] Length
# Returns 0 if everything went fine, else 1
####################################################################################################
sub PIDArraySetLengthByConf
{
  my  ($self, $length)  = @_;

  if(defined($length) and $length >= 0 and $length <= 255 )
  {
    $self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCONF} = $length;
    return 0;
  }
  else
  {
    return 1;
  }
}

####################################################################################################
# PIDArrayGetLengthByConf
# Returns the length of the PID array given by configuration
# $_[0] CTRL object
#
# Returns the length of the PID array
####################################################################################################
sub PIDArrayGetLengthByConf
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCONF}))
  {
    return $self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCONF};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# PIDArrayGetLengthByCalc
# Returns the length of the PID array given by configuration
# $_[0] CTRL object
#
# Returns the length of the PID array
####################################################################################################
sub PIDArrayGetLengthByCalc
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCALC}))
  {
    return $self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCALC};
  }
  else
  {
    return 0;
  }
}


####################################################################################################
# PIDArraySetLengthByCalc
# Sets the length of the PID by calculation
# $_[0] CTRL object
# $_[1] PId array length
# Returns nothing
####################################################################################################
sub PIDArraySetLengthByCalc
{
  my  ($self, $length)  = @_;
  if(defined($length) and $length >= 0)
  {
    $self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCALC} = $length;
  }
}


####################################################################################################
# PIDArrayGetLength
# Returns the length of the PID array (either the calculated or configured one)
# $_[0] CTRL object
#
# Returns the length of the PID array
####################################################################################################
sub PIDArrayGetLength
{
  my  ($self) = @_;

  if(defined($self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCONF}) and
     defined($self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCALC})
    )
  {
    if($self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCONF} >
       $self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCALC})
    {
      $self->{CTRL}->{NUMBERS}->{PID}->{LENGTH} =  $self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCONF};
    }
    else
    {
      $self->{CTRL}->{NUMBERS}->{PID}->{LENGTH} =  $self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCALC};
    }
  }
  else
  {
    $self->{CTRL}->{NUMBERS}->{PID}->{LENGTH} = 0;
  }
  return $self->{CTRL}->{NUMBERS}->{PID}->{LENGTH};
}





####################################################################################################
# GetNum_PID
#   Returns the number of PIDs that are used
# $_[0] CTRL object
#   Returns the number of PIDs that are used or -1
####################################################################################################
sub GetNum_PID
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{PID}->{USED}))
  {
    return (scalar keys %{$self->{CTRL}->{NUMBERS}->{PID}->{USED}});
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# GetPID
#   Return the hash that contains the information for one PID, that is identified via PID number
# $_[0] CTRL object
# $_[1] PID number
#   Return the hash that contains the information for one PID, that is identified via PID number
#   If the PID doesn't exist, an empty hash will be returned.
####################################################################################################
sub GetPID
{
  my  ($self, $pid) = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{PID}->{USED}->{$pid}))
  {
    return $self->{CTRL}->{NUMBERS}->{PID}->{USED}->{$pid};
  }
  else
  {
    return {};
  }
}
####################################################################################################
# GetListOfPIDs
# Returns an array containing all PID numbers
# $_[0]   CTRL object
# Returns an array containing all PID numbers
####################################################################################################
sub GetListOfPIDs
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{PID}->{USED}))
  {
    return (sort {$a <=> $b} keys %{$self->GetPIDs()});
  }
  else
  {
    return ();
  }
}

####################################################################################################
# GetPIDs
#   Returns all used PIDs
# $_[0]   CTRL object
#   Returns all used PIDs  (or an empty hash if not available)
####################################################################################################
sub GetPIDs
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{PID}->{USED}))
  {
    return $self->{CTRL}->{NUMBERS}->{PID}->{USED};
  }
  else
  {
    return {};
  }
}


####################################################################################################
# AddPID
# Adds a PID to the list of all used PIDs
# $_[0] CTRL object
# $_[1] PID number
# $_[2] Tells whether this PID is overlong or not
# $_[3] Index
# $_[4] Name of used signal
# Returns nothing, as all error checks have been executed in signals_std_pidctrl->HandlePID already
####################################################################################################
sub AddPID
{
  my  ($self, $pidNum,$isoverlong, $startBit, $endBit,$length, $signal) = @_;
  #Store the PID under PID number and index
  if(!defined($self->{CTRL}->{NUMBERS}->{PID}->{USED}->{$pidNum}))
  {
    #First occurence of this PID, create new
    $self->{CTRL}->{NUMBERS}->{PID}->{USED}->{$pidNum} =
    {
      PID_HEX         =>  signals_common::Dez2Hex($pidNum),
	  IS_OVERLONG     =>  $isoverlong ,
      PID_HEX_REPORT  =>  "\$" . uc(sprintf("%02x", $pidNum)),
    };
  }
  $self->{CTRL}->{NUMBERS}->{PID}->{USED}->{$pidNum}->{INDICES}->{$startBit} =
  {
    SIGNAME   =>  $signal->GetName(),
    SIGTYPE   =>  $signal->GetClassType(),
    LENGTH    =>  $length,
    ENDBIT    =>  $endBit,
  };
  #Increment the number of PID entries
  $self->{CTRL}->{NUMBERS}->{PID}->{LENGTHBYCALC}++;

}


####################################################################################################
# GetPIDNotUseds
#   Returns all used PIDs
# $_[0]   CTRL object
#   Returns all used PIDs  (or an empty array if not available)
####################################################################################################
sub GetPIDsNotUsed
{
  my  ($self) = @_;
  if(defined($self->{CTRL}->{NUMBERS}->{PID}->{UNUSED}))
  {
    return $self->{CTRL}->{NUMBERS}->{PID}->{UNUSED}
  }
  else
  {
    return [];
  }
}

####################################################################################################
# AddPIDNotUsed
#   Adds a PID to the list of all used PIDs
# $_[0] CTRL object
# $_[1] PID number
# $_[2] Index
# $_[3] Name of used signal
# $_[4] Name of used message
# $_[5] Reason why not using this PID
# $_[6] Name of the Signal that received the PID instead
#   Returns 0
####################################################################################################
sub AddPIDNotUsed
{
  my  ($self, $pid, $idx, $nameSignal, $nameMessage, $reason, $sigName2)  = @_;
  push @{$self->{CTRL}->{NUMBERS}->{PID}->{UNUSED}},
  {
    PID     =>  $pid,
    IDX     =>  $idx,
    SIGNAME =>  $nameSignal,
    MESSAGE =>  $nameMessage,
    REASON  =>  $reason,
    SIGNAL2 =>  $sigName2,        #<< Note - SIGNAL2 is the Signal that finally received the PID
  };
  return 0;
}


####################################################################################################
# PID_AddSupportSignal
# Stores a Signal that has the support info removed in a common list
# $_[0] CTRL object
# $_[1] Signal name
# Returns nothing
####################################################################################################
sub PID_AddSupportSignal
{
  my  ($self, $sigName) = @_;
  push @{$self->{ISOCONF}{SUPPORTSIGNALS}}, $sigName;
}

####################################################################################################
# PID_GetListSupportSignals
# Returns the list of all Signal names that were configured on a support byte
#
# Returns an array containing all Signal names that were configured on a support byte
####################################################################################################
sub PID_GetListSupportSignals
{
  my  ($self) = @_;
  if(defined($self->{ISOCONF}{SUPPORTSIGNALS}))
  {
    return $self->{ISOCONF}{SUPPORTSIGNALS};
  }
  else
  {
    return[];
  }
}
####################################################################################################
# StorePIDArrayRequest
# Stores a PID array length configuration
# $_[0] CTRL object
# $_[1] Pointer to signals_std_pidarrayconf object
# Returns nothing
####################################################################################################
sub StorePIDArrayRequest
{
  my  ($self, $request) = @_;
  $self->{CTRL}{NUMBERS}{PID}{CONFREQUEST} = $request;
}

####################################################################################################
# GetPIDArrayRequest
# Returns the PID array length configuration
# $_[0] CTRL object
# Returns the PID array length configuration
####################################################################################################
sub GetPIDArrayRequest
{
  my  ($self) = @_;
  if(defined($self->{CTRL}{NUMBERS}{PID}{CONFREQUEST}))
  {
    return $self->{CTRL}{NUMBERS}{PID}{CONFREQUEST};
  }
  else
  {
    return signals_std_pidarrayconf->New();
  }
}

####################################################################################################
# IsPIDArrayConfRequest
# Returns whether a PID array length was configured
# $_[0] CTRL object
#
# Returns:
#   1:  Yes, a request exists
#   0:  No request
####################################################################################################
sub IsPIDArrayConfRequest
{
  my  ($self) = @_;
  if(defined($self->{CTRL}{NUMBERS}{PID}{CONFREQUEST}))
  {
    return 1;
  }
  else
  {
    return 0;
  }
}
####################################################################################################
# AddPIDWarning
# Adds a warning message to the PID 
# $_[0] Signal object
# $_[1] PID number
# $_[2] Warning text
# Returns nothing
####################################################################################################
sub AddPIDWarning
{
  my  ($self,$pidNum,$warning) = @_;
  if(defined($warning))
  {
    $self->{CTRL}->{NUMBERS}->{PID}->{USED}->{$pidNum}->{HINTS} =
    {
        WARNING  => $warning,
    };
  }
}
####################################################################################################
# GetPIDWarning
# Returns warnings that were assigned to this PID
# $_[0] Signal object
# $_[1] PID number
# Returns warnings that were assigned to this PID
####################################################################################################
sub GetPIDWarning
{
  my  ($self,$pidNum) = @_;
  my  $space = " " x 124;
  if(defined($self->{CTRL}->{NUMBERS}->{PID}->{USED}->{$pidNum}->{HINTS}->{WARNING}))
  {
    return $self->{CTRL}->{NUMBERS}->{PID}->{USED}->{$pidNum}->{HINTS}->{WARNING};
  }
  else
  {
    # Append the spaces when there are no warnings for the given PID
    return "No warnings".$space;
  }
}

{1;}
