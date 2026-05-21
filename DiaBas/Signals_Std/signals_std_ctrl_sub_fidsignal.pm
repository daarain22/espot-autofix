package signals_std_ctrl_sub_fidsignal;
use strict;
use warnings;
use Data::Dumper;
use Getopt::Long;
use File::Basename;
use File::Spec::Functions;

####################################################################################################
# Handling of Fid signals that were created
####################################################################################################
sub New
{
    my $invocant = shift;
    my $class    = ref($invocant) || $invocant;
    my $self =
               {
                  TYPE              =>  signals_constants->SIGNALS_TYPE_FID,
                  SIGNAME           =>  undef,
                  SIGNUM            =>  undef,
                  FIDNAME           =>  undef,
                  DESC              =>  undef,
                  FILEREF           =>  undef,
                  COMPNAME          =>  undef,
                  WARNINGS          =>  [],
                  NUMBERS           =>  {
                                          SIGNUM_EXT        =>  undef,                           
                                        },
                  VERBAL            =>  {
                                          C     =>  {
                                                      INT   =>  undef,
                                                      EXT   =>  undef,                                                    
                                                    },
                                          INCA  =>  {
                                                      INT   =>  undef,
                                                      EXT   =>  undef,                                                      
                                                    },
                                        },
                  @_,
               };
    return bless $self, $class;
}
####################################################################################################
# GetFidSignal
#   Returns a Fid signal that is stored in the Fid_SIGNALS section, refered by name
# $_[0] CTRL object
# $_[1] Signal name
####################################################################################################
sub GetFidSignal
{
  my  ($self, $name)  = @_;
  return $self->CS_GetSignalBySigName($name);
}
####################################################################################################
# DelFidSignal
#   Deletes a Fid signal that is stored in the Fid_SIGNALS section, refered by name
# $_[0] CTRL object
# $_[1] Signal name
####################################################################################################
sub DelFidSignal
{
  my  ($self, $name)  = @_;
  return $self->CS_DelSignal($name);
}

####################################################################################################
# AddFidSignal
#   Adds a correct configured signal to the SIGNALS list
# $_[0] CTRL object
# $_[1] Signal object
####################################################################################################
sub AddFidSignal
{
  my  ($self, $signal)  = @_;
  return $self->CS_AddSignal($signal);
}

####################################################################################################
# GetFidSignals
#   Returns the complete Hash with all signals that were configured properly
# $_[0] CTRL object
####################################################################################################
sub GetFIDSignals
{
  my  ($self) = @_;
  return $self->CS_GetListSignamesByClassType(signals_constants->SIGNALS_TYPE_FID);
}


####################################################################################################
# ExistsFidSignal
#   Checks whether a signal with given name exists
# $_[0] CTRL object
# $_[1] Signal name
#   Returns 1 if the signal exists, else 0
####################################################################################################
sub ExistsFidSignal
{
  my  ($self, $sigName) = @_;
  return $self->CS_ExistsSignalName($sigName);
}

####################################################################################################
# AddFidSignalUnused
#   Adds an unused Fid signal to the SIGNALS list
# $_[0] CTRL object
# $_[1] Signal object
####################################################################################################
sub AddFidSignalUnused
{
  my  ($self, $signal)  = @_;
  $self->CS_AddSignalUnused(  $signal->{SIGNAME},
                              signals_constants->SIGNALS_TYPE_FID,
                              "",
                              $signal->{COMPNAME},
                              $signal->{FILEREF},
                              $signal->{REASON}
                            );
}
####################################################################################################
# GetFidSignalsUnused
#   Returns an array containing all unused Fid Signals
# $_[0] CTRL object
####################################################################################################
sub GetFidSignalsUnused
{
  my  ($self)  = @_;
  return $self->CS_GetSignalsUnusedByClassType(signals_constants->SIGNALS_TYPE_FID);
}

####################################################################################################
# GetNameBySigNum_Fid
# Returns the name of a Fid signal by it's signal number
# $_[0] CTRL object
# $_[1] Signal number
# Returns the name of a Fid signal by it's signal number
####################################################################################################
sub GetNameBySigNum_Fid
{
  my  ($self, $sigNum)  = @_;
  return $self->CS_GetSigNameBySigNumInt($sigNum);
}

####################################################################################################
# GetAllSigNums_Fid
# Returns an array containing all Fid signal numbers
# $_[0] CTRL object
# Returns an array containing all Fid signal numbers
####################################################################################################
sub GetAllSigNums_Fid
{
  my  ($self) = @_;
  return $self->CS_GetListSigNumIntByClassType(signals_constants->SIGNALS_TYPE_FID);
}

####################################################################################################
# SetSigNumMax_Fid
# Sets the maximum signal number for Fid signals
# $_[0] CTRL object
# $_[1] Offset value
# Returns nothing
####################################################################################################
sub SetSigNumMax_Fid
{
  my  ($self, $max) = @_;
  $self->CS_SetSigNumIntMaxByClassType($max, signals_constants->SIGNALS_TYPE_FID);
}

####################################################################################################
# GetSigNumMax_Fid
# Returns the maximum signal number for Fid signals
# $_[0] CTRL object
# Returns the maximum signal number for Fid signals
####################################################################################################
sub GetSigNumMax_Fid
{
  my  ($self) = @_;
  return $self->CS_GetSigNumIntMaxByClassType(signals_constants->SIGNALS_TYPE_FID);
}



####################################################################################################
# GetFidSigNamesBySigNumInt
#   Returns a list of all signal names sorted by signal numbers
#   That list is sorted by internal signal number
# $_[0] CTRL object
#   Returns a list of all signal names sorted by signal numbers
####################################################################################################
sub GetFidSigNamesBySigNumInt
{
  my  ($self) = @_;
  return $self->CS_GetListSigNamesBySigNumIntByClassType(signals_constants->SIGNALS_TYPE_FID);
}

####################################################################################################
# AddFidSigNumInt
#   Adds an internal signal number to the list
# $_[0] CTRL object
# $_[1] Signal number
# $_[2] Signal name
#   Returns 0 if evrything was fine, else -1
####################################################################################################
sub AddFidSigNumInt
{
  my  ($self, $sigNum, $sigName)  = @_;
  return $self->CS_AddSigNumInt($sigNum, $sigName, signals_constants->SIGNALS_TYPE_FID);
}



####################################################################################################
# SetVerbal
#   Assigns the conversion for C or INCA for the internal signal number
# $_[0] Signal object
# $_[1] Verbal conversion
# $_[2] Usage of verbal conversion:
#       - C (= usage in C-Code)
#       - INCA (= usage in INCA)
####################################################################################################
sub SetVerbal
{
  my  ($self, $verbConv, $class) = @_;

  $self->{VERBAL}->{$class}->{INT} = $verbConv;
}


####################################################################################################
# GetVerbal
# Returns the verbal number conversion of a signal
# $_[0] Signal object
# $_[2] Usage of verbal conversion:
#       - C (= usage in C-Code)
#       - INCA (= usage in INCA)
# Returns the verbal PID number conversion
####################################################################################################
sub GetVerbal
{
  my  ($self, $class) = @_;
  if(defined($self->{VERBAL}->{$class}->{INT}))
  {
    return $self->{VERBAL}->{$class}->{INT};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# SetDesc
#   Assigns a description to given signal
# $_[0] Signal object
# $_[1] Description text
####################################################################################################
sub SetDesc
{
  my  ($self, $desc) = @_;
  $self->{DESC} = signals_common::Clean($desc);
}

####################################################################################################
# GetClassType
# Returns the class type of the Signal
# $_[0] Signal object
# Returns the class type of the Signal
####################################################################################################
sub GetClassType
{
  my  ($self) = @_;
  return $self->{TYPE};
}


####################################################################################################
# SetFile
#   Sets the filerefs for the signal
# $_[0] Signal object
# $_[1] Name of file where the implementation was configured in
####################################################################################################
sub SetFile
{
  my  ($self, $file) = @_;
  $self->{FILEREF} = signals_common::Clean($file);
}
####################################################################################################
# SetModuleRef
#   Sets the modulerefs for the signal
# $_[0] Signal object
# $_[1] Name of module where the implementation was configured in
####################################################################################################
sub SetModuleRef
{
  my  ($self, $module) = @_;
  $self->{COMPNAME} = signals_common::Clean($module);
}

####################################################################################################
# GetFileMess
#   Returns the fileref of the message configuration file
# $_[0] Signal object
#   Returns the fileref of the message configuration file
####################################################################################################
sub GetFile
{
  my  ($self) = @_;
  if(defined($self->{FILEREF}))
  {
    return $self->{FILEREF};
  }
  else
  {
    return "";
  }
}

####################################################################################################
#   Assigns the signal number to given signal
# $_[0] Signal object
# $_[1] number
####################################################################################################
sub SetSigNum
{
  my  ($self, $num) = @_;
  $self->{SIGNUM} = $num;
}

####################################################################################################
# GetSigNum
# Returns the signal number of a signal
# $_[0] Signal object
# Returns the number
####################################################################################################
sub GetSigNum
{
  my  ($self) = @_;
  if(defined($self->{SIGNUM}))
  {
    return $self->{SIGNUM};
  }
  else
  {
    return -1;
  }
}



####################################################################################################
# SetName
#   Assigns the name to given signal
# $_[0] Signal object
# $_[1] name
####################################################################################################
sub SetName
{
  my  ($self, $name) = @_;
  $self->{SIGNAME} = signals_common::Clean($name);
}

####################################################################################################
# SetFidName
#   Assigns the associated  Fidname to the signal
# $_[0] Signal object
# $_[1] name
####################################################################################################
sub SetFidName
{
  my  ($self, $name) = @_;
  $self->{FIDNAME} = signals_common::Clean($name);
}

####################################################################################################
# GetFidName
#   Returns the associated  Fidname to the signal
# $_[0] Signal object
# $_[1] name
####################################################################################################
sub GetFidName
{
  my  ($self) = @_;
  if(defined($self->{FIDNAME}))
  {
    return $self->{FIDNAME};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# GetName
# Returns the name of a signal
# $_[0] Signal object
# Returns the name
####################################################################################################
sub GetName
{
  my  ($self) = @_;
  if(defined($self->{SIGNAME}))
  {
    return $self->{SIGNAME};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# Warning
#   Adds a warning message to a signal
# $_[0] Signal object
# $_[1] Message
#
####################################################################################################
sub Warning
{
  my  ($self, $message) = @_;
  push @{$self->{WARNINGS}}, "- " . $message . "\n";
  #Also display the warning in the conf_process log file
  signals_common::Warn("Signal " . $self->GetName() . ": " . $message);
}
####################################################################################################
# GetWarnings
# Returns all warnings as a string
# $_[0] Signal object
# Returns all warnings as a string
####################################################################################################
sub GetWarnings
{
  my  ($self) = @_;
  my  @retAr  = @{$self->{WARNINGS}};
  if(scalar @retAr == 0)
  {
    return "No warnings";
  }
  else
  {
    return "@retAr";
  }
}
####################################################################################################
# SetSigNumExt
#   Assigns the external signal number to given signal
# $_[0] Signal object
# $_[1] external signal number
####################################################################################################
sub SetSigNumExt
{
  my  ($self, $sigNum) = @_;
  #Store the given external signal number in the signal hash. As a precaution, make sure it gets
  #converted to decimal in case it was given in hexadecimal
  $self->{NUMBERS}->{SIGNUM_EXT} = signals_common::Hex2Dez(signals_common::Clean($sigNum));
}

####################################################################################################
# GetSigNumExt
# Returns the external signal number of a signal
# $_[0] Signal object
# Returns the external signal number
####################################################################################################
sub GetSigNumExt
{
  my  ($self) = @_;
  if(defined($self->{NUMBERS}->{SIGNUM_EXT}))
  {
    return $self->{NUMBERS}->{SIGNUM_EXT};
  }
  else
  {
    return -1;
  }
}
####################################################################################################
# GetVerbalInt2Ext
# Returns the verbal conversion from Int2Ext
# $_[0] Signal object
# $_[2] Usage of verbal conversion:
#       - C (= usage in C-Code)
#       - INCA (= usage in INCA)
# Returns the verbal conversion from Int2Ext
####################################################################################################
sub GetVerbalInt2Ext
{
  my  ($self, $class) = @_;
  if(defined($self->{VERBAL}->{$class}->{INT2EXT}))
  {
    return $self->{VERBAL}->{$class}->{INT2EXT};
  }
  else
  {
    return "";
  }
}
####################################################################################################
# SetVerbalInt2Ext
# Sets the verbal conversion Int2Ext
# $_[0] Signal object
# $_[1] Verbal conversion
# $_[2] Usage of verbal conversion:
#       - C (= usage in C-Code)
#       - INCA (= usage in INCA)
# Returns nothing
####################################################################################################
sub SetVerbalInt2Ext
{
  my  ($self, $verbConv, $class) = @_;
  $self->{VERBAL}->{$class}->{INT2EXT} = $verbConv;
}

####################################################################################################
# CreateVerbalConversions
#   Creates all necessary verbal conversions for a signal.
# $_[0] Signal object
#   Returns nothing
####################################################################################################
sub CreateVerbalConversions
{
  my  ($self) = @_;
  my  $verbalInt_C        = "";
  my  $verbalExt_C        = "";
  my  $verbalInt2Ext_C    = "";
  my  $verbalInt_INCA     = "";
  my  $verbalExt_INCA     = "";
  my  $verbalInt2Ext_INCA = "";


  #Create verbal conversions for the internal signal number for C- code
  $verbalInt_C = "SIGNALS_" . $self->GetName;
  #Check for brackets that might derive from older message- based signal name
  $verbalInt_C =~ s/\[|\]/__/g;

  #Create verbal conversions for the internal signal number for INCA
  $verbalInt_INCA = "SIGNALS_" . $self->GetName;

  #Create verbal conversion for internal to external signal number for C- code
  if($self->GetSigNumExt != -1)
  {
    $verbalInt2Ext_C =  {
                          NAME    =>  "SIGNALS_INT2EXT_" . $self->GetSigNum(),
                          CONTENT =>  $self->GetSigNumExt(),
                        };
    $verbalInt2Ext_INCA = "SIGNALS_INT2EXT_" . $self->GetSigNum();
  }
  else
  {
    $verbalInt2Ext_C =  {
                          NAME    =>  "",
                          CONTENT =>  "",
                        };
    $verbalInt2Ext_INCA = "";
  }



  #Create verbal conversions for external signal number
  if($self->GetSigNumExt != -1)
  {
    $verbalExt_C    = {
                        NAME    =>  "SIGNALS_EXT_" . $self->GetSigNumExt,
                        CONTENT =>  $self->GetSigNum,
                      };
    $verbalExt_INCA = "SIGNALS_EXT_" . $self->GetSigNumExt;
  }
  else
  {
    $verbalExt_C    = {
                        NAME    =>  "",
                        CONTENT =>  "",
                      };
    $verbalExt_INCA = "";
  }

  $self->SetVerbal($verbalInt_C, "C");
  $self->SetVerbalExt($verbalExt_C, "C");
  $self->SetVerbalInt2Ext($verbalInt2Ext_C, "C");

  $self->SetVerbal($verbalInt_INCA, "INCA");
  $self->SetVerbalExt($verbalExt_INCA, "INCA");
  $self->SetVerbalInt2Ext($verbalInt2Ext_INCA, "INCA");
                  
  
  $self->SetVerbal($verbalInt_C, "C");
  $self->SetVerbal($verbalInt_INCA, "INCA");

}####################################################################################################
# SetVerbalExt
#   Assigns the conversion for C or INCA for the internal signal number
# $_[0] Signal object
# $_[1] Verbal conversion
# $_[2] Usage of verbal conversion:
#       - C (= usage in C-Code)
#       - INCA (= usage in INCA)
####################################################################################################
sub SetVerbalExt
{
  my  ($self, $verbConv, $class) = @_;
  $self->{VERBAL}->{$class}->{EXT} = $verbConv;
}

####################################################################################################
# GetVerbalExt
# Returns the verbal number conversion of a signal
# $_[0] Signal object
# $_[2] Usage of verbal conversion:
#       - C (= usage in C-Code)
#       - INCA (= usage in INCA)
# Returns the verbal PID number conversion
####################################################################################################
sub GetVerbalExt
{
  my  ($self, $class) = @_;
  if(defined($self->{VERBAL}->{$class}->{EXT}))
  {
    return $self->{VERBAL}->{$class}->{EXT};
  }
  else
  {
    return "";
  }
}

{1;}
