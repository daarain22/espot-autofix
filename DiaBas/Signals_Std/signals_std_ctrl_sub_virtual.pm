package signals_std_ctrl_sub_virtual;
use strict;
use warnings;
use Data::Dumper;
use Getopt::Long;
use File::Basename;
use File::Spec::Functions;

####################################################################################################
# Handling of virtual signals that were created
####################################################################################################

####################################################################################################
# GetVirtualSignal
#   Returns a virtual signal that is stored in the VIRTUAL_SIGNALS section, refered by name
# $_[0] CTRL object
# $_[1] Signal name
####################################################################################################
sub GetVirtualSignal
{
  my  ($self, $name)  = @_;
  return $self->CS_GetSignalBySigName($name);
}
####################################################################################################
# DelVirtualSignal
#   Deletes a virtual signal that is stored in the VIRTUAL_SIGNALS section, refered by name
# $_[0] CTRL object
# $_[1] Signal name
####################################################################################################
sub DelVirtualSignal
{
  my  ($self, $name)  = @_;
  return $self->CS_DelSignal($name);
}

####################################################################################################
# AddVirtualSignal
#   Adds a correct configured signal to the SIGNALS list
# $_[0] CTRL object
# $_[1] Signal object
####################################################################################################
sub AddVirtualSignal
{
  my  ($self, $signal)  = @_;
  return $self->CS_AddSignal($signal);
}

####################################################################################################
# GetVirtualSignals
#   Returns the complete Hash with all signals that were configured properly
# $_[0] CTRL object
####################################################################################################
sub GetVirtualSignals
{
  my  ($self) = @_;
  return $self->CS_GetListSignamesByClassType(signals_constants->SIGNALS_TYPE_VIRTUAL);
}


####################################################################################################
# ExistsVirtualSignal
#   Checks whether a signal with given name exists
# $_[0] CTRL object
# $_[1] Signal name
#   Returns 1 if the signal exists, else 0
####################################################################################################
sub ExistsVirtualSignal
{
  my  ($self, $sigName) = @_;
  return $self->CS_ExistsSignalName($sigName);
}

####################################################################################################
# AddVirtualSignalUnused
#   Adds an unused virtual signal to the SIGNALS list
# $_[0] CTRL object
# $_[1] Signal object
####################################################################################################
sub AddVirtualSignalUnused
{
  my  ($self, $signal)  = @_;
  $self->CS_AddSignalUnused(  $signal->{SIGNAME},
                              signals_constants->SIGNALS_TYPE_VIRTUAL,
                              "",
							  $signal->{COMPNAME},
                              $signal->{FILEREF},
                              $signal->{REASON}
                            );
}
####################################################################################################
# GetVirtualSignalsUnused
#   Returns an array containing all unused virtual Signals
# $_[0] CTRL object
####################################################################################################
sub GetVirtualSignalsUnused
{
  my  ($self)  = @_;
  return $self->CS_GetSignalsUnusedByClassType(signals_constants->SIGNALS_TYPE_VIRTUAL);
}

####################################################################################################
# GetNameBySigNum_Virtual
# Returns the name of a virtual signal by it's signal number
# $_[0] CTRL object
# $_[1] Signal number
# Returns the name of a virtual signal by it's signal number
####################################################################################################
sub GetNameBySigNum_Virtual
{
  my  ($self, $sigNum)  = @_;
  return $self->CS_GetSigNameBySigNumInt($sigNum);
}

####################################################################################################
# GetAllSigNums_Virtual
# Returns an array containing all virtual signal numbers
# $_[0] CTRL object
# Returns an array containing all virtual signal numbers
####################################################################################################
sub GetAllSigNums_Virtual
{
  my  ($self) = @_;
  return $self->CS_GetListSigNumIntByClassType(signals_constants->SIGNALS_TYPE_VIRTUAL);
}

####################################################################################################
# SetSigNumMax_Virtual
# Sets the maximum signal number for virtual signals
# $_[0] CTRL object
# $_[1] Offset value
# Returns nothing
####################################################################################################
sub SetSigNumMax_Virtual
{
  my  ($self, $max) = @_;
  $self->CS_SetSigNumIntMaxByClassType($max, signals_constants->SIGNALS_TYPE_VIRTUAL);
}

####################################################################################################
# GetSigNumMax_Virtual
# Returns the maximum signal number for virtual signals
# $_[0] CTRL object
# Returns the maximum signal number for virtual signals
####################################################################################################
sub GetSigNumMax_Virtual
{
  my  ($self) = @_;
  return $self->CS_GetSigNumIntMaxByClassType(signals_constants->SIGNALS_TYPE_VIRTUAL);
}



####################################################################################################
# GetVirtualSigNamesBySigNumInt
#   Returns a list of all signal names sorted by signal numbers
#   That list is sorted by internal signal number
# $_[0] CTRL object
#   Returns a list of all signal names sorted by signal numbers
####################################################################################################
sub GetVirtualSigNamesBySigNumInt
{
  my  ($self) = @_;
  return $self->CS_GetListSigNamesBySigNumIntByClassType(signals_constants->SIGNALS_TYPE_VIRTUAL)
}

####################################################################################################
# AddVirtualSigNumInt
#   Adds an internal signal number to the list
# $_[0] CTRL object
# $_[1] Signal number
# $_[2] Signal name
#   Returns 0 if evrything was fine, else -1
####################################################################################################
sub AddVirtualSigNumInt
{
  my  ($self, $sigNum, $sigName)  = @_;
  return $self->CS_AddSigNumInt($sigNum, $sigName, signals_constants->SIGNALS_TYPE_VIRTUAL);
}

####################################################################################################
# GetInvalidVirtualSignalLengthCount
#   Returns the count of Virtual Signals whose length is configured more than 32
# $_[0] CTRL object
#   Returns 0 if there are no Virtual Signals with the length configured more than 32
####################################################################################################
sub GetInvalidVirtualSignalLengthCount
{
    my  ($self) = @_;
    my  $sigNum;
    my  $sigName;
    my  $signal;
    my  $length;
    my  @virtSignals = $self->GetAllSigNums_Virtual();
    my  $count = 0;
    
    foreach $sigNum (@virtSignals)
    {
        $sigName = $self->GetNameBySigNum_Virtual($sigNum);
        $signal  = $self->GetVirtualSignal($sigName);
        $length = $signal->GetLength();
        
        if(($signal->GetFctAdvanced() eq "FALSE") && $length > 32)
        {
            $count++;
        }
    }
    return $count;
}

####################################################################################################
# GetNumberOf_AdvancedVirtual
#   Returns the count of Advanced Virtual Signals in the project
# $_[0] CTRL object
#   Returns 0 if there are no Advanced Virtual Signals in the project
####################################################################################################
sub GetNumberOf_AdvancedVirtual
{
    my  ($self) = @_;
    my  $sigNum;
    my  $sigName;
    my  $signal;
    my  @virtSignals = $self->GetAllSigNums_Virtual();
    my  $count = 0;
    
    foreach $sigNum (@virtSignals)
    {
        $sigName = $self->GetNameBySigNum_Virtual($sigNum);
        $signal  = $self->GetVirtualSignal($sigName);
		
        if($signal->GetFctAdvanced eq "TRUE")
        {
            $count++;
        }
    }
    return $count;
}

{1;}
