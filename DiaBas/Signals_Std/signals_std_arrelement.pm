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

package signals_arrelement;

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
                  TYPE              =>  signals_constants->SIGNALS_TYPE_ARRAY,
                  SIGNAME           =>  undef,
                  SIGNUM            =>  undef,
                  MESSAGENAME       =>  undef,
                  LENGTH            =>  undef,
                  DESC              =>  undef,
                  FILEREF           =>  undef,
				  ARRAYTYPE			=>	undef,
				  DATATYPE			=>	undef,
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
# SetArrayType
# sets the array type of the Signal [whether it is curve or map or array]
# $_[0] Signal object
# $_[1] type of the array
####################################################################################################
sub SetArrayType
{
  my  ($self,$type) = @_;
  $self->{ARRAYTYPE} = $type;
}

####################################################################################################
# GetArrayType
# Returns the array type of the Signal
# $_[0] Signal object
# Returns the array type of the Signal
####################################################################################################
sub GetArrayType
{
  my  ($self) = @_;
  return $self->{ARRAYTYPE};
}

####################################################################################################
# SetArrayDataType
# sets the data type of the 'array' Signal
# $_[0] Signal object
# $_[1] data type of the array
####################################################################################################
sub SetArrayDataType
{
  my  ($self,$type) = @_;
  $self->{DATATYPE} = $type;
}

####################################################################################################
# GetArrayDataType
# Returns the data type of the 'array' Signal
# $_[0] Signal object
# Returns the data type of the 'array' Signal
####################################################################################################
sub GetArrayDataType
{
  my  ($self) = @_;
  return $self->{DATATYPE};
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
# GetFile
#   Returns the fileref of the configuration file
# $_[0] Signal object
#   Returns the fileref of the configuration file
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
# SetMessName
#   Assigns the name of the message to given signal
# $_[0] Signal object
# $_[1] name
####################################################################################################
sub SetMessName
{
  my  ($self, $name) = @_;
  $self->{MESSAGENAME} = signals_common::Clean($name);
}

####################################################################################################
# GetMessName
# Returns the name of the message of a signal
# $_[0] Signal object
# Returns the name
####################################################################################################
sub GetMessName
{
  my  ($self) = @_;
  if(defined($self->{MESSAGENAME}))
  {
    return $self->{MESSAGENAME};
  }
  else
  {
    return "";
  }
}


####################################################################################################
# SetLength
#   Assigns the length of the array to be read to given signal
# $_[0] Signal object
# $_[1] length 
####################################################################################################
sub SetLength
{
  my  ($self, $length) = @_;
  $self->{LENGTH} = signals_common::Clean($length);
}

####################################################################################################
# GetLength
# Returns the length of a signal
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
                        CONTENT =>  $self->GetSigNumExt,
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
  
  #Complete the internal verbal conversion for C
  $verbalInt_C =  {
                    NAME    =>  $verbalInt_C,
                    CONTENT =>  $self->GetSigNum,
                  };

  $self->SetVerbal($verbalInt_C, "C");
  $self->SetVerbalExt($verbalExt_C, "C");
  $self->SetVerbalInt2Ext($verbalInt2Ext_C, "C");

  $self->SetVerbal($verbalInt_INCA, "INCA");
  $self->SetVerbalExt($verbalExt_INCA, "INCA");
  $self->SetVerbalInt2Ext($verbalInt2Ext_INCA, "INCA");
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
  $sigExp = "      <CFGEXP_SIGNALS_ARRAYSIGNAL>\n" .
            "        <CFGEXP_SIGNALS_ARRAYSIGNAL_NAME>" . $self->GetName() . 
            "</CFGEXP_SIGNALS_ARRAYSIGNAL_NAME>\n" .
            "        <CFGEXP_SIGNALS_ARRAYSIGNAL_DESC>" . $description . 
            "</CFGEXP_SIGNALS_ARRAYSIGNAL_DESC>\n" .
			"        <CFGEXP_SIGNALS_ARRAYSIGNAL_MESSAGE>" . $self->GetMessName() .
			"</CFGEXP_SIGNALS_ARRAYSIGNAL_MESSAGE>\n" .
            "        <CFGEXP_SIGNALS_ARRAYSIGNAL_LENGTH>" . $self->GetLength() . 
            "</CFGEXP_SIGNALS_ARRAYSIGNAL_LENGTH>\n" .
            "        <CFGEXP_SIGNALS_ARRAYSIGNAL_TYPE>" . $self->GetArrayType() . 
            "</CFGEXP_SIGNALS_ARRAYSIGNAL_TYPE>\n" .
			"        <CFGEXP_SIGNALS_ARRAYSIGNAL_MESSAGE_DATATYPE>" . $self->GetArrayDataType() .
			"</CFGEXP_SIGNALS_ARRAYSIGNAL_MESSAGE_DATATYPE>\n" .
            "        <CFGEXP_SIGNALS_ARRAYSIGNAL_NUMBERS>\n".
            "          <CFGEXP_SIGNALS_ARRAYSIGNAL_NUMBER_INTERNAL>" . $self->GetSigNum() .
            "</CFGEXP_SIGNALS_ARRAYSIGNAL_NUMBER_INTERNAL>\n".
			"          <CFGEXP_SIGNALS_ARRAYSIGNAL_NUMBER_EXTERNAL>" . $self->GetSigNumExt() .
            "</CFGEXP_SIGNALS_ARRAYSIGNAL_NUMBER_EXTERNAL>\n".
            "        </CFGEXP_SIGNALS_ARRAYSIGNAL_NUMBERS>\n" .
            "        <CFGEXP_SIGNALS_ARRAYSIGNAL_FILEREF>" . $self->GetFile() .
            "</CFGEXP_SIGNALS_ARRAYSIGNAL_FILEREF>\n".
            "      </CFGEXP_SIGNALS_ARRAYSIGNAL>\n";
  return $sigExp;
}

####################################################################################################
# anonymous function
####################################################################################################
{
    1;
}
