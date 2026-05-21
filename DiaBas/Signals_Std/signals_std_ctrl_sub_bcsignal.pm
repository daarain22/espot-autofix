package signals_std_ctrl_sub_bcsignal;
use strict;
use warnings;
use Data::Dumper;
use Getopt::Long;
use File::Basename;
use File::Spec::Functions;

####################################################################################################
# Handling of Bit combiner signals
####################################################################################################


####################################################################################################
# BCAddSrcSignal
# Adds a source Signal (OBD Signal) to the report list
# $_[0] CTRL object
# $_[1] Pointer to Source Signal
# $_[2] Pointer to Destination Signal
# $_[3] Discard info: 1 - Source Signal was discarded, 0 - Source Signal was kept
# Returns nothing
####################################################################################################
sub BCAddSrcSignal
{
  my  ($self, $sigSrc, $sigDest, $discard)  = @_;
  $self->{MCSPSIGNALS}{SOURCES}{$sigSrc->GetName()} =
  {
    source      =>  $sigSrc->GetName(),
    sourcedesc  =>  $sigSrc->GetDesc(),
    filerefmess =>  $sigSrc->GetFileMess(),   #Store the filereferences for reporting
    filerefimpl =>  $sigSrc->GetFileImpl(),   #Store the filereferences for reporting
    destination =>  $sigDest->GetName(),
    discard     =>  $discard,
  };

}
####################################################################################################
# GetSrcSignals
# Returns the list of all source Signals for reporting
# $_[0] Pointer to CTRL object
# Returns the list of all source Signals for reporting
####################################################################################################
sub GetSrcSignals
{
  my  ($self) = @_;
  return $self->{MCSPSIGNALS}{SOURCES};
}

####################################################################################################
# GetBCSigNamesBySigNumInt
#   Returns a list of all signal names sorted by signal numbers
#   That list is sorted by internal signal number
# $_[0] CTRL object
#   Returns a list of all signal names sorted by signal numbers (or an empty array if not available)
####################################################################################################
sub GetBCSigNamesBySigNumInt
{
  my  ($self) = @_;
  return $self->CS_GetListSigNumIntByClassType(signals_constants->SIGNALS_TYPE_MCSP);
}

####################################################################################################
# AddBCSigNumInt
#   Adds an internal signal number to the list
# $_[0] CTRL object
# $_[1] Signal number
# $_[2] Signal name
#   Returns 1 if evrything was fine, else 0
####################################################################################################
sub AddBCSigNumInt
{
  my  ($self, $sigNum, $sigName)  = @_;
  return $self->CS_AddSigNumInt($sigNum, $sigName, signals_constants->SIGNALS_TYPE_MCSP);
}

####################################################################################################
# GetBCSigNumInt
#   Returns information for a signal number
# $_[0] CTRL object
# $_[1] signal number
#   Returns information for a signal number (or an empty hash if not available)
####################################################################################################
sub GetBCSigNumInt
{
  my  ($self, $sigNum)  = @_;
  return $self->CS_GetSigNameBySigNumInt($sigNum);
}


####################################################################################################
# GetBCSignal
#   Returns a signal that is stored in the SIGNALS section, refered by name
# $_[0] CTRL object
# $_[1] Signal name
# Returns the signal by it's name.  (or an empty hash if not available)
####################################################################################################
sub GetBCSignal
{
  my  ($self, $name)  = @_;
  return $self->CS_GetSignalBySigName($name);
}

####################################################################################################
# AddBCSignal
#   Adds a correct configured signal to the SIGNALS list
# $_[0] CTRL object
# $_[1] Signal object
# Returns 1 if everything went fine, else 0
####################################################################################################
sub AddBCSignal
{
  my  ($self, $signal)  = @_;
  return $self->CS_AddSignal($signal);
}
####################################################################################################
# GetNumBCSignals
# Returns the number of configured BC Signals
# $_[0] CTRL object
# Returns the number of configured BC Signals
####################################################################################################
sub GetNumBCSignals
{
  my  ($self) = @_;
  return $self->CS_GetNumSignalsByClassType(signals_constants->SIGNALS_TYPE_MCSP);
}

####################################################################################################
# GetListBCSignals
#   Returns the complete Hash with all signals that were configured properly
# $_[0] CTRL object
# Returns all used Signals.  (or an empty hash if not available)
####################################################################################################
sub GetListBCSignals
{
  my  ($self) = @_;
  return $self->CS_GetListSignamesByClassType(signals_constants->SIGNALS_TYPE_MCSP);
}


####################################################################################################
# ExistsBCSignal
#   Checks whether a signal with given name exists
# $_[0] CTRL object
# $_[1] Signal name
#   Returns 1 if the signal exists, else 0
####################################################################################################
sub ExistsBCSignal
{
  my  ($self, $sigName) = @_;
  return $self->CS_ExistsSignalName($sigName);
}

####################################################################################################
# DelBCSignal
#   Deletes a signal from the list of used signals
# $_[0] CTRL object
# $_[1] Name of signal that shall be deleted
#   Returns 1 if the signal was deleted, else 0
####################################################################################################
sub DelBCSignal
{
  my  ($self, $sigName) = @_;
  return $self->CS_DelSignal($sigName);
}

####################################################################################################
# AddBCSignalUnused
#   Adds an incorrect configured signal to the SIGNALS UNUSED list
# $_[0] CTRL object
# $_[1] Name of signal
# $_[2] File reference
# $_[3] Reason for not using this signal
# Returns nothing
####################################################################################################
sub AddBCSignalUnused
{
  my  ($self, $sigName,$module, $fileRef, $reason)  = @_;
  $self->CS_AddSignalUnused($sigName,
                            signals_constants->SIGNALS_TYPE_MCSP,
                            "",
							$module,
                            $fileRef,
                            $reason,
                           );
}

####################################################################################################
# GetBCSignalsUnused
#   Returns the complete Hash with all signals that were not configured properly
# $_[0] CTRL object
#  Returns the complete Hash with all signals that were not configured properly
#  (or an empty hash if not available)
####################################################################################################
sub GetBCSignalsUnused
{
  my  ($self) = @_;
  return $self->CS_GetSignalsUnusedByClassType(signals_constants->SIGNALS_TYPE_MCSP);
}

####################################################################################################
# SetMaxSigNumIntBitCombine
# Sets the maximum used Signal number for Bit Combiner Signals
#
# Returns nothing
####################################################################################################
sub SetMaxSigNumIntBitCombine
{
  my  ($self, $sigNum)  = @_;
  $self->CS_SetSigNumIntMaxByClassType($sigNum, signals_constants->SIGNALS_TYPE_MCSP);

}

####################################################################################################
# GetMaxSigNumIntBitCombine
# Sets the maximum used Signal number for Bit Combiner Signals
#
# Returns nothing
####################################################################################################
sub GetMaxSigNumIntBitCombine
{
  my  ($self)  = @_;
  return $self->CS_GetSigNumIntMaxByClassType(signals_constants->SIGNALS_TYPE_MCSP);

}





{1;}
