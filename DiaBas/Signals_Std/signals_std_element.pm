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

package signals_element;
use strict;
#use conf_process;
####################################################################################################
# Constants
####################################################################################################

####################################################################################################
# Initialization of "signals_element".
#
# $_[0] Name of signal
# $_[1] Description of signal
# $_[2] Messagelabel
# $_[3] External signal number
# $_[4] PID number
# $_[5] Index in merged PID
# $_[6] CAN content
# $_[7] DIA content
####################################################################################################
sub New
{
    my $invocant = shift;
    my $class    = ref($invocant) || $invocant;
    my $self =
               {
                  ISBCCANDIDATE   =>  0,
                  FREEZECONFIG    =>
                  {
                    ISFREEZECONFIG    =>  0,
                    PARAMS            =>  [],
                  },
                  TYPE              =>  signals_constants->SIGNALS_TYPE_NORMAL,
                  SIGNAME           =>  undef,
                  DESC              =>  undef,
                  LABEL             =>  undef,
                  DATATYPE          =>  undef,
                  DIAP              =>  undef,
                  IMPLEMENTATION    =>  undef,
                  SUPPORT_SIGNED    =>  undef,
                  PHYSICAL          =>  {
                                          MINVAL            =>  undef,
                                          MAXVAL            =>  undef,
                                        },
                  PIDIMPLEMENTATION =>  undef,
                  NUMBERS           =>  {
                                          SIGNUM_INT        =>  undef,
                                          SIGNUM_EXT        =>  undef,
                                          SIGNUM_PROTECTION =>  undef,
                                          PID               =>  undef,
                                          PID_IDX           =>  undef,
                                          PID_DATABYTE      =>  undef,
                                          PID_HEX           =>  undef,
                                          PID_BITPOS        =>  undef,
                                          SIGNUM_TEMP       =>  undef,
                                          SIGNUM_TEMP_DIAP  =>  undef,
                                          POSTFIX           =>  undef,
                                        },
                  CONVERSIONS       =>  {
                                          DIA     =>  {
                                                        CONVINDEX     =>  undef,
                                                        LENGTH        =>  undef,
                                                        EXTMIN        =>  undef,
                                                        EXTMAX        =>  undef,
                                                        CMREF         =>  undef,
                                                      },
                                          CAN     =>  {
                                                        CONVINDEX     =>  undef,
                                                        LENGTH        =>  undef,
                                                        EXTMIN        =>  undef,
                                                        EXTMAX        =>  undef,
                                                        CMREF         =>  undef,
                                                      },
                                        },
                  VERBAL            =>  {
                                          C     =>  {
                                                      INT     =>  undef,
                                                      EXT     =>  undef,
                                                      PID     =>  undef,
                                                      INT2EXT =>  undef,
                                                    },
                                          INCA  =>  {
                                                      INT     =>  undef,
                                                      EXT     =>  undef,
                                                      PID     =>  undef,
                                                      INT2EXT =>  undef,
                                                    },
                                        },
                  WARNINGS          =>  [],
                  HINTS             =>  [],
                  FILEREF           =>  {
                                          MESSAGE         =>  undef,
                                          IMPLEMENTATION  =>  undef,
                                          FREEZECONFIG    =>  undef,
                                        },
                  DIAPEXPORT        =>  {
                                          RATFUNC =>  {
                                                        COEFF1  =>  undef,
                                                        COEFF2  =>  undef,
                                                        COEFF3  =>  undef,
                                                        COEFF4  =>  undef,
                                                        COEFF5  =>  undef,
                                                        COEFF6  =>  undef,
                                                      },
                                          LABEL     =>  undef,
                                          NORATFUNC =>  undef,
                                        },
                  @_,
               };


    return bless $self, $class;
}

####################################################################################################
# Freeze configuration specials
####################################################################################################
  ##################################################################################################
  # GetFileFreezeConfig
  # Returns the file reference to the (possible) freeze configuration file
  # $_[0] Signal object
  # Returns the file reference to the (possible) freeze configuration file
  ##################################################################################################
  sub GetFileFreezeConfig
  {
    my  ($self) = @_;
    if($self->IsFreezeConfig() and defined($self->{FILEREF}{FREEZECONFIG}))
    {
      return $self->{FILEREF}{FREEZECONFIG};
    }
    else
    {
      return "";
    }
  }

  ##################################################################################################
  # SetFileFreezeConfig
  # Stores the file reference to the (possible) freeze configuration file
  # $_[0] Signal object
  # Returns nothing
  ##################################################################################################
  sub SetFileFreezeConfig
  {
    my  ($self, $fileRef) = @_;
    if(defined($fileRef))
    {
      $self->{FILEREF}{FREEZECONFIG} = $fileRef;
    }
  }
  ##################################################################################################
  # IsFreezeConfig
  # Returns whether the Signal was freeze configured
  # $_[0] Signal object
  # Returns whether the Signal was freeze configured
  #   0:  No freeze configuration was done on this Signal
  #   1:  Signal was changed by freeze configuration
  ##################################################################################################
  sub IsFreezeConfig
  {
    my  ($self) = @_;
    if(defined($self->{FREEZECONFIG}{ISFREEZECONFIG}))
    {
      return $self->{FREEZECONFIG}{ISFREEZECONFIG};
    }
    else
    {
      return 0;
    }
  }
  ##################################################################################################
  # SetFreezeConfig
  # Stores that the Signal was freeze configured
  # $_[0] Signal object
  # $_[1] Pointer to list of all parameters that were overwritten by freeze configuration
  # Returns nothing
  ##################################################################################################
  sub SetFreezeConfig
  {
    my  ($self, $ptParams, $fileRef) = @_;
    $self->{FREEZECONFIG}{ISFREEZECONFIG} = 1;
    foreach my $param (@{$ptParams})
    {
      push @{$self->{FREEZECONFIG}{PARAMS}}, $param;
    }
    $self->SetFileFreezeConfig($fileRef);
  }
  ####################################################################################################
  # GetFreezeConfigParams
  # Returns the list of parameter that were changed by freeze configuration
  # $_[0] Signal object
  # $_[1] Type of the list. Possible values:
  #       - REPORT: Returns the list as a string of longnames
  #       - CODE:   Returns an array of shortnames
  # Returns the list of parameter that were changed by freeze configuration as an array
  ####################################################################################################
  sub GetFreezeConfigParams
  {
    my  ($self, $type) = @_;
    $type = "CODE" if(!defined($type));
    if($type eq "REPORT")
    {
      my  $retStr = "";
      foreach my $param (@{$self->{FREEZECONFIG}{PARAMS}})
      {
        $retStr .= "- " . signals_std_conf_freezesignal->MapReportText2FreezeParam($param) . "\n";
      }
      return $retStr;
    }
    else
    {
      return @{$self->{FREEZECONFIG}{PARAMS}};
    }
  }

####################################################################################################
# Freeze configuration specials
####################################################################################################

####################################################################################################
# GetBCCandidate
# Returns whether this Signal is a BC Signal cancidate
#
# Returns:
#   0:  No BC candidate
#   1:  Is BC candidate
####################################################################################################
sub GetBCCandidate
{
  my  ($self) = @_;
  if(defined($self->{ISBCCANDIDATE}))
  {
    return $self->{ISBCCANDIDATE};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# SetBCCandidate
# Stores whether this Signal is a BC Signal cancidate
#
# Returns nothing
####################################################################################################
sub SetBCCandidate
{
  my  ($self, $val) = @_;
  $self->{ISBCCANDIDATE} = $val;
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
# SetPIDBitPos
# Sets the bit position within one PID databyte
# $_[0] Signal object
# $_[1] Bit position
# Returns nothing
####################################################################################################
sub SetPIDBitPos
{
  my  ($self, $bitPos)  = @_;
  $self->{NUMBERS}{PID_BITPOS} = $bitPos;
}
####################################################################################################
# GetPIDBitPos
# Returns the bit position within the PID databyte
# $_[0] Signal object
# Returns the bit position within the PID databyte
####################################################################################################
sub GetPIDBitPos
{
  my  ($self) = @_;
  if(defined($self->{NUMBERS}{PID_BITPOS}))
  {
    return $self->{NUMBERS}{PID_BITPOS};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# GetPIDEndBitAbsolute
# Returns the end bit of the Signal within the PID databyte
# $_[0] Signal object
# Returns the end bit of the Signal within the PID databyte
####################################################################################################
sub GetPIDEndBitAbsolute
{
  my  ($self) = @_;
  my  $retVal = -1;
  if($self->GetPIDImplementation() == signals_constants->PIDIMPLTYPE_ABS )
  {
    #Calculate the return value, first, get the bit position of the startbyte
    $retVal = signals_std_pidctrl_common::ConvertDataByte2Position($self->GetPIDDatabyte()) * 8;
    #Add the bitposition within the startbyte and the length
    $retVal +=  $self->GetPIDBitPos() + $self->GetLength("DIA") - 1;
  }
  return $retVal;
}

####################################################################################################
# GetPIDStartBitAbsolute
# Returns the start bit of the Signal within the PID databyte
# $_[0] Signal object
# Returns the end bit of the Signal within the PID databyte
####################################################################################################
sub GetPIDStartBitAbsolute
{
  my  ($self) = @_;
  my  $retVal = -1;
  if($self->GetPIDImplementation() == signals_constants->PIDIMPLTYPE_ABS )
  {
    #Calculate the return value, first, get the bit position of the startbyte
    $retVal = signals_std_pidctrl_common::ConvertDataByte2Position($self->GetPIDDatabyte()) * 8;
    #Add the bitposition within the startbyte and the length
    $retVal +=  $self->GetPIDBitPos();
  }
  return $retVal;
}


####################################################################################################
# SetDiapExpLabel
# Sets the label name for the Diap Export
# $_[0] Signal object
# $_[1] Label name
# Returns nothing
####################################################################################################
sub SetDiapExpLabel
{
  my  ($self, $label) = @_;
  $self->{DIAPEXPORT}->{LABEL} = $label;
  $self->{DIAPEXPORT}->{NORATFUNC} = 0;
}

####################################################################################################
# GetDiapExpLabel
# Returns the DiapExport label name
# $_[0] Signal object
# Returns the DiapExport label name
####################################################################################################
sub GetDiapExpLabel
{
  my  ($self) = @_;
  if(defined($self->{DIAPEXPORT}->{LABEL}))
  {
    return $self->{DIAPEXPORT}->{LABEL};
  }
  else
  {
    return "";
  }
}



####################################################################################################
# IsRatFunc
# Returns whether a ratfunc is given for the Diap export or only the label to search in A2L for
# $_[0] Signal object
# Returns whether a ratfunc is given for the Diap export or only the label to search in A2L for
####################################################################################################
sub IsRatFunc
{
  my  ($self) = @_;
  if(defined($self->{DIAPEXPORT}->{NORATFUNC}))
  {  
    if(($self->{DIAPEXPORT}->{NORATFUNC}) == 0)
    {
      return 0;
     }
    else
    {
      return 1;
    }
  }
  else
  {
   return 0;
  }

}

####################################################################################################
# GetDiapExpRatFunc
# Returns the rational function from Diap Export as array
# $_[0] Signal object
# Returns the rational function from Diap Export as array
####################################################################################################
sub GetDiapExpRatFunc
{
  my  ($self) = @_;
  my  $retAr  = [];
  if(defined($self->{DIAPEXPORT}->{RATFUNC}))
  {
    push @{$retAr}, $self->{DIAPEXPORT}->{RATFUNC}->{COEFF1},
                    $self->{DIAPEXPORT}->{RATFUNC}->{COEFF2},
                    $self->{DIAPEXPORT}->{RATFUNC}->{COEFF3},
                    $self->{DIAPEXPORT}->{RATFUNC}->{COEFF4},
                    $self->{DIAPEXPORT}->{RATFUNC}->{COEFF5},
                    $self->{DIAPEXPORT}->{RATFUNC}->{COEFF6};
  }
  else
  {
    $retAr = [];
  }
  return $retAr;
}

####################################################################################################
# SetDiapExpRatFunc
# Sets the coefficients for the rational function for Diap Export
# $_[0] Signal object
# $_[1] Pointer to array with the coefficients
# Returns 0 if everything went fine, else 1
####################################################################################################
sub SetDiapExpRatFunc
{
  my  ($self, $ar)  = @_;
  if(scalar @{$ar} != 6)
  {
    return 1;
  }
  else
  {
    $self->{DIAPEXPORT}->{RATFUNC}->{COEFF1} = @{$ar}[0];
    $self->{DIAPEXPORT}->{RATFUNC}->{COEFF2} = @{$ar}[1];
    $self->{DIAPEXPORT}->{RATFUNC}->{COEFF3} = @{$ar}[2];
    $self->{DIAPEXPORT}->{RATFUNC}->{COEFF4} = @{$ar}[3];
    $self->{DIAPEXPORT}->{RATFUNC}->{COEFF5} = @{$ar}[4];
    $self->{DIAPEXPORT}->{RATFUNC}->{COEFF6} = @{$ar}[5];
    $self->{DIAPEXPORT}->{NORATFUNC} = 1;
    return 0;
  }
}



####################################################################################################
# SetCMRef
# Sets the name of the compumethod that is used for the signal
# $_[0] Signal object
# $_[1] Type of conversion [DIA|CAN]
# $_[2] Name of CM that is refered
# Returns nothing
####################################################################################################
sub SetCMRef
{
  my  ($self, $type, $cm) = @_;
  $self->{CONVERSIONS}->{$type}->{CMREF} = $cm;
}

####################################################################################################
# GetCMRef
# Returns the refered compumethod
# $_[0] Signal object
# $_[1] Type of conversion [DIA|CAN]
# Returns the refered compumethod, empty string if not existant
####################################################################################################
sub GetCMRef
{
  my  ($self, $type)  = @_;
  if(defined($self->{CONVERSIONS}->{$type}->{CMREF}))
  {
    return $self->{CONVERSIONS}->{$type}->{CMREF};
  }
  else
  {
    return "";
  }
}




####################################################################################################
# SetSupportSigned
# Sets the value of the "support signed values" status flag.
# $_[0] Signal object
# $_[1] Value that the flag will be set
# Returns 0 if the set operation went fine, else 1
####################################################################################################
sub SetSupportSigned
{
  my  ($self, $Val) = @_;
  if(defined($Val))
  {
    $self->{SUPPORT_SIGNED} = $Val;
    return 0;
  }
  else
  {
    return 1;
  }
}


####################################################################################################
# SetLimitTesterValue
#   Sets the flag for a signal which  limits it's external value
# $_[0] CTRL object
# $_[1] Standardisation type
# $_[2] Value
####################################################################################################
sub SetLimitTesterValue
{
  my  ($self,$type, $Val) = @_;

    $self->{CONVERSIONS}->{$type}->{LIMIT_TESTERVALUE} = $Val;

}
####################################################################################################
# GetLimitTesterValue
#   Returns the flag for a signal which  limits it's external value
# $_[0] CTRL object
# $_[1] Standardisation type
####################################################################################################
sub GetLimitTesterValue
{
  my  ($self,$type) = @_;
  if(defined($self->{CONVERSIONS}->{$type}->{LIMIT_TESTERVALUE}))
  {
    return $self->{CONVERSIONS}->{$type}->{LIMIT_TESTERVALUE};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# SetUnitConvFlag
#   Sets the flag for a signal which has additional unit conversion.
# $_[0] CTRL object
# $_[1] Standardisation type
# $_[2] Value
####################################################################################################
sub SetUnitConvFlag
{
  my  ($self,$type, $Val) = @_;
  
    $self->{CONVERSIONS}->{$type}->{CONV_UNIT} = $Val;
}
####################################################################################################
# GetUnitConvFlag
#   Returns the flag for a signal which has additional unit conversion.
# $_[0] CTRL object
# $_[1] Standardisation type
####################################################################################################
sub GetUnitConvFlag
{
  my  ($self,$type) = @_;
  if(defined($self->{CONVERSIONS}->{$type}->{CONV_UNIT}))
  {
    return $self->{CONVERSIONS}->{$type}->{CONV_UNIT};
  }
  else
  {
    return 0;
  }
}

####################################################################################################
# GetSupportSigned
# Returns the value of the "support signed values" status flag.
# $_[0] Signal object
# Returns the value of the "support signed values" status flag.
####################################################################################################
sub GetSupportSigned
{
  my  ($self) = @_;
  if(defined($self->{SUPPORT_SIGNED}))
  {
    return $self->{SUPPORT_SIGNED};
  }
  else
  {
    return 0;
  }
}


####################################################################################################
# GetPostFix
#   Returns the postfix value
# $_[0] Signal object
#   Returns the postfix value
####################################################################################################
sub GetPostFix
{
  my  ($self) = @_;
  if(defined($self->{NUMBERS}->{POSTFIX}))
  {
    return $self->{NUMBERS}->{POSTFIX};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetPostFix
#   Sets the postfix value of this signal
# $_[0] Signal object
# $_[1] Postfix value
#
####################################################################################################
sub SetPostFix
{
  my  ($self, $val) = @_;
  $self->{NUMBERS}->{POSTFIX} = signals_common::Clean($val);
}

####################################################################################################
# SetFile
#   Sets the filerefs for the signal
# $_[0] Signal object
# $_[1] Name of file where the implementation was configured in
# $_[2] Name of file where the message was configured in
####################################################################################################
sub SetFile
{
  my  ($self, $fileImpl, $fileMess) = @_;
  $self->{FILEREF}->{MESSAGE}         = signals_common::Clean($fileMess);
  $self->{FILEREF}->{IMPLEMENTATION}  = signals_common::Clean($fileImpl);
}

####################################################################################################
# GetFileMess
#   Returns the fileref of the message configuration file
# $_[0] Signal object
#   Returns the fileref of the message configuration file
####################################################################################################
sub GetFileMess
{
  my  ($self) = @_;
  if(defined($self->{FILEREF}->{MESSAGE}))
  {
    return $self->{FILEREF}->{MESSAGE};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# GetFileImpl
#   Returns the fileref of the implementation configuration file
# $_[0] Signal object
#   Returns the fileref of the implementation configuration file
####################################################################################################
sub GetFileImpl
{
  my  ($self) = @_;
  if(defined($self->{FILEREF}->{IMPLEMENTATION}))
  {
    return $self->{FILEREF}->{IMPLEMENTATION};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# GetModuleRef
#   Returns the module ref of the implementation configuration file
# $_[0] Signal object
#   Returns the module ref of the implementation configuration file
####################################################################################################
sub GetModuleRef
{
	my ($signal) = $_[0];
	my $module;
	if($signal->{COMPNAME} ne '')
	{
		$module = $signal->{COMPNAME};
	}

	else
	{
	    $module = 'The Module name ( <SW FEATURE REF> tag ) is empty in the configured file';
	}
	return $module;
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
  my  $int                = "";
  my  $ext                = "";
  my  $float              = "";
  my  $flag               = 0;


  #Create verbal conversions for the internal signal number for C- code
  
  # First check the internal and external datatype of the signal to appen information in case the signal has float configurations
  
  if (($self->GetRawExternType("DIA") eq "FLOAT") || ($self->GetRawExternType("CAN") eq "FLOAT"))
  {
    $ext = "Ext";
    $flag = 1;
  }
  if ($self->GetDatatype eq "real32")
  {
    $int = "Int";
    $flag = 1;
  }
  
  if ($flag == 1)
  {
    $float = $int.$ext."Float_";
  }
  
  $verbalInt_C = "SIGNALS_" .$self->GetName;
  #Check for brackets that might derive from older message- based signal name
  if($verbalInt_C =~ s/\[|\]/__/g)
  {
    $self->Warning( "The SIGNAL-NAME did contain \"[\" or \"]\" - this isn't allowed in the " .
                    "verbal conversion for C-code and is automatically replaced with \"__\"");
  }

  #Create verbal conversions for the internal signal number for INCA
  $verbalInt_INCA = "SIGNALS_".$float. $self->GetName;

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
  if($self->GetPID() != -1)
  {
    if($self->GetPIDImplementation() == signals_constants->PIDIMPLTYPE_ABS )
    {
      #Absolute implementation
      my $databyte = $self->GetPIDDatabyte();
	  #Comma will be replaced with '_' as comma is not allowed to be as a part of macro. 
      $databyte =~ s/,/_/g;
      $verbalPID_C    = {
                          NAME    =>  "SIGNALS_PID_" . $self->GetPID() . "_" .
                                      $databyte,
                          CONTENT =>  $verbalInt_C
                        };
      $verbalPID_INCA = "SIGNALS_PID_" . $self->GetPIDHex() . "_" . $databyte;
    }
    else
    {
      #relative implementation
      if($self->GetPIDIdx() != -1)
      {
        #Index is given, too - add this also
        $verbalPID_C    = {
                            NAME    =>  "SIGNALS_PID_" . $self->GetPID() . "_" . $self->GetPIDIdx(),
                            CONTENT =>  $verbalInt_C
                          };
        $verbalPID_INCA = "SIGNALS_PID_" . $self->GetPIDHex() . "_" . $self->GetPIDIdx();
      }
      else
      {
        #No index given, only assign the PID number
        $verbalPID_C    = {
                            NAME    =>  "SIGNALS_PID_" . $self->GetPID(),
                            CONTENT =>  $verbalInt_C
                          };
        $verbalPID_INCA = "SIGNALS_PID_" . $self->GetPIDHex();
      }
    }
  }
  else
  {
    #No PID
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

  $self->SetVerbalInt($verbalInt_C, "C");
  $self->SetVerbalExt($verbalExt_C, "C");
  $self->SetVerbalPID($verbalPID_C, "C");
  $self->SetVerbalInt2Ext($verbalInt2Ext_C, "C");

  $self->SetVerbalInt($verbalInt_INCA, "INCA");
  $self->SetVerbalExt($verbalExt_INCA, "INCA");
  $self->SetVerbalPID($verbalPID_INCA, "INCA");
  $self->SetVerbalInt2Ext($verbalInt2Ext_INCA, "INCA");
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
# SetLabel
#   Assigns the label name to given signal
# $_[0] Signal object
# $_[1] Label name
####################################################################################################
sub SetLabel
{
  my  ($self, $label) = @_;
  $self->{LABEL} = signals_common::Clean($label);
}

####################################################################################################
# GetLabel
# Returns the labelname of a signal
# $_[0] Signal object
# Returns the label name
####################################################################################################
sub GetLabel
{
  my  ($self) = @_;
  if(defined($self->{LABEL}))
  {
    return $self->{LABEL};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# SetDatatype
#   Assigns the data type to given signal
# $_[0] Signal object
# $_[1] Daty type
####################################################################################################
sub SetDatatype
{
  my  ($self, $type) = @_;
  $self->{DATATYPE} = signals_common::Clean($type);
}

####################################################################################################
# GetDatatype
# Returns the daty type of a signal
# $_[0] Signal object
# Returns the data type
####################################################################################################
sub GetDatatype
{
  my  ($self) = @_;
  if(defined($self->{DATATYPE}))
  {
    return $self->{DATATYPE};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# GetExternType
# Returns the bit encoded information of a external length , sign support , integer/float of the signal
# $_[0] Signal object
# $_[1] Norm of the signal
# Returns the bit encoded data
####################################################################################################
sub GetExternType
{
	my  ($self,$norm) = @_;
	my $exttype = "";
	my $out;
	my $length = $self->GetLength($norm);
	my $sigsupp = $self->GetSupportSigned();
     
	if (defined($self->{'CONVERSIONS'}{$norm} {'EXTTYPE'}))
	{
		$exttype = $self->{'CONVERSIONS'}{$norm} {'EXTTYPE'};
	}
	
	if($exttype eq "FLOAT")
	{
		if(($length != 32 ) || ($sigsupp) != 1)
		{
			conf_process::Exit("Signal ".$self->{'SIGNAME'}." is configured with external representation in ".$norm.
			" as float which expects a length of 32bits and support for signed value to be enabled. But the".
			" configuration does not satisfy the required criteria. Length configured is"
			.$length. "and support for signed values is ".$sigsupp.".");
		}
		else
		{
			$out = "0xE0";
		}
	}
	else
	{
		$out = CalcExtType($length,$sigsupp);
	}
	
	return $out;
}
####################################################################################################
# CalcExtType
# Calculates the bit encoded data of a external representation of the signal based on extern type,
# length, sign support
# $_[0] Signal object
# $_[1] Length
# $_[2] Support for signed values
# Returns the calculated bit encoding
####################################################################################################
sub CalcExtType
{
	my ($length,$sigsupp) = @_;
	my $calc;

	my $binlngth = substr(signals_common::Dez2Bin($length), 26, 6);
	my $bin = $sigsupp."0".$binlngth;
	my $hex = sprintf('%X', oct("0b$bin"));
	$calc = "0x".$hex;
	return $calc;
}
####################################################################################################
# GetRawExternType
#  Returns INTEGER or FLOAT which is the external representation of a signal
# $_[0] Signal object
# $_[1] Normalization
# Returns the data type
####################################################################################################
sub GetRawExternType
{
	my ($self,$norm) = @_;
	my $exttype;
	
	if(defined($self->{'CONVERSIONS'}{$norm} {'EXTTYPE'}))
	{
		$exttype = $self->{'CONVERSIONS'}{$norm} {'EXTTYPE'};
	}
	else
	{
		$exttype = "INTEGER";
	}
	
	return $exttype;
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
# GetPhysMin
#   Returns the minimum value of the physical representation of a signal
# $_[0] Signal object
# Returns the minVal
####################################################################################################
sub GetPhysMin
{
  my  ($self) = @_;
  if(defined($self->{PHYSICAL}->{MINVAL}))
  {
    return $self->{PHYSICAL}->{MINVAL}
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetPhysMin
#   Sets the minimum value of the physical representation of a signal to the given value
# $_[0] Signal object
# $_[1] Value
####################################################################################################
sub SetPhysMin
{
  my  ($self, $val) = @_;
  $self->{PHYSICAL}->{MINVAL} = signals_common::Clean($val);
}

####################################################################################################
# GetPhysMax
#   Returns the minimum value of the physical representation of a signal
# $_[0] Signal object
# Returns the minVal
####################################################################################################
sub GetPhysMax
{
  my  ($self) = @_;
  if(defined($self->{PHYSICAL}->{MAXVAL}))
  {
    return $self->{PHYSICAL}->{MAXVAL}
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetPhysMax
#   Sets the minimum value of the physical representation of a signal to the given value
# $_[0] Signal object
# $_[1] Value
####################################################################################################
sub SetPhysMax
{
  my  ($self, $val) = @_;
  $self->{PHYSICAL}->{MAXVAL} = signals_common::Clean($val);
}

####################################################################################################
# SetDiapSwitch
#   Assigns the DIAP Switch to given signal
# $_[0] Signal object
# $_[1] DIAP Switch
####################################################################################################
sub SetDiapSwitch
{
  my  ($self, $diap) = @_;
  $self->{DIAP} = signals_common::Clean($diap);
}

####################################################################################################
# GetDiapSwitch
# Returns the description of a signal
# $_[0] Signal object
# Returns the DIAP Switch, either 0 or 1, or in error case: -1
####################################################################################################
sub GetDiapSwitch
{
  my  ($self) = @_;
  if(defined($self->{DIAP}))
  {
    return $self->{DIAP};
  }
  else
  {
    return -1;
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
# SetSigProtection
#   Assigns the protection mask to given signal
# $_[0] Signal object
# $_[1] protection mask
####################################################################################################
sub SetSigProtection
{
   my  ($self, $sigProt) = @_;

     #Store the given protection mask in the signal hash. As a precaution, make sure it gets
     #converted to decimal in case it was given in hexadecimal
     $self->{NUMBERS}->{SIGNUM_PROTECTION} = signals_common::Hex2Dez(signals_common::Clean($sigProt));

}
####################################################################################################
# GetSigProtection
# Returns the protection mask of a signal
# $_[0] Signal object
# Returns the protection mask
####################################################################################################
sub GetSigProtection
{
     my  ($self) = @_;

     if(defined($self->{NUMBERS}->{SIGNUM_PROTECTION}) and $self->{NUMBERS}->{SIGNUM_PROTECTION} !~ /^\s*$/)
     {
        return $self->{NUMBERS}->{SIGNUM_PROTECTION};
     }
     else
     {
        return -1;
     }
   
}

###################################################################################################
# SetSigNum
#   Sets the assigned signal number of a signal
# $_[0] Signal object
# $_[1] Signal number
####################################################################################################
sub SetSigNum
{
  my  ($self, $sigNum)  = @_;
  $self->{NUMBERS}->{SIGNUM_INT} = signals_common::Clean($sigNum);
}

####################################################################################################
# GetSigNum
#   Returns the assigned signal number of given signal.
# $_[0] Signal object
# Returns the signal number or - in error case: -1
####################################################################################################
sub GetSigNum
{
  my  ($self) = @_;

  if(defined($self->{NUMBERS}->{SIGNUM_INT}))
  {
    return $self->{NUMBERS}->{SIGNUM_INT};
  }
  else
  {
    return -1;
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
# SetPIDImplementation
# Sets the way a PID is structured - using relative or absolute adressing.
# $_[0] Signal object
# $_[1] Implementation type, allowed values:
#       0:  Impl type relative (using PID_IDX)
#       1:  Impl type absolute (using PID_DATABYTE)
# Returns whether setting the implemenation type was succesfull
#   0:  Everything went fine
#   1:  Something went wrong
####################################################################################################
sub SetPIDImplementation
{
  my  ($self, $implType)  = @_;
  if(!defined($self->{PIDIMPLEMENTATION}) and defined($implType))
  {
    $self->{PIDIMPLEMENTATION} = $implType;
    return 1;
  }
  else
  {
    return 0;
  }
}
####################################################################################################
# GetPIDImplementation
# Returns the way a PID is structured - using relative or absolute adressing.
# $_[0] Signal object
# Returns the way a PID is structured - using relative or absolute adressing.
####################################################################################################
sub GetPIDImplementation
{
  my  ($self)  = @_;
  return $self->{PIDIMPLEMENTATION};
}

####################################################################################################
# GetPIDImplementationReport
# Returns the way a PID is structured in textual form - using relative or absolute adressing.
# $_[0] Signal object
# Returns the way a PID is structured in textual form - using relative or absolute adressing.
####################################################################################################
sub GetPIDImplementationReport
{
  my  ($self)  = @_;
  return signals_constants::MapPIDImpl2Text($self->{PIDIMPLEMENTATION});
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
# SetPIDDatabyte
#   Assigns a PID index number to  given signal
# $_[0] Signal object
# $_[1] PID databyte as a number
####################################################################################################
sub SetPIDDatabyte
{
  my  ($self, $dataByte) = @_;
  $self->{NUMBERS}->{PID_DATABYTE} = signals_common::Clean($dataByte);
}

####################################################################################################
# GetPIDDatabyte
# Returns the assigned PID index
# $_[0] Signal object
# Returns the assigned PID or - in error case: -1
####################################################################################################
sub GetPIDDatabyte
{
  my  ($self) = @_;
  if(defined($self->{NUMBERS}->{PID_DATABYTE}))
  {
    return $self->{NUMBERS}->{PID_DATABYTE};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetSigNumTemp
#   Sets the temporary signal number of a signal
# $_[0] Signal object
# $_[1] Signal number
####################################################################################################
sub SetSigNumTemp
{
  my  ($self, $sigNum)  = @_;
  $self->{NUMBERS}->{SIGNUM_TEMP} = signals_common::Clean($sigNum);
}

####################################################################################################
# GetSigNumTemp
#   Returns the temporary signal number of given signal.
# $_[0] Signal object
# Returns the temporary signal number or - in error case: -1
####################################################################################################
sub GetSigNumTemp
{
  my  ($self) = @_;

  if(defined($self->{NUMBERS}->{SIGNUM_TEMP}))
  {
    return $self->{NUMBERS}->{SIGNUM_TEMP};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetSigNumTempDiap
#   Sets the temporary signal number of a signal
# $_[0] Signal object
# $_[1] Signal number
####################################################################################################
sub SetSigNumTempDiap
{
  my  ($self, $sigNum)  = @_;
  $self->{NUMBERS}->{SIGNUM_TEMP_DIAP} = signals_common::Clean($sigNum);
}

####################################################################################################
# GetSigNumTempDiap
#   Returns the temporary signal number of given signal.
# $_[0] Signal object
# Returns the temporary signal number or - in error case: -1
####################################################################################################
sub GetSigNumTempDiap
{
  my  ($self) = @_;

  if(defined($self->{NUMBERS}->{SIGNUM_TEMP_DIAP}))
  {
    return $self->{NUMBERS}->{SIGNUM_TEMP_DIAP};
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# SetImplSwitch
#   Assigns the implementation tag to given signal
# $_[0] Signal object
# $_[1] implementation tag name
####################################################################################################
sub SetImplSwitch
{
  my  ($self, $impl) = @_;
  $self->{IMPLEMENTATION} = signals_common::Clean($impl);
}

####################################################################################################
# GetImplSwitch
# Returns the implementation tag of a signal
# $_[0] Signal object
# Returns the implementation tag
####################################################################################################
sub GetImplSwitch
{
  my  ($self) = @_;
  if(defined($self->{IMPLEMENTATION}))
  {
    return $self->{IMPLEMENTATION};
  }
  else
  {
    return "";
  }
}

####################################################################################################
# SetVerbalInt
#   Assigns the conversion for C or INCA for the internal signal number
# $_[0] Signal object
# $_[1] Verbal conversion
# $_[2] Usage of verbal conversion:
#       - C (= usage in C-Code)
#       - INCA (= usage in INCA)
####################################################################################################
sub SetVerbalInt
{
  my  ($self, $verbConv, $class) = @_;

  $self->{VERBAL}->{$class}->{INT} = $verbConv;
}

####################################################################################################
# GetVerbalInt
# Returns the verbal number conversion of a signal
# $_[0] Signal object
# $_[2] Usage of verbal conversion:
#       - C (= usage in C-Code)
#       - INCA (= usage in INCA)
# Returns the verbal PID number conversion
####################################################################################################
sub GetVerbalInt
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
# SetRawExternType
#   Sets the datatype of the external value of this signal depending of the type
# $_[0] Signal object
# $_[1] Type - DIA or CAN
# $_[2] Value
####################################################################################################
sub SetRawExternType
{
  my  ($self, $type, $val)  = @_;
  $self->{CONVERSIONS}->{$type}->{EXTTYPE} = signals_common::Clean($val);
}
####################################################################################################
# SetUnitFactor
#   Sets the factor for unit conversion
# $_[0] CTRL object
# $_[1] Standardisation type
# $_[2] Value
####################################################################################################
sub SetUnitFactor
{
  my  ($self, $type, $val)  = @_;
  $val = signals_common::Clean($val);
  if(($val =~ /^-?(?:\d+\.\d+|\.\d)\d*\z/)|| ($val =~ /e/i))
 {
	$val = $val."f";
 }
 elsif($val =~ /^-?\d+\z/)
 {
	$val =  $val.".0f";
 }

 else
 {
	$self->Warning("The unit factor configured is not a valid real number.");
	
 }
  
  $self->{CONVERSIONS}->{$type}->{UNITFACTOR} = $val;
}
####################################################################################################
# SetUnitOffset
#   Sets the offset for unit conversion
# $_[0] CTRL object
# $_[1] Standardisation type
# $_[2] Value
####################################################################################################
sub SetUnitOffset
{
 my  ($self, $type, $val)  = @_;
 $val = signals_common::Clean($val);
 if(($val =~ /^-?(?:\d+\.\d+|\.\d)\d*\z/)|| ($val =~ /e/i))
 {
	$val = $val."f";
 }
 elsif($val =~ /^-?\d+\z/)
 {
	$val =  $val.".0f";
 }
 else
 {
	$self->Warning("The unit offset configured is not a valid real number.");
	
 }
  $self->{CONVERSIONS}->{$type}->{UNITOFFSET} = $val;
}
####################################################################################################
# GetUnitFactor
#   Returns the factor for unit conversion
# $_[0] CTRL object
# $_[1] Standardisation type
####################################################################################################
sub GetUnitFactor
{
	my  ($self,$norm) = @_;
     
	if (defined($self->{'CONVERSIONS'}{$norm} {'UNITFACTOR'}))
	{
		return $self->{'CONVERSIONS'}{$norm} {'UNITFACTOR'};
	}
	else
	{
		return undef;
	}
}

####################################################################################################
# GetUnitOffset
#   Returns the offset for unit conversion
# $_[0] CTRL object
# $_[1] Standardisation type
####################################################################################################

sub GetUnitOffset
{
	my  ($self,$norm) = @_;
     
	if (defined($self->{'CONVERSIONS'}{$norm} {'UNITOFFSET'}))
	{
		return $self->{'CONVERSIONS'}{$norm} {'UNITOFFSET'};
	}
	else
	{
		return undef;
	}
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
# GetExtFloatMin
#   Returns the Min value of external float representation
# $_[0] CTRL object
# $_[1] Standardisation type
####################################################################################################
sub GetExtFloatMin
{
  my  ($self, $type)  = @_;
  if(defined($self->{CONVERSIONS}->{$type}->{EXTFLOATMIN}))
  {
    return $self->{CONVERSIONS}->{$type}->{EXTFLOATMIN};
  }
  else
  {
    return -1;
  }
}
####################################################################################################
# SetExtFloatMin
#   Sets the Min value of external float representation
# $_[0] CTRL object
# $_[1] Standardisation type
# $_[2] Value 
####################################################################################################
sub SetExtFloatMin
{
  my  ($self, $type, $val)  = @_;
  $val = signals_common::Clean($val);
    if(($val =~ /^-?(?:\d+\.\d+|\.\d)\d*\z/)|| (($val =~ /e/i) && ($val !~ /MAXREAL32/)))
 {
	$val = $val."f";
 }
 elsif($val =~ /^-?\d+\z/)
 {
	$val =  $val.".0f";
 }
 elsif($val =~ /MAXREAL32/i)
 {
 }
 else
 {
	$self->Warning("The floating external minimum value configured is not a valid real number.");

 }
  $self->{CONVERSIONS}->{$type}->{EXTFLOATMIN} = $val;
}
####################################################################################################
# SetExtFloatMax
#   Sets the Max value of external float representation
# $_[0] CTRL object
# $_[1] Standardisation type
# $_[2] Value
####################################################################################################
sub SetExtFloatMax
{
  my  ($self, $type, $val)  = @_;
  $val = signals_common::Clean($val);
      if(($val =~ /^-?(?:\d+\.\d+|\.\d)\d*\z/) || (($val =~ /e/i) && ($val !~ /MAXREAL32/)))
 {
	$val = $val."f";
 }
 elsif($val =~ /^-?\d+\z/)
 {
	$val =  $val.".0f";
 }
 elsif($val =~ /MAXREAL32/i)
 {
 }
 else
 {
	$self->Warning("The floating external maximum value configured is not a valid real number.");
	
 }
  $self->{CONVERSIONS}->{$type}->{EXTFLOATMAX} = $val;
}

####################################################################################################
# GetExtFloatMax
#   Returns Max value of external float representation
# $_[0] CTRL object
# $_[1] Standardisation type
####################################################################################################
sub GetExtFloatMax
{
  my  ($self, $type)  = @_;
  if(defined($self->{CONVERSIONS}->{$type}->{EXTFLOATMAX}))
  {
    return $self->{CONVERSIONS}->{$type}->{EXTFLOATMAX};
  }
  else
  {
    return -1;
  }
}


####################################################################################################
# GetExtMin
#   Returns the minimum external value of this signal depending of the type
# $_[0] Signal object
# $_[1] Type - DIA or CAN
####################################################################################################
sub GetExtMin
{
  my  ($self, $type)  = @_;
  if(defined($self->{CONVERSIONS}->{$type}->{EXTMIN}))
  {
    return $self->{CONVERSIONS}->{$type}->{EXTMIN};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetExtMin
#   Sets the minimum external value of this signal depending of the type
# $_[0] Signal object
# $_[1] Type - DIA or CAN
# $_[2] Value
####################################################################################################
sub SetExtMin
{
  my  ($self, $type, $val)  = @_;
  $self->{CONVERSIONS}->{$type}->{EXTMIN} = signals_common::Clean($val);
}

####################################################################################################
# GetExtMax
#   Returns the minimum external value of this signal depending of the type
# $_[0] Signal object
# $_[1] Type - DIA or CAN
####################################################################################################
sub GetExtMax
{
  my  ($self, $type)  = @_;
  if(defined($self->{CONVERSIONS}->{$type}->{EXTMAX}))
  {
    return $self->{CONVERSIONS}->{$type}->{EXTMAX};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetExtMax
#   Sets the minimum external value of this signal depending of the type
# $_[0] Signal object
# $_[1] Type - DIA or CAN
# $_[2] Value
####################################################################################################
sub SetExtMax
{
  my  ($self, $type, $val)  = @_;
  $self->{CONVERSIONS}->{$type}->{EXTMAX} = signals_common::Clean($val);
}

####################################################################################################
# GetConvIdx
# Returns the index of conversion that is used for this signal depending of type
# $_[0] Signal object
# $_[1] Type - DIA or CAN
####################################################################################################
sub GetConvIdx
{
  my  ($self, $type)  = @_;
  if(defined($self->{CONVERSIONS}->{$type}->{CONVINDEX}))
  {
    return $self->{CONVERSIONS}->{$type}->{CONVINDEX};
  }
  else
  {
    return -1;
  }
}

####################################################################################################
# SetConvIdx
# Sets the conversion indx of this signal onthe given type
# $_[0] Signal object
# $_[1] Type - DIA or CAN
# $_[2] Value
####################################################################################################
sub SetConvIdx
{
  my  ($self, $type, $val)  = @_;
  $self->{CONVERSIONS}->{$type}->{CONVINDEX} = signals_common::Clean($val);
}


####################################################################################################
# SetLength
#   Sets the output length in bits for the signal and given type
# $_[0] Signal object
# $_[1] Type - DIA or CAN
# $_[2] Value
####################################################################################################
sub SetLength
{
  my  ($self, $type, $val)  = @_;
  $self->{CONVERSIONS}->{$type}->{LENGTH} = signals_common::Clean($val);
}

####################################################################################################
# GetLength
#   Returns the output length of the signal depending on type
# $_[0] Signal object
# $_[1] Type - DIA or CAN
####################################################################################################
sub GetLength
{
  my  ($self, $type)  = @_;
  if(defined($self->{CONVERSIONS}->{$type}->{LENGTH}))
  {
    return $self->{CONVERSIONS}->{$type}->{LENGTH};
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
# GetWarnings
#   Returns an array with all warnings that were assigned to this signal
# $_[0] Signal object
#   Returns an array with all warnings that were assigned to this signal
####################################################################################################
sub GetWarnings
{
  my  ($self) = @_;
  if(defined($self->{WARNINGS}))
  {
    return $self->{WARNINGS};
  }
  else
  {
    return [];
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
# SortCnvIdx
#   Checks whether the conversion used for this signal is linear or binary and then assigns
#   the correct resulting conversion index to the signal.
#   If it's linear, then the resulting index equals to the linear one,
#   if it's binary, then the resulting index is binary + linear_max
# $_[0] Signal object
# $_[1] Maximum linear index
# $_[2] Maximum binary index
####################################################################################################
sub SortCnvIdx
{
  my  ($self, $maxLin, $maxBin) = @_;
  my  $loop;

  foreach $loop (("DIA", "CAN"))
  {
    if(defined($self->{CONVERSIONS}->{$loop}->{CONVINDEXLIN}))
    {
      $self->{CONVERSIONS}->{$loop}->{CONVINDEX} = $self->{CONVERSIONS}->{$loop}->{CONVINDEXLIN};
    }
    elsif(defined($self->{CONVERSIONS}->{$loop}->{CONVINDEXBIN}))
    {
      $self->{CONVERSIONS}->{$loop}->{CONVINDEX} = $self->{CONVERSIONS}->{$loop}->{CONVINDEXBIN} + $maxLin + 1;
    }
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
  my  $ratFunc          = "";   #ratfunc string
  my  $tempAr           = [];   #Pointer to a temporary array
  my  $cnvInt2Ext       = "";   #String with internal to external conversion
  my  $extRep           = "";   #String carrying the external representation
  my  $sigNums          = "";   #String carrying all numbers
  my  $loop;                    #Loop variable
  my  $conv;                    #Temporary variable for storing the DIA conversion of the signal
  my  $description      = $self->GetDesc();
  my  $uid_value;

  #Convert XML entities
  signals_common::ReconvertPredefinedEntities(\$description);

  #Create content for the ratfunc
  if($self->IsRatFunc() == 0)
  {
    #RatFunc is unknown, export the name of the label
    $ratFunc .=  "          <CFGEXP_SIGNAL_RATFUNC_LABEL>" .
                           $self->GetDiapExpLabel() .
                           "</CFGEXP_SIGNAL_RATFUNC_LABEL>\n",
  }
  else
  {
    #RatFunc is known
    $tempAr = $self->GetDiapExpRatFunc();
    for($loop = 0; $loop < scalar @{$tempAr}; $loop++)
    {
      $ratFunc .= "          <CFGEXP_SIGNAL_RATFUNC_COEFF" . ($loop + 1) . ">" .
                            @{$tempAr}[$loop] .
                           "</CFGEXP_SIGNAL_RATFUNC_COEFF" . ($loop + 1) . ">\n";
    }
  }

  #Create int2ext conversion
  $conv = $PtCtrl->GetConvByIndex($self->GetConvIdx("DIA"));
  $cnvInt2Ext = "          <CFGEXP_SIGNAL_CNV_TYPE>" . $conv->GetType().
                "</CFGEXP_SIGNAL_CNV_TYPE>\n";
  if($conv->GetApplicable() == 1)
  {
    #Applicable conversion
    $cnvInt2Ext .=  "          <CFGEXP_SIGNAL_CNV_APPL_NAME>" .
                                $conv->GetINCAName().
                    "</CFGEXP_SIGNAL_CNV_APPL_NAME>\n";
  }
  else
  {
    if($conv->GetType() eq signals_constants->SIGNALS_CONVTYPE_LIN)
    {
      #Linear conversion
      $cnvInt2Ext .=  "          <CFGEXP_SIGNAL_CNV_LIN>\n" .
                      "            <CFGEXP_SIGNAL_CNV_LIN_FACTOR>" . $conv->GetFactor() . "</CFGEXP_SIGNAL_CNV_LIN_FACTOR>\n".
                      "            <CFGEXP_SIGNAL_CNV_LIN_NORM>"   . $conv->GetNorm() . "</CFGEXP_SIGNAL_CNV_LIN_NORM>\n".
                      "            <CFGEXP_SIGNAL_CNV_LIN_OFFSET>" . $conv->GetOffset() . "</CFGEXP_SIGNAL_CNV_LIN_OFFSET>\n".
                      "          </CFGEXP_SIGNAL_CNV_LIN>\n";
    }
	elsif($conv->GetType() eq signals_constants->SIGNALS_CONVTYPE_REAL_LIN)
    {
      #Linear conversion
      $cnvInt2Ext .=  "          <CFGEXP_SIGNAL_CNV_LIN>\n" .
                      "            <CFGEXP_SIGNAL_CNV_LIN_FACTOR>" . $conv->GetRealFactor() . "</CFGEXP_SIGNAL_CNV_LIN_FACTOR>\n".
                      "            <CFGEXP_SIGNAL_CNV_LIN_OFFSET>" . $conv->GetOffset() . "</CFGEXP_SIGNAL_CNV_LIN_OFFSET>\n".
                      "          </CFGEXP_SIGNAL_CNV_LIN>\n";
    }
    else
    {
      #Binary conversion
      $cnvInt2Ext .=  "         <CFGEXP_SIGNAL_CNV_BIN>\n" .
                      "            <CFGEXP_SIGNAL_CNV_BIN_STRTPOS>" . $conv->GetStartPos() . "</CFGEXP_SIGNAL_CNV_BIN_STRTPOS>\n".
                      "            <CFGEXP_SIGNAL_CNV_BIN_LNGTH>"   . $conv->GetLength()   . "</CFGEXP_SIGNAL_CNV_BIN_LNGTH>\n".
                      "          </CFGEXP_SIGNAL_CNV_BIN>\n";
    }
  }
  
  if($self->GetUnitConvFlag("DIA") == 1)
  {
     my $unitFac = $self->GetUnitFactor("DIA");
	 chop($unitFac);
	 my $unitOff = $self->GetUnitOffset("DIA");
	 chop($unitOff);
	 $cnvInt2Ext .=  "          <CFGEXP_SIGNAL_CNV_UNIT>\n".
	                 "             <CFGEXP_SIGNAL_CNV_UNIT_FACTOR>".$unitFac."</CFGEXP_SIGNAL_CNV_UNIT_FACTOR>\n".
                     "             <CFGEXP_SIGNAL_CNV_UNIT_OFFSET>".$unitOff."</CFGEXP_SIGNAL_CNV_UNIT_OFFSET>\n".
                     "          </CFGEXP_SIGNAL_CNV_UNIT>\n";    
                     					 
  }
  if($self->GetLimitTesterValue("DIA") == 1)
  {
     my $min = $self->GetExtFloatMin("DIA");
	 chop($min);
	 my $max = $self->GetExtFloatMax("DIA");
	 chop($max);
	 $cnvInt2Ext .=  "          <CFGEXP_SIGNAL_CNV_EXT_LIMIT>\n".
	                 "             <CFGEXP_SIGNAL_CNV_EXT_LIMIT_LOW>".$min."</CFGEXP_SIGNAL_CNV_EXT_LIMIT_LOW>\n".
                     "             <CFGEXP_SIGNAL_CNV_EXT_LIMIT_HIGH>".$max."</CFGEXP_SIGNAL_CNV_EXT_LIMIT_HIGH>\n".
                     "          </CFGEXP_SIGNAL_CNV_EXT_LIMIT>\n";    
                     					 
  }

  #Create list of all used numbers
  $sigNums  =
              "          <CFGEXP_SIGNAL_NUMBER_INTERNAL>" .
                         $self->GetSigNum() .
              "</CFGEXP_SIGNAL_NUMBER_INTERNAL>\n" .
              "          <CFGEXP_SIGNAL_NUMBER_EXTERNAL>" .
                         $self->GetSigNumExt() .
              "</CFGEXP_SIGNAL_NUMBER_EXTERNAL>\n" .
              "          <CFGEXP_SIGNAL_NUMBER_PID>" .
                         $self->GetPID() .
              "</CFGEXP_SIGNAL_NUMBER_PID>\n" .
              "          <CFGEXP_SIGNAL_NUMBER_PID_IDX>" .
                         $self->GetPIDIdx() .
              "</CFGEXP_SIGNAL_NUMBER_PID_IDX>\n".
              "          <CFGEXP_SIGNAL_NUMBER_PID_DATABYTE>" .
                         $self->GetPIDDatabyte() .
              "</CFGEXP_SIGNAL_NUMBER_PID_DATABYTE>\n";
              
  my $SigName=$self->GetName();

  if($SigName eq "Signals_Default")
  {
     $uid_value = 0;
  }
  else
  {
    $uid_value = $PtCtrl->UID_GetUID($SigName);
  }

  if($PtCtrl->UID_IsUsed() == 1)
  {
    #Add the uID of this Signal
	
    $sigNums .=  "          <CFGEXP_SIGNAL_NUMBER_UID>" .
                            $uid_value .
                  "</CFGEXP_SIGNAL_NUMBER_UID>\n";
  }
  else
  {
    #Add the default value as uIDs aren't used
    $sigNums .=  "          <CFGEXP_SIGNAL_NUMBER_UID>-1</CFGEXP_SIGNAL_NUMBER_UID>\n";
  }
  #Add a (possibly) available PID list
  $sigNums .= "          <CFGEXP_SIGNAL_NUMBER_PIDLIST>\n";
  #This list is always empty, as it generated for the "new PID configuration" only, which isn't
  #used any longer
  $sigNums .= "          </CFGEXP_SIGNAL_NUMBER_PIDLIST>\n";

  #Create external representation
  if($self->GetExtMin("DIA") != -1 and $self->GetExtMax("DIA") != -1)
  {
    #Only add the external representation in case it was configured due to a physical conversion
    $extRep =
            "        <CFGEXP_SIGNAL_EXT>\n".
            "          <CFGEXP_SIGNAL_EXT_LIMIT_LOW>" .
            $self->GetExtMin("DIA") .
            "</CFGEXP_SIGNAL_EXT_LIMIT_LOW>\n".
            "          <CFGEXP_SIGNAL_EXT_LIMIT_HIGH>" .
            $self->GetExtMax("DIA") .
            "</CFGEXP_SIGNAL_EXT_LIMIT_HIGH>\n" .
            "        </CFGEXP_SIGNAL_EXT>\n";
  }
  else
  {
    $extRep = "";
  }

  #Build export string
  $sigExp = "      <CFGEXP_SIGNAL>\n" .
            "        <CFGEXP_SIGNAL_NAME>" . $self->GetName() . "</CFGEXP_SIGNAL_NAME>\n" .
            "        <CFGEXP_SIGNAL_DESC>" . $description . "</CFGEXP_SIGNAL_DESC>\n" .
            "        <CFGEXP_SIGNAL_MESSAGE>" . $self->GetLabel() . "</CFGEXP_SIGNAL_MESSAGE>\n" .
            "        <CFGEXP_SIGNAL_MESSAGE_DATATYPE>" . $self->GetDatatype . "</CFGEXP_SIGNAL_MESSAGE_DATATYPE>\n" .
            "        <CFGEXP_SIGNAL_LENGTH>" . $self->GetLength("DIA") . "</CFGEXP_SIGNAL_LENGTH>\n" .
            "        <CFGEXP_SIGNAL_SIGNED>" . signals_constants->SIGNALS_MAP_TRUE_FALSE->{$self->GetSupportSigned()} . "</CFGEXP_SIGNAL_SIGNED>\n" .
			"        <CFGEXP_SIGNAL_EXTERNTYPE>" .$self->GetRawExternType("DIA")  . "</CFGEXP_SIGNAL_EXTERNTYPE>\n" .
            "        <CFGEXP_SIGNAL_NUMBER>" . $self->GetSigNum() . "</CFGEXP_SIGNAL_NUMBER>\n" .
            "        <CFGEXP_SIGNAL_RATFUNC>\n" .
                      $ratFunc .
            "        </CFGEXP_SIGNAL_RATFUNC>\n".
            "        <CFGEXP_SIGNAL_CNV_INT2EXT>\n" .
                      $cnvInt2Ext .
            "        </CFGEXP_SIGNAL_CNV_INT2EXT>\n" .
            "        <CFGEXP_SIGNAL_PHYS>\n" .
            "          <CFGEXP_SIGNAL_PHYS_LIMIT_LOW>" . $self->GetPhysMin() . "</CFGEXP_SIGNAL_PHYS_LIMIT_LOW>\n" .
            "          <CFGEXP_SIGNAL_PHYS_LIMIT_HIGH>" . $self->GetPhysMax() . "</CFGEXP_SIGNAL_PHYS_LIMIT_HIGH>\n" .
            "        </CFGEXP_SIGNAL_PHYS>\n" .
                      $extRep .
            "        <CFGEXP_SIGNAL_NUMBERS>\n".
                      $sigNums . "\n".
            "        </CFGEXP_SIGNAL_NUMBERS>\n" .
            "        <CFGEXP_SIGNAL_FILEREF>\n" .
            "          <CFGEXP_SIGNAL_FILEREF_MESS>" . $self->GetFileMess() . "</CFGEXP_SIGNAL_FILEREF_MESS>\n" .
            "          <CFGEXP_SIGNAL_FILEREF_IMPL>" . $self->GetFileImpl() . "</CFGEXP_SIGNAL_FILEREF_IMPL>\n" .
            "        </CFGEXP_SIGNAL_FILEREF>\n";

  #Close signal export
  $sigExp .=  "      </CFGEXP_SIGNAL>\n";

  return $sigExp;
}

#same as GetExport, just returns href, not string
sub GetExportHref
{
    my $self = shift;
    my $PtCtrl= shift;

    my  $ratFunc          = {};   #ratfunc href
    my  $tempAr           = [];   #Pointer to a temporary array
    my  $cnvInt2Ext       = {};   #href with internal to external conversion
    my  $extRep           = {};   #href carrying the external representation
    my  $sigNums          = {};   #href carrying all numbers

    my  $conv;                    #Temporary variable for storing the DIA conversion of the signal
    my  $description      = $self->GetDesc();

    #Convert XML entities
    #signals_common::ReconvertPredefinedEntities(\$description);

    #Create content for the ratfunc
    if($self->IsRatFunc() == 0)
    {
        $ratFunc->{CFGEXP_SIGNAL_RATFUNC_LABEL} = $self->GetDiapExpLabel();
    }
    else
    {
        #RatFunc is known
        $tempAr = $self->GetDiapExpRatFunc();
        for(my $loop = 0; $loop < scalar @{$tempAr}; $loop++)
        {
         $ratFunc->{'CFGEXP_SIGNAL_RATFUNC_COEFF' . ($loop + 1) } = @{$tempAr}[$loop];
        }
    }

    #Create int2ext conversion
    $conv = $PtCtrl->GetConvByIndex($self->GetConvIdx("DIA"));

    $cnvInt2Ext->{CFGEXP_SIGNAL_CNV_TYPE} = $conv->GetType();
    if($conv->GetApplicable() == 1)
    {
        #Applicable conversion
        $cnvInt2Ext->{CFGEXP_SIGNAL_CNV_APPL_NAME} = $conv->GetINCAName();
    }
    else
    {
        if($conv->GetType() eq signals_constants->SIGNALS_CONVTYPE_LIN)
        {
            #Linear conversion
            $cnvInt2Ext->{CFGEXP_SIGNAL_CNV_LIN}->{CFGEXP_SIGNAL_CNV_LIN_FACTOR}    = $conv->GetFactor();
            $cnvInt2Ext->{CFGEXP_SIGNAL_CNV_LIN}->{CFGEXP_SIGNAL_CNV_LIN_NORM}      = $conv->GetNorm();
            $cnvInt2Ext->{CFGEXP_SIGNAL_CNV_LIN}->{CFGEXP_SIGNAL_CNV_LIN_OFFSET}    = $conv->GetOffset();
        }
        else
        {
            #Binary conversion
            $cnvInt2Ext->{CFGEXP_SIGNAL_CNV_BIN}->{CFGEXP_SIGNAL_CNV_BIN_STRTPOS}   = $conv->GetStartPos();
            $cnvInt2Ext->{CFGEXP_SIGNAL_CNV_BIN}->{CFGEXP_SIGNAL_CNV_BIN_LNGTH}     = $conv->GetLength();
        }
    }

    #Create list of all used numbers
    $sigNums->{CFGEXP_SIGNAL_NUMBER_INTERNAL}       = $self->GetSigNum();
    $sigNums->{CFGEXP_SIGNAL_NUMBER_EXTERNAL}       = $self->GetSigNumExt();
    $sigNums->{CFGEXP_SIGNAL_NUMBER_PID}            = $self->GetPID();
    $sigNums->{CFGEXP_SIGNAL_NUMBER_PID_IDX}        = $self->GetPIDIdx();
    $sigNums->{CFGEXP_SIGNAL_NUMBER_PID_DATABYTE}   = $self->GetPIDDatabyte();
    $sigNums->{CFGEXP_SIGNAL_NUMBER_UID}            = '-1';

    if($PtCtrl->UID_IsUsed() == 1)
    {
        #Add the uID of this Signal
        $sigNums->{CFGEXP_SIGNAL_NUMBER_UID} = $self->GetSigNumExt();
    }

    #Add a (possibly) available PID list
    #This list is always empty, as it generated for the "new PID configuration" only, which isn't
    #used any longer
    $sigNums->{CFGEXP_SIGNAL_NUMBER_PIDLIST} = {};

    #Create external representation
    my $se = {};
    if($self->GetExtMin("DIA") != -1 and $self->GetExtMax("DIA") != -1)
    {
        #Only add the external representation in case it was configured due to a physical conversion
        $se->{CFGEXP_SIGNAL_EXT_LIMIT_LOW}     = $self->GetExtMin("DIA");
        $se->{CFGEXP_SIGNAL_EXT_LIMIT_HIGH}    = $self->GetExtMax("DIA");
    }


    #Build export string
    return {
        'CFGEXP_SIGNAL_NAME' => $self->GetName(),
        'CFGEXP_SIGNAL_DESC' => $description,
        'CFGEXP_SIGNAL_MESSAGE' => $self->GetLabel(),
        'CFGEXP_SIGNAL_MESSAGE_DATATYPE' => $self->GetDatatype,
        'CFGEXP_SIGNAL_LENGTH' => $self->GetLength("DIA"),
        'CFGEXP_SIGNAL_SIGNED' => signals_constants->SIGNALS_MAP_TRUE_FALSE->{$self->GetSupportSigned()},
        'CFGEXP_SIGNAL_NUMBER' => $self->GetSigNum(),
        'CFGEXP_SIGNAL_RATFUNC' => $ratFunc,
        'CFGEXP_SIGNAL_CNV_INT2EXT' => $cnvInt2Ext,
        'CFGEXP_SIGNAL_PHYS' => {
                                  'CFGEXP_SIGNAL_PHYS_LIMIT_LOW' => $self->GetPhysMin(),
                                  'CFGEXP_SIGNAL_PHYS_LIMIT_HIGH' => $self->GetPhysMax()
                                },
        'CFGEXP_SIGNAL_EXT' => $se,
        'CFGEXP_SIGNAL_NUMBERS' => $sigNums,
        'CFGEXP_SIGNAL_FILEREF' =>  {
                                        'CFGEXP_SIGNAL_FILEREF_MESS' => $self->GetFileMess(),
                                        'CFGEXP_SIGNAL_FILEREF_IMPL' => $self->GetFileImpl()
                                    }
    };

}
####################################################################################################
# SetCompName
# Sets the component name of the signal
# $_[0] Signal object
# $_[1] Name of the component
####################################################################################################
sub SetCompName
{
    my  ($self, $SignalName)  = @_;
    $self->{COMPNAME} = $SignalName;
}

####################################################################################################
# GetCompName
# Gets the component name of the signal
# $_[0] Signal object
# Returns the name of the component
####################################################################################################
sub GetCompName
{
    my  ($self)  = @_;
    return $self->{COMPNAME};
}


#---------------------------------------------------------------------------------------------------
# anonymous function
#---------------------------------------------------------------------------------------------------
{
    1;
}
