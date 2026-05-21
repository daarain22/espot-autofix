package signals_std_ctrl_sub_stdsignal;
use strict;
use warnings;
use Data::Dumper;
use Getopt::Long;
use File::Basename;
use File::Spec::Functions;


####################################################################################################
# GetSignal
#   Returns a signal that is stored in the SIGNALS section, refered by name
# $_[0] CTRL object
# $_[1] Signal name
# Returns the signal by it's name.  (or an empty hash if not available)
####################################################################################################
sub GetSignal
{
  my  ($self, $name)  = @_;
  return $self->CS_GetSignalBySigName($name);
}

####################################################################################################
# AddSignal
#   Adds a correct configured signal to the SIGNALS list
# $_[0] CTRL object
# $_[1] Signal object
# Returns 0 if everything went fine, else -1
####################################################################################################
sub AddSignal
{
  my  ($self, $signal)  = @_;
  return $self->CS_AddSignal($signal);
}

####################################################################################################
# GetSignals
#   Returns the complete Hash with all signals that were configured properly
# $_[0] CTRL object
# Returns all used Signals.  (or an empty hash if not available)
####################################################################################################
sub GetSignals
{
  my  ($self) = @_;
  return $self->CS_GetListSignamesByClassType(signals_constants->SIGNALS_TYPE_NORMAL);
}


####################################################################################################
# ExistsSignal
#   Checks whether a signal with given name exists
# $_[0] CTRL object
# $_[1] Signal name
#   Returns 1 if the signal exists, else 0
####################################################################################################
sub ExistsSignal
{
  my  ($self, $sigName) = @_;
  return $self->CS_ExistsSignalName($sigName);
}


####################################################################################################
# DelSignal
#   Deletes a signal from the list of used signals
# $_[0] CTRL object
# $_[1] Name of signal that shall be deleted
#   Returns 1 if the signal was deleted, else 0
####################################################################################################
sub DelSignal
{
  my  ($self, $sigName) = @_;
  return $self->CS_DelSignal($sigName);
}

####################################################################################################
# AddSignalUnused
#   Adds an incorrect configured signal to the SIGNALS UNUSED list
# $_[0] CTRL object
# $_[1] Name of signal
# $_[2] Used label
# $_[3] File reference
# $_[4] Reason for not using this signal
# Returns nothing
####################################################################################################
sub AddSignalUnused
{
  my  ($self, $name, $label,$module, $file, $reason)  = @_;
  $self->CS_AddSignalUnused($name, signals_constants->SIGNALS_TYPE_NORMAL, $label,$module, $file, $reason);
}

####################################################################################################
# GetSignalsUnused
#   Returns the complete Hash with all signals that were not configured properly
# $_[0] CTRL object
#  Returns the complete Hash with all signals that were not configured properly
#  (or an empty hash if not available)
####################################################################################################
sub GetSignalsUnused
{
  my  ($self) = @_;
  return $self->CS_GetSignalsUnusedByClassType(signals_constants->SIGNALS_TYPE_NORMAL);
}

####################################################################################################
# Handling of internal signal numbers
####################################################################################################
####################################################################################################
# GetSigNamesBySigNumInt
#   Returns a list of all signal names sorted by signal numbers
#   That list is sorted by internal signal number
# $_[0] CTRL object
#   Returns a list of all signal names sorted by signal numbers (or an empty array if not available)
####################################################################################################
sub GetSigNamesBySigNumInt
{
  my  ($self) = @_;
  return $self->CS_GetListSigNamesBySigNumIntByClassType(signals_constants->SIGNALS_TYPE_NORMAL);
}


####################################################################################################
# AddSigNumInt
#   Adds an internal signal number to the list
# $_[0] CTRL object
# $_[1] Signal number
# $_[2] Signal name
#   Returns 0 if evrything was fine, else -1
####################################################################################################
sub AddSigNumInt
{
  my  ($self, $sigNum, $sigName)  = @_;
  return $self->CS_AddSigNumInt($sigNum, $sigName, signals_constants->SIGNALS_TYPE_NORMAL);
}

####################################################################################################
# GetMaxSigNumIntDSC
#   Returns the maximum signal number having same DIA, CAN configuration
# $_[0] CTRL object
#   Returns the maximum signal number or -1 if not available
####################################################################################################
sub GetMaxSigNumIntDSC
{
  my  ($self) = @_;
  return $self->CS_GetSigNumIntMaxByClassType(signals_constants->SIGNALS_TYPE_NOLIM_UNITCONV_DSC);
}

####################################################################################################
# GetMaxSigNumIntDNSC
#   Returns the maximum signal number having different DIA, CAN configuration
# $_[0] CTRL object
#   Returns the maximum signal number or -1 if not available
####################################################################################################
sub GetMaxSigNumIntDNSC
{
  my  ($self) = @_;
  return $self->CS_GetSigNumIntMaxByClassType(signals_constants->SIGNALS_TYPE_NOLIM_UNITCONV_DNSC);
}

####################################################################################################
# GetMaxSigNumIntNoLimDSC
#   Returns the maximum signal number of a signal which is having same
#   DIA, CAN configuration and doesn't limit it's external value 
# $_[0] CTRL object
#   Returns the maximum signal number
####################################################################################################
sub GetMaxSigNumIntNoLimDSC
{
  my  ($self) = @_;
  return $self->CS_GetSigNumIntMaxByClassType(signals_constants->SIGNALS_TYPE_NOLIM_NOUNIT_DSC);
}

####################################################################################################
# GetMaxSigNumIntNoLimDNSC
#   Returns the maximum signal number of a signal which doesn't limit it's external value and having diff.
#   DIA, CAN configuration
# $_[0] CTRL object
#   Returns the maximum signal number
####################################################################################################
sub GetMaxSigNumIntNoLimDNSC
{
  my  ($self) = @_;
  return $self->CS_GetSigNumIntMaxByClassType(signals_constants->SIGNALS_TYPE_NOLIM_NOUNIT_DNSC);
}
####################################################################################################
# GetMaxSigNumIntLimDSC
#   Returns the maximum signal number of a signal which is having same DIA, 
#   CAN configuration and limits it's external value 
# $_[0] CTRL object
#   Returns the maximum signal number 
####################################################################################################
sub GetMaxSigNumIntLimDSC
{
  my  ($self) = @_;
  return $self->CS_GetSigNumIntMaxByClassType(signals_constants->SIGNALS_TYPE_BOTH_LIM_UNIT_DSC);
}
####################################################################################################
# GetMaxSigNumIntLimDNSC
#   Returns the maximum signal number of a signal which is having different DIA, CAN configuration and  
#   limits it's external value 
# $_[0] CTRL object
#   Returns the maximum signal number 
####################################################################################################
sub GetMaxSigNumIntLimDNSC
{
  my  ($self) = @_;
  return $self->CS_GetSigNumIntMaxByClassType(signals_constants->SIGNALS_TYPE_BOTH_LIM_UNIT_DNSC);
}
####################################################################################################
# GetMaxSigNumIntNoUnitConvDSC
#   Returns the maximum signal number of a signal having same DIA, 
#   CAN configuration and doesn't have any unit conversion
# $_[0] CTRL object
#   Returns the maximum signal number 
####################################################################################################
sub GetMaxSigNumIntNoUnitConvDSC
{
  my  ($self) = @_;
  return $self->CS_GetSigNumIntMaxByClassType(signals_constants->SIGNALS_TYPE_LIM_NOUNITCONV_DSC);
}

####################################################################################################
# GetMaxSigNumIntNoUnitConvDNSC
#   Returns the maximum signal number of a signal having different DIA, 
#   CAN configuration and doesn't have any unit conversion
# $_[0] CTRL object
#   Returns the maximum signal number 
####################################################################################################
sub GetMaxSigNumIntNoUnitConvDNSC
{
  my  ($self) = @_;
  return $self->CS_GetSigNumIntMaxByClassType(signals_constants->SIGNALS_TYPE_LIM_NOUNITCONV_DNSC);
}


####################################################################################################
# SetMaxSigNumIntDSC
#   Sets the maximum signal number having same DIA, 
#   CAN configuration
# $_[0] CTRL object
# $_[1] Number
#   Returns 0
####################################################################################################
sub SetMaxSigNumIntDSC
{
  my  ($self, $num) = @_;
  $self->CS_SetSigNumIntMaxByClassType($num, signals_constants->SIGNALS_TYPE_NOLIM_UNITCONV_DSC);
}

####################################################################################################
# SetMaxSigNumIntDNSC
#   Sets the maximum signal number having different DIA, 
#   CAN configuration
# $_[0] CTRL object
# $_[1] Number
#   Returns 0
####################################################################################################
sub SetMaxSigNumIntDNSC
{
  my  ($self, $num) = @_;
  $self->CS_SetSigNumIntMaxByClassType($num, signals_constants->SIGNALS_TYPE_NOLIM_UNITCONV_DNSC);
}
####################################################################################################
# SetMaxSigNumIntNoLimDSC
#   Sets the maximum signal number of a signal having same DIA, 
#   CAN configuration and doesn't limit it's external value
# $_[0] CTRL object
# $_[1] Value 
####################################################################################################
sub SetMaxSigNumIntNoLimDSC
{
  my  ($self, $num) = @_;
  $self->CS_SetSigNumIntMaxByClassType($num, signals_constants->SIGNALS_TYPE_NOLIM_NOUNIT_DSC);
}
####################################################################################################
# SetMaxSigNumIntNoLimDNSC
#   Sets the maximum signal number of a signal having different DIA, 
#   CAN configuration and doesn't limit it's external value 
# $_[0] CTRL object
# $_[1] Value 
####################################################################################################
sub SetMaxSigNumIntNoLimDNSC
{
  my  ($self, $num) = @_;
  $self->CS_SetSigNumIntMaxByClassType($num, signals_constants->SIGNALS_TYPE_NOLIM_NOUNIT_DNSC);
}
####################################################################################################
# SetMaxSigNumIntLimDSC
#   Sets the maximum signal number of a signal which is having same DIA, 
#   CAN configuration and limits it's external value
# $_[0] CTRL object
# $_[1] Value  
####################################################################################################
sub SetMaxSigNumIntLimDSC
{
  my  ($self, $num) = @_;
  $self->CS_SetSigNumIntMaxByClassType($num, signals_constants->SIGNALS_TYPE_BOTH_LIM_UNIT_DSC);
}

####################################################################################################
# SetMaxSigNumIntLimDNSC
#   Sets the maximum signal number of a signal which is having different DIA, 
#   CAN configuration and limits it's external value
# $_[0] CTRL object
# $_[1] Value  
####################################################################################################
sub SetMaxSigNumIntLimDNSC
{
  my  ($self, $num) = @_;
  $self->CS_SetSigNumIntMaxByClassType($num, signals_constants->SIGNALS_TYPE_BOTH_LIM_UNIT_DNSC);
}
####################################################################################################
# SetMaxSigNumIntNoUnitConvDSC
#   Sets the maximum signal number of a signal which is having same DIA, 
#   CAN configuration and doesn't have any unit conversion
# $_[0] CTRL object
# $_[1] Value  
####################################################################################################
sub SetMaxSigNumIntNoUnitConvDSC
{
  my  ($self, $num) = @_;
  $self->CS_SetSigNumIntMaxByClassType($num, signals_constants->SIGNALS_TYPE_LIM_NOUNITCONV_DSC);
}

####################################################################################################
# SetMaxSigNumIntNoUnitConvDNSC
#   Sets the maximum signal number of a signal which is having different DIA, 
#   CAN configuration and doesn't have any unit conversion
# $_[0] CTRL object
# $_[1] Value  
####################################################################################################
sub SetMaxSigNumIntNoUnitConvDNSC
{
  my  ($self, $num) = @_;
  $self->CS_SetSigNumIntMaxByClassType($num, signals_constants->SIGNALS_TYPE_LIM_NOUNITCONV_DNSC);
}

####################################################################################################
# Handling of internal signal numbers
####################################################################################################


{1;}
