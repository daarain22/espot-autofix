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

package signals_virtelement;

use strict;

####################################################################################################
# Initialization of "signals_element".
#
####################################################################################################
sub New
{
    my $invocant = shift;
    my $class    = ref($invocant) || $invocant;
    my $self =
               {
                  TYPE              =>  signals_constants->SIGNALS_TYPE_VIRTUAL,
                  SIGNAME           =>  undef,
                  SIGNUM            =>  undef,
                  FUNCTIONNAME      =>  undef,
                  LENGTH            =>  undef,
                  DESC              =>  undef,
                  FILEREF           =>  undef,
                  PARAM             =>  undef,
                  FCT_ADVANCED      =>  undef,
                  WARNINGS          =>  [],
                  HINTS             =>  [],
                  NUMBERS           =>  {
                                          SIGNUM_EXT        =>  undef,
                                          PID               =>  undef,
                                          PID_IDX           =>  undef,
                                          PID_HEX           =>  undef,
                                        },
                  VERBAL            =>  {
                                          C     =>  {
                                                      INT   =>  undef,
                                                      EXT   =>  undef,
                                                      PID   =>  undef,
                                                    },
                                          INCA  =>  {
                                                      INT   =>  undef,
                                                      EXT   =>  undef,
                                                      PID   =>  undef,
                                                    },
                                        },
                  @_,
               };
    return bless $self, $class;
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
# AddWarning
# Add a warning
# $_[0] Signal object
# $_[1] Warning text
# Returns nothing
####################################################################################################
sub AddWarning
{
  my  ($self, $warning) = @_;
  if(defined($warning))
  {
    push @{$self->{WARNINGS}}, $warning;
  }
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
# AddHint
#   Adds a hint message to a signal
# $_[0] Signal object
# $_[1] Message
#
####################################################################################################
sub AddHint
{
  my  ($self, $message) = @_;
  push @{$self->{HINTS}}, "- " . $message . "\n";
}

####################################################################################################
# GetHints
#   Returns an array with all hints that were assigned to this signal
# $_[0] Signal object
#   Returns an array with all hints that were assigned to this signal
####################################################################################################
sub GetHints
{
  my  ($self) = @_;
  if(defined($self->{HINTS}))
  {
    return $self->{HINTS};
  }
  else
  {
    return [];
  }
}

####################################################################################################
# SetParam
# Sets the parameter value for this virtual Signal
# $_[0] Signal object
# $_[1] Parameter value
# Returns nothing
####################################################################################################
sub SetParam
{
  my  ($self, $param) = @_;
  if(defined($param))
  {
    #Check whether the value respects the limits of the C- datatype
    if($param > signals_constants->SIGNALS_DATATYPELIMITS->{sint32}->{MAX} or
       $param < signals_constants->SIGNALS_DATATYPELIMITS->{sint32}->{MIN}
      )
    {
        $self->{PARAM}  = signals_constants->SIGNALS_VIRTUAL_PARAM_DEFAULT;
        $self->AddWarning("The parameter given for this virtual Signal does not respect the " .
                          "limits of the used datatype sint32!\n" .
                          "Therefore the parameter was set to: " .
                          signals_constants->SIGNALS_VIRTUAL_PARAM_DEFAULT .
                          " Please check your configuration file.");
    }
    else
    {
      #Check whether the parameter is really a number...
      if($param =~ /^[+-]?\d+$/)
      {
        $self->{PARAM} =  $param;
      }
      else
      {
        $self->{PARAM}  = signals_constants->SIGNALS_VIRTUAL_PARAM_DEFAULT;
        $self->AddWarning("The parameter given for this virtual Signal was not a number!\n" .
                          "The parameter was set to: " .
                          signals_constants->SIGNALS_VIRTUAL_PARAM_DEFAULT .
                          " Please check your configuration.");
      }
    }
  }
  else
  {
    $self->{PARAM}  = signals_constants->SIGNALS_VIRTUAL_PARAM_DEFAULT;
  }
}

####################################################################################################
# GetParam
# Returns the parameter value
# $_[0] Signal object
# Returns the parameter value or it's default value
####################################################################################################
sub GetParam
{
  my  ($self) = @_;
  if(defined($self->{PARAM}))
  {
    return $self->{PARAM};
  }
  else
  {
    return signals_constants->SIGNALS_VIRTUAL_PARAM_DEFAULT;
  }
}

####################################################################################################
# SetFctAdvanced
# Sets the function advanced value for this virtual Signal
# $_[0] Signal object
# $_[1] Function advanced value
# Returns nothing
####################################################################################################
sub SetFctAdvanced
{
  my  ($self, $advanced) = @_;
  if(defined($advanced))
  {
    #Check whether the value is set correctly
    if($advanced eq "FALSE" or $advanced eq "TRUE")
    {
        $self->{FCT_ADVANCED} =  $advanced;
        if($advanced eq "TRUE" and $self->GetParam != signals_constants->SIGNALS_VIRTUAL_PARAM_DEFAULT)
        {
            $self->AddWarning("You are trying to use an advanced virtual signal. No Parameters " .
                                "can be used will therefore be ignored.");  
        }

    }
    else
    {
        $self->{FCT_ADVANCED}  = signals_constants->SIGNALS_VIRTUAL_FCT_ADVANCED_DEFAULT;
        $self->AddWarning("The value for advanced function was not set to either 'TRUE' or 'FALSE'. " .
                          " It is now set to '" .
                          signals_constants->SIGNALS_VIRTUAL_FCT_ADVANCED_DEFAULT .
                          "'. Please check your configuration file.");
    }
  }
  else
  {
    $self->{FCT_ADVANCED}  = signals_constants->SIGNALS_VIRTUAL_FCT_ADVANCED_DEFAULT;
  }
}

####################################################################################################
# GetFctAdvanced
# Returns the function advanced value
# $_[0] Signal object
# Returns the functiona advanced value or it's default value
####################################################################################################
sub GetFctAdvanced
{
  my  ($self) = @_;
  if(defined($self->{FCT_ADVANCED}))
  {
    return $self->{FCT_ADVANCED};
  }
  else
  {
    return signals_constants->SIGNALS_VIRTUAL_FCT_ADVANCED_DEFAULT;
  }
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
# SetFunc
#   Assigns the function name to given signal
# $_[0] Signal object
# $_[1] function name
####################################################################################################
sub SetFunc
{
  my  ($self, $name) = @_;
  #In case, the user did configure the function name together with brackets and parameter...
  # -> remove them
  if($name =~ s/\(.*\)//)
  {
    $self->AddWarning("You don't need to configure the complete function interface like this: " .
                      "<functionname>(parameter) ".
                      "Please do only configure the name of the function. That's enough. ".
                      "Signals has removed the unnecessary bits for you."
                      );
  }
  $self->{FUNCTIONNAME} = signals_common::Clean($name);
}

####################################################################################################
# GetFunc
# Returns the function name of a signal
# $_[0] Signal object
# Returns the name
####################################################################################################
sub GetFunc
{
  my  ($self) = @_;
  if(defined($self->{FUNCTIONNAME}))
  {
    return $self->{FUNCTIONNAME};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# SetLength
#   Assigns a bit length to given signal
# $_[0] Signal object
# $_[1] length in bits
####################################################################################################
sub SetLength
{
  my  ($self, $length) = @_;
  $self->{LENGTH} = signals_common::Clean($length);
  
  if(($self->GetFctAdvanced() eq "FALSE") && $length > 32)
  {
    $self->AddWarning( "The length of this Virtual signal exceeds 32 bits.".    
                      " This configuration does not represent any valid Virtual signals usecase".       
                      " and is not guaranteed to work correctly with Signals' interfaces.".
                      " Please contact the signal configuration responsible to ensure that the ".             
                      " functionality using this signal actually works correctly! " 
                     );
  }
}

####################################################################################################
# GetLength
# Returns the bit length of a signal
# $_[0] Signal object
# Returns the name
####################################################################################################
sub GetLength
{
  my  ($self) = @_;
  if(defined($self->{LENGTH}))
  {
    return $self->{LENGTH};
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
# GetDesc
# Returns the description of a signal
# $_[0] Signal object
# Returns the description
####################################################################################################
sub GetDesc
{
  my  ($self) = @_;
  if(defined($self->{DESC}))
  {
    return $self->{DESC};
  }
  else
  {
    return "";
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
  my  $verbalPID_C        = "";
  my  $verbalInt2Ext_C    = "";
  my  $verbalInt_INCA     = "";
  my  $verbalExt_INCA     = "";
  my  $verbalPID_INCA     = "";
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
  #Create verbal conversions for PID number
  if($self->GetPID != -1)
  {
    if($self->GetPIDIdx != -1)
    {
      #Index is given, too - add this also
      $verbalPID_C    = {
                          NAME    =>  "SIGNALS_PID_" . $self->GetPID . "_" . $self->GetPIDIdx,
                          CONTENT =>  $verbalInt_C
                        };
      $verbalPID_INCA = "SIGNALS_PID_" . $self->GetPIDHex . "_" . $self->GetPIDIdx;
    }
    else
    {
      #No index given, only assign the PID number
      $verbalPID_C    = {
                          NAME    =>  "SIGNALS_PID_" . $self->GetPID,
                          CONTENT =>  $verbalInt_C
                        };
      $verbalPID_INCA = "SIGNALS_PID_" . $self->GetPIDHex;
    }
  }
  else
  {
    $verbalPID_C    = {
                        NAME    =>  "",
                        CONTENT =>  "",
                      };
    $verbalPID_INCA = "";
  }
  #Complete the internal verbal conversion for C
  $verbalInt_C =  {
                    NAME    =>  $verbalInt_C,
                    CONTENT =>  $self->GetSigNum,
                  };

  $self->SetVerbal($verbalInt_C, "C");
  $self->SetVerbalExt($verbalExt_C, "C");
  $self->SetVerbalPID($verbalPID_C, "C");
  $self->SetVerbalInt2Ext($verbalInt2Ext_C, "C");

  $self->SetVerbal($verbalInt_INCA, "INCA");
  $self->SetVerbalExt($verbalExt_INCA, "INCA");
  $self->SetVerbalPID($verbalPID_INCA, "INCA");
  $self->SetVerbalInt2Ext($verbalInt2Ext_INCA, "INCA");
}
####################################################################################################
# SetVerbalPID
#   Assigns the conversion for C or INCA for the PIDernal signal number
# $_[0] Signal object
# $_[1] Verbal conversion
# $_[2] Usage of verbal conversion:
#       - C (= usage in C-Code)
#       - INCA (= usage in INCA)
####################################################################################################
sub SetVerbalPID
{
  my  ($self, $verbConv, $class) = @_;

  $self->{VERBAL}->{$class}->{PID} = $verbConv;
}

####################################################################################################
# GetVerbalPID
# Returns the verbal number conversion of a signal
# $_[0] Signal object
# $_[2] Usage of verbal conversion:
#       - C (= usage in C-Code)
#       - INCA (= usage in INCA)
# Returns the verbal PID number conversion
####################################################################################################
sub GetVerbalPID
{
  my  ($self, $class) = @_;
  if(defined($self->{VERBAL}->{$class}->{PID}))
  {
    return $self->{VERBAL}->{$class}->{PID};
  }
  else
  {
    return "";
  }
}


####################################################################################################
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


####################################################################################################
# SetPID
#   Assigns a PID number to  given signal
# $_[0] Signal object
# $_[1] PID number
####################################################################################################
sub SetPID
{
  my  ($self, $pid) = @_;
  my  $temp;                      #Temporary storage of the PID

  #Remove leading and trailing spaces, new lines and convert the PID number to decimal.
  $temp = signals_common::Hex2Dez(signals_common::Clean($pid));

  $self->{NUMBERS}->{PID}     = $temp;            #Store the decimal value
  $self->{NUMBERS}->{PID_HEX} = signals_common::Dez2Hex($temp);   #Store the hexadecimal value
}

####################################################################################################
# GetPID
# Returns the assigned PID
# $_[0] Signal object
# Returns the assigned PID or - in error case: -1
####################################################################################################
sub GetPID
{
  my  ($self) = @_;
  if(defined($self->{NUMBERS}->{PID}))
  {
    return $self->{NUMBERS}->{PID};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# GetPIDHex
# Returns the assigned PID
# $_[0] Signal object
# Returns the assigned PID or - in error case: -1
####################################################################################################
sub GetPIDHex
{
  my  ($self) = @_;
  if(defined($self->{NUMBERS}->{PID_HEX}))
  {
    return $self->{NUMBERS}->{PID_HEX};
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# SetPIDIdx
#   Assigns a PID index number to  given signal
# $_[0] Signal object
# $_[1] PID number
####################################################################################################
sub SetPIDIdx
{
  my  ($self, $pididx) = @_;
  $self->{NUMBERS}->{PID_IDX} = signals_common::Hex2Dez(signals_common::Clean($pididx));
}

####################################################################################################
# GetPIDIdx
# Returns the assigned PID index
# $_[0] Signal object
# Returns the assigned PID or - in error case: -1
####################################################################################################
sub GetPIDIdx
{
  my  ($self) = @_;
  if(defined($self->{NUMBERS}->{PID_IDX}))
  {
    return $self->{NUMBERS}->{PID_IDX};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# GetExport
# Returns the export of a Signal as a string
# $_[0] Signal object
# $_[1] Pointer to CTRL object
# Returns the export of a Signal as a string
####################################################################################################
sub GetExport
{
  my  ($self, $PtCtrl)  = @_;
  my  $sigExp           = "";   #Return string with all export information
  my  $description      = $self->GetDesc();

  #Convert XML entities
  signals_common::ReconvertPredefinedEntities(\$description);

  #Build export string
  $sigExp = "      <CFGEXP_SIGNALS_VIRTUALSIGNAL>\n" .
            "        <CFGEXP_SIGNALS_VIRTUALSIGNAL_NAME>" . $self->GetName() . "</CFGEXP_SIGNALS_VIRTUALSIGNAL_NAME>\n" .
            "        <CFGEXP_SIGNALS_VIRTUALSIGNAL_DESC>" . $description . "</CFGEXP_SIGNALS_VIRTUALSIGNAL_DESC>\n" .
            "        <CFGEXP_SIGNALS_VIRTUALSIGNAL_LENGTH>" . $self->GetLength() . "</CFGEXP_SIGNALS_VIRTUALSIGNAL_LENGTH>\n" .
            "        <CFGEXP_SIGNALS_VIRTUALSIGNAL_PARAMOPT>" . $self->GetParam() . "</CFGEXP_SIGNALS_VIRTUALSIGNAL_PARAMOPT>\n".
            "        <CFGEXP_SIGNALS_VIRTUALSIGNAL_NUMBERS>\n".
            "          <CFGEXP_SIGNALS_VIRTUALSIGNAL_NUMBER_INTERNAL>" . $self->GetSigNum() .
            "</CFGEXP_SIGNALS_VIRTUALSIGNAL_NUMBER_INTERNAL>\n".
            "          <CFGEXP_SIGNALS_VIRTUALSIGNAL_NUMBER_EXTERNAL>" . $self->GetSigNumExt() .
            "</CFGEXP_SIGNALS_VIRTUALSIGNAL_NUMBER_EXTERNAL>\n".
            "        </CFGEXP_SIGNALS_VIRTUALSIGNAL_NUMBERS>\n" .
            "        <CFGEXP_SIGNALS_VIRTUALSIGNAL_FILEREF>" . $self->GetFile() .
            "</CFGEXP_SIGNALS_VIRTUALSIGNAL_FILEREF>\n".
            "      </CFGEXP_SIGNALS_VIRTUALSIGNAL>\n";
  return $sigExp;
}

####################################################################################################
# anonymous function
####################################################################################################
{
    1;
}
