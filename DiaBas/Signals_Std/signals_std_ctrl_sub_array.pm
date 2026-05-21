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

package signals_std_ctrl_sub_array;
use strict;
use warnings;

####################################################################################################
# Handling of array signals that were created
####################################################################################################

####################################################################################################
# GetArraySignal
#   Returns an array signal refered by name
# $_[0] CTRL object
# $_[1] Signal name
####################################################################################################
sub GetArraySignal
{
  my  ($self, $name)  = @_;
  return $self->CS_GetSignalBySigName($name);
}
####################################################################################################
# DelArraySignal
#   Deletes a array signal refered by name
# $_[0] CTRL object
# $_[1] Signal name
####################################################################################################
sub DelArraySignal
{
  my  ($self, $name)  = @_;
  return $self->CS_DelSignal($name);
}

####################################################################################################
# AddArraySignal
#   Adds a correct configured signal to the SIGNALS list
# $_[0] CTRL object
# $_[1] Signal object
####################################################################################################
sub AddArraySignal
{
  my  ($self, $signal)  = @_;
  return $self->CS_AddSignal($signal);
}

####################################################################################################
# GetArraySignals
#   Returns the complete Hash with all signals that were configured properly
# $_[0] CTRL object
####################################################################################################
sub GetArraySignals
{
  my  ($self) = @_;
  return $self->CS_GetListSignamesByClassType(signals_constants->SIGNALS_TYPE_ARRAY);
}


####################################################################################################
# ExistsArraySignal
#   Checks whether a signal with given name exists
# $_[0] CTRL object
# $_[1] Signal name
#   Returns 1 if the signal exists, else 0
####################################################################################################
sub ExistsArraySignal
{
  my  ($self, $sigName) = @_;
  return $self->CS_ExistsSignalName($sigName);
}

####################################################################################################
# AddArraySignalUnused
#   Adds an unused array signal to the SIGNALS list
# $_[0] CTRL object
# $_[1] Signal object
####################################################################################################
sub AddArraySignalUnused
{
  my  ($self, $signal)  = @_;
  $self->CS_AddSignalUnused(  $signal->{SIGNAME},
                              signals_constants->SIGNALS_TYPE_ARRAY,
                              $signal->{MESSAGENAME},
							  $signal->{COMPNAME},
                              $signal->{FILEREF},
                              $signal->{REASON}
                            );
}
####################################################################################################
# GetArraySignalsUnused
#   Returns an array containing all unused array Signals
# $_[0] CTRL object
####################################################################################################
sub GetArraySignalsUnused
{
  my  ($self)  = @_;
  return $self->CS_GetSignalsUnusedByClassType(signals_constants->SIGNALS_TYPE_ARRAY);
}

####################################################################################################
# GetNameBySigNum_Array
# Returns the name of a array signal by it's signal number
# $_[0] CTRL object
# $_[1] Signal number
# Returns the name of a array signal by it's signal number
####################################################################################################
sub GetNameBySigNum_Array
{
  my  ($self, $sigNum)  = @_;
  return $self->CS_GetSigNameBySigNumInt($sigNum);
}

####################################################################################################
# GetAllSigNums_Array
# Returns an array containing all array signal numbers
# $_[0] CTRL object
# Returns an array containing all array signal numbers
####################################################################################################
sub GetAllSigNums_Array
{
  my  ($self) = @_;
  return $self->CS_GetListSigNumIntByClassType(signals_constants->SIGNALS_TYPE_ARRAY);
}

####################################################################################################
# SetSigNumMax_Array
# Sets the maximum signal number for array signals
# $_[0] CTRL object
# $_[1] Offset value
# Returns nothing
####################################################################################################
sub SetSigNumMax_Array
{
  my  ($self, $max) = @_;
  $self->CS_SetSigNumIntMaxByClassType($max, signals_constants->SIGNALS_TYPE_ARRAY);
}

####################################################################################################
# GetSigNumMax_Array
# Returns the maximum signal number for array signals
# $_[0] CTRL object
# Returns the maximum signal number for array signals
####################################################################################################
sub GetSigNumMax_Array
{
  my  ($self) = @_;
  return $self->CS_GetSigNumIntMaxByClassType(signals_constants->SIGNALS_TYPE_ARRAY);
}



####################################################################################################
# GetArraySigNamesBySigNumInt
#   Returns a list of all signal names sorted by signal numbers
#   That list is sorted by internal signal number
# $_[0] CTRL object
#   Returns a list of all signal names sorted by signal numbers
####################################################################################################
sub GetArraySigNamesBySigNumInt
{
  my  ($self) = @_;
  return $self->CS_GetListSigNamesBySigNumIntByClassType(signals_constants->SIGNALS_TYPE_ARRAY)
}

####################################################################################################
# AddArraySigNumInt
#   Adds an internal signal number to the list
# $_[0] CTRL object
# $_[1] Signal number
# $_[2] Signal name
#   Returns 0 if evrything was fine, else -1
####################################################################################################
sub AddArraySigNumInt
{
  my  ($self, $sigNum, $sigName)  = @_;
  return $self->CS_AddSigNumInt($sigNum, $sigName, signals_constants->SIGNALS_TYPE_ARRAY);
}

{1;}
